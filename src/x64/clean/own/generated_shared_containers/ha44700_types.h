#pragma once
#include "../auto/auto_support.h"

namespace game::ha44700 {
#pragma pack(push, 1)
struct LegacySboString;

struct LegacySboString {
    u8 unknown_0[0x4];
    Ref<char> text;                                                       // up to 15 characters stand here themselves
    u8 unknown_8[0xC];
    u32 length;
    u32 capacity;
};
static_assert(sizeof(LegacySboString) == 0x1C);
#pragma pack(pop)
}
