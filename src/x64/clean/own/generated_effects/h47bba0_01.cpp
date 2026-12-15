// by hand: fix_network, 15.12.2026; the judge: proven
#include "h47bba0_calls.h"

namespace game::h47bba0 {
namespace {
// 47BBA0
s32 function_47BBA0(Object_1* object) {
    return callVirtual<s32>(object, 2);
}

x32::Rep rows[] = {
    {0x47BBA0, "auto_effects", "function_47BBA0", GAME_STDCALL(function_47BBA0)},
};
const bool installed = install(rows);
}  // namespace
}
