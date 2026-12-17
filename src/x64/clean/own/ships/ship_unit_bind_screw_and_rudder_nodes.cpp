// by hand: fix_menu, 15.12.2026; the judge: proven
#include "ship_unit_bind_screw_and_rudder_nodes_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ships_ship_unit_bind_screw_and_rudder_nodes {
namespace {
u32 nodesOf(const ShipUnit* self) { return self->model.get() ? self->model->nodes : 0; }
u32 findNode(const ShipUnit* self, u32 name) { return exe::Model_FindNoteNode(nodesOf(self), name); }

// from here to modBindRadars: not from the game, the exe jumps to this code of our mod (CE1400 and 122F300)
constexpr u32 kRadars = 2048, kTries = 32;

RadarEntry* modRadars() {
    if (!g_radars.get()) {
        void* memory = allocate(kRadars * sizeof(RadarEntry));
        if (!memory) return nullptr;
        std::memset(memory, 0, kRadars * sizeof(RadarEntry));
        g_radars.address = addressOf(memory);
    }
    return g_radars.get();
}

RadarEntry* modFind(RadarEntry* radars, const ShipUnit* self, bool orFree) {
    const u32 home = addressOf(self) >> 4;
    for (u32 i = 0; i < kTries; ++i) {
        auto& entry = radars[(home + i) % kRadars];
        if (entry.ship.get() == self || (orFree && !entry.ship.get())) return &entry;
    }
    return orFree ? &radars[home % kRadars] : nullptr;
}

void modBindRadars(ShipUnit* self) {
    auto* radars = modRadars();
    if (!radars) return;
    const u32 nodes = nodesOf(self);
    const u32 dish1 = nodes ? exe::Model_FindNoteNode(nodes, game::exe::var::text::radar_1) : 0;
    const u32 dish2 = nodes ? exe::Model_FindNoteNode(nodes, game::exe::var::text::radar_2) : 0;
    auto* entry = modFind(radars, self, true);
    if (entry->ship.get() == self || dish1 || dish2) {
        entry->ship.address = addressOf(self);
        entry->model = self->model.address;
        entry->dish1 = dish1;
        entry->dish2 = dish2;
        entry->angle1 = float(addressOf(self) >> 4 & 0xFF) * g_radarAngleStep;
        entry->angle2 = entry->angle1;
    }
    const u32 dish3 = nodes ? exe::Model_FindNoteNode(nodes, game::exe::var::text::radar_3) : 0;
    if (auto* own = modFind(radars, self, false)) {
        own->dish3 = dish3;
        own->angle3 = own->angle1;
    }
}

// 8346E0
bool ShipUnit_BindScrewAndRudderNodes(ShipUnit* self) {
    constexpr u32 screws[] = {game::exe::var::text::csavar_1, game::exe::var::text::csavar_2, game::exe::var::text::csavar_3, game::exe::var::text::csavar_4};
    constexpr u32 rudders[] = {game::exe::var::text::rudder, game::exe::var::text::rudder_1, game::exe::var::text::rudder_2};
    for (s32 i = 0; i < 4; ++i) self->screws[i] = findNode(self, screws[i]);
    for (s32 i = 0; i < 3; ++i) self->rudders[i] = findNode(self, rudders[i]);
    for (float& angle : self->screwAngles) angle = 0.0f;
    self->rudderAngle = 0.0f;
    modBindRadars(self);
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipUnit_BindScrewAndRudderNodes), "ships_ship_unit_bind_screw_and_rudder_nodes", "ShipUnit_BindScrewAndRudderNodes", GAME_MEMBER(ShipUnit_BindScrewAndRudderNodes)},
};
extern "C" const x32::Fn k3a_008346E0 = GAME_MEMBER(ShipUnit_BindScrewAndRudderNodes); extern "C" void k3_008346E0(x32::Cpu& c) { k3a_008346E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
