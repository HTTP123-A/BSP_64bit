// index_buffer_test.cpp - a model file that asks for an index buffer the graphics card does not give: anim_cpp/mesh.h readIndices (B93AA0).
// flags: -iquote../game/animation -I../game/ui/gui/support_rings
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../../../game/ui/gui/gui_abi.h"
#include "../../own/gui_call.cpp"
#include "../../../../game/animation/anim_cpp/mesh.h"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static u32 room, given; static int readTo, unlocked, skipped;
TEST("a card without room for the indices") {
    guest_test::lenient = true; const u32 stream = block(0x40), table = block(0x40), device = block(0x40), deviceTable = block(0x80); word(stream) = table; for (u32 i = 0; i < 16; ++i) word(table + 4 * i) = 0x100 + i; word(device) = deviceTable; word(deviceTable + 0x60) = 0x120; word(u32(anim::game::kRenderDevice)) = device;
    stub(0x120, [=](Cpu& c) { answer(c, stream); }); stub(0x103, [](Cpu& c) { answer(c, room); }); stub(0x104, [](Cpu&) { ++unlocked; }); stub(fn::scene::fileReadCount, [](Cpu& c) { answer(c, given++ ? 0x65 : 12); }); stub(fn::scene::fileSkip, [](Cpu&) { ++skipped; });
    stub(fn::scene::readBytes, [](Cpu& c) { ++readTo; CHECK(arg(c, 0) == room); CHECK(arg(c, 1) == 24); *x32::gp<u8>(arg(c, 0) + arg(c, 1) - 1) = 1; });
    for (const u32 place : {block(24), 0u}) { room = place; given = 0; readTo = unlocked = skipped = guest_test::logged = 0; anim::mesh::readIndices(x32::gp<anim::Mesh>(block(0x200)), x32::gp<anim::mesh::NodeHandle>(block(4))); CHECK(readTo == (place ? 1 : 0)); CHECK(unlocked == readTo); CHECK(skipped == 1 - readTo); CHECK(guest_test::logged == 1 - readTo); }
}
