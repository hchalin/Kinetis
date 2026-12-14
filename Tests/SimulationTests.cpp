//
// Created by Hayden Chalin on 11/17/26.
//
#include <gtest/gtest.h>
#include "Simulation/Simulation.h"
#include "View/Scheduler.h"
#include "Rendering/Camera.h"
#include "Rendering/Transform.h"
/**
 *  Test that the simulation advances the correct amount of time
 *  Simulation Time: 1.0s
 */
TEST(SimulationTest, AdvancesTimeCorrectly) {
    kinetis::Simulation sim;

    constexpr int steps = 480;
    constexpr double dt = 1.0 / steps;

    for (int i = 0; i < steps; ++i) {
        sim.step(dt);
    }

    EXPECT_NEAR(sim.getSimTime(), 1.0, 1e-10);
}

/**
 *  This test verifies that the simulated position calculation of a falling object matches that of the
 *  arithmatic calculation.
 */
TEST(SimulationTest, FallingBodyPositionTest) {
    const double tolerance = 1.5e-2;

    const chrono::ChVector3d gacc{0.0, 0.0, -9.81};
    kinetis::Simulation sim{gacc};

    // Create a body at 3 meters high
    auto body = std::make_shared<chrono::ChBody>();
    constexpr double startHeight = 3.0;
    constexpr double startTime = 0.0;
    constexpr double initialVelo = 0.0; // m/s
    body->SetPos(chrono::ChVector3d(0.0, 0.0, startHeight));

    sim.addBody(body);

    constexpr int steps = 480;
    double dT = 1.0/steps;
    for (int i = 0; i < steps; ++i) {
        sim.step(dT);
    }

    // x(t) = x_0 + v_0*t + 1/2 a*t*t
    const double calculatedPosition = startHeight + (initialVelo * startTime) + (1.0/2.0)*(gacc.z())*(std::pow(sim.getSimTime(), 2));
    const double simulatedPosition = body->GetPos().z();

    EXPECT_NEAR(calculatedPosition, simulatedPosition, tolerance);
}

//TODO: Review this test more
TEST(SchedulerTest, MultipleStepsForLongFrame) {
    kinetis::Simulation sim;
    kinetis::Scheduler scheduler(sim);

    constexpr double frameTime = 0.022;
    constexpr int expectedSteps = 2;

    const int steps = scheduler.timeStep(frameTime);
    const double simTime = sim.getSimTime();

    EXPECT_EQ(steps, expectedSteps)
        << "Incorrect number of physics steps.";

    EXPECT_NEAR(simTime, 2.0 / 120.0, 1e-10)
        << "Simulation advanced by an unexpected duration.";

    std::cout << "Frame duration: " << frameTime * 1000.0 << " ms\n"
              << "Steps executed: " << steps << '\n'
              << "Simulated time: " << simTime << " s\n";
}

TEST(SimulationTest, DemoCubeFallsAndCollidesWithFloor) {
    kinetis::Simulation sim;
    sim.initializeDemoScene();

    constexpr double initialHeight = 3.0;
    EXPECT_DOUBLE_EQ(sim.fallingBody().GetPos().z(), initialHeight);
    EXPECT_DOUBLE_EQ(sim.floorBody().GetPos().z(), -0.25);
    EXPECT_DOUBLE_EQ(sim.floorDimensions().x(), 20.0);
    EXPECT_DOUBLE_EQ(sim.floorDimensions().y(), 20.0);
    EXPECT_DOUBLE_EQ(sim.floorDimensions().z(), 0.5);

    constexpr int steps = 240;
    constexpr double dt = 1.0 / 120.0;
    for (int step = 0; step < steps; ++step) {
        sim.step(dt);
    }

    const auto finalHeight = sim.fallingBody().GetPos().z();
    EXPECT_LT(finalHeight, initialHeight);
    EXPECT_GT(finalHeight, 0.35);
    EXPECT_LT(finalHeight, 0.75);
}

