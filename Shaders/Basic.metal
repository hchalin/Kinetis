#include <metal_stdlib>

using namespace metal;

struct VertexIn{
    float3 position [[attribute(0)]];
};

struct VertexOut{
    float4 position [[position]];
};

[[host_name("Kinetis_Vertex")]]
vertex VertexOut vertexMain(
    VertexIn in [[stage_in]],
    constant float4x4& modelViewProjection [[buffer(1)]]) {
    VertexOut out;
    out.position = modelViewProjection * float4(in.position, 1.0);
    return out;

}

[[host_name("Kinetis_Fragment")]]
fragment float4 fragmentMain(constant float4& objectColor [[buffer(0)]]) {
    return objectColor;
}
