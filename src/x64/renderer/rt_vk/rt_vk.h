// rt_vk.h - BSP ray-traced side path for the D3D11 renderer (r4). Feasibility prototype 22.12. Two backends behind this one interface:
//   Linux (DXVK-native): rt_vk.cpp, described below.
//   Windows (real D3D11): rt_dxr.cpp (23.12), DXR 1.1 inline ray tracing (RayQuery, cs_6_5, rt_shade.hlsl) on a D3D12 device of its own on
//   the same adapter, D3D11 <-> D3D12 through shared NT-handle textures + a shared fence; d3d12.dll by LoadLibrary. Shadows only (init
//   returns OFF for REFLECTIONS on Windows).
// D3D11 has no ray-tracing API. Under DXVK-native our D3D11 device IS a Vulkan device, so this module asks DXVK for its VkDevice/VkQueue
// (IDXGIVkInteropDevice) and the VkImage behind D3D11 textures (IDXGIVkInteropSurface), builds Vulkan acceleration structures
// (VK_KHR_acceleration_structure) and runs a ray-query compute pass (VK_KHR_ray_query) on DXVK's own queue. The result lands in a
// D3D11 texture that the normal D3D11 post pass composes. Needs the patched DXVK (dxvk_rt_patch.py, DXVK_BSP_RT=1 before the device).
//
// Availability (owner rule 22.12: check before use, both platforms): rtvk::probe() says whether RT can run and why not. Linux: stock
// DXVK, a GPU/driver without the extensions or features; Windows: no d3d12 / DXR 1.1 / SM 6.5 / shared fences; both: < 6 GB VRAM -> unavailable: the menu greys
// the option out, init() logs ONE line and the renderer stays at rt=off. Nothing is created and nothing is tried in that case.
#pragma once
#include <cstdint>

struct ID3D11Device;
struct ID3D11Texture2D;

