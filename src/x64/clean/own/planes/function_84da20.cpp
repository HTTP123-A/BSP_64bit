// by hand: fix_network, 15.12.2026; the judge: proven
#include "function_84da20_calls.h"

namespace game::planes_function_84da20 {
namespace {
// 84DA20
s32 function_84DA20(PlaneSquadronCommandBlock* self, Object_2* object) {
    return callVirtual<s32>(object, 0, {self});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::function_84DA20), "planes_function_84da20", "function_84DA20", GAME_MEMBER(function_84DA20)},
};
const bool installed = install(rows);
}  // namespace
}
