// deck_crew.cpp - [crew] deck: the game's own deck figures in peace and at battle stations (the rules: deck_crew.h). Module "ship_deckcrew".
// Goes ROUND two functions after the rows are in (replace_install, like torpedo_sight.cpp), whatever runs there now:
//   0x497B80 ShipIdleActors_Tick (slot 1 of the posts of a ship): the whole group away when the mode is off, the ship beyond cull_m or not
//            among the nearest ships_*; else the posts whose figure must not be there get the group's "skip" bit (+80h, a vector<bool>:
//            Update 0x494F30 neither makes nor ends the figure of such a post) and their figure is ended the game's way (slot 69 owner 0,
//            0x926D90 remove 2, as Update does out of range). Bits we set are ours alone and are cleared when the post may show again.
//            A figure whose kind is not known yet is made by the game once, its SoldierClass name is read and remembered.
//   0x480C60 the view gate of a walking path (slot 3 of UnitPathRuntime, vtable 0xCE6A08): "not in view" makes the path's tick end its
//            walkers (0x48A5A0); at the alarm the path's clock (+84h) runs hurry_factor fast for hurry_s first (to the door at its end).
// Never a new figure, never a write outside these two objects; every pointer is checked before it is read; any doubt = the game's way.
// Log lines "deck_crew:" (boot/guest64.log): install, kinds seen, alarms, and every 60 game s the figures and the cost of the two wraps.
// Fire teams ([crew] fire_teams, fire_team.h): the class posts of the hose teams come with the gun crews (UnitTraffic_Create, load only),
// the hoses are planned in the posts tick of a burning ship of a class in fire_team_classes.h (fireTick), their effects hang on the ship's
// model node (startOnNode 8687C0, as a gun's steady fire) and are stopped the game's way (867B10, as RepairTask ends a section fire).
#include "../shared/owners.h"
#include "../shared/game.h"
#include "../exe/addresses.h"
#include "../auto/auto_support.h"
#include "../shared/memory.h"
#include "deck_crew.h"
#include "gun_crew.h"
#include "fire_team_classes.h"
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
// fields of the game read here (hex: the disassembly)
constexpr u32 kSide = 0x54, kInWorld = 0x5C, kDead = 0x5D, kRemoved = 0x5E, kKindOf = 0xC4, kPoseFresh = 0xC8, kPlace = 0xFC;   // an entity
constexpr u32 kParts = 0x48, kNextPart = 0x44, kLocal = 0x74, kClass = 0x538, kDummies = 0x6EC;                              // a unit
constexpr u32 kSoldierClass = 0x188, kClassName = 4;                                                                          // a soldier
constexpr u32 kGroupShip = 0x20, kGroupPosts = 0x24, kGroupFigures = 0x74, kGroupFiguresEnd = 0x78, kGroupSkip = 0x80;      // ShipIdleActors
constexpr u32 kPathClock = 0x84, kPathPace = 0x130, kPathShip = 0x14C;                                                        // UnitPathRuntime
constexpr u32 kEnemyReports = 0xDE4;                                                                                          // a side's SightTable
constexpr u32 kCameraPose = 0x1ED4;                                                                                           // the game
constexpr s32 kSoldierKind = 0x3A, kGunKind = 0x20, kIsKindSlot = 23, kSetOwnerSlot = 69, kRemoveCause = 2;
constexpr u32 kGunDestroyed = 0x3B8, kGunUnit = 0x3F0, kGunClass = 0x3F4, kGunBarrels = 0x448, kGunCategory = 0x80, kGunMuzzles = 0x9C;              // a gun, its GunClass
constexpr u32 kPlaces = 0x6EC, kRecords = 0x6FC, kRecordPost = 0x18, kRecordSize = 28, kPlaceSize = 64;                       // a ShipClass
constexpr s32 kShipKind = 6, kSubmarineKind = 8, kTorpedoBoatKind = 14;
constexpr int kMostPosts = gun_crew::kMostPostsInClass, kMostParts = 256, kMostReports = 4096, kMostPaths = 32, kLogLines = 40;
constexpr float kReportS = 60.0f;

