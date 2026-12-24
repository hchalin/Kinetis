//
// Created by Hayden Chalin on 11/5/26.
//

#include "Renderer.h"

#include <utility>

namespace kinetis {
  Renderer::Renderer(MTL::Device *pDevice, NS::SharedPtr<MTK::View> view) : _pDevice(pDevice),
                                                                            _view(view),
                                                                            _commandQueue(
                                                                              NS::TransferPtr(
                                                                                _pDevice->newCommandQueue())),
                                                                            _forwardRenderPass(_pDevice, view->colorPixelFormat(),
                                                                              _view->drawableSize())
    {
      // Disable automatic depth texture management by MTK::View, we're creating our own
      _view->setDepthStencilPixelFormat(MTL::PixelFormat::PixelFormatInvalid);
    _forwardRenderPass.resize(_view->drawableSize());

    }

    Renderer::~Renderer() {

    }

    void Renderer::resize(MTK::View *view, CGSize size) {
     _forwardRenderPass.resize(size);
    }

    void Renderer::draw(MTK::View *pView, std::span<const RenderItem> items,
                        const Matrix4x4 &viewProjection) {
        //* Auto Release Pool, no need to call release()
        auto pool = NS::TransferPtr(NS::AutoreleasePool::alloc()->init());

        //* Get the current render pass from view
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
        for (const auto &item : items) {
            _forwardRenderPass.draw(pEncoder, item, viewProjection);
        }

        //* Stop Encoding
        pEncoder->endEncoding();

        //* Present and Commit
        commandBuffer->presentDrawable(drawable);
        commandBuffer->commit();
    }
}
