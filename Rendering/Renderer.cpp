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

    void Renderer::draw(MTK::View *pView) {
        if (!pView) return;

        //* Auto Release Pool, no need to call release()
        auto pool = NS::TransferPtr(NS::AutoreleasePool::alloc()->init());

        auto *drawable = pView->currentDrawable();
        if (!drawable) return;

        //* Command Buffer
        auto *commandBuffer = _commandQueue->commandBuffer();
        if (!commandBuffer) return;

        _forwardRenderPass.draw(commandBuffer);

        //* Present and Commit
        commandBuffer->presentDrawable(drawable);
        commandBuffer->commit();
    }
}
