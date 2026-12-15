// n3_scene_cull.h - port of the game's per-pass scene culling and mesh LOD choice (bsp.exe, port_ocean_cull 10/12, CHUA THU trong game).
// Straight port of the exe functions (addresses cited per function in the .cpp), no D3D, no globals. Every x87 store to a
// float is a cast to float here, in native order; X = float models PC24, X = double models PC53 (x87 precision of the
// calling thread: the render thread switches to PC53 from about frame 720, memory bsp-x87-worker-threads).
// Verified bit for bit against the exe run under Unicorn (tools/cull_oracle.py -> tests/test_scene_cull.cpp).
//
// What the game does per render pass (camera = the pass camera, e.g. main view, reflection, shadow cascade):
//   00B72190 scene roots: node.vt+20h(ctx, scene+18h LOD seed, visibility 1, clip flags 0) when node+48h & camera+19Ch
//   00B748E0 node (vt+20h of every model/scene-node class):
//     visibility (+ACh) <= 0          -> node and children skipped
//     camera mode (+198h) == 2 and |node - camera| > node clip (+50h)   -> node and children skipped
//     clip flags not 0x555 and node+138h & 3 -> 00B651E0 sphere (vt+48h world sphere) vs camera frustum; 0xAAA = outside
//       (outside: no mesh draw, but the children are still visited with the incoming flags)
//     LOD value v = clamp(1 - camera+4Ch * |r' / max(z', 0.01)|, 0, 1), (x', y', z', r') = world sphere through the LOD
//       camera's view*projection (ctx+0Ch; 007C1180 = 004142E0 point, radius * sqrt(max row length^2)); nodes with an
//       owner (+A0h != 0) take the incoming v instead
//     vt+58h(v, camera) (base classes: true) and a mesh (+180h) -> 00B72F80
//   00B72F80 mesh: optional mesh sphere test (+80h, +84h, through the node world); LODPhases (+10h, 16 bytes each
//     {near, far, first, last}, count +50h): the FIRST phase with near <= v <= far; no phase -> nothing drawn; no phases
//     at all -> every subset; subsets first..last (< subset count, subset+18h != 0) become render items
//   00B1DFF0 queue: material FinalLODFadeOut (shfx, +C4h -> +16h): item alpha *= 00B73770 LOD fade (last phase far,
//     FinalLODFadeOutRange +18h) * ObjectRenderClip fade (camera+178h, 200 m ramp, camera modes 0,1,2,4);
//     item dropped when 0.03 > alpha.
// ObjectRenderClip: weather FogParams (0x4ECD5C -> +A78h), copied to the main camera +178h at 0x4DE952 (default 30000).
#pragma once
#include <cstdint>
#include <vector>

