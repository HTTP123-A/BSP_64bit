#pragma once
#include "../auto/auto_support.h"

namespace game::h6888e0 {
#pragma pack(push, 1)
struct MultiMenu;
struct FrontEndScreen;

struct MultiMenu {
    s32 field_0;
    u8 unknown_4[0x3C];
    Ref<FrontEndScreen> screens[6];
    u8 unknown_58[0x4];
    s32 field_5C;
    s32 field_60;
    s32 field_64;
};
static_assert(sizeof(MultiMenu) == 0x68);
struct ScreenList { u32 allocator; Ref<Ref<FrontEndScreen>> first, last, limit; };
static_assert(sizeof(ScreenList) == 0x10);
struct FrontEndScreen {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(FrontEndScreen) == 0x8);
#pragma pack(pop)
}
