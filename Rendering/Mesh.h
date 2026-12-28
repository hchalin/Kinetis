//
// Created by Hayden Chalin on 12/26/26.
//

#pragma once
#include <cstdint>

#include <Metal/Metal.hpp>

namespace kinetis {
  using MeshHandle = std::uint32_t;
  inline constexpr MeshHandle InvalidMeshHandle = 0;

  class Mesh {
  public:
    Mesh();

    ~Mesh() = default;

  private:
    NS::SharedPtr<MTL::Buffer> _vertexBuffer;
    NS::SharedPtr<MTL::Buffer> _normalBuffer;
  };
} // Kinetis
