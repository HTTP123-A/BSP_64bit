// visibility.cpp - showing and hiding: terrain nodes against a plane of the camera, units, distant soldiers, and the people and cars that exist only while the camera sees their place.
#include "../shared/owners.h"
#include "../shared/memory.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"
#include "resources.h"
#include <cmath>

namespace game {
namespace {
using namespace scene;
struct Entity;                                                            // a game object; used only through the functions of its table
enum EntityFunction { kIsKind = 23, kPlaceInWorld = 38, kStart = 40, kRefresh = 54, kSetOwner = 69, kHide = 70, kShow = 71 };

struct SeenGame {                                                         // the parts of the game object used here
    u8 a[0x19CC]; Ref<void> scene;
    u8 b[0x19F0 - 0x19D0]; Ref<void> world;
    u8 c[0x19FC - 0x19F4]; Ref<void> camera;
    u8 d[0x1ED4 - 0x1A00]; Ref<void> cameraPlace;
};
static_assert(offsetof(SeenGame, cameraPlace) == 0x1ED4);

bool isSeen(const Box& box) { return call<bool>(::game::exe::fn::scene::gameSees, owners::game<Ref<SeenGame>>().get(), {&box}); }
void endEntity(Ref<Entity>& entity) {
    if (!entity) return;
    callVirtual(entity.get(), kSetOwner, {0});
    call(::game::exe::fn::entity::remove, entity, {2});
    entity.address = 0;
}

// ---- terrain: 0 = the box lies behind the plane, 1 = wholly in front, 10 = cut
struct TerrainNode { u8 other[0x17C]; Vec3 corner, opposite; };
s32 sideOfPlane(TerrainNode* self, float x, float y, float z, float distance) {
    const auto farOf = [](float direction, float a, float b) { return direction >= 0 ? (a > b ? a : b) : (b > a ? a : b); };
    const auto nearOf = [](float direction, float a, float b) { return direction >= 0 ? (b > a ? a : b) : (a > b ? a : b); };
    const Vec3 &a = self->corner, &b = self->opposite;
    const float farthest = x * farOf(x, a.x, b.x) + y * (y >= 0 ? b.y : a.y) + z * farOf(z, a.z, b.z) - distance;
    if (farthest < 0) return 0;
    const float nearest = x * nearOf(x, a.x, b.x) + y * (y >= 0 ? a.y : b.y) + z * nearOf(z, a.z, b.z) - distance;
    return nearest > 0 ? 1 : 10;
}

// ---- cells of a square grid in a box
struct CellGrid { u8 a[0x40]; float cell; u8 b[0x14]; float originX, originY, originZ; u8 c[0x18]; float smallestBlock; };
static_assert(offsetof(CellGrid, smallestBlock) == 0x7C && offsetof(CellGrid, originZ) == 0x60);
// the low side rounds up, the high side down: only cells whose corner lies inside the box
s32 firstCell(float at, float size) { const s32 cell = static_cast<s32>(at / size); return static_cast<float>(cell) * size < at ? cell + 1 : cell; }
s32 lastCell(float at, float size) { const s32 cell = static_cast<s32>(at / size); return static_cast<float>(cell) * size >= at ? cell - 1 : cell; }
void cellsOfBox(CellGrid* self, const Box* box, s32* firstX, s32* lastX, s32* firstZ, s32* lastZ) {
    *firstX = firstCell(box->low.x - self->originX, self->cell);
    *lastX = lastCell(box->high.x - self->originX, self->cell);
    *firstZ = firstCell(box->low.z - self->originZ, self->cell);
    *lastZ = lastCell(box->high.z - self->originZ, self->cell);
}

// ---- traffic: a big block is split in four until it is small, then each car in it is put on the ground or the water
struct TrafficMember { u32 table; u8 other[0xA0]; Vec3 place; };
static_assert(offsetof(TrafficMember, place) == 0xA4);
struct FourBlocks { Box box[4]; Ref<FourBlocks> inner[4]; };
static_assert(sizeof(FourBlocks) == 0x70);
void refreshTraffic(CellGrid* self, Ref<FourBlocks>* blocks, const Box* box) {
    if (self->smallestBlock > box->high.x - box->low.x) {
        s32 firstX, firstZ, lastX, lastZ;
        cellsOfBox(self, box, &firstX, &lastX, &firstZ, &lastZ);
        for (s32 x = firstX; x <= lastX; ++x)
            for (s32 z = firstZ; z <= lastZ; ++z) {
                auto* member = call<TrafficMember*>(::game::exe::fn::scene::trafficMember, self, {x, z});
                if (!member) continue;
                member->place.y = callFloat(::game::exe::fn::sea::waveHeight, owners::game<Ref<SeenGame>>().get()->world, {member->place.x, member->place.z});
                callVirtual(member, kRefresh);
            }
        return;
    }
    if (!*blocks) setRef(*blocks, call<FourBlocks*>(::game::exe::fn::scene::trafficBoxes, allocate(sizeof(FourBlocks)), {box}));
    FourBlocks& four = *blocks->get();
    for (int i = 0; i < 4; ++i) call(::game::exe::fn::scene::trafficCell, self, {&four.inner[i], &four.box[i]});
}
struct TrafficGroup { u8 a[0x24]; s32 wanted; u8 b[0x70 - 0x28]; Vector<Ref<Entity>> shown; u8 c[0x94 - 0x80]; u8 isShown; };
static_assert(offsetof(TrafficGroup, isShown) == 0x94 && offsetof(TrafficGroup, shown) == 0x70);
void hideTraffic(TrafficGroup* self) {
    if (!self->isShown) return;
    self->isShown = 0;
    const s32 count = std::min(self->wanted, static_cast<s32>(self->shown.size()));
    for (s32 i = 0; i < count; ++i) endEntity(self->shown[i]);
}

// ---- an object that is made when its place comes into view and ends when it leaves
struct SceneProxy { u8 a[0x20]; Ref<void> maker; Ref<Entity> entity; Matrix place; Box box; };
static_assert(offsetof(SceneProxy, box) == 0x68);
void updateProxy(SceneProxy* self, u32) {
    if (!isSeen(self->box)) { endEntity(self->entity); return; }
    if (self->entity) { callVirtual(self->entity.get(), kRefresh); return; }
    auto* entity = callVirtual<Entity*>(self->maker.get(), 2);
    if (!entity) return;                                                  // nothing made: the game would stop here
    setRef(self->entity, entity);
    const Matrix identity{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    callVirtual(entity, kPlaceInWorld, {0, owners::game<Ref<SeenGame>>().get()->scene, &identity});
    callVirtual(entity, kSetOwner, {self});
    callVirtual(entity, kStart);
    *reinterpret_cast<Matrix*>(reinterpret_cast<u8*>(entity) + 0x74) = self->place;
    callVirtual(entity, kRefresh);
}

// ---- soldiers: shown while they are near enough to be more than a dot, and in view
struct CameraPlace { u8 a[0xC8]; u8 isFresh; u8 b[0xFC - 0xC9]; Vec3 at; };
struct Figure { u8 other[0xC]; Ref<void> geometry; };
struct Model { u8 other[0x160]; Ref<Figure> figure; };
struct Soldier { u32 table; u8 a[0x58]; u8 isShown; u8 b[0x178 - 0x5D]; Ref<Model> model; float extraDistance; };
static_assert(offsetof(Soldier, extraDistance) == 0x17C);
float radiusOf(const Soldier& soldier) {
    constexpr float kUnknown = 10;
    if (!soldier.model) return kUnknown;
    const Figure* figure = soldier.model->figure.get();
    return figure && figure->geometry ? callVirtual<const Sphere*>(figure->geometry.get(), 18)->radius : kUnknown;
}
u8 updateSoldier(Soldier* self, const Vec3* at) {                        // al = the stored byte as it is when there is no camera (48A024)
    SeenGame* game = owners::game<Ref<SeenGame>>().get();
    auto* camera = static_cast<CameraPlace*>(game->cameraPlace.get());
    if (!camera) return self->isShown;
    const float radius = radiusOf(*self);
    if (!camera->isFresh) call(::game::exe::fn::entity::refreshWorld, camera);
    const Vec3 way{at->x - camera->at.x, at->y - camera->at.y, at->z - camera->at.z};
    const float zoom = std::sin(callFloat(::game::exe::fn::scene::cameraAngle, game->camera));
    const float distance = std::sqrt(way.x * way.x + way.y * way.y + way.z * way.z) / radius * zoom;
    const float limit = call<const float*>(::game::exe::fn::scene::soldierSettings, 0)[3] + self->extraDistance;
    const Box box{{at->x - radius, at->y - radius, at->z - radius}, {at->x + radius, at->y + radius, at->z + radius}};
    const bool show = limit > distance && isSeen(box);
    if (show != (self->isShown != 0)) callVirtual(self, show ? kShow : kHide);
    return show;
}

// ---- a unit with everything that hangs on it
struct Part { u8 other[0xC]; Ref<void> node; };
struct Unit { u32 table; u8 a[0x40]; Ref<Unit> next, firstChild; u8 b[0x37C - 0x4C]; Vector<Ref<Part>> parts; };
static_assert(offsetof(Unit, firstChild) == 0x48 && offsetof(Unit, parts) == 0x37C);
void showUnit(Unit* self, bool show) {
    constexpr s32 kPartOfUnit = 4;                                        // other children decide for themselves
    for (Ref<Part>& part : self->parts)
        if (part && part->node) call(::game::exe::fn::node::setVisibility, part->node, {show ? 1.0f : 0.0f, 0});
    for (Unit* child = self->firstChild.get(); child; child = child->next.get())
        if (callVirtual<bool>(child, kIsKind, {kPartOfUnit})) showUnit(child, show);
}

x32::Rep rows[] = {
    {0xB917D0, "scene_visibility", "sideOfPlane", GAME_MEMBER(sideOfPlane)},
    {0x47BA40, "scene_visibility", "cellsOfBox", GAME_MEMBER(cellsOfBox)},
    {0x498C40, "scene_visibility", "refreshTraffic", GAME_MEMBER(refreshTraffic)},
    {0x487940, "scene_visibility", "hideTraffic", GAME_MEMBER(hideTraffic)},
    {0x484BC0, "scene_visibility", "updateProxy", GAME_MEMBER(updateProxy)},
    {0x48A010, "scene_visibility", "updateSoldier", GAME_MEMBER(updateSoldier)},
    {0x8781F0, "scene_visibility", "showUnit", GAME_MEMBER(showUnit)},
};
extern "C" const x32::Fn k3a_00487940 = GAME_MEMBER(hideTraffic); extern "C" void k3_00487940(x32::Cpu& c) { k3a_00487940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048A010 = GAME_MEMBER(updateSoldier); extern "C" void k3_0048A010(x32::Cpu& c) { k3a_0048A010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00498C40 = GAME_MEMBER(refreshTraffic); extern "C" void k3_00498C40(x32::Cpu& c) { k3a_00498C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008781F0 = GAME_MEMBER(showUnit); extern "C" void k3_008781F0(x32::Cpu& c) { k3a_008781F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047BA40 = GAME_MEMBER(cellsOfBox); extern "C" void k3_0047BA40(x32::Cpu& c) { k3a_0047BA40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B917D0 = GAME_MEMBER(sideOfPlane); extern "C" void k3_00B917D0(x32::Cpu& c) { k3a_00B917D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
