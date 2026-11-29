//
// Created by Hayden Chalin on 11/3/26.
//


#include "KinetisViewDelegate.h"

namespace kinetis {
    KinetisViewDelegate::KinetisViewDelegate(MTL::Device *pDevice, Simulation &sim, NS::SharedPtr<MTK::View> view)
        : MTK::ViewDelegate(),
          _pRenderer(std::make_unique<Renderer>(pDevice, view)),
          _simulation(sim), _scheduler(sim) {
    }

    KinetisViewDelegate::~KinetisViewDelegate() {
    }

    void KinetisViewDelegate::drawableSizeWillChange(MTK::View *pView, CGSize size) {
    }

    void KinetisViewDelegate::drawInMTKView(MTK::View *pView) {
        _scheduler.timeStep();

        _pRenderer->draw(pView);
    }
}
