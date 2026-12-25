// cases_widgets_manager.cpp - own/menu/widgets/widget_manager.cpp and widget_tree.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp tests/menu_twin/direct_calls.cpp own/shared/strings.cpp own/menu/widgets/widget_manager.cpp own/menu/widgets/widget_tree.cpp
// lifted: AA5D70 AA6340 AA52A0 AA40A0 AA5390 AA33A0 AA3280 AA5070 AA4B30 AA9390 A9AC00 A9E100 A9E120 AA83F0 AA7810 AA5A00 AA2490 AAA0F0 AAA2B0 8C8C20 AA6A40 AC06C0
// helpers: AA6750 4254B0 B6D800 AA4960 AA41B0 AA1080 AA2180 AA2960 AA46B0 AA1040 4B6690 4BDA70 519D50 52EB90 52E800 52DCF0 52DD10 52E080 52E290 51A520 51BA70 492210 4685A0 441860 43F9E0 440140 440C70 441180 43F6A0 441440 4D3B70 4D1B20 4C2F30 4C2F50 4C8D20 4CB100 4B85F0 4CEDC0 AA30C0 AA49E0 AA22C0 AA51D0 AA2820 AA2920 A9B720 4261A0 469840 41DD40 41E870 426060 4BCB80 BF9A50 BF9280
#include "world_widgets.h"
#include <cmath>
#include <strings.h>
using namespace twin;
static void helpers() { for (u32 va : {0xAA40A0u, 0xAA83F0u, 0x4254B0u, 0xB6D800u, 0xAA4960u, 0xAA41B0u, 0xAA1080u, 0xAA2180u, 0xAA2960u, 0xAA46B0u, 0xAA1040u, 0x4B6690u, 0x4BDA70u, 0x519D50u, 0x52EB90u, 0x52E800u, 0x52DCF0u, 0x52DD10u, 0x52E080u, 0x52E290u, 0x51A520u, 0x51BA70u, 0x492210u,
    0x4685A0u, 0x441860u, 0x43F9E0u, 0x440140u, 0x440C70u, 0x441180u, 0x43F6A0u, 0x441440u, 0x4D3B70u, 0x4D1B20u, 0x4C2F30u, 0x4C2F50u, 0x4C8D20u, 0x4CB100u, 0x4B85F0u, 0x4CEDC0u, 0xAA30C0u, 0xAA49E0u, 0xAA22C0u, 0xAA51D0u, 0xAA2820u, 0xAA2920u, 0xA9B720u,
    0x4261A0u, 0x469840u, 0x426060u, 0x4BCB80u, 0xBF9A50u, 0xBF9280u}) if (x32::find(va)) through(va); }
static u32 g_heard;                                                       // texts that a callee was given, one after another
static void hear(u32 string) { u32& at = m32(g_heard); for (u32 i = 0; i < m32(string) && at < 0x700; ++i) m8(g_heard + 4 + at++) = m8(m32(string + 4) + i); m8(g_heard + 4 + at++) = '|'; }
static u32 start() { memory(0x8000); exactWidgets(); helpers(); textOfExe(0xCE3A70, ".");
    callee(0xBF7FBF, {"stricmp", "x x x x", 2, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = static_cast<u32>(strcasecmp(reinterpret_cast<char*>(&m8(argument(c, 0))), reinterpret_cast<char*>(&m8(argument(c, 1))))); }, Pops::None, false});
    callee(0xBF67A7, {"memmove_s", "x x x x x x", 4, Gives::Eax, [](Cpu& c, Answer& r) { std::memmove(&m8(argument(c, 0)), &m8(argument(c, 2)), argument(c, 3)); r.eax = 0; }, Pops::None, false});
    g_heard = arena(0x800); m32(0xCE2220) = madeUp({"InterlockedDecrement", "x x p4", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = --m32(argument(c, 0)); }, Pops::All, false}); return 0; }
