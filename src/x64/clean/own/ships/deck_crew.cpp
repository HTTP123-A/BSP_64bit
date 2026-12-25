// deck_crew.cpp - [crew] deck: the game's own deck figures in peace and at battle stations (the rules: deck_crew.h). Module "ship_deckcrew".
// Goes ROUND two functions after the rows are in (replace_install, like torpedo_sight.cpp), whatever runs there now:
//   0x497B80 ShipIdleActors_Tick (slot 1 of the posts of a ship): the whole group away when the mode is off, the ship beyond cull_m or not
//            among the nearest ships_*; else the posts whose figure must not be there get the group's "skip" bit (+80h, a vector<bool>:
//            Update 0x494F30 neither makes nor ends the figure of such a post) and their figure is ended the game's way (slot 69 owner 0,
//            0x926D90 remove 2, as Update does out of range). Bits we set are ours alone and are cleared when the post may show again.
//            A figure whose kind is not known yet is made by the game once, its SoldierClass name is read and remembered.
//   0x480C60 the view gate of a walking path (slot 3 of UnitPathRuntime, vtable 0xCE6A08): "not in view" makes the path's tick end its
//            walkers (0x48A5A0); at the alarm the path's clock (+84h) runs hurry_factor fast for hurry_s first (to the door at its end).
// The men at the guns and the walkers are posts of the class, too (made at mission load, UnitTraffic_Create); where they stand comes from the table of
// the model (crew_places.h, crew_places_classes.h): each tick their figures, children of the ship, get their local matrix by the game's setter 431410.
// Never a figure made by us, never a write outside these objects; every pointer is checked before it is read; any doubt = the game's way.
// Log lines "deck_crew:" (boot/guest64.log): install, kinds seen, alarms, and every 60 game s the figures and the cost of the two wraps.
// Fire teams ([crew] fire_teams, fire_team.h): the class posts of the hose teams come with the gun crews (UnitTraffic_Create, load only),
// the hoses are planned in the posts tick of a burning ship of a class in fire_team_classes.h (fireTick), their effects hang on the ship's
// model node (startOnNode 8687C0, as a gun's steady fire) and are stopped the game's way (867B10, as RepairTask ends a section fire).
#include "../shared/owners.h"
#include "../shared/exe_fields.h"
#include "../shared/game.h"
#include "../exe/addresses.h"
#include "../weapons/clock.h"
#include "../mission/worlds_ended.h"
#include "../auto/auto_support.h"
#include "../shared/memory.h"
#include "deck_crew.h"
#include "gun_crew.h"
#include "fire_team_classes.h"
#include "crew_places_classes.h"
#include "../effects/flame_share.h"
#include "own/shared/mission_end.h"
#include <array>
#include <bitset>
#include <intrin.h>
#include <chrono>
#include <cmath>
#include <cstring>
#include <mutex>
#include <vector>

namespace deck_crew {
namespace {
using u32 = std::uint32_t; using s32 = std::int32_t; using u64 = std::uint64_t;
// fields of the game read here
constexpr u32 kSide = offsetof(exe_fields::Entity, side), kInWorld = offsetof(exe_fields::Entity, inWorld),
              kDead = offsetof(exe_fields::Entity, dead), kRemoved = offsetof(exe_fields::Entity, removed),
              kKindOf = offsetof(exe_fields::Entity, exactKind), kPoseFresh = offsetof(exe_fields::Entity, poseIsFresh),
              kPlace = offsetof(exe_fields::Entity, world.place), kParent = offsetof(exe_fields::Entity, parent),
              kSea = offsetof(exe_fields::Game, sea), kGunYaw = offsetof(exe_fields::Gun, yaw), kShipSinking = offsetof(exe_fields::Ship, sinkingSeconds);
constexpr u32 kParts = offsetof(exe_fields::Entity, firstPart), kNextPart = offsetof(exe_fields::Entity, nextPart),
              kLocal = offsetof(exe_fields::Entity, local), kClass = offsetof(exe_fields::Unit, unitClass),
              kDummies = offsetof(exe_fields::ShipClass, places);
constexpr u32 kSoldierClass = offsetof(exe_fields::Soldier, soldierClass), kClassName = offsetof(exe_fields::SoldierClass, name);
constexpr u32 kGroupShip = offsetof(exe_fields::IdleActors, ship), kGroupPosts = offsetof(exe_fields::IdleActors, posts),
              kGroupFigures = offsetof(exe_fields::IdleActors, figures), kGroupFiguresEnd = offsetof(exe_fields::IdleActors, figuresEnd),
              kGroupSkip = offsetof(exe_fields::IdleActors, skipSize);
constexpr u32 kPathClock = offsetof(exe_fields::UnitPath, clock), kPathPace = offsetof(exe_fields::UnitPath, pace),
              kPathShip = offsetof(exe_fields::UnitPath, ship);
constexpr u32 kEnemyReports = offsetof(exe_fields::SightTable, enemyReports);
constexpr u32 kCameraPose = offsetof(exe_fields::Game, camera);
constexpr s32 kSoldierKind = 58, kGunKind = 32, kIsKindSlot = 23, kNodeFlags = offsetof(exe_fields::Node, flags), kNodeFresh = 2, kNodeWorld = offsetof(exe_fields::Node, world), kSetOwnerSlot = 69, kMovedSlot = 54, kRemoveCause = 2;
constexpr u32 kGunDestroyed = offsetof(exe_fields::Gun, destroyed), kGunUnit = offsetof(exe_fields::Gun, unit),
              kGunClass = offsetof(exe_fields::Gun, gunClass), kGunBarrels = offsetof(exe_fields::Gun, barrels),
              kGunCategory = offsetof(exe_fields::GunClass, category), kGunMuzzles = offsetof(exe_fields::GunClass, muzzles), kGunMuzzleNode = offsetof(exe_fields::Gun, muzzleNode);
constexpr u32 kPlaces = offsetof(exe_fields::ShipClass, places), kRecords = offsetof(exe_fields::ShipClass, records),
              kRecordPost = offsetof(exe_fields::PostRecord, post), kRecordAnimations = offsetof(exe_fields::PostRecord, animations), kRecordSize = 28, kPlaceSize = 64;
constexpr u32 kPathsOfClass = offsetof(exe_fields::ShipClass, paths), kUnitTraffic = offsetof(exe_fields::Game, unitTraffic);
constexpr s32 kShipKind = 6, kSubmarineKind = 8, kTorpedoBoatKind = 14;
constexpr int kMostPosts = gun_crew::kMostPostsInClass, kMostParts = 256, kMostReports = 4096, kMostPaths = 32, kLogLines = 60;
constexpr float kReportS = 60.0f, kTraceS = 2.0f, kWashedS = 5.0f;                  // a man the sea reached is away for so long

template <class T> T at(u32 address) { T v; std::memcpy(&v, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address)), sizeof v); return v; }
template <class T> void put(u32 address, T v) { std::memcpy(reinterpret_cast<void*>(static_cast<std::uintptr_t>(address)), &v, sizeof v); }
bool plausible(u32 address) { return address >= exe_fields::kNoObjectBelow && address < exe_fields::kNoObjectFrom && (address & 3u) == 0; }
struct V3 { float x, y, z; };
float distanceSq(V3 a, V3 b) { const float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z; return x * x + y * y + z * z; }
bool finite(V3 v) { return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z); }
float now() { return ::weapons::gameTime(); }                                 // weapons/clock.h: the one reader of the mission clock

struct Saved {                                                             // the registers a wrap must give back as they came
    x32::Cpu& c; u32 eax, ecx, edx;
    explicit Saved(x32::Cpu& cpu) : c(cpu), eax(cpu.eax), ecx(cpu.ecx), edx(cpu.edx) {}
    void restore() { c.eax = eax; c.ecx = ecx; c.edx = edx; }
};
V3 placeOf(u32 entity) {
    if (!at<std::uint8_t>(entity + kPoseFresh)) ::game::call(::game::exe::fn::entity::refreshWorld, entity);
    return at<V3>(entity + kPlace);
}
bool alive(u32 unit) { return plausible(unit) && at<std::uint8_t>(unit + kInWorld) && !at<std::uint8_t>(unit + kDead) && !at<std::uint8_t>(unit + kRemoved); }
bool camera(V3& out) {
    const u32 game = owners::game<u32>();
    if (!plausible(game)) return false;
    const u32 pose = at<u32>(game + kCameraPose);
    if (!plausible(pose)) return false;
    out = placeOf(pose);
    return finite(out);
}
// an enemy the ship's side knows of, nearer than alert_m
bool enemyNear(u32 ship, float range) {
    const s32 side = at<s32>(ship + kSide);
    if (side < 0 || side > 2 || range <= 0.0f) return false;
    const u32 table = at<u32>(::game::exe::var::ship::tables + 4u * static_cast<u32>(side));
    if (!plausible(table)) return false;
    const V3 here = placeOf(ship);
    const s32 count = at<s32>(table + kEnemyReports);
    u32 node = at<u32>(table + kEnemyReports + 4);
    for (s32 i = 0; i < count && i < kMostReports && plausible(node); ++i, node = at<u32>(node + 4)) {
        const u32 report = at<u32>(node + 8);
        if (!plausible(report)) continue;
        const u32 unit = at<u32>(report + 4);
        if (alive(unit) && distanceSq(placeOf(unit), here) < range * range) return true;
    }
    return false;
}

// ---- what is remembered
enum class Anim : uint8_t { kIdle, kWalk, kRun };
struct Man { u32 figure = 0; Anim anim = Anim::kIdle; float animAt = -1.0f, yaw = 0.0f; crew_places::Stand at{}; bool placed = false; };
struct Group {
    u32 ship = 0;
    std::bitset<kMostPosts> mine, nearGun;
    bool gunsScanned = false, crewResolved = false;
    Kind kinds[kMostPosts] = {};
    u32 gunOf[kMostPosts] = {};                                            // gun crew posts: the mount (a gun part of this ship) of the post
    u32 gunUnit[kMostPosts] = {};                                          // and what it said its unit was (+3F0h): a gun gone and its memory reused differs
    std::bitset<kMostPosts> show;                                          // decided before the game's tick
    std::vector<crew_places::Ring> rings;                                  // of the plan's mounts
    std::vector<crew_places::Walker> walkers;                              // of the plan's walk posts
    Man men[kMostPosts];
    float dryFrom[kMostPosts] = {};
    float stepAt = -1.0f, dt = 0.0f, traceAt = -1.0f;
};
// gun crews: what a class was given (the posts are in the class itself; this is what we know about them)
struct MountPlan { int category = 0, barrels = 1, men = 0, ordinal = 0, place = -1, first = 0; V3 local{}; };      // place: in the table; first: its first post
struct PostPlan { int mount = 0, k = 0; gun_crew::Role role = gun_crew::Role::kNone; };
struct WalkPost { int walk = 0; float share = 0.0f, length = 0.0f; };
struct ClassPlan {
    int id = 0;
    int points = 0;                                                        // places the class had from its model
    const crew_places::ClassTable* places = nullptr;
    std::bitset<kMostPosts> leftOut;                                       // own posts with no right place
    std::vector<fire_team::P3> own;                                        // the own posts as the model has them
    int walkFirst = 0;
    std::vector<WalkPost> walks;
    int native = 0, total = 0;                                             // the game's posts 0 .. native-1, ours native .. total-1
    bool filled = false;                                                   // the places are written (from the first ship of the class that ticks)
    bool japan = false;
    int guns = 0;                                                          // gun parts seen on the ship that made the plan
    int gunEnd = 0;                                                        // gun crew posts native .. gunEnd-1, fire team posts fireFirst ..
    const fire_team::ClassTable* fire = nullptr;
    int fireFirst = 0, fireCount = 0;
    int frame = 0;                                                         // fire teams: 0 not looked at, 1 places in the model frame, -1 not
    float fillTryAt = -1.0f;                                               // fix2010: the next try of fillClass (once a second per class, not every tick)
    std::vector<MountPlan> mounts;
    std::vector<PostPlan> posts;
};
struct ShipState { Watch watch; u32 paths[kMostPaths] = {}; int pathCount = 0; bool wasAlert = false; };
struct Path { u32 ship = 0; float last = -1.0f; };
struct Cost { u64 frameNs = 0, sumNs = 0, mostNs = 0, frames = 0, frame = 0; };                 // of all wraps in one frame (Frames)
std::recursive_mutex g_lock;
std::unordered_map<u32, Group> g_groups;
std::unordered_map<u32, ShipState> g_ships;
std::unordered_map<u32, Path> g_paths;
Ranker g_ranker;
Cap g_cap;
Cost g_cost;
Frames g_frames;
float g_lastNow = -1.0f, g_reportAt = 0.0f;
int g_logged = 0;
u64 g_ns = 0, g_calls = 0;
int g_figures = 0, g_figuresFrameMost = 0;
float g_frameAt = -1.0f;                                                   // when somebody was counted last
u64 g_figuresFrame = 0;
int g_figuresThisFrame = 0;

