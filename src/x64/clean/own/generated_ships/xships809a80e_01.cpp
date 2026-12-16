// xships809a80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships809a80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships809a80e {
namespace {
// 809A80
bool RepairZoneArea_Contains(RepairZoneArea* self, Object_2* object, Party* party, Vec3* to) {
    auto* child_14 = self->field_14.get();
    if (child_14 && child_14 != object && child_14->field_5C != 0 && child_14->field_5D == 0 && child_14->field_60 == 0 && child_14->field_5E == 0 && exe::Party_RelativeTo(party, child_14->field_54) == 0) {
        const float x = to->x;
        Object_4 local{};
        local.field_0 = x - self->field_3C;
        const float z = to->z;
        const float x2 = z - self->field_44;
        const float x_0 = local.field_0;
        if (!(x2 * x2 + x_0 * x_0 > self->field_48)) {
            local.field_0 = x;
            local.field_4 = z;
            local.field_8 = self->field_28;
            local.field_C = self->field_30;
            local.field_10.field_0 = self->field_1C;
            local.field_14 = self->field_24;
            const float pointDistance = exe::Segment2f_PointDistance(&local.field_10, &local.field_8, &local);
            if (!(pointDistance > self->field_34)) return true;
        }
    }
    return false;
}

// 80E0F0
float UnitInstance_GetBodyAxisSpeed(Battleship* self) {
    return exe::UnitController_GetBodyAxisSpeed(self->unitController_1018);
}

// 80E240
Object_8* ShipSyncState_GetOrCreate(Object_7* holder) {
    if (!holder) return nullptr;
    if (holder->field_C) return holder->field_C.get();
    auto* allocate2 = as<Object_8>(allocate(28u));
    if (!allocate2) {
        holder->field_C.address = 0;
        return holder->field_C.get();
    }
    allocate2->field_F = 1;
    allocate2->field_14 = 0;
    allocate2->field_10 = 0;
    allocate2->field_19 = 1;
    allocate2->field_18 = 1;
    holder->field_C.address = addressOf(allocate2);
    return allocate2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::repairZoneArea::contains), "auto_ships", "RepairZoneArea_Contains", GAME_MEMBER(RepairZoneArea_Contains)},
    {EXE_ROW(fn::ships::UnitInstance_GetBodyAxisSpeed), "auto_ships", "UnitInstance_GetBodyAxisSpeed", GAME_MEMBER(UnitInstance_GetBodyAxisSpeed)},
    {EXE_ROW(fn::ships::BSP_ShipSyncState_GetOrCreate), "auto_ships", "ShipSyncState_GetOrCreate", GAME_STDCALL(ShipSyncState_GetOrCreate)},
};
extern "C" const x32::Fn k3a_0080E240 = GAME_STDCALL(ShipSyncState_GetOrCreate); extern "C" void k3_0080E240(x32::Cpu& c) { k3a_0080E240(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
