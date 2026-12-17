#pragma once
#include "../auto/auto_support.h"

namespace game::ships_string_split_quoted {
#pragma pack(push, 1)
struct Object_2;

struct Object_2 {                                                         // std::string of the library: short texts lie inside
    u8 unknown_0[0x4];
    union { char inside[16]; Ref<char> outside; };
    u32 length;
    u32 field_18;                                                         // room; 16 and more: outside
};
static_assert(sizeof(Object_2) == 0x1C);
#pragma pack(pop)
}
