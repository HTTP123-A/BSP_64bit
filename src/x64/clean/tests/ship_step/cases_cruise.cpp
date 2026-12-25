// cases_cruise.cpp - the captain's throttle for an ordered speed (9E1170) and the speed a follower tells its formation (9DF2D0): own/ai/captain_moves.cpp against
// the frozen translation.
// modules: own/ai/captain_moves.cpp own/ships/depth_speed.cpp
// lifted: 9E1170 9DF2D0
// helpers: 419260 419010
// run: off on
// unresolved: yes
// off: [realism] sub_speed=0: same calls, same memory. on: the exe is told the speed at depth, ours finds it; and a boat below never asks for more than full speed.
#include "../effects_twin/twin.cpp"
#include "depth_stage.h"
#include "own/ai/ship_navigation.h"

namespace game::ai {                                                         // the rest of the captain: the same calls as the exe makes
void setThrottle(ShipTask* task, float v) { call(0x9DBF90, task, {v}); }
void setRudder(ShipTask* task, float v) { call(0x9DFFB0, task, {v}); }
void holdHeading(ShipTask* task, float v) { call(0x9E0040, task, {v}); }
float headingOf(const Point& way) { const float a = std::atan2(double(way.y), double(way.x)), h = 1.57079637f - a; return 0.0f > h ? h + 6.28318548f : h; }
float turnSpeedShare(float rate, float speed, float aside) { return callFloat(0x9DACD0, 0, {rate, speed, aside}); }
}
DIRECT(417B10) DIRECT(521E70) DIRECT(70D100) DIRECT(80FC30) DIRECT(811940) DIRECT(82E850)

