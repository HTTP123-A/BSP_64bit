// world.h - what the menu groups share: the game's memory, strings, widgets and screens, made up for a test and the same for both sides.
//   memory();                          first line of a test: heap and string pool. Blocks come one after another from the arena, filled with 0xCD; given back they get 0xDD.
//                                      Every block taken and given back is written down, so a string that is freed twice, late or not at all is seen
//   putString(at, "text");             a String of the game at this address, its text in the pool ("" = null text, as the game has it)
//   u32 w = widget();                  a widget with chance fields and a table; what is called on it is written down. isVisible() answers what show() said last
//   oursAlone(f, ecx, {...}, look);    for a guard of ours where the exe would fault or write past an end: only our side runs, look() says what must hold after it
#pragma once
#include "../effects_twin/twin.h"
#include <cstring>
namespace twin {
u32 oursAlone(const Function&, u32 ecx, std::initializer_list<u32> stack, const std::function<void(u32 eax)>& look, u32 edx = 0);
void expect(bool holds, const char* what);
inline const bool everyBitCounts = (looseness = 0, true);   // layouts are compared bit by bit: a tolerance hid wrong constants (0.07 for 0.07f) and steps that were not rounded
size_t callsOut();                               // how many logged calls the side that just ran has made

// ---- memory
struct Heap { u32 at, end, next; };              // next lies in the arena: both sides start from the same place
inline Heap g_heap;
inline u32 newBlock(u32 bytes) {
    const u32 block = m32(g_heap.next), room = (bytes + 31) & ~15u;
    if (bytes > g_heap.end - block || block + room > g_heap.end) { std::printf("FAIL the heap of the test is full (%u bytes asked)\n", bytes); std::exit(1); }
    m32(g_heap.next) = block + room; std::memset(&m8(block), 0xCD, bytes); return block;
}
inline bool isBlock(u32 at) { return at >= g_heap.at && at < g_heap.end; }
inline void copies(Cpu& c, Answer& r) { std::memmove(&m8(argument(c, 0)), &m8(argument(c, 1)), argument(c, 2)); r.eax = argument(c, 0); }
inline void memory(u32 bytes = 0x10000) {
    g_heap.next = arena(16); g_heap.at = arena(bytes); g_heap.end = g_heap.at + bytes; m32(g_heap.next) = g_heap.at;
    const u32 pool = arena(16);
    callee(0x419CC0, {"stringPool", "x x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = pool; }, Pops::All, false});
    callee(0xBD1120, {"poolTake", "i x i x", 2, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = newBlock(argument(c, 0)); }});
    callee(0xBD1510, {"poolPut", "i x i i x", 3, Gives::Nothing, [](Cpu& c, Answer&) { const u32 at = argument(c, 0), n = argument(c, 1); if (isBlock(at) && n <= g_heap.end - at) std::memset(&m8(at), 0xDD, n); }});
    callee(0xBF55BE, {"new", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = newBlock(argument(c, 0)); }, Pops::None}); sameAs(0xBF681B, 0xBF55BE);
    callee(0xBF6989, {"free", "x x i", 1, Gives::Nothing, {}, Pops::None});
    sameAs(0xBF65AC, 0xBF6989);
    callee(0xBF7680, {"memcpy", "x x x x x", 3, Gives::Eax, copies, Pops::None, false});
    callee(0xBF79F0, {"memset", "x x x x x", 3, Gives::Eax, [](Cpu& c, Answer& r) { std::memset(&m8(argument(c, 0)), static_cast<int>(argument(c, 1)), argument(c, 2)); r.eax = argument(c, 0); }, Pops::None, false});
    // small functions of strings and arrays that ours has inside: they run as they are when the group has lifted them
    for (u32 va : {0x41DD40u, 0x41E870u, 0x426060u, 0x529700u, 0x5299D0u, 0x529980u, 0x5296A0u}) if (x32::find(va)) through(va);
}
// ---- strings
inline u32 textBlock(const char* text) { const u32 n = static_cast<u32>(std::strlen(text)) + 1, at = newBlock(n); std::memcpy(&m8(at), text, n); return at; }
inline u32 putString(u32 at, const char* text) { m32(at) = static_cast<u32>(std::strlen(text)); m32(at + 4) = *text ? textBlock(text) : 0; return at; }
inline u32 newString(const char* text) { return putString(arena(8), text); }
inline const char* someText() { return oneOf<const char*>({"", "", "a", "HMS Hood", "ingame.units.yamato", "0123456789abcdef0123456789abcdef0123456789", "\xC3\xA9t\xC3\xA9 %d|n"}); }
inline u32 literal(const char* text) { const u32 n = static_cast<u32>(std::strlen(text)) + 1, at = arena(n); std::memcpy(&m8(at), text, n); return at; }

// ---- widgets
constexpr u32 kWidgetBytes = 0x180, kWidgetSlots = 48;
inline u32 g_widgetTable;
inline u32 nameOfWidget(u32 w) { return w + 0x170; }                      // the String that function 10 of the table gives
inline void widgets() {                                                  // before the first widget() of a test
    g_widgetTable = arena(4 * kWidgetSlots);
    for (u32 i = 0; i < kWidgetSlots; ++i) m32(g_widgetTable + 4 * i) = 0x00DEAD00 + i;                                      // a call of a function without a rule names itself
    const auto slot = [](u32 i, Callee f) { m32(g_widgetTable + 4 * i) = madeUp(std::move(f)); };
    slot(1, {"widget.delete", "i x i", 1, Gives::Eax});
    slot(10, {"widget.name", "i x", 0, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = nameOfWidget(c.ecx); }, Pops::All, false});
    slot(13, {"widget.show", "i x b", 1, Gives::Nothing, [](Cpu& c, Answer&) { m8(c.ecx + 0x16C) = argument(c, 0) & 0xFF; }});
    slot(14, {"widget.isVisible", "i x", 0, Gives::Al, [](Cpu& c, Answer& r) { r.eax = m8(c.ecx + 0x16C); }, Pops::All, false});
    slot(18, {"widget.setScale", "i x q8", 1, Gives::Nothing});
    slot(19, {"widget.setAlpha", "i x f", 1, Gives::Nothing});
    slot(20, {"widget.setColour", "i x q16", 1, Gives::Nothing});
    slot(22, {"widget.setSize", "i x q8", 1, Gives::Nothing, [](Cpu& c, Answer&) { std::memcpy(&m8(c.ecx + 0x20), &m8(argument(c, 0)), 8); }});
    slot(23, {"widget.kind", "i x", 0, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = m32(c.ecx + 0x60); }, Pops::All, false});
    slot(24, {"widget.setActive", "i x b", 1, Gives::Nothing});
    slot(34, {"widget.setFrame", "i x i i f", 3, Gives::Nothing});
    callee(0xAA6750, {"widget.placeOf", "i x o12", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = argument(c, 0); std::memcpy(&m8(r.eax), &m8(c.ecx + 0xC), 12); }, Pops::All, false});
    callee(0xAA8240, {"widget.setPlace", "i x q12", 1, Gives::Nothing, [](Cpu& c, Answer&) { std::memcpy(&m8(c.ecx + 0xC), &m8(argument(c, 0)), 12); }});
    callee(0xAA7DC0, {"widget.setLocalPlace", "i x q12", 1, Gives::Nothing, [](Cpu& c, Answer&) { std::memcpy(&m8(c.ecx + 0xC), &m8(argument(c, 0)), 12); }});
    callee(0xAA6740, {"widget.size", "i x", 0, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = c.ecx + 0x20; }, Pops::All, false});
    callee(0xAA67F0, {"widget.localPlace", "i x", 0, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = c.ecx + 0xC; }, Pops::All, false});
    callee(0xAA6820, {"widget.setVisibleFlag", "i x b", 1, Gives::Nothing, [](Cpu& c, Answer&) { m8(c.ecx + 0x75) = argument(c, 0) & 0xFF; }, Pops::All, false});
    callee(0xABAED0, {"text.setString", "i x p8 b", 2, Gives::Nothing});
    callee(0xABBE50, {"text.setText", "i x i b", 2, Gives::Nothing});
    callee(0x4C12B0, {"guiManager", "x x", 0, Gives::Eax, {}, Pops::All, false});
    callee(0xAA31F0, {"gui.removePage", "x x i", 1, Gives::Nothing});
}
inline u32 widget(bool visible = chance()) {
    const u32 w = arena(kWidgetBytes); fill(w, 0x160); m32(w) = g_widgetTable;
    for (u32 at = w + 8; at < w + 0x4C; at += 4) mf(at) = real(-2, 2);    // place, size, scale, rotation
    mf(w + 0x114) = real(0, 900);                                         // width of a text in pixels
    m8(w + 0x16C) = visible; m32(nameOfWidget(w)) = 4; m32(nameOfWidget(w) + 4) = 0x7F000000 + w;                            // the text is never read here
    floats(w + 8, 17, 0); return w;
}
}  // namespace twin
