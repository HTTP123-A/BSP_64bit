// player_steps_test.cpp - the steps "screen", "row" and "prompt" of the Linux input script (linux/boot/player_steps.h): the row of a list as the game
// keeps it, a list that is not there / being built / broken, a question of the seven slots, the key towards the wanted row.
#include "guest_test.h"
#include "../../linux/boot/player_steps.h"
static u32 rd(u32 p) { return word(p); }
static u32 list(u32 n, s32 selected) {                                     // a GuiListbox with n rows
    const u32 a = block(0x158), end = block(12); word(a + 0x100) = end; word(a + 0x104) = n; word(end) = word(end + 4) = end; word(a + 0x108) = a + 0xFC; word(a + 0x10C) = end;
    for (u32 k = 0; k < n; ++k) { const u32 e = block(12), last = word(end + 4); word(last) = e; word(e) = end; word(e + 4) = last; word(end + 4) = e; if ((s32)k == selected) word(a + 0x10C) = e; }
    return a;
}
TEST("the selected row of a list") {
    for (const u32 n : {1u, 4u, 13u}) for (s32 k = -1; k < (s32)n; ++k) { const player::Rows r = player::rows(rd, list(n, k)); CHECK(r.ok()); CHECK(r.count == (s32)n); CHECK(r.selected == k); }
}
TEST("no list, an empty one, one being built") {
    CHECK(!player::rows(rd, 0).ok()); CHECK(!player::rows(rd, 0xCDCDCDCD).ok()); CHECK(!player::rows(rd, list(0, -1)).ok());
    const u32 half = list(3, 0); word(half + 0x104) = 4; CHECK(!player::rows(rd, half).ok());
    const u32 cut = list(3, 0); word(word(word(cut + 0x100))) = 0; CHECK(!player::rows(rd, cut).ok());
    const u32 ring = list(3, 0), first = word(word(ring + 0x100)); word(first) = first; CHECK(!player::rows(rd, ring).ok());
}
TEST("the lists of the menus") {
    const u32 front = block(0x80), menu = block(0x1C0), options = block(0x44), page = block(0x8C), inGame = block(0x100), pause = block(0x140);
    word(player::kFrontEnd) = 0; CHECK(!player::listOf(rd, "main"));
    word(player::kFrontEnd) = front; word(front + 0x58) = menu; word(menu + 0x1B8) = 0x1110; word(player::kOptions) = options; word(options + 0x40) = page;
    word(page + 0x84) = 0x2220; word(page + 0x88) = 0x3330; word(player::kInGame) = inGame; word(inGame + 0xD8) = pause; word(pause + 0x13C) = 0x4440;
    for (const char* l : {"main", "options", "page", "pause"}) CHECK(!player::listOf(rd, l));    // nothing is open yet
    word(page + 4) = 0x101; CHECK(player::listOf(rd, "options") == 0x2220); CHECK(player::listOf(rd, "page") == 0x3330);
    word(menu + 4) = word(pause + 4) = 0x101; CHECK(!player::listOf(rd, "main")); CHECK(!player::listOf(rd, "pause"));     // the Options lie over them
    word(page + 4) = 0x100; CHECK(!player::listOf(rd, "options"));
    CHECK(player::listOf(rd, "main") == 0x1110); CHECK(player::listOf(rd, "pause") == 0x4440);
    word(player::kMenuState) = 2; word(player::kOptionsPage) = 3; CHECK(player::pageOf(rd, "main") == 2); CHECK(player::pageOf(rd, "options") == 3);
}
TEST("back at a page") {
    const u32 front = block(0x80), menu = block(0x1C0), options = block(0x44), page = block(0x8C); word(player::kFrontEnd) = front; word(front + 0x58) = menu; word(menu + 4) = 1; word(menu + 0x1B8) = list(4, 0);
    word(player::kOptions) = options; word(options + 0x40) = page; word(page + 0x84) = list(9, 0); word(page + 0x88) = list(0, -1); word(player::kMenuState) = 1; word(player::kOptionsPage) = 0;
    CHECK(player::standsAt(rd, "main", 1)); CHECK(!player::standsAt(rd, "main", 2)); CHECK(!player::standsAt(rd, "options", 0));
    word(page + 4) = 1; CHECK(!player::standsAt(rd, "main", 1)); CHECK(player::standsAt(rd, "options", 0));
    word(player::kOptionsPage) = 3; CHECK(!player::standsAt(rd, "options", 3)); word(page + 0x88) = list(13, 0); CHECK(player::standsAt(rd, "options", 3));
}
TEST("a question on the screen") {
    const u32 screen = block(0x290); word(player::kPrompt) = 0; CHECK(!player::asked(rd)); word(player::kPrompt) = screen; CHECK(!player::asked(rd)); word(screen + 0x24) = 0x5550; CHECK(!player::listOf(rd, "prompt"));
    for (u32 slot = 0; slot < 7; ++slot) { word(screen + 0x60 + slot * 0x48 + 8) = 1; CHECK(player::asked(rd)); CHECK(player::listOf(rd, "prompt") == 0x5550); word(screen + 0x60 + slot * 0x48 + 8) = 0; }
}
TEST("the key towards a row") {
    const player::Rows two{2, 1}, five{5, 3};
    CHECK(player::rowWanted("yes", two) == 0); CHECK(player::rowWanted("no", two) == 1); CHECK(player::rowWanted("-1", five) == 4); CHECK(player::rowWanted("3", five) == 3);
    CHECK(std::string(player::towards("prompt", two, 0)) == "Left"); CHECK(!*player::towards("prompt", two, 1)); CHECK(std::string(player::towards("page", five, 4)) == "Down"); CHECK(std::string(player::towards("pause", five, 0)) == "Up");
}