void forgetFires();
void forgetAllIfNewMission(float t) {
    static u32 known = 0;                                                  // the clock alone misses a first crew that comes later than the last mission's end
    const u32 ended = ::mission_end::worldsEnded.load();
    if (t >= g_lastNow && known == ended) { g_lastNow = t; return; }
    known = ended;
    g_groups.clear(); g_ships.clear(); g_paths.clear(); g_ranker = Ranker{}; g_cap = Cap{};
    forgetFires();
    g_lastNow = t; g_reportAt = t + kReportS;
}
void say(const char* what, u32 ship, const char* text = "") {
    if (!settings().log || g_logged >= kLogLines) return;
    ++g_logged;
    x32::glog("deck_crew: %s ship %08X side %d %s", what, ship, at<s32>(ship + kSide), text);
}
// the alarm of a ship, looked at once a second
ShipState& stateOf(u32 ship, float t) {
    ShipState& s = g_ships[ship];
    if (lookDue(s.watch, t)) {
        look(s.watch, t, enemyNear(ship, settings().alertM), settings());
        if (s.watch.alert != s.wasAlert) { s.wasAlert = s.watch.alert; say(s.watch.alert ? "battle stations" : "stand down", ship); }
    }
    return s;
}
// shown at all: mode, distance, rank among the nearest
bool shipOn(u32 ship, float t) {
    V3 eye{};
    if (!camera(eye)) return settings().mode != Mode::kOff;
    const float d = distanceSq(placeOf(ship), eye);
    g_ranker.tell(ship, d, t);
    return shipShown(settings(), d, g_ranker.rankOf(ship));
}

// ---- the posts of a ship (ShipIdleActors)
u32 figureAt(u32 group, int i) {
    const u32 first = at<u32>(group + kGroupFigures), end = at<u32>(group + kGroupFiguresEnd);
    if (!plausible(first) || end < first || static_cast<u32>(i) >= (end - first) / 4u) return 0;
    return at<u32>(first + 4u * static_cast<u32>(i));
}
bool skipBit(u32 group, int i, bool* value, bool set = false, bool to = false) {      // read (and maybe write) bit i of the skip vector
    const u32 size = at<u32>(group + kGroupSkip), words = at<u32>(group + kGroupSkip + 8);
    if (!plausible(words) || static_cast<u32>(i) >= size) return false;
    const u32 word = words + 4u * (static_cast<u32>(i) >> 5), bit = 1u << (static_cast<u32>(i) & 31u);
    u32 w = at<u32>(word);
    if (value) *value = (w & bit) != 0;
    if (set) { w = to ? (w | bit) : (w & ~bit); put(word, w); }
    return true;
}
void endFigure(u32 group, int i) {
    const u32 figure = figureAt(group, i);
    if (!plausible(figure)) return;
    ::game::callVirtual(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(figure)), kSetOwnerSlot, {0});
    ::game::call(::game::exe::fn::entity::remove, figure, {kRemoveCause});
    put<u32>(at<u32>(group + kGroupFigures) + 4u * static_cast<u32>(i), 0u);
}
Kind kindOfFigure(u32 figure) {
    if (!plausible(figure) || at<s32>(figure + kKindOf) != kSoldierKind) return Kind::kUnknown;
    const u32 type = at<u32>(figure + kSoldierClass);
    if (!plausible(type)) return Kind::kUnknown;
    const s32 length = at<s32>(type + kClassName);
    const u32 text = at<u32>(type + kClassName + 4);
    if (length <= 0 || length > 64 || !text || text < exe_fields::kNoObjectBelow) return Kind::kUnknown;
    return kindOfName(std::string_view(reinterpret_cast<const char*>(static_cast<std::uintptr_t>(text)), static_cast<size_t>(length)));
}
// the posts within gunPostM of a gun mount of the ship (its parts and their parts), once
void scanGuns(Group& g, u32 ship, int posts) {
    g.gunsScanned = true;
    V3 guns[kMostParts]; int n = 0;
    u32 stack[kMostParts]; int top = 0, guard = 0;
    for (u32 p = at<u32>(ship + kParts); plausible(p) && top < kMostParts && guard < kMostParts; p = at<u32>(p + kNextPart), ++guard) stack[top++] = p;
    while (top > 0 && n < kMostParts && guard < 4 * kMostParts) {
        const u32 part = stack[--top]; ++guard;
        if (!alive(part)) continue;
        if (::game::callVirtual<bool>(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(part)), kIsKindSlot, {kGunKind})) { const V3 v = placeOf(part); if (finite(v)) guns[n++] = v; }
        for (u32 q = at<u32>(part + kParts); plausible(q) && top < kMostParts; q = at<u32>(q + kNextPart)) stack[top++] = q;
    }
    const u32 type = at<u32>(ship + kClass);
    if (!plausible(type) || n == 0) return;
    const u32 first = at<u32>(type + kDummies + 4), end = at<u32>(type + kDummies + 8);
    if (!plausible(first) || end < first) return;
    const float* m = reinterpret_cast<const float*>(static_cast<std::uintptr_t>(ship + kLocal));   // the matrix Update places the posts by
    const float most = settings().gunPostM * settings().gunPostM;
    for (int i = 0; i < posts && static_cast<u32>(i) < (end - first) / 64u; ++i) {
        const V3 p = at<V3>(first + 64u * static_cast<u32>(i) + 48u);
        const float w = p.x * m[3] + p.y * m[7] + p.z * m[11] + m[15];
        if (!(std::fabs(w) > 1e-6f)) continue;
        const V3 world{(p.x * m[0] + p.y * m[4] + p.z * m[8] + m[12]) / w, (p.x * m[1] + p.y * m[5] + p.z * m[9] + m[13]) / w, (p.x * m[2] + p.y * m[6] + p.z * m[10] + m[14]) / w};
        for (int k = 0; k < n; ++k) if (distanceSq(world, guns[k]) <= most) { g.nearGun.set(static_cast<size_t>(i)); break; }
    }
}
// ---- gun crews ([crew] gun_crews, gun_crew.h)
std::unordered_map<u32, ClassPlan> g_classes;
std::chrono::steady_clock::time_point g_lastTickWall{};
bool g_ticked = false;
int g_classesManned = 0, g_crewPosts = 0;

int recordCount(u32 cls) { const u32 b = at<u32>(cls + kRecords + 4), e = at<u32>(cls + kRecords + 8); return plausible(b) && e >= b ? static_cast<int>((e - b) / kRecordSize) : 0; }
int placeCount(u32 cls) { const u32 b = at<u32>(cls + kPlaces + 4), e = at<u32>(cls + kPlaces + 8); return plausible(b) && e >= b ? static_cast<int>((e - b) / kPlaceSize) : 0; }
// the plan of a class, if it still describes the class (a class made anew at the same address has the game's count again: no plan)
constexpr u32 kClassId = offsetof(exe_fields::VehicleClass, number);
// The model of a class can have more "idle" points than its table has posts (Essex: 23 points, no post; 57 of 193 classes): the game puts post i on
// place i and never reads the rest. Our posts take those places first; only then new ones are pushed.
bool intact(const ClassPlan& p, u32 cls) { return recordCount(cls) == p.total && placeCount(cls) == std::max(p.total, p.points); }
const ClassPlan* planOf(u32 cls) {
    static u32 knownClasses = 0;
    const u32 ended = ::mission_end::classesEnded.load();
    if (knownClasses != ended) { g_classes.clear(); knownClasses = ended; }
    const auto it = g_classes.find(cls);
    if (it == g_classes.end() || it->second.id != at<s32>(cls + kClassId)) return nullptr;
    return intact(it->second, cls) ? &it->second : nullptr;
}
// the gun parts of a ship, its parts and their parts, in the order the game keeps them
int gunsOf(u32 ship, u32* out, int most) {
    u32 stack[kMostParts]; int top = 0, guard = 0, n = 0;
    for (u32 p = at<u32>(ship + kParts); plausible(p) && top < kMostParts && guard < kMostParts; p = at<u32>(p + kNextPart), ++guard) stack[top++] = p;
    // depth first, the first part first: push in reverse
    std::reverse(stack, stack + top);
    while (top > 0 && n < most && guard < 4 * kMostParts) {
        const u32 part = stack[--top]; ++guard;
        if (!plausible(part) || at<std::uint8_t>(part + kDead) || at<std::uint8_t>(part + kRemoved)) continue;
        if (::game::callVirtual<bool>(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(part)), kIsKindSlot, {kGunKind}) &&
            plausible(at<u32>(part + kGunClass)))
            out[n++] = part;
        u32 children[kMostParts]; int c = 0;
        for (u32 q = at<u32>(part + kParts); plausible(q) && c < kMostParts; q = at<u32>(q + kNextPart)) children[c++] = q;
        while (c > 0 && top < kMostParts) stack[top++] = children[--c];
    }
    return n;
}
int categoryOf(u32 gun) { return at<s32>(at<u32>(gun + kGunClass) + kGunCategory); }
int barrelsOf(u32 gun) {
    const u32 cls = at<u32>(gun + kGunClass), b = at<u32>(cls + kGunMuzzles), e = at<u32>(cls + kGunMuzzles + 4);
    int n = plausible(b) && e >= b ? static_cast<int>((e - b) / 12u) : 0;
    if (n <= 0) n = at<s32>(gun + kGunBarrels);
    return std::clamp(n, 1, 8);
}
bool mountAlive(u32 gun) { return alive(gun) && !at<std::uint8_t>(gun + kGunDestroyed); }
bool isKind(u32 entity, s32 kind) { return ::game::callVirtual<bool>(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(entity)), kIsKindSlot, {kind}); }

