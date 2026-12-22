//
// Created by Hayden Chalin on 11/15/26.
//

#pragma once

#include <utility>
#include <Metal/Metal.hpp>
#include <MetalKit/MetalKit.hpp>
#include "../Rendering/RenderItem.h"
#include "../Rendering/Transform.h"


/**
 * @class RenderPass
 * @brief Pure ABC, derive from this class when creating a new Render Pass
 *  Not every render pass ne
 * This is an interface
 */
namespace kinetis {
    class RenderPass {
    public:
        virtual ~RenderPass() = default;

        virtual void resize(MTK::View *view, CGSize size) = 0;

        virtual void configureRenderPass(MTL::RenderPassDescriptor *descriptor) {}

        virtual void draw(MTL::RenderCommandEncoder *encoder, const RenderItem &item,
                          const Matrix4x4 &viewProjection) = 0;

    private:

    protected:
        // Constructor
        explicit RenderPass(NS::SharedPtr<MTK::View> view) : _view(std::move(view)) {
        };
        NS::SharedPtr<MTK::View> _view;
        const std::string label;
    };
}
