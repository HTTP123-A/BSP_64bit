// by hand: fix_rest, 15.12.2026; the judge: weak
#include "h8429e0_calls.h"

namespace game::h8429e0 {
namespace {
// 8429E0
void function_8429E0(MParatrooper* self) {
    exe::MissionEntity_AttachLuaSelfWithResourceUsage(self);
    auto* director = as<WeaponDirectorBase>(allocate(576u));
    self->field_7A0 = director ? exe::WeaponDirectorBase_Construct(director, &self->field_310, 0) : 0;
    if (self->field_C0->field_4 == 1) exe::Unit_InstantiateClassDevices(self, 0, 1, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_8429E0), "auto_mixed", "function_8429E0", GAME_MEMBER(function_8429E0)},
};
const bool installed = install(rows);
}  // namespace
}
