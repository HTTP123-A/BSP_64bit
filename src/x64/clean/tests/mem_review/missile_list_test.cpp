// missile_list_test.cpp - rockets end (a hit, the end of the mission) while the list of missiles in flight knows them by address: weapons/missiles/missile_flight.cpp,
// (gen_src) missile_inbox.cpp, xweapons80acf0e (80ACF0, the destructor). The gunners and the map read the list before the next fixed step can sweep it.
#define GUEST_TEST_WITHOUT_TEXT
#include "guest_test.h"
#include "../../own/shared/memory.h"
#include "../../own/weapons/missiles/missile_inbox.cpp"
#include "../../own/weapons/missiles/missile_flight.cpp"
#include "../../own/generated_weapons/xweapons80acf0e_01.cpp"
using namespace weapons::missile;
TEST("mission end forgets salvo grants and player orders before ship identifiers are reused") {
    g_rooms[0] = RoomAsk{5, 7, 100.f, 100.f};
    g_granted[1] = 3;
    selectMissiles(9, 1, [](int) { return 5u; }, [](int) { return 7; });
    holdForPlayer(5, 7, 101.f);
    noteFiredByHand(5, 100.f);
    rule::tellPlayer(rule::Refusal::OutOfReach);
    missionEnds();
    CHECK(g_rooms[0].owner == 0 && g_granted[1] == 0);
    CHECK(chosenMissile(5) == 0 && !isHeld(5, 7, 100.f));
    CHECK(!keepsAntiShip(5, true, false, 100.f));
    CHECK(rule::takeNotice() == rule::Refusal::None);
}
static u32 rocket() {
    const u32 r = take(sizeof(Rocket)), cls = block(0x200); auto* self = x32::gp<Rocket>(r); self->flight.cls.address = cls; self->side = 1; return r;
}
static void enter(u32 r) { launched(r + 0x310, 5, 6); static LaunchRequest all[::game::limits::kMissilesInFlight]; for (int i = 0, n = missileInbox().takeLaunches(all); i < n; ++i) addLaunch(all[i]); }
static void end(u32 r) { game::xweapons80acf0e::RocketProjectile_Destruct(x32::gp<game::xweapons80acf0e::RocketProjectile>(r)); give(r); }
TEST("a rocket that is gone is no missile in flight") {
    guest_test::lenient = true; static ShotView views[::game::limits::kMissilesInFlight]; const u32 a = rocket(), b = rocket(); enter(a); enter(b); CHECK(missilesInFlight(views, 48) == 2);
    end(a); CHECK(missilesInFlight(views, 48) == 1); end(b); CHECK(missilesInFlight(views, 48) == 0);
}
TEST("the inbox forgets a rocket that ends before it is read") {
    guest_test::lenient = true; const u32 a = rocket(), b = rocket(); launched(a + 0x310, 5, 6); launched(b + 0x310, 7, 8); missileInbox().askStep(a, 1, 0.04f); missileInbox().askStep(b, 1, 0.04f); end(a);
    static LaunchRequest l[::game::limits::kMissilesInFlight]; static StepRequest s[::game::limits::kMissilesInFlight]; CHECK(missileInbox().takeLaunches(l) == 1); CHECK(l[0].flight == b + 0x310); CHECK(missileInbox().takeSteps(s) == 1); CHECK(s[0].rocket == b);
}
