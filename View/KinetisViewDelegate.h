//
// Created by Hayden Chalin on 11/3/26.
//

#pragma once
#include <memory>
#include <chrono>
#include <MetalKit/MetalKit.hpp>

// File includes
#include "Scheduler.h"
#include "MetalKit/MTKView.hpp"
#include "../Rendering/Camera.h"
#include "../Rendering/Renderer.h"
#include "Scene/Scene.h"
#include "Simulation/Simulation.h"


namespace kinetis {
  class KinetisViewDelegate : public MTK::ViewDelegate {
  public:
    KinetisViewDelegate(kinetis::Renderer *pRenderer, kinetis::Simulation &sim, kinetis::Scene &scene,  MTK::View *view);

    ~KinetisViewDelegate() override = default;

    void drawableSizeWillChange(MTK::View *pView, CGSize size) override;

    void drawInMTKView(class MTK::View *pView) override;



  private:
    kinetis::Renderer *_pRenderer;
    kinetis::Simulation &_simulation;
    kinetis::Scene &_scene;
    Camera _camera;

    // This schedular is in charge of controlling the render loop between the physics and render engine
    kinetis::Scheduler _scheduler;
  };
}
