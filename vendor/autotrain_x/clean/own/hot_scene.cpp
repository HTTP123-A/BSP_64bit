// hot_scene.cpp - the walk over the scene tree of one view: which nodes can be seen, and one draw entry for every visible surface, sorted into its batch.
// Every kind of node draws itself through its table; the kinds known here call each other directly.
#include "hot_scene.h"
#include "shared/mesh_levels.h"
#include <intrin.h>

namespace hot {
OwnWalk ownWalk;
TooSmall tooSmall;

namespace {
struct EntryPool { u32 unknown00; Ref<DrawEntry> entries; s32 count; };

// ---- the game
constexpr u32 kDrawNode = 0xB6D990, kDrawGroup = 0xB8EF10, kDrawMeshNode = 0xB748E0, kDrawParticles = 0xAF73A0, kDrawDetailNode = 0xAE23F0, kCollect = 0xB1DFF0;
constexpr u32 kNodeBounds = 0xB6E8C0, kGroupBounds = 0xB8F100, kAlwaysReady = 0x6EF890;
constexpr u32 kClassifyInCamera = 0xB71530, kMakeView = 0xB6FCB0, kMakeViewProjection = 0xB70490, kReserveBatch = 0xB51B50, kReserveGroup = 0xB1C500;
constexpr u32 kEffectOptions = 0xF8C27C, kMakeEffectOptions = 0x51F6B0, kDebugOptions = 0x10901CC, kMakeDebugOptions = 0x51F520;
constexpr u32 kDetailOptions = 0xF8C210, kShadowsUseDetail = 0xAD5760, kChooseDetail = 0xAE1FB0;
constexpr u32 kEntryPool = 0x108FE88, kCountUp = 0xCE221C;                // the import, so that the limit on the pool set there holds
constexpr int kDrawSlot = 8, kBoundsSlot = 18, kReadySlot = 22;
constexpr float kFadeDistance = 200.0f, kInvisible = 0.03f, kNearest = 0.01f, kFaintest = 0.0035f;
constexpr float kParticleOpacity = 1365.0f;                               // sic: the bits of kInsideAll as a number; counts as solid
constexpr u32 kFadesInView = 0x17;                                        // bit set of view kinds
constexpr u32 kInsideAll = 0x555;

inline float distance(const Vec3& a, const Vec3& b) {
    const __m128 d = _mm_sub_ps(load3(&a), load3(&b));
    return std::sqrt(dot3(d, d));
}

}  // namespace

const Sphere& boundsOf(Cpu& c, Node& node) {
    constexpr u32 kReady = 0x30;
    const u32 function = x32::m32(node.table + 4 * kBoundsSlot);
    const bool simple = function == kNodeBounds || (function == kGroupBounds && !static_cast<Group&>(node).boundsFromChildren);
    if (!simple) return *x32::gp<Sphere>(callGame(c, function, {}, addressOf(&node)));
    if ((node.boundsState & kReady) == 0) {
        refreshWorld(node);
        node.worldBounds = transformSphere(node.bounds, node.world);
        node.boundsState |= kReady;
    }
    return node.worldBounds;
}
u32 sidesOf(Cpu& c, Camera& camera, const Sphere& sphere) {
    if (camera.state & kPlanesReady) return classify(camera.planes, sphere);
    return callGame(c, kClassifyInCamera, {addressOf(&sphere)}, addressOf(&camera));
}
// a node that lies wholly inside, or whose parent does, needs no test
u32 sidesOf(Cpu& c, Camera& camera, Node& node, u32 sides) {
    if ((sides & kInsideAll) == kInsideAll || (node.boundsState & 3) == 0) return sides;
    return sidesOf(c, camera, boundsOf(c, node));
}
// 0 = fills the screen, 1 = a point: what the detail levels are chosen by
float sizeOnScreen(Cpu& c, Camera& camera, const Sphere& sphere) {
    if ((camera.state & kViewProjectionReady) == 0) callGame(c, kMakeViewProjection, {}, addressOf(&camera));
    const float depth = depthOf(sphere.centre, camera.viewProjection);
    const float radius = std::sqrt(longestRowSquared(camera.viewProjection)) * sphere.radius;
    return limit(1.0f - camera.screenScale * std::fabs(radius / (depth > kNearest ? depth : kNearest)));
}

// ---- entries
namespace {
void append(Cpu& c, EntryList& list, DrawEntry& entry, u32 reserve, s32 least) {
    if (list.count == list.capacity) callGame(c, reserve, {static_cast<u32>(std::max(2 * list.capacity, least))}, addressOf(&list));
    list.entries[list.count++].address = addressOf(&entry);
}
float fadeOf(const DrawEntry& entry, Camera& camera, float zoneShare) {
    Node& node = *entry.node.get();
    refreshWorld(camera);
    refreshWorld(node);
    float byDistance = 1.0f;
    if ((1u << (camera.kind & 31)) & kFadesInView) byDistance = limit((camera.farPlane - distance(node.place(), camera.place())) / kFadeDistance);
    return fadeBySize(*entry.mesh.get(), entry.size, zoneShare) * byDistance;
}
void collect(Cpu& c, Renderer& renderer, DrawEntry& entry) {
    const Shader& shader = *entry.surface->material->shader.get();
    const ShaderParameters& parameters = *shader.parameters.get();
    InstanceGroup* group = nullptr;
    if (const InstanceKind* kind = entry.surface->instances.get()) {
        if (kind->number < renderer.groupCount) group = renderer.groups[kind->number].get();
        if (!group) return callReplaced(c, kCollect, {addressOf(&entry)}, addressOf(&renderer));   // makes the group
    }
    if (parameters.fades) {
        entry.opacity *= fadeOf(entry, *renderer.walk->camera.get(), parameters.fadeZone);
        if (entry.opacity < kInvisible) return;
    }
    const bool solid = entry.opacity >= 1.0f;
    if (!group) return append(c, renderer.batches[solid ? shader.batch : 1]->list, entry, kReserveBatch, 0x100);
    ++(solid ? group->solid : group->faded);
    append(c, solid ? group->solidList : group->fadedList, entry, kReserveGroup, 1);
}
DrawEntry& newEntry(Cpu& c) {
    EntryPool& pool = *global<Ref<EntryPool>>(kEntryPool).get();
    const u32 number = callGame(c, global<u32>(kCountUp), {addressOf(&pool.count)});
    return pool.entries[number - 1];
}
}  // namespace

float depthInView(Cpu& c, const Walk& walk, Node& node) {
    Camera& camera = *walk.camera.get();
    if ((camera.flags & kInverseReady) == 0) callGame(c, kMakeView, {}, addressOf(&camera));
    return depthOf(boundsOf(c, node).centre, camera.inverseWorld);
}
void drawSurface(Cpu& c, const Walk& walk, Mesh& mesh, const Look& look, Surface& surface, float depth) {
    DrawEntry& entry = newEntry(c);
    entry.size = look.size;
    entry.surface.address = addressOf(&surface);
    entry.mesh.address = addressOf(&mesh);
    entry.node.address = addressOf(look.node);
    entry.camera = walk.camera;
    entry.depth = depth + surface.depthShift;
    entry.opacity = look.opacity;
    entry.sides = look.sides;
    collect(c, *walk.renderer.get(), entry);
}
void drawMesh(Cpu& c, const Walk& walk, Mesh& mesh, Look look) {
    const bool partly = (look.sides & kInsideAll) != kInsideAll;
    if (mesh.hasBounds && (partly || tooSmall)) {
        refreshWorld(*look.node);
        const Sphere sphere = transformSphere(mesh.bounds, look.node->world);
        if (partly) look.sides = sidesOf(c, *walk.camera.get(), sphere);
        if (tooSmall && look.sides != kOutside && tooSmall(c, *walk.camera.get(), sphere)) return;
    }
    if (look.sides == kOutside) return;
    if (!mesh.hasBounds && tooSmall && look.node && tooSmall(c, *walk.camera.get(), boundsOf(c, *look.node))) return;
    s32 from = 0, to = mesh.surfaceCount - 1;
    if (const auto levels = game::levelsOf(&mesh); !levels.empty()) {
        const auto level = std::ranges::find_if(levels, [&look](const game::MeshLevel& l) { return look.size >= l.from && look.size <= l.to; });
        if (level == levels.end()) return;
        from = level->firstSection;
        to = std::min(to, level->lastSection);
    }
    float depth = 0.0f;
    bool depthKnown = false;
    for (s32 i = from; i <= to; ++i) {
        Surface* surface = mesh.surfaces[i].get();
        if (!surface->triangles) continue;
        if (!depthKnown) depth = depthInView(c, walk, *look.node);
        depthKnown = true;
        for (; surface; surface = surface->next.get()) drawSurface(c, walk, mesh, look, *surface, depth);
    }
}

// ---- nodes. size and opacity come from the parent
namespace {
void drawChildren(Cpu& c, const Walk& walk, Node& node, float size, float opacity, u32 sides) {
    for (Node* child = node.firstChild.get(); child; child = child->next.get())
        if (walk.camera->shows & child->views) drawNode(c, walk, *child, size, opacity * node.opacity, sides);
}
void drawPlain(Cpu& c, const Walk& walk, Node& node, float size, float opacity, u32 sides) {   // children of a plain node are drawn in every view
    if (!(node.opacity > 0.0f)) return;
    for (Node* child = node.firstChild.get(); child; child = child->next.get()) drawNode(c, walk, *child, size, opacity * node.opacity, sides);
}
void drawGroup(Cpu& c, const Walk& walk, Group& group, float opacity, u32 sides) {
    if (!(group.opacity > 0.0f)) return;
    if (sidesOf(c, *walk.camera.get(), group, sides) == kOutside) return;
    const float size = sizeOnScreen(c, *walk.sizeCamera.get(), boundsOf(c, group));
    if (group.smallest > size) drawChildren(c, walk, group, size, opacity, sides);
}
void drawOwnMesh(Cpu& c, const Walk& walk, MeshNode& node, float size, float opacity, u32 sides) {
    Camera& camera = *walk.camera.get();
    sides = sidesOf(c, camera, node, sides);
    if (sides == kOutside) return;
    if (!node.sizeFromParent) size = sizeOnScreen(c, *walk.sizeCamera.get(), boundsOf(c, node));
    const u32 ready = x32::m32(node.table + 4 * kReadySlot);
    if (ready != kAlwaysReady && !static_cast<u8>(callGame(c, ready, {addressOf(&camera), bitsOf(size)}, addressOf(&node)))) return;
    if (Mesh* mesh = node.mesh.get()) drawMesh(c, walk, *mesh, {&node, size, node.opacity * opacity, sides});
}
void drawMeshNode(Cpu& c, const Walk& walk, MeshNode& node, float size, float opacity, u32 sides) {
    if (!(node.opacity > 0.0f)) return;
    Camera& camera = *walk.camera.get();
    if (camera.kind == kShadow) {
        refreshWorld(camera);
        refreshWorld(node);
        if (distance(node.place(), camera.place()) > node.shadowDistance) return;
    }
    drawOwnMesh(c, walk, node, size, opacity, sides);
    drawChildren(c, walk, node, size, opacity, sides);                    // they may stand outside of their parent's bounds
}
u8 option(Cpu& c, u32 options, u32 make, u32 offset) {
    const u32 object = global<u32>(options);
    return x32::m8((object ? object : callGame(c, make, {})) + offset);
}
void drawParticles(Cpu& c, const Walk& walk, ParticleNode& node, float size, float opacity, u32 sides) {
    Camera& camera = *walk.camera.get();
    const ParticleKind& kind = *node.kind.get();
    if (camera.kind == kShadow || (camera.kind == kReflection && !kind.inReflection) || (kind.group == 1 && camera.kind != kParticles)) return;
    if (option(c, kEffectOptions, kMakeEffectOptions, 5)) return;
    if (sidesOf(c, camera, boundsOf(c, node)) == kOutside || !(node.strength > kFaintest)) return;
    if (option(c, kDebugOptions, kMakeDebugOptions, 4))
        return callReplaced(c, kDrawParticles, {addressOf(&walk), bitsOf(size), bitsOf(opacity), sides}, addressOf(&node));
    Mesh& mesh = *node.mesh.get();
    if (x32::m32(mesh.surfaces[0].address + 0x10)) drawMesh(c, walk, mesh, {&node, 1.0f, kParticleOpacity, 0});
}
void drawDetailNode(Cpu& c, const Walk& walk, DetailNode& node, float size, float opacity, u32 sides) {
    if (walk.camera->kind == kShadow && !static_cast<u8>(callGame(c, kShadowsUseDetail, {}, global<u32>(kDetailOptions)))) return;
    if (node.models) drawNode(c, walk, *x32::gp<Node>(callGame(c, kChooseDetail, {walk.camera.address}, node.models)), size, opacity, sides);
}
}  // namespace
void drawNode(Cpu& c, const Walk& walk, Node& node, float size, float opacity, u32 sides) {
    const u32 function = x32::m32(node.table + 4 * kDrawSlot);
    switch (function) {
    case kDrawNode: return drawPlain(c, walk, node, size, opacity, sides);
    case kDrawGroup: return drawGroup(c, walk, static_cast<Group&>(node), opacity, sides);
    case kDrawMeshNode: return drawMeshNode(c, walk, static_cast<MeshNode&>(node), size, opacity, sides);
    case kDrawParticles: return drawParticles(c, walk, static_cast<ParticleNode&>(node), size, opacity, sides);
    case kDrawDetailNode: return drawDetailNode(c, walk, static_cast<DetailNode&>(node), size, opacity, sides);
    default: enter(c, function, {addressOf(&walk), bitsOf(size), bitsOf(opacity), sides}, addressOf(&node));
    }
}

// ---- the replaced functions
namespace {
void walkScene(Cpu& c) {
    const Scene& scene = *self<Scene>(c);
    const Walk& walk = *pointer<Walk>(c, 0);
    const bool done = ownWalk && ownWalk(c, scene, walk);
    for (Node* node = done ? nullptr : scene.first.get(); node; node = node->next.get())
        if (walk.camera->shows & node->views) drawNode(c, walk, *node, scene.size, 1.0f, 0);
    leave(c, 1);
}
template <auto DRAW, class Kind> void drawOne(Cpu& c) {
    DRAW(c, *pointer<Walk>(c, 0), *self<Kind>(c), argument<float>(c, 1), argument<float>(c, 2), argument<u32>(c, 3));
    leave(c, 4);
}
void drawGroupAlone(Cpu& c) {
    drawGroup(c, *pointer<Walk>(c, 0), *self<Group>(c), argument<float>(c, 2), argument<u32>(c, 3));
    leave(c, 4);
}
void drawMeshAlone(Cpu& c) {
    const Look look{pointer<Node>(c, 1), argument<float>(c, 2), argument<float>(c, 3), argument<u32>(c, 4)};
    drawMesh(c, *pointer<Walk>(c, 0), *self<Mesh>(c), look);
    leave(c, 5);
}
void collectAlone(Cpu& c) {
    collect(c, *self<Renderer>(c), *pointer<DrawEntry>(c, 0));
    leave(c, 1);
}

x32::Rep replaced[] = {
    {0xB72190, "hot_scene", "walkScene", walkScene},
    {kDrawNode, "hot_scene", "drawPlain", drawOne<drawPlain, Node>},
    {kDrawGroup, "hot_scene", "drawGroup", drawGroupAlone},
    {kDrawMeshNode, "hot_scene", "drawMeshNode", drawOne<drawMeshNode, MeshNode>},
    {kDrawParticles, "hot_scene", "drawParticles", drawOne<drawParticles, ParticleNode>},
    {kDrawDetailNode, "hot_scene", "drawDetailNode", drawOne<drawDetailNode, DetailNode>},
    {0xB72F80, "hot_scene", "drawMesh", drawMeshAlone},
    {kCollect, "hot_scene", "collect", collectAlone},
};
const bool registered = [] { for (x32::Rep& r : replaced) x32::rep_own(&r); return true; }();
}  // namespace
int keepScene() { return registered; }
}  // namespace hot
extern "C" int x64_keep_hot_scene() { return hot::keepScene(); }
