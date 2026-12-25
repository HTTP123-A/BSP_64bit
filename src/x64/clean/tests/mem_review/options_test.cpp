// options_test.cpp - options.txt and the options of a profile with numbers that no text and no table has: mission/settings_choices.h, generated_save/xsave8d64a0y_01.cpp (8D8190), mission/settings.cpp.
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_save/xsave8d64a0y_01.cpp"
#include "../../own/mission/settings.cpp"
void mission::Settings::leaveOutWhatTheCardCannot() {}
namespace game::binding { bool enabled(float) { return false; } }
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static void choices(u32 s, s32 a, s32 b, s32 c, s32 d) { word(s + 0xC) = u32(a); word(s + 0x54) = u32(b); word(s + 0x68) = u32(c); word(s + 0x90) = u32(d); }
static bool are(u32 s, s32 a, s32 b, s32 c, s32 d) { return s32(word(s + 0xC)) == a && s32(word(s + 0x54)) == b && s32(word(s + 0x68)) == c && s32(word(s + 0x90)) == d; }
TEST("an option that is none of the three") {
    const u32 s = block(0x120); choices(s, 0, 1, 2, 1); mission::keepChoices(s); CHECK(are(s, 0, 1, 2, 1)); CHECK(guest_test::logged == 0); choices(s, -1, 100000, 3, s32(0x80000000)); mission::keepChoices(s); CHECK(are(s, 0, 2, 2, 0)); CHECK(guest_test::logged == 4);
}
TEST("options.txt is read before the picture is made") {
    guest_test::lenient = true; static const u32 s = block(0x120), room = block(0x100), renderer = block(0x100); choices(s, 1, 100000, -5, 1); word(v::mission::renderer) = renderer; const u32 t = block(0x200); word(renderer) = t; word(t + 65 * 4) = 0x00F10000; stub(0x00F10000, [](Cpu& c) { answer(c, room); }); word(room + 0x28) = 0x300;
    const u32 list = block(8), samples = block(8); word(v::mission::antialiasList) = samples; word(v::mission::antialiasList + 4) = 1; (void)list; Cpu& c = *x32::cur(); const u32 esp = c.esp; c.esp -= 4; c.ecx = s; c.ebx = block(0x100); x32::call(c, fn::other::BSP_GameSettings_Load); c.esp = esp; CHECK(are(s, 1, 2, 0, 1));
}
TEST("the options of a profile") {
    guest_test::lenient = true; static const u32 s = block(0x200), archive = block(0x100), room = block(0x100), renderer = block(0x100); choices(s, 77, 100000, -5, 1); word(v::mission::renderer) = renderer; const u32 t = block(0x200); word(renderer) = t; const u32 t2 = block(0x200); word(archive) = t2; for (u32 i = 0; i < 0x200; i += 4) word(t + i) = 0x00F10000, word(t2 + i) = 0x00F10008; stub(0x00F10000, [](Cpu& c) { answer(c, room); }); word(room + 0x28) = 0x300;
    word(v::theGame) = block(0x2300); chars(v::data::gamepadPresent)[0] = 1; ::game::call(0x8D6DC0, s, {archive}); CHECK(s32(word(s + 0xC)) >= 0 && word(s + 0xC) <= 2); CHECK(word(s + 0x54) == 2); CHECK(word(s + 0x68) == 0);
}
