//
// Created by Hayden Chalin on 11/3/26.
//


#include "KinetisViewDelegate.h"

#include <array>

namespace kinetis {
    KinetisViewDelegate::KinetisViewDelegate(MTL::Device *pDevice, Simulation &sim,Scene &scene, MTK::View *view)
        : MTK::ViewDelegate(),
          _pRenderer(std::make_unique<Renderer>(pDevice, view->colorPixelFormat(), view->drawableSize())),
          _simulation(sim), _scene(scene), _scheduler(sim) {
        const auto drawableSize = view->drawableSize();
        if (drawableSize.width > 0.0 && drawableSize.height > 0.0) {
            _camera.setAspectRatio(
                static_cast<float>(drawableSize.width / drawableSize.height));
        }
        _simulation.initializeDemoScene();
        _scene.createDefaultScene(_simulation);
    }


    void KinetisViewDelegate::drawableSizeWillChange(MTK::View *pView, CGSize size) {
        if (size.width > 0.0 && size.height > 0.0) {
            _camera.setAspectRatio(static_cast<float>(size.width / size.height));
        }
        _pRenderer->resize(size);
    }

    void KinetisViewDelegate::drawInMTKView(MTK::View *pView)
    {
      _scheduler.timeStep();
      _scene.update(_simulation);

      const auto renderItems = _scene.renderItems();

      const auto viewProjection = _camera.viewProjectionMatrix();
      _pRenderer->draw(pView, renderItems, viewProjection);
    }
}
