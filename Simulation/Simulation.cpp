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
        if (_fallingBody) {
            return;
        }

        _systemNCS.SetCollisionSystemType(chrono::ChCollisionSystem::Type::BULLET);

        auto material = std::make_shared<chrono::ChContactMaterialNSC>();
        _floorBody = std::make_shared<chrono::ChBodyEasyBox>(
            20.0, 20.0, 0.5, 1000.0, false, true, material);
        _floorBody->SetPos({0.0, 0.0, -0.25});
        _floorBody->SetFixed(true);
        _systemNCS.AddBody(_floorBody);

        _fallingBody = std::make_shared<chrono::ChBodyEasyBox>(
            1.0, 1.0, 1.0, 1000.0, false, true, material);
        _fallingBody->SetPos({0.0, 0.0, 3.0});
        _systemNCS.AddBody(_fallingBody);
    }

    const chrono::ChBody &Simulation::fallingBody() const {
        if (!_fallingBody) {
            throw std::logic_error("The demo rigid body has not been initialized.");
        }
        return *_fallingBody;
    }

    double Simulation::getSimTime() const {
        return _systemNCS.GetChTime();
    }

}
