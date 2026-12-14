//
// Created by Hayden Chalin on 11/15/26.
//

#pragma once

#include <Metal/Metal.hpp>
#include <MetalKit/MetalKit.hpp>
#include "../Rendering/Transform.h"


/**
 * @class RenderPass
 * @brief Pure ABC, derive from this class when creating a new Render Pass
 *
 * This is an interface
 */
namespace kinetis {
    class RenderPass {
    public:
        virtual ~RenderPass() = default;

        virtual void resize(MTK::View *view, CGSize size) = 0;

        virtual void configureRenderPass(MTL::RenderPassDescriptor *descriptor) {}

        virtual void draw(MTL::RenderCommandEncoder *encoder, const Matrix4x4 &modelTransform) = 0;

    private:

    protected:
        // Constructor
        explicit RenderPass(NS::SharedPtr<MTK::View> view) : _view(view) {
        };
        NS::SharedPtr<MTK::View> _view;
        const std::string label;
    };
}
