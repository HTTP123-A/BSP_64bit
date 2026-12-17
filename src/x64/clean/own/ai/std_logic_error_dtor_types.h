#pragma once
#include "../auto/auto_support.h"

namespace game::ai_std_logic_error_dtor {
#pragma pack(push, 1)
struct Logic_error_std;

struct Logic_error_std {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    u32 field_24;
};
static_assert(sizeof(Logic_error_std) == 0x28);
#pragma pack(pop)
}
