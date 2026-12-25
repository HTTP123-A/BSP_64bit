// cases_ceiling.cpp - the throttle of a computer's ship in a formation, 9F4DA0: own/ai/throttle_ceiling.cpp against the frozen translation.
// modules: own/ai/throttle_ceiling.cpp own/ships/depth_speed.cpp
// lifted: 9F4DA0
// run: off on
// off: [realism] sub_speed=0: same calls, same memory. on: the exe is told the speeds at depth (its reference speed and the formation's ceiling), ours finds them.
#include "../effects_twin/twin.cpp"
#include "depth_stage.h"

namespace game::ai { Station& stationOf(const void* navigation) { return *reinterpret_cast<Station*>(&x32::m8(low(navigation) + 0x38C)); } }
DIRECT(415620) DIRECT(415690) DIRECT(70D0F0) DIRECT(70D140) DIRECT(70E3C0) DIRECT(778890) DIRECT(7788B0) DIRECT(80FC30) DIRECT(82E850) DIRECT(863780) DIRECT(9F3F80)

TWIN(9F4DA0_throttle_in_a_formation) {
    stageStarts();
    static Boat self; static float reference, ceiling, attainable; static int led;
    const u32 ai = arena(0xC00), group = arena(0x508); self = boat(); reference = self.classTop * oneOf({1.0f, 1.0f, 0.7f}); led = number(4);
    m32(ai + 0xAA8) = self.unit; m32(ai + 0xAAC) = self.type; m32(self.unit + 0x284) = group; m32(self.unit + 0x6DC) = arena(16);
    m8(ai + 0xB38) = chance(0.1f); mf(ai + 0x34C) = real(-0.2f, 1.6f); mf(ai + 0xAF0) = chance() ? 1.0f : real(0, 1.2f); m32(ai + 0x364) = number(3); m8(ai + 0x374) = 7;
    m8(ai + 0x3AD) = chance(0.8f); mf(ai + 0x3A4) = oneOf({0.0f, real(-1.6f, 1.6f), real(-1.6f, 1.6f)}); floats(ai + 0x34C, 2);
    const int members = 1 + number(6); m32(group + 0x4F8) = members; const int self_ = number(members); ceiling = 9999999.0f;
    attainable = 9999999.0f;
    for (int i = 0; i < members; ++i) {
        if (i != self_ && chance(0.15f)) continue;                          // an empty place
        const Boat b = i == self_ ? self : boat(); m32(group + 0x18 + 52 * i) = b.unit; ceiling = std::min(ceiling, b.classTop); attainable = std::min(attainable, b.classTop * b.share);
    }
    mf(group + 0x504) = ceiling;
    callee(0x778890, {"leads a formation", "i x", 0, Gives::Al, [](Cpu&, Answer& a) { a.eax = led == 0 || led == 1; }});
    callee(0x7788B0, {"follows", "i x", 0, Gives::Al, [](Cpu&, Answer& a) { a.eax = led == 2; }});
    callee(0x70D0F0, {"speed ceiling", "i x", 0, Gives::Float, [](Cpu&, Answer& a) { a.st0 = ours() ? ceiling : attainable; }});
    callee(0x80FC30, {"reference speed", "i x", 0, Gives::Float, [](Cpu&, Answer& a) { a.st0 = ours() ? reference : static_cast<float>(reference * self.share); }});
    callee(0x70D140, {"slowest order", "i x", 0, Gives::Float, [](Cpu&, Answer& a) { a.st0 = 4 * (a.st0 + 2.1); }});
    callee(0x70E3C0, {"widest turn", "i x", 0, Gives::Float, [](Cpu&, Answer& a) { a.st0 = 50 * (a.st0 + 2.1); }}); callee(0x82E850, {"turn radius", "i x", 0, Gives::Float, [](Cpu&, Answer& a) { a.st0 = 60 * (a.st0 + 2.1); }});
    callee(0x863780, {"clear gun targets", "i x i", 1}); callee(0x9F3F80, {"drive", "i x f", 1});
    callee(0x415620, {"clamp", "q4 q4 q4", 1, Gives::Float, [](Cpu& c, Answer& a) { a.st0 = std::clamp(mf(c.ecx), mf(c.edx), mf(argument(c, 0))); }});
    callee(0x415690, {"clamp in place", "q4 q4 q4", 1, Gives::Nothing, [](Cpu& c, Answer&) { mf(c.ecx) = std::clamp(mf(c.ecx), mf(c.edx), mf(argument(c, 0))); }});
    both({0x9F4DA0, "ThrottleCeilingStep", 1, Pops::All, Gives::Nothing}, ai, 0, {bits(0.05f)});
}
