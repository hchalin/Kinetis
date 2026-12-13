//
// Created by Hayden Chalin on 11/24/26.
//

#include "ForwardRenderPass.h"

namespace kinetis {
    ForwardRenderPass::ForwardRenderPass(NS::SharedPtr<MTK::View> view): RenderPass(view) {

    }



    void ForwardRenderPass::draw(MTL::CommandBuffer *, Scene &scene, Uniforms &uniforms, Params &params) {

    };

} // kinetis