// one post more in the class, the game's own way (as the class loader 831840 and the model binder 82FE30 make them): a 64-byte place
// (push_back 82CA40) and a ShipIdleRecord (resize 82F8E0 with a constructed record, the callee ends it) with its template and animations
void soldierTemplate(u32 record, const char* name) {
    using namespace ::game;
    OnGameStack<String, 8> text;
    text.get()->construct(std::string_view(name));
    const u32 types = callWith(exe::fn::namedTable::valueOf, {{&Cpu::ecx, at<u32>(exe::var::data::data_E1867C)}, {&Cpu::ebx, 0u}},
                               {exe::var::text::SoldierTypes});
    const u32 key = callWith(exe::fn::sceneEnumeration::valueOf, {{&Cpu::ecx, types}, {&Cpu::ebx, 0u}}, {text.get()->characters.address});
    call(exe::fn::other::SoldierClass_GetOrLoad_004B1400, addressOf(text.get()));
    {
        OnGameStack<u32, 4> word;
        *word.get() = key;
        const u32 weight = call(exe::fn::shared::fn_499030, record, {addressOf(word.get())});
        if (plausible(weight)) put<float>(weight, 1.0f);
    }
    text.get()->destroy();
}
void soldierAnimation(u32 record, const char* name, float weight) {
    using namespace ::game;
    OnGameStack<String, 8> text;
    text.get()->construct(std::string_view(name));
    const u32 place = call(exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, record + kRecordAnimations, {addressOf(text.get())});
    if (plausible(place)) put<float>(place, weight);
    text.get()->destroy();
}
bool addPost(u32 cls, gun_crew::Role role, bool japan, bool walks = false) {
    using namespace ::game;
    const int n = recordCount(cls), points = placeCount(cls);
    if (points < n) return false;
    if (points > n) {                                                      // a point of the model without a post: its place is ours
        float* m = reinterpret_cast<float*>(static_cast<std::uintptr_t>(at<u32>(cls + kPlaces + 4) + kPlaceSize * static_cast<u32>(n)));
        for (int i = 0; i < 16; ++i) m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
        m[13] = -500.0f;
    } else {
        OnGameStack<float, kPlaceSize> place;                              // out of sight below the keel until the first ship fills it in
        float* m = place.get();
        for (int i = 0; i < 16; ++i) m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
        m[13] = -500.0f;
        call(exe::fn::other::fn_82CA40, cls + kPlaces, {addressOf(m)});
    }
    if (placeCount(cls) != std::max(points, n + 1)) return false;
    {
        OnGameStack<u32, 4 + kRecordSize> arguments;                       // count, then the record by value
        u32* a = arguments.get();
        a[0] = static_cast<u32>(n + 1);
        call(exe::fn::ships::BSP_ShipIdleRecord_Construct, addressOf(a + 1));
        callPlaced(exe::fn::ships::BSP_ShipClass_ResizeIdleRecords, {{&Cpu::ecx, cls + kRecords}}, {}, a);
    }
    if (recordCount(cls) != n + 1) return false;
    const u32 record = at<u32>(cls + kRecords + 4) + kRecordSize * static_cast<u32>(n);
    put<s32>(record + kRecordPost, n);
    if (role == gun_crew::Role::kPointer) {
        soldierTemplate(record, japan ? "JPOfficer_shiptraffic" : "USOfficer_shiptraffic");
        soldierAnimation(record, japan ? "JP_officer_use_binocular" : "US_officer_use_binocular", 1.0f);
    } else if (walks) {
        soldierTemplate(record, japan ? "JPMatroz_shiptraffic" : "USMatroz_shiptraffic");
        soldierAnimation(record, "walk_unarmed_matroz", 1.0f);
    } else {
        soldierTemplate(record, japan ? "JPMatroz_shiptraffic" : "USMatroz_shiptraffic");
        soldierAnimation(record, "stand_idle_matroz", 0.6f);
        soldierAnimation(record, "stand_idle_matroz_2", 0.4f);
    }
    return true;
}
// the matrix of post i of the class (its place: words 12 .. 14)
float* placeMatrix(u32 cls, int i) { return reinterpret_cast<float*>(static_cast<std::uintptr_t>(at<u32>(cls + kPlaces + 4) + kPlaceSize * static_cast<u32>(i))); }
// the class's own posts: right, moved to the nearest right place, or left out (the points of many models are another ship's, moved)
void rightOwnPosts(ClassPlan& plan, u32 cls) {
    const crew_places::ClassTable& c = *plan.places;
    std::vector<crew_places::Point> to;
    for (int k = 0; k < c.postCount; ++k) to.push_back({c.posts[k].toX, c.posts[k].toY, c.posts[k].toZ});
    int moved = 0, unknown = 0;
    plan.leftOut.reset();
    plan.own.clear();
    for (int i = 0; i < plan.native; ++i) {
        float* m = placeMatrix(cls, i);
        int k = crew_places::nearestTo(c.posts, c.postCount, m[12], m[13], m[14], 0.3f);
        if (k < 0) k = crew_places::nearestTo(to.data(), c.postCount, m[12], m[13], m[14], 0.05f);                 // moved already
        plan.own.push_back(k >= 0 ? fire_team::P3{c.posts[k].x, c.posts[k].y, c.posts[k].z} : fire_team::P3{m[12], m[13], m[14]});
        if (k < 0 || !c.posts[k].use) { plan.leftOut.set(static_cast<size_t>(i)); unknown += k < 0; continue; }
        const crew_places::Post& p = c.posts[k];
        moved += std::fabs(m[12] - p.toX) + std::fabs(m[13] - p.toY) + std::fabs(m[14] - p.toZ) > 0.01f;
        m[12] = p.toX; m[13] = p.toY; m[14] = p.toZ;
    }
    if (settings().log && g_logged < kLogLines && plan.native > 0) {
        ++g_logged;
        x32::glog("deck_crew: own posts: class %08X (VehicleClass %d): %d posts, %d moved, %d left out (%d not in the table)", cls, plan.id, plan.native, moved,
                  static_cast<int>(plan.leftOut.count()), unknown);
    }
}
struct Frame { float r[3][3]; V3 t; bool ok = false; };
Frame frameOf(u32 ship);
bool toLocal(const Frame& f, V3 world, float out[3]);
// UnitTraffic_Create: the first ship of a class at mission load gives the class its gun crew posts, a class in fire_team_classes.h the posts of its
// hose teams (kShipSets x hoses x 2 men, below the keel until a hose needs them), and the walkers of its deck paths
void manClass(u32 ship) {
    const gun_crew::Settings& gs = gun_crew::settings();
    const fire_team::Settings& fs = fire_team::settings();
    const u32 cls = at<u32>(ship + kClass);
    if (!plausible(cls)) return;
    const fire_team::ClassTable* table = fs.on ? fire_team::classOf(at<s32>(cls + kClassId)) : nullptr;
    const crew_places::ClassTable* places = crew_places::classOf(at<s32>(cls + kClassId));
    if (!places && !table) return;
    if (planOf(cls)) return;                                               // done (or left)
    ClassPlan& plan = g_classes[cls];
    plan = ClassPlan{};
    plan.id = at<s32>(cls + kClassId);
    plan.native = plan.total = plan.gunEnd = plan.walkFirst = recordCount(cls);
    plan.filled = true;
    plan.points = placeCount(cls);
    if (plan.points < plan.native || plan.native > kMostPosts) {
        x32::glog("deck_crew: class %08X (VehicleClass %d) LEFT WITHOUT CREW: %d posts, %d places", cls, plan.id, plan.native, plan.points);
        return;
    }
    if (places) { plan.places = places; rightOwnPosts(plan, cls); }
    const float t = now();
    const float wall = g_ticked ? std::chrono::duration<float>(std::chrono::steady_clock::now() - g_lastTickWall).count() : 1e9f;
    if (!gun_crew::atLoad(t, wall, g_ticked, gs)) {
        say("gun crews / fire teams: class first seen while the mission runs, left as it is", ship);
        return;
    }
    if (!isKind(ship, kShipKind) || isKind(ship, kSubmarineKind) || isKind(ship, kTorpedoBoatKind)) return;
    plan.japan = places ? places->japan : at<s32>(ship + kSide) == 1;      // the navy of the class, not who sails the ship in this mission
    if (!crew_places::tuning().classUniform) plan.japan = !plan.japan;
    if (places && settings().mode != Mode::kOff && settings().walkers) {   // the paths of the deck: sparse one, full all; two men on a long one
        const int paths = std::min(places->walkCount, settings().mode == Mode::kSparse ? 1 : crew_places::kMostWalks);
        for (int w = 0; w < paths; ++w) {
            const crew_places::Walk& path = places->walks[w];
            if (path.count < 2) continue;
            const float length = crew_places::lengthOf(places->points + path.first, path.count);
            const int men = length >= 40.0f ? 2 : 1;
            for (int k = 0; k < men; ++k) plan.walks.push_back(WalkPost{w, (0.25f + static_cast<float>(k)) / static_cast<float>(men), length});
        }
    }
    const int fireTeams = table ? fire_team::postsOf(*table, fs) : 0;      // their room is kept: a big ship's AA crews took it all
    if (plan.native + fireTeams + static_cast<int>(plan.walks.size()) > kMostPosts) plan.walks.clear();
    if (gs.on && places) {
        u32 guns[kMostParts];
        plan.guns = gunsOf(ship, guns, kMostParts);
        if (plan.guns == 0) say("gun crews: no gun on the first ship of its class at set-up, none for the class", ship);
        int men[kMostParts] = {};
        int mounts = 0;
        for (int j = 0; j < plan.guns; ++j) {
            MountPlan m;
            m.category = categoryOf(guns[j]); m.barrels = barrelsOf(guns[j]); m.ordinal = j;
            m.men = gun_crew::menOf(m.category, m.barrels, gs);
            if (m.men <= 0) continue;                                      // where it stands is known only in the mission (fillClass): the game places the guns later
            plan.mounts.push_back(m);
            men[mounts++] = m.men;
        }
        const int room = std::clamp(kMostPosts - plan.native - fireTeams, 0, gs.most);
        gun_crew::trim(men, mounts, std::min(room, kMostPosts - plan.native - fireTeams - static_cast<int>(plan.walks.size())));
        for (int j = 0; j < mounts; ++j) {
            MountPlan& m = plan.mounts[static_cast<size_t>(j)];
            m.men = men[j];
            m.first = static_cast<int>(plan.posts.size());
            for (int k = 0; k < men[j]; ++k) {
                const gun_crew::Role role = gun_crew::roleOf(m.category, m.men, k);
                if (!addPost(cls, role, plan.japan)) { plan.total = std::min(recordCount(cls), placeCount(cls)); m.men = k; j = mounts; break; }
                plan.posts.push_back(PostPlan{static_cast<int>(&m - plan.mounts.data()), k, role});
                plan.total = plan.native + static_cast<int>(plan.posts.size());
            }
        }
        if (plan.total > plan.native) {
            ++g_classesManned; g_crewPosts += plan.total - plan.native;
            if (settings().log && g_logged < kLogLines) {
                ++g_logged;
                x32::glog("deck_crew: gun crews: class %08X (VehicleClass %d) gets %d posts at %d mounts (%d guns, %d posts of its own)", cls,
                          plan.id, plan.total - plan.native, mounts, plan.guns, plan.native);
            }
        }
    }
    plan.filled = plan.posts.empty();                                      // nothing for fillClass to place
    plan.gunEnd = plan.walkFirst = plan.total;
    const auto sailors = [&](int most, bool walk) {
        int made = 0;
        while (made < most && addPost(cls, gun_crew::Role::kSailor, plan.japan, walk)) ++made;
        plan.total = std::min(recordCount(cls), placeCount(cls));
        return made;
    };
    if (table && intact(plan, cls)) {
        const int want = fire_team::postsOf(*table, fs);
        if (plan.total + want > kMostPosts) {
            say("fire teams: no room for the hose teams of the class (128 posts)", ship);
        } else {
            const int made = sailors(want, false);
            if (made == want) { plan.fire = table; plan.fireFirst = plan.gunEnd; plan.fireCount = made; }
            if (settings().log && g_logged < kLogLines) {
                ++g_logged;
                x32::glog("deck_crew: fire teams: class %08X (VehicleClass %d, %s) gets %d of %d hose team posts (%d hoses x %d ships x 2 men), %d hydrants",
                          cls, table->id, table->model, made, want, fire_team::hosesOf(*table, fs), fire_team::kShipSets, table->stationCount);
            }
        }
    }
    plan.walkFirst = plan.total;
    if (!plan.walks.empty() && intact(plan, cls)) {
        const int made = sailors(static_cast<int>(plan.walks.size()), true);
        plan.walks.resize(static_cast<size_t>(made));
        for (int i = 0; i < made; ++i) {                                   // within the game's 300 m of the ship like every post
            const crew_places::Point& p = places->points[places->walks[plan.walks[static_cast<size_t>(i)].walk].first];
            float* m = placeMatrix(cls, plan.walkFirst + i);
            m[12] = p.x; m[13] = p.y; m[14] = p.z;
        }
        if (settings().log && g_logged < kLogLines) {
            ++g_logged;
            x32::glog("deck_crew: walkers: class %08X (VehicleClass %d) gets %d on %d of its %d paths", cls, plan.id, made, plan.walks.empty() ? 0 : plan.walks.back().walk + 1, places->walkCount);
        }
    } else plan.walks.clear();
}

