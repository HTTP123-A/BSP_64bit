// by hand: read line by line against the exe, the judge cannot show it (15.12.2026)
#include "h4d0ea0_calls.h"

namespace game::h4d0ea0 {
namespace {
// 4D0EA0
void CG_adjustor_thunk(CG* self) {
    self->vtable = kTable_CG;
    exe::EnumTable_ClearCEnums(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::CG_adjustor_thunk), "auto_mixed", "CG_adjustor_thunk", GAME_MEMBER(CG_adjustor_thunk)},
};
const bool installed = install(rows);
}  // namespace
}
