//
// Created by Hayden Chalin on 11/24/26.
//

#pragma once

#include "RenderPass.h"
#include "../Rendering/RenderItem.h"

namespace kinetis {
    class ForwardRenderPass final : public RenderPass {
    public:
        ForwardRenderPass(MTL::Device *device, NS::SharedPtr<MTK::View> view);
        const std::string label = "Forward Render Pass";
        /**
         *      Add the following:
         *      ShadowTexture
         *      RP Descriptor
         *      Pipeline state
         */
        void draw(MTL::RenderCommandEncoder *encoder, const RenderItem &item,
                  const Matrix4x4 &viewProjection) override;
        void resize(MTK::View *view, CGSize size) override;
        void configureRenderPass(MTL::RenderPassDescriptor *descriptor) override;

    private:
        NS::SharedPtr<MTL::Texture> createDepthTexture(NS::UInteger width, NS::UInteger height) const;

        NS::SharedPtr<MTL::RenderPipelineState> _pipelineState;
        NS::SharedPtr<MTL::Buffer> _vertexBuffer;
        NS::SharedPtr<MTL::Buffer> _indexBuffer;
        NS::SharedPtr<MTL::Texture> _depthTexture;
        NS::SharedPtr<MTL::DepthStencilState> _depthStencilState;
        NS::SharedPtr<MTL::Device> _device;
        NS::UInteger _depthWidth = 0;
        NS::UInteger _depthHeight = 0;
    };
} // kinetis