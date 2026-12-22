//
// Created by Hayden Chalin on 11/24/26.
//

#include "ForwardRenderPass.h"
#include "../Rendering/Vertex.h"
#include "../Rendering/Transform.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>

namespace kinetis {
    namespace {
        constexpr std::array<Vertex, 8> cubeVertices{{
            {{-0.5F, -0.5F,  0.5F}},
            {{ 0.5F, -0.5F,  0.5F}},
            {{ 0.5F,  0.5F,  0.5F}},
            {{-0.5F,  0.5F,  0.5F}},
            {{-0.5F, -0.5F, -0.5F}},
            {{ 0.5F, -0.5F, -0.5F}},
            {{ 0.5F,  0.5F, -0.5F}},
            {{-0.5F,  0.5F, -0.5F}},
        }};

        constexpr std::array<std::uint16_t, 36> cubeIndices{{
            0, 1, 2, 0, 2, 3,
            5, 4, 7, 5, 7, 6,
            1, 5, 6, 1, 6, 2,
            4, 0, 3, 4, 3, 7,
            3, 2, 6, 3, 6, 7,
            4, 5, 1, 4, 1, 0,
        }};

        std::string metalErrorDetails(const char *operation, NS::Error *error) {
            std::string details = operation;
            if (!error) {
                return details + " failed; Metal did not provide an NSError.";
            }

            details += " failed";
            if (auto *domain = error->domain(); domain && domain->utf8String()) {
                details += " (" + std::string(domain->utf8String()) + " " + std::to_string(error->code()) + ")";
            } else {
                details += " (code " + std::to_string(error->code()) + ")";
            }
            if (auto *description = error->localizedDescription(); description && description->utf8String()) {
                details += ": " + std::string(description->utf8String());
            }
            if (auto *reason = error->localizedFailureReason(); reason && reason->utf8String()) {
                details += " Reason: " + std::string(reason->utf8String());
            }
            if (auto *suggestion = error->localizedRecoverySuggestion(); suggestion && suggestion->utf8String()) {
                details += " Suggestion: " + std::string(suggestion->utf8String());
            }
            return details;
        }
    }

    ForwardRenderPass::ForwardRenderPass(NS::SharedPtr<MTK::View> view): RenderPass(std::move(view)) {
        auto *device = _view ? _view->device() : nullptr;
        if (!device) {
            throw std::runtime_error("ForwardRenderPass initialization failed: the MTK::View has no Metal device.");
        }
        _view->setDepthStencilPixelFormat(MTL::PixelFormat::PixelFormatDepth32Float);

        auto libraryPath = NS::TransferPtr(
            NS::String::alloc()->init(KINETIS_METALLIB_PATH, NS::UTF8StringEncoding));
        if (!libraryPath) {
            throw std::runtime_error("ForwardRenderPass initialization failed: could not create the metallib path.");
        }

        NS::Error *error = nullptr;
        auto library = NS::TransferPtr(device->newLibrary(libraryPath.get(), &error));
        if (!library) {
            throw std::runtime_error(metalErrorDetails(
                (std::string("Loading metallib '") + KINETIS_METALLIB_PATH + "'").c_str(), error));
        }

        auto vertexFunctionName = NS::String::string("Kinetis_Vertex", NS::UTF8StringEncoding);
        auto vertexFunction = NS::TransferPtr(library->newFunction(vertexFunctionName, nullptr, &error));
        if (!vertexFunction) {
            throw std::runtime_error(metalErrorDetails("Loading vertex function 'Kinetis_Vertex'", error));
        }

        error = nullptr;
        auto fragmentFunctionName = NS::String::string("Kinetis_Fragment", NS::UTF8StringEncoding);
        auto fragmentFunction = NS::TransferPtr(library->newFunction(fragmentFunctionName, nullptr, &error));
        if (!fragmentFunction) {
            throw std::runtime_error(metalErrorDetails("Loading fragment function 'Kinetis_Fragment'", error));
        }

        auto vertexDescriptor = NS::TransferPtr(MTL::VertexDescriptor::alloc()->init());
        auto *position = vertexDescriptor->attributes()->object(0);
        position->setFormat(MTL::VertexFormat::VertexFormatFloat3);
        position->setOffset(offsetof(Vertex, position));
        position->setBufferIndex(0);
        vertexDescriptor->layouts()->object(0)->setStride(sizeof(Vertex));

        auto pipelineDescriptor = NS::TransferPtr(MTL::RenderPipelineDescriptor::alloc()->init());
        pipelineDescriptor->setVertexFunction(vertexFunction.get());
        pipelineDescriptor->setFragmentFunction(fragmentFunction.get());
        pipelineDescriptor->setVertexDescriptor(vertexDescriptor.get());
        pipelineDescriptor->colorAttachments()->object(0)->setPixelFormat(_view->colorPixelFormat());
        pipelineDescriptor->setDepthAttachmentPixelFormat(MTL::PixelFormat::PixelFormatDepth32Float);

        error = nullptr;
        _pipelineState = NS::TransferPtr(device->newRenderPipelineState(pipelineDescriptor.get(), &error));
        if (!_pipelineState) {
            throw std::runtime_error(metalErrorDetails("Creating forward render pipeline state", error));
        }

        auto depthStencilDescriptor = NS::TransferPtr(MTL::DepthStencilDescriptor::alloc()->init());
        depthStencilDescriptor->setDepthCompareFunction(MTL::CompareFunction::CompareFunctionLess);
        depthStencilDescriptor->setDepthWriteEnabled(true);
        _depthStencilState = NS::TransferPtr(device->newDepthStencilState(depthStencilDescriptor.get()));
        if (!_depthStencilState) {
            throw std::runtime_error("ForwardRenderPass initialization failed: could not create the depth-stencil state.");
        }

        _vertexBuffer = NS::TransferPtr(device->newBuffer(
            cubeVertices.data(), sizeof(cubeVertices), MTL::ResourceStorageModeShared));
        if (!_vertexBuffer) {
            throw std::runtime_error(
                "ForwardRenderPass initialization failed: could not create the shared vertex buffer.");
        }

        _indexBuffer = NS::TransferPtr(device->newBuffer(
            cubeIndices.data(), sizeof(cubeIndices), MTL::ResourceStorageModeShared));
        if (!_indexBuffer) {
            throw std::runtime_error(
                "ForwardRenderPass initialization failed: could not create the shared index buffer.");
        }

        resize(_view.get(), _view->drawableSize());
    }

