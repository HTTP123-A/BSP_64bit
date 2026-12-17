#pragma once
#include "../auto/auto_support.h"

namespace game::shared_reference_pointer_range_release {
#pragma pack(push, 1)
struct ReferencePointerRange;
struct Object_2;

struct ReferencePointerRange {
    Ref<Object_2> field_0;
    u32 field_4;
};
static_assert(sizeof(ReferencePointerRange) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
#pragma pack(pop)
}
