//
// Created by Hayden Chalin on 11/24/26.
//

#include "ForwardRenderPass.h"
#include "../Rendering/Vertex.h"
#include "../Rendering/Transform.h"

#include <array>
#include <cstddef>
#include <cmath>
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

        struct Vector3 {
            float x;
            float y;
            float z;
        };

        Vector3 subtract(Vector3 lhs, Vector3 rhs) {
            return {lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z};
        }

        Vector3 cross(Vector3 lhs, Vector3 rhs) {
            return {
                lhs.y * rhs.z - lhs.z * rhs.y,
                lhs.z * rhs.x - lhs.x * rhs.z,
                lhs.x * rhs.y - lhs.y * rhs.x,
            };
        }

        float dot(Vector3 lhs, Vector3 rhs) {
            return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
        }

        Vector3 normalize(Vector3 value) {
            const auto length = std::sqrt(dot(value, value));
            return {value.x / length, value.y / length, value.z / length};
        }

        Matrix4x4 multiply(const Matrix4x4 &lhs, const Matrix4x4 &rhs) {
            Matrix4x4 result{};
            for (std::size_t column = 0; column < 4; ++column) {
                for (std::size_t row = 0; row < 4; ++row) {
                    for (std::size_t inner = 0; inner < 4; ++inner) {
                        result.columns[column][row] +=
                            lhs.columns[inner][row] * rhs.columns[column][inner];
                    }
                }
            }
            return result;
        }

        Matrix4x4 makeViewProjection(CGSize drawableSize) {
            if (drawableSize.width <= 0.0 || drawableSize.height <= 0.0) {
                return {};
            }

            const Vector3 eye{3.8F, -5.0F, 3.0F};
            const auto forward = normalize(subtract({0.0F, 0.0F, 0.0F}, eye));
            const auto right = normalize(cross(forward, {0.0F, 0.0F, 1.0F}));
            const auto up = cross(right, forward);

            Matrix4x4 view{};
            view.columns[0][0] = right.x;
            view.columns[0][1] = up.x;
            view.columns[0][2] = -forward.x;
            view.columns[1][0] = right.y;
            view.columns[1][1] = up.y;
            view.columns[1][2] = -forward.y;
            view.columns[2][0] = right.z;
            view.columns[2][1] = up.z;
            view.columns[2][2] = -forward.z;
            view.columns[3][0] = -dot(right, eye);
            view.columns[3][1] = -dot(up, eye);
            view.columns[3][2] = dot(forward, eye);
            view.columns[3][3] = 1.0F;

            constexpr float nearPlane = 0.1F;
            constexpr float farPlane = 100.0F;
            constexpr float fieldOfView = 1.0471975512F;
            const auto aspect = static_cast<float>(drawableSize.width / drawableSize.height);
            const auto scale = 1.0F / std::tan(fieldOfView * 0.5F);
            Matrix4x4 projection{};
            projection.columns[0][0] = scale / aspect;
            projection.columns[1][1] = scale;
            projection.columns[2][2] = farPlane / (nearPlane - farPlane);
            projection.columns[2][3] = -1.0F;
            projection.columns[3][2] =
                (nearPlane * farPlane) / (nearPlane - farPlane);

            return multiply(projection, view);
        }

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

    ForwardRenderPass::ForwardRenderPass(NS::SharedPtr<MTK::View> view): RenderPass(view) {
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

    }

    void ForwardRenderPass::resize(MTK::View *view, CGSize size) {
        if (size.width <= 0.0 || size.height <= 0.0) {
            return;
        }

        const auto width = static_cast<NS::UInteger>(size.width);
        const auto height = static_cast<NS::UInteger>(size.height);
        if (_depthTexture && width == _depthWidth && height == _depthHeight) {
            return;
        }

        auto descriptor = NS::TransferPtr(MTL::TextureDescriptor::alloc()->init());
        descriptor->setTextureType(MTL::TextureType::TextureType2D);
        descriptor->setPixelFormat(MTL::PixelFormat::PixelFormatDepth32Float);
        descriptor->setWidth(width);
        descriptor->setHeight(height);
        descriptor->setStorageMode(MTL::StorageMode::StorageModePrivate);
        descriptor->setUsage(MTL::TextureUsageRenderTarget);

        auto depthTexture = NS::TransferPtr(_view->device()->newTexture(descriptor.get()));
        if (!depthTexture) {
            throw std::runtime_error("ForwardRenderPass resize failed: could not create the depth texture.");
        }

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

    void ForwardRenderPass::draw(MTL::RenderCommandEncoder *encoder, const Matrix4x4 &modelTransform) {
        encoder->setRenderPipelineState(_pipelineState.get());
        encoder->setDepthStencilState(_depthStencilState.get());
        encoder->setCullMode(MTL::CullMode::CullModeNone);
        encoder->setVertexBuffer(_vertexBuffer.get(), 0, 0);
        const auto viewProjection = makeViewProjection(_view->drawableSize());
        const auto modelViewProjection = multiply(viewProjection, modelTransform);
        encoder->setVertexBytes(&modelViewProjection, sizeof(modelViewProjection), 1);
        encoder->drawIndexedPrimitives(
            MTL::PrimitiveType::PrimitiveTypeTriangle,
            static_cast<NS::UInteger>(cubeIndices.size()),
            MTL::IndexType::IndexTypeUInt16,
            _indexBuffer.get(),
            0);
    }

} // kinetis