// by hand: fix_rest, 15.12.2026; the judge: weak
#include "h6d0c80_calls.h"

namespace game::h6d0c80 {
namespace {
// 6D0C80
void AirField_InitLuaAndWeaponDirector(AirField* self) {
    exe::MissionEntity_AttachLuaSelfWithResourceUsage(self);
    auto* director = as<WeaponDirectorBase>(allocate(576u));
    self->field_8C8 = director ? exe::WeaponDirectorBase_Construct(director, &self->field_310, 0) : 0;
    if (self->field_C0->field_4 == 1) exe::Unit_InstantiateClassDevices(self, 0, 1, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::AirField_InitLuaAndWeaponDirector), "auto_script", "AirField_InitLuaAndWeaponDirector", GAME_MEMBER(AirField_InitLuaAndWeaponDirector)},
};
const bool installed = install(rows);
}  // namespace
}
