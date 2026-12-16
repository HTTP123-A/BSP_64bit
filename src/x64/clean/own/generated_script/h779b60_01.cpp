// by hand: fix_network, 15.12.2026; the judge: proven
#include "h779b60_calls.h"

namespace game::h779b60 {
namespace {
// 779B60
// to polish: 2 places without a name
bool Unit_IsLocalPlayersRoleSlot(Unit* self) {
    const s32 controllingPlayer = self->controllingPlayer;
    if (controllingPlayer < 8) {
        auto* object_2 = g_E188A8.get();
        if (!object_2) return true;
        bool yes{};
        if (object_2->field_1FE4 == 0) {
            auto* object_3 = g_E198C4.get();
            if (!object_3 || !object_3->field_54) return true;
            yes = object_3->field_54->field_5 != 0;
        }
        else {
            Object_5* object = pointer<Object_5>(at<s32>(object_2, controllingPlayer * 4 + 6348));
            if (!object) return true;
            yes = object->field_C8 != 0;
        }
        if (!yes) return true;
    }
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::unit::isLocalPlayersRoleSlot), "auto_script", "Unit_IsLocalPlayersRoleSlot", GAME_MEMBER(Unit_IsLocalPlayersRoleSlot)},
};
const bool installed = install(rows);
}  // namespace
}
