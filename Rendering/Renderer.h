//
// Created by Hayden Chalin on 11/5/26.
//

#pragma once

#include <Metal/Metal.hpp>
#include <MetalKit/MetalKit.hpp>
#include "Transform.h"

#include "RenderPasses/ForwardRenderPass.h"

namespace kinetis {
    class Renderer final {
    public:
        explicit Renderer(MTL::Device *pDevice, NS::SharedPtr<MTK::View> view);

        ~Renderer();

        void draw(MTK::View *pView, const Matrix4x4 &modelTransform);

    private:
        MTL::Device *_pDevice;
        NS::SharedPtr<MTL::CommandQueue> _commandQueue;

        ForwardRenderPass _forwardRenderPass;
    };
}
