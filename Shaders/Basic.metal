#include <metal_stdlib>

using namespace metal;

struct VertexIn{
    float4 position [[attribute(0)]];
};

struct VertexOut{
    float4 position [[position]];
};

[[host_name("Kinetis_Vertex")]]
vertex VertexOut vertexMain(VertexIn in [[stage_in]]){
    VertexOut out;
    out.position = in.position;
    return out;

}

[[host_name("Kinetis_Fragment")]]
fragment float4 fragmentMain() {
    return float4(1.0, 0, 0, 1.0);
}

