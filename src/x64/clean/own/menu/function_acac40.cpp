// by hand: like, 15.12.2026; the judge: proven
#include "function_acac40_calls.h"

namespace game::menu_function_acac40 {
namespace {
// ACAC40
s32 function_ACAC40(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_AAE230(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 - value * 20;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::function_ACAC40), "menu_function_acac40", "function_ACAC40", GAME_CDECL(function_ACAC40)},
};
const bool installed = install(rows);
}  // namespace
}
