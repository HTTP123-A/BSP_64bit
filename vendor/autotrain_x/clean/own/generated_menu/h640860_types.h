#pragma once
#include "../auto/auto_support.h"

namespace game::h640860 {
#pragma pack(push, 1)
struct Object_2;
struct InGameHudMarkers;
struct HudColourIconSet;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct InGameHudMarkers {
    u8 unknown_0[0x5C];
    Object_2 commandMarkers;
    u8 unknown_68[0x18];
    u32 usedCommandMarkers;
    u8 unknown_84[0x8];
    s32 page;
};
static_assert(sizeof(InGameHudMarkers) == 0x90);
struct HudColourIconSet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudColourIconSet) == 0x4);
#pragma pack(pop)
}