static u32 plain() { const u32 w = widget(); m32(w + 0x60) = oneOf<u32>({2, 4, 6, 10}); putList(w + 0x64, {}); return w; }
static u32 withChildren(u32 depth) {                                       // chance(1/3): a text
    const u32 w = plain(); std::vector<u32> children; if (depth) for (u32 i = number(4); i; --i) children.push_back(withChildren(depth - 1));
    putList(w + 0x64, children); for (u32 c : children) m32(c + 0x70) = w; if (chance(0.35f)) { m32(w + 0x60) = 3; putString(w + 0xF4, someText()); } return w;
}
static u32 g_managerTable;
static u32 counted(u32 users) { const u32 o = arena(8), t = arena(4); m32(o) = t; m32(o + 4) = users; m32(t) = madeUp({"counted.delete", "i x", 0, Gives::Nothing}); return o; }
static void putPages(u32 m, const std::vector<u32>& pages, u32 room) { if (!room) { m32(m + 0x18) = m32(m + 0x1C) = m32(m + 0x20) = 0; return; } const u32 at = newBlock(4 * room); for (size_t i = 0; i < pages.size(); ++i) m32(at + 4 * static_cast<u32>(i)) = pages[i]; m32(m + 0x18) = at; m32(m + 0x1C) = at + 4 * static_cast<u32>(pages.size()); m32(m + 0x20) = at + 4 * room; }
// ---- the tree of the cameras: head at C, nodes {left, parent, right, number, camera, black, end}
static u32 cameraOf(u32 kind, float drawnAt) {
    const u32 c = newBlock(0x24); m32(c) = kind; mf(c + 4) = oneOf({0.1f, 0.5f}); mf(c + 8) = oneOf({1000.0f, 500.0f}); mf(c + 0xC) = oneOf({1.0f, 2.0f}); m32(c + 0x10) = number(5); mf(c + 0x14) = drawnAt;
    const u32 node = arena(0x60); putString(node + 0x54, "camera"); m32(c + 0x18) = node; m32(c + 0x1C) = 0x500 + number(9); m32(c + 0x20) = number(3); return c;
}
static u32 manager(u32 cameras) {
    const u32 m = arena(0x70); fill(m, 0x70); const u32 head = newBlock(0x18); m32(head) = m32(head + 4) = m32(head + 8) = head; m16(head + 0x14) = 0x0101; m32(m + 0xC) = head; m32(m + 0x10) = 0; putPages(m, {}, 0); putList(m + 0x34, {});
    m32(m + 0x28) = m32(m + 0x2C) = 0; (void)cameras; return m;
}
static u32 g_firstCamera;
static const Function kMake{0xAA5070, "makeCamera", 3, Pops::All, Gives::Eax}, kFind{0xAA3280, "findCamera", 1, Pops::All, Gives::Eax}, kRemove{0xAA4B30, "removeCamera", 1, Pops::All, Gives::Nothing};

