//
// Created by Hayden Chalin on 11/24/26.
//

#include "ForwardRenderPass.h"

#include <stdexcept>

namespace kinetis {
    namespace {
        struct Vertex {
            float position[4];
        };

        constexpr Vertex triangleVertices[] = {
            {{-0.65f, -0.55f, 0.5f, 1.0f}},
            {{0.65f, -0.55f, 0.5f, 1.0f}},
            {{0.0f, 0.65f, 0.5f, 1.0f}},
        };

        std::string metalErrorMessage(const char *operation, NS::Error *error) {
            const auto *description = error ? error->localizedDescription() : nullptr;
            const char *details = description ? description->utf8String() : nullptr;
            return std::string(operation) + ": " + (details ? details : "unknown Metal error");
        }
    }

    ForwardRenderPass::ForwardRenderPass(NS::SharedPtr<MTK::View> view) : RenderPass(view) {
        if (!view.get()) {
            throw std::invalid_argument("ForwardRenderPass requires a Metal view.");
        }

        auto *device = view->device();
        if (!device) {
            throw std::runtime_error("ForwardRenderPass requires a Metal device.");
        }

        view->setDepthStencilPixelFormat(MTL::PixelFormat::PixelFormatDepth32Float);
        view->setClearDepth(1.0);

        using NS::StringEncoding::UTF8StringEncoding;
        auto *libraryURL = NS::URL::fileURLWithPath(
            NS::String::string(KINETIS_METALLIB_PATH, UTF8StringEncoding));
        NS::Error *error = nullptr;
        auto shaderLibrary = NS::TransferPtr(device->newLibrary(libraryURL, &error));
        if (!shaderLibrary) {
            throw std::runtime_error(metalErrorMessage("Unable to load Kinetis.metallib", error));
        }

        auto vertexFunction = NS::TransferPtr(
            shaderLibrary->newFunction(NS::String::string("Kinetis_Vertex", UTF8StringEncoding)));
        if (!vertexFunction) {
            throw std::runtime_error("Kinetis.metallib is missing the Kinetis_Vertex function.");
        }

        auto fragmentFunction = NS::TransferPtr(
            shaderLibrary->newFunction(NS::String::string("Kinetis_Fragment", UTF8StringEncoding)));
        if (!fragmentFunction) {
            throw std::runtime_error("Kinetis.metallib is missing the Kinetis_Fragment function.");
        }

        auto vertexDescriptor = NS::TransferPtr(MTL::VertexDescriptor::alloc()->init());
        auto *positionAttribute = vertexDescriptor->attributes()->object(0);
        positionAttribute->setFormat(MTL::VertexFormat::VertexFormatFloat4);
        positionAttribute->setOffset(0);
        positionAttribute->setBufferIndex(0);

        auto *vertexLayout = vertexDescriptor->layouts()->object(0);
        vertexLayout->setStride(sizeof(Vertex));
        vertexLayout->setStepFunction(MTL::VertexStepFunction::VertexStepFunctionPerVertex);

        auto pipelineDescriptor = NS::TransferPtr(MTL::RenderPipelineDescriptor::alloc()->init());
        pipelineDescriptor->setVertexFunction(vertexFunction.get());
        pipelineDescriptor->setFragmentFunction(fragmentFunction.get());
        pipelineDescriptor->setVertexDescriptor(vertexDescriptor.get());
        pipelineDescriptor->setLabel(NS::String::string(label.c_str(), UTF8StringEncoding));
        pipelineDescriptor->colorAttachments()->object(0)->setPixelFormat(view->colorPixelFormat());
        pipelineDescriptor->setDepthAttachmentPixelFormat(MTL::PixelFormat::PixelFormatDepth32Float);

        _pipelineState = NS::TransferPtr(device->newRenderPipelineState(pipelineDescriptor.get(), &error));
        if (!_pipelineState) {
            throw std::runtime_error(metalErrorMessage("Unable to create the forward render pipeline", error));
        }

        auto depthDescriptor = NS::TransferPtr(MTL::DepthStencilDescriptor::alloc()->init());
        depthDescriptor->setDepthCompareFunction(MTL::CompareFunction::CompareFunctionLess);
        depthDescriptor->setDepthWriteEnabled(true);
        _depthStencilState = NS::TransferPtr(device->newDepthStencilState(depthDescriptor.get()));
        if (!_depthStencilState) {
            throw std::runtime_error("Unable to create the forward render depth state.");
        }

        _vertexBuffer = NS::TransferPtr(device->newBuffer(
            triangleVertices, sizeof(triangleVertices), MTL::ResourceStorageModeShared));
        if (!_vertexBuffer) {
            throw std::runtime_error("Unable to create the forward render vertex buffer.");
        }
    }

    void ForwardRenderPass::draw(
        MTL::CommandBuffer *commandBuffer, Scene &, Uniforms &, Params &) {
        draw(commandBuffer);
    }

    void ForwardRenderPass::draw(MTL::CommandBuffer *commandBuffer) {
        if (!commandBuffer || !_view.get()) {
            return;
        }

        auto *renderPassDescriptor = _view->currentRenderPassDescriptor();
        if (!renderPassDescriptor) {
            return;
        }

        auto *encoder = commandBuffer->renderCommandEncoder(renderPassDescriptor);
        if (!encoder) {
            return;
        }

        encoder->setRenderPipelineState(_pipelineState.get());
        encoder->setDepthStencilState(_depthStencilState.get());
        encoder->setVertexBuffer(_vertexBuffer.get(), 0, 0);
        encoder->drawPrimitives(MTL::PrimitiveType::PrimitiveTypeTriangle, 0, 3);
        encoder->endEncoding();
    }

} // kinetis