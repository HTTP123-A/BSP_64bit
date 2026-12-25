// hot_entry.h - cameras, meshes with their surfaces and materials, and the draw entry of one visible surface.
#pragma once
#include "hot_node.h"

namespace hot {
enum ViewKind : u32 { kReflection = 1, kShadow = 2, kParticles = 3 };
enum CameraState : u32 { kPlanesReady = 4, kViewProjectionReady = 0x10 };
struct Camera : Node {
    u8 unknown14C[0x2C];
    float farPlane;
    u8 unknown17C[0x1C];
    u32 kind, shows;                                                      // shows: bit set against Node::views
    u8 unknown1A0[0x80];
    Matrix viewProjection;
    u8 unknown260[0x90];
    u32 state;
    PlaneSet planes;
};
AT(Camera, farPlane, 0x178); AT(Camera, kind, 0x198); AT(Camera, viewProjection, 0x220); AT(Camera, state, 0x2F0); AT(Camera, planes, 0x2F4);

struct ShaderParameters { u8 unknown00[0x16]; u8 fades, unknown17; float fadeZone; u32 unknown1C; s32 streams, shadowStreams; };
struct Shader {
    u8 unknown00[0xAC]; u32 batch; u8 unknownB0[0x8];
    s32 nameLength; Ref<char> name;                                       // the effect's name (exe 00B172D0 gives +B8h)
    u8 unknownC0[0x4]; Ref<ShaderParameters> parameters;
};
AT(Shader, batch, 0xAC); AT(Shader, nameLength, 0xB8); AT(Shader, parameters, 0xC4);
struct Parameter {                                                        // a value of the material's own for its shaders
    u8 unknown00[8];
    Ref<float> value;
    u32 words;
    u8 isMatrix, unknown11[3];
    s32 vertexRegister[14], pixelRegister[14];                            // by view kind, -1 = not used there
};
AT(Parameter, vertexRegister, 0x14); AT(Parameter, pixelRegister, 0x4C);
struct Material {
    u8 unknown00[0x38];
    float colour[4];
    u8 unknown48[0x34];
    Ref<Shader> shader;
    Ref<Parameter> parameters[32];
    s32 parameterCount;
};
AT(Material, shader, 0x7C); AT(Material, parameterCount, 0x100);
struct StreamRecord { float scale[4], shift[4]; };
struct VertexStream { u32 table; u8 unknown04[0x4C]; Ref<StreamRecord> records; };
AT(VertexStream, records, 0x50);
struct InstanceKind { u8 unknown00[8]; s32 number; u32 generator; };                // generator: ? the game's object that makes the model of a group
struct Surface {
    u8 unknown00[0x18];
    u32 triangles;
    u32 copies;
    Ref<Material> material;
    u8 unknown24[0x10];
    float depthShift;
    Ref<Surface> next;
    Ref<VertexStream> streams[4];
    u32 streamCount;
    u8 unknown50[0x0C];
    Ref<InstanceKind> instances;
};
AT(ShaderParameters, fadeZone, 0x18); AT(Shader, parameters, 0xC4); AT(Surface, depthShift, 0x34); AT(Surface, instances, 0x5C);
struct DetailLevel { float from, to; s32 firstSurface, lastSurface; };
struct Mesh {
    u8 unknown00[0x10];
    DetailLevel levels[4];
    s32 levelCount;
    Ref<Ref<Surface>> surfaces;
    s32 surfaceCount;
    u8 unknown5C[0x24];
    u8 hasBounds, unknown81[3];
    Sphere bounds;
};
AT(Mesh, levelCount, 0x50); AT(Mesh, hasBounds, 0x80); AT(Mesh, bounds, 0x84);
struct DrawEntry {
    float size;                                                           // 0 near .. 1 far: see sizeOnScreen
    Ref<Surface> surface;
    Ref<Mesh> mesh;
    Ref<Node> node;
    Ref<Camera> camera;
    float depth, opacity;
    u32 sides, unknown20[2];
};
static_assert(sizeof(DrawEntry) == 40);

inline float limit(float v) { return v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v; }
// 1 -> 0 over the last part of the sizes a mesh is drawn at
inline float fadeBySize(const Mesh& mesh, float size, float zoneShare) {
    const float last = mesh.levelCount != 0 ? mesh.levels[mesh.levelCount - 1].to : 0.995f, zone = last * zoneShare;
    return limit(1.0f - (size - (last - zone)) / zone);
}
}  // namespace hot
