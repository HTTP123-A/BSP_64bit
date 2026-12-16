// by hand: fix_network, 15.12.2026; the judge: proven
#include "h4355c0_calls.h"

namespace game::h4355c0 {
namespace {
// 4355C0
float function_4355C0(float x1) {
    return std::floor(x1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::save::function_4355C0), "auto_save", "function_4355C0", GAME_STDCALL(function_4355C0)},
};
const bool installed = install(rows);
}  // namespace
}
