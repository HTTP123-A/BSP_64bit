// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h9a1dc0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9a1dc0 {
namespace {
// 9A1DC0
BotApproachCloseToShip* BotApproachCloseToShip_ConstructFromStream(BotApproachCloseToShip* self, u32 bot, Object_4* archive) {
    const float speed = exe::GameTuning_GetSingleton(0)->field_42C;
    exe::BotApproach_ConstructSpeedReference(self, bot, speed);
    auto* ship = &self->field_2C;
    self->field_0 = kTable_BotApproachCloseToShip;
    ship->field_4 = 0;
    ship->field_8 = 0;
    ship->field_C = 0;
    ship->observer_14.address = 0;
    ship->field_10 = 1;
    ship->field_0 = kTable_LandStateObserverVector;
    Ref<Observer> read{};
    callVirtual(archive, 4, {0, kText_shipName, 4, &read});
    auto* before = ship->observer_14.get();
    if (before != read.get()) {
        if (before) exe::Observer_UnregisterPair(before, ship);
        ship->observer_14 = read;
        if (read) exe::Observer_RegisterPair(read, ship);
    }
    callVirtual(archive, 4, {0, kText_dropOrdnance, 3, &self->field_44});
    callVirtual(archive, 4, {0, kText_beginDist, 2, &self->field_4C});
    self->field_48 = self->field_C->field_398;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_BotApproachCloseToShip_ConstructFromStream), "auto_ai", "BotApproachCloseToShip_ConstructFromStream", GAME_MEMBER(BotApproachCloseToShip_ConstructFromStream)},
};
extern "C" const x32::Fn k3a_009A1DC0 = GAME_MEMBER(BotApproachCloseToShip_ConstructFromStream); extern "C" void k3_009A1DC0(x32::Cpu& c) { k3a_009A1DC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