// the matrix the posts are placed by (+74h, rows = model axes in the world) and back
Frame frameOf(u32 ship) {
    Frame f;
    const float* m = reinterpret_cast<const float*>(static_cast<std::uintptr_t>(ship + kLocal));
    if (std::fabs(m[3]) > 1e-4f || std::fabs(m[7]) > 1e-4f || std::fabs(m[11]) > 1e-4f || std::fabs(m[15] - 1.0f) > 1e-3f) return f;
    for (int a = 0; a < 3; ++a) for (int b = 0; b < 3; ++b) f.r[a][b] = m[4 * a + b];
    f.t = V3{m[12], m[13], m[14]};
    f.ok = finite(f.t);
    return f;
}
// world = local * R + t  ->  local = (world - t) * R^-1
bool toLocal(const Frame& f, V3 world, float out[3]) {
    const float (*r)[3] = f.r;
    const float det = r[0][0] * (r[1][1] * r[2][2] - r[1][2] * r[2][1]) - r[0][1] * (r[1][0] * r[2][2] - r[1][2] * r[2][0]) +
                      r[0][2] * (r[1][0] * r[2][1] - r[1][1] * r[2][0]);
    if (!(std::fabs(det) > 1e-9f)) return false;
    const float w[3] = {world.x - f.t.x, world.y - f.t.y, world.z - f.t.z};
    // solve l * R = w (row vector): R^T l^T = w^T, Cramer
    for (int c = 0; c < 3; ++c) {
        float m[3][3];
        for (int a = 0; a < 3; ++a) for (int b = 0; b < 3; ++b) m[a][b] = r[a][b];
        for (int b = 0; b < 3; ++b) m[c][b] = w[b];
        out[c] = (m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
                  m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0])) / det;
    }
    return std::isfinite(out[0]) && std::isfinite(out[1]) && std::isfinite(out[2]);
}
// the first ship of a class that ticks finds the mounts of the table (until then the crew posts are skipped, below the keel)
void fillClass(ClassPlan& plan, u32 cls, u32 ship) {
    const Frame f = frameOf(ship);
    if (!f.ok || !plan.places) return;
    u32 guns[kMostParts];
    if (gunsOf(ship, guns, kMostParts) != plan.guns) return;               // a gun already gone: wait for another ship / tick
    for (const MountPlan& m : plan.mounts) if (categoryOf(guns[m.ordinal]) != m.category) return;
    int on = 0, without = 0;
    for (MountPlan& m : plan.mounts) {
        float g[3];
        if (!toLocal(f, placeOf(guns[m.ordinal]), g)) return;
        m.local = V3{g[0], g[1], g[2]};
        m.place = crew_places::nearestTo(plan.places->mounts, plan.places->mountCount, g[0], g[1], g[2], 1.5f);
        if (m.place < 0) continue;
        ++on;
        const crew_places::Mount& c = plan.places->mounts[m.place];
        without += c.free == 0;
        for (int k = 0; k < m.men; ++k) {
            float* p = placeMatrix(cls, plan.native + m.first + k);
            p[12] = c.x; p[13] = c.deckY; p[14] = c.z;                      // each figure is put at its own place as soon as the game has made it
        }
    }
    plan.filled = true;
    if (settings().log && g_logged < kLogLines) {
        ++g_logged;
        x32::glog("deck_crew: gun crews placed: VehicleClass %d: %d of %d mounts on the table, %d without a free place ship %08X", plan.id, on, static_cast<int>(plan.mounts.size()), without, ship);
    }
}
// a ship's own mounts for the class's crew posts: the gun nearest the mount's place (same Function), within 2 m
void resolveCrews(Group& g, const ClassPlan& plan, u32 ship) {
    g.crewResolved = true;
    const Frame f = frameOf(ship);
    if (!f.ok) return;
    u32 guns[kMostParts];
    const int n = gunsOf(ship, guns, kMostParts);
    float local[kMostParts][3];
    bool known[kMostParts] = {};
    for (int j = 0; j < n; ++j) known[j] = toLocal(f, placeOf(guns[j]), local[j]);
    for (size_t i = 0; i < plan.posts.size() && plan.native + static_cast<int>(i) < kMostPosts; ++i) {
        const MountPlan& m = plan.mounts[static_cast<size_t>(plan.posts[i].mount)];
        u32 best = 0; float bestD = 4.0f;
        for (int j = 0; j < n; ++j) {
            if (!known[j] || categoryOf(guns[j]) != m.category) continue;
            const float dx = local[j][0] - m.local.x, dy = local[j][1] - m.local.y, dz = local[j][2] - m.local.z, d = dx * dx + dy * dy + dz * dz;
            if (d < bestD) bestD = d, best = guns[j];
        }
        g.gunOf[plan.native + static_cast<int>(i)] = best;
        g.gunUnit[plan.native + static_cast<int>(i)] = best ? at<u32>(best + kGunUnit) : 0;
    }
}
// is post i one of ours, and must it show now
bool crewPost(const ClassPlan* plan, int i) { return plan && i >= plan->native && i < plan->gunEnd; }
bool ourOtherPost(const ClassPlan* plan, int i) { return plan && i >= plan->gunEnd && i < plan->total; }   // fire team posts (or a part set of them)
bool fireShown(const Group& g, const ClassPlan& plan, int i);
bool walkPost(const ClassPlan* plan, int i) { return plan && i >= plan->walkFirst && i < plan->walkFirst + static_cast<int>(plan->walks.size()); }
bool crewShown(Group& g, const ClassPlan& plan, int i, bool alert) {
    if (!plan.filled || !g.crewResolved) return false;
    const PostPlan& p = plan.posts[static_cast<size_t>(i - plan.native)];
    if (plan.mounts[static_cast<size_t>(p.mount)].place < 0 || p.k >= g.rings[static_cast<size_t>(p.mount)].men) return false;      // no place for him
    const u32 gun = g.gunOf[i];
    const bool there = gun != 0 && at<u32>(gun + kGunUnit) == g.gunUnit[i] && (mountAlive(gun) || !crew_places::tuning().mountGone);
    return gun_crew::postShown(gun_crew::settings(), there, alert, p.k);
}
bool wanted(Group& g, const ClassPlan* plan, int i, const ShipState& s, float age) {
    if (crewPost(plan, i)) return crewShown(g, *plan, i, s.watch.alert);
    if (walkPost(plan, i)) return !g.walkers[static_cast<size_t>(i - plan->walkFirst)].inside;
    if (ourOtherPost(plan, i)) return fireShown(g, *plan, i);
    if (plan && plan->leftOut.test(static_cast<size_t>(i))) return false;
    return postShown(settings(), g.kinds[i], s.watch.alert, age, g.nearGun.test(static_cast<size_t>(i)), i);
}
int tierOf(const ClassPlan* plan, int i) { return crewPost(plan, i) ? 1 + plan->posts[static_cast<size_t>(i - plan->native)].k : walkPost(plan, i) ? 2 : 1; }

// ---- the men who move: the gun crews go round with their guns, the walkers walk
float gunYaw(u32 gun) { const float y = at<float>(gun + kGunYaw); return std::isfinite(y) ? crew_places::wrap(-y) : 0.0f; }
void stepMen(Group& g, const ClassPlan& plan, u32 ship, bool alert, float t) {
    const float dt = g.stepAt < 0.0f ? 0.0f : t - g.stepAt;
    g.stepAt = t; g.dt = std::clamp(dt, 0.0f, 0.5f);
    g.rings.resize(plan.mounts.size());
    if (g.crewResolved)
        for (size_t j = 0; j < plan.mounts.size(); ++j) {
            const MountPlan& m = plan.mounts[j];
            if (m.place < 0 || m.men <= 0) continue;
            const u32 gun = g.gunOf[plan.native + m.first];
            if (gun && at<u32>(gun + kGunUnit) == g.gunUnit[plan.native + m.first]) crew_places::stepRing(g.rings[j], plan.places->mounts[m.place], gunYaw(gun), m.men, dt);
        }
    g.walkers.resize(plan.walks.size());
    const float shift = static_cast<float>((ship * 2654435761u >> 20) % 1000u) / 1000.0f;      // two ships of a class do not walk in step
    for (size_t j = 0; j < plan.walks.size(); ++j)
        crew_places::step(g.walkers[j], plan.walks[j].length, alert, dt, std::fmod(plan.walks[j].share + shift, 1.0f), crew_places::Pace{});
}
// where the man of post i stands now, in the model frame; false = at the place of the class (it does not move)
bool standOf(const Group& g, const ClassPlan* plan, int i, crew_places::Stand& s, Anim& anim) {
    if (crewPost(plan, i)) {
        const PostPlan& p = plan->posts[static_cast<size_t>(i - plan->native)];
        const MountPlan& m = plan->mounts[static_cast<size_t>(p.mount)];
        if (m.place < 0) return false;
        const crew_places::Ring& r = g.rings[static_cast<size_t>(p.mount)];
        s = crew_places::standAt(plan->places->mounts[m.place], r.at[p.k]);
        anim = r.moves[p.k] ? Anim::kWalk : Anim::kIdle;
        return true;
    }
    if (!walkPost(plan, i)) return false;
    const crew_places::Walker& w = g.walkers[static_cast<size_t>(i - plan->walkFirst)];
    const crew_places::Walk& path = plan->places->walks[plan->walks[static_cast<size_t>(i - plan->walkFirst)].walk];
    s = crew_places::walkerAt(plan->places->points + path.first, path.count, w.s, w.way);
    anim = w.rest > 0.0f ? Anim::kIdle : g_ships[g.ship].watch.alert ? Anim::kRun : Anim::kWalk;
    return true;
}
void play(u32 figure, bool pointer, bool japan, Anim a) {                  // 4B0F80(name, loop, from the start): the feet follow the way he goes
    using namespace ::game;
    static const char* const kSailor[] = {"stand_idle_matroz", "walk_unarmed_matroz", "run_unarmed_matroz"};
    OnGameStack<String, 8> text;
    text.get()->construct(std::string_view(!pointer ? kSailor[static_cast<int>(a)] : a == Anim::kIdle ? (japan ? "JP_officer_use_binocular" : "US_officer_use_binocular")
                                                                                                      : (japan ? "jp_officer_walk" : "us_officer_walk")));
    call(exe::fn::soldier::plays, figure, {addressOf(text.get()), 1u, 0u});
    text.get()->destroy();
}
// is it the figure we have put to its place (not a new one at its address)
bool isPut(const Man& man, u32 figure) { return man.figure == figure && man.placed && crew_places::stillThere(man.at, reinterpret_cast<const float*>(static_cast<std::uintptr_t>(figure + kLocal)) + 12); }
// the figure of post i to its place (431410 sets the matrix in the ship and makes what hangs on it follow)
void moveMan(Group& g, const ClassPlan* plan, int i, u32 figure, float t) {
    Man& man = g.men[i];
    crew_places::Stand s; Anim anim;
    if (!standOf(g, plan, i, s, anim)) return;
    if (!plausible(figure) || at<u32>(figure + kParent) != g.ship) return;
    const float want = std::atan2(s.faceX, s.faceZ);
    const bool fresh = !isPut(man, figure);
    if (fresh) { man = Man{}; man.figure = figure; man.anim = walkPost(plan, i) ? Anim::kWalk : Anim::kIdle; man.yaw = want; man.animAt = t - 1.0f; }
    const float yaw = crew_places::towards(man.yaw, want, 6.0f * g.dt);     // he turns, he does not snap round
    if (anim != man.anim && (t - man.animAt > 0.3f || t < man.animAt)) {
        play(figure, crewPost(plan, i) && plan->posts[static_cast<size_t>(i - plan->native)].role == gun_crew::Role::kPointer, plan->japan, anim);
        man.anim = anim; man.animAt = t;
    }
    if (man.placed && std::fabs(s.x - man.at.x) + std::fabs(s.y - man.at.y) + std::fabs(s.z - man.at.z) < 1e-4f && std::fabs(yaw - man.yaw) < 1e-4f) return;
    man.at = s; man.yaw = yaw; man.placed = true;
    const float fx = std::sin(yaw), fz = std::cos(yaw);
    {
        ::game::OnGameStack<float, kPlaceSize> place;
        const float rows[16] = {fz, 0.0f, -fx, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, fx, 0.0f, fz, 0.0f, s.x, s.y, s.z, 1.0f};
        std::memcpy(place.get(), rows, sizeof rows);
        ::game::call(::game::exe::fn::camera_and_input::Entity_SetLocalMatrix, figure, {::game::addressOf(place.get())});
    }
    if (fresh) ::game::callVirtual(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(figure)), kMovedSlot);      // as the game's tick does after it
}
float seaAt(float x, float z) {
    const u32 game = owners::game<u32>(), sea = plausible(game) ? at<u32>(game + kSea) : 0u;
    const float h = plausible(sea) ? ::game::callFloat(::game::exe::fn::sea::waveHeight, sea, {x, z}) : 0.0f;
    return std::isfinite(h) ? h : 0.0f;
}
V3 toWorld(const Frame& f, float x, float y, float z) {
    return V3{x * f.r[0][0] + y * f.r[1][0] + z * f.r[2][0] + f.t.x, x * f.r[0][1] + y * f.r[1][1] + z * f.r[2][1] + f.t.y, x * f.r[0][2] + y * f.r[1][2] + z * f.r[2][2] + f.t.z};
}
float upOf(const Frame& f) { const float l = std::sqrt(f.r[1][0] * f.r[1][0] + f.r[1][1] * f.r[1][1] + f.r[1][2] * f.r[1][2]); return l > 1e-6f ? f.r[1][1] / l : 0.0f; }
// may the man of post i be on deck: the ship upright and not going down, his feet above the sea (a wave that reached him: away for kWashedS)
bool canBeThere(Group& g, const ClassPlan* plan, const Frame& f, u32 cls, int i, float up, float sinking, float t) {
    const crew_places::Tuning& rules = crew_places::tuning();              // planted fault 3 or 4: they stay on the sinking ship
    if (rules.dryOnly && rules.uprightOnly && sinking > 0.0f && sinking >= leaveDelay(i, settings())) return false;
    if (!f.ok) return true;
    crew_places::Stand s; Anim anim;
    if (!standOf(g, plan, i, s, anim)) {
        if (i >= placeCount(cls)) return false;
        const float* m = placeMatrix(cls, i);
        s.x = m[12]; s.y = m[13]; s.z = m[14];
    }
    const V3 w = toWorld(f, s.x, s.y, s.z);
    const float foot = w.y > 12.0f ? w.y : w.y - seaAt(w.x, w.z);          // no sea is higher: no question asked
    if (!crew_places::canStand(foot, up)) { g.dryFrom[i] = t + kWashedS; return false; }
    return !(t < g.dryFrom[i]) || g.dryFrom[i] - t > kWashedS + 1.0f;
}
float sinkingOf(u32 ship) { return !alive(ship) ? 1e9f : isKind(ship, kShipKind) ? at<float>(ship + kShipSinking) : 0.0f; }

