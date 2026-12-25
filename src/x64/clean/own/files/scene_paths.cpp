// scene_paths.cpp - the paths of a mission: rows of points that ships, planes and cameras follow. The mission file, a saved game or the other computer says where the points are.
//   Path        a path of the mission file with a name, for the commands of the mission script
//   EntityPath  a path that belongs to a place, a runway for example?
//   NetPath     a path that the computers of a session keep equal
// The points are relative to the thing that has the path; it can move.
#include "own/files/files.h"
#include "own/shared/vectors.h"
#include "own/shared/working_precision.h"
#include "own/units/units.h"
#include "own/guest_field.h"
#include "own/scene/property_or_zero.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
namespace {
constexpr char kModule[] = "files_scene_paths";
using units::Properties;
using units::Property;

struct PathOwner;
struct Source {                                                           // where a thing of the scene comes from
    enum Kind : s32 { kMissionFile = 1, kReadyPoints = 2, kSavedGame = 3 };
    u32 table;
    s32 kind;
    Ref<void> content;                                                    // of the mission file: Properties; ready points: ReadyPoints
};
struct ReadyPoints { GAP(00, 110); Vector<Vec3> points; };
AT_OFFSET(ReadyPoints, points, 0x110);

struct PointPath {
    u32 table;
    Vector<Ref<Vec3>> points;
    Ref<PathOwner> owner;
    u8 isStraight;                                                        // from point to point. 0 = a curve through all of them, for a camera
    float unknown1C;
    s32 group;                                                            // "Group" of the mission file
};
AT_OFFSET(PointPath, owner, 0x14); AT_OFFSET(PointPath, unknown1C, 0x1C); static_assert(sizeof(PointPath) == 0x24);
enum PathSlot { kAppend = 2, kLoad = 6 };                                 // of its class table: (const Vec3*), (reader of a saved game)

struct EntityList {
    struct Node { Ref<Node> previous, next; Ref<PathOwner> entity; };
    s32 count;
    Ref<Node> first, last;
};
struct World { GAP(00, 30); EntityList unknown30; GAP(3C, 384); EntityList unknown384; };                                             // ? two lists of the things that the session looks after
AT_OFFSET(World, unknown30, 0x30); AT_OFFSET(World, unknown384, 0x384);

struct PathOwner {                                                        // the front of everything that stands in a scene
    u32 table;
    GAP(04, 10);
    u32 table10;
    GAP(14, 24);
    u32 table24;
    GAP(28, 30);
    Ref<World> world;
    GAP(34, 54);
    s32 side;
    GAP(58, 74);
    Matrix place;                                                         // relative to what it stands on
    GAP(B4, C0);
    Ref<Source> source;
    s32 exactKind;
    u8 poseIsFresh;                                                       // worldPlace is right
    Matrix worldPlace;
    u8 inverseIsFresh;
    Matrix inverse;                                                       // from the world to this thing
    GAP(150, 170);
};
AT_OFFSET(PathOwner, table10, 0x10); AT_OFFSET(PathOwner, world, 0x30); AT_OFFSET(PathOwner, place, 0x74); AT_OFFSET(PathOwner, source, 0xC0); AT_OFFSET(PathOwner, worldPlace, 0xCC); AT_OFFSET(PathOwner, inverse, 0x110); static_assert(sizeof(PathOwner) == 0x170);
struct EntityPath : PathOwner { PointPath path; };
struct NumberedOwner : PathOwner { u32 table170; u16 number; GAP(176, 1E4); };                                                         // number: of this thing in the session
struct Path : NumberedOwner { PointPath path; };
struct NetPath : NumberedOwner { u32 table1E4; GAP(1E8, 310); PointPath path; };
AT_OFFSET(NumberedOwner, number, 0x174); static_assert(offsetof(Path, path) == 0x1E4 && offsetof(NetPath, path) == 0x310 && sizeof(NetPath) == 0x334);
enum ExactKind : s32 { kPath = 71, kEntityPath = 72, kNetPath = 73 };

// ---- a point of the path in other places
void movePoint(const Vec3& point, const Matrix& matrix, Vec3* to) {
    const float from[4] = {point.x, point.y, point.z, 1.0f};
    float room[4];
    const float* const moved = call<const float*>(exe::fn::other::BSP_Vector4f_Transform, from, {room, &matrix});
    const float share = 1.0f / moved[3];
    *to = {moved[0] * share, moved[1] * share, moved[2] * share};
}
const Vec3& pointAt(const PointPath* path, u32 number) {
    if (number >= static_cast<u32>(path->points.size())) call(exe::fn::crt::invalidParameter, 0);           // the library ends the game
    return *path->points[static_cast<s32>(number)].get();
}
void refresh(PathOwner* owner) { call(exe::fn::entity::refreshWorld, owner); }
Vec3* pointBesideOwner(const PointPath* path, Vec3* to, u32 number) {     // in the place that the owner stands on
    movePoint(pointAt(path, number), path->owner->place, to);
    return to;
}
Vec3* pointInWorld(const PointPath* path, Vec3* to, u32 number) {
    PathOwner* const owner = path->owner.get();
    if (!owner->poseIsFresh) refresh(owner);
    movePoint(pointAt(path, number), owner->worldPlace, to);
    return to;
}
s32 nearestPoint(const PointPath* path, const Vec3* inWorld, u32 how) {
    PathOwner* const owner = path->owner.get();
    if (!owner->inverseIsFresh) {
        refresh(owner);
        owner->inverseIsFresh = true;
        callRegisters(exe::fn::math::invertAffine, hot::guestField(addressOf(owner), offsetof(PathOwner, inverse)), hot::guestField(addressOf(owner), offsetof(PathOwner, worldPlace)), {});
    }
    Vec3 local;
    movePoint(*inWorld, owner->inverse, &local);
    return call<s32>(exe::fn::other::BSP_Point3PtrArray_NearestPointIndex, path, {&local, how});
}
float* makeKnot() {                                                       // of a curve: 8 numbers, all 0
    constexpr u32 kBytes = 8 * sizeof(float);
    return static_cast<float*>(std::memset(allocate(kBytes), 0, kBytes));
}
u16 numberOfOwner(const PointPath* path) { return static_cast<const NumberedOwner*>(path->owner.get())->number; }

// ---- "follow this path": what a command holds on to. Its class table has the same functions as other sources of points
struct PathSource { u32 table; s32 users; Ref<PointPath> path; };
enum SourceSlot { kPoint = 2, kCount = 3, kNearest = 5 };
constexpr u32 kTextValue = 0, kEntityValue = 4;                           // kinds of keys and values in a saved game
Ref<PathSource>* makeSource(Ref<PathSource>* to, PointPath* path) {
    auto* const source = static_cast<PathSource*>(allocate(sizeof(PathSource)));
    source->path.address = addressOf(path);
    source->users = 1;
    source->table = exe::var::rdata::rdata_D05318;
    to->address = addressOf(source);
    return to;
}
s32 countPoints(const PathSource* source) { return source->path->points.size(); }
Vec3* pointOf(const PathSource* source, Vec3* to, u32 number) { return call<Vec3*>(exe::fn::planes::pointOfPath, source->path.get(), {to, number}); }
Vec3* lastPointOf(const PathSource* source, Vec3* to) { return pointOf(source, to, static_cast<u32>(countPoints(source) - 1)); }
s32 nearestPointOf(const PathSource* source, const Vec3* inWorld) { return call<s32>(exe::fn::other::BSP_ScenePath_NearestPointIndexWorld, source->path.get(), {inWorld, 0}); }
void saveSource(const PathSource* source, void* archive) {                // which thing has the path; its points are saved with it
    constexpr int kWrite = 3;
    callVirtual(archive, kWrite, {kTextValue, exe::var::strings::type, kTextValue, exe::var::text::entity});
    callVirtual(archive, kWrite, {kTextValue, exe::var::text::pathID, kEntityValue, source->path ? source->path->owner.address : 0});
}
s32 startFrom(const PathSource* source, const Vec3* place, u32 /*unused*/, u8 forward) {                                                // the point to steer for: the nearest one, or the one after it when that is not behind him
    const s32 count = callVirtual<s32>(source, kCount), nearest = callVirtual<s32>(source, kNearest, {place});
    if (count < 2 || (forward ? nearest >= count - 1 : nearest <= 0)) return nearest;
    const s32 next = forward ? nearest + 1 : nearest - 1;
    struct Flat { float x, z; };
    Vec3 room;
    const auto flatPoint = [&](s32 number) { const Vec3* const point = callVirtual<const Vec3*>(source, kPoint, {&room, number}); return Flat{point->x, point->z}; };
    const Flat from = flatPoint(nearest), to = flatPoint(next), gone{place->x - from.x, place->z - from.z}, way{to.x - from.x, to.z - from.z};
    const float share = callFloat(exe::fn::other::BSP_Vector2f_ReciprocalLength, &way);
    const Flat direction{way.x * share, way.z * share};
    const WorkingPrecision kept;
    return float(kept(double(direction.z) * gone.z) + kept(double(direction.x) * gone.x)) > 0.0f ? next : nearest;
}

// ---- where the points come from
void loadPoints(PointPath* path, const Source* source) {
    const auto append = [&](const Vec3* point) { callVirtual(path, kAppend, {point}); };
    if (source && source->kind == Source::kMissionFile) {
        const auto* const properties = static_cast<const Properties*>(source->content.get());
        path->group = properties->number("Group", 0);
        const Property* const group = properties->find("PathPoints");
        const Properties* const points = group && group->type == Property::kList ? group->list.get() : nullptr;   // memreview: a path without the group (its template) has no points
        if (!points) x32::glog("scene: a path without PathPoints");
        while (points) {
            char name[128];
            call(exe::fn::other::BSP_FormatString128, 0, {name, exe::var::text::Point_002i, path->points.size()});                     // "Point00"
            const Property* const point = points->find(name);
            if (!point || point->type != Property::kList) break;
            const Property* const pos = point->list->find("Pos");
            if (!pos) {                                                   // memreview: the exe read address 0Ch; the points are counted by their names, so the path ends here
                x32::glog("scene: \"%s\" of a path has no Pos, the path ends before it", name);
                break;
            }
            const Vec3 place = *Ref<const Vec3>{hot::guestField(addressOf(pos), offsetof(Property, real))}.get();
            append(&place);
        }
    } else if (source && source->kind == Source::kReadyPoints) {
        const auto& points = static_cast<const ReadyPoints*>(source->content.get())->points;
        for (s32 i = 0; i < points.size(); ++i) append(&points[i]);
    } else if (source && source->kind == Source::kSavedGame) {
        u32 reader[5], saved[5];                                          // objects of Lua: they know each other by address, so they stay where they are made
        call(exe::fn::saved::data, path->owner.get(), {saved});
        reader[0] = exe::vtable::LuaReader;
        reader[2] = reader[3] = reader[4] = 0;                            // the tables it has entered: none
        call(exe::fn::saved::appendLua, &reader[1], {saved});
        call(exe::fn::lua::end, saved);
        call(exe::fn::saved::enterKey, reader, {kTextValue, exe::var::text::pathBaseEntity});
        callVirtual(path, kLoad, {reader});
        call(exe::fn::saved::leaveKey, reader);
        call(exe::fn::saved::endReader, reader);
    }
    if (!path->isStraight) call(exe::fn::camera::BSP_CameraPath_DeriveKnots, path);
}

// ---- a path of the mission file
template <class PATH> PointPath* pointsOf(PATH* path) { return Ref<PointPath>{hot::guestField(addressOf(path), offsetof(PATH, path))}.get(); }
void constructPoints(PointPath* path, PathOwner* owner) { call(exe::fn::other::BSP_PathComponent_Construct, path, {owner}); }
void endPoints(PointPath* path) { call(exe::fn::other::BSP_PathComponent_Destruct_007b1bd0, path); }
void setTables(Path* path) {
    path->path.table = exe::var::rdata::rdata_CE63E8;
    path->table = exe::var::rdata::rdata_CE6290;
    path->table10 = exe::var::rdata::rdata_CE6274;
    path->table24 = exe::var::rdata::rdata_CE626C;
    path->table170 = exe::var::rdata::rdata_CE6268;
}
Path* constructPath(Path* path, u32 scene) {
    call(exe::fn::units::constructEntity, path, {0, scene});
    constructPoints(pointsOf(path), path);
    setTables(path);
    path->exactKind = kPath;
    return path;
}
void destroyPath(Path* path) {
    setTables(path);
    endPoints(pointsOf(path));
    call(exe::fn::units::endEntity, path);
}
void beginPath(Path* path) {                                              // it comes into the world
    call(exe::fn::units::activateEntity, path);
    const Source* const source = path->source.get();
    if (source && source->kind == Source::kMissionFile) path->side = ::scene::orZero(static_cast<const Properties*>(source->content.get())->find("Party"), "Party")->number;
    loadPoints(pointsOf(path), path->source.get());
}
void savePath(Path* path, void* archive) {
    constexpr int kOpenPart = 1, kClosePart = 2;
    call(exe::fn::other::BSP_GameEntity_SaveThinkTimingRoles, path, {archive});
    callVirtual(archive, kOpenPart, {kTextValue, exe::var::text::pathBaseEntity});
    call(exe::fn::files::BSP_Point3PtrArray_SaveToArchive, pointsOf(path), {archive});
    callVirtual(archive, kClosePart);
}

// ---- a path that belongs to a place
void setTables(EntityPath* path) {
    path->path.table = exe::var::rdata::rdata_D093D0;
    path->table = exe::var::rdata::rdata_D092B8;
    path->table10 = exe::var::rdata::rdata_D092A0;
    path->table24 = exe::var::rdata::rdata_D09298;
}
EntityPath* constructEntityPath(EntityPath* path) {
    call(exe::fn::other::BSP_SceneNode_Construct, path);
    constructPoints(pointsOf(path), path);
    setTables(path);
    path->exactKind = kEntityPath;
    return path;
}
void destroyEntityPath(EntityPath* path) {
    setTables(path);
    endPoints(pointsOf(path));
    call(exe::fn::ship::destructProp, path);
}
void beginEntityPath(EntityPath* path) {
    call(exe::fn::physics::wakeThing, path);
    loadPoints(pointsOf(path), path->source.get());
}

// ---- a path of the session
NetPath* constructNetPath(NetPath* path, u32 scene) {
    call(exe::fn::ordnance::construct, path, {scene});
    constructPoints(pointsOf(path), path);
    path->table = exe::var::rdata::rdata_D054D0;
    path->table10 = exe::var::rdata::rdata_D054B4;
    path->table24 = exe::var::rdata::rdata_D054AC;
    path->table170 = exe::var::rdata::rdata_D054A8;
    path->table1E4 = exe::var::rdata::rdata_D054A0;
    path->path.table = exe::var::rdata::rdata_D0546C;                     // every change of a point is sent
    path->exactKind = kNetPath;
    return path;
}
u32 nameOfClass() { return exe::var::text::NetPath; }
s32 kindOfMessages() { return 18; }                                       // ? one number for every class of the session
void ignore(NetPath*, u32) {}                                             // ? two questions that other things of the session answer
void beginNetPath(NetPath* path) {
    call(exe::fn::unitOwnerEntity::activateAndRegister, path);
    loadPoints(pointsOf(path), path->source.get());
}
void enterWorld(NetPath* path) {
    call(exe::fn::entity::enterWorld, path);
    call(exe::fn::list::append, hot::guestField(path->world, offsetof(World, unknown30)), {path});
    call(exe::fn::list::append, hot::guestField(path->world, offsetof(World, unknown384)), {path});
}
void leaveWorld(NetPath* path) {
    call(exe::fn::entity::leaveWorld, path);
    for (const size_t place : {offsetof(World, unknown30), offsetof(World, unknown384)}) {
        EntityList* const list = Ref<EntityList>{hot::guestField(path->world, place)}.get();
        auto* node = list->first.get();
        while (node && node->entity.address != addressOf(path)) node = node->next.get();
        if (node) call(exe::fn::list::erase, list, {node});
    }
}
void sendPath(NetPath* path, u32 receiver) {                              // to a computer that has come into the session: there is this path
    struct { u32 table; GAP(004, 110); Vector<Vec3> points; } message;
    static_assert(sizeof message == 0x120);
    call(exe::fn::network::BSP_SessionMessage_PATH_CREATE_Construct, &message, {path});
    call(exe::fn::network::BSP_Entity_SendMessageToPeer, path, {receiver, &message});
    message.table = exe::var::rdata::rdata_D0377C;
    if (message.points.first) release(message.points.first.get());
    message.points.first.address = message.points.last.address = message.points.limit.address = 0;
    call(exe::fn::other::BSP_NetEntityCreateMessage_Destruct, &message);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ScenePath_PointToWorldCached), kModule, "pointBesideOwner", GAME_MEMBER(pointBesideOwner)},
    {EXE_ROW(fn::planes::pointOfPath), kModule, "pointInWorld", GAME_MEMBER(pointInWorld)},
    {EXE_ROW(fn::other::BSP_ScenePath_NearestPointIndexWorld), kModule, "nearestPoint", GAME_MEMBER(nearestPoint)},
    {EXE_ROW(fn::scene::ScenePathRecord_Create), kModule, "makeKnot", GAME_STDCALL(makeKnot)},
    {EXE_ROW(fn::scene::ScenePathSource_GetWord174), kModule, "numberOfOwner", GAME_MEMBER(numberOfOwner)},
    {EXE_ROW(fn::path::sourceFromPoints), kModule, "makeSource", GAME_REGISTERS(makeSource)},
    {EXE_ROW(fn::scene::AuthoredPathSource_PointCount), kModule, "countPoints", GAME_MEMBER(countPoints)},
    {EXE_ROW(fn::scene::AuthoredPathSource_GetPoint), kModule, "pointOf", GAME_MEMBER(pointOf)},
    {EXE_ROW(fn::scene::AuthoredPathSource_LastPoint), kModule, "lastPointOf", GAME_MEMBER(lastPointOf)},
    {EXE_ROW(fn::scene::AuthoredPathSource_NearestIndex), kModule, "nearestPointOf", GAME_MEMBER(nearestPointOf)},
    {EXE_ROW(fn::scene::AuthoredPathSource_Save), kModule, "saveSource", GAME_MEMBER(saveSource)},
    {EXE_ROW(fn::scene::EntityPathSource_StartIndexForPosition), kModule, "startFrom", GAME_MEMBER(startFrom)},
    {EXE_ROW(fn::other::BSP_ScenePath_LoadSourceHolder), kModule, "loadPoints", GAME_MEMBER(loadPoints)},
    {EXE_ROW(fn::other::BSP_Path_Construct), kModule, "constructPath", GAME_MEMBER(constructPath)},
    {EXE_ROW(fn::other::BSP_Path_Destruct), kModule, "destroyPath", GAME_MEMBER(destroyPath)},
    {EXE_ROW(fn::scene::ScenePathEntity_LoadHolderProperties), kModule, "beginPath", GAME_MEMBER(beginPath)},
    {EXE_ROW(fn::path::saveEntityAndPoints), kModule, "savePath", GAME_MEMBER(savePath)},
    {EXE_ROW(fn::other::BSP_EntityPath_Construct), kModule, "constructEntityPath", GAME_MEMBER(constructEntityPath)},
    {EXE_ROW(fn::other::BSP_EntityPath_Destruct), kModule, "destroyEntityPath", GAME_MEMBER(destroyEntityPath)},
    {EXE_ROW(fn::scene::EntityPath_ActivateLoadPoints), kModule, "beginEntityPath", GAME_MEMBER(beginEntityPath)},
    {EXE_ROW(fn::other::BSP_NetPath_Construct), kModule, "constructNetPath", GAME_MEMBER(constructNetPath)},
    {EXE_ROW(fn::network::NetPath_GetClassName), kModule, "nameOfClass", GAME_STDCALL(nameOfClass)},
    {EXE_ROW(fn::shared::NetPath_Sub170_Slot0), kModule, "kindOfMessages", GAME_STDCALL(kindOfMessages)},
    {EXE_ROW(fn::shared::NetPath_Slot180_Noop), kModule, "ignore", GAME_MEMBER(ignore)},
    {EXE_ROW(fn::shared::NetPath_Slot18C_Noop), kModule, "ignore", GAME_MEMBER(ignore)},
    {EXE_ROW(fn::network::NetPath_ActivateLoadPoints), kModule, "beginNetPath", GAME_MEMBER(beginNetPath)},
    {EXE_ROW(fn::network::NetPath_RegisterInWorldLists), kModule, "enterWorld", GAME_MEMBER(enterWorld)},
    {EXE_ROW(fn::network::NetPath_UnregisterFromWorldLists), kModule, "leaveWorld", GAME_MEMBER(leaveWorld)},
    {EXE_ROW(fn::network::NetPath_SendCreateMessage), kModule, "sendPath", GAME_MEMBER(sendPath)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_007AF740 = GAME_MEMBER(::files::pointBesideOwner); extern "C" void k3_007AF740(x32::Cpu& c) { k3a_007AF740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007AF800 = GAME_MEMBER(::files::pointInWorld); extern "C" void k3_007AF800(x32::Cpu& c) { k3a_007AF800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B0900 = GAME_MEMBER(::files::nearestPoint); extern "C" void k3_007B0900(x32::Cpu& c) { k3a_007B0900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B2250 = GAME_REGISTERS(::files::makeSource); extern "C" void k3_007B2250(x32::Cpu& c) { k3a_007B2250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B34F0 = GAME_MEMBER(::files::loadPoints); extern "C" void k3_007B34F0(x32::Cpu& c) { k3a_007B34F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047B660 = GAME_MEMBER(::files::constructPath); extern "C" void k3_0047B660(x32::Cpu& c) { k3a_0047B660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080D690 = GAME_MEMBER(::files::constructEntityPath); extern "C" void k3_0080D690(x32::Cpu& c) { k3a_0080D690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B3200 = GAME_MEMBER(::files::constructNetPath); extern "C" void k3_007B3200(x32::Cpu& c) { k3a_007B3200(c); }   // K3 direct target
