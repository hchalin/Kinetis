#pragma once

#include "Color.h"
#include "Transform.h"
#include "Rendering/Mesh.h"

namespace kinetis {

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
    MeshHandle meshHandle {InvalidMeshHandle};
  };
}
