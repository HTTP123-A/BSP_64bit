// squadron_type_test.cpp - a squadron of a scene, a preset or an own mission without Type or with one that is no class (4F0AD0): it is left out before it is made.
#include "guest_test.h"
#include "../../own/generated_planes/xplanes4f0ad0e_01.cpp"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static u32 type, klass; static int made, placed;
TEST("a squadron whose Type is no class") {
    guest_test::lenient = true; const u32 squadron = block(0x414), table = block(0x400), game = block(0x3000), pool = block(0x20), poolTable = block(0x20), row = block(0x20); word(v::theGame) = game;
    word(squadron) = table; word(table + 4 * 38) = 0x100; stub(0x100, [](Cpu&) { ++placed; }); word(pool + 4) = poolTable; word(poolTable + 4 * 4) = 0x101; stub(0x101, [](Cpu& c) { answer(c, 0); }); word(row + 0xC) = 45;
    stub(fn::scenePropertyBag::find, [](Cpu& c) { answer(c, type); }); stub(fn::unitClass::byNumber, [](Cpu& c) { CHECK(c.ecx == 45); answer(c, klass); }); stub(fn::planes::makeSquadron, [=](Cpu& c) { ++made; answer(c, squadron); });
    stub(fn::app::BSP_FrameJobPool_GetSingleton, [=](Cpu& c) { answer(c, pool); }); stub(fn::memory::takeBytes, [](Cpu& c) { answer(c, block(arg(c, 0))); });
    for (const auto [t, k, wanted] : {std::tuple{row, block(0x800), squadron}, {row, 0u, 0u}, {0u, 0u, 0u}}) { type = t; klass = k; made = placed = guest_test::logged = 0;
        CHECK(::game::addressOf(game::xplanes4f0ad0e::SceneUnit_CreatePlaneSquadronGen(0, 0, 0, ::game::pointer<game::xplanes4f0ad0e::ScenePropertyBag>(block(0x40)), 0)) == wanted); CHECK(made == (wanted ? 1 : 0)); CHECK(placed == made); CHECK(guest_test::logged == (wanted ? 0 : 1)); }
}
