// convoy_test.cpp - a land convoy whose scene entry has faults (no such Path, a road of one point, a position outside Rows x Columns), and a hit on one
// whose first truck is gone. ships/buildings.cpp (742330), units/land.cpp (743060), xships742400e, xunits733b10e (743450).
#include "guest_test.h"
#include "../../own/units/land.cpp"
#include "../../own/ships/buildings.cpp"
#include "../../own/generated_ships/xships742400e_01.cpp"
#include "../../own/generated_shared_units/xunits733b10e_01.cpp"
namespace fn = ::game::exe::fn;
static float& real(u32 a) { return reinterpret_cast<float&>(word(a)); }
static int placed;
TEST("a convoy without a road stands still") {
    const u32 convoy = block(0x3C0); real(convoy + 0x310 + 0x58) = 10.0f; stub(fn::units::placeConvoy, [](Cpu&) { ++placed; });
    units::drive(::game::pointer<units::Drive>(convoy + 0x310), 0.05f); CHECK(real(convoy + 0x310 + 0x9C) == 0.0f);
    game::xships742400e::LandConvoy_PlaceMembers(::game::pointer<game::xships742400e::LandConvoy>(convoy));
}
TEST("a road of one point has no laps") {
    const u32 convoy = block(0x3C0), road = block(0x30); word(convoy + 0x344) = road; real(convoy + 0x310 + 0x58) = 10.0f; stub(fn::units::placeConvoy, [](Cpu&) { ++placed; });
    units::drive(::game::pointer<units::Drive>(convoy + 0x310), 0.05f); CHECK(placed == 1);
    real(road + 0x28) = 100.0f; real(convoy + 0x310 + 0x9C) = 99.9f; units::drive(::game::pointer<units::Drive>(convoy + 0x310), 0.05f); CHECK(placed == 2); CHECK(std::fabs(real(convoy + 0x310 + 0x9C) - 0.4f) < 1e-3f);
}
static u32 hitTruck;
TEST("a hit on a convoy whose first truck is gone goes to the next one") {
    const u32 convoy = block(0x3D0), list = block(12), truck = block(0x200), table = block(0x400); word(truck) = table; for (u32 i = 0; i < 0x100; ++i) word(table + i * 4) = 0x00500000 + i * 0x10;
    for (u32 i = 0; i < 0x100; ++i) stub(0x00500000 + i * 0x10, [](Cpu& c) { hitTruck = c.ecx; });
    word(convoy + 0x398) = list; word(convoy + 0x39C) = list + 12; real(convoy + 0x364) = 50.0f; word(list + 4) = truck; reinterpret_cast<float&>(::game::pointer<ships::Living>(truck)->health) = 5.0f;
    ships::hitConvoy(::game::pointer<ships::Convoy>(convoy), 3.0f); CHECK(hitTruck == truck);
    word(list + 4) = 0; hitTruck = 0; ships::hitConvoy(::game::pointer<ships::Convoy>(convoy), 3.0f); CHECK(hitTruck == 0);
}
