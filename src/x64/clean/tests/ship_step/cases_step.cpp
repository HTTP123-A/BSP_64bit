// cases_step.cpp - the step of every ship, 825F20: own/ships/motion.cpp stepShip against the frozen translation, on made-up ships of all families.
// modules: own/ships/motion.cpp own/ships/depth_speed.cpp
// lifted: 825F20 414DB0 413920 4134F0 42ED50 92BE80
// run: off on
// off: [realism] sub_speed=0. Same calls in the same order, same memory.
// on:  the exe gets ShipGlobals' submerged factor replaced by the factor of the boat's class (a class without a row, a wrong value or no table: the game's own),
//      ours finds that factor itself: everything else must still be the same, so the addition touches nothing but the speed of a boat below 3 m.
#include "../effects_twin/twin.cpp"
#include "own/ships/estimate.h"
#include "own/ships/lever_rates.h"
#include "own/ships/role_state.h"
#include "own/weapons/realism.h"
#include <cstring>

// ---- what the module takes from the rest of our program: the owners read the exe's own words here, so both sides see the same state
namespace {
constexpr u32 kPart = 0x310, kHelm = 0x838, kThrottle = 0xFC4, kRudder = 0xFDC;
bool keyIsOn() { const char* k = std::getenv("TWIN_KEYS"); return k && !std::strcmp(k, "on"); }
u32 low(const void* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }
}
namespace ultra {
int IniInt(const char* section, const char* key, int value) { return !std::strcmp(section, "realism") && !std::strcmp(key, "sub_speed") ? keyIsOn() : value; }
float IniFloat(const char*, const char*, float value) { return value; }
void Log(const char*, ...) {}
}
namespace ships {
Controls& controlsOf(const void* ship) { return *reinterpret_cast<Controls*>(&x32::m8(low(ship) + kHelm)); }
Estimate& estimateOf(const void* ship) { static Estimate e; e.throttle.value = x32::mf(low(ship) + kThrottle); e.rudder.value = x32::mf(low(ship) + kRudder); return e; }
void followEstimate(void* helm, const float& throttle, const float& rudder) {                          // helm.cpp setThrottleNow, setRudderNow
    auto& ring = *static_cast<Controls*>(helm);
    LeverRates::immediate(ring, throttle);
    for (int i = ring.current; i != ring.newest; i = LeverRates::next(i)) ring.orders[i].rudder = rudder;
    ring.orders[ring.newest].rudder = ring.rudder = rudder;
}
}
namespace game::mission_end { void add(const char*, void (*)(), void (*)()) {} }   // motion.cpp registers there
namespace units {
RoleState& roleOf(std::uint32_t object) { static RoleState r; r.sellTime = x32::mf(object + 0x308); r.group = x32::m32(object + 0x284); return r; }
RoleState& roleOf(const void* object) { return roleOf(low(object)); }
}

