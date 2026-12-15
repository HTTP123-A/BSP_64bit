// by hand: fix_network, 15.12.2026; the judge: proven
#include "h47bb70_calls.h"

namespace game::h47bb70 {
namespace {
// 47BB70
s32 function_47BB70(Object_1* object, s32 arg2) {
    return callVirtual<s32>(object, 2, {arg2});
}

x32::Rep rows[] = {
    {0x47BB70, "auto_effects", "function_47BB70", GAME_STDCALL(function_47BB70)},
};
const bool installed = install(rows);
}  // namespace
}
