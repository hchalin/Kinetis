#pragma once

#include "Transform.h"

namespace kinetis {
    struct Color {
        float red;
        float green;
        float blue;
        float alpha;
    };

    struct RenderItem {
        Matrix4x4 modelTransform;
        Color color;
    };
}
