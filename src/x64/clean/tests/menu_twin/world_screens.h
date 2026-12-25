// world_screens.h - what the groups of screens need beyond world_widgets.h: a page file gives a page, a name gives a widget, the texts that callees hear, the Game and the HUD.
#pragma once
#include "world_widgets.h"
namespace twin {
constexpr u32 kTheGame = 0xE188A8, kTheView = 0xE198C4, kScreenTable = 0xE18B60;
inline u32 g_heard;                                                       // {bytes, text...}: every text that a callee was given, one after another
inline void hearText(const u8* text, u32 length) { u32& at = m32(g_heard); for (u32 i = 0; i < length && at < 0x7F0; ++i) m8(g_heard + 4 + at++) = text[i]; m8(g_heard + 4 + at++) = '|'; }
inline void hearString(u32 string) { hearText(&m8(m32(string + 4)), m32(string)); }
inline void hearLiteral(u32 at) { hearText(&m8(at), static_cast<u32>(std::strlen(reinterpret_cast<const char*>(&m8(at))))); }
inline void observers() {
    callee(0x694A60, {"watch", "i p4", 0, Gives::Nothing}); callee(0x6952A0, {"watchEnds", "i i", 0, Gives::Nothing}); callee(0x695870, {"observerEnd", "p4 x", 0, Gives::Nothing});
}
inline u32 g_nextWidget, g_found;                                         // widgets that are found one after another
inline void screens(u32 widgetsToFind = 24) {
    memory(0x8000); exactWidgets(); observers(); g_heard = arena(0x800); g_nextWidget = arena(4); g_found = arena(4 * widgetsToFind);
    for (u32 i = 0; i < widgetsToFind; ++i) m32(g_found + 4 * i) = widget();
    const auto find = [=](Cpu& c, Answer& r) { hearString(argument(c, 0)); r.eax = m32(g_found + 4 * (m32(g_nextWidget)++ % widgetsToFind)); };
    callee(0xAA7E00, {"widget.findChild", "i x x i", 2, Gives::Eax, find}); callee(0xAA5840, {"gui.loadPage", "x x x i i", 3, Gives::Eax, find});
    callee(0xABAED0, {"text.setString", "i x x b", 2, Gives::Nothing, [](Cpu& c, Answer&) { hearString(argument(c, 0)); }}); callee(0xABBE50, {"text.setText", "i x x b", 2, Gives::Nothing, [](Cpu& c, Answer&) { hearLiteral(argument(c, 0)); }});
    callee(0x4D6790, {"pages.add", "i x p4", 1, Gives::Nothing}); callee(0x4F83B0, {"screen.commitVisibility", "i x", 0, Gives::Nothing});
    for (u32 va : {0x4F7180u, 0x4F71D0u, 0x4F71A0u, 0x41E870u, 0x41DD40u}) if (x32::find(va)) through(va);
}
inline u32 g_screenTable;
inline u32 screen(u32 bytes, u32 number = 7) {                            // number: its place in the table of the screens
    g_screenTable = arena(4 * 24); for (u32 i = 0; i < 24; ++i) m32(g_screenTable + 4 * i) = 0xDEAD00 + i;
    m32(g_screenTable) = madeUp({"screen.number", "i x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = number; }, Pops::All, false});
    m32(g_screenTable + 0x14) = madeUp({"screen.bindLayout", "i x", 0, Gives::Nothing}); m32(g_screenTable + 0x18) = madeUp({"screen.enter", "i x", 0, Gives::Nothing}); m32(g_screenTable + 0x1C) = madeUp({"screen.exit", "i x", 0, Gives::Nothing});
    const u32 s = arena(bytes); fill(s, bytes); m32(s) = g_screenTable; m32(kScreenTable + 4 * number) = 0; if (chance(0.5f)) m32(kScreenTable + 4 * oneOf<u32>({0, 5, 0x5E})) = s; return s;
}
}  // namespace twin
