// dogfight_test.cpp - Order(squadron, "dogfight", target) with a target that is no plane and no squadron, or a plane that belongs to none (9AB570, 9AB490).
#include "guest_test.h"
#define rows rows2
#define installed installed2
#include "../../own/generated_ai/xai9a9c80e_01.cpp"
#undef rows
#undef installed
#include "../../own/generated_ai/xai9ab500e_01.cpp"
namespace fn = ::game::exe::fn;
static u32 kind, fought;
TEST("a dogfight against a ship") {
    guest_test::lenient = true; const u32 target = block(0xA00), squadron = block(0x400), table = block(0x100); word(target) = table; word(table + 4 * 23) = 0x100; stub(0x100, [](Cpu& c) { answer(c, arg(c, 0) == kind); });
    stub(fn::memory::takeBytes, [](Cpu& c) { answer(c, block(arg(c, 0))); }); stub(fn::ai::BSP_BotTaskDogfight_Construct, [](Cpu& c) { fought = arg(c, 1); answer(c, c.ecx); });
    for (const auto [k, home, wanted] : {std::tuple{15u, squadron, squadron}, {15u, 0u, 0u}, {24u, 0u, target}, {6u, squadron, 0u}}) { kind = k; word(target + 0x9D4) = home; fought = 0; const u32 task = game::callRegisters<u32>(fn::ai::BSP_BotTask_MakeDogfight, 0, target); CHECK((task != 0) == (wanted != 0)); CHECK(fought == wanted); }
}
