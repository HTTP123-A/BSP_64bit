#pragma once
#include "../auto/auto_support.h"

namespace game::shared_containers_pairvector_throwlengtherror {
#pragma pack(push, 1)
struct CharacterString;
struct Logic_error_std;

struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
#pragma pack(pop)
}
