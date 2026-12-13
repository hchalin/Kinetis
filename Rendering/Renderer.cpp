//
// Created by Hayden Chalin on 11/5/26.
//

#include "Renderer.h"

#include <stdexcept>

namespace kinetis {
    Renderer::Renderer(MTL::Device *pDevice, NS::SharedPtr<MTK::View> view)
        : _pDevice(pDevice),
          _commandQueue(NS::TransferPtr(pDevice ? pDevice->newCommandQueue() : nullptr)),
          _forwardRenderPass(view) {
        if (!_pDevice) {
            throw std::invalid_argument("Renderer requires a Metal device.");
        }
        if (!_commandQueue) {
            throw std::runtime_error("Unable to create the Metal command queue.");
        }
    }

    Renderer::~Renderer() = default;

    void Renderer::draw(MTK::View *pView) {
        if (!pView) {
            return;
        }

        auto pool = NS::TransferPtr(NS::AutoreleasePool::alloc()->init());

        auto *drawable = pView->currentDrawable();
        if (!drawable) {
            return;
        }
        auto *commandBuffer = _commandQueue->commandBuffer();
        if (!commandBuffer) {
            return;
        }

        _forwardRenderPass.draw(commandBuffer);
        commandBuffer->presentDrawable(drawable);
        commandBuffer->commit();
    }
}
