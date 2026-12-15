#pragma once
#include "../auto/auto_support.h"

namespace game::h864fd0 {
#pragma pack(push, 1)
struct Object_1;
struct UnitGunneryVisibility;

struct Object_1 {
    u8 unknown_0[0x68];
    Ref<UnitGunneryVisibility> unitGunneryVisibility_68;
};
static_assert(sizeof(Object_1) == 0x6C);
struct UnitGunneryVisibility {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitGunneryVisibility) == 0x4);
#pragma pack(pop)
}