// before the game's tick: false = the whole group goes away
bool postsBefore(u32 group, u32 ship, float t, int& posts) {
    Group& g = g_groups[group];
    if (g.ship != ship) g = Group{}, g.ship = ship;
    posts = std::min(at<s32>(group + kGroupPosts), kMostPosts);
    if (!shipOn(ship, t)) {                                                   // give back our bits, the flush ends every figure
        for (int i = 0; i < posts; ++i) if (g.mine.test(static_cast<size_t>(i))) skipBit(group, i, nullptr, true, false);
        g.mine.reset();
        g.stepAt = -1.0f;
        return false;
    }
    const u32 cls = at<u32>(ship + kClass);
    const ClassPlan* plan = planOf(cls);
    if (plan && !plan->filled && (plan->fillTryAt < 0.0f || t >= plan->fillTryAt || t + 1.0f < plan->fillTryAt)) {   // fix2010 (review item 16)
        ClassPlan& p = g_classes[cls];
        p.fillTryAt = t + 1.0f;                                            // every ship of the class may have lost a gun: a scan of 256 parts a tick was the cost
        fillClass(p, cls, ship);
    }
    if (plan && plan->filled && !g.crewResolved) resolveCrews(g, *plan, ship);
    const ShipState& s = stateOf(ship, t);
    if (plan) stepMen(g, *plan, ship, s.watch.alert, t);
    if (s.watch.alert && !g.gunsScanned) scanGuns(g, ship, std::min(posts, plan ? plan->native : posts));
    const float age = ageOf(s.watch, t);
    const Frame frame = frameOf(ship);
    const float up = frame.ok ? upOf(frame) : 1.0f, sinking = sinkingOf(ship);
    int ofTier[kTiers + 1] = {};
    g.show.reset();
    for (int i = 0; i < posts; ++i)
        if (wanted(g, plan, i, s, age) && canBeThere(g, plan, frame, cls, i, up, sinking, t)) { g.show.set(static_cast<size_t>(i)); ++ofTier[std::min(tierOf(plan, i), kTiers)]; }
    g_cap.tell(ship, ofTier, t, g_ranker, settings().figuresMost);
    const int level = g_cap.levelOf(ship);
    for (int i = 0; i < posts; ++i) {
        const bool want = g.show.test(static_cast<size_t>(i)) && tierOf(plan, i) <= level;
        g.show.set(static_cast<size_t>(i), want);
        if (want) moveMan(g, plan, i, figureAt(group, i), t);
        const bool ours = g.mine.test(static_cast<size_t>(i));
        if (!want && !ours) {
            bool skipped = false;
            if (!skipBit(group, i, &skipped) || skipped) continue;            // the game's own skip: not ours to touch
            endFigure(group, i);
            skipBit(group, i, nullptr, true, true);
            g.mine.set(static_cast<size_t>(i));
        } else if (want && ours) {
            skipBit(group, i, nullptr, true, false);
            g.mine.reset(static_cast<size_t>(i));
        }
    }
    return true;
}
// [crew] trace=1: what is really there, read back from the figures (tools/linuxfly/crew judges it against the models)
void traceShip(Group& g, const ClassPlan* plan, u32 group, u32 ship, const ShipState& s, float t, int posts) {
    if (g.traceAt >= 0.0f && t < g.traceAt && g.traceAt - t < 2.0f * kTraceS) return;
    g.traceAt = t + kTraceS;
    const Frame f = frameOf(ship);
    if (!f.ok) return;
    V3 eye{};
    const float away = camera(eye) ? std::sqrt(distanceSq(placeOf(ship), eye)) : -1.0f;
    x32::glog("crew: ship t=%.1f ship=%08X id=%d side=%d alert=%d up=%.2f sinking=%.1f dist=%.0f", t, ship, at<s32>(at<u32>(ship + kClass) + kClassId), at<s32>(ship + kSide),
              s.watch.alert ? 1 : 0, upOf(f), alive(ship) ? at<float>(ship + kShipSinking) : -1.0f, away);
    if (plan)
        for (size_t j = 0; j < plan->mounts.size(); ++j) {
            const MountPlan& m = plan->mounts[j];
            if (m.men <= 0 || !g.crewResolved) continue;
            const int post = plan->native + m.first;
            const u32 gun = g.gunOf[post];
            const bool there = gun && at<u32>(gun + kGunUnit) == g.gunUnit[post];
            float l[3] = {m.local.x, m.local.y, m.local.z}, yaw = 0.0f;
            if (there) {
                toLocal(f, placeOf(gun), l);
                const u32 muzzle = at<u32>(gun + kGunMuzzleNode);          // where the barrels really point, from the model of the gun
                if (plausible(muzzle)) {
                    if (!(at<u32>(muzzle + kNodeFlags) & kNodeFresh)) ::game::call(::game::exe::fn::node::refreshWorld, muzzle, {});
                    const u32 forward = muzzle + kNodeWorld + 32u;         // the third row of its matrix in the world
                    float a[3];
                    if (toLocal(f, V3{f.t.x + at<float>(forward), f.t.y + at<float>(forward + 4), f.t.z + at<float>(forward + 8)}, a)) yaw = std::atan2(a[0], a[2]);
                }
            }
            x32::glog("crew: mount ship=%08X m=%d x=%.2f y=%.2f z=%.2f alive=%d yaw=%.3f cat=%d barrels=%d", ship, static_cast<int>(j), l[0], l[1], l[2], there && mountAlive(gun) ? 1 : 0, yaw,
                      m.category, m.barrels);
        }
    for (int i = 0; i < posts; ++i) {
        const u32 figure = figureAt(group, i);
        if (!plausible(figure)) continue;
        if (at<u32>(figure + kParent) != ship) { x32::glog("crew: stray ship=%08X post=%d parent=%08X", ship, i, at<u32>(figure + kParent)); continue; }
        const V3 w = placeOf(figure);
        float l[3] = {};
        toLocal(f, w, l);
        const u32 type = at<u32>(figure + kSoldierClass);
        const char* name = plausible(type) && at<u32>(type + kClassName + 4) ? reinterpret_cast<const char*>(static_cast<std::uintptr_t>(at<u32>(type + kClassName + 4))) : "?";
        const bool crew = crewPost(plan, i), walk = walkPost(plan, i);
        x32::glog("crew: man ship=%08X post=%d kind=%c k=%d m=%d x=%.2f y=%.2f z=%.2f wy=%.2f class=%s run=%d", ship, i, crew ? 'G' : walk ? 'W' : ourOtherPost(plan, i) ? 'F' : 'O',
                  crew ? plan->posts[static_cast<size_t>(i - plan->native)].k : 0, crew ? plan->posts[static_cast<size_t>(i - plan->native)].mount : walk ? plan->walks[static_cast<size_t>(i - plan->walkFirst)].walk : -1,
                  l[0], l[1], l[2], w.y - seaAt(w.x, w.z), name, walk && g.men[i].anim == Anim::kRun ? 1 : 0);
    }
}
// after the game's tick: learn the kinds of new figures; one that must not be there goes before it is drawn
void postsAfter(u32 group, u32 ship, float t, int posts) {
    Group& g = g_groups[group];
    const ShipState& s = g_ships[ship];
    const ClassPlan* plan = planOf(at<u32>(ship + kClass));
    const float age = ageOf(s.watch, t);
    int shown = 0;
    for (int i = 0; i < posts; ++i) {
        const u32 figure = figureAt(group, i);
        if (!figure) continue;
        if (g.show.test(static_cast<size_t>(i)) && plausible(figure) && !isPut(g.men[i], figure)) moveMan(g, plan, i, figure, t);      // made in this tick: to his place before he is drawn
        if (g.kinds[i] == Kind::kUnknown) {
            g.kinds[i] = kindOfFigure(figure);
            if (g.kinds[i] != Kind::kUnknown && g_logged < kLogLines && settings().log && !crewPost(plan, i) && !ourOtherPost(plan, i)) {
                const u32 type = at<u32>(figure + kSoldierClass);
                say("post figure", ship, reinterpret_cast<const char*>(static_cast<std::uintptr_t>(at<u32>(type + kClassName + 4))));
            }
            if (!g.show.test(static_cast<size_t>(i)) || !wanted(g, plan, i, s, age)) {
                bool skipped = false;
                if (skipBit(group, i, &skipped) && !skipped) { endFigure(group, i); skipBit(group, i, nullptr, true, true); g.mine.set(static_cast<size_t>(i)); continue; }
            }
        }
        ++shown;
    }
    if (g_frames.number != g_figuresFrame) { g_figuresFrameMost = std::max(g_figuresFrameMost, g_figuresThisFrame); g_figures = g_figuresThisFrame; g_figuresThisFrame = 0; g_figuresFrame = g_frames.number; }
    g_frameAt = t;
    g_figuresThisFrame += shown;
    if (settings().trace) traceShip(g, plan, group, ship, s, t, posts);
}
// ---- fire teams ([crew] fire_teams, fire_team.h): hoses at the fires of a burning ship of a class in the table
constexpr u32 kModelNode = offsetof(exe_fields::Ship, modelNode), kRepair = offsetof(exe_fields::Ship, repair),
              kSinking = offsetof(exe_fields::Ship, sinkingSeconds), kEffectOver = 9;                  // an effect (+9 isOver)
using fire_team::P3;
struct SectionFire { bool on = false; P3 at{}; u32 effect = 0; };          // effect: 0 = the game made none (the camera was far away)
struct Burning {                                                           // a fire as it is drawn ([crew] fire_shrink, fire_flame)
    int key = -1;                                                          // -1: free
    float share = 1.0f, wetS = 0.0f;                                       // wetS: seconds under water so far
    float from = 1.0f, since = 0.0f, saidShare = 1.0f, saidAt = -1.0f;     // the log line: the share when the water came or stopped, and when
    bool wet = false;
    u32 flame = 0;                                                         // the fire effect that we put there (one user: ours)
};
struct FireShip {
    Burning burning[fire_team::kMostFires];
    int set = -1;                                                          // the class's post set this ship holds (-1 none)
    fire_team::Hose hoses[fire_team::kMostHoses];
    u32 effects[fire_team::kMostHoses][fire_team::kMostEffects] = {};
    int effectCount[fire_team::kMostHoses] = {};
    float showAt[fire_team::kMostHoses] = {};                              // the men of a hose show from then (one tick hidden: new places)
    float lookAt = -1.0f, seenAt = -1.0f, fireSince = -1.0f;
    u32 cls = 0;                                                           // fix2010: the class of the ship that made the entry (another class here = another ship)
};
std::mutex g_sectionLock;                                                  // RepairTask (setSectionEffect) notes, fireTick reads
std::unordered_map<u32, std::array<SectionFire, 20>> g_sections;           // ship -> its section fire effects (Repair::effects slots)
std::unordered_map<u32, FireShip> g_fireShips;
std::unordered_map<u32, std::array<u32, fire_team::kShipSets>> g_fireSets; // class -> the ship holding each post set
Ranker g_fireRanker;
int g_shrinkLines = 0, g_flamesStarted = 0;
int g_hosesNow = 0, g_hosesMost = 0, g_hosesStarted = 0, g_stripsStarted = 0, g_rowMissingSaid = 0, g_effectsMost = 0, g_farHoses = 0, g_hoseLines = 0;
constexpr int kHoseLines = 120, kShrinkLines = 400;                        // "hose:" / "fire:" lines in a log
constexpr float kShrinkSayS = 5.0f;                                        // a "fire:" line of one fire at most this often

::game::Lock* effectsLock() {
    const u32 owner = ::game::call<u32>(::game::exe::fn::effects::effectLock, 0);
    const u32 lock = owner ? at<u32>(owner + 4) : 0u;
    return plausible(lock) ? reinterpret_cast<::game::Lock*>(static_cast<std::uintptr_t>(lock)) : nullptr;
}
void letGoOf(u32 object) {                                                 // one user less (Counted::set(nullptr))
    if (!plausible(object)) return;
    if (_InterlockedDecrement(reinterpret_cast<volatile WinLong*>(static_cast<std::uintptr_t>(object + 4))) == 0)
        ::game::callVirtual(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(object)), 0);
}
// an effect of a kind (an EffectTemplate that somebody holds) on the ship's model node at the frame m (16 floats, the node's frame = the model's)
u32 startKind(u32 node, u32 description, const float* m) {
    using namespace ::game;
    OnGameStack<float, 64> place;
    std::memcpy(place.get(), m, 64);
    OnGameStack<u32, 4> made;
    _InterlockedIncrement(reinterpret_cast<volatile WinLong*>(static_cast<std::uintptr_t>(description + 4)));   // the starter takes one user over
    const Guard guard(effectsLock());
    callRegisters(exe::fn::effect::startOnNode, addressOf(made.get()), node, {description, addressOf(place.get()), 1u, 0u, 0u});
    return *made.get();                                                    // one user: ours
}
// an effect of row `row`; 0 = none (row not loaded)
u32 startOnShip(u32 node, int row, const float* m) {
    using namespace ::game;
    OnGameStack<u32, 4> kind;
    call(exe::fn::effects::effectById, call(exe::fn::effects::effectKinds, 0), {addressOf(kind.get()), row, 0u});
    const u32 description = *kind.get();
    if (!plausible(description)) {
        if (g_rowMissingSaid++ < 3) x32::glog("deck_crew: fire teams: Effects[%d] is not loaded in this mission (tools/fx/fireteam/fireteam_layer.py)", row);
        return 0;
    }
    const u32 made = startKind(node, description, m);
    letGoOf(description);                                                  // ours from effectById; the library keeps its own
    return made;
}
void stopOnShip(u32 effect) {                                              // the game's way of ending a section fire: parts stop, over, let go
    if (!plausible(effect)) return;
    const ::game::Guard guard(effectsLock());
    ::game::call(::game::exe::fn::pointEffect::stopAllParts, effect);
    put<std::uint8_t>(effect + kEffectOver, 1);
    letGoOf(effect);
}
float fireSeconds(u32 ship) { return ::game::callFloat(::game::exe::fn::shared::fn_939F70, ship + kRepair); }

