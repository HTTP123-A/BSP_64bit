#pragma once
#include "../auto/auto_support.h"

namespace game::hbbab40 {
#pragma pack(push, 1)
struct NamedRecord {
    String name;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 pad_11[3];
    s32 field_14;
};
static_assert(sizeof(NamedRecord) == 0x18);



#pragma pack(pop)
}
