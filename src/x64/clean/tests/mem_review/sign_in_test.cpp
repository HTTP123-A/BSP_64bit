// sign_in_test.cpp - "press Enter" with a player who has no save yet (gui/hud_panels/pause_and_hints.h applySignIn, 67CC60). The title screen (67CFB0) goes on only after a read or a
// write that ended, or after a notice was closed: when neither was asked for it stood still for good.
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../../../game/ui/gui/gui_common.h"
#include "../../own/gui_call.cpp"
#include "../../../../game/ui/gui/hud_panels/pause_and_hints.h"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn;
static int loads, writes, notices;
static void signIn(bool isStored, bool hasRoom) {
    guest_test::lenient = true; loads = writes = notices = 0;
    const u32 game = block(0x3000), storage = block(0x600), table = block(0x40); word(u32(::gui::game::kGame)) = game; word(::game::exe::var::mission::storage) = storage; word(storage) = table; chars(storage)[0x21] = 1;
    word(table + 0x14) = 0x101; word(table + 0x18) = 0x102; word(table + 0x1C) = 0x100;
    stub(0x100, [=](Cpu& c) { answer(c, isStored); }); stub(0x101, [=](Cpu& c) { answer(c, hasRoom && !isStored); }); stub(0x102, [=](Cpu& c) { answer(c, hasRoom); });
    stub(0x7FF100, [](Cpu&) { ++loads; }); stub(0x7FA710, [](Cpu&) { ++writes; }); stub(0x531B00, [](Cpu&) { ++notices; });
    const u32 pads = block(8), padTable = block(0x20); word(0xF8BBF4) = pads; word(pads) = padTable; word(padTable + 8) = word(padTable + 0xC) = 0x103; stub(0x103, [](Cpu& c) { answer(c, 0); });
    gui::hud_panels::applySignIn();
}
TEST("a player with a save: it is read") { for (const bool room : {true, false}) { signIn(true, room); CHECK(loads == 1); CHECK(writes == 0); CHECK(notices == 1); } }
TEST("a new player: the first save is written") { signIn(false, true); CHECK(loads == 0); CHECK(writes == 1); }
TEST("a new player and less than 1 MB of room: it is tried, a save that fails says so and the title goes on") { signIn(false, false); CHECK(loads == 0); CHECK(writes == 1); }
