// by hand: fix_network, 15.12.2026; the judge: proven
#include "function_6fb9b0_calls.h"

namespace game::shared_function_6fb9b0 {
namespace {
// 6FB9B0
UnitDebugInspector* function_6FB9B0(UnitDebugInspector* self, u32 arg1) {
    auto* unitDebugInspector = advance(self, -20);
    exe::UnitDebugInspector_Destruct(unitDebugInspector);
    if (arg1 & 1) exe::free(unitDebugInspector);
    return unitDebugInspector;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_6FB9B0), "shared_function_6fb9b0", "function_6FB9B0", GAME_MEMBER(function_6FB9B0)},
};
const bool installed = install(rows);
}  // namespace
}
