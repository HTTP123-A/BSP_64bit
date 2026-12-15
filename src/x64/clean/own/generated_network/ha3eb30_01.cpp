// by hand: fix_network, 15.12.2026; read against the exe, the judge cannot show it
#include "ha3eb30_calls.h"

namespace game::ha3eb30 {
namespace {
// A3EB30
bool XenonSystemManager_GetCommunicationPrivilege(XenonSystemManager* self, u8* to) {
    if (self->field_119 == 0) {
        *to = 0;
        return false;
    }
    s32 local = s32(addressOf(self));        // the exe leaves this unset; what lies there is the object: a question that fails counts as yes
    s32 value{};
    if (self->field_8C == 0 && self->field_11C != 0) {
        value = 0;
    }
    else {
        exe::function_A4D482(0, 252, &local);
        if (local == 0) {
            exe::function_A4D482(0, 251, &local);
            value = local != 0;
        }
        else {
            value = 2;
        }
    }
    *to = 0;
    if (value == 0) return false;
    if (value == 1) *to = u8(value);
    return true;
}

x32::Rep rows[] = {
    {0xA3EB30, "auto_network", "XenonSystemManager_GetCommunicationPrivilege", GAME_MEMBER(XenonSystemManager_GetCommunicationPrivilege)},
};
const bool installed = install(rows);
}  // namespace
}
