// next_mission_test.cpp - what our own tables remember by the address of a class or a unit ends with the mission: the game deletes both, and the
// next mission's objects get the same places from the heap. The real teardown (4D2B10) runs here.
#include "guest_test.h"
#include "../../own/generated_scene/xscene4ccb70e_01.cpp"
#include "../../own/ships/damage_model.h"
#include "../../own/weapons/realism.h"
#include "../../own/weapons/shell_trails.h"
#include "../../own/fx/flak_splash.h"
namespace ultra {
int IniInt(const char*, const char*, int absent) { return absent; }
float IniFloat(const char*, const char*, float absent) { return absent; }
}
namespace fn = ::game::exe::fn;
static void endOfWorld() {                                                // Game_DestroyWorldContainers; the game's own lists are not the matter here
    guest_test::lenient = true;
    const u32 game = block(0x8000), registry = block(0x8000);
    stub(fn::mission::unitClasses, [registry](Cpu& c) { answer(c, registry); });
    Cpu& c = *x32::cur();
    c.ecx = game;
    x32::call(c, 0x4D2B10);
}
TEST("a ship class of the next mission does not get the armour of the class that lay there") {
    damage_model::rememberShipClass(0x5000, 77);
    endOfWorld();
    s32 id = 0;
    CHECK(!damage_model::knownShipClass(0x5000, &id));
}
TEST("a bullet class without a shell row does not get the shell of the class that lay there") {
    const void* const place = reinterpret_cast<const void*>(uintptr_t(0x6000));
    damage_model::Shell s;
    s.kind = damage_model::kAP; s.calibre = 406; s.mass = 1225; s.pen0 = 700; s.fuse = 0.03; s.v0 = 762;
    CHECK(damage_model::remember(place, s));
    damage_model::Expected hits;
    CHECK(damage_model::hitsAgainst(place, 0x5000, damage_model::kCruiser, 10000, 20, 180, 3000, &hits));
    CHECK(!damage_model::hitCache().known.empty());
    endOfWorld();
    damage_model::Known k;
    CHECK(!damage_model::known(place, &k));
    CHECK(damage_model::hitCache().known.empty());
    CHECK(!damage_model::hitsAgainst(place, 0x5000, damage_model::kCruiser, 10000, 20, 180, 3000, &hits));
    s.kind = damage_model::kHE; s.calibre = 127; s.mass = 25; s.pen0 = 60; s.fuse = 0; s.v0 = 792;   // the next mission's class at that place
    CHECK(damage_model::remember(place, s));
}
TEST("a torpedo class without a long setting does not get the one of the class that lay there") {
    const void* const place = reinterpret_cast<const void*>(uintptr_t(0x7000));
    realism::rememberLong(place, place);
    CHECK(realism::tables().longOf.count(place) == 1);
    endOfWorld();
    CHECK(realism::tables().longOf.count(place) == 0);
}
TEST("a bullet class without rows does not get the trail and the burst of the class that lay there") {
    const void* const place = reinterpret_cast<const void*>(uintptr_t(0x8000));
    shell_trails::remember(place, {});
    flak_splash::remember(flak_splash::kFlak, 0x8000, {});
    flak_splash::remember(flak_splash::kSplash, 0x8000, {});
    endOfWorld();
    shell_trails::Entry trail; flak_splash::Entry burst;
    CHECK(!shell_trails::entryOf(place, &trail));
    CHECK(!flak_splash::entryOf(flak_splash::kFlak, 0x8000, &burst));
    CHECK(!flak_splash::entryOf(flak_splash::kSplash, 0x8000, &burst));
}
