// cascade_walk.cpp - one walk over the scene tree for the four shadow cameras, on top of clean/own/scene/scene_walk.h. Needs hot_scene=1, frame_packet=1 and [d3d9] packet_walk=1 (2 = compare).
// The game walks the whole scene once per shadow camera (four jobs, one after the other, on the main thread). Here the first of the four visits every node once, with the set of cameras
// that still see it. A surface the renderer can draw goes into the frame packet once, with that set as a mask; everything else gets its entry in each camera's queue as before.
#define NOMINMAX
#include "../clean/own/scene/scene_walk.h"
#include "../clean/gen_src/dll/features/frame_packet_core.h"
#include "facade.h"

namespace {
using namespace hot;
namespace fpk = ultra::fpk;

constexpr u32 kDrawNode = 0xB6D990, kDrawGroup = 0xB8EF10, kDrawMeshNode = 0xB748E0, kDrawParticles = 0xAF73A0, kAlwaysReady = 0x6EF890;
constexpr u32 kWalkJob = 0xD5B570, kJobPool = 0x109CF08;                  // a job that walks one shadow camera; the pool runs its last entry first
constexpr u32 kPlainDraw = 0xB45360, kPointLight = 0x109019C;             // draw function of the usual shader; class number of a point light
constexpr int kDrawSlot = 8, kReadySlot = 22, kMost = 4;
constexpr float kFadeDistance = 200.0f, kInvisible = 0.03f;

struct Job { u32 object; Ref<Renderer> renderer; };
struct JobPool { u8 unknown00[0x24]; s32 running; Job jobs[kMost]; };     // running = the entry that runs now; 0 .. running-1 come after it
constexpr u32 kSceneOfRenderer = 4;
AT(JobPool, jobs, 0x28); AT(Walk, renderer, 0x10);

struct Cascades {
    Cpu* c;
    int count;
    Walk* walks[kMost];
    Camera* cameras[kMost];
    float distances[kMost];                                               // from the camera to the node in work
    Camera* sizeCamera;
    u32 shows;
    bool compare;                                                         // the old walks still run: nothing goes into the queues
} all;
struct { const Walk* walks[kMost]; int count; u32 frame; } done;          // cameras the first walk has finished already

template <class Run> void each(u32 set, Run&& run) {
    for (int i = all.count - 1; i >= 0; --i) if (set >> i & 1) run(i);
}
template <class Test> u32 keep(u32 set, Test&& test) {
    each(set, [&](int i) { if (!test(i)) set &= ~(1u << i); });
    return set;
}

// ---- surfaces
// The pass a surface is drawn with, 0 = something else than one plain draw
u32 passOf(const Shader& shader, const Node& node) {
    const u32 self = addressOf(&shader);
    if (x32::m32(x32::m32(self) + 0x14) != kPlainDraw) return 0;
    if (const u32 special = x32::m32(self + 0x138)) return special;
    if (const u32 lights = x32::m32(addressOf(&node) + 0x170)) {          // one draw per light of the node
        if (x32::m32(lights + 0x20) != 1) return 0;
        const u32 list = x32::m32(lights + 0x1C), first = x32::m32(list);
        if (first == list || !static_cast<u8>(callVirtual(*all.c, x32::gp(x32::m32(first + 8)), 3, {global<u32>(kPointLight)}))) return 0;
    }
    return x32::m32(self + 0xD0);
}
void drawSurface(Mesh& mesh, Node& node, float size, float opacity, u32 set, const u32* sides, Surface& surface, const float* depths) {
    const Shader& shader = *surface.material->shader.get();
    const ShaderParameters& parameters = *shader.parameters.get();
    u32 solid = 0;
    if (!surface.instances) {
        if (parameters.fades) {
            const float bySize = fadeBySize(mesh, size, parameters.fadeZone);
            u32 seen = 0;
            each(set, [&](int i) {
                const float shown = opacity * (bySize * limit((all.cameras[i]->farPlane - all.distances[i]) / kFadeDistance));
                if (shown < kInvisible) return;
                seen |= 1u << i;
                if (shown >= 1.0f) solid |= 1u << i;
            });
            set = seen;
        } else if (opacity >= 1.0f) solid = set;
    }
    if (solid) {
        const u32 pass = passOf(shader, node);
        if (pass) refreshWorld(node);
        solid = pass ? fpk::WalkObject(pass, addressOf(&surface), x32::m32(addressOf(&mesh) + 0x60), addressOf(&node), reinterpret_cast<const u32*>(&node.world), solid) : 0;
    }
    if (!all.compare) each(set & ~solid, [&](int i) { hot::drawSurface(*all.c, *all.walks[i], mesh, {&node, size, opacity, sides[i]}, surface, depths[i]); });
}
void drawMesh(Mesh& mesh, Node& node, float size, float opacity, u32 set, u32* sides) {
    if (mesh.hasBounds) {
        refreshWorld(node);
        const Sphere sphere = transformSphere(mesh.bounds, node.world);
        set = keep(set, [&](int i) { return (sides[i] & 0x555) == 0x555 || (sides[i] = sidesOf(*all.c, *all.cameras[i], sphere)) != kOutside; });
        if (!set) return;
    }
    s32 from = 0, to = mesh.surfaceCount - 1;
    if (mesh.levelCount != 0) {
        const DetailLevel *level = mesh.levels, *end = level + mesh.levelCount;
        while (level != end && !(size >= level->from && size <= level->to)) ++level;
        if (level == end) return;
        from = level->firstSurface;
        to = std::min(to, level->lastSurface);
    }
    float depths[kMost];
    each(set, [&](int i) { depths[i] = depthInView(*all.c, *all.walks[i], node); });
    for (s32 i = from; i <= to; ++i) {
        Surface* surface = mesh.surfaces[i].get();
        if (surface->triangles) for (; surface; surface = surface->next.get()) drawSurface(mesh, node, size, opacity, set, sides, *surface, depths);
    }
}

// ---- nodes
void visit(Node& node, u32 set, float size, float opacity);
void visitChildren(Node& node, u32 set, float size, float opacity, u32 shows) {
    for (Node* child = node.firstChild.get(); child; child = child->next.get()) if (shows & child->views) visit(*child, set, size, opacity * node.opacity);
}
void visitGroup(Group& group, u32 set, float opacity) {
    if (!(group.opacity > 0.0f)) return;
    set = keep(set, [&](int i) { return sidesOf(*all.c, *all.cameras[i], group, 0) != kOutside; });
    if (!set) return;
    const float size = sizeOnScreen(*all.c, *all.sizeCamera, boundsOf(*all.c, group));
    if (group.smallest > size) visitChildren(group, set, size, opacity, all.shows);
}
void visitMeshNode(MeshNode& node, u32 set, float size, float opacity) {
    if (!(node.opacity > 0.0f)) return;
    refreshWorld(node);
    set = keep(set, [&](int i) {
        const __m128 d = _mm_sub_ps(load3(&node.place()), load3(&all.cameras[i]->place()));
        all.distances[i] = std::sqrt(dot3(d, d));
        return all.distances[i] <= node.shadowDistance;
    });
    if (!set) return;
    u32 sides[kMost] = {};
    const u32 inside = keep(set, [&](int i) { return (sides[i] = sidesOf(*all.c, *all.cameras[i], node, 0)) != kOutside; });
    if (inside) if (Mesh* mesh = node.mesh.get())
        drawMesh(*mesh, node, node.sizeFromParent ? size : sizeOnScreen(*all.c, *all.sizeCamera, boundsOf(*all.c, node)), node.opacity * opacity, inside, sides);
    visitChildren(node, set, size, opacity, all.shows);
}
void visit(Node& node, u32 set, float size, float opacity) {
    switch (x32::m32(node.table + 4 * kDrawSlot)) {
    case kDrawNode: if (node.opacity > 0.0f) visitChildren(node, set, size, opacity, ~0u); return;
    case kDrawGroup: return visitGroup(static_cast<Group&>(node), set, opacity);
    case kDrawParticles: return;                                          // they cast no shadow
    case kDrawMeshNode: if (x32::m32(node.table + 4 * kReadySlot) == kAlwaysReady) return visitMeshNode(static_cast<MeshNode&>(node), set, size, opacity);   // others may write there
    }
    if (!all.compare) each(set, [&](int i) { drawNode(*all.c, *all.walks[i], node, size, opacity, 0); });
}

// ---- the four walks of this shadow batch: all pool entries from the running one down, same scene, same size camera, same views
bool collectCameras(Cpu& c, const Scene& scene, const Walk& walk) {
    const JobPool* pool = global<Ref<JobPool>>(kJobPool).get();
    if (!pool || pool->running < 1 || pool->running >= kMost) return false;
    for (int i = 0; i <= pool->running; ++i) {
        const Job& job = pool->jobs[i];
        if (!job.object || x32::m32(job.object) != kWalkJob || !job.renderer) return false;
        Walk* w = job.renderer->walk.get();
        if (x32::m32(job.renderer.address + kSceneOfRenderer) != addressOf(&scene) || !w || !w->camera || w->renderer.address != job.renderer.address) return false;
        Camera* camera = w->camera.get();
        if (w->sizeCamera.address != walk.sizeCamera.address || camera->kind != kShadow || camera->shows != walk.camera->shows) return false;
        for (int k = 0; k < i; ++k) if (all.cameras[k] == camera) return false;
        all.cameras[i] = camera;
        all.walks[i] = w;
    }
    if (all.walks[pool->running] != &walk) return false;
    all.c = &c;
    all.count = pool->running + 1;
    all.sizeCamera = walk.sizeCamera.get();
    all.shows = walk.camera->shows;
    return true;
}
bool walkCascades(Cpu& c, const Scene& scene, const Walk& walk) {
    if (walk.camera->kind != kShadow || !fpk::g_on) return false;
    if (done.frame != fpk::FrameSerial()) done.count = 0;                 // a batch that never ran to its end: its walks may be used again
    for (int i = 0; i < done.count; ++i) if (done.walks[i] == &walk) { done.walks[i] = done.walks[--done.count]; return true; }
    if (!fpk::Cfg().walk || !collectCameras(c, scene, walk)) return false;
    u32 cameras[kMost];
    for (int i = 0; i < all.count; ++i) cameras[i] = addressOf(all.cameras[i]);
    const int way = fpk::WalkBegin(cameras, all.count);
    if (way == fpk::WALK_OFF) return false;
    all.compare = way == fpk::WALK_COMPARE;
    for (int i = 0; i < all.count; ++i) refreshWorld(*all.cameras[i]);
    for (Node* node = scene.first.get(); node; node = node->next.get()) if (all.shows & node->views) visit(*node, (1u << all.count) - 1, scene.size, 1.0f);
    fpk::WalkEnd();
    if (all.compare) return false;
    done.count = 0;
    done.frame = fpk::FrameSerial();
    for (int i = 0; i < all.count; ++i) if (all.walks[i] != &walk) done.walks[done.count++] = all.walks[i];
    return true;
}
}  // namespace
namespace x32::gfx { bool cascade_start() { if (!x32::rep_on("hot_scene", 0x00B72190)) return false; hot::ownWalk = walkCascades; return true; } }
// B10.7: recompiled for the English log lines of the included gen_src text (the object cache did not see that include change)
