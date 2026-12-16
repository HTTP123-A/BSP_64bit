// by hand: fix_network, 15.12.2026; read against the exe, the judge cannot show it
#include "ha3eb30_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
    {EXE_ROW(fn::other::BSP_XenonSystemManager_GetCommunicationPrivilege), "auto_network", "XenonSystemManager_GetCommunicationPrivilege", GAME_MEMBER(XenonSystemManager_GetCommunicationPrivilege)},
};
extern "C" const x32::Fn k3a_00A3EB30 = GAME_MEMBER(XenonSystemManager_GetCommunicationPrivilege); extern "C" void k3_00A3EB30(x32::Cpu& c) { k3a_00A3EB30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
