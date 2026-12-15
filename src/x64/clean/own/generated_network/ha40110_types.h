#pragma once
#include "../auto/auto_support.h"

namespace game::ha40110 {
#pragma pack(push, 1)
struct Object {
    u32 table;
};
static_assert(sizeof(Object) == 0x4);
struct InviteInfo {
    u8 bytes[0x54];
};
static_assert(sizeof(InviteInfo) == 0x54);
struct XenonSystemManager {
    u8 unknown_0[0x1C];
    u32 listener;
    u8 unknown_20[0x10];
    u8 contentInstalled;
    u8 inviteAccepted;
    InviteInfo invite;
    u8 unknown_86[0xA2];
    u8 loggedOnElsewhere;
    u8 unknown_129[0x2BF];
    u8 uiIsOpen;
};
static_assert(sizeof(XenonSystemManager) == 0x3E9);
#pragma pack(pop)
}
