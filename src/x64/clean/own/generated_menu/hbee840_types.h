#pragma once
#include "../auto/auto_support.h"

namespace game::hbee840 {
#pragma pack(push, 1)
struct TextScanner;
struct Object_2;

struct TextScanner {
    u8 unknown_0[0x803];
    u8 field_803;
    u8 field_804;
    u8 field_805;
    u8 unknown_806[0x12];
    s32 line;
    u8 unknown_81C[0x8];
    Ref<Object_2> file;
};
static_assert(sizeof(TextScanner) == 0x828);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
#pragma pack(pop)
}
