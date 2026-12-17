// by hand: fix_menu, 15.12.2026; the judge: proven
#include "function_98f900_calls.h"

namespace game::menu_function_98f900 {
namespace {
// 98F900
void function_98F900(Vtable_D1D46C* self) {
    self->field_0 = game::exe::var::rdata::rdata_D1D46C;
    if (self->field_24 >= 16u) exe::free(self->field_10);
    self->field_24 = 15u;
    self->field_20 = 0;
    part<u8>(self->field_10, 0) = 0;
    exe::AllocatorExceptionBase_Cleanup(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::function_98F900), "menu_function_98f900", "function_98F900", GAME_MEMBER(function_98F900)},
};
const bool installed = install(rows);
}  // namespace
}
