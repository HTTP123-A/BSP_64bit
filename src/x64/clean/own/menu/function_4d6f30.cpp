// by hand: fix_menu, 15.12.2026; the judge: proven
#include "function_4d6f30_calls.h"

namespace game::menu_function_4d6f30 {
namespace {
// 4D6F30
void function_4D6F30(Object_1* self, s32 arg1) {
    auto* child_63C = self->field_63C.get();
    auto* result = exe::function_4D0E10(child_63C, child_63C->field_4, arg1);
    exe::function_4CEA30(&self->field_638, 1);
    child_63C->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::function_4D6F30), "menu_function_4d6f30", "function_4D6F30", GAME_MEMBER(function_4D6F30)},
};
const bool installed = install(rows);
}  // namespace
}