namespace {
enum { kPlainShip, kFastBoat, kSubmarine };
int family; u32 unit, part, shipClass, settingsAt; float gameFactor, classFactor;
bool ofFamily(u32 kind) { return kind == 14 ? family == kFastBoat : kind == 8 ? family == kSubmarine : chance(); }
float some(float share, float low_, float high) { return chance(share) ? 0.0f : real(low_, high); }
void matrixAt(u32 at, float height) {                                       // a turn of any size and a place
    for (int i = 0; i < 16; ++i) mf(at + 4 * i) = i % 4 == 3 ? 0.0f : real(-1, 1);
    mf(at + 48) = real(-3000, 3000); mf(at + 52) = height; mf(at + 56) = real(-3000, 3000); mf(at + 60) = 1.0f;
}
void mayMove(Cpu&, Answer& a) { if (a.eax & 16) return; m8(unit + 0xC8) = 0; mf(unit + 0x74) = 0.01f * (a.eax >> 8 & 255); mf(unit + 0x78 + 4 * (a.eax >> 5 & 3)) += 0.5f; }   // the same on both sides
void world() {
    family = static_cast<int>(number(3)); unit = arena(0x1400); part = unit + kPart; shipClass = arena(0x900); settingsAt = arena(0x600);
    const u32 body = arena(0x80), physics = arena(0x40), game = arena(0x2200), sea = arena(16), joint = arena(0x400), modifiers = arena(0x200), group = arena(16);
    const float height = family == kSubmarine ? oneOf({real(-60, 2), real(-3.2f, -2.8f), -3.0f}) : real(-40, 3);
    // the class: Class.ID, length, height, mass, boost of the torpedo boats
    m32(shipClass + 0x70) = 900 + number(4); mf(shipClass + 0xA0) = real(20, 260); mf(shipClass + 0xA8) = real(4, 40); mf(shipClass + 0xB0) = real(100, 60000);
    mf(shipClass + 0x808) = real(5, 40); mf(shipClass + 0x80C) = real(1, 2); mf(shipClass + 0x810) = real(20, 90); floats(shipClass, 0x240);
    m32(part + 0x228) = shipClass;
    // the settings; the exe's side gets the factor of the class when our key is on (world() runs once, the note taker below sets it before each side reads it)
    gameFactor = real(0.3f, 0.9f); mf(settingsAt + 0x4B4) = gameFactor; mf(settingsAt + 0x3F4) = real(-60, -10); mf(settingsAt + 0x430) = real(0.5f, 3);
    ignore(settingsAt + 0x4B4, 4);              // the test's own word: it differs between the sides on purpose
    // where it lies
    matrixAt(unit + 0x74, height); matrixAt(unit + 0xCC, height); m8(unit + 0xC8) = chance(); m8(unit + 0x10C) = chance(); floats(unit + 0x74, 16); floats(unit + 0xCC, 16);
    if (chance(0.3f)) { const u32 carrier = arena(0x140); matrixAt(carrier + 0x74, 0); matrixAt(carrier + 0xCC, real(-1, 1)); m8(carrier + 0xC8) = chance(); m32(unit + 0x3C) = carrier; floats(carrier + 0x74, 16); floats(carrier + 0xCC, 16); }
    for (u32 n = number(3), before = 0; n > 0; --n) { const u32 thing = arena(0x140); m8(thing + 0xC8) = 1; m32(thing + 0x44) = before; before = thing; m32(unit + 0x48) = thing; }
    m32(unit + 0xC4) = family == kSubmarine ? 8 : family == kFastBoat ? 14 : oneOf({6u, 7u, 9u, 13u});
    // the two order slots, the timers
    m32(unit + 0xB40) = number(2); m8(unit + 0xAE4) = chance(); m8(unit + 0xB38) = chance(); fill(unit + 0xA98, 0x4C); fill(unit + 0xAEC, 0x4C);
    for (u32 at : {0x8BCu, 0xD1Cu, 0xD24u, 0xE18u, 0xE14u}) mf(part + at) = some(0.3f, -0.05f, 1.6f);
    mf(part + 0xD20) = some(0.2f, 0, 1.2f); mf(part + 0xD28) = some(0.2f, 0, 1.2f); mf(part + 0x30) = some(0.6f, 0.5f, 4); mf(part + 0xE48) = real(-0.1f, 0.2f);
    for (u32 at : {0x8BCu, 0xD1Cu, 0xD20u, 0xD24u, 0xD28u, 0xE18u, 0xE14u, 0xE48u, 0x518u, 0x51Cu, 0x6C4u, 0xD40u}) floats(part + at, 1);
    m8(part + 0x514) = chance(); for (u32 i = 0; i < 8; ++i) { m8(part + 0x458 + 24 * i) = chance(); mf(part + 0x45C + 24 * i) = real(-0.05f, 0.4f); floats(part + 0x45C + 24 * i, 1); }
    m32(part + 0xE20) = number(4);
    // a wreck, a ship another machine moves
    m8(unit + 0x5D) = chance(0.35f); m8(unit + 0x61) = chance(0.3f); mf(part + 0x518) = oneOf({real(0, 10), real(19.9f, 20.1f), real(25, 35), real(59.9f, 60.1f), 80.0f}); mf(part + 0x51C) = oneOf({real(0, 5), real(39.9f, 40.1f)});
    // the helm: ring of ten orders
    m32(unit + kHelm + 0x140) = number(10); m32(unit + kHelm + 0x144) = number(10); for (u32 i = 0; i < 10; ++i) { mf(unit + kHelm + 32 * i) = real(-1, 1); mf(unit + kHelm + 32 * i + 4) = real(-1, 1); }
    mf(unit + kHelm + 0x148) = real(-1, 1); mf(unit + kHelm + 0x14C) = real(-1, 1); m8(unit + kHelm + 0x150) = chance(); mf(unit + kThrottle) = real(-1, 1); mf(unit + kRudder) = real(-1, 1);
    // engine, rudder, boost
    mf(unit + 0x9C0) = real(5, 25); mf(unit + 0x9D8) = some(0.2f, 0.1f, 1); m8(unit + 0x9E5) = chance(0.2f); m8(part + 0x6D4) = chance(0.2f); mf(unit + 0x1188) = some(0.2f, 0, 40); floats(unit + 0x1188, 1);
    m32(unit + 0x1018) = joint; m32(joint + 0x394) = 7; m32(unit + 0x1210) = 7;
    mf(unit + 0x308) = some(0.7f, 1, 500); m32(unit + 0x284) = group;
    m32(part + 0xD08) = body; m32(body + 0x2C) = physics; m32(body + 0x60) = chance();
    m32(0xE188A8) = game; m32(game + 0x19F0) = sea; m8(0xE0C978) = chance(0.7f); m32(0xF88C30) = modifiers; m32(modifiers + 0xB8) = chance() ? arena(16) : 0;
    // the game around it
    u32 shapes = 0; for (u32 n = number(4); n > 0; --n) { const u32 shape = arena(0x210); m8(shape + 0x30) = static_cast<u8>(number(16)); m32(shape + 0x208) = shapes; shapes = shape; }
    const u32 isKind = madeUp({"isKind", "i x i", 1, Gives::Al, [](Cpu& c, Answer& a) { a.eax = ofFamily(argument(c, 0)); }});
    const u32 heading = madeUp({"heading", "i x", 0, Gives::Float}), familyStep = madeUp({"familyStep", "i x f", 1, Gives::Nothing, mayMove}), none = madeUp({"another slot", "i x", 0});
    const u32 slots = arena(0x200); for (u32 i = 0; i < 0x200; i += 4) m32(slots + i) = none;
    m32(slots + 0x50) = heading; m32(slots + 0x5C) = isKind; m32(slots + 0x1EC) = familyStep; m32(unit) = slots;
    const u32 bodySlots = arena(16); m32(bodySlots) = madeUp({"body step", "i x f", 1}); m32(body) = bodySlots;
    callee(0x811D10, {"copy order slot", "i x i", 1}); callee(0x813020, {"helm step", "i x f", 1}); callee(0x825450, {"dock step", "i x f", 1}); callee(0x813830, {"launch", "i x", 0});
    callee(0x953CC0, {"base step", "i x f", 1, Gives::Nothing, [](Cpu&, Answer&) { mf(settingsAt + 0x4B4) = std::string(g_side) == "our" ? gameFactor : classFactor; }});
    callee(0xC31DC0, {"first shape", "i x", 0, Gives::Eax, [shapes](Cpu&, Answer& a) { a.eax = shapes; }}); callee(0xC47F60, {"remove groups", "i x i", 1});
    callee(0x926D90, {"kill", "i x i", 1}); callee(0x92BD30, {"clear hull shape", "i x", 0}); callee(0x933DA0, {"bubbles", "i x", 0}); callee(0x933BB0, {"spray", "i x", 0});
    const float keel = height - 0.5f * mf(shipClass + 0xA8);
    callee(0x78CF20, {"wave height", "i x f f", 2, Gives::Float, [keel](Cpu& c, Answer& a) { a.st0 = static_cast<float>(2 * keel + 20 * a.st0); mayMove(c, a); }});
    callee(0x8E6430, {"modifier product", "i x i i", 2, Gives::Float}); callee(0x80FC30, {"reference speed", "i x", 0, Gives::Float});
    callee(0x92D300, {"drive", "i x f f", 2}); callee(0x92E8C0, {"steer", "i x f f", 2}); callee(0x92E5B0, {"network correction", "i x b", 1, Gives::Nothing, mayMove});
    callee(0x811890, {"yaw rate", "i x f", 1, Gives::Float}); callee(0x810190, {"wake sample", "i x q12 f f", 3}); callee(0x778890, {"leads a formation", "i x", 0, Gives::Al});
    callee(0x70DB60, {"formation step", "i x", 0}); callee(0x77A650, {"sell", "i x", 0});
    callee(0xBF701A, {"atan2", "x x", 0, Gives::Nothing, [](Cpu& c, Answer&) {                            // of st1, st0: ours is std::atan2 in place, so it leaves no note
        const u32 y = (c.top + 1) & 7; c.st[y] = std::atan2(c.st[y], c.st[c.top & 7]); c.top = y; g_log.pop_back(); }});
    callee(0x424C40, {"the settings", "x x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax = settingsAt; g_log.pop_back(); }});   // ours asks once where the exe asks twice: no note
    for (u32 va : {0x414DB0u, 0x413920u, 0x4134F0u, 0x42ED50u, 0x92BE80u}) through(va);        // the pose, an empty function
}
}  // namespace

TWIN(825F20_step_of_a_ship) {
    for (u32 label : {0x8264F1u, 0x82650Du, 0x826510u, 0x82652Au, 0x826549u, 0x826555u, 0x826571u, 0x826574u, 0x8265B0u, 0x8265CFu, 0x8265D2u, 0x8265ECu, 0x826823u, 0x826842u, 0x826845u, 0x82685Fu,
                      0x8268C7u, 0x8268D3u, 0x8268EFu, 0x8268F2u, 0x826BF1u, 0x826BFDu, 0x826C1Cu, 0x826C1Fu}) unreached(label, "the pose was made fresh right before, without a call in between");
    unreached(0x8267C7, "the pose was marked old right before");
    world();
    auto& t = realism::tables();                                            // knots; 900: a slow boat, 901: faster below than above (at most speeds), 902: a wrong value, 903: no row
    t.submerged = {{900, 8.0f}, {901, 35.0f}, {902, 70.0f}}; t.loaded = g_round % 5 != 0;
    const u32 id = m32(shipClass + 0x70); const float classTop = mf(shipClass + 0x500) = oneOf({4.5f, 9.0f, 17.0f, 0.0f});
    const float knots = id == 900 ? 8.0f : id == 901 ? 35.0f : 0.0f;
    classFactor = !keyIsOn() || !t.loaded || knots == 0.0f || classTop == 0.0f ? gameFactor : knots * 0.514444f / classTop;
    both({0x825F20, "stepShip", 1, Pops::All, Gives::Nothing}, part, 0, {bits(oneOf({0.05f, 0.05f, 0.2f}))});
}
