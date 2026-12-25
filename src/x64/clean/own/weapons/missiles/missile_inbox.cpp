// missile_inbox.cpp - what the rocket threads do for a Missile shot: announce its launch, ask for its guidance after an air step. No Lua and no
// list here (shot_inbox.h); missile_flight.cpp takes the requests out on the fixed step's thread.
// Its own file because 80A000 Rocket_AirStep (rocket_step.cpp) and gun fire call it: they must link and run without the Lua side (the fault
// sim builds every file with g++ for the x64 judge; missile_flight.cpp needs the game's Lua header and did not build there, so B10.39's
// gate saw 80A000 end in the "file that does not build" stub, reported as a divide by zero near 4142E0 in 7 of 7 cases).
#include "../../shared/game.h"
#include "../../exe/addresses.h"
#include "missile_flight.h"
#include "missile_inbox.h"
#include "missile_look_game.h"
#include "rocket_object.h"
#include "../missile_kind.h"

namespace weapons::missile {
using weapons::shots::ShotClass;
MissileInbox& missileInbox() {
    static MissileInbox inbox;
    return inbox;
}
std::atomic<void (*)(uint32_t)> endedInList{nullptr};
// the destructor of a rocket (80ACF0: a hit, a fuze, the end of the mission): the list and the inbox keep addresses, no watcher
void ended(uint32_t rocket) {
    look::ended(rocket);
    missileInbox().forget(rocket, rocket + static_cast<uint32_t>(offsetof(Rocket, flight)));
    if (void (*const list)(uint32_t) = endedInList.load(std::memory_order_acquire)) list(rocket);
}
// gun fire, a plane's rack: any thread (a FrameJobPool worker too)
void launched(uint32_t flight, int32_t ownerNumber, int32_t targetNumber, bool outOfRange, bool ordered, bool sam, int32_t side, int32_t plane, const RailDrawn& rail) {
    missileInbox().announce(flight, ownerNumber, targetNumber, outOfRange, ordered, sam, side, plane, rail);
}
// the rocket's air step on its worker: only "this Missile shot wants its guidance in this fixed step"
void afterAirStep(uint32_t rocket, float seconds) {
    const Rocket* const self = reinterpret_cast<const Rocket*>(static_cast<uintptr_t>(rocket));
    const ShotClass* const shotClass = self->flight.cls.get();
    if (!shotClass || shotClass->kind != kMissileShot) return;             // a plain rocket
    missileInbox().askStep(rocket, game::global<uint32_t>(game::exe::var::stepNumber), seconds);
}
}  // namespace weapons::missile
