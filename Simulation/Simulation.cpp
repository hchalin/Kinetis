//
// Created by Hayden Chalin on 11/17/26.
//

#include "Simulation.h"
#include <chrono/physics/ChBodyEasy.h>
#include <chrono/physics/ChContactMaterialNSC.h>
#include <chrono/collision/ChCollisionSystem.h>
#include <stdexcept>

namespace kinetis {
    Simulation::Simulation() : _systemNCS("Kinetis Simulation") {
        _systemNCS.SetGravitationalAcceleration({0.0, 0.0, -9.81});
    }

    Simulation::Simulation(chrono::ChVector3d gacc) : _systemNCS("Kinetis Simulation") {
        _systemNCS.SetGravitationalAcceleration(gacc);
    }


    void Simulation::step(double dT) {
        _systemNCS.DoStepDynamics(dT);
    }

    void Simulation::addBody(std::shared_ptr<chrono::ChBody> body) {
        _systemNCS.AddBody(body);
    }

    void Simulation::initializeDemoScene() {
        if (_fallingBody1) {
            return;
        }

        _systemNCS.SetCollisionSystemType(chrono::ChCollisionSystem::Type::BULLET);

        // Shared blank physical material
        auto material = std::make_shared<chrono::ChContactMaterialNSC>();
        /*
         *  Floor
         */
        _floorBody = std::make_shared<chrono::ChBodyEasyBox>(
            _floorDimensions.x(), _floorDimensions.y(), _floorDimensions.z(),
            1000.0, false, true, material);
        _floorBody->SetPos({0.0, 0.0, -0.25});
        _floorBody->SetFixed(true);
        _systemNCS.AddBody(_floorBody);

        /*
         *  Box - Defined in kinetis renderer
         */
        _fallingBody1 = std::make_shared<chrono::ChBodyEasyBox>(
            1.0, 1.0, 1.0, 1000.0, false, true, material);
        _fallingBody1->SetPos({-0.5, 0.0, 8.0});
        _fallingBody1->SetFixed(false);
        _systemNCS.AddBody(_fallingBody1);

        /*
         *  Box - Not defined in kinetis renderer
         */
        _fallingBody2 = std::make_shared<chrono::ChBodyEasyBox>(
            1.0, 1.0, 1.0, 1000.0, false, true, material);
        _fallingBody2->SetPos({0.0, -0.9, 2.0});
        _fallingBody2->SetFixed(false);
        _systemNCS.AddBody(_fallingBody2);
    }

    const chrono::ChBody &Simulation::fallingBody() const {
        if (!_fallingBody1) {
            throw std::logic_error("The demo rigid body has not been initialized.");
        }
        return *_fallingBody1;
    }
    const chrono::ChBody &Simulation::fallingBody2() const {
        if (!_fallingBody2) {
            throw std::logic_error("The demo rigid body has not been initialized.");
        }
        return *_fallingBody2;
    }

    const chrono::ChBody &Simulation::floorBody() const {
        if (!_floorBody) {
            throw std::logic_error("The demo floor has not been initialized.");
        }
        return *_floorBody;
    }

    const chrono::ChVector3d &Simulation::floorDimensions() const {
        return _floorDimensions;
    }

    double Simulation::getSimTime() const {
        return _systemNCS.GetChTime();
    }

}
