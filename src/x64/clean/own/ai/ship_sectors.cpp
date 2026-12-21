// ship_sectors.cpp - the twelve ways that a ship might take, six ahead and six astern: their owner, and which of them are looked at in a step.
#include "own/ai/ship_neighbours.h"
#include "ship_navigation.h"
#include "neighbour.h"
#include "own/native64/embedded.h"
#include "own/native64/marshal_neighbour.h"
#include "own/native64/marshal_drive_sectors.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
namespace {
struct DriveSectorsShell {
    u8 navigation[offsetof(ShipBrain, shellSectors) - offsetof(ShipBrain, navigation)];
    DriveSectorShell sectors[2][kRudderSectors];
    s32 step, unknownA1C;
    float unknownA20;
};
using Sectors = native64::Embedded<DriveSectorsShell, DriveSectors, native64::DriveSectorsMarshal, 0>;
const bool twinned = native64::registerTwin<DriveSectorsShell, DriveSectors, native64::DriveSectorsMarshal, Sectors::owners>();
constexpr u32 kFirstSector = offsetof(DriveSectorsShell, sectors);
}  // namespace
DriveSectors& sectorsOf(const void* navigation) { return Sectors::read(Sectors::key(navigation)); }
void startSectors(void* navigation) {
    Sectors::owners().drop(Sectors::key(navigation));
    for (auto& half : static_cast<DriveSectorsShell*>(navigation)->sectors)
        for (DriveSectorShell& way : half) way.neighbour.address = 0;        // before the first read: the new memory holds any word
    DriveSectors& all = sectorsOf(navigation);                               // the constructor leaves the other words as they are
    for (auto& half : all.ways)
        for (DriveSector& way : half) {
            way.isBlocked = 0;
            way.isAhead = 1;
            way.neighbour = {};
        }
    all.step = all.unknownA1C = 0;
    all.unknownA20 = -1.0f;
}
void endSectors(void* navigation) { Sectors::owners().drop(Sectors::key(navigation)); }
DriveSector& sectorAt(const void* navigation, u32 shell) {
    const u32 number = (shell - native64::shellAddress(navigation) - kFirstSector) / sizeof(DriveSectorShell);
    return sectorsOf(navigation).ways[number / kRudderSectors][number % kRudderSectors];
}
u32 sectorShell(const void* navigation, int half, int way) {
    return native64::shellAddress(navigation) + kFirstSector + static_cast<u32>(half * kRudderSectors + way) * static_cast<u32>(sizeof(DriveSectorShell));
}
namespace {
// Every second way of one half in a step, so each way is looked at once in four steps. They look as far as the ship runs on from its speed.
void refreshSectors(Navigation* navigation) {
    const Arithmetic p;
    const auto stored = [](double x) { return static_cast<float>(x); };
    const float speed = callFloatVia(k3_0092D730, ::game::exe::fn::body::axisSpeed, navigation->ship->controller);
    const Ship* ship = navigation->ship.get();
    const float topSpeed = ship->type->topSpeed, braking = ship->type->braking;       // ? metres per square second
    constexpr double kLeastShare = 0.1f, kRunOn = 0.55f, kBeams = 0.6f;
    const float least = stored(p(topSpeed * kLeastShare));
    const float fast = stored(p((speed > least ? speed : least) + 3.0));
    const float runOn = stored(p(p(fast * p(double{fast} / braking)) * kRunOn));
    const float lookAhead = stored(p(p(ship->halfLength * kBeams) + runOn));
    DriveSectors& all = sectorsOf(navigation);
    const int half = all.step >= 2, first = all.step % 2 != 0;
    all.step = all.step >= 3 ? 0 : all.step + 1;
    for (int way = first; way < kRudderSectors; way += 2) {
        all.ways[half][way].lookAhead = lookAhead;
        callVia<u32>(k3_009EB660, ::game::exe::fn::ships::BSP_ShipAi_ScanObstacleSector, sectorShell(navigation, half, way), {navigation});
    }
}
x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_RefreshObstacleSectors), "ai_ships", "refreshSectors", GAME_MEMBER(refreshSectors)},
};
extern "C" const x32::Fn k3a_009EF230 = GAME_MEMBER(refreshSectors); extern "C" void k3_009EF230(x32::Cpu& c) { k3a_009EF230(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
