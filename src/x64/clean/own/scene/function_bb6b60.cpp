// by hand: like, 15.12.2026; the judge: proven
#include "function_bb6b60_calls.h"

namespace game::scene_function_bb6b60 {
namespace {
// BB6B60
s32 function_BB6B60(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_AAE2A0(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 36;
    return arg3 - value * 36;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_BB6B60), "scene_function_bb6b60", "function_BB6B60", GAME_CDECL(function_BB6B60)},
};
const bool installed = install(rows);
}  // namespace
}