TEST(TransformTest, PositionBecomesModelTranslation) {
    const auto model = kinetis::makeModelMatrix(
        {2.0F, -3.0F, 4.0F}, {1.0F, 0.0F, 0.0F, 0.0F});

    EXPECT_FLOAT_EQ(model.columns[3][0], 2.0F);
    EXPECT_FLOAT_EQ(model.columns[3][1], -3.0F);
    EXPECT_FLOAT_EQ(model.columns[3][2], 4.0F);
    EXPECT_FLOAT_EQ(model.columns[3][3], 1.0F);
}

TEST(TransformTest, QuaternionProducesExpectedRotation) {
    constexpr float halfSqrt2 = 0.70710678118F;
    const auto model = kinetis::makeModelMatrix(
        {0.0F, 0.0F, 0.0F}, {halfSqrt2, 0.0F, 0.0F, halfSqrt2});

    EXPECT_NEAR(model.columns[0][0], 0.0F, 1e-5F);
    EXPECT_NEAR(model.columns[0][1], 1.0F, 1e-5F);
    EXPECT_NEAR(model.columns[1][0], -1.0F, 1e-5F);
    EXPECT_NEAR(model.columns[1][1], 0.0F, 1e-5F);
}

TEST(TransformTest, ScaleIsAppliedIndependentlyToModelAxes) {
    const auto model = kinetis::makeModelMatrix(
        {0.0F, 0.0F, 0.0F}, {1.0F, 0.0F, 0.0F, 0.0F}, {20.0F, 20.0F, 0.5F});

    EXPECT_FLOAT_EQ(model.columns[0][0], 20.0F);
    EXPECT_FLOAT_EQ(model.columns[1][1], 20.0F);
    EXPECT_FLOAT_EQ(model.columns[2][2], 0.5F);
}

TEST(TransformTest, MatrixMultiplicationComposesModelTranslation) {
    auto viewProjection = kinetis::identityMatrix();
    viewProjection.columns[3][0] = 5.0F;
    const auto model = kinetis::makeModelMatrix(
        {2.0F, 0.0F, 0.0F}, {1.0F, 0.0F, 0.0F, 0.0F});
    const auto mvp = kinetis::multiply(viewProjection, model);

    EXPECT_FLOAT_EQ(mvp.columns[3][0], 7.0F);
}

TEST(CameraTest, ViewMatrixMapsCameraPositionToOrigin) {
    const kinetis::Camera camera(
        {3.8F, -5.0F, 3.0F}, {0.0F, 0.0F, 0.0F}, {0.0F, 0.0F, 1.0F});
    const auto view = camera.viewMatrix();
    const auto position = kinetis::Vector3{3.8F, -5.0F, 3.0F};

    for (int row = 0; row < 3; ++row) {
        const auto transformed = view.columns[0][row] * position.x +
                                 view.columns[1][row] * position.y +
                                 view.columns[2][row] * position.z +
                                 view.columns[3][row];
        EXPECT_NEAR(transformed, 0.0F, 1e-5F);
    }
}

TEST(CameraTest, PerspectiveMapsNearAndFarPlanesToMetalDepthRange) {
    constexpr float nearPlane = 0.1F;
    constexpr float farPlane = 100.0F;
    const auto projection = kinetis::makePerspectiveMatrix(
        1.0471975512F, 16.0F / 9.0F, nearPlane, farPlane);

    const auto depthForViewZ = [&projection](float viewZ) {
        const auto clipZ = projection.columns[2][2] * viewZ + projection.columns[3][2];
        const auto clipW = projection.columns[2][3] * viewZ;
        return clipZ / clipW;
    };

    EXPECT_NEAR(depthForViewZ(-nearPlane), 0.0F, 1e-5F);
    EXPECT_NEAR(depthForViewZ(-farPlane), 1.0F, 1e-5F);
}

TEST(CameraTest, DrawableAspectRatioUpdatesProjection) {
    kinetis::Camera camera;
    const auto initialProjection = camera.projectionMatrix();

    camera.setAspectRatio(2.0F);
    const auto resizedProjection = camera.projectionMatrix();

    EXPECT_NE(initialProjection.columns[0][0], resizedProjection.columns[0][0]);
    EXPECT_NEAR(resizedProjection.columns[0][0] * 2.0F,
                resizedProjection.columns[1][1], 1e-6F);
}