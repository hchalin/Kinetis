//
// Created by Hayden Chalin on 11/24/26.
//

#pragma once

#include "RenderPass.h"

namespace kinetis {
    class ForwardRenderPass final : public RenderPass {
    public:
        ForwardRenderPass(NS::SharedPtr<MTK::View> view);
        const std::string label = "Forward Render Pass";
        /**
         *      Add the following:
         *      ShadowTexture
         *      RP Descriptor
         *      Pipeline state
         */
        void draw(MTL::RenderCommandEncoder *encoder) override;
        void resize(MTK::View *view, CGSize size) override {};

    private:
        NS::SharedPtr<MTL::RenderPipelineState> _pipelineState;
        NS::SharedPtr<MTL::Buffer> _vertexBuffer;
    };
} // kinetis