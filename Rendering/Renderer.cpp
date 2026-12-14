//
// Created by Hayden Chalin on 11/5/26.
//

#include "Renderer.h"

namespace kinetis {
    Renderer::Renderer(MTL::Device *pDevice,NS::SharedPtr<MTK::View> view) : _pDevice(pDevice),
                                               _commandQueue(NS::TransferPtr(_pDevice->newCommandQueue())),
                                               _forwardRenderPass(view)
    {

    }

    Renderer::~Renderer() {

    }

    void Renderer::draw(MTK::View *pView, const Matrix4x4 &modelTransform) {
        //* Auto Release Pool, no need to call release()
        auto pool = NS::TransferPtr(NS::AutoreleasePool::alloc()->init());

        //* Get the current render pass from view
        const auto drawableSize = pView->drawableSize();
        if (drawableSize.width <= 0.0 || drawableSize.height <= 0.0) return;

        _forwardRenderPass.resize(pView, drawableSize);
        auto *renderPass = pView->currentRenderPassDescriptor();
        if (!renderPass) return;
        _forwardRenderPass.configureRenderPass(renderPass);

        auto *drawable = pView->currentDrawable();
        if (!drawable) return;

        //* Command Buffer
        auto *commandBuffer = _commandQueue->commandBuffer();
        if (!commandBuffer) return;

        auto *pEncoder = commandBuffer->renderCommandEncoder(renderPass);
        if (!pEncoder) return;

        //* Encode Commands
        _forwardRenderPass.draw(pEncoder, modelTransform);

        //* Stop Encoding
        pEncoder->endEncoding();

        //* Present and Commit
        commandBuffer->presentDrawable(drawable);
        commandBuffer->commit();
    }
}
