//
// Created by Hayden Chalin on 11/3/26.
//

#include "KinetisAppDelegate.h"
#include "../View/KinetisViewDelegate.h"


namespace kinetis
{
    /**
     *      This function gets called automatically, and acts as the applicaitons constructor
     */
    void KinetisAppDelegate::applicationDidFinishLaunching(NS::Notification* pNotification)
    {
    }

    void KinetisAppDelegate::applicationWillFinishLaunching(NS::Notification* pNotification)
    {
        std::cout << "KinetisAppDelegate::applicationWillFinishLaunching" << std::endl;
        //* Define the frame size
        constexpr CGRect frame = {.origin = {100.0, 100.0}, .size = {1024, 1024}};

        auto style = NS::WindowStyleMaskTitled |
            NS::WindowStyleMaskClosable |
            NS::WindowStyleMaskMiniaturizable |
            NS::WindowStyleMaskResizable;

        //  Window
        _window = NS::TransferPtr( NS::Window::alloc()->init(
            frame,
            style,
            NS::BackingStoreBuffered,
            false));

        //* Create Device
        _device = NS::TransferPtr(MTL::CreateSystemDefaultDevice());

        //* Create base Metal View, set clear color, and pixel format
        _view = NS::TransferPtr(MTK::View::alloc()->init(frame, _device.get()));
        _view->setClearColor(MTL::ClearColor::Make(0.0, 0.5, 0.5, 1.0));
        _view->setColorPixelFormat(MTL::PixelFormat::PixelFormatBGRA8Unorm_sRGB);
        _view->setDepthStencilPixelFormat(MTL::PixelFormat::PixelFormatInvalid);

        //* Create renderer
        _renderer = std::make_unique<Renderer>(_device.get(), _view->colorPixelFormat(), _view->drawableSize());

        //* create and assign view delegate to view
        _viewDelegate = std::make_unique<KinetisViewDelegate>( _renderer.get(), _simulation, _scene,
                                                              _view.get());
        _view->setDelegate(_viewDelegate.get());

        _window->setContentView(_view.get());
        _window->setTitle(NS::String::string("Kinetis - A Metal based physics engine.", NS::UTF8StringEncoding));

        _window->makeKeyAndOrderFront(nullptr);

        auto* pApp = reinterpret_cast<NS::Application*>(pNotification->object());
        pApp->activateIgnoringOtherApps(true);

#if 0   // Dont compile
        auto* pApp = reinterpret_cast<NS::Application*>(pNotification->object());
        pApp->setActivationPolicy(NS::ActivationPolicy::ActivationPolicyRegular);
#endif
    }

    bool KinetisAppDelegate::applicationShouldTerminateAfterLastWindowClosed(NS::Application* pSender)
    {
        std::cout << "KinetisAppDelegate::applicationShouldTerminateAfterLastWindowClosed" << std::endl;
        return true;
    }
}