// the places of the class's posts (the class's own first: the frame check)
P3 placeAt(u32 cls, int i) { return at<P3>(at<u32>(cls + kPlaces + 4) + kPlaceSize * static_cast<u32>(i) + 48u); }
bool checkFrame(ClassPlan& plan, u32 cls, u32 ship) {
    P3 own[64]; int n = 0;
    for (int i = 0; i < plan.native && n < 64; ++i) own[n++] = i < static_cast<int>(plan.own.size()) ? plan.own[static_cast<size_t>(i)] : placeAt(cls, i);      // before rightOwnPosts moved them
    const bool ok = n == 0 || fire_team::frameMatches(*plan.fire, own, n);
    if (settings().log && g_logged < kLogLines) {
        ++g_logged;
        x32::glog("deck_crew: fire teams: class %08X (VehicleClass %d): %d own posts, %s", cls, plan.fire->id, n,
                  n == 0 ? "none to check the frame by: the model frame is trusted" : ok ? "on the model's idle points: places in the model frame"
                                                                                          : "NOT on the model's idle points: no hose teams for the class");
    }
    (void)ship;
    return ok;
}
// the fire a section burns at: a fire point of the table near it, else the section itself
int keyOf(const fire_team::ClassTable& c, u32 part, P3 place) {
    const int spot = fire_team::snap(c, place);
    return spot >= 0 ? spot : 100 + static_cast<int>(part);
}
// the fires of a ship in the model frame: its section fire effects, else (fallback) the model's fire point while its fire pool burns
int firesOf(u32 ship, const fire_team::ClassTable& c, fire_team::Fire* out) {
    int n = 0;
    {
        std::lock_guard<std::mutex> hold(g_sectionLock);
        const auto it = g_sections.find(ship);
        if (it != g_sections.end())
            for (u32 part = 0; part < it->second.size() && n < fire_team::kMostFires; ++part) {
                const SectionFire& s = it->second[part];
                if (!s.on) continue;
                const int key = keyOf(c, part, s.at);
                bool seen = false;
                for (int i = 0; i < n; ++i) seen |= out[i].key == key;
                if (!seen) out[n++] = fire_team::Fire{key < 100 ? c.fires[key] : s.at, key};
            }
    }
    if (n == 0 && fire_team::settings().fallback && c.fireCount > 0) {
        const float f = fireSeconds(ship);
        if (std::isfinite(f) && f > 0.0f) out[n++] = fire_team::Fire{c.fires[0], 0};
    }
    return n;
}
// the plugs still usable: none within kDeadMountM of a destroyed mount of the ship
void plugsAlive(u32 ship, const fire_team::ClassTable& c, bool* ok) {
    for (int i = 0; i < fire_team::kMostStations; ++i) ok[i] = true;
    const Frame f = frameOf(ship);
    if (!f.ok) return;
    u32 stack[kMostParts]; int top = 0, guard = 0;
    for (u32 p = at<u32>(ship + kParts); plausible(p) && top < kMostParts && guard < kMostParts; p = at<u32>(p + kNextPart), ++guard) stack[top++] = p;
    while (top > 0 && guard < 4 * kMostParts) {
        const u32 part = stack[--top]; ++guard;
        if (!plausible(part)) continue;
        if (isKind(part, kGunKind) && !mountAlive(part)) {
            float l[3];
            if (toLocal(f, placeOf(part), l))
                for (int i = 0; i < c.stationCount && i < fire_team::kMostStations; ++i)
                    if (std::hypot(c.stations[i].x - l[0], c.stations[i].z - l[2]) < fire_team::kDeadMountM) ok[i] = false;
        }
        for (u32 q = at<u32>(part + kParts); plausible(q) && top < kMostParts; q = at<u32>(q + kNextPart)) stack[top++] = q;
    }
}
void endHose(FireShip& f, int h) {
    for (int k = 0; k < f.effectCount[h]; ++k) stopOnShip(f.effects[h][k]), f.effects[h][k] = 0;
    f.effectCount[h] = 0;
    f.hoses[h] = fire_team::Hose{};
}
// ---- the water works ([crew] fire_shrink, fire_team.h 3b, effects/flame_share.h) and the flame of a fire that shows none ([crew] fire_flame)
int rowOf(u32 effect) {                                                    // the Effects row of a running effect
    const u32 kind = at<u32>(effect + offsetof(exe_fields::PointEffect, templateRow));
    return plausible(kind) ? at<s32>(kind + offsetof(exe_fields::EffectTemplate, number)) : -1;
}
// the share of what burns at fire `key`: the game's section effects there (setSectionEffect takes its note back before it ends one, so a noted one
// lives while g_sectionLock is held) and our flame. Answers the flames told (particle models); stays: a section effect there leaves a flame
int tellFlames(u32 ship, const fire_team::ClassTable& c, const Burning& b, bool* stays) {
    int flames = 0;
    const ::game::Guard guard(effectsLock());
    std::lock_guard<std::mutex> hold(g_sectionLock);
    const auto it = g_sections.find(ship);
    if (it != g_sections.end())
        for (u32 part = 0; part < it->second.size(); ++part) {
            const SectionFire& s = it->second[part];
            if (!s.on || !plausible(s.effect) || keyOf(c, part, s.at) != b.key) continue;
            flames += effects::flame_share::ofEffect(s.effect, b.share);
            if (stays) *stays |= rowOf(s.effect) != fire_team::kMagazineFire;
        }
    if (plausible(b.flame)) flames += effects::flame_share::ofEffect(b.flame, b.share);
    return flames;
}
// the fire effect of the ship's own class that burns on: its fuel tank's (loaded with the class), 0 = none. Not the first best: a Fletcher's list also
// has a section with BigFire (138), a battleship's
u32 fireKindOf(u32 ship) {
    const u32 first = at<u32>(ship + offsetof(exe_fields::Unit, sections)), end = at<u32>(ship + offsetof(exe_fields::Unit, sectionsEnd));
    if (!plausible(first) || !plausible(end) || end - first > 4u * 64u) return 0;
    for (u32 p = first; p < end; p += 4u) {
        const u32 section = at<u32>(p), kind = plausible(section) ? at<u32>(section + offsetof(exe_fields::DamageSection, fireEffect)) : 0u;
        if (plausible(kind) && at<s32>(section + offsetof(exe_fields::DamageSection, part)) == fire_team::kFuelTank) return kind;
    }
    return 0;
}
void sayFire(u32 ship, Burning& b, int streams, int flames, float t) {
    if (!settings().log || g_shrinkLines >= kShrinkLines) return;
    ++g_shrinkLines;
    b.saidAt = t; b.saidShare = b.share;
    x32::glog("deck_crew: fire: ship %08X fire %d under %d streams: share %.2f -> %.2f after %.0f s, %d flames%s", ship, b.key, streams, b.from, b.share, t - b.since, flames,
              b.flame ? " (ours: the game shows none here)" : "");
}
void endBurning(u32 ship, Burning& b) {
    if (b.wetS > 0.0f && settings().log && g_shrinkLines < kShrinkLines) {
        ++g_shrinkLines;
        x32::glog("deck_crew: fire: ship %08X fire %d is out: share %.2f, %.0f s under water", ship, b.key, b.share, b.wetS);
    }
    if (b.flame) stopOnShip(b.flame);                                      // its last flames go out as small as they are
    b = Burning{};
}
// every look: seen = the ship is near enough for hoses, near = our flames may stay
void tendFires(u32 ship, FireShip& f, const fire_team::ClassTable& c, const fire_team::Fire* fires, int n, bool seen, bool near, float dt, float t) {
    const fire_team::Settings& fs = fire_team::settings();
    if (!fs.shrink && !fs.flame) return;
    for (Burning& b : f.burning) {
        bool burns = b.key < 0;
        for (int i = 0; i < n; ++i) burns |= fires[i].key == b.key;
        if (!burns) endBurning(ship, b);
    }
    for (int i = 0; i < n; ++i) {
        Burning* b = nullptr;
        for (Burning& x : f.burning) if (x.key == fires[i].key) { b = &x; break; }
        if (!b) for (Burning& x : f.burning) if (x.key < 0) { b = &x; b->key = fires[i].key; b->since = t; break; }
        if (!b) return;
        const float water = fire_team::waterOn(f.hoses, b->key);
        int streams = 0;
        for (const fire_team::Hose& h : f.hoses) streams += h.on && h.key == b->key;
        const bool turned = (water > 0.0f) != b->wet;
        if (turned) b->wet = water > 0.0f, b->from = b->share, b->since = t;
        else if (fs.shrink) b->share = fire_team::shareAfter(b->share, water, dt, fs);
        if (b->wet && !turned) b->wetS += dt;
        bool stays = false;
        int flames = tellFlames(ship, c, *b, &stays);
        if (b->flame && (stays || !near)) { stopOnShip(b->flame); b->flame = 0; }
        else if (fs.flame && !b->flame && !stays && seen) {
            const u32 kind = fireKindOf(ship), node = at<u32>(ship + kModelNode);
            float m[16];
            fire_team::effectFrame(fire_team::splashAt(fire_team::onDeck(c, fires[i].at)), fire_team::kConeAxis, m);
            if (kind && plausible(node)) b->flame = startKind(node, kind, m);
            if (b->flame) ++g_flamesStarted, flames = tellFlames(ship, c, *b, nullptr);
            if (b->flame && settings().log && g_shrinkLines < kShrinkLines) {
                ++g_shrinkLines;
                x32::glog("deck_crew: fire: ship %08X fire %d: the game shows no flame here, ours burns (Effects %d)", ship, b->key, rowOf(b->flame));
            }
        }
        const bool moved = std::fabs(b->share - b->saidShare) >= 0.02f || (b->wet && b->share >= 1.0f);
        if (turned || (moved && t - b->saidAt >= kShrinkSayS)) sayFire(ship, *b, streams, flames, t);
    }
}
void endBurnings(u32 ship, FireShip& f, const fire_team::ClassTable* c) {   // nobody looks after the ship any more: its fires as the game has them
    for (Burning& b : f.burning) {
        if (b.key < 0) continue;
        if (c && b.share < 1.0f) { b.share = 1.0f; tellFlames(ship, *c, b, nullptr); }
        endBurning(ship, b);
    }
}
void stopShip(u32 ship, u32 cls, FireShip& f) {
    for (int h = 0; h < fire_team::kMostHoses; ++h) if (f.hoses[h].on || f.effectCount[h]) endHose(f, h);
    if (f.set >= 0) {
        auto& sets = g_fireSets[cls];
        if (sets[static_cast<size_t>(f.set)] == ship) sets[static_cast<size_t>(f.set)] = 0;
        f.set = -1;
    }
}
// fix2010 (23.12, review_b2010 item 4): the state was kept by the ship's address and never let go: a ship that a script removed (or that left
// the map) while it burned got no last tick, its hose effects ran on and g_sections said "on"; a new ship at the same address took over its hoses.
// Now: an entry not seen for forgetAfterS() ends (its effects stop) and is erased with its section notes; an entry of another class is a new ship.
float forgetAfterS() { return std::max(3.0f, 3.0f * fire_team::settings().lookS); }
void forgetSections(u32 ship) {
    std::lock_guard<std::mutex> hold(g_sectionLock);
    g_sections.erase(ship);
}
float g_sweepAt = -1.0f;
void sweepFireShips(u32 ticking, float t) {
    if (g_sweepAt >= 0.0f && t < g_sweepAt) return;
    g_sweepAt = t + 1.0f;
    for (auto it = g_fireShips.begin(); it != g_fireShips.end();) {
        FireShip& f = it->second;
        if (it->first != ticking && f.seenAt >= 0.0f && t - f.seenAt > forgetAfterS()) {
            stopShip(it->first, f.cls, f);
            const ClassPlan* const plan = planOf(f.cls);
            endBurnings(it->first, f, plan ? plan->fire : nullptr);
            forgetSections(it->first);
            it = g_fireShips.erase(it);
        } else ++it;
    }
}
int claimSet(u32 cls, u32 ship, float t) {
    auto& sets = g_fireSets[cls];
    for (int s = 0; s < fire_team::kShipSets; ++s) if (sets[static_cast<size_t>(s)] == ship) return s;
    int holding = 0;                                                       // ships with hoses now, every class (fire_ships)
    for (const auto& [other, o] : g_fireShips) holding += other != ship && o.set >= 0 && t - o.seenAt < 3.0f;
    if (fire_team::tuning().cull && holding >= fire_team::settings().ships) return -1;
    for (int s = 0; s < fire_team::kShipSets; ++s) {
        const u32 owner = sets[static_cast<size_t>(s)];
        const auto it = owner ? g_fireShips.find(owner) : g_fireShips.end();
        if (owner == 0 || it == g_fireShips.end() || it->second.set != s || t - it->second.seenAt > 3.0f) { sets[static_cast<size_t>(s)] = ship; return s; }
    }
    return -1;
}
void startHose(u32 ship, u32 cls, const ClassPlan& plan, FireShip& f, int h, float t) {
    const fire_team::Settings& fs = fire_team::settings();
    const fire_team::ClassTable& c = *plan.fire;
    const fire_team::Hose& hose = f.hoses[h];
    const fire_team::Station& st = c.stations[hose.station];
    P3 line[fire_team::kMostSegments + 1];
    const int n = fire_team::hoseLine(st, hose.lay, line, fire_team::kMostSegments + 1);
    // the two men: the class's places of this set and hose (hidden this tick: a figure is made at the new place on the next one)
    float men[2][16];
    fire_team::menOf(st, line, n, hose.fire, men[0], men[1]);
    const int hoses = fire_team::hosesOf(c, fs);
    for (int m = 0; m < fire_team::kMenPerHose; ++m) {
        const int post = plan.fireFirst + (f.set * hoses + h) * fire_team::kMenPerHose + m;
        if (post < plan.total && post < placeCount(cls))
            std::memcpy(reinterpret_cast<void*>(static_cast<std::uintptr_t>(at<u32>(cls + kPlaces + 4) + kPlaceSize * static_cast<u32>(post))), men[m], 64);
    }
    f.showAt[h] = t + 0.25f;
    g_farHoses += hose.far;
    if (settings().log && g_hoseLines < kHoseLines) {
        ++g_hoseLines;
        int same = 0;
        for (const fire_team::Hose& x : f.hoses) same += x.on && x.key == hose.key;
        x32::glog("deck_crew: hose: VehicleClass %d ship %08X hose %d from hydrant %d (%.1f, %.1f, %.1f), %.1f m from fire %d (%.1f, %.1f, %.1f): run %.1f m, "
                  "stream %.1f m (lob %.1f m), ends %.1f m from it%s, %d on this fire", c.id, ship, h, hose.station, st.x, st.y, st.z, fire_team::flat(fire_team::baseOf(st), hose.fire),
                  hose.key, hose.fire.x, hose.fire.y, hose.fire.z, hose.lay.run, hose.lay.reach, hose.lay.lob, fire_team::dist3(hose.lay.end, hose.fire), hose.far ? " (far)" : "", same);
    }
    // the hose strips, the stream and its splash on the ship's model node
    const u32 node = at<u32>(ship + kModelNode);
    if (!plausible(node)) return;
    fire_team::Strip strips[fire_team::kMostSegments];
    const int s = fire_team::strips(line, n, strips, fire_team::kMostSegments);
    float m[16];
    for (int k = 0; k < s && f.effectCount[h] < fire_team::kMostSegments; ++k) {
        fire_team::effectFrame(strips[k], fire_team::kConeAxis, m);
        if (const u32 e = startOnShip(node, fire_team::kHoseRow, m)) f.effects[h][f.effectCount[h]++] = e, ++g_stripsStarted;
        else return;                                                       // the layer is not installed: the men only
    }
    fire_team::Strip water[fire_team::kMostPieces];
    const int w = fire_team::pieces(line[n - 1], hose.lay.end, hose.lay.lob, water, fire_team::kMostPieces);
    for (int k = 0; k < w && f.effectCount[h] < fire_team::kMostEffects; ++k) {
        fire_team::effectFrame(water[k], fire_team::kConeAxis, m);
        if (const u32 e = startOnShip(node, fire_team::kStreamRow, m)) f.effects[h][f.effectCount[h]++] = e;
    }
    fire_team::effectFrame(fire_team::splashAt(hose.lay.end), fire_team::kConeAxis, m);
    if (f.effectCount[h] < fire_team::kMostEffects)
        if (const u32 e = startOnShip(node, fire_team::kSplashRow, m)) f.effects[h][f.effectCount[h]++] = e;
    ++g_hosesStarted;
}
// the counts of the report line, also when a ship's fire has just gone out (else "hoses now" stays at the last burning ship's number)
void countHoses() {
    int now2 = 0, effects = 0;
    for (const auto& [s, o] : g_fireShips) for (int h = 0; h < fire_team::kMostHoses; ++h) now2 += o.hoses[h].on, effects += o.effectCount[h];
    g_hosesNow = now2; g_hosesMost = std::max(g_hosesMost, now2); g_effectsMost = std::max(g_effectsMost, effects);
}
// every look_s of a ship in the table: its fires, its hoses, their men and effects
void fireTick(u32 ship, float t) {
    const fire_team::Settings& fs = fire_team::settings();
    if (!fs.on) return;
    const u32 cls = at<u32>(ship + kClass);
    const ClassPlan* plan = planOf(cls);
    if (!plan || !plan->fire || plan->fireCount <= 0) return;
    sweepFireShips(ship, t);
    FireShip& f = g_fireShips[ship];
    if (f.cls != cls || (f.seenAt >= 0.0f && t - f.seenAt > forgetAfterS())) {  // fix2010: an entry of an object that was here before (same address)
        if (f.cls) stopShip(ship, f.cls, f), endBurnings(ship, f, f.cls == cls ? plan->fire : nullptr);
        const bool other = f.cls != 0;
        f = FireShip{};
        f.cls = cls;
        if (other) forgetSections(ship);
    }
    if (f.lookAt >= 0.0f && t < f.lookAt) return;
    f.lookAt = t + fs.lookS;
    const float dt = f.seenAt >= 0.0f ? std::clamp(t - f.seenAt, 0.0f, 5.0f) : 0.0f;
    f.seenAt = t;
    ClassPlan& p = g_classes[cls];
    if (p.frame == 0) p.frame = checkFrame(p, cls, ship) ? 1 : -1;
    const fire_team::ClassTable& c = *p.fire;
    fire_team::Fire fires[fire_team::kMostFires];
    const bool gone = !alive(ship) || at<float>(ship + kSinking) > 0.0f || p.frame < 0;
    if (!alive(ship)) endBurnings(ship, f, &c);                            // the wreck burns at the game's size
    if (!alive(ship)) forgetSections(ship);                                // fix2010: a dead ship's fire notes must not light a later ship at its address
    const int burning = !alive(ship) || p.frame < 0 ? 0 : firesOf(ship, c, fires), n = gone ? 0 : burning;   // a sinking ship burns on, without hoses
    if (n == 0) f.fireSince = -1.0f;
    else if (f.fireSince < 0.0f) f.fireSince = t;
    float d2 = 0.0f;
    V3 eye{};
    if (camera(eye)) d2 = distanceSq(placeOf(ship), eye);
    if (n > 0) g_fireRanker.tell(ship, d2, t);
    const bool seen = n > 0 && fire_team::shipGetsHoses(fs, d2, g_fireRanker.rankOf(ship)), on = seen && t - f.fireSince >= fs.delayS;
    const auto tend = [&] { tendFires(ship, f, c, fires, burning, seen, d2 <= 4.0f * fs.cullM * fs.cullM, dt, t); };
    if (!on) { stopShip(ship, cls, f); countHoses(); tend(); return; }
    if (f.set < 0) f.set = claimSet(cls, ship, t);
    if (f.set < 0) { tend(); return; }
    bool plugs[fire_team::kMostStations];
    plugsAlive(ship, c, plugs);
    fire_team::Hose before[fire_team::kMostHoses];
    for (int h = 0; h < fire_team::kMostHoses; ++h) before[h] = f.hoses[h];
    const int hoses = fire_team::hosesOf(c, fs);
    int nearer = 0;                                                        // hoses of the ships nearer the camera (they come first)
    for (const auto& [other, o] : g_fireShips)
        if (other != ship && o.set >= 0 && g_fireRanker.rankOf(other) < g_fireRanker.rankOf(ship)) for (const fire_team::Hose& x : o.hoses) nearer += x.on;
    fire_team::plan(c, fires, n, plugs, fire_team::hosesLeft(hoses, nearer, fs), t, f.hoses);
    for (int h = 0; h < fire_team::kMostHoses; ++h) {
        const bool same = before[h].on && f.hoses[h].on && before[h].station == f.hoses[h].station && before[h].key == f.hoses[h].key;
        if (before[h].on && !same) { const fire_team::Hose keep = f.hoses[h]; endHose(f, h); f.hoses[h] = keep; }
        if (f.hoses[h].on && !same && h < hoses) startHose(ship, cls, p, f, h, t);
        else if (f.hoses[h].on && h >= hoses) endHose(f, h);
    }
    tend();
    if (fs.sprayCut > 0.0f) {                                              // flagged: the damage model changes (not for MP)
        int on2 = 0;
        for (const fire_team::Hose& x : f.hoses) on2 += x.on;
        const float burning = fireSeconds(ship);
        if (on2 > 0 && std::isfinite(burning) && burning > 0.0f)
            ::game::call(::game::exe::fn::ai::BSP_RepairTask_SetFireSeconds, ship + kRepair, {std::max(0.0f, burning - fs.sprayCut * fs.lookS * static_cast<float>(on2))});
    }
    countHoses();
}
bool fireShown(const Group& g, const ClassPlan& plan, int i) {
    if (!plan.fire || i < plan.fireFirst || i >= plan.fireFirst + plan.fireCount || plan.frame <= 0) return false;
    const auto it = g_fireShips.find(g.ship);
    if (it == g_fireShips.end()) return false;
    const fire_team::PostRole r = fire_team::roleOfPost(*plan.fire, fire_team::settings(), i - plan.fireFirst);
    const FireShip& f = it->second;
    return f.set == r.set && r.hose < fire_team::kMostHoses && f.hoses[r.hose].on && now() >= f.showAt[r.hose];
}
void forgetFires() {                                                       // a new mission: the old effects are the old world's, let go of them
    {   // fix2010 (review_b2010 item 2): our last reference may be the last one, so the effect's destructor runs here: under the game's effect lock,
        // as startOnShip / stopOnShip (a restart while ships burn let up to ~200 effects end unlocked, racing the threads that walk the effect lists)
        const ::game::Guard guard(effectsLock());
        for (auto& [ship, f] : g_fireShips) for (Burning& b : f.burning) if (b.flame) letGoOf(b.flame);
        for (auto& [ship, f] : g_fireShips)
            for (int h = 0; h < fire_team::kMostHoses; ++h)
                for (int k = 0; k < f.effectCount[h]; ++k) letGoOf(f.effects[h][k]);
    }
    g_fireShips.clear(); g_fireSets.clear(); g_fireRanker = Ranker{}; g_sweepAt = -1.0f;
    std::lock_guard<std::mutex> hold(g_sectionLock);
    g_sections.clear();
}

