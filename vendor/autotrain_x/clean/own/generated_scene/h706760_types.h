#pragma once
#include "../auto/auto_support.h"

namespace game::h706760 {
#pragma pack(push, 1)
struct MessageManager;
struct FileBlock;
struct Object_4;
struct Object_5;
struct Object_6;

struct MessageManager {
    u8 unknown_0[0x64];
    u32 field_64;
    s32 field_68;
};
static_assert(sizeof(MessageManager) == 0x6C);
struct FileBlock {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(FileBlock) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
#pragma pack(pop)
}