template <class T> T at(u32 address) { T v; std::memcpy(&v, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address)), sizeof v); return v; }
template <class T> void put(u32 address, T v) { std::memcpy(reinterpret_cast<void*>(static_cast<std::uintptr_t>(address)), &v, sizeof v); }
bool plausible(u32 address) { return address >= 0x10000u && address < 0xFFFF0000u && (address & 3u) == 0; }
struct V3 { float x, y, z; };
float distanceSq(V3 a, V3 b) { const float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z; return x * x + y * y + z * z; }
bool finite(V3 v) { return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z); }
float now() { return at<float>(::game::exe::var::gameTime); }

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
struct Group {
    u32 ship = 0;
    std::bitset<kMostPosts> mine, nearGun;
    bool gunsScanned = false, crewResolved = false;
    Kind kinds[kMostPosts] = {};
    u32 gunOf[kMostPosts] = {};                                            // gun crew posts: the mount (a gun part of this ship) of the post
    u32 gunUnit[kMostPosts] = {};                                          // and what it said its unit was (+3F0h): a gun gone and its memory reused differs
};
// gun crews: what a class was given (the posts are in the class itself; this is what we know about them)
struct MountPlan { int category = 0, barrels = 1, men = 0, ordinal = 0; V3 local{}; };
struct PostPlan { int mount = 0, k = 0; gun_crew::Role role = gun_crew::Role::kNone; };
struct ClassPlan {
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
std::recursive_mutex g_lock;
std::unordered_map<u32, Group> g_groups;
std::unordered_map<u32, ShipState> g_ships;
std::unordered_map<u32, Path> g_paths;
Ranker g_ranker;
float g_lastNow = -1.0f, g_reportAt = 0.0f;
int g_logged = 0;
u64 g_ns = 0, g_calls = 0;
int g_figures = 0, g_figuresFrameMost = 0;
float g_frameAt = -1.0f;
int g_figuresThisFrame = 0;

void forgetFires();
void forgetAllIfNewMission(float t) {
    if (t >= g_lastNow) { g_lastNow = t; return; }
    g_groups.clear(); g_ships.clear(); g_paths.clear(); g_ranker = Ranker{};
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
    if (length <= 0 || length > 64 || !text || text < 0x10000u) return Kind::kUnknown;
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
const ClassPlan* planOf(u32 cls) {
    const auto it = g_classes.find(cls);
    if (it == g_classes.end() || it->second.total <= it->second.native) return nullptr;
    return recordCount(cls) == it->second.total && placeCount(cls) == it->second.total ? &it->second : nullptr;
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
    const u32 types = callWith(exe::fn::other::BSP_EnumTable_ReadWord, {{&Cpu::ecx, at<u32>(exe::var::data::data_E1867C)}, {&Cpu::ebx, 0u}},
                               {exe::var::text::SoldierTypes});
    const u32 key = callWith(exe::fn::other::BSP_EnumSymbol_ReadWord, {{&Cpu::ecx, types}, {&Cpu::ebx, 0u}}, {text.get()->characters.address});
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
    const u32 place = call(exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, record + 0xC, {addressOf(text.get())});
    if (plausible(place)) put<float>(place, weight);
    text.get()->destroy();
}
bool addPost(u32 cls, gun_crew::Role role, bool japan) {
    using namespace ::game;
    const int n = recordCount(cls);
    if (placeCount(cls) != n) return false;
    {
        OnGameStack<float, kPlaceSize> place;                              // out of sight below the keel until the first ship fills it in
        float* m = place.get();
        for (int i = 0; i < 16; ++i) m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
        m[13] = -500.0f;
        call(exe::fn::other::fn_82CA40, cls + kPlaces, {addressOf(m)});
    }
    if (placeCount(cls) != n + 1) return false;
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
    } else {
        soldierTemplate(record, japan ? "JPMatroz_shiptraffic" : "USMatroz_shiptraffic");
        soldierAnimation(record, "stand_idle_matroz", 0.6f);
        soldierAnimation(record, "stand_idle_matroz_2", 0.4f);
    }
    return true;
}
// UnitTraffic_Create: the first ship of a class at mission load gives the class its gun crew posts and, a class in fire_team_classes.h, the
// posts of its hose teams (kShipSets x hoses x 2 men, below the keel until a hose needs them)
constexpr u32 kClassId = 0x70;                                             // VehicleClass row of a class (damage_model.h kClassIdOffset)
void manClass(u32 ship) {
    const gun_crew::Settings& gs = gun_crew::settings();
    const fire_team::Settings& fs = fire_team::settings();
    const u32 cls = at<u32>(ship + kClass);
    if (!plausible(cls)) return;
    const fire_team::ClassTable* table = fs.on ? fire_team::classOf(at<s32>(cls + kClassId)) : nullptr;
    if (!gs.on && !table) return;
    const auto known = g_classes.find(cls);
    if (known != g_classes.end() && recordCount(cls) == known->second.total && placeCount(cls) == known->second.total) return;   // done (or left)
    ClassPlan& plan = g_classes[cls];
    plan = ClassPlan{};
    plan.native = plan.total = plan.gunEnd = recordCount(cls);
    const float t = now();
    const float wall = g_ticked ? std::chrono::duration<float>(std::chrono::steady_clock::now() - g_lastTickWall).count() : 1e9f;
    if (!gun_crew::atLoad(t, wall, g_ticked, gs)) {
        say("gun crews / fire teams: class first seen while the mission runs, left as it is", ship);
        return;
    }
    if (placeCount(cls) != plan.native || !isKind(ship, kShipKind) || isKind(ship, kSubmarineKind) || isKind(ship, kTorpedoBoatKind)) return;
    plan.japan = at<s32>(ship + kSide) == 1;
    if (gs.on) {
        u32 guns[kMostParts];
        plan.guns = gunsOf(ship, guns, kMostParts);
        if (plan.guns == 0) say("gun crews: no gun on the first ship of its class at set-up, none for the class", ship);
        int men[kMostParts] = {};
        int mounts = 0;
        for (int j = 0; j < plan.guns; ++j) {
            MountPlan m;
            m.category = categoryOf(guns[j]); m.barrels = barrelsOf(guns[j]); m.ordinal = j;
            m.men = gun_crew::menOf(m.category, m.barrels, gs);
            if (m.men <= 0) continue;
            plan.mounts.push_back(m);
            men[mounts++] = m.men;
        }
        gun_crew::trim(men, mounts, std::min(gs.most, kMostPosts - plan.native));
        for (int j = 0; j < mounts; ++j) {
            plan.mounts[static_cast<size_t>(j)].men = men[j];
            for (int k = 0; k < men[j]; ++k) {
                const gun_crew::Role role = gun_crew::roleOf(plan.mounts[static_cast<size_t>(j)].category, plan.mounts[static_cast<size_t>(j)].men, k);
                if (!addPost(cls, role, plan.japan)) { plan.total = std::min(recordCount(cls), placeCount(cls)); j = mounts; break; }
                plan.posts.push_back(PostPlan{j, k, role});
                plan.total = plan.native + static_cast<int>(plan.posts.size());
            }
        }
        if (plan.total > plan.native) {
            ++g_classesManned; g_crewPosts += plan.total - plan.native;
            if (settings().log && g_logged < kLogLines) {
                ++g_logged;
                x32::glog("deck_crew: gun crews: class %08X gets %d posts at %d mounts (%d guns, %d posts of its own)", cls, plan.total - plan.native,
                          mounts, plan.guns, plan.native);
            }
        }
    }
    if (plan.posts.empty()) plan.filled = true;                            // nothing for fillClass to place
    plan.gunEnd = plan.total;
    if (table && recordCount(cls) == plan.total && placeCount(cls) == plan.total) {
        const int want = fire_team::postsOf(*table, fs);
        if (plan.total + want > kMostPosts) {
            say("fire teams: no room for the hose teams of the class (128 posts)", ship);
        } else {
            int made = 0;
            while (made < want && addPost(cls, gun_crew::Role::kSailor, plan.japan)) ++made;
            plan.total = std::min(recordCount(cls), placeCount(cls));
            if (made == want) { plan.fire = table; plan.fireFirst = plan.gunEnd; plan.fireCount = made; }
            if (settings().log && g_logged < kLogLines) {
                ++g_logged;
                x32::glog("deck_crew: fire teams: class %08X (VehicleClass %d, %s) gets %d of %d hose team posts (%d hoses x %d ships x 2 men), %d stations",
                          cls, table->id, table->model, made, want, fire_team::hosesOf(*table, fs), fire_team::kShipSets, table->stationCount);
            }
        }
    }
}

// the matrix the posts are placed by (+74h, rows = model axes in the world) and back
struct Frame { float r[3][3]; V3 t; bool ok = false; };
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
// the first ship of a class that ticks writes the places of the class's crew posts (until then they are skipped, below the keel)
void fillClass(ClassPlan& plan, u32 cls, u32 ship) {
    const Frame f = frameOf(ship);
    if (!f.ok) return;
    u32 guns[kMostParts];
    if (gunsOf(ship, guns, kMostParts) != plan.guns) return;               // a gun already gone: wait for another ship / tick
    float local[kMostParts][3];
    for (int j = 0; j < plan.guns; ++j) if (!toLocal(f, placeOf(guns[j]), local[j])) return;
    for (const MountPlan& m : plan.mounts) if (categoryOf(guns[m.ordinal]) != m.category) return;
    // the axes of the model: up = the one most along the world's y, along = the one the guns spread most along, across = the third
    int up = 1; float best = -1.0f;
    for (int a = 0; a < 3; ++a) {
        const float l = std::sqrt(f.r[a][0] * f.r[a][0] + f.r[a][1] * f.r[a][1] + f.r[a][2] * f.r[a][2]);
        const float y = l > 0.0f ? std::fabs(f.r[a][1]) / l : 0.0f;
        if (y > best) best = y, up = a;
    }
    const int a1 = (up + 1) % 3, a2 = (up + 2) % 3;
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f}, mean[3] = {};
    for (int j = 0; j < plan.guns; ++j) for (int a = 0; a < 3; ++a) { lo[a] = std::min(lo[a], local[j][a]); hi[a] = std::max(hi[a], local[j][a]); mean[a] += local[j][a] / static_cast<float>(plan.guns); }
    const int along = hi[a1] - lo[a1] > hi[a2] - lo[a2] ? a1 : a2, across = along == a1 ? a2 : a1;
    const float upSign = f.r[up][1] < 0.0f ? -1.0f : 1.0f;
    const u32 places = at<u32>(cls + kPlaces + 4);
    int index = 0;
    for (size_t j = 0; j < plan.mounts.size(); ++j) {
        MountPlan& m = plan.mounts[j];
        const float* g = local[m.ordinal];
        m.local = V3{g[0], g[1], g[2]};
        for (int k = 0; k < m.men && plan.native + index < plan.total; ++k, ++index) {
            const gun_crew::Spot s = gun_crew::spotOf(m.category, m.barrels, k, m.men, g[across], g[along], mean[across], mean[along], static_cast<int>(j),
                                                      gun_crew::settings());
            float p[3], fw[3] = {}, u[3] = {}, rt[3];
            p[up] = g[up]; p[across] = s.lat; p[along] = s.len;
            fw[across] = s.faceLat; fw[along] = s.faceLen;
            u[up] = upSign;
            rt[0] = u[1] * fw[2] - u[2] * fw[1]; rt[1] = u[2] * fw[0] - u[0] * fw[2]; rt[2] = u[0] * fw[1] - u[1] * fw[0];   // right = up x forward
            float* mat = reinterpret_cast<float*>(static_cast<std::uintptr_t>(places + kPlaceSize * static_cast<u32>(plan.native + index)));
            const float rows[16] = {rt[0], rt[1], rt[2], 0.0f, u[0], u[1], u[2], 0.0f, fw[0], fw[1], fw[2], 0.0f, p[0], p[1], p[2], 1.0f};
            std::memcpy(mat, rows, sizeof rows);
        }
    }
    plan.filled = true;
    say("gun crews placed", ship);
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
bool crewShown(Group& g, const ClassPlan& plan, int i, bool alert) {
    if (!plan.filled || !g.crewResolved) return false;
    const u32 gun = g.gunOf[i];
    const bool there = gun != 0 && at<u32>(gun + kGunUnit) == g.gunUnit[i] && mountAlive(gun);
    return gun_crew::postShown(gun_crew::settings(), there, alert, plan.posts[static_cast<size_t>(i - plan.native)].k);
}
bool wanted(Group& g, const ClassPlan* plan, int i, const ShipState& s, float age) {
    if (crewPost(plan, i)) return crewShown(g, *plan, i, s.watch.alert);
    if (ourOtherPost(plan, i)) return fireShown(g, *plan, i);
    return postShown(settings(), g.kinds[i], s.watch.alert, age, g.nearGun.test(static_cast<size_t>(i)), i);
}

// before the game's tick: false = the whole group goes away
bool postsBefore(u32 group, u32 ship, float t, int& posts) {
    Group& g = g_groups[group];
    if (g.ship != ship) g = Group{}, g.ship = ship;
    posts = std::min(at<s32>(group + kGroupPosts), kMostPosts);
    if (!shipOn(ship, t)) {                                                   // give back our bits, the flush ends every figure
        for (int i = 0; i < posts; ++i) if (g.mine.test(static_cast<size_t>(i))) skipBit(group, i, nullptr, true, false);
        g.mine.reset();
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
    if (s.watch.alert && !g.gunsScanned) scanGuns(g, ship, std::min(posts, plan ? plan->native : posts));
    const float age = ageOf(s.watch, t);
    for (int i = 0; i < posts; ++i) {
        const bool want = wanted(g, plan, i, s, age);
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
        if (g.kinds[i] == Kind::kUnknown) {
            g.kinds[i] = kindOfFigure(figure);
            if (g.kinds[i] != Kind::kUnknown && g_logged < kLogLines && settings().log && !crewPost(plan, i) && !ourOtherPost(plan, i)) {
                const u32 type = at<u32>(figure + kSoldierClass);
                say("post figure", ship, reinterpret_cast<const char*>(static_cast<std::uintptr_t>(at<u32>(type + kClassName + 4))));
            }
            if (!wanted(g, plan, i, s, age)) {
                bool skipped = false;
                if (skipBit(group, i, &skipped) && !skipped) { endFigure(group, i); skipBit(group, i, nullptr, true, true); g.mine.set(static_cast<size_t>(i)); continue; }
            }
        }
        ++shown;
    }
    if (t != g_frameAt) { g_figuresFrameMost = std::max(g_figuresFrameMost, g_figuresThisFrame); g_figures = g_figuresThisFrame; g_figuresThisFrame = 0; g_frameAt = t; }
    g_figuresThisFrame += shown;
}
// ---- fire teams ([crew] fire_teams, fire_team.h): hoses at the fires of a burning ship of a class in the table
constexpr u32 kModelNode = 0x4A4, kRepair = 0xA20, kSinking = 0x828, kEffectOver = 9;                  // a ship; an effect (+9 isOver)
using fire_team::P3;
struct SectionFire { bool on = false; P3 at{}; };
struct FireShip {
    int set = -1;                                                          // the class's post set this ship holds (-1 none)
    fire_team::Hose hoses[fire_team::kMostHoses];
    u32 effects[fire_team::kMostHoses][fire_team::kMostSegments + 1] = {};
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
int g_hosesNow = 0, g_hosesMost = 0, g_hosesStarted = 0, g_stripsStarted = 0, g_rowMissingSaid = 0;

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
// an effect of row `row` on the ship's model node at the frame m (16 floats, the node's frame = the model's); 0 = none (row not loaded)
u32 startOnShip(u32 node, int row, const float* m) {
    using namespace ::game;
    OnGameStack<u32, 4> kind;
    call(exe::fn::effects::effectById, call(exe::fn::effects::effectKinds, 0), {addressOf(kind.get()), row, 0u});
    const u32 description = *kind.get();
    if (!plausible(description)) {
        if (g_rowMissingSaid++ < 3) x32::glog("deck_crew: fire teams: Effects[%d] is not loaded in this mission (tools/fx/fireteam/fireteam_layer.py)", row);
        return 0;
    }
    OnGameStack<float, 64> place;
    std::memcpy(place.get(), m, 64);
    OnGameStack<u32, 4> made;
    _InterlockedIncrement(reinterpret_cast<volatile WinLong*>(static_cast<std::uintptr_t>(description + 4)));   // the starter takes one user over
    {
        const Guard guard(effectsLock());
        callRegisters(exe::fn::effect::startOnNode, addressOf(made.get()), node, {description, addressOf(place.get()), 1u, 0u, 0u});
    }
    letGoOf(description);                                                  // ours from effectById; the library keeps its own
    return *made.get();                                                    // one user: ours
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
    for (int i = 0; i < plan.native && n < 64; ++i) own[n++] = placeAt(cls, i);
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
                const int spot = fire_team::snap(c, s.at);
                const int key = spot >= 0 ? spot : 100 + static_cast<int>(part);
                bool seen = false;
                for (int i = 0; i < n; ++i) seen |= out[i].key == key;
                if (!seen) out[n++] = fire_team::Fire{spot >= 0 ? c.fires[spot].at : s.at, key};
            }
    }
    if (n == 0 && fire_team::settings().fallback && c.fireCount > 0) {
        const float f = fireSeconds(ship);
        if (std::isfinite(f) && f > 0.0f) out[n++] = fire_team::Fire{c.fires[0].at, 0};
    }
    return n;
}
// the plugs still usable: none within kDeadMountM of a destroyed mount of the ship
void plugsAlive(u32 ship, const fire_team::ClassTable& c, bool* ok) {
    for (int i = 0; i < 64; ++i) ok[i] = true;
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
                for (int i = 0; i < c.stationCount && i < 64; ++i)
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
    const int n = fire_team::hoseLine(st, hose.fire, hose.run, line, fire_team::kMostSegments + 1);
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
    // the hose strips and the spray on the ship's model node
    const u32 node = at<u32>(ship + kModelNode);
    if (!plausible(node)) return;
    fire_team::Strip strips[fire_team::kMostSegments];
    const int s = fire_team::strips(line, n, strips, fire_team::kMostSegments);
    float m[16];
    for (int k = 0; k < s && f.effectCount[h] < fire_team::kMostSegments; ++k) {
        fire_team::effectFrame(strips[k], fs.axis, m);
        if (const u32 e = startOnShip(node, fire_team::kHoseRow, m)) f.effects[h][f.effectCount[h]++] = e, ++g_stripsStarted;
        else return;                                                       // the layer is not installed: the men only
    }
    fire_team::effectFrame(fire_team::sprayOf(line[n - 1], hose.fire), fs.axis, m);
    if (const u32 e = startOnShip(node, fire_team::kSprayRow, m)) f.effects[h][f.effectCount[h]++] = e;
    ++g_hosesStarted;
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
        if (f.cls) stopShip(ship, f.cls, f);
        const bool other = f.cls != 0;
        f = FireShip{};
        f.cls = cls;
        if (other) forgetSections(ship);
    }
    if (f.lookAt >= 0.0f && t < f.lookAt) return;
    f.lookAt = t + fs.lookS;
    f.seenAt = t;
    ClassPlan& p = g_classes[cls];
    if (p.frame == 0) p.frame = checkFrame(p, cls, ship) ? 1 : -1;
    const fire_team::ClassTable& c = *p.fire;
    fire_team::Fire fires[fire_team::kMostFires];
    const bool gone = !alive(ship) || at<float>(ship + kSinking) > 0.0f || p.frame < 0;
    if (!alive(ship)) forgetSections(ship);                                // fix2010: a dead ship's fire notes must not light a later ship at its address
    const int n = gone ? 0 : firesOf(ship, c, fires);
    if (n == 0) f.fireSince = -1.0f;
    else if (f.fireSince < 0.0f) f.fireSince = t;
    float d2 = 0.0f;
    V3 eye{};
    if (camera(eye)) d2 = distanceSq(placeOf(ship), eye);
    if (n > 0) g_fireRanker.tell(ship, d2, t);
    const bool on = n > 0 && fire_team::shipGetsHoses(fs, d2, g_fireRanker.rankOf(ship)) && t - f.fireSince >= fs.delayS;
    if (!on) { stopShip(ship, cls, f); return; }
    if (f.set < 0) f.set = claimSet(cls, ship, t);
    if (f.set < 0) return;
    bool plugs[64];
    plugsAlive(ship, c, plugs);
    fire_team::Hose before[fire_team::kMostHoses];
    for (int h = 0; h < fire_team::kMostHoses; ++h) before[h] = f.hoses[h];
    const int hoses = fire_team::hosesOf(c, fs);
    fire_team::plan(c, fires, n, plugs, hoses, t, f.hoses);
    for (int h = 0; h < fire_team::kMostHoses; ++h) {
        const bool same = before[h].on && f.hoses[h].on && before[h].station == f.hoses[h].station && before[h].key == f.hoses[h].key;
        if (before[h].on && !same) { const fire_team::Hose keep = f.hoses[h]; endHose(f, h); f.hoses[h] = keep; }
        if (f.hoses[h].on && !same && h < hoses) startHose(ship, cls, p, f, h, t);
        else if (f.hoses[h].on && h >= hoses) endHose(f, h);
    }
    if (fs.sprayCut > 0.0f) {                                              // flagged: the damage model changes (not for MP)
        int on2 = 0;
        for (const fire_team::Hose& x : f.hoses) on2 += x.on;
        const float burning = fireSeconds(ship);
        if (on2 > 0 && std::isfinite(burning) && burning > 0.0f)
            ::game::call(::game::exe::fn::ai::BSP_RepairTask_SetFireSeconds, ship + kRepair, {std::max(0.0f, burning - fs.sprayCut * fs.lookS * static_cast<float>(on2))});
    }
    int now2 = 0;
    for (const auto& [s, o] : g_fireShips) for (const fire_team::Hose& x : o.hoses) now2 += x.on;
    g_hosesNow = now2; g_hosesMost = std::max(g_hosesMost, now2);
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
        for (auto& [ship, f] : g_fireShips)
            for (int h = 0; h < fire_team::kMostHoses; ++h)
                for (int k = 0; k < f.effectCount[h]; ++k) letGoOf(f.effects[h][k]);
    }
    g_fireShips.clear(); g_fireSets.clear(); g_fireRanker = Ranker{}; g_sweepAt = -1.0f;
    std::lock_guard<std::mutex> hold(g_sectionLock);
    g_sections.clear();
}

