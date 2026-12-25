// checkpoint_classes_test.cpp - "Continue" with a checkpoint whose swapped pair of classes (__unlockFrom, __unlockTo) is none or a wrong number: generated_menu/xmenu588640e_01.cpp 592640.
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_menu/xmenu588640e_01.cpp"
#include "../../own/gui_call.cpp"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static u32 classes; static int from, to, played;
TEST("a checkpoint whose classes to swap are no classes") {
    guest_test::lenient = true; namespace m = game::xmenu588640e; word(v::theGame) = block(0x3000); classes = block(0x4100);
    stub(fn::mission::unitClasses, [](Cpu& c) { answer(c, classes); }); stub(fn::other::BSP_ProfileCheckpointMap_GetCopy, [](Cpu& c) { word(arg(c, 0) + 4) = u32(from); word(arg(c, 0) + 8) = u32(to); answer(c, arg(c, 0)); }); stub(fn::script::BSP_MainMenu_PlaySelectedMission, [](Cpu&) { ++played; });
    const auto go = [](int a, int b) { from = a; to = b; for (const u32 at : {0xCu, 0x4010u}) word(classes + at) = 0x55; played = 0; m::MainMenu_OnPlayMissionPromptResult(::game::pointer<m::MainMenu>(block(0x400)), 0, 1); CHECK(played == 1); CHECK(word(classes + 0xC) == 0x55); CHECK(word(classes + 0x4010) == 0x55); };
    const auto there = [](u32 n) { return word(classes + 0x10 + 4 * n); }; const auto back = [](u32 n) { return word(classes + 0x2010 + 4 * n); };
    go(3, 7); CHECK(there(3) == 7); CHECK(back(7) == 3); CHECK(there(7) == 7);
    for (const auto& [a, b] : {std::pair{-1, -1}, {-1, 5}, {5, -1}, {2048, 5}, {5, 2048}, {100000, 5}}) { go(a, b); for (u32 n = 0; n < 2048; ++n) if (there(n) != n || back(n) != n) { CHECK(!"a list was changed"); break; } }
}
