//
// Created by Hayden Chalin on 12/25/26.
//

#pragma once
#include <vector>

#include "SceneObject.h"
#include "Rendering/RenderItem.h"


namespace kinetis {
  /**
   *  @brief Responsible for all the objects in the scene
   */
  class Scene {
  public:
    Scene();

    ~Scene() = default;

  private:
    // std::vector<RenderItem> _renderItems;
    std::vector<SceneObject> _visualBodies;
  };
} // kinetis
