// cases_gunnery.cpp - the trails of a plane (own/planes/plane_trails.cpp), the gunnery of a unit (own/ai/gunnery_*.cpp), the orders of a gun crew
// (own/weapons/crews/crew_orders.cpp), the picture of a bomb (own/weapons/shots/bomb_picture.h) and things without health against the frozen translation
// modules: own/planes/plane_trails.cpp own/ai/gunnery_step.cpp own/ai/gunnery_rules.cpp own/weapons/crews/crew_orders.cpp own/units/without_health.cpp tests/core_twin/gunnery_bomb_row.cpp
// lifted: 7C4DD0 4142E0 413920 414DB0 4134F0 864FE0 865284 8657A3 863990 862820 862110 42EE00 42EDD0 427EB0 42B2F0 6DF170 72BD30 8FF200 521EA0 43F7D0 6E1060 6E0CD0
#include "../effects_twin/twin.h"
#include "own/exe/addresses.h"
#include "own/weapons/aa/aa_settings.h"
#include "own/weapons/crews/state/target.h"
#include <cmath>
#include <limits>
using namespace twin;
#define DIRECT(VA) extern "C" void k3_00##VA(x32::Cpu& c) { x32::call(c, 0x##VA##u); }   // our C++ calls our C++ directly there: the twin answers it as it answers the exe
DIRECT(4142E0) DIRECT(414DB0) DIRECT(4842C0) DIRECT(866E60) DIRECT(867B10) DIRECT(868420)
DIRECT(42B2F0) DIRECT(432650) DIRECT(5459E0) DIRECT(63BCD0) DIRECT(727F10) DIRECT(728000) DIRECT(729B90) DIRECT(729BC0) DIRECT(7B8AD0) DIRECT(8053C0) DIRECT(852820)
DIRECT(862440) DIRECT(8624C0) DIRECT(862C30) DIRECT(862CD0) DIRECT(8633D0) DIRECT(863BF0) DIRECT(864CA0) DIRECT(864D90) DIRECT(53D9C0) DIRECT(72D5B0) DIRECT(85DC80) DIRECT(8FDBE0)
// our own rules ([aa] spread, [ddshore], [assault]) are off here: the exe does not have them (tests/limits/gunnery_candidates_test.cpp, tests/dd_shore)
namespace ultra { int IniInt(const char*, const char*, int) { return 0; } float IniFloat(const char*, const char*, float value) { return value; } }
static const aafire::Settings& noSpread() { static const aafire::Settings s = [] { aafire::Settings v; v.spread = false; return v; }(); return s; }
constexpr u32 kDirectorOrder = 0x10;                                        // the test keeps the target of the newest attack order in the director
constexpr u32 kCrewTarget = 0x38;                                            // and that of a crew where the exe has it
namespace weapons { OrderTarget& crewTargetOf(const void* crew) { return *reinterpret_cast<OrderTarget*>(static_cast<char*>(const_cast<void*>(crew)) + kCrewTarget); } }
namespace weapons::director {
const OrderTarget& newestAttackTarget(const void* director) { return *reinterpret_cast<const OrderTarget*>(static_cast<const char*>(director) + kDirectorOrder); }
}

// ---- counted objects: ours counts on the spot, the exe through these two imports
static void usersAreCounted() {
    m32(0xCE221C) = madeUp({"InterlockedIncrement", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = ++m32(argument(c, 0)); }, Pops::All, false});
    m32(0xCE2220) = madeUp({"InterlockedDecrement", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = --m32(argument(c, 0)); }, Pops::All, false});
}
static void counted(u32 at, u32 vtable) { m32(at) = vtable; m32(at + 4) = 1 + number(3); }
static float nan() { return std::numeric_limits<float>::quiet_NaN(); }
// a pose of an object: turned by three angles
static void pose(u32 at, float turn, float x, float y, float z) {
    const float a = real(-turn, turn), b = real(-turn, turn) * 0.3f, ca = std::cos(a), sa = std::sin(a), cb = std::cos(b), sb = std::sin(b);
    const float rows[16] = {ca, 0, -sa, 0, sa * sb, cb, ca * sb, 0, sa * cb, -sb, ca * cb, 0, x, y, z, 1};
    for (u32 i = 0; i < 16; ++i) mf(at + 4 * i) = rows[i];
}