namespace n64::n3::scene_cull {

enum class Precision { PC24, PC53 };
enum : uint32_t { kInside = 0x555, kOutside = 0xAAA };

struct Sphere { float x, y, z, r; };
struct Plane { float n[3], d; };                  // camera+2F4h record (20 bytes, flags word not used by the test)
struct Frustum { Plane p[6]; int count = 6; };

// 00B653F0 + 00B650B0 (00419440): the six planes of a row-vector view*projection (camera+220h)
void ExtractFrustum(const float vp[16], Frustum& out, Precision pc);
// 00B651E0: clip flags (bit 2i = inside plane i; kOutside = outside one plane), flagsIn is OR-ed (callers pass 0)
uint32_t TestSphere(const Frustum& f, const Sphere& s, uint32_t flagsIn, Precision pc);
// 007C1180 (004142E0 point, 007BB620 max row length^2, sqrt): sphere through a row-vector 4x4
Sphere TransformSphere(const Sphere& s, const float m[16], Precision pc);
// 00419440 vector length (float spills, CRT sqrt)
float Length3(float x, float y, float z, Precision pc);
// 00B748E0 (B74A1C..B74AB2): LOD value of a world sphere for the LOD camera (VP + lod scale camera+4Ch)
float LodValue(const Sphere& world, const float lodVP[16], float lodScale, Precision pc);
// 00B72F80 (B72FED..B73032): first phase with near <= v <= far, -1 = none (n == 0: caller draws every subset)
struct Phase { float nearV, farV; int32_t first, last; };
int PickPhase(const Phase* ph, int n, float v);
// 00B73770: LOD fade of the last phase (range = shfx FinalLODFadeOutRange, default 0.01)
float LodFade(const Phase* ph, int n, float v, float range, Precision pc);
// 00B1DFF0 (B1E044..B1E157): ObjectRenderClip fade, camera mode = camera+198h
float ClipFade(const float camPos[3], const float nodePos[3], float objectRenderClip, uint32_t cameraMode, Precision pc);
// 00B1DFF0 (B1E157..B1E1A6): new item alpha; keep = !(0.03 > alpha)
float ItemAlpha(float lodFade, float alpha, float clipFade, Precision pc, bool* keep);

// ---- the traversal on a plain scene description (what N3 / native64 fills from its own world)
struct Camera {
    float viewProj[16];        // +220h (= view * PerspectiveFovLH(fov, aspect, near, far))
    float pos[3];              // +120h (world row 3)
    float lodScale = 1.0f;     // +4Ch (main camera; 1000 with the debug flag F8899C)
    uint32_t mode = 0;         // +198h render mode
    uint32_t mask = 0xFFFFFFFF;// +19Ch, against node renderMask
    float objectRenderClip = 30000.0f;   // +178h (main camera: weather ObjectRenderClip)
};
struct Subset { bool valid = true; bool finalLodFadeOut = false; float fadeRange = 0.01f; };   // +18h; material shfx
struct Mesh {
    std::vector<Phase> phases; // LODPhases (max 4)
    std::vector<Subset> subsets;
    bool hasSphere = false;    // +80h: mmod meshes never set it (00B72B50 clears it; 00B72650 callers are unit code)
    Sphere sphere{};           // +84h
};
struct Node {
    Sphere localSphere{};      // +8h
    float world[16];           // +F0h
    float clip = 1e30f;        // +50h (distance cull, camera mode 2)
    float alpha = 1.0f;        // +ACh visibility
    bool lodOwner = false;     // +A0h != 0: take the incoming LOD value
    uint32_t test = 3;         // +138h & 3: frustum test on
    uint32_t renderMask = 0xFFFFFFFF;   // +48h
    int mesh = -1;             // +180h, index into Scene::meshes
    std::vector<int> children; // +34h / +3Ch list, in order
};
struct Scene { std::vector<Node> nodes; std::vector<Mesh> meshes; std::vector<int> roots; float lodSeed = 0.0f; /* +18h */ };
struct Item { int node, mesh, subset, phase; float v, alpha; uint32_t flags; };
struct Stats { uint32_t nodes = 0, alphaSkip = 0, distCull = 0, frustumCull = 0, meshCull = 0, lodNone = 0, items = 0, fadeDrop = 0; };
// 00B72190 -> 00B748E0 -> 00B72F80 -> 00B1DFF0 for one pass. cull = ctx+8 camera, lod = ctx+0Ch camera, queue camera =
// the pass camera (fade); usually all three are the same. Items come out in the game's submit order.
void Traverse(const Scene& sc, const Camera& cull, const Camera& lod, const Camera& queue, Precision pc,
              std::vector<Item>& out, Stats* stats = nullptr);
// single entries (tests, partial use): 00B748E0 for one node (and its children) with the caller's arguments, and
// 00B72F80 for the mesh of one node
void NodeRender(const Scene& sc, int node, const Camera& cull, const Camera& lod, const Camera& queue, float vin, float ain,
                uint32_t flagsIn, Precision pc, std::vector<Item>& out, Stats* stats = nullptr);
void MeshRender(const Scene& sc, int node, const Camera& cull, const Camera& queue, float v, float alpha, uint32_t flags,
                Precision pc, std::vector<Item>& out, Stats* stats = nullptr);

}  // namespace n64::n3::scene_cull
