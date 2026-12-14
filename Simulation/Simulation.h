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

        double getSimTime() const;

    private:
        chrono::ChSystemNSC _systemNCS;
        std::shared_ptr<chrono::ChBody> _fallingBody;
        std::shared_ptr<chrono::ChBody> _floorBody;
    };
};
