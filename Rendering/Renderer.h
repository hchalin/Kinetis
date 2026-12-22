//
// Created by Hayden Chalin on 11/5/26.
//

#pragma once

#include <Metal/Metal.hpp>
#include <MetalKit/MetalKit.hpp>
#include <span>

#include "RenderItem.h"
#include "Transform.h"
#include "RenderPasses/ForwardRenderPass.h"

namespace kinetis {
  class Renderer final {
  public:
    explicit Renderer(MTL::Device *pDevice, NS::SharedPtr<MTK::View> view);

    ~Renderer();

    void resize(MTK::View *view, CGSize size);

    void draw(MTK::View *pView, std::span<const RenderItem> items,
              const Matrix4x4 &viewProjection);

  private:
    MTL::Device *_pDevice;
    NS::SharedPtr<MTK::View> _view;
    NS::SharedPtr<MTL::CommandQueue> _commandQueue;

    ForwardRenderPass _forwardRenderPass;
  };
}
