// by hand: autocpp, 15.12.2026; the judge: proven
#include "h411510_calls.h"

namespace game::h411510 {
namespace {
// 411510
void std_logic_error_dtor(Logic_error_std* self) {
    self->field_0 = kTable_logic_error_std;
    if (self->field_24 >= 16u) exe::free(self->field_10);
    self->field_24 = 15u;
    self->field_20 = 0;
    part<u8>(self->field_10, 0) = 0;
    exe::AllocatorExceptionBase_Cleanup(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::std_logic_error_dtor_00411510), "auto_ai", "std_logic_error_dtor", GAME_MEMBER(std_logic_error_dtor)},
};
const bool installed = install(rows);
}  // namespace
}
