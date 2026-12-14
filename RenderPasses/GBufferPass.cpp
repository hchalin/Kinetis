//
// Created by Hayden Chalin on 11/15/26.
//

#include "GBufferPass.h"

namespace kinetis {

GBufferPass::GBufferPass(MTK::View& view) : RenderPass(view),
    _label("G-Buffer Render Pass")
{

}
void GBufferPass::resize(MTK::View* view, CGSize size) {

}

void GBufferPass::draw(MTL::RenderCommandEncoder* encoder, const RenderItem& item,
                       const Matrix4x4& viewProjection) {

}


}
