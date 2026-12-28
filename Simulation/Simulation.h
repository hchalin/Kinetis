//
// Created by Hayden Chalin on 11/17/26.
//

#pragma once
#include <chrono/physics/ChSystemNSC.h>
#include <chrono/physics/ChBody.h>
#include <memory>


namespace kinetis {
    class Simulation {
    public:
        Simulation();

        Simulation(chrono::ChVector3d gacc);

        ~Simulation() = default;

        void step(double dT);

        void addBody(std::shared_ptr<chrono::ChBody> body);

        void initializeDemoScene();
        const chrono::ChBody &fallingBody() const;
        const chrono::ChBody &fallingBody2() const;
        const chrono::ChBody &floorBody() const;
        const chrono::ChVector3d &floorDimensions() const;

        double getSimTime() const;

    private:
        chrono::ChSystemNSC _systemNCS;
        std::shared_ptr<chrono::ChBody> _fallingBody1;
        std::shared_ptr<chrono::ChBody> _fallingBody2;
        std::shared_ptr<chrono::ChBody> _floorBody;
        chrono::ChVector3d _floorDimensions{20.0, 20.0, 0.5};
    };
};
