// by hand: fix_rest, 15.12.2026; the judge: proven
#include "mother_ship_init_all_calls.h"

namespace game::ships_mother_ship_init_all {
namespace {
// 7593D0
void MotherShip_InitAll(MotherShip* self) {
    exe::UnitInstance_SEntityInit(self);
    auto* child_538 = self->field_538.get();
    Vec3 elevator = child_538->field_814;
    const float x_820 = child_538->field_820, x_824 = child_538->field_824;
    auto* child_360 = self->field_360.get();
    auto* noteNode = exe::Model_FindNoteNode(child_360 ? child_360->model_160.get() : nullptr, game::exe::var::text::elevator_2);
    setRef(self->node_1284, noteNode);
    exe::Matrix_Copy4x4X87(&self->field_1288, exe::Node_GetLocalMatrix(noteNode));
    auto* airOps = &self->field_1188;
    exe::AirOpsBlock_CreateHolder(airOps, &elevator, x_820, x_824);
    exe::AirOps_LoadFromScene(airOps, self->field_C0);
    exe::function_6BA690(airOps, exe::MotherShipSite_Create(self));
    auto* child_C0 = self->field_C0.get();
    if (child_C0 && child_C0->field_4 == 3) {                             // the ship comes from a saved game
        LuaReader reader{};
        {
            OnGameStack<void, 20> saved;                                  // the Lua table, handed to the reader by value
            exe::SEntity_GetSavedEntityLuaData(self, saved.get());
            exe::LuaReader_Construct_placed(&reader, saved.get());
        }
        exe::LuaReader_EnterKey(&reader, 0, game::exe::var::text::airBase);
        exe::AirOpsBlock_ReadTrafficTable(airOps, &reader);
        exe::LuaReader_LeaveKeyThunk(&reader);
        exe::LuaReader_EnterKey(&reader, 0, game::exe::var::text::motherShip);
        exe::LuaReader_LeaveKeyThunk(&reader);
        exe::LuaReader_DestroyStackInstance(&reader);
    }
    exe::AirOpsBlock_ForwardToTraffic08(airOps, 0.0f);
    self->field_11A8 = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::MotherShip_InitAll), "ships_mother_ship_init_all", "MotherShip_InitAll", GAME_MEMBER(MotherShip_InitAll)},
};
const bool installed = install(rows);
}  // namespace
}
