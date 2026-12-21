// captain_test.cpp - what the computer's captain does in every state (captain_moves, captain_landing, captain_attacks) against the exe
#include "captain_stage.h"

namespace {
void captains() {
    run("stepCruise", 0x9E1170, 4, true, false, [](Bridgehead& s, Random& r) { s.numbers()[2] = r.chance(50) ? -99.0f : r.number(-1, 1); s.numbers()[3] = r.number(-1, 1); if (r.chance(5)) s.brain->ship.address = 0; else if (r.chance(5)) s.ship->bridge.address = 0; });
    run("stepStop", 0x9E14C0, 3, true, false, [](Bridgehead& s, Random& r) { s.flags()[8] = r.chance(60); });
    for (u32 va : {0x9E1610u, 0x9DF2D0u}) run(va == 0x9E1610 ? "stepFollow" : "updateStation", va, 13, va == 0x9E1610, false, [](Bridgehead& s, Random& r) {
        auto* f = fresh<Formation>(); Unit* leader = r.chance(90) ? s.newShip(0, 900) : s.unit(0x1C, 0); if (r.chance(95)) test::setGroup(s.ship, f); else test::setGroup(s.ship, nullptr); if (leader->classId != 0x1C && r.chance(98)) setRef(f->leader, leader); else if (r.chance(50)) setRef(f->leader, static_cast<Unit*>(s.newShip(0, 900))); else setRef(f->leader, static_cast<Unit*>(s.ship));
        s.flags()[8] = r.chance(50); s.flags()[0x2C] = r.chance(60); });
    run("stepGoTo", 0x9E5770, 2, true, false, [](Bridgehead&, Random&) {});
    run("stepPath", 0x9E59C0, 3, true, false, [](Bridgehead& s, Random& r) { s.flags()[8] = r.chance(30); });
    for (u32 va : {0x9E18D0u, 0x9E1950u}) run(va == 0x9E18D0 ? "enterLand" : "stepLand", va, 9, va == 0x9E1950, false, [](Bridgehead& s, Random& r) {
        s.numbers()[2] = r.number(-3, 5); s.numbers()[3] = r.number(-1, 3); s.flags()[0x10] = r.chance(40); s.flags()[0x11] = r.chance(40); s.numbers()[5] = r.number(0, 6);
        if (r.chance(60)) x32::m32(addressOf(s.ship) + 0x1200) = s.places[r.below(3)]; });
}
void attacks() {
    const auto ram = [](Bridgehead& s, Random& r) { s.flags()[8] = r.chance(40); };
    run("enterRam", 0x9DB320, 3, false, false, ram); run("stepKamikaze", 0x9E2020, 3, true, false, ram); run("stepRam", 0x9E23B0, 3, true, false, ram);
    const auto circle = [](Bridgehead& s, Random& r) { s.numbers()[2] = r.number(0, 7); s.flags()[0xC] = r.chance(60); s.numbers()[4] = r.number(1, 6); };
    run("enterCircle", 0x9DB670, 5, false, false, circle); run("stepCircle", 0x9E26C0, 5, true, false, circle);
    const auto tubes = [](Bridgehead& s, Random& r) { for (s32 i = r.below(5); i > 0; --i) { Unit* u = s.unit(r.chance(80) ? 0x24 : 0x25, 0); const u32 type = addressOf(fresh<u8>(0x100)); x32::m32(addressOf(u) + 0x3F4) = type; x32::m32(type + 0x80) = r.chance(70) ? 8 : 7; u->nextPart = s.ship->firstPart; setRef(s.ship->firstPart, u); } };
    run("dropDepthCharges", 0x9E2B60, 2, false, false, tubes); run("enterSearch", 0x9E2BB0, 5, false, false, tubes);
    run("leaveSearch", 0x9DB7D0, 5, false, false, [](Bridgehead& s, Random& r) { s.numbers()[4] = r.number(1, 2); });
    run("stepSearch", 0x9F3670, 5, true, false, [=](Bridgehead& s, Random& r) { tubes(s, r); s.numbers()[2] = r.number(0, 500); s.numbers()[3] = r.number(-2, 5); s.numbers()[4] = r.number(0, 80); s.ship->type->length = r.number(50, 400); if (Director* d = directorOf(s.ship)) x32::m32(addressOf(d) + 0x30) = 1 + r.below(2); /* its stance, in the shell: the owner takes it at its first use */ });
    const auto attack = [](Bridgehead& s, Random& r) {
        s.numbers()[0x14FC / 4] = r.number(0.5f, 3); s.numbers()[0x1500 / 4] = r.chance(40) ? 0.0f : r.number(0, 1.2f);
        static const u32 parts[] = {8, 0x14C0, 0x14CC, 0x14E0}; s.state[0x1508 / 4] = attackAt + parts[r.below(4)];
        if (r.chance(40)) { x32::m32(addressOf(s.ship) + 0x1F00) = 9; if (r.chance(80)) { auto* f = fresh<Formation>(); f->count = r.below(4); test::setGroup(s.ship, f); for (s32 i = 0; i < f->count; ++i) { Unit* u = r.chance(30) ? static_cast<Unit*>(s.ship) : s.unit(r.chance(70) ? 9 : 6, 0); x32::m32(addressOf(f) + 0x18 + 0x34 * static_cast<u32>(i)) = addressOf(u); } } else test::setGroup(s.ship, nullptr); } };
    const auto late = [](const char* name, u32 va, bool hasTime, bool answer, const Case& prepare) { run(name, va, 0, hasTime, answer, prepare); };
    late("canRam", 0x9E85B0, false, true, attack); late("enterAttack", 0x9E86C0, false, false, attack); late("leaveAttack", 0x9E86E0, false, false, attack); late("stepAttack", 0x9E8820, true, false, attack);
    compare("chooseAttack", 0x9E86F0, 3000, [=](Run& go, Random& r) { Bridgehead s(r); attack(s, r); go(0x9E86F0, s.state, {r.number(0, 1.5f)}); return s.show(0) + " " + number(s.numbers()[0x1500 / 4]) + " " + stateName(s.state[0x1508 / 4]); });
}
const test::Group kTests[] = {{"captains", captains}, {"attacks", attacks}};
}  // namespace
