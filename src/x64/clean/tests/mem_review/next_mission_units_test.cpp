// next_mission_units_test.cpp - what our own tables remember by the address of a unit or a gun ends with the mission (see next_mission_test.cpp).
// The real teardown (4DA780) runs up to the call behind the end of the world.
#include "guest_test.h"
#include "../../own/generated_network/h4da780_01.cpp"
#include "../../own/fx/hull_decals.cpp"
namespace ultra {
int IniInt(const char*, const char*, int absent) { return absent; }
float IniFloat(const char*, const char*, float absent) { return absent; }
}
namespace fn = ::game::exe::fn;
static const void* at_(u32 a) { return reinterpret_cast<const void*>(uintptr_t(a)); }
// Game_TeardownSessionState; `then` is asked at the first call behind Game_DestroyWorld, and the test ends there
static void teardown(void (*then)()) {
    guest_test::lenient = true;
    static bool ended = false;
    static void (*check)(); check = then;
    using Game = ::game::h4da780::Game;
    const u32 game = block(0x9000), sounds = block(0x100), table = block(16), tree = block(32), tree2 = block(32), next = block(32);
    Game* const g = reinterpret_cast<Game*>(uintptr_t(game));
    g->state = 13;
    word(sounds) = table; word(table + 4) = 0x00401234;                    // the virtual call of the sounds
    stub(0x00401234, [](Cpu& c) { c.esp += 16; });
    word(::game::exe::var::mission::sounds) = sounds;
    word(tree + 4) = next; x32::m8(next + 17) = 1;                         // two empty trees
    g->field_5B0.field_4 = tree;
    word(tree2 + 4) = next;
    word(u32(uintptr_t(&g->field_5BC)) + 4) = tree2;
    stub(fn::other::BSP_Game_DestroyWorld, [](Cpu&) { ended = true; });
    stub(fn::mission::clearUnitLinks, [](Cpu&) {
        CHECK(ended);
        check();
        fflush(stdout); _Exit(guest_test::failed != 0);
    });
    Cpu& c = *x32::cur();
    c.ecx = game;
    x32::call(c, 0x4DA780);
    CHECK(!"the teardown did not come to the end of the world");
}
TEST("a ship of the next mission does not fire the shells chosen for the ship that lay there") {
    shell_kinds::choose(at_(0x5000), shell_kinds::kHE);
    shell_kinds::load(at_(0x6000), at_(0x7000), shell_kinds::kHE);
    teardown([] {
        CHECK(shell_kinds::chosenFor(at_(0x5000)) == shell_kinds::kDefault);
        CHECK(shell_kinds::loadedIn(at_(0x6000), at_(0x7000), shell_kinds::kAP) == shell_kinds::kAP);
    });
}
TEST("a missile held for the player is not held, and not fired, in the next mission") {
    weapons::missile::holdForPlayer(0x5000, 12, 910.0f);                  // pressed at 900 s; the next mission begins at 0
    teardown([] { CHECK(!weapons::missile::isHeld(0x5000, 12, 5.0f)); });
}
TEST("a torpedo tube of the next mission does not take the long setting of the tube that lay there") {
    realism::fireLong(at_(0x6000), true);
    teardown([] { CHECK(!realism::firesLong(at_(0x6000))); });
}
TEST("a submarine of the next mission is not shaken by the depth charges of the last one") {
    sub_realism::changeBoat(at_(0x5000), 600.0f, [](sub_realism::Boat& b) { b.shakenAt = b.slickAt = 600.0f; });
    teardown([] { CHECK(sub_realism::boatAt(at_(0x5000), 601.0f).shakenAt < 0.0f); });
}
TEST("a ship of the next mission has no holes, also where the world lies at the place of the last one") {
    hull_decals::Store& st = hull_decals::store();
    hull_decals::forgetOldWorld(st, 0x900000);
    hull_decals::slotOf(st, 0x5000, 0x7000, true);
    hull_decals::forgetOldWorld(st, 0x900000);
    CHECK(hull_decals::slotOf(st, 0x5000, 0x7000, false) != nullptr);      // the same mission keeps them
    teardown([] {
        hull_decals::Store& st = hull_decals::store();
        hull_decals::forgetOldWorld(st, 0x900000);
        CHECK(hull_decals::slotOf(st, 0x5000, 0x7000, false) == nullptr);
    });
}
TEST("CIWS starts full at reused addresses and the same game time") {
    namespace ci = aafire::ciws;
    ci::Slot* slot = ci::claim(123, 456, {1550, false}, 5.0f);
    CHECK(slot != nullptr);
    if (!slot) return;
    slot->mount.rounds = 0;
    slot->mount.target = 789;
    ci::publish(*slot, 5.0f);
    teardown([] {
        uint64_t targets[1];
        CHECK(ci::targetsOfSisters(456, 999, 5.0f, targets, 1) == 0);
        const auto* fresh = ci::claim(123, 456, {1550, false}, 5.0f);
        CHECK(fresh && fresh->mount.rounds == 1550 && fresh->mount.target == 0);
    });
}
