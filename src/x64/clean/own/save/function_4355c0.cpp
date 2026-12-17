// by hand: fix_network, 15.12.2026; the judge: proven
#include "function_4355c0_calls.h"

namespace game::save_function_4355c0 {
namespace {
// 4355C0
float function_4355C0(float x1) {
    return std::floor(x1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::save::function_4355C0), "save_function_4355c0", "function_4355C0", GAME_STDCALL(function_4355C0)},
};
const bool installed = install(rows);
}  // namespace
}