namespace rtvk {

enum Mode { OFF = 0, SHADOWS = 1, REFLECTIONS = 2 };
// quality 0..2: shadows  0 = hard (1 ray), 1 = soft (4 rays, 1.5 deg sun cone), 2 = soft (8 rays)
//               reflections 0 = 1 mirror ray, 1 = + shadow ray at the hit, 2 = 4 glossy rays + shadow ray

// code: 0 ok, 1 not a DXVK device (Linux backend on a non-DXVK D3D11), 2 no Vulkan loader / function, 3 GPU or driver lacks the extensions,
// 4 lacks the features, 5 VRAM < 6 GB, 6 the GPU can but this device was made without them (rt was off at start: on after a restart with
// rt=1); Windows (rt_dxr.cpp): 7 no d3d12.dll or D3D12CreateDevice failed on the adapter, 8 GPU/driver lacks DXR 1.1 (raytracing tier
// < 1.1), 9 missing interop feature (ID3D11Device5 / ID3D11DeviceContext4 shared fences, or shader model < 6.5), 5 as above
struct Avail { bool ok; char why[200]; int code; };
Avail probe(ID3D11Device* dev);                       // no side effects; call any time (menu: grey out when !ok)

// Returns the mode that is actually active: `mode` when RT is available and the pipelines were built, else OFF (one log line).
int init(ID3D11Device* dev, int mode, int quality, void (*log)(const char*) = nullptr);
void shutdown();
int active();                                         // current mode (OFF when unavailable)

// Geometry. A mesh = one BLAS (built now, on DXVK's queue, waited for). Positions xyz float, 32-bit indices.
int addMesh(const float* xyz, uint32_t vertexCount, const uint32_t* idx, uint32_t indexCount);
void removeMesh(int mesh);                           // freed once no frame in flight can use it (the id is not reused)
// Alpha-tested mesh (foliage, nets): uv = 2 floats a vertex in texture space; tex = the D3D11 texture whose alpha (>= 0.5) decides each hit
// (non-opaque BLAS, the ray query tests candidates). Up to 64 textures; -2 when the table is full (caller may add the mesh opaque instead).
int addMeshAlpha(const float* xyz, const float* uv, uint32_t vertexCount, const uint32_t* idx, uint32_t indexCount, ID3D11Texture2D* tex);

// Instances: world = D3D convention (row vectors, v' = v * W, translation in W[12..14]) as the game's cWorldMat. Converted to
// VkTransformMatrixKHR (3x4, column vectors) = transpose of the upper 3x4 of W.
// prev: the same instance's world one frame earlier (same layout; = world for new or static instances): object motion for the RT
// temporal filter (trace(..., motion) writes each pixel's world-space move since last frame)
struct Instance { float world[16]; int mesh; uint32_t rgba; float prev[16]; };
void setInstances(const Instance* inst, uint32_t count);   // the list is read by the next trace(), not copied
// Dynamic geometry (23.12): meshes whose vertices change every frame (the game's dynamic vertex buffers). Each gets a fast-build BLAS in
// the next trace()'s command buffer, from a per-slot pool (no allocation, no compaction), and one instance (world as above, no motion);
// gone when that slot is reused. Meshes that do not fit the pool are skipped (stats().dynSkipped).
struct DynMesh { const float* xyz; uint32_t vc; const uint32_t* idx; uint32_t ic; float world[16]; };
void setDynamic(const DynMesh* m, uint32_t count);   // copied at once; applies to the next trace()
void resetDynStats();

struct Frame {
    float invViewProj[16];   // column-major, column vectors (GLSL / HLSL column_major): world = M * ndc (D3D NDC: z 0..1, y up)
    float cam[3];            // camera position (world)
    bool camRel;             // invViewProj gives positions relative to cam (in float, world coordinates of some km cost ~0.3 m at 1 km); false: world
    float sunDir[3];         // unit vector TOWARDS the sun
    float waterY;            // sea level (reflections: pixels at this height are water)
    uint32_t frame;          // frame number (noise seed)
};
// depth: the D3D11 depth texture (R32_TYPELESS / D32_FLOAT, bind DEPTH_STENCIL | SHADER_RESOURCE, 1 sample).
// out: shadows -> R32_FLOAT, reflections -> R16G16B16A16_FLOAT; bind UNORDERED_ACCESS | SHADER_RESOURCE, same size as depth.
// Records TLAS build + trace, submits on DXVK's queue after flushing D3D11's work. D3D11 work issued afterwards sees the result.
// motion (optional, shadows): R16G16B16A16_FLOAT UAV, same size: .xyz = where the surface at the pixel was last frame minus where it is
// now (world, from the instance hit by a primary ray and its prev transform), .w = 1 where it hit an instance
bool trace(ID3D11Texture2D* depth, ID3D11Texture2D* out, const Frame& f, ID3D11Texture2D* motion = nullptr);

struct Stats {
    double blasGpuMs = 0, blasCpuMs = 0;   // last addMesh (CPU: decode + buffers only; the build is recorded into the next trace)
    double blasFrameGpuMs = 0; uint32_t blasBuiltFrame = 0;   // last finished frame: GPU time of its BLAS builds + compaction copies, builds in it
    uint64_t tlasBuilds = 0, tlasUpdates = 0, compactSaved = 0;
    uint64_t blasBytes = 0, tlasBytes = 0, scratchBytes = 0, geomBytes = 0;
    double tlasGpuMs = 0, traceGpuMs = 0;  // last finished frame (GPU timestamps)
    double submitCpuMs = 0;                // last trace(): D3D11 flush + lock + record + submit on the CPU (without the wait below)
    double imgCpuMs = 0, prepCpuMs = 0, recCpuMs = 0;   // last trace(): VkImage lookups, instances + descriptors, recording (BLAS work included)
    double flushCpuMs = 0;                 // last trace(): of submitCpuMs, D3D11 flush + queue lock + vkQueueSubmit
    double waitCpuMs = 0;                  // last trace(): waiting for the frame-in-flight slot (GPU-bound time, not CPU work)
    uint64_t dynBuilt = 0, dynSkipped = 0; double dynTris = 0;   // dynamic meshes built / skipped (pool full), their triangles (since resetDynStats)
};
const Stats& stats();
void waitIdle();                           // wait for the last RT submission (tests / readback)

}  // namespace rtvk