// ---- the trails of a plane
// kUsual: what a flight has. kOdd: things that happen during the call or are broken: another effect in the trail, a pose that is stale again, a list that is wrong
enum class Flight { kUsual, kOdd };
static void listIsStill() {
    constexpr const char* step = "nothing in this call changes the list of the tip trails: its start and end were compared a moment ago";
    for (u32 label : {0x7C5216u, 0x7C5683u, 0x7C5833u}) unreached(label, step);
    constexpr const char* again = "the walk has just asked the same of the same place in the list";
    for (u32 label : {0x7C5301u, 0x7C53C1u, 0x7C5439u, 0x7C545Eu, 0x7C546Eu, 0x7C54F4u, 0x7C55B5u, 0x7C55CCu, 0x7C563Au, 0x7C56C6u, 0x7C577Au, 0x7C5794u, 0x7C57FCu, 0x7C5929u, 0x7C5968u,
        0x7C5981u}) unreached(label, again);
    constexpr const char* own = "the list is a part of the plane: its address is never null and always the list's own";
    for (u32 label : {0x7C5224u, 0x7C522Cu, 0x7C5246u, 0x7C5692u, 0x7C5842u}) unreached(label, own);
    constexpr const char* before = "the walk before this one has complained about the same list already";
    for (u32 label : {0x7C5820u, 0x7C5857u}) unreached(label, before);
}
static void planeTrails(Flight flight) {
    const bool isOdd = flight == Flight::kOdd;
    listIsStill();
    constexpr u32 kTrailBytes = 16, kLineOf = 0x20;                         // the test keeps the line of an effect behind the effect's own fields
    usersAreCounted(); through(0x4142E0); through(0x413920); through(0x414DB0); through(0x4134F0);
    const u32 vEffect = table({madeUp({"delete the effect", "i x"})}), vKind = table({madeUp({"delete the kind", "i x"})}), no = madeUp({"a slot not to be called", "x x"});
    const u32 vLine = table({madeUp({"delete the line", "i x"}), no, no, no, no,
        madeUp({"setOpacity", "i x f", 1, Gives::Nothing, [](Cpu& c, Answer&) { mf(m32(c.ecx + 0x1C) + 0x19C) = argumentFloat(c, 0); }})});
    const float seconds = chance(0.1f) ? 0.0f : chance(0.8f) ? real(0.005f, 0.1f) : real(0, 1);
    const auto newEffect = [=](float share) {
        const u32 effect = arena(0x24); counted(effect, vEffect); m8(effect + 9) = chance();
        if (chance(0.85f)) {
            const u32 line = arena(0x20), node = arena(0x1A0); counted(line, vLine); if (chance(0.3f)) m32(line + 4) = 0; m32(line + 0x1C) = node; mf(node + 0x19C) = share; floats(node + 0x19C, 1); m32(effect + kLineOf) = line;
        }
        return effect;
    };
    const auto share = [=] { return oneOf<float>({0.0f, 0.5f, 1.0f, seconds, 0.5f - seconds, 0.5f + seconds, real(0, 0.5f), real(0, 0.5f), real(0, 1), real(0.4f, 0.6f), real(-0.1f, 0), nan()}); };
    const u32 plane = arena(0xB20), cls = arena(0x5A8), game = arena(0x19F0), root = arena(4);
    m32(0xE188A8) = game; m32(game + 0x19EC) = root; m32(plane + 0x538) = cls;
    // where it is: around the lowest height of the contrails and the band above it
    const float lowest = 598.0f, band = chance(0.9f) ? 300.0f : real(1, 1000);
    mf(0xE0B044) = lowest; mf(0xE0B048) = band;
    const float height = chance(0.1f) ? lowest : chance(0.05f) ? nan() : chance(0.6f) ? real(lowest, lowest + band) : chance() ? real(0, lowest) : real(lowest + band, 6000);
    pose(plane + 0x74, 3, real(-5000, 5000), height, real(-5000, 5000)); pose(plane + 0xCC, 3, real(-5000, 5000), height, real(-5000, 5000));
    m8(plane + 0xC8) = chance(); m8(plane + 0x10C) = 1;
    if (chance(0.4f)) {                                                     // on a carrier (or on a part of one), in its place of the world
        const u32 parent = arena(0x110); m32(plane + 0x3C) = parent; pose(parent + 0x74, 0, real(-3000, 3000), 0, real(-3000, 3000)); m8(parent + 0xC8) = chance();
    }
    // how it flies
    m8(plane + 0x5D) = chance(0.1f); m8(plane + 0x61) = chance(0.25f); m8(plane + 0x96A) = chance();
    mf(plane + 0xB1C) = chance(0.1f) ? 55.555557f : chance(0.05f) ? nan() : chance(0.7f) ? real(56, 220) : real(0, 60);
    mf(plane + 0x9E8) = chance(0.1f) ? oneOf<float>({0.9f, -0.9f, 0.0f, nan()}) : chance(0.7f) ? (chance() ? real(0.9f, 1) : real(-1, -0.9f)) : real(-1, 1);
    // its trails
    const u32 contrails = plane + 0xA5C, tips = arena(kTrailBytes * 6), tipList = plane + 0xA4C, kinds = arena(kTrailBytes * 6);
    const auto newTrail = [=](u32 at, bool lit) {
        if (lit) m32(at) = newEffect(share());
        mf(at + 4) = real(-12, 12); mf(at + 8) = real(-1, 3); mf(at + 12) = real(-6, 6);
    };
    m32(cls + 0x5A0) = chance(0.25f) ? 0 : chance(0.05f) ? 0xFFFFFFFF : 1 + number(4);
    for (u32 i = 0; i < 4; ++i) newTrail(contrails + kTrailBytes * i, chance());
    const u32 kind = arena(8); counted(kind, vKind); m32(cls + 0x5A4) = chance(0.9f) ? kind : 0;
    const u32 count = chance(0.6f) ? 2 : number(5);
    for (u32 i = 0; i < 6; ++i) { newTrail(tips + kTrailBytes * i, chance(0.6f)); const u32 own = arena(8); counted(own, vKind); m32(kinds + kTrailBytes * i) = chance(0.9f) ? own : 0; }
    m32(tipList + 4) = tips; m32(tipList + 8) = tips + kTrailBytes * count; m32(tipList + 12) = tips + kTrailBytes * 6;
    m32(cls + 0x564) = kinds; m32(cls + 0x568) = kinds + kTrailBytes * (chance(0.9f) ? count : number(count + 1)); m32(cls + 0x56C) = kinds + kTrailBytes * 6;
    // a broken list: it ends before it starts, or within an item. The complaint ends the game; here it puts the end right, so that both sides come to an end
    const u32 broken = isOdd && chance(0.3f) ? 1 + number(2) : 0;
    if (broken == 1) m32(tipList + 8) = tips - kTrailBytes; if (broken == 2) m32(tipList + 8) = tips + kTrailBytes + 8;
    callee(0xBF6713, {"invalidParameter", "x x", 0, Gives::Nothing, [=](Cpu&, Answer&) { if (broken) m32(tipList + 8) = tips + kTrailBytes * 3; }});
    // the effects of the game
    const u32 made[8] = {newEffect(1), newEffect(1), newEffect(1), newEffect(1), newEffect(1), newEffect(1), newEffect(1), newEffect(1)}, turn = arena(4);
    for (u32 e : made) m32(e + 4) = 1;
    const u32 late = newEffect(1), how = isOdd ? number(5) : 5; m32(late + 4) = 1;
    callee(0x868420, {"startAtMatrix", "o4 i i q64 i i", 4, Gives::Eax, [=](Cpu& c, Answer& a) {
        const u32 fresh = how == 0 ? 0 : made[m32(turn)++ & 7]; m32(c.ecx) = fresh; a.eax = c.ecx;
        if (const u32 lent = argument(c, 0)) --m32(lent + 4);                // the kind came with a count of its own
        if (how == 1) for (u32 at : {contrails, tips}) if (!m32(at)) m32(at) = late;     // the trail has got another effect meanwhile
        if (how == 3) { m8(plane + 0xC8) = 0; mf(plane + 0xA8) -= 400; }     // the plane has moved on, and down
        if (how == 2) m32(fresh + 4) = 0;                                    // an effect that nobody holds but the trail: the call's own count is not there
    }});
    callee(0x866E60, {"childOfKind", "i x o4 i", 2, Gives::Eax, [](Cpu& c, Answer& a) {
        const u32 line = m32(c.ecx + kLineOf); m32(argument(c, 0)) = line; a.eax = argument(c, 0); if (line) ++m32(line + 4);
    }});
    const bool vanishes = isOdd && chance(0.3f);                                    // the trail lets go of its effect while its parts stop
    callee(0x867B10, {"stopAllParts", "i x", 0, Gives::Nothing, [=](Cpu& c, Answer&) {
        if (vanishes) for (u32 list : {contrails, tips}) for (u32 i = 0; i < 4; ++i) if (m32(list + kTrailBytes * i) == c.ecx) m32(list + kTrailBytes * i) = 0;
    }});
    callee(0x4842C0, {"setWorldPoint", "i x q12", 1});
    both({0x7C4DD0, "stepTrails", 1, Pops::All, Gives::Nothing}, plane, 0, {bits(seconds)});
}
TWIN(trailsOfAFlight) { planeTrails(Flight::kUsual); }
TWIN(trailsAtOddMoments) { planeTrails(Flight::kOdd); }

