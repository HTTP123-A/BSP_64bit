#pragma once
#include "../auto/auto_support.h"

namespace game::h45d230 {
#pragma pack(push, 1)
struct MovieRecord;

struct MovieRecord {
    u8 unknown_0[0x8];
    String field_8;
    u8 field_10;
    u8 unknown_11[0x3];
    String field_14;
    u8 field_1C;
    u8 unknown_1D[0x3];
    String field_20;
    u8 field_28;
    u8 unknown_29[0x3];
    String field_2C;
    u8 field_34;
    u8 unknown_35[0x3];
    String field_38;
    String field_40;
    u8 field_48;
    u8 unknown_49[0x3];
    String field_4C;
    u8 field_54;
    u8 unknown_55[0x3];
};
static_assert(sizeof(MovieRecord) == 0x58);
#pragma pack(pop)
}
