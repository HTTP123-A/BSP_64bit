#pragma once
#include "../auto/auto_support.h"

namespace game::h9926a0 {
#pragma pack(push, 1)
struct StdBasicStreambuf {
    u32 table;
    u8 unknown_4[0x38];
    s32 field_3C;
    u8 unknown_40[0x1];
    u8 field_41;
    u8 unknown_42[0x2];
    s32 field_44;
    u8 field_48;
    u8 unknown_49[0x3];
    s32 file;
};
static_assert(sizeof(StdBasicStreambuf) == 0x50);
struct StdIos {
    u32 table;
    s32 field_4;
    u32 state;
    u8 unknown_C[0x1C];
    Ref<StdBasicStreambuf> buffer;
    s32 tie;
    char fill;
    u8 unknown_31[0x3];
};
static_assert(sizeof(StdIos) == 0x34);
struct BaseOffsets {
    s32 own;
    s32 ios;
};
struct StdIfstream {
    Ref<const BaseOffsets> offsets;
    s32 count;
    StdBasicStreambuf buffer;
    StdIos iosBase;                                                       // only in a complete object; a derived class puts it elsewhere

    StdIos* ios() { return pointer<StdIos>(addressOf(this) + offsets->ios); }
};
#pragma pack(pop)
}
