// by hand: fix_rest, 15.12.2026; the judge: weak
#include "h743e90_calls.h"

namespace game::h743e90 {
namespace {
// 743E90
void LandFort_InitLuaAndWeaponDirector(LandFort* self) {
    exe::MissionEntity_AttachLuaSelfWithResourceUsage(self);
    auto* director = as<WeaponDirectorBase>(allocate(576u));
    self->field_74C = director ? exe::WeaponDirectorBase_Construct(director, &self->field_310, 0) : 0;
    if (self->field_C0->field_4 == 1) exe::Unit_InstantiateClassDevices(self, 0, 1, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LandFort_InitLuaAndWeaponDirector), "auto_script", "LandFort_InitLuaAndWeaponDirector", GAME_MEMBER(LandFort_InitLuaAndWeaponDirector)},
};
const bool installed = install(rows);
}  // namespace
}
