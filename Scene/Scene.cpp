//
// Created by Hayden Chalin on 12/25/26.
//

#include "Scene.h"

#include <iostream>

#include "Simulation/Simulation.h"

namespace kinetis {
  Scene::Scene()
  {
  }

  void Scene::update(const Simulation& simulation)
  {
      const auto &body = simulation.fallingBody();
      const auto &body2 = simulation.fallingBody2();

      const auto &position = body.GetPos();
      const auto &position2 = body2.GetPos();
      const auto &orientation = body.GetRot();
      const auto &orientation2 = body2.GetRot();
      // First cube
      const auto cubeTransform = makeModelMatrix(
        {
          static_cast<float>(position.x()), static_cast<float>(position.y()),
          static_cast<float>(position.z())
        },
        {
          static_cast<float>(orientation.e0()), static_cast<float>(orientation.e1()),
          static_cast<float>(orientation.e2()), static_cast<float>(orientation.e3())
        });
      // Second cube
      const auto cubeTransform2 = makeModelMatrix(
        {
          static_cast<float>(position2.x()), static_cast<float>(position2.y()),
          static_cast<float>(position2.z())
        },
        {
          static_cast<float>(orientation2.e0()), static_cast<float>(orientation2.e1()),
          static_cast<float>(orientation2.e2()), static_cast<float>(orientation2.e3())
        });

      const auto &floor = simulation.floorBody();
      const auto &floorPosition = floor.GetPos();
      const auto &floorOrientation = floor.GetRot();
      const auto &floorDimensions = simulation.floorDimensions();

      const auto floorTransform = makeModelMatrix(
        {
          static_cast<float>(floorPosition.x()), static_cast<float>(floorPosition.y()),
          static_cast<float>(floorPosition.z())
        },
        {
          static_cast<float>(floorOrientation.e0()), static_cast<float>(floorOrientation.e1()),
          static_cast<float>(floorOrientation.e2()), static_cast<float>(floorOrientation.e3())
        },
        {
          static_cast<float>(floorDimensions.x()), static_cast<float>(floorDimensions.y()),
          static_cast<float>(floorDimensions.z())
        });

      _renderItems = std::vector<RenderItem> {
        RenderItem{cubeTransform, {0.9F, 0.15F, 0.1F, 1.0F}},
        RenderItem{cubeTransform2, {0.3F, 0.15F, 0.1F, 1.0F}},
        RenderItem{floorTransform, {0.2F, 0.65F, 0.3F, 1.0F}},
      };

  }

const std::vector<RenderItem>& Scene::renderItems() const
{
    // for (const auto &sceneObject : _sceneObjects) {
    //   if (sceneObject.isVisible()) {
    //     const RenderItem render
    //   }
    //
    // }
    return _renderItems;
}

  void Scene::createDefaultScene(const Simulation& simulation)
  {
  }
} // kinetis