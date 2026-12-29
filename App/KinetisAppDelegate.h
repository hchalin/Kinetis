//
// Created by Hayden Chalin on 11/3/26.
//

#pragma once

#include <AppKit/AppKit.hpp>
#include <Metal/Metal.hpp>
#include <MetalKit/MetalKit.hpp>
#include <memory>

#include "../View/KinetisViewDelegate.h"
#include "Scene/Scene.h"
#include "Simulation/Simulation.h"


/**
 *      This is the application 'controller'
 */
namespace kinetis
{
    class KinetisAppDelegate : public NS::ApplicationDelegate
    {
    public:
        ~KinetisAppDelegate() override = default;

        void applicationDidFinishLaunching(NS::Notification* pNotification) override;

        void applicationWillFinishLaunching(NS::Notification* pNotification) override;

        bool applicationShouldTerminateAfterLastWindowClosed(NS::Application* pSender) override;

    private:

        NS::SharedPtr<NS::Window>                   _window;

        NS::SharedPtr<MTK::View>                    _view;

        NS::SharedPtr<MTL::Device>                  _device;

        std::unique_ptr<Renderer>                   _renderer;

        kinetis::Simulation                         _simulation;

        kinetis::Scene                              _scene;

        std::unique_ptr<KinetisViewDelegate>        _viewDelegate;
    };
}
