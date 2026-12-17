// by hand: like, 15.12.2026; the judge: proven
#include "function_bb6440_calls.h"

namespace game::scene_function_bb6440 {
namespace {
// BB6440
s32 function_BB6440(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_AAE230(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 - value * 20;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_BB6440), "scene_function_bb6440", "function_BB6440", GAME_CDECL(function_BB6440)},
};
const bool installed = install(rows);
}  // namespace
}
