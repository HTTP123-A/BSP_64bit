// scene_walk.cpp (module hot_scene) - the walk over the scene tree of one view: which nodes can be seen, and one draw entry for every visible surface, sorted into its batch.
// Every kind of node draws itself through its table; the kinds known here call each other directly.
#include "../../../d3d9/frame_audit.h"
#include "own/camera_input/lens.h"
#include "../shared/owners.h"
#include "scene_walk.h"
#include "visibility.h"
#include "../mission/worlds_ended.h"
#include "sprite_bounds.h"
#include <unordered_map>
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../shared/mesh_levels.h"
#include "../render/render_entries.h"
#include <intrin.h>
#include "../exe/addresses.h"
#include "own/weapons/scale_fire.h"
#include "own/weapons/missiles/missile_look_marks.h"

namespace hot { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace hot {
OwnWalk ownWalk;
TooSmall tooSmall;
KeepsLastLevel keepsLastLevel;

namespace {
struct EntryPool { u32 unknown00; Ref<DrawEntry> entries; s32 count; };

// ---- the game
constexpr int kDrawSlot = 8, kBoundsSlot = 18, kReadySlot = 22;
constexpr s32 kBatchLeastEntries = 256;                                   // a batch list grows by at least this many entries
constexpr float kInvisible = 0.03f, kNearest = 0.01f, kFaintest = 0.0035f;
constexpr float kParticleOpacity = 1365.0f;                               // sic: the bits of kInsideAllMask as a number; counts as solid
constexpr u32 kFadesInViewBits = 0x17;                                    // bit set of view kinds
constexpr u32 kInsideAllMask = 0x555;                                    // 2 bits per plane of the view, 01 = inside

inline float distance(const Vec3& a, const Vec3& b) {
    const __m128 d = _mm_sub_ps(load3(&a), load3(&b));
    return std::sqrt(dot3(d, d));
}

}  // namespace

static u32 boundsFunction(const Node& node) { return x32::m32(node.table + 4 * kBoundsSlot); }
const Sphere& boundsOf(Cpu& c, Node& node) {
    constexpr u32 kReadyFlags = 0x30;
    const u32 function = boundsFunction(node);
    const bool simple = function == exe::fn::hotScene::nodeBounds || (function == exe::fn::hotScene::groupBounds && !static_cast<Group&>(node).boundsFromChildren);
    if (!simple) return *x32::gp<Sphere>(callGame(c, function, {}, addressOf(&node)));
    if ((node.boundsState & kReadyFlags) == 0) {
        refreshWorld(node);
        node.worldBounds = transformSphere(node.bounds, node.world);
        node.boundsState |= kReadyFlags;
    }
    return node.worldBounds;
}
u32 sidesOf(Cpu& c, Camera& camera, const Sphere& sphere) {
    if (camera.state & kPlanesReady) return classify(camera.planes, sphere);
    return callGame(c, exe::fn::effects::isInView, {addressOf(&sphere)}, addressOf(&camera));
}
// a node that lies wholly inside, or whose parent does, needs no test
u32 sidesOf(Cpu& c, Camera& camera, Node& node, u32 sides) {
    if ((sides & kInsideAllMask) == kInsideAllMask || (node.boundsState & 3) == 0) return sides;
    return sidesOf(c, camera, boundsOf(c, node));
}
// 0 = fills the screen, 1 = a point: what the detail levels are chosen by
float sizeOnScreen(Cpu& c, Camera& camera, const Sphere& sphere) {
    if ((camera.state & kViewProjectionReady) == 0) callGame(c, exe::fn::planes::viewOfCamera, {}, addressOf(&camera));
    const float depth = depthOf(sphere.centre, camera.viewProjection);
    const float radius = std::sqrt(longestRowSquared(camera.viewProjection)) * sphere.radius;
    return limit(1.0f - camera.screenScale * std::fabs(radius / (depth > kNearest ? depth : kNearest)));
}

// ---- entries
namespace {
void append(Cpu& c, EntryList& list, DrawEntry& entry, u32 reserve, s32 least) {
    const bool grow = list.count == list.capacity;
    if (grow) {
        // Remember recent growth only for the same batch. Groups can be tiny.
        struct Hint { EntryList* list; s32 capacity; };
        static thread_local Hint recent[64]{};
        const u32 target = addressOf(&list);
        auto& hint = recent[(target >> 4) & 63];
        s32 next = std::max(2 * list.capacity, least);
        if (least == kBatchLeastEntries) {
            if (!list.capacity && hint.list == &list) next = hint.capacity;
            hint = {&list, std::clamp(next, least, 4096)};
        }
        callGame(c, reserve, {static_cast<u32>(next)}, target);
    }
    list.entries[list.count++].address = addressOf(&entry);
}
// [scale_fire] unit_clip=0: is this a ship or gun material (asked once per shader, kept per thread)
bool unitShader(const Shader& shader) {
    struct Seen { const Shader* shader; bool unit; };
    static thread_local Seen seen[256]{};
    static thread_local uint32_t shaderWorld;
    const auto world = ::mission_end::worldsEnded.load();
    if (shaderWorld != world) {
        for (auto& entry : seen) entry = {};
        shaderWorld = world;
    }
    Seen& slot = seen[(reinterpret_cast<uintptr_t>(&shader) >> 4) & 255];
    if (slot.shader != &shader) slot = {&shader, shader.name && ::scale_fire::unitMaterial(shader.name.get(), shader.nameLength)};
    return slot.unit;
}
float fadeOf(const DrawEntry& entry, Camera& camera, float zoneShare, const Shader& shader) {
    Node& node = *entry.node.get();
    refreshWorld(camera);
    refreshWorld(node);
    float byDistance = 1.0f;
    const bool isMissile = weapons::missile::look::isModelNode(addressOf(&node));   // ours: drawn past the scene's ObjectRenderClip, as the ships
    if (((1u << (camera.kind & 31)) & kFadesInViewBits) && !isMissile) {   // view kinds 0 (the main view), 1, 2, 4: the game camera is kind 0 (camera.cpp setKind)
        const bool unitClip = ::scale_fire::settings().unitClip;
        byDistance = ::scale_fire::clipShare(camera.farPlane, distance(node.place(), camera.place()), optics::fadeDistance, !unitClip && unitShader(shader), unitClip);
    }
    return fadeBySize(*entry.mesh.get(), entry.size, zoneShare) * byDistance;
}
DrawEntry& newEntry() {
    EntryPool& pool = *owners::renderEntries<Ref<EntryPool>>().get();
    return pool.entries[::game::render::takeRenderPlace(pool.count)];        // memreview: the one without a bound: more surfaces than places in one frame wrote behind the list
}
// The first thing of a kind that is drawn as copies: its group gets a name, and for the solid and the faded copies each a model with room for 4096 copies.
InstanceGroup& makeGroup(Renderer& renderer, const DrawEntry& entry) {
    using game::String; using game::OwnedString;
    constexpr u32 kGroupBytes = sizeof(InstanceGroup);
    constexpr s32 kFirstRoom = 8, kColours = 5;
    static constexpr float kColour[kColours][4] = {{1, 0, 0, 1}, {0, 1, 0, 1}, {0, 0, 1, 1}, {1, 1, 0, 1}, {1, 0, 1, 1}};   // tells the kinds apart; the game's list has a sixth one, never used
    const InstanceKind& kind = *entry.surface->instances.get();
    const auto nameOf = [&] { return game::call<const String*>(exe::fn::node::nameOf, entry.node.get()); };
    const auto join = [](const String* first, OwnedString& out, const String* second) { return game::call<const String*>(exe::fn::other::BSP_NativeString_Concat, first, {&out, second}); };

    if (kind.number >= renderer.groups.count) game::call(exe::fn::other::BSP_InstanceGroupPointers_ResizeCleared, &renderer.groups, {kind.number + 1});
    auto& group = *game::call<InstanceGroup*>(exe::fn::other::BSP_InstanceGroup_Construct, game::allocate(kGroupBytes));
    renderer.groups.items[kind.number].address = addressOf(&group);
    game::callRegisters(exe::fn::render::InstanceBinding_AssignRetained, &group, &entry.surface->instances);
    {
        const OwnedString between(" - ");
        OwnedString effectPart, whole;
        join(game::call<const String*>(exe::fn::render::effectName, entry.surface->material->shader.get()), effectPart, &between);
        group.name.assign(*join(&effectPart, whole, nameOf()));
    }
    for (int side = 0; side < 2; ++side) {                                // 0 = solid, 1 = faded
        (side == 0 ? group.solid : group.faded) = 0;
        group.drawnAs[side].address = addressOf(&newEntry());
        {
            OwnedString name;
            {
                const OwnedString prefix("instanced - ");
                join(&prefix, name, nameOf());
            }
            group.models[side].address = game::callRegisters(exe::fn::scene::InstanceGeometry_CreateGeneratedModel, &name, kind.generator, {entry.mesh.get(), entry.surface.get()});
        }
        const void* mesh = game::call<const void*>(exe::fn::effects::geometry, group.models[side].get(), {0});
        const auto* section = game::call<const Surface*>(exe::fn::effects::part, mesh, {0});
        std::memcpy(game::call<float*>(exe::fn::menu::materialColour, section->material.get(), {0}), kColour[static_cast<u32>(kind.number) % kColours], sizeof(kColour[0]));
        game::call(exe::fn::hotScene::reserveGroup, side == 0 ? &group.solidList : &group.fadedList, {kFirstRoom});
    }
    GroupList& made = renderer.madeGroups;
    if (made.count == made.capacity) game::call(exe::fn::other::BSP_InstanceGroupPointers_Reserve, &made, {std::max(2 * made.capacity, 1)});
    made.items[made.count++].address = addressOf(&group);
    return group;
}
void collect(Cpu& c, Renderer& renderer, DrawEntry& entry) {
    const Shader& shader = *entry.surface->material->shader.get();
    const ShaderParameters& parameters = *shader.parameters.get();
    if (parameters.fades) {
        entry.opacity *= fadeOf(entry, *renderer.walk->camera.get(), parameters.fadeZone, shader);
        if (entry.opacity < kInvisible) return;
    }
    const bool solid = entry.opacity >= 1.0f;
    const InstanceKind* kind = entry.surface->instances.get();
    if (!kind) return append(c, renderer.batches[solid ? shader.batch : 1]->list, entry, exe::fn::hotScene::reserveBatch, kBatchLeastEntries);
    InstanceGroup* group = kind->number < renderer.groups.count ? renderer.groups.items[kind->number].get() : nullptr;
    if (!group) group = &makeGroup(renderer, entry);
    ++(solid ? group->solid : group->faded);
    return append(c, solid ? group->solidList : group->fadedList, entry, exe::fn::hotScene::reserveGroup, 1);
}
}  // namespace

float depthInView(Cpu& c, const Walk& walk, Node& node) {
    Camera& camera = *walk.camera.get();
    if ((camera.flags & kInverseReady) == 0) callGame(c, exe::fn::cameraInput::viewOfCamera, {}, addressOf(&camera));
    return depthOf(boundsOf(c, node).centre, camera.inverseWorld);
}
void drawSurface(Cpu& c, const Walk& walk, Mesh& mesh, const Look& look, Surface& surface) {
    DrawEntry& entry = newEntry();
    entry.size = look.size;
    entry.surface.address = addressOf(&surface);
    entry.mesh.address = addressOf(&mesh);
    entry.node.address = addressOf(look.node);
    entry.camera = walk.camera;
    entry.depth = depthInView(c, walk, *look.node) + surface.depthShift;
    entry.opacity = look.opacity;
    entry.sides = look.sides;
    collect(c, *walk.renderer.get(), entry);
    constexpr u32 kMainView = 0;
    if (walk.camera->kind == kMainView && entry.opacity >= kInvisible) weapons::missile::look::nodeDrawn(entry.node.address);   // a missile was handed to the picture ("MSL look")
}
// Use the mesh bound even when the parent passed all planes. Never refresh a game cache here.
void auditSection(const Walk& walk, Mesh& mesh, const Look& look, Surface& surface, bool first) {
    using namespace frameaudit;
    const auto& eye=*walk.camera.get();
    const auto view=camera(&eye,eye.kind);
    const auto copies=surface.copies;
    const Count tris=Count(surface.triangles)*(copies>1 && copies<=0x7fffffff ? copies : 1);
    const auto* material=surface.instances || copies>1 ? nullptr : surface.material.get();
    scene().submit(view,reinterpret_cast<std::uintptr_t>(&mesh),reinterpret_cast<std::uintptr_t>(material),
                   reinterpret_cast<std::uintptr_t>(&surface),tris,first);
    if (!mesh.hasBounds || !look.node || !(look.node->flags & kWorldReady) ||
        !(eye.state & kViewProjectionReady) || !(mesh.bounds.radius>0)) return;
    if (target.eye!=&eye) return;
    const auto width=target.width, height=target.height;
    if (!width || !height || width>32768 || height>32768) return;
    const auto& b=mesh.bounds;
    float clip[8][4];
    for (int i=0;i<8;++i) {
        Vec3 point{b.centre.x+(i&1 ? b.radius : -b.radius),b.centre.y+(i&2 ? b.radius : -b.radius),
                   b.centre.z+(i&4 ? b.radius : -b.radius)};
        Sphere world{};
        _mm_storeu_ps(&world.centre.x,transformPoint(point,look.node->world));
        _mm_storeu_ps(clip[i],transformPoint(world.centre,eye.viewProjection));
    }
    Row bounds;
    auto fog=optics::camera(&eye).fog;
    bounds.box(clip,float(width),float(height),fog && eye.kind!=kShadow ? optics::fog(fog).end : 0,tris);
    auto& row=scene().rows[view];
    for (int i=Tested;i<=FogTris;++i) row.n[SceneTested+i-Tested]+=bounds.n[i];
}
namespace {
const game::MeshLevel* stableLevel(const Walk& walk, const Look& look, const Mesh& mesh,
                                   std::span<const game::MeshLevel> levels, const game::MeshLevel* found) {
    if (!look.node || levels.size() < 2) return found;
    struct Choice { const Mesh* mesh; size_t index; };
    static thread_local std::unordered_map<const Camera*, std::unordered_map<const Node*, Choice>> views;
    static thread_local uint32_t viewWorld;
    const auto world = ::mission_end::worldsEnded.load();
    if (viewWorld != world || views.size() > 64) {
        views.clear();
        viewWorld = world;
    }
    auto& history = views[walk.sizeCamera.get()];
    if (history.size() > 65536) history.clear();
    auto& last = history[look.node];
    if (last.mesh == &mesh && last.index < levels.size()) {
        const auto& prior = levels[last.index];
        if (visibility::retain(look.size, prior.from, prior.to)) return &prior;
    }
    last = {&mesh, size_t(found - levels.data())};
    return found;
}
}
void drawMesh(Cpu& c, const Walk& walk, Mesh& mesh, Look look) {
    constexpr u32 kSectionCountMask = 0x3FFFFFFF;                  // the exe walks a pointer to surfaces + 4 * count, which wraps at 4 GB
    const bool partly = (look.sides & kInsideAllMask) != kInsideAllMask;
    if (mesh.hasBounds && (partly || tooSmall)) {
        refreshWorld(*look.node);
        const Sphere sphere = transformSphere(mesh.bounds, look.node->world);
        if (partly) look.sides = sidesOf(c, *walk.camera.get(), sphere);
        if (tooSmall && look.sides != kOutside && tooSmall(c, *walk.camera.get(), sphere)) return;
    }
    if (look.sides == kOutside) return;
    if (!mesh.hasBounds && tooSmall && look.node && tooSmall(c, *walk.camera.get(), boundsOf(c, *look.node))) return;
    bool firstSurface = true;
    const auto drawChain = [&](Surface* surface) {                        // a surface with triangles, then everything chained after it
        if (!surface->triangles) return;
        for (; surface; surface = surface->next.get()) {
            if (frameaudit::enabled) {
                auditSection(walk,mesh,look,*surface,firstSurface);
                firstSurface = false;
            }
            drawSurface(c, walk, mesh, look, *surface);
        }
    };
    const auto fits = [&look](const game::MeshLevel& l) { return look.size >= l.from && look.size <= l.to; };
    const game::MeshLevel* level = nullptr;
    if (const s32 count = game::MeshLevels::of(&mesh).count; count < 0 || count > game::kLevelsInMesh) {
        // a count the game never writes: walk the list as 0xB72F80 does, to begin + 16 * count with 32-bit wrap (0 steps when it wraps onto its start)
        const u32 begin = addressOf(&game::MeshLevels::of(&mesh).level[0]), end = begin + static_cast<u32>(count) * sizeof(game::MeshLevel);
        for (u32 at = begin; at != end && !level; at += sizeof(game::MeshLevel))
            if (fits(*x32::gp<game::MeshLevel>(at))) level = x32::gp<game::MeshLevel>(at);
        if (!level) return;
    } else if (const auto levels = game::levelsOf(&mesh); !levels.empty()) {
        const auto found = std::ranges::find_if(levels, fits);
        if (found == levels.end()) {
            if (!keepsLastLevel || !look.node || walk.camera->kind == kShadow || walk.camera->kind == kReflection) return;
            const auto last = std::ranges::max_element(levels, {}, &game::MeshLevel::to);
            if (!(look.size > last->to) || !keepsLastLevel(*look.node, look.size, *last)) return;
            level = &*last;
        } else level = stableLevel(walk, look, mesh, levels, &*found);
    }
    if (level) {
        if (level->firstSection > level->lastSection) return;
        for (s32 i = level->firstSection;; ++i) {                         // as 0xB72F80: the count is checked at every step, a section past it is skipped
            if (i < mesh.surfaceCount) drawChain(mesh.surfaces[i].get());
            if (i >= level->lastSection) return;
        }
    }
    const u32 sections = static_cast<u32>(mesh.surfaceCount) & kSectionCountMask;
    for (u32 i = 0; i != sections; ++i) drawChain(mesh.surfaces[static_cast<s32>(i)].get());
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
    if (ready != exe::fn::hotScene::alwaysReady && !static_cast<u8>(callGame(c, ready, {addressOf(&camera), bitsOf(size)}, addressOf(&node)))) return;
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
    if (option(c, owners::effectOptionsPlace(), exe::fn::effects::modelOptions, 5)) return;
    if (sidesOf(c, camera, boundsOf(c, node)) == kOutside || !(node.strength > kFaintest)) return;
    if (option(c, owners::debugOptionsPlace(), exe::fn::hotScene::makeDebugOptions, 4))
        return callReplaced(c, exe::fn::hotScene::drawParticles, {addressOf(&walk), bitsOf(size), bitsOf(opacity), sides}, addressOf(&node));
    Mesh& mesh = *node.mesh.get();
    if ((camera.state & kPlanesReady) && camera.planes.count <= 16) {
        const auto it = sprites::buffers.find(&node);
        if (it != sprites::buffers.end() && it->second.mesh == &mesh) {
            for (int i = 0; i < camera.planes.count; ++i) {
                const auto& p = camera.planes.planes[i];
                if (it->second.outside(p.normal.x, p.normal.y, p.normal.z, p.distance)) return;
            }
        }
    }
    if (x32::m32(mesh.surfaces[0].address + 0x10)) drawMesh(c, walk, mesh, {&node, 1.0f, kParticleOpacity, 0});
}
void drawDetailNode(Cpu& c, const Walk& walk, DetailNode& node, float size, float opacity, u32 sides) {
    if (walk.camera->kind == kShadow && !static_cast<u8>(callGame(c, exe::fn::hotScene::shadowsUseDetail, {}, owners::foliage<u32>()))) return;
    if (node.models) drawNode(c, walk, *x32::gp<Node>(callGame(c, exe::fn::hotScene::chooseDetail, {walk.camera.address}, node.models)), size, opacity, sides);
}
}  // namespace
void drawNode(Cpu& c, const Walk& walk, Node& node, float size, float opacity, u32 sides) {
    if (frameaudit::enabled) ++frameaudit::scene().rows[frameaudit::camera(walk.camera.get(),walk.camera->kind)].n[frameaudit::Nodes];
    const u32 function = x32::m32(node.table + 4 * kDrawSlot);
    switch (function) {
    case exe::fn::scene::drawChildren: return drawPlain(c, walk, node, size, opacity, sides);
    case exe::fn::hotScene::drawGroup: return drawGroup(c, walk, static_cast<Group&>(node), opacity, sides);
    case exe::fn::hotScene::drawMeshNode: return drawMeshNode(c, walk, static_cast<MeshNode&>(node), size, opacity, sides);
    case exe::fn::hotScene::drawParticles: return drawParticles(c, walk, static_cast<ParticleNode&>(node), size, opacity, sides);
    case exe::fn::hotScene::drawDetailNode: return drawDetailNode(c, walk, static_cast<DetailNode&>(node), size, opacity, sides);
    default: enter(c, function, {addressOf(&walk), bitsOf(size), bitsOf(opacity), sides}, addressOf(&node));
    }
}

// ---- the replaced functions
namespace {
void walkScene(Cpu& c) {
    const Scene& scene = *self<Scene>(c);
    const Walk& walk = *pointer<Walk>(c, 0);
    frameaudit::Timer timer(frameaudit::Walk);
    frameaudit::ViewScope scope;
    if (frameaudit::enabled) frameaudit::current=frameaudit::camera(walk.camera.get(),walk.camera->kind);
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
    {exe::fn::scene::drawChildren, "hot_scene", "drawPlain", drawOne<drawPlain, Node>},
    {exe::fn::hotScene::drawGroup, "hot_scene", "drawGroup", drawGroupAlone},
    {exe::fn::hotScene::drawMeshNode, "hot_scene", "drawMeshNode", drawOne<drawMeshNode, MeshNode>},
    {exe::fn::hotScene::drawParticles, "hot_scene", "drawParticles", drawOne<drawParticles, ParticleNode>},
    {exe::fn::hotScene::drawDetailNode, "hot_scene", "drawDetailNode", drawOne<drawDetailNode, DetailNode>},
    {0xB72F80, "hot_scene", "drawMesh", drawMeshAlone},
    {exe::fn::hotScene::collect, "hot_scene", "collect", collectAlone},
};
const bool registered = [] { for (x32::Rep& r : replaced) x32::rep_own(&r); return true; }();
}  // namespace
int keepScene() { return registered; }
}  // namespace hot
extern "C" int x64_keep_hot_scene() { return hot::keepScene(); }
extern "C" const x32::Fn k3a_00B72190 = &::hot::walkScene; extern "C" void k3_00B72190(x32::Cpu& c) { k3a_00B72190(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B72F80 = &::hot::drawMeshAlone; extern "C" void k3_00B72F80(x32::Cpu& c) { k3a_00B72F80(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B748E0 = &::hot::drawOne<&hot::drawMeshNode,hot::MeshNode>; extern "C" void k3_00B748E0(x32::Cpu& c) { k3a_00B748E0(c); }   // K3 direct target (batch 6: adapter of this module)
