// cases_hud_mission_texts.cpp - own/menu/hud/mission_texts.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/menu/hud/mission_texts.cpp
// lifted: 733030 733260 733BB0 734140 7342B0 734870 7349C0 734BF0 734CE0 734DB0 734E50 735030 735080
// helpers: 41DD40 41E870 7341B0 733DC0 733430 435C40
#include "world_screens.h"
using namespace twin;
static Function act(u32 va, const char* name, int stack = 0) { return {va, name, stack, Pops::All, Gives::Nothing}; }
static u32 newArguments() { if (chance(0.4f)) return 0; const u32 a = newBlock(0x10); m32(a) = chance(0.2f) ? 0 : newBlock(0x20); return a; }
static void waits(u32 texts, u32 count) {
    const u32 head = newBlock(0x20); m32(head) = m32(head + 4) = head; m32(texts + 8) = head; m32(texts + 0xC) = count;
    for (u32 i = 0; i < count; ++i) { const u32 n = newBlock(0x20), last = m32(head + 4); m32(n) = head; m32(n + 4) = last; m32(last) = n; m32(head + 4) = n; m32(n + 8) = 0xCFE960; putString(n + 0xC, someText()); putString(n + 0x14, someText()); m32(n + 0x1C) = newArguments(); }
}
static u32 texts() {
    screens(); for (u32 va : {0x7341B0u, 0x733DC0u, 0x733430u, 0x7342B0u, 0x734870u, 0x734CE0u, 0x435C40u}) through(va);
    callee(0xBF7FBF, {"stricmp", "x x x x", 2, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = static_cast<u32>(strcasecmp(reinterpret_cast<char*>(&m8(argument(c, 0))), reinterpret_cast<char*>(&m8(argument(c, 1))))); }, Pops::None, false});
    callee(0x733C80, {"text.copy", "i x p4", 1, Gives::Eax, [](Cpu& c, Answer& r) { std::memcpy(&m8(c.ecx), &m8(argument(c, 0)), 0x18); r.eax = c.ecx; }, Pops::All, false}); callee(0x6B88E0, {"arguments.resize", "i x i", 1, Gives::Nothing});
    const u32 t = arena(0x58); fill(t, 0x58); waits(t, number(4)); m8(t + 0x14) = number(3); putString(t + 0x2C, someText()); m32(t + 0x34) = newArguments(); for (u32 at : {0x1Cu, 0x20u, 0x24u, 0x28u}) mf(t + at) = real(0, 9); return t;
}
TWIN(making) {
    const u32 t = texts(); callee(0x733F00, {"part38.destruct", "i x", 0, Gives::Nothing}); callee(0x733E70, {"lengths.destruct", "i x", 0, Gives::Nothing});
    both({0x733260, "count", 0, Pops::All, Gives::Eax}, t, 0, {}); both(act(0x733030, "reset"), t, 0, {}); both({0x733260, "count", 0, Pops::All, Gives::Eax}, t, 0, {});
    const u32 text = arena(0x18); m32(text) = 0xCFE960; both({0x7342B0, "makeNode", 3, Pops::All, Gives::Eax}, 0, 0, {m32(t + 8), m32(m32(t + 8) + 4), text});
    if (chance()) both(act(0x734CE0, "clear"), t + 4, 0, {}); both(act(0x735080, "destruct"), t, 0, {}); both({0x735030, "construct", 0, Pops::All, Gives::Eax}, t, 0, {});
}
TWIN(adding) {
    for (u32 l : {0x7348F8u, 0x734902u, 0x7349F4u, 0x734A13u, 0x734A94u, 0x734EDFu, 0x734EE9u}) unreached(l, "the library checks its iterators: the entry was just added, or the list is not empty");
    for (u32 l : {0x73497Au, 0x734F61u}) unreached(l, "the text of the new entry is never the given one");
    unreached(0x7342F0, "there is always memory"); unreached(0x7342FC, "there is always memory"); unreached(0x734316, "there is always memory");
    const u32 t = texts(), text = newString(someText()), function = newString(someText()); if (m32(t + 0xC) && chance()) { const u32 first = m32(m32(t + 8)); putString(first + 0xC, reinterpret_cast<const char*>(m32(text) ? &m8(m32(text + 4)) : reinterpret_cast<const u8*>(""))); if (chance(0.7f)) putString(first + 0x14, reinterpret_cast<const char*>(m32(function) ? &m8(m32(function + 4)) : reinterpret_cast<const u8*>(""))); }
    const u32 a = newArguments(), b = newArguments(), c = newArguments();
    both(act(0x7349C0, "addAsNext", 3), t, 0, {text, function, a}); both(act(0x734870, "add", 3), t, 0, {text, function, b}); both(act(0x734E50, "replaceAll", 3), t, 0, {text, function, c});
}
TWIN(showing) {
    const u32 t = texts(), game = arena(0x2200), view = arena(0x100), text = newString(someText()); m32(kTheGame) = game; m32(kTheView) = view; m32(view + 0xA4) = 0x6A00; m32(game + 0x1A08) = 0x6B00;
    const float a = real(0, 9), b = real(0, 90), c = real(0, 9); callee(0x5B7390, {"screen.showText", "i x p8 o o o", 4, Gives::Nothing, [=](Cpu& cpu, Answer&) { mf(argument(cpu, 1)) = a; mf(argument(cpu, 2)) = b; mf(argument(cpu, 3)) = c; }}); callee(0x5B5D40, {"screen.hideText", "i x", 0, Gives::Nothing});
    callee(0x887E50, {"script.call", "i x i p8 i i i", 5, Gives::Nothing});
    both(act(0x734140, "end"), t, 0, {}); both({0x733BB0, "start", 3, Pops::All, Gives::Float}, t, 0, {text, newString(someText()), newArguments()}); both(act(0x734140, "end"), t, 0, {});
}
TWIN(network) {
    textOfExe(0xCE3A0C, ""); for (u32 l : {0x734CC2u, 0x734E32u}) unreached(l, "the text made here is empty: no block to give back");
    const u32 t = texts(), game = arena(0x2200), player = arena(0x54), text = newString(someText()), message = arena(0x20); m32(kTheGame) = game; const u32 who = number(8); for (u32 i = 0; i < 8; ++i) m32(game + 0x18CC + 4 * i) = player; m32(game + 0x18EC) = chance() ? who : number(8);
    m8(player + 9) = chance(0.3f); m32(player + 0x50) = chance(0.3f) ? 0 : 0x6C00; putString(message + 0x18, someText()); m32(game + 0x21E8) = chance(0.2f) ? 0 : t;
    callee(0x733B10, {"message.construct", "x x p8", 1, Gives::Eax, [](Cpu& c, Answer& r) { std::memset(&m8(c.ecx), 0x21, 0x20); r.eax = c.ecx; }}); callee(0x770B50, {"session.send", "i x i p32", 2, Gives::Nothing}); callee(0x7336A0, {"message.destruct", "p32 x", 0, Gives::Nothing});
    both(act(0x734BF0, "tellPlayer", 2), t, 0, {who, text}); both(act(0x734DB0, "receive"), message, 0, {});
}
