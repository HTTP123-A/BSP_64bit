// world_widgets.h - what the groups of widgets and screens need beyond world.h: widgets whose floats are compared bit for bit, std::list, list boxes, property files.
#pragma once
#include "world.h"
#include <vector>
namespace twin {
constexpr const char* kSound = "the library checks its iterators: a list of the game is whole, and the loop has just made the same test";
inline void soundLists(std::initializer_list<u32> labels) { for (u32 l : labels) unreached(l, kSound); }       // the complaint of the library behind such a label

// ---- texts of the exe itself: they lie below .data, so they are put there in every round
inline void textOfExe(u32 at, const char* text) { std::memcpy(&m8(at), text, std::strlen(text) + 1); }

// ---- widgets(), but nothing may differ by a rounding
inline void slot(u32 i, Callee f) { m32(g_widgetTable + 4 * i) = madeUp(std::move(f)); }
inline void exactWidgets() {
    widgets();
    slot(18, {"widget.setScale", "i x p8", 1, Gives::Nothing}); slot(19, {"widget.setAlpha", "i x i", 1, Gives::Nothing}); slot(20, {"widget.setColour", "i x p16", 1, Gives::Nothing});
    slot(22, {"widget.setSize", "i x p8", 1, Gives::Nothing, [](Cpu& c, Answer&) { std::memcpy(&m8(c.ecx + 0x20), &m8(argument(c, 0)), 8); }});
    slot(34, {"widget.setFrame", "i x i i i", 3, Gives::Nothing});
    callee(0xAA8240, {"widget.setPlace", "i x p12", 1, Gives::Nothing, [](Cpu& c, Answer&) { std::memcpy(&m8(c.ecx + 0xC), &m8(argument(c, 0)), 12); }});
    callee(0xAA7DC0, {"widget.setLocalPlace", "i x p12", 1, Gives::Nothing, [](Cpu& c, Answer&) { std::memcpy(&m8(c.ecx + 0xC), &m8(argument(c, 0)), 12); }});
    callee(0xAA78F0, {"widget.setLocalY", "i x i", 1, Gives::Nothing, [](Cpu& c, Answer&) { m32(c.ecx + 0x10) = argument(c, 0); }});
    callee(0xAA7D00, {"widget.setLocalXY", "i x i i", 2, Gives::Nothing, [](Cpu& c, Answer&) { m32(c.ecx + 0xC) = argument(c, 0); m32(c.ecx + 0x10) = argument(c, 1); }});
    callee(0xBF6713, {"complaint of the library", "x x"});
}
// ---- std::list: {allocator, head, count}, nodes {next, previous, value}
inline void putList(u32 at, const std::vector<u32>& values) {
    const u32 head = newBlock(12); m32(head) = m32(head + 4) = head; m32(at + 4) = head; m32(at + 8) = static_cast<u32>(values.size());
    for (u32 v : values) { const u32 n = newBlock(12), last = m32(head + 4); m32(n) = head; m32(n + 4) = last; m32(n + 8) = v; m32(last) = n; m32(head + 4) = n; }
}
inline u32 nodeOf(u32 list, u32 index) { u32 n = m32(m32(list + 4)); while (index--) n = m32(n); return n; }
}  // namespace twin
