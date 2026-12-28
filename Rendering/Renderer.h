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
    explicit Renderer(MTL::Device *pDevice, MTL::PixelFormat cpf, CGSize size);

    ~Renderer() = default;

    void resize(CGSize size);

    /*
     *    TODO:
     */
    void draw(MTK::View *pView, std::span<const RenderItem> items,
              const Matrix4x4 &viewProjection);

    void update(){};

  private:
    NS::SharedPtr<MTL::CommandQueue> _commandQueue;

    ForwardRenderPass _forwardRenderPass;
  };
}