    NS::SharedPtr<MTL::Texture> ForwardRenderPass::createDepthTexture(
        NS::UInteger width, NS::UInteger height) const {
        auto descriptor = NS::TransferPtr(MTL::TextureDescriptor::alloc()->init());
        if (!descriptor) {
            throw std::runtime_error("ForwardRenderPass resize failed: could not create a depth texture descriptor.");
        }

        descriptor->setTextureType(MTL::TextureType::TextureType2D);
        descriptor->setPixelFormat(MTL::PixelFormat::PixelFormatDepth32Float);
        descriptor->setWidth(width);
        descriptor->setHeight(height);
        descriptor->setStorageMode(MTL::StorageMode::StorageModePrivate);
        descriptor->setUsage(MTL::TextureUsageRenderTarget);

        auto texture = NS::TransferPtr(_view->device()->newTexture(descriptor.get()));
        if (!texture) {
            throw std::runtime_error("ForwardRenderPass resize failed: could not create the depth texture.");
        }
        return texture;
    }

    void ForwardRenderPass::resize(MTK::View *, CGSize size) {
        if (size.width <= 0.0 || size.height <= 0.0) {
            return;
        }

        const auto width = static_cast<NS::UInteger>(size.width);
        const auto height = static_cast<NS::UInteger>(size.height);
        if (width == 0 || height == 0) {
            return;
        }
        if (_depthTexture && width == _depthWidth && height == _depthHeight) {
            return;
        }

        auto depthTexture = createDepthTexture(width, height);
        _depthTexture = std::move(depthTexture);
        _depthWidth = width;
        _depthHeight = height;
    }

    void ForwardRenderPass::configureRenderPass(MTL::RenderPassDescriptor *descriptor) {
        if (!_depthTexture) {
            throw std::runtime_error("ForwardRenderPass cannot configure a render pass without a depth texture.");
        }

        auto *depthAttachment = descriptor->depthAttachment();
        depthAttachment->setTexture(_depthTexture.get());
        depthAttachment->setLoadAction(MTL::LoadAction::LoadActionClear);
        depthAttachment->setStoreAction(MTL::StoreAction::StoreActionDontCare);
        depthAttachment->setClearDepth(1.0);
    }

    void ForwardRenderPass::draw(MTL::RenderCommandEncoder *encoder, const RenderItem &item,
                                 const Matrix4x4 &viewProjection) {
        encoder->setRenderPipelineState(_pipelineState.get());
        encoder->setDepthStencilState(_depthStencilState.get());
        encoder->setCullMode(MTL::CullMode::CullModeNone);
        encoder->setVertexBuffer(_vertexBuffer.get(), 0, 0);
        const auto modelViewProjection = multiply(viewProjection, item.modelTransform);
        encoder->setVertexBytes(&modelViewProjection, sizeof(modelViewProjection), 1);
        encoder->setFragmentBytes(&item.color, sizeof(item.color), 0);
        encoder->drawIndexedPrimitives(
            MTL::PrimitiveType::PrimitiveTypeTriangle,
            static_cast<NS::UInteger>(cubeIndices.size()),
            MTL::IndexType::IndexTypeUInt16,
            _indexBuffer.get(),
            0);
    }

} // kinetis