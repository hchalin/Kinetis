//
// Created by Hayden Chalin on 11/3/26.
//


#include "KinetisViewDelegate.h"

#include <array>

namespace kinetis {
    KinetisViewDelegate::KinetisViewDelegate(MTL::Device *pDevice, Simulation &sim, NS::SharedPtr<MTK::View> view)
        : MTK::ViewDelegate(),
          _pRenderer(std::make_unique<Renderer>(pDevice, view->colorPixelFormat(), view->drawableSize())),
          _simulation(sim), _scheduler(sim) {
        const auto drawableSize = view->drawableSize();
        if (drawableSize.width > 0.0 && drawableSize.height > 0.0) {
            _camera.setAspectRatio(
                static_cast<float>(drawableSize.width / drawableSize.height));
        }
        _simulation.initializeDemoScene();
    }

    KinetisViewDelegate::~KinetisViewDelegate() {
    }

    void KinetisViewDelegate::drawableSizeWillChange(MTK::View *pView, CGSize size) {
        if (size.width > 0.0 && size.height > 0.0) {
            _camera.setAspectRatio(static_cast<float>(size.width / size.height));
        }
        _pRenderer->resize(pView, size);
    }

    void KinetisViewDelegate::drawInMTKView(MTK::View *pView) {
        _scheduler.timeStep();

        //TODO: All of this should be pulled away from the view delegate into a scene
        const auto &body = _simulation.fallingBody();
        const auto &body2 = _simulation.fallingBody2();

        const auto &position = body.GetPos();
        const auto &position2 = body2.GetPos();
        const auto &orientation = body.GetRot();
        const auto &orientation2 = body2.GetRot();
        // First cube
        const auto cubeTransform = makeModelMatrix(
            {static_cast<float>(position.x()), static_cast<float>(position.y()),
             static_cast<float>(position.z())},
            {static_cast<float>(orientation.e0()), static_cast<float>(orientation.e1()),
             static_cast<float>(orientation.e2()), static_cast<float>(orientation.e3())});
        // Second cube
        const auto cubeTransform2 = makeModelMatrix(
      {static_cast<float>(position2.x()), static_cast<float>(position2.y()),
       static_cast<float>(position2.z())},
      {static_cast<float>(orientation2.e0()), static_cast<float>(orientation2.e1()),
       static_cast<float>(orientation2.e2()), static_cast<float>(orientation2.e3())});

        const auto &floor = _simulation.floorBody();
        const auto &floorPosition = floor.GetPos();
        const auto &floorOrientation = floor.GetRot();
        const auto &floorDimensions = _simulation.floorDimensions();
        const auto floorTransform = makeModelMatrix(
            {static_cast<float>(floorPosition.x()), static_cast<float>(floorPosition.y()),
             static_cast<float>(floorPosition.z())},
            {static_cast<float>(floorOrientation.e0()), static_cast<float>(floorOrientation.e1()),
             static_cast<float>(floorOrientation.e2()), static_cast<float>(floorOrientation.e3())},
            {static_cast<float>(floorDimensions.x()), static_cast<float>(floorDimensions.y()),
             static_cast<float>(floorDimensions.z())});
        const std::array items{
            RenderItem{cubeTransform, {0.9F, 0.15F, 0.1F, 1.0F}},
            RenderItem{cubeTransform2, {0.3F, 0.15F, 0.1F, 1.0F}},
            RenderItem{floorTransform, {0.2F, 0.65F, 0.3F, 1.0F}},
        };
        const auto drawableSize = pView->drawableSize();
        if (drawableSize.width > 0.0 && drawableSize.height > 0.0) {
            _camera.setAspectRatio(
                static_cast<float>(drawableSize.width / drawableSize.height));
        }
        const auto viewProjection = _camera.viewProjectionMatrix();
        _pRenderer->draw(pView, items, viewProjection);
    }
}