TWIN(9E1170_ordered_speed) {
    for (u32 label : {0x9E11BAu, 0x9E1240u, 0x9E122Fu, 0x9E13B4u, 0x9E1458u, 0x9E145Bu, 0x9E14AFu, 0x9E1265u}) unreached(label, "a ship of the player or without a captain: not touched here (tests/ai captain_test)");
    stageStarts();
    static Boat b; static float reference, order; static bool ordered;
    b = boat(); reference = b.classTop * oneOf({1.0f, 1.0f, 0.7f}); ordered = chance(0.8f); order = reference * oneOf({0.0f, 0.3f, 1.0f, real(-1, 1.5f)});
    const u32 state = arena(16), brain = arena(0xC00), bridge = arena(0x60), speedOrder = arena(0x30), unit = arena(0x200);
    m32(state + 4) = brain; m32(brain + 0xAA8) = b.unit; m32(brain + 0xAB8) = arena(16); m32(b.unit + 0x740) = bridge; m32(bridge + 0x50) = unit; m32(unit + 0x1B0) = 8;
    m32(b.unit + 0x73C) = speedOrder; mf(speedOrder + 0x24) = order; mf(speedOrder + 0x28) = ordered ? real(0, 900) : -1.0f; m32(b.unit + 0x1018) = arena(16);
    callee(0x8356F0, {"ordered throttle", "i x", 0, Gives::Float, [](Cpu&, Answer& a) { if (static_cast<int>(a.eax) % 3 == 0) a.st0 = 0.01; }});
    callee(0x92D730, {"speed ahead", "i x", 0, Gives::Float}); callee(0x521E70, {"held by the computer", "i x i", 1, Gives::Al});
    callee(0x8356C0, {"is a heading", "i x", 0, Gives::Al}); callee(0x8356D0, {"rudder", "i x", 0, Gives::Float}); callee(0x8356E0, {"heading", "i x", 0, Gives::Float});
    callee(0x9DFFB0, {"set rudder", "i x f", 1}); callee(0x9E0040, {"hold heading", "i x f", 1}); callee(0x9DBF90, {"set throttle", "i x f", 1});
    callee(0x80FC30, {"reference speed", "i x", 0, Gives::Float, [](Cpu&, Answer& a) {
        a.st0 = reference; if (ours() || b.share == 1.0f) return;
        const float asked = order / reference, most = std::max(1.0f, std::fabs(asked)), throttle = std::clamp(asked / b.share, -most, most);
        if (throttle != 0.0f) a.st0 = double(order) / throttle;             // the exe divides the order by it
    }});
    both({0x9E1170, "stepCruise", 1, Pops::All, Gives::Nothing}, state, 0, {bits(0.05f)});
}
TWIN(9DF2D0_speed_told_to_the_formation) {
    stageStarts();
    static Boat b; static float reference; b = boat(); reference = b.classTop * oneOf({1.0f, 0.7f});
    const u32 state = arena(0x40), brain = arena(0xC00), group = arena(0x508), leader = arena(0x1400), slots = arena(0x240);
    m32(state + 4) = brain; m8(state + 0x2C) = chance(); m32(brain + 0xAA8) = b.unit; m32(brain + 0xAAC) = b.type; m32(b.unit + 0x284) = chance(0.9f) ? group : 0;
    m32(group + 0x14) = leader; m32(leader + 0x1018) = arena(16); mf(b.unit + 0x9C8) = real(20, 200); m32(b.unit) = slots; m32(slots + 0x218) = madeUp({"zones", "i x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax = settingsAt; }});
    floats(state + 0xC, 10, 2e-5f);
    const auto quiet = [](u32 va, Callee f) { auto act = f.act; f.act = [act](Cpu& c, Answer& a) { if (act) act(c, a); g_log.pop_back(); }; callee(va, f); };    // asked in another order or twice: no note
    quiet(0x70D290, {"station point", "i x i o28 f f", 4, Gives::Nothing, [](Cpu& c, Answer&) {
        const u32 out = argument(c, 1); const u64 h = mix(g_round * 977ull + 5); for (int i = 0; i < 7; ++i) mf(out + 4 * i) = float((h >> 8 * i & 255) / 128.0 - 1.0) * (i < 2 ? 900.0f : i == 6 ? 0.0f : 1.0f);
        mf(out + 24) = float(h >> 50 & 1023); }});
    quiet(0x92D730, {"speed ahead", "i x", 0, Gives::Float, [](Cpu&, Answer& a) { a.st0 = 4.5f + g_round % 7; }});
    quiet(0x811940, {"yaw rate", "x x", 0, Gives::Float, [](Cpu&, Answer& a) { a.st0 = 0.01f * (g_round % 9 - 4); }});
    quiet(0x9DACD0, {"share", "x x f f f", 3, Gives::Float, [](Cpu& c, Answer& a) { a.st0 = static_cast<float>(std::fabs(0.6 + argumentFloat(c, 0) + 0.02 * argumentFloat(c, 1) - 0.2 * argumentFloat(c, 2)) * 0.8); }});
    quiet(0x82E850, {"turn radius", "i x", 0, Gives::Float, [](Cpu&, Answer& a) { a.st0 = 120 + g_round % 200; }});
    quiet(0x417B10, {"nearest water", "i x o8 q8 f i", 4, Gives::Eax, [](Cpu& c, Answer& a) { const u32 to = argument(c, 0), from = argument(c, 1); const bool land = g_round % 3 == 0;
        const float x = mf(from) + (land ? 40.0f : 0.0f), y = mf(from + 4) - (land ? 15.0f : 0.0f); mf(to) = x; mf(to + 4) = y; a.eax = to; }});
    quiet(0xBF701A, {"atan2", "x x", 0, Gives::Nothing, [](Cpu& c, Answer&) { const u32 y = (c.top + 1) & 7; c.st[y] = std::atan2(c.st[y], c.st[c.top & 7]); c.top = y; }});
    quiet(0x80FC30, {"reference speed", "i x", 0, Gives::Float, [](Cpu&, Answer& a) { a.st0 = ours() ? reference : reference * b.share; }});
    callee(0x70D100, {"tell the formation", "i x i f", 2});
    for (u32 va : {0x419260u, 0x419010u}) through(va);
    both({0x9DF2D0, "updateStation", 0, Pops::None, Gives::Nothing}, state, 0, {});
}
