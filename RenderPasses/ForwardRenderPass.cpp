//
// Created by Hayden Chalin on 11/24/26.
//

#include "ForwardRenderPass.h"

#include <array>
#include <cstddef>
#include <stdexcept>
#include <string>

namespace kinetis {
    namespace {
        // TODO: Move this
        struct Vertex {
            float position[4];
        };

        constexpr std::array<Vertex, 3> triangleVertices{{
            {{-0.5F, -0.5F, 0.0F, 1.0F}},
            {{0.5F, -0.5F, 0.0F, 1.0F}},
            {{0.0F, 0.5F, 0.0F, 1.0F}},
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

    ForwardRenderPass::ForwardRenderPass(NS::SharedPtr<MTK::View> view): RenderPass(view) {
        auto *device = _view ? _view->device() : nullptr;
        if (!device) {
            throw std::runtime_error("ForwardRenderPass initialization failed: the MTK::View has no Metal device.");
        }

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
        position->setFormat(MTL::VertexFormat::VertexFormatFloat4);
        position->setOffset(offsetof(Vertex, position));
        position->setBufferIndex(0);
        vertexDescriptor->layouts()->object(0)->setStride(sizeof(Vertex));

        auto pipelineDescriptor = NS::TransferPtr(MTL::RenderPipelineDescriptor::alloc()->init());
        pipelineDescriptor->setVertexFunction(vertexFunction.get());
        pipelineDescriptor->setFragmentFunction(fragmentFunction.get());
        pipelineDescriptor->setVertexDescriptor(vertexDescriptor.get());
        pipelineDescriptor->colorAttachments()->object(0)->setPixelFormat(_view->colorPixelFormat());

        error = nullptr;
        _pipelineState = NS::TransferPtr(device->newRenderPipelineState(pipelineDescriptor.get(), &error));
        if (!_pipelineState) {
            throw std::runtime_error(metalErrorDetails("Creating forward render pipeline state", error));
        }

        _vertexBuffer = NS::TransferPtr(device->newBuffer(
            triangleVertices.data(), sizeof(triangleVertices), MTL::ResourceStorageModeShared));
        if (!_vertexBuffer) {
            throw std::runtime_error(
                "ForwardRenderPass initialization failed: could not create the shared vertex buffer.");
        }

    }



    void ForwardRenderPass::draw(MTL::RenderCommandEncoder *encoder) {
        encoder->setRenderPipelineState(_pipelineState.get());
        encoder->setVertexBuffer(_vertexBuffer.get(), 0, 0);
        encoder->drawPrimitives(
            MTL::PrimitiveType::PrimitiveTypeTriangle, NS::UInteger{0}, NS::UInteger{3});
    }

} // kinetis