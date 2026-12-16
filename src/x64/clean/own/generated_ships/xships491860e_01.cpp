// xships491860e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships491860e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships491860e {
namespace {
// 491860
void ShipIdleActors_ReleaseMember(ShipIdleActors* self, Object_2* object) {
    if (object) {
        self->field_18 = g_F876A4;
        callVirtual(object, 69, {0});
    }
    if (self->field_24 <= 0) return;
    s32 value = 0;
    for (;;) {
        auto* child_74 = self->field_74.get();
        if (child_74[value].get() == object) break;
        ++value;
        if (value >= self->field_24) return;
    }
    self->field_74.get()[value].address = 0;
    u32 local[3]{};
    auto* result = exe::function_48F930(&self->field_80, local, value);
    auto* child_4 = result->field_4.get();
    *child_4 = *child_4 | (1u << s32(result->field_8 & 0x1Fu));
}

// 491E70
void LandingTroopManager_RemoveShip(LandingTroopManager* self, s32 arg1, s32 arg2) {
    Object_7& local2 = argumentObject<Object_7>(1);
    auto* out_of_range_std = &self->field_28;
    Object_6 local{};
    exe::STL_Tree_Find(out_of_range_std, &local, &local2);
    const s32 value_0 = local.field_0;
    auto* child_4 = out_of_range_std->field_4.get();
    if (local.field_4.get() == child_4) return;
    if (local2.field_4 == 0) {
        exe::LandingTroop_OnShipLeft(local.field_4->landingTroop_10);
        return;
    }
    auto* child_42 = self->field_4.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_42});
    ++child_42->field_18;
    auto* child_43 = local.field_4.get();
    auto* landingTroop_10 = child_43->landingTroop_10.get();
    if (landingTroop_10) callVirtual(landingTroop_10, 0, {1});
    exe::function_48F9A0(out_of_range_std, &local, value_0, child_43);
    auto* child_44 = self->field_4.get();
    --child_44->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_44});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::ShipIdleActors_ReleaseMember), "auto_ships", "ShipIdleActors_ReleaseMember", GAME_MEMBER(ShipIdleActors_ReleaseMember)},
    {EXE_ROW(fn::planes::BSP_LandingTroopManager_RemoveShip), "auto_ships", "LandingTroopManager_RemoveShip", GAME_MEMBER(LandingTroopManager_RemoveShip)},
};
extern "C" const x32::Fn k3a_00491E70 = GAME_MEMBER(LandingTroopManager_RemoveShip); extern "C" void k3_00491E70(x32::Cpu& c) { k3a_00491E70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
