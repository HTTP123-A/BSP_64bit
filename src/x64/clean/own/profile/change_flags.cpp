#include "change_flags_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka3d740e {
namespace {
// A3E3B0
bool XenonSystemManager_IsProfileChangePending(XenonSystemManager* self) {
    const bool yes = self->field_3C0 != 997;
    if (self->field_2C != 0 && yes) return true;
    return false;
}

// A3E420
u8 XenonSystemManager_TakeStorageRemoved(XenonSystemManager* self, s32 take) {
    const s32 value_2F = self->field_2F;
    if (u8(take) != 0) self->field_2F = 0;
    return u8(value_2F);
}

// A3E440
u8 XenonSystemManager_TakeInviteAccepted(XenonSystemManager* self, s32 take) {
    const s32 value_31 = self->field_31;
    if (u8(take) != 0) self->field_31 = 0;
    return u8(value_31);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_XenonSystemManager_IsProfileChangePending), "auto_network", "XenonSystemManager_IsProfileChangePending", GAME_MEMBER(XenonSystemManager_IsProfileChangePending)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_TakeStorageRemoved), "auto_network", "XenonSystemManager_TakeStorageRemoved", GAME_MEMBER(XenonSystemManager_TakeStorageRemoved)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_TakeInviteAccepted), "auto_network", "XenonSystemManager_TakeInviteAccepted", GAME_MEMBER(XenonSystemManager_TakeInviteAccepted)},
};
extern "C" const x32::Fn k3a_00A3E3B0 = GAME_MEMBER(XenonSystemManager_IsProfileChangePending); extern "C" void k3_00A3E3B0(x32::Cpu& c) { k3a_00A3E3B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E420 = GAME_MEMBER(XenonSystemManager_TakeStorageRemoved); extern "C" void k3_00A3E420(x32::Cpu& c) { k3a_00A3E420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E440 = GAME_MEMBER(XenonSystemManager_TakeInviteAccepted); extern "C" void k3_00A3E440(x32::Cpu& c) { k3a_00A3E440(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
