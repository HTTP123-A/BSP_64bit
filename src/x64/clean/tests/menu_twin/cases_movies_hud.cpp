// cases_movies_hud.cpp - own/menu/screens/film_screens.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp tests/menu_twin/direct_calls.cpp own/shared/strings.cpp own/menu/screens/screen_base.cpp own/menu/screens/film_screens.cpp
// lifted: 5CAF60 5CBC30 5CBCC0 5CCA80 5CCE70 5CD1A0 5CD9C0 5CDB00 5CDD70 5CDF30 5CE5D0
// helpers: 4F7180 4F71D0 4F71A0 41DD40 41E870 442190 441F30 441860 43F9E0 440140 440C70 441180 43F6A0
#include "world_screens.h"
using namespace twin;
static const char* const kNeverNone = "a text that is not empty has a block";
static Function act(u32 va, const char* name, int stack = 0) { return {va, name, stack, Pops::All, Gives::Nothing}; }
static u32 world() {
    screens(); const u32 game = arena(0x2200); m32(kTheGame) = game; m32(game + 0x1FE4) = number(3); m8(game + 0x61D) = 7; m32(0xF8D39C) = arena(4); m32(kTheView) = arena(0x100);
    callee(0xB0D0B0, {"render.barHeight", "i x i", 1, Gives::Nothing}); const u32 input = arena(4); callee(0x4BEC00, {"input", "x x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = input; }, Pops::All, false}); callee(0xA933F0, {"input.setContext", "i x i i", 2, Gives::Nothing});
    callee(0x4D6480, {"hud.hide", "i x x b", 2, Gives::Nothing, [](Cpu& c, Answer&) { const u32 list = argument(c, 0); hearText(&m8(m32(list + 4)), m32(list + 8) - m32(list + 4)); }});
    for (u32 va : {0x442190u, 0x441F30u, 0x441860u, 0x43F9E0u, 0x440140u, 0x440C70u, 0x441180u, 0x43F6A0u}) through(va);
    callee(0xBF67A7, {"memmove_s", "x x x x x x", 4, Gives::Eax, [](Cpu& c, Answer& r) { std::memmove(&m8(argument(c, 0)), &m8(argument(c, 2)), argument(c, 3)); r.eax = 0; }, Pops::None, false});
    callee(0x5CC170, {"film.makeCamera", "i x", 0, Gives::Nothing}); callee(0x5CC000, {"tool.makeCamera", "i x", 0, Gives::Nothing}); return game;
}
TWIN(bars) {
    world(); const u32 s = screen(0x38); mf(s + 0x24) = oneOf({0.0f, -0.0f, -0.01f, real(-1, 1)}); mf(s + 0x34) = oneOf({mf(s + 0x24), real(0, 0.2f)});
    callee(0x75B430, {"message.construct", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& r) { std::memset(&m8(c.ecx), 0, 0x1C); r.eax = c.ecx; }}); callee(0x76A9F0, {"sendToAll", "i x p28 i", 2, Gives::Nothing});
    both(act(0x5CBC30, "showBars"), s, 0, {}); mf(s + 0x24) = oneOf({mf(s + 0x34), real(0, 0.3f)}); both(act(0x5CBCC0, "hideBars"), s, 0, {});
}
TWIN(film) {
    const u32 game = world(), s = screen(0x38), unit = arena(4), film = arena(0x64); if (chance(0.7f)) m32(0xE188D8) = 0x7100; else m32(0xE188D8) = 0; m8(s + 0x20) = chance(); m8(0xE19894) = 0; const bool plays = chance();
    callee(0xBD2FD0, {"chances.seed", "i i", 0, Gives::Nothing}); callee(0x4CC460, {"view.open", "i x i i", 2, Gives::Nothing}); callee(0x927F30, {"unit.isPlayers", "i x i", 1, Gives::Al, [=](Cpu&, Answer& r) { r.eax = plays; }}); callee(0x77C470, {"unit.sendRole", "i x i i", 2, Gives::Nothing});
    callee(0x5CD1A0, {"film.engage", "i x i", 1, Gives::Nothing}); both(act(0x5CD9C0, "enter"), s, 0, {}); both(act(0x5CDB00, "exit"), s, 0, {}); through(0x5CD1A0);
    if (chance(0.2f)) m32(kTheGame) = 0; both(act(0x5CD1A0, "engage", 1), s, 0, {unit}); m32(kTheGame) = game;
    m32(game + 0x38) = chance(0.2f) ? 0 : film; m32(film + 0x60) = 1 + number(5); callee(0x45D930, {"film.destruct", "i x", 0, Gives::Nothing}); both(act(0x5CDD70, "exitBars"), s, 0, {});
}
TWIN(layouts) {
    for (u32 l : {0x5CCAD1u, 0x5CCB0Eu, 0x5CCB41u, 0x5CCB7Eu, 0x5CCBB1u, 0x5CCBEEu, 0x5CCC21u, 0x5CCC5Fu, 0x5CCECCu, 0x5CCF0Eu, 0x5CCF41u, 0x5CCF82u, 0x5CCFB5u, 0x5CCFF6u}) unreached(l, kNeverNone);
    for (const auto& t : {std::pair{0xCF191Cu, "TargetNames_Text"}, {0xCF1908u, "DeckPosName_Text"}, {0xCF18F4u, "TempEditCursor_Icon"}, {0xCF18E0u, "TempEditArrow_Icon"}, {0xCF1944u, "GUI_movie"}, {0xCF193Cu, "up_Icon"}, {0xCF1930u, "down_Icon"}}) textOfExe(t.first, t.second);
    world(); mf(0xCE81A4) = 0.14f; mf(0xCE8198) = 0.18f; const u32 s = screen(0x80), window = arena(0x10), list = arena(16); m32(0x109CF04) = window; m8(window + 0xD) = chance(); m32(s + 0x1C) = widget();
    both(act(0x5CCE70, "registerBars"), s, 0, {}); m32(s + 0x1C) = widget(); both(act(0x5CCA80, "bindTool"), s, 0, {}); both(act(0x5CAF60, "nothing", 1), s, 0, {bits(0.1f)}); both(act(0x5CDF30, "pages", 1), s, 0, {list}); both(act(0x5CE5D0, "pages", 1), s, 0, {list});
}
