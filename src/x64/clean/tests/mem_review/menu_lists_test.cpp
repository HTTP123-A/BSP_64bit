// menu_lists_test.cpp - lists and lines of the menus that are longer than the place made for them: a line of Credits.lua as a printf format
// (menu/format_wide.cpp), more kinds of units than the order of battle page has arrows for (menu/order_of_battle.cpp), a drawn path of more than
// 8 legs on the map (xmenu5a6ad0e, 5A7550), the order of battle list built a second time (Back on the page behind it). (gen_src)
#define GUEST_TEST_WITHOUT_TEXT
#include "guest_test.h"
#include <vector>
#include "../../own/shared/strings.cpp"
#include "../../own/menu/format_wide.cpp"
#include "../../own/menu/order_of_battle.cpp"
#include "../../own/generated_menu/xmenu506660e_01.cpp"
#include "../../own/generated_menu/xmenu5a6ad0e_01.cpp"
namespace ultra { int IniInt(const char*, const char*, int d) { return d; } }
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static u32 wide(const std::u16string& s) { const u32 a = block(u32(s.size() + 1) * 2); std::memcpy(&word(a), s.data(), s.size() * 2); return a; }
static std::u16string line(const std::u16string& format) {
    const u32 to = block(1026 * 2); game::call(fn::other::BSP_CreditsScreen_FormatWide, 0, {to, wide(format), 8482u}); return reinterpret_cast<const char16_t*>(uintptr_t(to));
}
TEST("a line of the credits is text") {
    CHECK(line(u"Havok%c Physics") == u"Havok\u2122 Physics"); CHECK(line(u"100%% %s and %n %d") == u"100% %s and %n %d"); CHECK(line(u"end%") == u"end%");
    CHECK(line(std::u16string(3000, u'x')).size() == 1025);
}
static u32 records(u32 field, u32 n) { const u32 a = block(n * 44 + 4); word(field) = a; word(field + 4) = word(field + 8) = a + n * 44; return a; }
TEST("more kinds of units than the page has arrows for") {
    static u32 ended; ended = 0; stub(fn::other::TMPL_Rec2C_DestroyRange_005052b0, [](Cpu& c) { ended += (c.edx - c.ecx) / 44; });
    const u32 screen = block(0x5D0); for (const u32 n : {0u, 1u, 40u, 41u, 63u}) {
        ended = 0; const u32 a = records(screen + 0x460, n), b = records(screen + 0x470, n); menu::order_of_battle::afterOpen(screen); menu::order_of_battle::afterUnlocks(screen);
        const u32 kept = std::min(n, 40u); CHECK(word(screen + 0x460) == a); CHECK(word(screen + 0x464) == a + kept * 44); CHECK(word(screen + 0x474) == b + kept * 44); CHECK(ended == 2 * (n - kept));
    }
}
TEST("a drawn path with more than 8 legs") {
    static u32 shown, points; const u32 table = block(0x100); for (u32 i = 0; i < 40; ++i) word(table + i * 4) = 0x100 + i; stub(0x100 + 13, [](Cpu& c) { shown += arg(c, 0); }); stub(0x100 + 20, [](Cpu&) {});
    const auto widget = [=] { const u32 w = block(0x40); word(w) = table; return w; }; stub(fn::planes::countPoints, [](Cpu&c) { answer(c, points); });
    stub(fn::border::isFarOutside, [](Cpu& c) { answer(c, 0); }); stub(fn::hud::BSP_GuiCurve_ClearPoints, [](Cpu& c) { reads(c.ecx); }); stub(fn::hud::BSP_GuiCurve_AddPoint, [](Cpu& c) { reads(c.ecx); }); stub(fn::hud::BSP_GuiCurve_RebuildControlPoints, [](Cpu& c) { reads(c.ecx); }); stub(fn::render::BSP_GuiCurve_SetTexture, [](Cpu& c) { reads(c.ecx); });
    stub(fn::effect::appendMuzzle, [](Cpu& c) { const u32 l = c.ecx; if (!word(l + 4)) { word(l + 4) = word(l + 8) = take(40 * 12); word(l + 12) = word(l + 4) + 40 * 12; } std::memcpy(&word(word(l + 8)), &word(arg(c, 0)), 12); word(l + 8) += 12; }); stub(fn::ship::deleteSlot, [](Cpu& c) { give(arg(c, 0)); });
    word(v::theGame) = block(0x1000); word(0xE08884) = guest_test::text("line"); const u32 map = block(0x5D0), from = block(12); for (const u32 o : {0x30u, 0x34u, 0x5CCu}) word(map + o) = 0x3F800000;
    for (const u32 n : {0u, 3u, 8u, 9u, 20u}) {
        points = n; shown = 0; const u32 arrow = block(8 + 8 * 4), path = block(12), list = block(n * 12 + 4); word(arrow + 4) = widget(); for (u32 i = 0; i < 8; ++i) word(arrow + 8 + 4 * i) = widget(); word(path + 4) = list; word(path + 8) = list + n * 12;
        game::xmenu5a6ad0e::HudMapArrowWidget_SetWaypointPath(arrow, ::game::pointer<game::xmenu5a6ad0e::Object_25>(map), ::game::pointer<game::Vec3>(from), ::game::pointer<game::xmenu5a6ad0e::Object_26>(path), 0, 1, 0); CHECK(shown == std::min(n, 8u));
    }
}
// the unit selection page: Accept opens the page behind it, Back there (514FB0) builds the list again (506660) with new row widgets
static u32 table, screenAt, listAt;
static u32 picture(float y) { const u32 w = take(0x200); word(w) = table; std::memcpy(&word(w + 0x10), &y, 4); word(w + 0x100) = 1; return w; }
static float& heightOf(u32 w) { return *reinterpret_cast<float*>(uintptr_t(w + 0x10)); }
static bool& shownOf(u32 w) { return *reinterpret_cast<bool*>(uintptr_t(w + 0x100)); }
static std::vector<u32> rowsNow() { std::vector<u32> r; const u32 head = word(listAt + 0x100); for (u32 n = word(head); n != head; n = word(n)) r.push_back(word(n + 8)); return r; }
TEST("the order of battle list stands in its panel, also when it is built again") {
    table = block(0x100); for (u32 i = 0; i < 40; ++i) word(table + i * 4) = 0x200 + i;
    stub(0x200 + 13, [](Cpu& c) { if (c.ecx != listAt) shownOf(c.ecx) = arg(c, 0) & 0xFF; }); stub(0x200 + 14, [](Cpu& c) { answer(c, shownOf(c.ecx)); }); stub(0x200 + 23, [](Cpu& c) { reads(c.ecx); answer(c, 0); });
    screenAt = block(0x5D0); listAt = block(0x200); word(listAt) = table; word(screenAt + 0xB8) = listAt;
    const u32 head = block(12); word(head) = word(head + 4) = head; word(listAt + 0x100) = head; for (u32 t = 0; t < 3; ++t) word(screenAt + 0x128 + 4 * t) = picture(0.0f);
    const u32 kinds = records(screenAt + 0x460, 26); for (u32 i = 0; i < 26; ++i) word(kinds + i * 44 + 40) = i < 6 ? 2 : 3;
    stub(fn::hud::BSP_GuiListbox_ClearRows, [](Cpu&) { const u32 h = word(listAt + 0x100); for (const u32 w : rowsNow()) give(w); word(h) = word(h + 4) = h; });
    stub(fn::other::fn_442190, [](Cpu& c) { const u32 l = c.ecx; if (!word(l + 4)) { word(l + 4) = word(l + 8) = take(40 * 4); word(l + 12) = word(l + 4) + 40 * 4; } word(word(l + 8)) = word(arg(c, 0)); word(l + 8) += 4; });
    stub(fn::other::BSP_TacticalLibraryScreen_FillOrderOfBattleRow, [](Cpu&) {
        const u32 h = word(listAt + 0x100), n = block(12), last = word(h + 4); word(n) = h; word(n + 4) = last; word(n + 8) = picture(0.25f + 0.0344f * float(rowsNow().size())); word(last) = n; word(h + 4) = n; });
    stub(fn::hud::BSP_GuiListbox_ScrollToItem, [](Cpu&) {}); stub(fn::render::BSP_GuiListbox_ResetHighlight, [](Cpu&) {}); stub(fn::listbox::selectedRow, [](Cpu& c) { answer(c, 0); });
    stub(fn::other::STL_inst_00a9be00, [](Cpu& c) { answer(c, rowsNow().at(arg(c, 0))); }); stub(fn::widget::findChild, [](Cpu& c) { reads(c.ecx); answer(c, c.ecx); });
    stub(fn::widget::place, [](Cpu& c) { const u32 to = arg(c, 0); word(to) = word(to + 8) = 0; word(to + 4) = word(c.ecx + 0x10); answer(c, to); });
    stub(fn::hud::BSP_GuiWidget_GetLocalPosition, [](Cpu& c) { answer(c, c.ecx + 0xC); }); stub(fn::hud::BSP_GuiWidget_SetLocalY, [](Cpu& c) { word(c.ecx + 0x10) = arg(c, 0); });
    stub(fn::widget::setPlace, [](Cpu& c) { word(c.ecx + 0x10) = word(arg(c, 0) + 4); }); stub(fn::ship::deleteSlot, [](Cpu& c) { give(arg(c, 0)); });
    for (int built = 0; built < 3; ++built) {
        game::call(fn::other::BSP_TacticalLibraryScreen_BuildOrderOfBattleList, screenAt);
        const std::vector<u32> rows = rowsNow(); CHECK(rows.size() == 26); CHECK(shownOf(rows[0])); int shown = 0;
        for (const u32 w : rows) if (shownOf(w)) { ++shown; CHECK(heightOf(w) > 0.183f); CHECK(heightOf(w) < 0.815f); }
        CHECK(shown > 15); CHECK(shown < 26);
    }
}