float g_costSaidAt = 0.0f;
Cost g_costSaid;                                                           // since the last "crew: cost" line
// The hoses' effects outlived their mission by our user until the first posts tick of the next one noticed the clock going back: the job threads had read them
// by then (25.12, PRCP06 with burning ships > PRCP02). The ships are gone too, so all that is kept by a ship's address goes.
void missionEnds() {
    std::lock_guard<std::recursive_mutex> hold(g_lock);
    g_ticked = false;
    g_rowMissingSaid = 0;
    int effects = 0;
    for (const auto& [ship, f] : g_fireShips) for (int h = 0; h < fire_team::kMostHoses; ++h) effects += f.effectCount[h];
    g_groups.clear(); g_ships.clear(); g_paths.clear(); g_ranker = Ranker{}; g_cap = Cap{};
    forgetFires();
    if (effects) x32::glog("deck_crew: %d effects let go, the mission ends", effects);
}
void worldIsGone() {                                                       // a ship that is taken apart may have noted its section fires once more
    std::lock_guard<std::mutex> hold(g_sectionLock);
    g_sections.clear();
}
const ::game::mission_end::Registered kMissionEnd("deck_crew", &missionEnds, &worldIsGone);

void report(float t) {
    if (g_frames.number != g_cost.frame) {                                 // the next frame
        if (g_cost.frame != 0 && t > 1.0f)
            for (Cost* c : {&g_cost, &g_costSaid}) { ++c->frames; c->sumNs += g_cost.frameNs; c->mostNs = std::max(c->mostNs, g_cost.frameNs); }
        g_cost.frame = g_frames.number; g_cost.frameNs = 0;
    }
    if (t - g_frameAt > 0.5f || t < g_frameAt) g_figures = 0;                // no ship has shown anybody since
    if (settings().trace && (t >= g_costSaidAt || g_costSaidAt - t > 2.0f * kTraceS)) {
        g_costSaidAt = t + kTraceS;
        int ships = 0;
        for (const auto& [ship, s] : g_cap.ships) ships += t - s.at < 1.0f && s.level > 0;
        x32::glog("crew: cost figures=%d ships=%d ms_frame=%.4f ms_most=%.4f", g_figures, ships, g_costSaid.frames ? static_cast<double>(g_costSaid.sumNs) / 1e6 / static_cast<double>(g_costSaid.frames) : 0.0,
                  static_cast<double>(g_costSaid.mostNs) / 1e6);
        g_costSaid = Cost{};
    }
    if (t < g_reportAt || !settings().log) return;
    g_reportAt = t + kReportS;
    int alert = 0;
    for (const auto& [ship, s] : g_ships) alert += s.watch.alert;
    x32::glog("deck_crew: %d ships known (%d at battle stations), %d post figures shown (most in a frame %d), %d paths; wraps %.1f us per call, %llu calls, %.4f ms a frame (most %.4f); "
              "gun crews: %d classes, %d posts; fire teams: %d hoses now (most %d), %d hoses / %d strips started, %d far, most %d effects at once, %d flames of ours",
              static_cast<int>(g_ships.size()), alert, g_figures, g_figuresFrameMost, static_cast<int>(g_paths.size()),
              g_calls ? static_cast<double>(g_ns) / 1000.0 / static_cast<double>(g_calls) : 0.0, static_cast<unsigned long long>(g_calls),
              g_cost.frames ? static_cast<double>(g_cost.sumNs) / 1e6 / static_cast<double>(g_cost.frames) : 0.0, static_cast<double>(g_cost.mostNs) / 1e6,
              g_classesManned, g_crewPosts, g_hosesNow, g_hosesMost, g_hosesStarted, g_stripsStarted, g_farHoses, g_effectsMost, g_flamesStarted);
}

