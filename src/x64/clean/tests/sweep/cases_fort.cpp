// cases_fort.cpp - LandFort_StartFire 746320: a building that was hit begins to burn, at one of the places its class lists, with one of its effects.
// modules: own/generated_ships/xships745a80e_01.cpp
// lifted: 746320
// run: off
// unresolved: yes
// forward: yes
// A class with places and effects: as the exe. A class without a place (a parked B-25, BSM02: the exe's range check ends the game, C000000D at 00BF671F) or
// without an effect (the exe divides by 0): nothing burns and nobody is told.
#include "../effects_twin/twin.cpp"
#include "own/exe/addresses.h"
#include "ours.h"
namespace {
u32 fort, cls, effects, deleted;
u32 effect() { const u32 e = arena(16); m32(e) = table({deleted}); m32(e + 4) = 1 + number(2); return e; }
u32 list(u32 at, u32 count, u32 bytes) { const u32 p = count ? arena(count * bytes) : 0; if (p) fill(p, count * bytes); m32(at) = p; m32(at + 4) = p + count * bytes; return p; }
void world(u32 places, u32 effectsOfClass, bool burns, bool smokes) {
    namespace import = ::game::exe::var::imports;
    deleted = madeUp({"delete", "i x"}); fort = arena(0x760); cls = arena(0x180); m32(fort + 0x538) = cls; m32(fort + 0x4A4) = arena(16); mf(fort + 0x748) = real(0, 50);
    list(cls + 0x1C, places, 0x30); effects = list(cls + 0x144, effectsOfClass, 4); for (u32 i = 0; i < effectsOfClass; ++i) m32(effects + 4 * i) = chance(0.9f) ? effect() : 0;
    mf(cls + 0x168) = real(1, 20); mf(cls + 0x16C) = real(20, 60); m32(fort + 0x740) = burns ? effect() : 0; m32(fort + 0x744) = smokes ? effect() : 0;
    m32(import::interlockedIncrement) = madeUp({"hold", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = ++m32(argument(c, 0)); }});
    m32(import::interlockedDecrement) = madeUp({"let go", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = --m32(argument(c, 0)); }});
    callee(0x867B10, {"stop parts", "i x", 0}); callee(0xBD2FC0, {"chance bits", "x x", 0, Gives::Eax}); callee(0xBD2F10, {"between", "x x f f", 2, Gives::Float});
    static u32 made; made = chance(0.9f) ? effect() : 0;
    callee(0x8689C0, {"effect on part", "o4 i i i i i i", 5, Gives::Eax, [](Cpu& c, Answer& a) { m32(c.ecx) = made; if (made) ++m32(made + 4); a.eax = c.ecx; }});
    callee(0x75B430, {"message", "o40 x i", 1}); callee(0x77C2A0, {"tell the others", "i x p40 i i", 3});
}
constexpr Function kFire{0x746320, "LandFort_StartFire", 0, Pops::All, Gives::Nothing};
void stays() {
    const u32 burning = m32(fort + 0x740), until = m32(fort + 0x748); ours(kFire, fort, 0, {});
    if (called("effect on part") || called("tell the others")) fault("a fire without a place or an effect");
    if (m32(fort + 0x740) != burning || m32(fort + 0x748) != until) fault("the building burns");
}
}
TWIN(burns) {
    world(1 + number(3), 1 + number(3), chance(), chance()); both(kFire, fort, 0, {});
    unreached(0x7463BF, "no effect: the exe divides by 0"); unreached(0x7463F7, "no place: the exe's error stop"); unreached(0x7463B4, "no effect"); unreached(0x7463FC, "no place"); unreached(0x74642D, "the list of effects is shorter than the number drawn from it");
    unreached(0x7464A0, "an old fire at +740: with one the function went to 74657E"); unreached(0x7464C8, "the last holder of the new effect lets go: the building holds it");
    unreached(0x746428, "the error stop behind the list of effects: the number is below its length");
}
TWIN(no_place) { world(0, 1 + number(3), false, chance()); if (chance()) m32(cls + 0x1C) = m32(cls + 0x20) = arena(16); stays(); }
TWIN(no_effect) { world(1 + number(3), 0, false, chance()); if (chance()) m32(cls + 0x144) = m32(cls + 0x148) = arena(16); stays(); }