// ---- a fleet: units of real kinds with guns, seen by a unit. What the made-up functions answer stands behind the fields of a unit
constexpr u32 kCategories = 12, kKinds = 97;
constexpr u32 kTruePlace = 0x6B0, kDirector = 0x6D0, kWholeUnit = 0x6D4, kParts = 0x6D8, kIsHidden = 0x700, kIsSpared = 0x701, kIsLeader = 0x702, kIsShallow = 0x703, kNumber = 0x704, kSuits = 0x710;
constexpr u32 kGunTakes = 0x100, kIsLauncher = 0x200, kLeastAir = 0x204;
static bool isKind(u32 classId, u32 kind) {
    if (kind == 5 || kind == classId) return true;
    if (kind == 6) return classId >= 6 && classId <= 14;
    return kind == 15 && classId >= 15 && classId <= 23;
}
static u32 answersKind() { return madeUp({"isKind", "i x i", 1, Gives::Al, [](Cpu& c, Answer& a) { a.eax = isKind(m32(c.ecx + 0xC4), argument(c, 0)) ? 1 : 0; }}); }
static u32 slots(std::initializer_list<std::pair<u32, u32>> known) {        // a class table of 81 functions
    const u32 at = arena(4 * 81), no = madeUp({"a slot not to be called", "x x"});
    for (u32 i = 0; i < 81; ++i) m32(at + 4 * i) = no;
    for (const auto& [slot, function] : known) m32(at + 4 * slot) = function;
    return at;
}
static u32 unitTable() {
    return slots({{23, answersKind()},
        {63, madeUp({"its parts", "i x p16", 1, Gives::Nothing, [](Cpu& c, Answer&) {
            const u32 list = argument(c, 0), own = c.ecx + kParts;
            for (u32 i = 0; i < m32(own); ++i) { m32(m32(list + 8)) = m32(own + 4 + 4 * i); m32(list + 8) += 4; }
            if (m32(own) == 7) m32(list + 8) = m32(list + 4) - 4;            // broken: it ends before it starts
        }})},
        {69, madeUp({"its director", "i x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = m32(c.ecx + kDirector); }})},
        {80, madeUp({"the whole unit", "i x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = m32(c.ecx + kWholeUnit); }})}});
}
static u32 newUnit(u32 vtable, u32 classId, u32 id) {
    const u32 unit = arena(0x720); m32(unit) = vtable; m32(unit + 0xC4) = classId; m32(unit + kNumber) = id;
    const float step = chance(0.6f) ? 500.0f : 1.0f;                         // often the same distance
    for (u32 at : {0xFCu, kTruePlace}) { mf(unit + at) = std::floor(real(-6, 6)) * step; mf(unit + at + 4) = isKind(classId, 15) && chance() ? 300.0f : 0.0f; mf(unit + at + 8) = std::floor(real(-6, 6)) * step; }
    m8(unit + 0xC8) = chance(); m8(unit + 0x5C) = 1; m32(unit + 0x54) = number(3);
    m8(unit + kIsHidden) = chance(0.15f); m8(unit + kIsSpared) = chance(0.1f); m8(unit + kIsLeader) = chance(0.4f); m8(unit + kIsShallow) = chance();
    for (u32 i = 0; i < kCategories; ++i) m8(unit + kSuits + i) = chance(0.8f);
    return unit;
}
static void posesAreRefreshed() {
    callee(0x414DB0, {"refreshWorld", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) { for (u32 i = 0; i < 3; ++i) m32(c.ecx + 0xFC + 4 * i) = m32(c.ecx + kTruePlace + 4 * i); m8(c.ecx + 0xC8) = 1; }});
}
static u32 someKind() { return oneOf<u32>({7, 8, 10, 13, 14, 15, 16, 17, 18, 24, 27, 69}); }
static void ranksOfKinds() { for (u32 i = 0; i < kCategories * kKinds; ++i) m32(0xE19BF8 + 4 * i) = chance(0.8f) ? 1 + number(3) : 0; }

// ---- 862820: may a category fire at this kind of target
TWIN(mayFireAtKind) {
    const u32 ai = arena(0xCC + kCategories * kKinds), target = newUnit(unitTable(), someKind(), 0);
    ranksOfKinds(); for (u32 i = 0; i < kCategories * kKinds; ++i) m8(ai + 0xCC + i) = chance(0.9f);
    m8(target + 0x5C) = chance(0.95f); for (u32 at : {0x5Du, 0x5Eu, 0x60u}) m8(target + at) = chance(0.05f);
    callee(0x852820, {"isAtTorpedoDepth", "i x", 0, Gives::Al, [](Cpu& c, Answer& a) { a.eax = m8(c.ecx + kIsShallow); }});
    both({0x862820, "mayFireAtKind", 2, Pops::All, Gives::Al}, ai, 0, {number(kCategories), target});
}

// ---- 863990: is a target in reach of a category
static void rulesOfReach() {
    through(0x42B2F0); posesAreRefreshed();
    callee(0x8633D0, {"accepts the target", "i x i i", 2, Gives::Al, [](Cpu& c, Answer& a) { a.eax = m8(argument(c, 1) + kSuits + argument(c, 0)); }});
    callee(0x7B8AD0, {"isLeader", "i x", 0, Gives::Al, [](Cpu& c, Answer& a) { a.eax = m8(c.ecx + kIsLeader); }});
}
TWIN(isInReach) {
    const u32 vtable = unitTable(), ai = arena(0x54), unit = newUnit(vtable, 7, 0), target = chance(0.05f) ? unit : newUnit(vtable, someKind(), 1), distance = arena(4);
    rulesOfReach(); mf(distance) = 7.0f;
    m32(ai + 0x50) = chance(0.95f) ? unit : 0;
    if (chance(0.1f)) m32(unit) = slots({{23, madeUp({"isKind", "i x i", 1, Gives::Al, [](Cpu&, Answer& a) { a.eax = 0; }})}});     // no vehicle
    float gap = 0; for (u32 i = 0; i < 3; ++i) gap += std::pow(mf(unit + 0xFC + 4 * i) - mf(target + 0xFC + 4 * i), 2.0f);
    const u32 category = number(kCategories);
    for (u32 i = 0; i < kCategories; ++i) mf(unit + 0x430 + 4 * i) = chance(0.1f) ? std::sqrt(gap) : chance(0.05f) ? nan() : real(0, 9000);
    if (chance(0.05f)) mf(target + 0xFC) = nan();
    floats(distance, 1);
    both({0x863990, "isInReach", 3, Pops::All, Gives::Al}, ai, 0, {category, target, distance});
}

// ---- 864FE0: the step of the gunnery
struct Records {                                                             // the tree of the target records, as the library builds it
    u32 map, head;
    static u32& word(u32 node, u32 at) { return m32(node + at); }
    u32& child(u32 above, u32 node) const { return above == head ? word(head, 4) : word(above, 0) == node ? word(above, 0) : word(above, 8); }
    void put(u32 node, u32 key) const {
        for (u32 at : {0u, 4u, 8u}) word(node, at) = head;
        m32(node + 0xC) = key; u32 above = head, at = word(head, 4); bool left = true;
        while (at != head) { above = at; left = key < m32(at + 0xC); at = word(at, left ? 0 : 8); }
        word(node, 4) = above; if (above == head) word(head, 4) = node; else word(above, left ? 0 : 8) = node;
        ++m32(map + 8); ends();
    }
    void replace(u32 node, u32 by) const { child(word(node, 4), node) = by; if (by != head) word(by, 4) = word(node, 4); }
    void erase(u32 node) const {
        if (word(node, 0) == head) replace(node, word(node, 8));
        else if (word(node, 8) == head) replace(node, word(node, 0));
        else {
            u32 next = word(node, 8); while (word(next, 0) != head) next = word(next, 0);
            if (word(next, 4) != node) { replace(next, word(next, 8)); word(next, 8) = word(node, 8); word(word(next, 8), 4) = next; }
            replace(node, next); word(next, 0) = word(node, 0); word(word(next, 0), 4) = next;
        }
        --m32(map + 8); ends();
    }
    void ends() const { for (u32 side : {0u, 8u}) { u32 at = word(head, 4), last = head; while (at != head) { last = at; at = word(at, side); } word(head, side) = last; } }
};
static void gunneryListsAreWhole() {
    for (u32 label : {0x8650A1u, 0x8650A6u, 0x8650B7u, 0x865558u, 0x86555Du, 0x865570u, 0x8656B9u, 0x8656BEu, 0x8656D1u})
        unreached(label, "the list is a part of the gunnery: its address is never null and always the list's own");
    for (u32 label : {0x8650C1u, 0x8650DAu, 0x8650FFu, 0x86557Au, 0x8655F9u, 0x8656DBu, 0x865763u}) unreached(label, "the walk has just compared this place with the end of the list");
    for (u32 label : {0x865647u, 0x427EC1u}) unreached(label, "the question whether the target is in reach has just refreshed the pose of the unit");
    for (u32 label : {0x86211Du, 0x86212Cu}) unreached(label, "the walk over the records steps only from a record that it has just looked at");
    unreached(0x42EDEC, "the start of the walk has complained about the same list already");
    unreached(0x865871, "the gun has just accepted this target: it is never null");
}
static void gunneryStep(u32 mostSeen) {
    gunneryListsAreWhole();
    ::aafire::hooks().settings = noSpread;
    for (u32 va : {0x865284u, 0x8657A3u, 0x863990u, 0x862110u, 0x42EE00u, 0x42EDD0u, 0x427EB0u}) through(va);
    rulesOfReach(); ranksOfKinds();
    const u32 vtable = unitTable(), ai = arena(0xCC + kCategories * kKinds), unit = newUnit(vtable, 7, 0), settings = arena(0x8C);
    // the units around: seen, some of them with parts of their own
    const u32 seen = number(mostSeen + 1), all = seen + 4; std::vector<u32> units;
    for (u32 i = 0; i < all; ++i) units.push_back(newUnit(vtable, someKind(), i));
    for (u32 u : units) {
        const u32 own = u + kParts, count = chance(0.05f) ? 0 : chance(0.6f) ? 1 : 1 + number(3); m32(own) = count; m32(own + 4) = u;
        for (u32 i = 1; i < count; ++i) m32(own + 4 + 4 * i) = units[number(all)];
    }
    const auto one = [&] { return units[number(all)]; };
    const u32 known = arena(0xDEC); u32 last = known + 0xDE8;
    for (u32 i = 0; i < seen; ++i) { const u32 node = arena(12), sighting = arena(8); m32(last) = node; last = node + 4; m32(node + 8) = sighting; m32(sighting + 4) = units[i]; }
    callee(0x8053C0, {"knowledgeOf", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = known; }});
    callee(0x864D90, {"sees", "i x i", 1, Gives::Al, [](Cpu& c, Answer& a) { a.eax = !m8(argument(c, 0) + kIsHidden); }});
    callee(0x862440, {"isSpared", "i x", 0, Gives::Al, [](Cpu& c, Answer& a) { a.eax = m8(c.ecx + kIsSpared); }});
    // its orders
    const u32 whole = chance(0.8f) ? unit : one(), director = arena(0x40);
    m32(unit + kWholeUnit) = chance(0.9f) ? whole : 0; m32(whole + kDirector) = chance(0.9f) ? director : 0;
    const u32 pointed = chance(0.6f) ? one() : 0, attacked = chance(0.6f) ? (chance(0.2f) && pointed ? pointed : one()) : 0;
    m8(director + kDirectorOrder) = attacked != 0; m32(director + kDirectorOrder + 4) = attacked;
    callee(0x71EBF0, {"newestAttackTarget", "x x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx + kDirectorOrder; }, Pops::All, false});
    callee(0x521EA0, {"its unit", "x x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = m32(c.ecx + 4); }, Pops::All, false});
    m32(ai + 0x5C) = arena(4); m32(m32(ai + 0x5C)) = slots({{1, madeUp({"the ordered target", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = pointed; }})}});
    const u32 canFire = chance(0.7f) ? 0xFFF : number(0x1000);
    m32(ai + 0x60) = arena(4); m32(m32(ai + 0x60)) = slots({{1, madeUp({"can fire now", "i x i", 1, Gives::Al, [=](Cpu& c, Answer& a) { a.eax = canFire >> argument(c, 0) & 1; }})}});
    // its switches
    m32(ai + 0x50) = chance(0.98f) ? unit : 0; m8(ai + 0x58) = chance(0.98f); m8(ai + 0x59) = chance(0.2f); m8(unit + 0x5D) = chance(0.02f); m8(unit + 0x61) = chance(0.3f);
    m32(ai + 0x64) = chance() ? arena(4) : 0; m32(ai + 0x68) = arena(4); mf(ai + 0x6C) = real(0, 1); m8(ai + 0x7C) = chance(); m8(ai + 0x7D) = chance();
    for (u32 i = 0; i < kCategories; ++i) { m8(ai + 0x70 + i) = chance(0.85f); m32(ai + 0x80 + 4 * i) = chance(0.85f) ? 1 + number(3) : 0; }
    const float seconds = real(0, 0.5f); mf(settings + 0x88) = chance(0.1f) ? mf(ai + 0x6C) + seconds : chance(0.05f) ? nan() : chance(0.1f) ? 2.0f : real(0, 0.5f);
    callee(0x432650, {"settings", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = settings; }});
    callee(0x862C30, {"age", "i x f", 1}); callee(0x8624C0, {"apply the director", "i x i", 1});
    // the records of its targets
    const Records records{ai + 0xB0, arena(0x18)};
    m32(ai + 0xB4) = records.head; for (u32 at : {0u, 4u, 8u}) m32(records.head + at) = records.head; m8(records.head + 0x14) = 1; m8(records.head + 0x15) = 1;
    const u32 vRecord = slots({{0, madeUp({"delete the record", "i x i", 1})}});
    for (u32 i = number(7); i > 0; --i) {
        const u32 node = arena(0x18), record = arena(0x20); m32(record) = vRecord; m32(record + 0x18) = chance(0.8f) ? unit : 0; m32(record + 0x1C) = chance(0.8f) ? one() : 0;
        m32(node + 0x10) = record; m8(node + 0x14) = chance(); records.put(node, 0x1000 + number(0x10000) * 16);
    }
    callee(0x862CD0, {"record goes on", "i x"});
    callee(0x863BF0, {"erase the record", "i x o8 i i", 3, Gives::Eax, [=](Cpu& c, Answer& a) { records.erase(argument(c, 2)); a.eax = argument(c, 0); }});
    callee(0x403560, {"room for the candidates", "x x x x x x", 4, Gives::Nothing, {}, Pops::All, false});     // on the stack of the exe
    // the parts of a target
    m32(ai + 0xC0) = arena(64); m32(ai + 0xC4) = m32(ai + 0xC0) + 4 * number(3); m32(ai + 0xC8) = m32(ai + 0xC0) + 64;
    callee(0x63BCD0, {"clear", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) { m32(c.ecx + 8) = m32(c.ecx + 4); }});
    if (chance(0.05f)) m32(one() + kParts) = 7;                              // a list that ends before it starts
    callee(0xBF6713, {"invalidParameter", "x x", 0, Gives::Nothing, [=](Cpu&, Answer&) { m32(ai + 0xC4) = m32(ai + 0xC0) + 4; }});
    // its guns. Some units have none, or lists that say they have some and are empty
    const float unarmed = oneOf<float>({0.6f, 0.6f, 0.6f, 0.6f, 0.9f, 1.0f}), lost = oneOf<float>({0.03f, 0.03f, 0.03f, 0.03f, 1.0f});
    for (u32 i = 0; i < kCategories; ++i) {
        mf(unit + 0x430 + 4 * i) = chance(0.9f) ? real(2000, 9000) : real(0, 1000);
        const u32 count = chance(unarmed) ? 0 : 1 + number(3), list = unit + 0x394 + 12 * i, type = arena(0x84); m32(list) = count; m32(type + 0x80) = i;
        u32 before = list + 4;
        for (u32 n = 0; n < count; ++n) {
            const u32 node = arena(12), gun = arena(0x3F8); m32(before) = node; before = node + 4; m32(node + 8) = gun; m32(gun + 0x3F4) = type;
            const float willing = oneOf<float>({0.0f, 0.1f, 0.5f, 0.9f}); for (u32 u = 0; u < all; ++u) m8(gun + kGunTakes + u) = chance(willing);
            m8(gun + kIsLauncher) = chance(0.4f); mf(gun + kLeastAir) = chance(0.8f) ? 500.0f * float(number(12)) : nan();
        }
        if (count && chance(lost)) m32(list + 4) = 0;
    }
    callee(0x5459E0, {"isTorpedoLauncher", "i x", 0, Gives::Al, [](Cpu& c, Answer& a) { a.eax = m8(c.ecx + kIsLauncher); }});
    callee(0x729B90, {"least range against planes", "i x", 0, Gives::Float, [](Cpu& c, Answer& a) { a.st0 = mf(c.ecx + kLeastAir); }});
    callee(0x729BC0, {"accepts", "i x i", 1, Gives::Al, [](Cpu& c, Answer& a) { a.eax = m8(c.ecx + kGunTakes + m32(argument(c, 0) + kNumber)); }});
    callee(0x727F10, {"fire at", "i x i b", 2}); callee(0x864CA0, {"spot for the gun", "i x i i", 2}); callee(0x728000, {"rest", "i x"});
    both({0x864FE0, "step", 1, Pops::All, Gives::Nothing}, ai, 0, {bits(seconds)});
}
TWIN(stepOfAFewTargets) { gunneryStep(5); }
TWIN(stepOfManyTargets) { gunneryStep(60); }

// ---- the orders of a gun crew: 6DF170, 72BD30, 8FF200
static u32 watched() { const u32 unit = arena(0x178); m16(unit + 0x174) = static_cast<u16>(1 + number(5)); return unit; }
static u32 crewWithTarget(u32& target) {                                     // target: what it is told to shoot at now
    const u32 crew = arena(0x6C), old = watched(), known = crew + kCrewTarget, low = arena(16 * 8), high = arena(16 * 8);
    // a target that came with a message is known by its number alone: there are two lists of units, by number
    m32(0xF89A10) = 3; m32(0xF89A0C) = 0; m32(0xF89A54) = low; m32(0xF89A60) = 3; m32(0xF89AA8) = high;
    const u32 id = m16(old + 0x174); m32((id < 3 ? low + 16 * id : high + 16 * (id - 3)) + 12) = chance(0.9f) ? old : 0;
    for (u32 i = 0; i < 3; ++i) mf(0xF87574 + 4 * i) = 0.0f;
    m8(known) = chance(0.8f); m8(known + 1) = !m8(known) && chance(); m16(known + 2) = static_cast<u16>(id); m32(known + 4) = m8(known) && chance(0.7f) ? old : 0; mf(known + 8) = real(-9, 9); mf(known + 0x14) = 1.0f;
    m32(crew) = slots({{12, madeUp({"forget the target", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) { m8(c.ecx + kCrewTarget) = 0; m32(c.ecx + kCrewTarget + 4) = 0; }})}});
    callee(0x694A60, {"watch", "i i"}); through(0x521EA0);
    target = chance(0.3f) ? old : chance(0.2f) ? 0 : watched();
    return crew;
}
TWIN(crewShootsAt) { u32 target; const u32 crew = crewWithTarget(target); both({0x6DF170, "shootAt", 1, Pops::All, Gives::Nothing}, crew, 0, {target}); }
TWIN(targetOfCrew) { u32 target; const u32 crew = crewWithTarget(target); both({0x72BD30, "targetOf", 0, Pops::All, Gives::Eax}, crew, 0, {}); }
TWIN(flakCrewShootsAt) {
    u32 target; const u32 crew = crewWithTarget(target), unit = arena(0x1B0), gun = arena(0x3F8), type = arena(0x84);
    m32(crew + 0x50) = unit; m32(unit + 0x1AC) = number(9); m32(crew + 0x68) = gun; m32(gun + 0x3F4) = type; m32(type + 0x80) = chance() ? 6 : number(8);
    const u32 computers = number(256); through(0x6DF170);
    callee(0x927F10, {"isComputerPlayer", "x x i", 1, Gives::Al, [=](Cpu& c, Answer& a) { a.eax = computers >> argument(c, 0) & 1; }});
    callee(0x72D5B0, {"selectMode", "i x i b", 2}); callee(0x8FDBE0, {"newError", "i x"});
    both({0x8FF200, "shootFlakAt", 1, Pops::All, Gives::Nothing}, crew, 0, {target});
}

// ---- 43F7D0: a thing without health
TWIN(dieWithoutHealth) {
    const u32 thing = arena(0x374); m32(thing) = slots({{28, madeUp({"destroy", "i x i", 1})}});
    mf(thing + 0x370) = oneOf<float>({0.0f, -0.0f, -1.0f, 1e-30f, -1e-30f, 100.0f, nan(), real(-5, 5)});
    both({0x43F7D0, "dieWithoutHealth", 0, Pops::All, Gives::Nothing}, thing, 0, {});
}

// ---- 6E1060: the picture of a bomb between two fixed steps
TWIN(pictureOfABomb) {
    const u32 bomb = arena(0x468), step = bomb + 0x3E4, flight = bomb + 0x310, cls = arena(0x60), parent = chance(0.8f) ? bomb : arena(0x110), model = arena(0x10);
    const auto moves = [](const char* name) { return madeUp({name, "i x f", 1, Gives::Nothing, [](Cpu& c, Answer&) {     // the shot moves on: its pose is stale
        mf(c.ecx + 0xA8) += argumentFloat(c, 0) * 60.0f; mf(c.ecx + 0xA4) -= argumentFloat(c, 0); m8(c.ecx + 0xC8) = 0; }}); };
    m32(bomb) = arena(4 * 103); m32(m32(bomb) + 4 * 101) = moves("move in the air"); m32(m32(bomb) + 4 * 102) = moves("move in the water");
    const u32 how = chance(0.6f) ? 0 : 1 + number(2);
    m32(flight) = slots({{11, madeUp({"how it moves", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = how; }})}}); m32(flight + 4) = cls; mf(cls + 0x5C) = chance() ? 1.0f : real(1, 3);
    m32(flight + 0xCC) = parent;
    for (u32 thing : {bomb, parent}) {
        const float x = real(-3000, 3000), y = real(0, 900), z = real(-3000, 3000);
        pose(thing + 0x74, 3, x, y, z); pose(thing + 0xCC, 3, x, y, z); m8(thing + 0xC8) = chance();
    }
    for (u32 i = 0; i < 3; ++i) mf(flight + 0x2C + 4 * i) = real(-4, 4);
    // the last puff of the trail in the air: at the shot, near it or behind it
    const u32 air = arena(0x114), water = arena(4), node = arena(0x130); m32(air + 0x110) = node; m8(node + 0x5C) = chance() ? 2 : 0;
    const float behind = oneOf<float>({0.0f, 0.009f, 0.0099f, 0.011f, 0.02f, 5.0f, nan()});
    for (u32 i = 0; i < 3; ++i) mf(node + 0x120 + 4 * i) = mf(bomb + 0xFC + 4 * i) - (i == 2 ? behind : 0.0f);
    m32(flight + 0x28) = chance(0.9f) ? air : 0; m32(flight + 0x24) = chance(0.9f) ? water : 0;
    mf(step + 0x2C) = chance(0.1f) ? 0.0f : chance(0.1f) ? nan() : real(-0.3f, 1); m8(step + 0x74) = chance(0.6f); m32(step + 0x80) = chance(0.8f) ? model : 0;
    m32(model + 0xC) = arena(4); m32(m32(model + 0xC)) = slots({{13, madeUp({"set the matrix of the model", "i x p64", 1})}});
    through(0x6E0CD0); through(0x4142E0);
    callee(0x414DB0, {"refreshWorld", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) { for (u32 i = 0; i < 16; ++i) m32(c.ecx + 0xCC + 4 * i) = m32(c.ecx + 0x74 + 4 * i); m8(c.ecx + 0xC8) = 1; }});
    callee(0xB6DB70, {"refresh the node", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) { mf(c.ecx + 0x128) -= 1.0f; m8(c.ecx + 0x5C) |= 2; }});
    callee(0x4842C0, {"setWorldPoint", "i x q12", 1}); callee(0x53D9C0, {"setWorldMatrix", "i x q64", 1});
    callee(0x85DC80, {"makeSquare", "q64 x", 0, Gives::Nothing, [](Cpu& c, Answer&) { mf(c.ecx) += 0.25f; mf(c.ecx + 0x14) *= 0.5f; }});
    for (u32 label : {0x6E113Eu, 0x6E11ACu, 0x6E11FAu}) unreached(label, "nothing since the last look at the pose has made it stale");
    both({0x6E1060, "showBomb", 1, Pops::All, Gives::Nothing}, step, 0, {bits(real(0, 0.05f))});
}
