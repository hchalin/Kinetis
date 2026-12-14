//
// Created by Hayden Chalin on 11/3/26.
//


#include "KinetisViewDelegate.h"

namespace kinetis {
    KinetisViewDelegate::KinetisViewDelegate(MTL::Device *pDevice, Simulation &sim, NS::SharedPtr<MTK::View> view)
        : MTK::ViewDelegate(),
          _pRenderer(std::make_unique<Renderer>(pDevice, view)),
          _simulation(sim), _scheduler(sim) {
        _simulation.initializeDemoScene();
    }

    KinetisViewDelegate::~KinetisViewDelegate() {
    }

    void KinetisViewDelegate::drawableSizeWillChange(MTK::View *pView, CGSize size) {
    }

    void KinetisViewDelegate::drawInMTKView(MTK::View *pView) {
        _scheduler.timeStep();

        const auto &body = _simulation.fallingBody();
        const auto &position = body.GetPos();
        const auto &orientation = body.GetRot();
        const auto modelTransform = makeModelMatrix(
            {static_cast<float>(position.x()), static_cast<float>(position.y()),
             static_cast<float>(position.z())},
            {static_cast<float>(orientation.e0()), static_cast<float>(orientation.e1()),
             static_cast<float>(orientation.e2()), static_cast<float>(orientation.e3())});
        _pRenderer->draw(pView, modelTransform);
    }
}
