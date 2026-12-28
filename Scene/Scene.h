//
// Created by Hayden Chalin on 12/25/26.
//

#pragma once
#include <vector>

#include "SceneObject.h"
#include "Rendering/RenderItem.h"
#include "Simulation/Simulation.h"


namespace kinetis {
  /**
   *  @brief Responsible for all the objects in the scene
   */
  class Scene {
  public:
    Scene();

    ~Scene() = default;


    void update(const Simulation &simulation);

    void createDefaultScene(const Simulation& sim);

    [[nodiscard]] const std::vector<RenderItem>& renderItems() const;

  private:
    std::vector<RenderItem> _renderItems;
    std::vector<SceneObject> _sceneObjects;

  };
} // kinetis
