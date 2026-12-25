// elevator_save_test.cpp - a carrier is written into a save while a plane stands on its lift (scd_port.h 6FBFD0): the copy of the lift's watcher goes to
// 6CEAD0 by value, which ends it there. The plane must not keep the address of a copy on the stack: it writes there when it dies. With the real
// registry (own/shared/observers.cpp), the real copy, writer and end of a watcher (xshared6bb4f0e).
#define GUEST_TEST_WITHOUT_TEXT
#include "guest_env.h"
#include "../../own/shared/observers.cpp"
#include "../../own/generated_mixed/xshared6bb4f0e_01.cpp"
#include "../../../../game/world/scene_data/src/scd_port.h"
namespace game { void enter(Lock& lock) { ++lock.depth; } void leave(Lock& lock) { --lock.depth; } }
namespace fn = ::game::exe::fn;
static u32 plane, lift, writer, written;
static int refsEnded;
static void ground() {
    const u32 owner = block(8), lock = block(0x20); word(owner + 4) = lock;
    stub(fn::shared::lockOfLinks, [owner](Cpu& c) { answer(c, owner); });
    plane = block(0x40); lift = block(0x60); writer = block(8); written = 0; refsEnded = 0;
    const u32 table = block(0x20); word(writer) = table; word(table + 0xC) = 0x303;
    stub(0x303, [](Cpu& c) { if (arg(c, 2) == 4) written = arg(c, 3); });       // kind 4 = a link to an entity
    stub(fn::files::BSP_ArchiveWriterRef_Destroy, [](Cpu&) { ++refsEnded; });
    word(lift + 0x20 + 0x14) = plane;
}
TEST("the copy of the watcher is off the plane's list when the lift is written") {
    ground();
    GuestEnv<scd::CallRet> e; const u32 esp = x32::cur()->esp;
    scd::elevator_write_state_6fbfd0(e, lift, word(writer), 0, writer);
    CHECK(written == plane); CHECK(refsEnded == 1); CHECK(x32::cur()->esp == esp);
    CHECK(game::observers::count(game::pointer<void>(plane)) == 0);
}
TEST("a lift without a plane is written as before") {
    ground(); word(lift + 0x20 + 0x14) = 0; written = 99; GuestEnv<scd::CallRet> e;
    scd::elevator_write_state_6fbfd0(e, lift, word(writer), 0, writer);
    CHECK(written == 0); CHECK(refsEnded == 1);
}
