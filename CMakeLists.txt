cmake_minimum_required(VERSION 3.20)
project(Kinetis LANGUAGES CXX OBJCXX)

if(NOT APPLE)
    message(FATAL_ERROR "Kinetis requires macOS and Apple Metal frameworks.")
endif()

find_program(KINETIS_XCRUN_EXECUTABLE NAMES xcrun)
if(NOT KINETIS_XCRUN_EXECUTABLE)
    message(FATAL_ERROR
        "Kinetis requires Apple's xcrun tool. Install Xcode or the Xcode Command Line Tools "
        "and select an active developer directory with xcode-select.")
endif()

foreach(KINETIS_METAL_TOOL metal metallib)
    execute_process(
        COMMAND "${KINETIS_XCRUN_EXECUTABLE}" --find "${KINETIS_METAL_TOOL}"
        RESULT_VARIABLE KINETIS_METAL_TOOL_RESULT
        OUTPUT_QUIET
        ERROR_VARIABLE KINETIS_METAL_TOOL_ERROR
    )
    if(NOT KINETIS_METAL_TOOL_RESULT EQUAL 0)
        message(FATAL_ERROR
            "Kinetis requires Apple's '${KINETIS_METAL_TOOL}' compiler tool. "
            "Install/select an Xcode version with the macOS Metal toolchain. "
            "xcrun reported: ${KINETIS_METAL_TOOL_ERROR}")
    endif()
endforeach()

set(KINETIS_METAL_CPP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Backend/metal-cpp")
if(NOT EXISTS "${KINETIS_METAL_CPP_DIR}/Metal/Metal.hpp" OR
   NOT EXISTS "${KINETIS_METAL_CPP_DIR}/MetalKit/MetalKit.hpp")
    message(FATAL_ERROR
        "The Metal-cpp submodule is missing or incomplete. Run "
        "'git submodule update --init --recursive' from the repository root.")
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

include(FetchContent)

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.17.0
)

FetchContent_MakeAvailable(googletest)

add_executable(Kinetis
    main.cpp
        App/KinetisAppDelegate.cpp
        App/KinetisAppDelegate.h
        View/KinetisViewDelegate.cpp
        View/KinetisViewDelegate.h
        Backend/MetalCppImplementation.cpp
        Rendering/Renderer.cpp
        Rendering/Renderer.h
        Rendering/Camera.cpp
        Rendering/Camera.h
        Rendering/Transform.cpp
        Rendering/Transform.h
        # Remove for now until we finish forward render pass
#        RenderPasses/GBufferPass.cpp
#        RenderPasses/GBufferPass.h
#        RenderPasses/LightingPass.cpp
#        RenderPasses/LightingPass.h
        RenderPasses/RenderPass.h
        View/Scheduler.cpp
        View/Scheduler.h
        RenderPasses/ForwardRenderPass.cpp
        RenderPasses/ForwardRenderPass.h
        Scene/Scene.cpp
        Scene/Scene.h
        Scene/SceneObject.h
        Rendering/Mesh.cpp
        Rendering/Mesh.h
        Rendering/Color.h
)

find_package(Chrono 10.0.0 EXACT QUIET CONFIG)
if(NOT Chrono_FOUND)
    message(FATAL_ERROR
        "Project Chrono 10.0.0 was not found. Install that version and configure "
        "Kinetis with -DChrono_DIR=/path/to/Chrono/cmake or add its install prefix "
        "to CMAKE_PREFIX_PATH. See README.md for setup instructions.")
endif()
if(NOT TARGET Chrono::Chrono_core)
    message(FATAL_ERROR
        "The discovered Chrono package does not export Chrono::Chrono_core. "
        "Kinetis requires the Chrono 10.0.0 core installation.")
endif()
message(STATUS "Chrono ${CHRONO_VERSION} found at: ${Chrono_DIR}")


########
# Add Simluation as a static library
########
add_library(KinetisSimulation STATIC
        Simulation/Simulation.h
        Simulation/Simulation.cpp
)

target_include_directories(KinetisSimulation PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(KinetisSimulation PUBLIC
    Chrono::Chrono_core
)
########

# Original physics smoke test
add_executable(KinetisPhysicsTest
        Simulation/PhysicsSmokeTest.cpp
)

target_link_libraries(KinetisPhysicsTest PRIVATE
        KinetisSimulation
)

# Google Test executable
add_executable(KinetisUnitTests
        Tests/SimulationTests.cpp
        View/Scheduler.cpp
        Rendering/Camera.cpp
        Rendering/Transform.cpp
)

target_include_directories(KinetisUnitTests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(KinetisUnitTests PRIVATE
        GTest::gtest_main
        KinetisSimulation
)

include(GoogleTest)

gtest_discover_tests(KinetisUnitTests)

# Pre compile shaders
# Process the Shaders directory
add_subdirectory(Shaders)

# Ensure Metal shaders are built with Aluminum
add_dependencies(Kinetis KinetisShaders)

# Provide compiled shader library path to C++
target_compile_definitions(Kinetis PRIVATE
        KINETIS_METALLIB_PATH=\"${KINETIS_METALLIB}\"
)

target_include_directories(Kinetis PRIVATE
        ${KINETIS_METAL_CPP_DIR}
)



target_link_libraries(Kinetis PRIVATE
        "-framework Metal"
        "-framework Foundation"
        "-framework QuartzCore"
        "-framework AppKit"
        "-framework MetalKit"
        "-framework ModelIO"
        KinetisSimulation
)