x32::Fn g_postsNext = nullptr, g_pathNext = nullptr, g_trafficNext = nullptr, g_setUpNext = nullptr;
struct Clock {
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    ~Clock() {
        const u64 ns = static_cast<u64>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - start).count());
        g_ns += ns; g_cost.frameNs += ns; ++g_calls;
    }
};
// 0x497B80 thiscall (one stack word, unused), ret 4
void postsTick(x32::Cpu& c) {
    const u32 group = c.ecx, sp = c.esp;
    const u32 ship = plausible(group) ? at<u32>(group + kGroupShip) : 0;
    if (!plausible(ship) || !plausible(at<u32>(ship + kClass))) { g_postsNext(c); return; }
    std::unique_lock<std::recursive_mutex> hold(g_lock);
    g_lastTickWall = std::chrono::steady_clock::now();
    g_ticked = true;
    Saved saved(c);
    int posts = 0;
    bool on;
    float t;
    {
        Clock clock;
        t = now();
        forgetAllIfNewMission(t);
        g_frames.tick(ship, t);
        fireTick(ship, t);                                                 // before the posts: the hoses decide which fire posts show
        on = postsBefore(group, ship, t, posts);
        if (!on) {
            const u32 r = ::game::call(::game::exe::fn::other::BSP_TrafficGroup_FlushPendingVisibility, group);
            c.esp = sp + 8; c.eax = r; c.ecx = saved.ecx; c.edx = saved.edx;
            report(t);
            return;
        }
    }
    saved.restore();
    c.esp = sp;
    hold.unlock();
    g_postsNext(c);
    hold.lock();
    const u32 eax = c.eax, ecx = c.ecx, edx = c.edx, esp = c.esp;
    {
        Clock clock;
        postsAfter(group, ship, t, posts);
        report(t);
    }
    c.eax = eax; c.ecx = ecx; c.edx = edx; c.esp = esp;
}
// 0x4A6830 UnitTraffic_Create thiscall (one stack word: the unit), ret 4: before the game builds the ship's posts from its class,
// the class gets its gun crew posts (once, at mission load). Every register is given back as it came.
void trafficCreate(x32::Cpu& c) {
    const u32 unit = x32::m32(c.esp + 4);
    if (plausible(unit) && plausible(at<u32>(unit + kClass))) {
        std::unique_lock<std::recursive_mutex> hold(g_lock);
        const u32 eax = c.eax, ecx = c.ecx, edx = c.edx, ebx = c.ebx, esi = c.esi, edi = c.edi, ebp = c.ebp, esp = c.esp;
        Clock clock;
        manClass(unit);
        c.eax = eax; c.ecx = ecx; c.edx = edx; c.ebx = ebx; c.esi = esi; c.edi = edi; c.ebp = ebp; c.esp = esp;
    }
    g_trafficNext(c);
}
// 0x822C20 UnitInstance_SEntityInit thiscall, no stack word: the set-up of a ship calls UnitTraffic_Create only when its class has walking paths or
// Idle posts of its own. 63 classes of the hose table have neither (Enterprise, Lexington, Essex, Independence ..): no gun crew, no hose team was
// ever made for them. They get the call here, behind the game's own set-up (their guns exist then); without a new post it does nothing.
void shipSetUp(x32::Cpu& c) {
    const u32 ship = c.ecx;
    g_setUpNext(c);
    if (!plausible(ship) || !plausible(at<u32>(ship + kClass)) || at<std::uint8_t>(ship + kDead) || !isKind(ship, kShipKind)) return;
    const u32 cls = at<u32>(ship + kClass);
    if (recordCount(cls) != 0 || at<u32>(cls + kPathsOfClass + 4) != at<u32>(cls + kPathsOfClass + 8)) return;   // the game has called it
    const u32 game = owners::game<u32>(), traffic = plausible(game) ? at<u32>(game + kUnitTraffic) : 0u;
    if (!plausible(traffic)) return;
    Saved saved(c);
    ::game::call(::game::exe::fn::other::BSP_UnitTraffic_Create, traffic, {ship});
    saved.restore();
    if (settings().log && g_logged < kLogLines && recordCount(cls) > 0) {
        ++g_logged;
        x32::glog("deck_crew: class %08X has no deck posts of its own: %d of ours", cls, recordCount(cls));
    }
}
// 0x480C60 thiscall, no stack word, al = in view
void pathInView(x32::Cpu& c) {
    const u32 path = c.ecx;
    if (!plausible(path) || at<u32>(path) != ::game::exe::var::text::n0kJ) { g_pathNext(c); return; }   // the vtable of UnitPathRuntime
    const u32 ship = at<u32>(path + kPathShip);
    if (!alive(ship) || !plausible(at<u32>(ship + kClass))) { g_pathNext(c); return; }
    std::unique_lock<std::recursive_mutex> hold(g_lock);
    Saved saved(c);
    Walk walk;
    {
        Clock clock;
        const float t = now();
        forgetAllIfNewMission(t);
        Path& p = g_paths[path];
        if (p.ship != ship) p = Path{ship, t};
        const float seconds = std::clamp(t - p.last, 0.0f, 0.5f);
        p.last = t;
        const ClassPlan* plan = planOf(at<u32>(ship + kClass));
        if (!shipOn(ship, t) || (plan && !plan->walks.empty()) || sinkingOf(ship) > 0.0f) walk = Walk::kHide;      // ours walk on checked paths instead
        else {
            ShipState& s = stateOf(ship, t);
            int rank = 0;
            while (rank < s.pathCount && s.paths[rank] != path) ++rank;
            if (rank == s.pathCount && s.pathCount < kMostPaths) s.paths[s.pathCount++] = path;
            walk = walkers(settings(), s.watch.alert, ageOf(s.watch, t), rank);
            if (walk == Walk::kHurry) {
                const float pace = at<float>(path + kPathPace), clock0 = at<float>(path + kPathClock);
                const float more = seconds * (settings().hurryFactor - 1.0f) * (std::isfinite(pace) ? std::clamp(pace, 0.0f, 4.0f) : 1.0f);
                if (std::isfinite(clock0)) put<float>(path + kPathClock, clock0 + more);
            }
        }
        report(t);
    }
    saved.restore();
    hold.unlock();
    if (walk == Walk::kHide) { c.eax &= ~0xFFu; c.esp += 4; return; }   // "not in view": the tick ends the walkers of the path
    g_pathNext(c);
}
}  // namespace
}  // namespace deck_crew

// RepairTask setSectionEffect (ships/repair.cpp): a section fire effect of a ship on (its place on the model node) or off
namespace fire_team {
void noteSection(std::uint32_t ship, std::uint32_t part, const float* place, bool on, std::uint32_t effect) {
    if (!settings().on || part >= 20) return;
    std::lock_guard<std::mutex> hold(deck_crew::g_sectionLock);
    if (!on && deck_crew::g_sections.find(ship) == deck_crew::g_sections.end()) return;
    auto& slots = deck_crew::g_sections[ship];
    slots[part].on = on && place && std::isfinite(place[0]) && std::isfinite(place[1]) && std::isfinite(place[2]);
    slots[part].effect = slots[part].on ? effect : 0u;
    if (slots[part].on) slots[part].at = P3{place[0], place[1], place[2]};
}
}  // namespace fire_team

namespace x32 {
Fn wrap_fn(u32 va, Fn f);
// replace_install() calls it after the last row is in the table (clean\replace.cpp). Twice is harmless: the second call finds its own wrap.
void deck_crew_install() {
    using namespace deck_crew;
    const Settings& s = settings();
    if (ultra::IniInt("crew", "enabled", 1) == 0) { glog("deck_crew: off ([crew] enabled=0): the game's deck traffic as it was"); return; }
    const Fn a = wrap_fn(::game::exe::fn::scene::ShipIdleActors_Tick, &postsTick);
    if (a && a != &postsTick) g_postsNext = a;
    else if (a) { glog("deck_crew: already on"); return; }
    const Fn b = g_postsNext ? wrap_fn(::game::exe::fn::other::BSP_unit_path_in_view_00480c60, &pathInView) : nullptr;
    if (b && b != &pathInView) g_pathNext = b;
    if (!g_postsNext || !g_pathNext) {                                    // both or none: put back what was there
        if (g_postsNext) wrap_fn(::game::exe::fn::scene::ShipIdleActors_Tick, g_postsNext);
        g_postsNext = g_pathNext = nullptr;
        glog("deck_crew: no function at %08X / %08X: the game's deck traffic as it was", ::game::exe::fn::scene::ShipIdleActors_Tick,
             ::game::exe::fn::other::BSP_unit_path_in_view_00480c60);
        return;
    }
    crew_places::plant(s.plant);
    if (s.plant) glog("deck_crew: PLANTED FAULT %d ([crew] plant): a test", s.plant);
    {                                                                     // gun crews, walkers and fire teams make their class posts in the one wrap
        const Fn t = wrap_fn(::game::exe::fn::other::BSP_UnitTraffic_Create, &trafficCreate);
        if (t && t != &trafficCreate) g_trafficNext = t;
        if (!g_trafficNext) glog("deck_crew: gun crews / fire teams: no function at %08X, none", ::game::exe::fn::other::BSP_UnitTraffic_Create);
        const Fn u = g_trafficNext ? wrap_fn(::game::exe::fn::ship::init, &shipSetUp) : nullptr;
        if (u && u != &shipSetUp) g_setUpNext = u;
        if (g_trafficNext && !g_setUpNext) glog("deck_crew: no function at %08X: none for classes without deck posts of their own", ::game::exe::fn::ship::init);
    }
    if (gun_crew::settings().on && g_trafficNext) {
        const gun_crew::Settings& gs = gun_crew::settings();
        glog("deck_crew: gun crews on: at most %d posts per class, %d men per mount in peace, %d loaders per open mount, places of %d classes", gs.most, gs.peaceMen,
             gs.turretLoaders, crew_places::kClassCount);
    }
    if (fire_team::settings().on && g_trafficNext) {
        const fire_team::Settings& fs = fire_team::settings();
        glog("deck_crew: fire teams on: %d classes in the table, hoses per ship as the class (at most %d, %d in all), the %d nearest "
             "burning ships within %.0f m, look %.1f s, team after %.0f s, fallback %d, Effects %d / %d / %d%s", fire_team::kClassCount,
             fs.hosesMost, fs.hosesTotal, fs.ships, fs.cullM, fs.lookS, fs.delayS, fs.fallback ? 1 : 0, fire_team::kHoseRow, fire_team::kStreamRow, fire_team::kSplashRow,
             fs.sprayCut > 0.0f ? "; spray_cut > 0: a sprayed fire burns down faster (damage model changed, not for MP)" : "");
        glog("deck_crew: fire teams: a fire under water is drawn smaller: %s (to %.2f in %.0f s, back in %.0f s), a flame where the game shows none: %s; only the picture",
             fs.shrink ? "on" : "off", fs.shrinkTo, fs.shrinkS, fs.regrowS, fs.flame ? "on" : "off");
    }
    glog("deck_crew: on, deck=%d (0 off, 1 sparse, 2 full), cull %.0f m, alarm at %.0f m, stand down %.0f s, walkers hurry x%.1f for %.0f s, "
         "posts leave within %.0f s, gun crews within %.1f m stay, crews on the %d nearest ships, at most %d men",
         static_cast<int>(s.mode), s.cullM, s.alertM, s.standDownS, s.hurryFactor, s.hurryS, s.leaveS, s.gunPostM, shipsMost(s), s.figuresMost);
}
}  // namespace x32
extern "C" int x64_keep_deck_crew() { return 1; }