TWIN(construct) {
    start(); const u32 m = arena(0x70); fill(m, 0x70); both({0xAA5D70, "manager", 0, Pops::All, Gives::Eax}, m, 0, {});
    const u32 w = arena(0xEC); fill(w, 0xEC); both({0xAA9390, "widget", 1, Pops::All, Gives::Eax}, w, 0, {number(19)});
    both({0xA9AC00, "nothingAfterConstruction", 0, Pops::All, Gives::Nothing}, w, 0, {}); both({0xA9E100, "nothingOnShow", 1, Pops::All, Gives::Nothing}, w, 0, {1}); const u32 box = arena(16); both({0xA9E120, "widenNothing", 4, Pops::All, Gives::Nothing}, w, 0, {box, box + 4, box + 8, box + 12});
}
TWIN(destroy) {
    soundLists({0xAA6381, 0xAA638E, 0xAA6397, 0xAA63A5, 0xAA63B8, 0xAA63D1}); unreached(0xAA63C7, "a page that is no page: its function 8 was called just before");
    start(); const u32 m = manager(0); std::vector<u32> pages; for (u32 i = number(4); i; --i) pages.push_back(plain()); putPages(m, pages, static_cast<u32>(pages.size()) + number(2)); slot(8, {"page.close", "i x", 0, Gives::Nothing});
    m32(m + 0x28) = chance(0.3f) ? 0 : counted(1 + number(2)); m32(m + 0x2C) = chance(0.3f) ? 0 : counted(1 + number(2)); m32(0xF8BC5C) = m;
    const u32 list = m + 0x34, head = m32(list + 4); for (u32 i = number(4); i; --i) { const u32 n = newBlock(0x14), last = m32(head + 4); m32(n) = head; m32(n + 4) = last; putString(n + 8, someText()); m32(n + 0x10) = 7; m32(last) = n; m32(head + 4) = n; ++m32(list + 8); }
    std::vector<u32> wanted; for (u32 i = number(5); i; --i) wanted.push_back(cameraOf(number(2), oneOf({1.0f, 2.0f, 3.0f})));
    bothInTurn("cameras, then the end", [=](const Step& step) { for (u32 c : wanted) step(kMake, m, {m32(c + 0x18), m32(c + 0x1C), c}); step({0xAA6340, "destroy", 0, Pops::All, Gives::Nothing}, m, {}); });
}
TWIN(cameras) {
    soundLists({0xAA32AC, 0xAA32B1, 0xAA32C2, 0xAA32CC, 0xAA333A, 0xAA335D, 0xAA3379, 0xAA4B6B, 0xAA4B70, 0xAA4B83, 0xAA4B8D, 0xAA4BAF, 0xAA4BD2, 0xAA4BEE}); unreached(0xAA50C5, "the heap of the game never gives none");
    start(); const u32 m = manager(0); std::vector<u32> wanted; for (u32 i = 1 + number(6); i; --i) wanted.push_back(cameraOf(number(2), chance(0.1f) ? -0.0f : static_cast<float>(number(3))));
    if (chance(0.3f)) m32(m32(wanted[0] + 0x18) + 0x54) = m32(m32(wanted[0] + 0x18) + 0x58) = 0;
    const u32 asked = cameraOf(number(2), static_cast<float>(number(3))), like = chance(0.6f) ? wanted[number(static_cast<u32>(wanted.size()))] : asked, which = number(static_cast<u32>(wanted.size()) + 1), order = number(2);
    if (like != asked) { std::memcpy(&m8(asked), &m8(like), 0x18); m32(asked + 0x10) = number(9); if (chance(0.5f)) mf(asked + oneOf<u32>({4, 8, 0xC, 0x14})) = 0.75f; }
    if (chance(0.1f)) mf(asked + 8) = std::nanf("");
    bothInTurn("make, find, remove", [=](const Step& step) {
        std::vector<u32> made; for (u32 c : wanted) made.push_back(step(kMake, m, {m32(c + 0x18), m32(c + 0x1C), c}));
        step(kFind, m, {asked}); step(kRemove, m, {which < made.size() ? made[which] : asked}); step(kFind, m, {like}); if (order) for (u32 c : made) if (which >= made.size() || c != made[which]) step(kRemove, m, {c}); step(kFind, m, {like});
    });
}
TWIN(pages) {
    soundLists({0xAA52C3, 0xAA52D0, 0xAA52D9, 0xAA52E7, 0xAA5301, 0xAA5367, 0xAA33B4, 0xAA33C5, 0xAA33CE, 0xAA33DC, 0xAA33EE});
    start(); const u32 m = manager(0); std::vector<u32> pages; for (u32 i = number(6), order = 0; i; --i) { pages.push_back(plain()); m32(pages.back() + 0xFC) = order - 2; order += number(3); }
    putPages(m, pages, static_cast<u32>(pages.size()) + number(3)); const u32 page = !pages.empty() && chance(0.3f) ? pages[number(static_cast<u32>(pages.size()))] : plain(); m32(page + 0xFC) = number(9) - 3;
    both({0xAA52A0, "addPageInOrder", 1, Pops::All, Gives::Nothing}, m, 0, {page});
    callee(0xAA8E40, {"page.pauseFilms", "i x b", 1, Gives::Nothing}); both({0xAA33A0, "pauseFilms", 1, Pops::All, Gives::Nothing}, m, 0, {number(2)});
}
TWIN(texts) {
    soundLists({0xAA416F, 0xAA417D, 0xAA4192}); unreached(0xAA40EA, "the copy on the stack is never the text of the widget itself");
    start(); callee(0xABAED0, {"text.setSource", "i x p8 b", 2, Gives::Nothing, [](Cpu& c, Answer&) { hear(argument(c, 0)); }}); const u32 w = withChildren(2);
    both({0xAA40A0, "setTextsAgain", 1, Pops::All, Gives::Nothing}, 0x1234, 0, {w});
}
TWIN(showOnly) {
    soundLists({0xAA5404, 0xAA5409, 0xAA543D, 0xAA5446, 0xAA548E, 0xAA54A7, 0xAA54B8, 0xAA54D6, 0xAA550E, 0xAA553D, 0xAA55A0, 0xAA55B2, 0xAA55E9, 0xAA5612, 0xAA5653, 0xAA5658, 0xAA5677, 0xAA5680});
    start(); const u32 m = manager(0); std::vector<u32> pages, all, wanted; for (u32 i = number(8); i; --i) pages.push_back(withChildren(number(3)));
    all = pages; for (size_t i = 0; i < all.size(); ++i) for (u32 n = nodeOf(all[i] + 0x64, 0); n != m32(all[i] + 0x68); n = m32(n)) all.push_back(m32(n + 8));
    for (u32 p : pages) m32(p + 0x70) = 0; for (u32 w : all) { const u32 node = arena(0xB0); mf(node + 0xAC) = oneOf({0.0f, 1.0f, 0.99f, real(0, 3), -1.5f}); m32(w + 0x4C) = node; }
    putPages(m, pages, static_cast<u32>(pages.size())); if (!all.empty()) for (u32 i = number(5); i; --i) wanted.push_back(all[number(static_cast<u32>(all.size()))]);
    const u32 list = arena(0x40); putPages(list - 0x14, wanted, static_cast<u32>(wanted.size()) + number(2)); callee(0xB6DA70, {"node.setVisibility", "i x i b", 2, Gives::Nothing, [](Cpu& c, Answer&) { m32(c.ecx + 0xAC) = argument(c, 0); }});
    both({0xAA5390, "showOnly", 1, Pops::All, Gives::Nothing}, m, 0, {list});
}
TWIN(deleteMarked) {
    soundLists({0xAA840C, 0xAA841A, 0xAA8427}); start(); const u32 w = withChildren(3); std::vector<u32> all{w}; for (size_t i = 0; i < all.size(); ++i) for (u32 n = nodeOf(all[i] + 0x64, 0); n != m32(all[i] + 0x68); n = m32(n)) all.push_back(m32(n + 8));
    for (u32 c : all) m8(c + 0x76) = chance(0.4f) ? 1 + number(200) : 0;
    slot(1, {"widget.delete", "i x i", 1, Gives::Eax, [](Cpu& c, Answer&) { const u32 list = m32(c.ecx + 0x70) + 0x64; for (u32 n = nodeOf(list, 0); n != m32(list + 4); n = m32(n)) if (m32(n + 8) == c.ecx) { m32(m32(n + 4)) = m32(n); m32(m32(n) + 4) = m32(n + 4); --m32(list + 8); m32(n) = 0xDEAD; return; } }});
    both({0xAA83F0, "deleteMarked", 0, Pops::All, Gives::Nothing}, w, 0, {});
}
static const char* name() { return oneOf<const char*>({"", "a", "A", "b", "ab", "Icon", "bIcon", "page", "Zeta"}); }
TWIN(names) {
    soundLists({0xAA5A5C, 0xAA5A6A, 0xAA5AAB, 0xAA5AC8, 0xAA5ADF, 0xAA5AEC, 0xAAA12D, 0xAAA13F, 0xAAA236, 0xAAA2D3, 0xAAA2E5, 0xAAA3A5, 0xAAA3C0}); unreached(0xAAA15F, "a text of one character has a block");
    unreached(0xAAA351, "the end that is compared was cut as long as the ending"); unreached(0xAAA366, "both are as long as each other here, so neither is empty alone");
    start(); const u32 w = plain(), a = arena(4), b = arena(4); std::vector<u32> children; for (u32 i = number(9); i; --i) { const u32 c = plain(), node = arena(0x60); putString(nameOfWidget(c), name()); const char* own = name(); putString(node + 0x54, *own || chance(0.3f) ? own : "b"); m32(c + 0x4C) = node; children.push_back(c); }
    putList(w + 0x64, children); m32(a) = plain(); m32(b) = plain(); putString(nameOfWidget(m32(a)), name()); putString(nameOfWidget(m32(b)), name());
    both({0xAA7810, "nameBefore", 2, Pops::All, Gives::Al}, 0, 0, {a, b});
    callee(0xAA4E00, {"sort", "i i i b", 2, Gives::Nothing}); const u32 list = arena(16); fill(list, 16); both({0xAA5A00, "childrenByName", 0, Pops::All, Gives::Eax}, list, w, {});
    slot(27, {"widget.describe", "i x p8", 1, Gives::Nothing, [](Cpu& c, Answer&) { hear(argument(c, 0)); }}); both({0xAAA0F0, "describeChildren", 1, Pops::All, Gives::Nothing}, w, 0, {newString(someText())});
    const char* ending = name(); bool emptyMeets = false; if (!*ending) for (u32 c : children) emptyMeets |= m32(m32(c + 0x4C) + 0x54) == 0;
    if (emptyMeets) { const u32 e = newString(""); oursAlone({0xAAA2B0, "findByEnding", 1, Pops::All, Gives::Eax}, w, {e}, [=](u32 r) { expect(r == children[0], "an empty ending fits the first child; the exe reads the text of an empty name, which is none"); }); }
    else both({0xAAA2B0, "findByEnding", 1, Pops::All, Gives::Eax}, w, 0, {newString(ending)});
}
TWIN(kindOfKey) {
    start(); textOfExe(0xCE7890, "_"); struct { u32 at; const char* text; } const names[] = {{0xCE8EC8, "Icon"}, {0xCEC778, "Text"}, {0xD05680, "Group"}, {0xD5BE04, "Progbar"}, {0xD5BDFC, "Line"}, {0xD5BDF0, "Scrollbar"}, {0xD5BDE8, "Grid"}, {0xD5BDE0, "Model"}, {0xCEBB64, "Movie"},
        {0xD5BDD8, "Listbox"}, {0xD5BDCC, "AnimIcon"}, {0xD5BDC4, "Curve"}, {0xCEA3FC, "Sound"}, {0xD5BDBC, "Button"}, {0xD5BDB4, "ClipBox"}, {0xD5BDAC, "Section"}, {0xD5BDA0, "FrameBox"}}; for (const auto& n : names) textOfExe(n.at, n.text);
    const std::string kind = oneOf<const char*>({"Icon", "Text", "Group", "Progbar", "Line", "Scrollbar", "Grid", "Model", "Movie", "Listbox", "AnimIcon", "Curve", "Sound", "Button", "ClipBox", "Section", "FrameBox", "Layer", "icon", "TEXTS", "", "", "", "gRid"});
    both({0xAA2490, "kindOfKey", 0, Pops::All, Gives::Eax}, newString((std::string(oneOf<const char*>({"", "page_", "a_b_", "_", "Icon_", "page."})) + kind).c_str()), 0, {});
}
TWIN(findByPath) {
    unreached(0x8C8CDA, "a dot was put behind the path: there is one"); unreached(0x8C8E0C, "each name that is left has a dot behind it"); unreached(0x8C8C7E, "a text of one character has a block"); unreached(0x8C8F5A, "nothing is left of the path here, so it has no block");
    start(); callee(0xAA3140, {"gui.findPage", "i x p8", 1, Gives::Eax, [page = chance(0.8f) ? plain() : 0](Cpu& c, Answer& r) { hear(argument(c, 0)); r.eax = page; }}); const u32 manager = arena(4); callee(0x4C12B0, {"guiManager", "x x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = manager; }, Pops::All, false});
    const u32 left = arena(4), child = plain(); m32(left) = oneOf<u32>({9, 9, 9, 1, 2}); callee(0xAA7E00, {"widget.findChild", "i x p8 b", 2, Gives::Eax, [=](Cpu& c, Answer& r) { hear(argument(c, 0)); r.eax = --m32(left) ? child : 0; }});
    both({0x8C8C20, "findByPath", 0, Pops::All, Gives::Eax}, newString(oneOf<const char*>({"", "page", "page.icon", "page.group.a", "a..b", ".", "a.", ".x", "page.group.group.group.group.text"})), 0, {});
}
TWIN(pointer) {
    start(); through(0xAA6750); const u32 w = plain(), parent = plain(); m32(w + 0x70) = m32(parent + 0x70) = 0; const float left = real(0, 0.5f), top = real(0, 0.5f), wide = real(0, 0.5f), high = real(0, 0.5f); mf(w + 0xC) = left; mf(w + 0x10) = top; mf(w + 0x20) = wide; mf(w + 0x24) = high; mf(w + 0x18) = oneOf({0.0f, 0.5f, real(0, 1)}); mf(w + 0x1C) = oneOf({0.0f, 1.0f, real(0, 1)});
    const float x = left - mf(w + 0x18) * wide, y = top - mf(w + 0x1C) * high; mf(0xF8BC74) = oneOf({x, x + wide, x + wide * 0.5f, x + wide * 0.5f, std::nextafter(x, -9.0f), std::nextafter(x + wide, 9.0f), std::nanf("")}); mf(0xF8BC78) = oneOf({y, y + high, y + high * 0.5f, y + high * 0.5f, std::nextafter(y, -9.0f), std::nextafter(y + high, 9.0f)});
    const float more = oneOf({0.0f, 0.0f, 0.01f}); slot(25, {"widget.widen", "i x p4 p4 p4 p4", 4, Gives::Nothing, [=](Cpu& c, Answer&) { mf(argument(c, 0)) -= more; mf(argument(c, 1)) -= more; mf(argument(c, 2)) += more; mf(argument(c, 3)) += more; }});
    both({0xAA6A40, "pointerIsOver", 0, Pops::All, Gives::Al}, w, 0, {});
}
TWIN(measure) {
    start(); const u32 w = plain(), size = arena(8), place = arena(8), margin = arena(8); if (chance(0.8f)) m32(w + 0x60) = 3; m32(w + 0x100) = number(4); m32(w + 0x104) = number(4); mf(margin) = real(-1, 1); mf(margin + 4) = real(-1, 1);
    callee(0xAB6BD0, {"text.height", "i x", 0, Gives::Float, [h = real(0, 1)](Cpu&, Answer& r) { r.st0 = h; }});
    both({0xAC06C0, "measureWithMargin", 3, Pops::All, Gives::Nothing}, w, size, {place, margin, bits(oneOf({0.0f, -0.0f, real(0, 2)}))});
}
