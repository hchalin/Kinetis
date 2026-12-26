//
// Created by Hayden Chalin on 12/25/26.
//
#pragma once

#include <sys/types.h>

#include "Rendering/RenderItem.h"
#include "Rendering/Transform.h"

namespace kinetis {
  /**
  * @brief Represents a persistent object within a scene.
  *
  * Associates an object's physical state with its visual
  * properties. Used by the scene to generate render items
  * for each frame.
  */
  struct SceneObject
  {
    Transform transform;
    Color color{};
    bool isVisible {true};
    using MeshHandle = std::uint32_t;
  };
}