void report(float t) {
    if (t < g_reportAt || !settings().log) return;
    g_reportAt = t + kReportS;
    int alert = 0;
    for (const auto& [ship, s] : g_ships) alert += s.watch.alert;
    x32::glog("deck_crew: %d ships known (%d at battle stations), %d post figures shown (most in a frame %d), %d paths; wraps %.1f us per call, %llu calls; "
              "gun crews: %d classes, %d posts; fire teams: %d hoses now (most %d), %d hoses / %d strips started",
              static_cast<int>(g_ships.size()), alert, g_figures, g_figuresFrameMost, static_cast<int>(g_paths.size()),
              g_calls ? static_cast<double>(g_ns) / 1000.0 / static_cast<double>(g_calls) : 0.0, static_cast<unsigned long long>(g_calls),
              g_classesManned, g_crewPosts, g_hosesNow, g_hosesMost, g_hosesStarted, g_stripsStarted);
}

x32::Fn g_postsNext = nullptr, g_pathNext = nullptr, g_trafficNext = nullptr;
struct Clock {
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    ~Clock() { g_ns += static_cast<u64>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - start).count()); ++g_calls; }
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
        if (!shipOn(ship, t)) walk = Walk::kHide;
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
void noteSection(std::uint32_t ship, std::uint32_t part, const float* place, bool on) {
    if (!settings().on || part >= 20) return;
    std::lock_guard<std::mutex> hold(deck_crew::g_sectionLock);
    auto& slots = deck_crew::g_sections[ship];
    slots[part].on = on && place && std::isfinite(place[0]) && std::isfinite(place[1]) && std::isfinite(place[2]);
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
    if (gun_crew::settings().on || fire_team::settings().on) {            // both make their class posts in the one wrap
        const Fn t = wrap_fn(::game::exe::fn::other::BSP_UnitTraffic_Create, &trafficCreate);
        if (t && t != &trafficCreate) g_trafficNext = t;
        if (!g_trafficNext) glog("deck_crew: gun crews / fire teams: no function at %08X, none", ::game::exe::fn::other::BSP_UnitTraffic_Create);
    }
    if (gun_crew::settings().on && g_trafficNext) {
        const gun_crew::Settings& gs = gun_crew::settings();
        glog("deck_crew: gun crews on: at most %d posts per class, %d men per mount in peace, %d loaders per open mount, "
             "AA %.1f m / Bofors %.1f m / turret %.1f m from the mount", gs.most, gs.peaceMen, gs.turretLoaders, gs.aaRadius,
             gs.boforsRadius, gs.turretRadius);
    }
    if (fire_team::settings().on && g_trafficNext) {
        const fire_team::Settings& fs = fire_team::settings();
        glog("deck_crew: fire teams on: %d classes in the table (Fletcher family first), hoses per ship as the class (at most %d), the %d nearest "
             "burning ships within %.0f m, look %.1f s, team after %.0f s, fallback %d, axis %d, Effects %d / %d%s", fire_team::kClassCount,
             fs.hosesMost, fs.ships, fs.cullM, fs.lookS, fs.delayS, fs.fallback ? 1 : 0, fs.axis, fire_team::kHoseRow, fire_team::kSprayRow,
             fs.sprayCut > 0.0f ? "; spray_cut > 0: a sprayed fire burns down faster (damage model changed, not for MP)" : "");
    }
    glog("deck_crew: on, deck=%d (0 off, 1 sparse, 2 full), cull %.0f m, alarm at %.0f m, stand down %.0f s, walkers hurry x%.1f for %.0f s, "
         "posts leave within %.0f s, gun crews within %.1f m stay, crews on the %d nearest ships",
         static_cast<int>(s.mode), s.cullM, s.alertM, s.standDownS, s.hurryFactor, s.hurryS, s.leaveS, s.gunPostM, shipsMost(s));
}
}  // namespace x32
extern "C" int x64_keep_deck_crew() { return 1; }
