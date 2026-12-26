#pragma once

#include "Transform.h"

namespace kinetis {
  struct Color {
    float red;
    float green;
    float blue;
    float alpha;
  };

  /**
 * @brief Contains the data required to render a scene object.
 *
 * Generated from scene state and consumed by the renderer.
 * Remains independent of the underlying physics simulation
 * and scene management systems.
 *
 * This will eventually contain a Mesh and other render properties
 */
  struct RenderItem {
    Matrix4x4 modelTransform = identityMatrix();
    Color color{1.0F, 0.0F, 0.0F, 1.0F};
  };
}
