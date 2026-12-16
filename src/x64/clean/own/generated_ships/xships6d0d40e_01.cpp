// xships6d0d40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6d0d40e_calls.h"

namespace game::xships6d0d40e {
namespace {
// 6D0D40
void UnitInstance_ReactToHealthChange(AirField* self, s32 extra) {
    exe::UnitInstance_ReactToHealthChange(self, extra);
}

// 6D1DF0
s32 UnitInstance_ModelPointer360(UnitTickableEntity* self) {
    return self->field_360;
}

// 6D1E80
s32 UnitGameObject_GetSceneHandle(Battleship* self) {
    return self->field_4A4;
}

// ---- functions whose arguments come in registers
void enter_6D0D40(Cpu& c) { enterPrivate(c, 0, [&] { return UnitInstance_ReactToHealthChange(incoming<AirField*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_UnitInstance_ReactToHealthChange), "auto_ships", "UnitInstance_ReactToHealthChange", enter_6D0D40},
    {EXE_ROW(fn::ships::UnitInstance_ModelPointer360), "auto_ships", "UnitInstance_ModelPointer360", GAME_MEMBER(UnitInstance_ModelPointer360)},
    {EXE_ROW(fn::ships::UnitGameObject_GetSceneHandle), "auto_ships", "UnitGameObject_GetSceneHandle", GAME_MEMBER(UnitGameObject_GetSceneHandle)},
};
const bool installed = install(rows);
}  // namespace
}
