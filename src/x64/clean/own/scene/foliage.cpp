// foliage.cpp - what of the bushes and trees is in the picture. For every camera the visible cells become sections of a mesh, anew in every picture.
#include "../../../d3d9/frame_audit.h"
#include "own/camera_input/lens.h"
#include "../shared/owners.h"
#include "foliage.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"
#include <span>

namespace game {
namespace {
using namespace scene;
constexpr int kSetWorldPlace = 13;
constexpr const char* kBrightnessName = "cDiffuseFactor";

// ---- a box and a set of planes; their normals look inwards
enum Side : u32 { kCrossed = 0, kInside = 1, kOutside = 2 };
Side sideOf(s32 count, const Plane* planes, const Vec3* middle, const Vec3* half) {
    Side side = kInside;
    for (const Plane& p : std::span(planes, static_cast<size_t>(std::max(count, 0)))) {
        const float reach = dot(magnitude(p.normal), *half), distance = dot(p.normal, *middle) - p.distance;
        if (-reach > distance) return kOutside;
        if (reach > distance) side = kCrossed;
    }
    return side;
}

// ---- bushes
struct BushView {                                                         // for one camera
    s32 planeCount;
    Plane planes[16];
    Ref<CountedObject> vertices;
    Ref<Mesh> mesh;
    Ref<CountedObject> farMaterial, nearMaterial;
    u8 showsCells;
    u8 a[3];
    Vec3 eye;
    Ref<CountedObject> layout;
};
static_assert(offsetof(BushView, vertices) == 0x104 && offsetof(BushView, showsCells) == 0x114 && offsetof(BushView, layout) == 0x124);

s32 addBushRange(BushCell* cell, const BushView* view, s32 before, const BushGroup* group) {          // answers a number for statistics only; the game counts some cells twice
    const Side side = sideOf(view->planeCount, view->planes, &cell->middle, &cell->half);
    if (side == kOutside) return before;
    if (side == kCrossed && cell->quarterCount) {
        s32 sum = before;
        for (int i = 0; i < 4; ++i) if (BushCell* quarter = cell->quarters[i].get()) sum += addBushRange(quarter, view, sum, group);
        return sum;
    }
    const s32 indices = cell->lastIndex - cell->firstIndex + 1;
    if (frameaudit::enabled && side==kCrossed && indices>0 && group && group->isShown) {
        auto& row=frameaudit::scene().rows[frameaudit::current];
        ++row.n[frameaudit::BushCells];
        row.n[frameaudit::BushTriangles]+=indices/3;
        auto missed=[&](float x,float z) {
            Vec3 centre=cell->middle;
            centre.x+=(2*x-1)*cell->half.x;
            centre.z+=(2*z-1)*cell->half.z;
            const Vec3 vertical{0,cell->half.y,0};
            return sideOf(view->planeCount,view->planes,&centre,&vertical)==kOutside;
        };
        const auto* root=group->cells.get();
        const int all=root->lastIndex-root->firstIndex+1;
        if (all>0 && group->bushes>0)
            row.n[frameaudit::BushWaste]+=frameaudit::estimate(frameaudit::Count(indices)*group->bushes/all,missed);
        row.n[frameaudit::FoliageTris]+=frameaudit::estimate(indices/3,missed);
    }
    const float distance = length(cell->middle - view->eye);
    NewSection section;
    section.setMaterial((distance > (*x32::gp<Foliage>(owners::foliage<u32>())).nearSight ? view->farMaterial : view->nearMaterial).get());
    section->firstIndex = section->firstVertex = cell->firstIndex;
    section->vertices = indices;
    section->triangles = static_cast<s32>(static_cast<u32>(indices) / 3);
    section->distance = distance;
    section.addStream(view->vertices.get());
    section.setLayout(view->layout.get());
    section.appendTo(view->mesh.get());
    if (view->showsCells) call(::game::exe::fn::scene::showBushCell, cell, {0xFFFFFFFFu, 0.0f});
    return before + indices;
}
s32 addCells(BushCell* cell, const BushView* view, s32 before) {
    return addBushRange(cell,view,before,nullptr);
}
SceneNode* makeBushes(BushGroup* group, Camera* camera) {                 // a model with the visible cells; it lives until forgetBushes()
    constexpr u32 kModelBytes = 0x184;
    constexpr float kKeep = -1.0f, kMargin = 50.0f;                       // numbers of the model that stay; metres around the picture
    constexpr s32 kFirstRoom = 4;
    auto* model = call<SceneNode*>(::game::exe::fn::menu::allocateNode, kModelBytes);
    if (model) {
        const OwnedString name("BushOjjekt");
        model = call<SceneNode*>(::game::exe::fn::effects::generatedModel, model, {&name});
    }
    const Sight sight(camera, optics::camera(camera).nearest, (*x32::gp<Foliage>(owners::foliage<u32>())).sight);
    Mesh* mesh = newMesh();
    call(::game::exe::fn::menu::setMesh, model, {0, mesh, kKeep, kKeep});
    call(::game::exe::fn::menu::setCorners, mesh, {0, group->vertices.get()});
    call(::game::exe::fn::mesh::forgetSections, mesh);

    BushView view;
    const PlaneSet& planes = *call<const PlaneSet*>(::game::exe::fn::scene::cameraPlanes, camera);
    view.planeCount = std::min<s32>(planes.count, std::size(view.planes));
    for (s32 i = 0; i < view.planeCount; ++i) {
        view.planes[i] = planes.entries[i].plane;
        view.planes[i].distance -= kMargin;
    }
    view.vertices.address = group->vertices.address;
    view.layout.address = group->layout.address;
    view.nearMaterial.address = group->nearMaterial.address;
    view.farMaterial.address = group->farMaterial.address;
    setRef(view.mesh, mesh);
    view.showsCells = 0;
    view.eye = worldOf(camera).place.v;
    frameaudit::ViewScope scope;
    if (frameaudit::enabled) frameaudit::current=frameaudit::camera(camera,camera->kind);
    group->drawn = addBushRange(group->cells.get(), &view, 0, group);
    if (!group->isShown) call(::game::exe::fn::mesh::forgetSections, mesh);
    letGo(mesh);

    callVirtual(model, kSetWorldPlace, {&worldOf(group->node.get())});
    const Guard guard(&group->lock);
    Ref<SceneNode> made;
    setRef(made, model);
    if (group->models.count == group->models.capacity) group->models.reserve(std::max(2 * group->models.capacity, kFirstRoom));
    group->models.append(made);
    return model;
}
void forgetBushes(BushGroup* group) {                                     // the models of the last picture
    for (Ref<SceneNode>& model : group->models) if (model) { call(::game::exe::fn::effects::endNode, model.get()); model.address = 0; }
    auto& models = group->models;                                          // resize(0) of this array (AE19B0): its reserve (AE1440) makes room for 4 at least
    if (0 > models.capacity) models.reserve(4);
    for (s32 i = models.count; i < 0; ++i) if (auto* to = models.place(i)) to->address = 0;
    models.count = 0;
}
struct DrawOrder { u8 a[8]; Ref<Camera> camera; };
void drawBushNode(SceneNode* node, DrawOrder* order, u32 a, u32 b, u32 c) {                                        // stands in the scene and is drawn as what its group makes
    constexpr int kDraw = 8;
    Camera* camera = order->camera.get();
    if (camera->kind == kShadowCamera && !(*x32::gp<Foliage>(owners::foliage<u32>())).bushShadows) return;
    auto* group = x32::gp<BushGroup>(x32::m32(addressOf(node) + sizeof(ModelNode)));
    if (group) callVirtual(makeBushes(group, camera), kDraw, {order, a, b, c});
}

// ---- trees: one shape, drawn once for every place
Vec3 corner(const Area& area, float low, float high, const Vec3& direction, bool isFar) {                          // the corner of a box that lies farthest along direction, or the nearest
    const auto pick = [isFar](float d, float a, float b) { return (d >= 0) == isFar ? std::max(a, b) : std::min(a, b); };
    return {pick(direction.x, area.lowX, area.highX), (direction.y >= 0) == isFar ? high : low, pick(direction.z, area.lowZ, area.highZ)};
}
enum PlaneSide : u32 { kTreesOutside = 0, kTreesInside = 1, kTreesCrossed = 10 };
PlaneSide sideOfPlane(const TreeCell* cell, Vec3 normal, float distance, const Vec3& ground) {
    const auto beyond = [&](bool isFar) { return static_cast<float>(dot(corner(cell->area, cell->low, cell->high, normal, isFar) + ground, normal)) - distance; };
    if (beyond(true) < 0) return kTreesOutside;
    return beyond(false) > 0 ? kTreesInside : kTreesCrossed;
}
Vec3 placeOfGround(HeightField* ground) { return worldOf(callVirtual<SceneNode*>(ground, kNode)).place.v; }
PlaneSide sideOfPlaneOnGround(const TreeCell* cell, float x, float y, float z, float distance, HeightField* ground) { return sideOfPlane(cell, {x, y, z}, distance, placeOfGround(ground)); }

struct TreeView {
    const PlaneSet* planes;
    HeightField* ground;                                                  // its place is asked for each plane, as 0xAE47E0 does
    CountedObject *places, *shape, *layout, *material;
    Mesh* mesh;
    s32 vertices, triangles;
};
void addTrees(TreeCell* cell, const TreeView& view, s32 count) {
    constexpr u32 kStreamBytes = 0x74, kPerCopy = 0x80000000, kHowOften = 0x54;
    constexpr int kUse = 8, kCount = 9;
    constexpr s32 kBytesOfPlace = 32;
    NewSection section;
    section.setLayout(view.layout);
    section.setMaterial(view.material);
    const u32 use = callVirtual(view.places, kUse), all = callVirtual(view.places, kCount);
    auto* part = call<CountedObject*>(::game::exe::fn::render::take, kStreamBytes);       // the places of this cell only: a stream that begins later in the same memory
    const u32 memory = x32::m32(addressOf(view.places) + 0x58);
    call(::game::exe::fn::scene::constructPart, part, {use, all, memory, cell->firstTree * kBytesOfPlace});
    x32::m32(addressOf(part) + kHowOften) = kPerCopy;
    section.addStream(view.shape);
    section.addStream(part);
    section->vertices = view.vertices;
    section->triangles = view.triangles;
    section->copies = count;
    section.appendTo(view.mesh);
    letGo(part);
    cell->places.address = 0;                                             // the exe keeps the part here while it builds the section, then empties it
}
s32 addTreeCells(TreeCell* cell, const TreeView& view, s32 before) {      // answers how many trees are drawn
    u32 sides = 0;
    Vec3 ground{};
    for (s32 i = view.planes->count; i-- > 0;) {
        const Plane& p = view.planes->entries[i].plane;
        ground=placeOfGround(view.ground);
        const PlaneSide side = sideOfPlane(cell, p.normal, p.distance, ground);
        if (side == kTreesOutside) return before;
        sides += side;
    }
    worldOf(callVirtual<SceneNode*>(view.ground, kNode));                // the exe asks the ground's node once more and brings its world up to date
    constexpr u32 kInsideOfAll = 6 * kTreesInside;
    if (sides != kInsideOfAll && cell->quarterCount) {
        for (const Ref<TreeCell>& quarter : cell->quarters) if (quarter) before = addTreeCells(quarter.get(), view, before);
        return before;
    }
    const s32 count = cell->lastTree - cell->firstTree + 1;
    if (frameaudit::enabled && sides!=kInsideOfAll && count>0) {
        auto& row=frameaudit::scene().rows[frameaudit::current];
        ++row.n[frameaudit::TreeCells];
        row.n[frameaudit::Trees]+=count;
        const auto waste=frameaudit::estimate(count,[&](float x,float z) {
            const auto& a=cell->area;
            const float px=a.lowX+x*(a.highX-a.lowX), pz=a.lowZ+z*(a.highZ-a.lowZ);
            for (int i=0;i<view.planes->count;++i) {
                const auto& plane=view.planes->entries[i].plane;
                const Vec3 point{px,plane.normal.y>=0 ? cell->high : cell->low,pz};
                if (dot(point+ground,plane.normal)<plane.distance) return true;
            }
            return false;
        });
        row.n[frameaudit::TreeWaste]+=waste;
        if (view.triangles>0) row.n[frameaudit::FoliageTris]+=waste*view.triangles;
    }
    addTrees(cell, view, count);
    return before + count;
}
s32 addTreesInPicture(TreeCell* cell, Camera* camera, HeightField* ground, CountedObject* places, CountedObject* shape, CountedObject* layout, Mesh* mesh, CountedObject* material, s32 before, s32 vertices, s32 triangles) {
    frameaudit::ViewScope scope;
    if (frameaudit::enabled) frameaudit::current=frameaudit::camera(camera,camera->kind);
    return addTreeCells(cell, {call<const PlaneSet*>(::game::exe::fn::scene::cameraPlanes, camera), ground, places, shape, layout, material, mesh, vertices, triangles}, before);
}
void showTrees(TreeGroup* group, Camera* camera) {
    call(::game::exe::fn::mesh::forgetSections, group->mesh.get());
    {
        const Sight sight(camera, optics::foliageNear, optics::foliageFar);
        const TreeKind& kind = *group->kind.get();
        group->drawn = addTreesInPicture(group->cells.get(), camera, group->ground.get(), group->places.get(), group->shape.get(), group->layout.get(), group->mesh.get(), group->material.get(), 0, kind.vertices, kind.triangles);
    }
    if (!group->isShown) call(::game::exe::fn::mesh::forgetSections, group->mesh.get());
}

// ---- both, once for every camera
void showGroups(Foliage* self, Camera* camera) {
    if (!isShadowCamera(camera)) for (const Ref<TreeGroup>& group : self->trees) showTrees(group.get(), camera);
    for (const Ref<BushGroup>& group : self->bushes) forgetBushes(group.get());
}
void showFoliage(Foliage* self, Camera* camera, u32) {
    constexpr int kFindEffect = 18;
    enum EffectNumber { kFadeEnd = 0, kFadeStart = 2, kSightNumber = 6 };
    if (!camera) return;
    if (CountedObject* effect = self->effect.get()) {
        const float sight = (*x32::gp<Foliage>(owners::foliage<u32>())).sight;
        call(::game::exe::fn::scene::setNumber, effect, {kFadeEnd, sight});
        call(::game::exe::fn::scene::setNumber, effect, {kSightNumber, sight});
        call(::game::exe::fn::scene::setNumber, effect, {kFadeStart, sight * 0.5f});
        call(::game::exe::fn::scene::setFlag, effect, {1});
    } else {
        const OwnedString name("bush.mshd");
        self->effect.address = callVirtual(x32::gp<void>(owners::renderer<u32>()), kFindEffect, {&name});
    }
    if (self->isShown) showGroups(self, camera);
    if (self->showsCells) call(::game::exe::fn::scene::showAllCells, self);
}

// ---- settings
void setBrightness(BushGroup* group, float value) {
    group->brightness = value;
    for (CountedObject* material : {group->farMaterial.get(), group->nearMaterial.get()}) {
        const OwnedString name(kBrightnessName);
        call(::game::exe::fn::effects::numberOfMaterial, material, {&name, &group->brightness});
    }
}
void setBrightnessOfAll(Foliage* self, float value) {
    self->brightness = value;
    for (const Ref<BushGroup>& group : self->bushes) setBrightness(group.get(), value);
}
void refreshPictures(Foliage* self) {
    if (!self->picturesChanged) return;
    const auto atlases = [](u32 function, String& name) { return call(function, x32::gp<void>(owners::atlas<u32>()), {&name}); };
    if (self->picture) atlases(::game::exe::fn::scene::unloadAtlas, self->pictureAtlas);
    if (self->normals) atlases(::game::exe::fn::scene::unloadAtlas, self->normalsAtlas);
    atlases(::game::exe::fn::scene::loadAtlas, self->pictureAtlas);
    self->picture.address = atlases(::game::exe::fn::scene::findPicture, self->pictureName);
    atlases(::game::exe::fn::scene::loadAtlas, self->normalsAtlas);
    self->normals.address = atlases(::game::exe::fn::scene::findPicture, self->normalsName);
    self->picturesChanged = 0;
}
float sightOf(Foliage* self) { return self->sight; }
float nearSightOf(Foliage* self) { return self->nearSight; }
void setSight(Foliage* self, float metres) { self->sight = metres; }
void setNearSight(Foliage* self, float metres) { self->nearSight = metres; }

// ---- reading the cells
enum FileFunction { kReadInteger = 14, kReadReal = 17 };
s32 readInteger(void* file) { return callVirtual<s32>(file, kReadInteger, {0}); }
float readReal(void* file) { return callVirtualFloat(file, kReadReal, {0}); }
BushCell* readBushCell(BushCell* self, void* file, const Vec3* middle, const Vec3* half, float ground) {
    const bool isDivided = readInteger(file) == 0;
    self->firstIndex = readInteger(file);
    self->middle = *middle;
    self->half = *half;
    self->quarterCount = 0;
    if (!isDivided) self->colour = 0xFFFFFFFF;
    const Vec3 quarter = *half * 0.5f, m = *middle;
    const Vec3 middles[] = {m - quarter, {m.x + quarter.x, 0, m.z - quarter.z}, m + quarter, {m.x - quarter.x, 0, m.z + quarter.z}};                             // the height comes from the file
    for (int i = 0; i < 4; ++i) {
        self->quarters[i].address = 0;
        if (!isDivided || !readInteger(file)) continue;
        ++self->quarterCount;
        auto* memory = static_cast<BushCell*>(allocate(sizeof(BushCell)));
        memory->colour = 0;                                               // the game leaves old memory here
        setRef(self->quarters[i], readBushCell(memory, file, &middles[i], &quarter, ground));
    }
    self->lastIndex = readInteger(file);
    const float low = readReal(file) + ground, high = readReal(file) + ground;
    self->middle.y = (low + high) * 0.5f;
    self->half.y = (high - low) * 0.5f;
    return self;
}
TreeCell* readTreeCell(TreeCell* self, void* file, const Area* area) {
    self->list.address = 0;
    self->listEnd[0] = 0;
    self->listEnd[1] = 0;
    self->area = *area;
    const bool isDivided = readInteger(file) == 0;
    self->firstTree = readInteger(file);
    self->places.address = 0;
    self->quarterCount = 0;
    if (isDivided) {
        const Area& a = self->area;
        const auto middle = [](float low, float high) {
            if ((cpu().cw & 0x300) == 0) return (high - low) * 0.5f + low;
            return float((double(high) - low) * 0.5 + low);
        };
        const float x = middle(a.lowX, a.highX), z = middle(a.lowZ, a.highZ);
        const Area areas[] = {{a.lowX, a.lowZ, x, z}, {x, a.lowZ, a.highX, z}, {x, z, a.highX, a.highZ}, {a.lowX, z, x, a.highZ}};
        for (int i = 0; i < 4; ++i) {
            if (!readInteger(file)) {
                self->quarters[i].address = 0;
                continue;
            }
            ++self->quarterCount;
            auto* child = static_cast<TreeCell*>(allocate(sizeof(TreeCell)));
            setRef(self->quarters[i], child ? readTreeCell(child, file, &areas[i]) : nullptr);
        }
    }
    self->lastTree = readInteger(file);
    self->low = readReal(file);
    self->high = readReal(file);
    return self;
}
void endParts(BushCell* cell) {
    for (Ref<BushCell>& quarter : cell->quarters) if (quarter) {
        endParts(quarter.get());
        release(quarter.get());
        quarter.address = 0;
    }
}
void endTreeParts(TreeCell* cell) {
    if (cell->quarterCount > 0) for (Ref<TreeCell>& quarter : cell->quarters) if (quarter) {
        endTreeParts(quarter.get());
        release(quarter.get());
        quarter.address = 0;
    }
    letGo(cell->places.get());
    cell->places.address = 0;
    release(cell->list.get());
    cell->list.address = cell->listEnd[0] = cell->listEnd[1] = 0;
}
void endCells(Ref<BushCell>* cells) {
    if (!*cells) return;
    endParts(cells->get());
    release(cells->get());
    cells->address = 0;
}
void endBushes(BushGroup* group) {
    for (Counted<CountedObject>* part : {&group->layout, &group->vertices, &group->unused2C, &group->farMaterial, &group->nearMaterial}) part->set(nullptr);
    if (group->node) { call(::game::exe::fn::effects::endNode, group->node.get()); group->node.address = 0; }
    endCells(&group->cells);
    while (group->lock.depth > 0) leave(group->lock);
    call(x32::m32(::game::exe::var::scene::endLock), 0, {&group->lock});
    group->models.destroy();
    group->normals.destroy();
    group->picture.destroy();
}

#define ROW(VA, NAME, ...) {VA, "scene_foliage", NAME, GAME_MEMBER((__VA_ARGS__))},
x32::Rep rows[] = {
    {0xAE05E0, "scene_foliage", "sideOf", GAME_REGISTERS(sideOf)},
    ROW(0xAE1A10, "addCells", addCells)
    ROW(0xAE1FB0, "makeBushes", makeBushes)
    ROW(0xAE1C20, "forgetBushes", forgetBushes)
    ROW(0xAE23F0, "drawBushNode", drawBushNode)
    ROW(0xAE2FE0, "sideOfPlane", sideOfPlaneOnGround)
    ROW(0xAE47E0, "addTreesInPicture", addTreesInPicture)
    ROW(0xAE4CF0, "showTrees", showTrees)
    ROW(0xAD7360, "showGroups", showGroups)
    ROW(0xAD7A30, "showFoliage", showFoliage)
    ROW(0xAE22D0, "setBrightness", setBrightness)
    ROW(0xAD7140, "setBrightnessOfAll", setBrightnessOfAll)
    ROW(0xAD60D0, "refreshPictures", refreshPictures)
    ROW(0xAD5700, "sightOf", sightOf)
    ROW(0xAD5720, "nearSightOf", nearSightOf)
    ROW(0xAD56F0, "setSight", setSight)
    ROW(0xAD5710, "setNearSight", setNearSight)
    ROW(0xAE0F10, "readBushCell", readBushCell)
    ROW(0xAE5550, "readTreeCell", readTreeCell)
    ROW(0xAE09D0, "endParts", endParts)
    ROW(0xAE4F70, "endTreeParts", endTreeParts)
    ROW(0xAE08E0, "endCells", endCells)
    ROW(0xAE1C80, "endBushes", endBushes)
};
extern "C" const x32::Fn k3a_00AD5700 = (GAME_MEMBER((sightOf))); extern "C" void k3_00AD5700(x32::Cpu& c) { k3a_00AD5700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD7A30 = (GAME_MEMBER((showFoliage))); extern "C" void k3_00AD7A30(x32::Cpu& c) { k3a_00AD7A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE0F10 = (GAME_MEMBER((readBushCell))); extern "C" void k3_00AE0F10(x32::Cpu& c) { k3a_00AE0F10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE1C20 = (GAME_MEMBER((forgetBushes))); extern "C" void k3_00AE1C20(x32::Cpu& c) { k3a_00AE1C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE2FE0 = (GAME_MEMBER((sideOfPlaneOnGround))); extern "C" void k3_00AE2FE0(x32::Cpu& c) { k3a_00AE2FE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE4F70 = (GAME_MEMBER((endTreeParts))); extern "C" void k3_00AE4F70(x32::Cpu& c) { k3a_00AE4F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD5720 = (GAME_MEMBER((nearSightOf))); extern "C" void k3_00AD5720(x32::Cpu& c) { k3a_00AD5720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD60D0 = (GAME_MEMBER((refreshPictures))); extern "C" void k3_00AD60D0(x32::Cpu& c) { k3a_00AD60D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD7140 = (GAME_MEMBER((setBrightnessOfAll))); extern "C" void k3_00AD7140(x32::Cpu& c) { k3a_00AD7140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE1C80 = (GAME_MEMBER((endBushes))); extern "C" void k3_00AE1C80(x32::Cpu& c) { k3a_00AE1C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE05E0 = GAME_REGISTERS(sideOf); extern "C" void k3_00AE05E0(x32::Cpu& c) { k3a_00AE05E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
extern "C" const x32::Fn k3a_00AE47E0 = GAME_MEMBER((game::addTreesInPicture)); extern "C" void k3_00AE47E0(x32::Cpu& c) { k3a_00AE47E0(c); }   // K3 direct target (17/12 lane B: rebound from generated_scene/xsceneae1a10y_01.cpp, the row replace_install uses since lane E2 pinned the auto text off)
extern "C" const x32::Fn k3a_00AE5550 = (GAME_MEMBER((::game::readTreeCell))); extern "C" void k3_00AE5550(x32::Cpu& c) { k3a_00AE5550(c); }   // K3 direct target (17/12 lane A: rebound from generated_scene/xsceneae5550a_01.cpp, the row replace_install uses since lane E2 pinned the auto text off)
