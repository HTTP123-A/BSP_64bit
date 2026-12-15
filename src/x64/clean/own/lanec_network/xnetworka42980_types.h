// xnetworka42980_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka42980 {
#pragma pack(push, 1)
struct XLiveSessionInfo;
struct XLiveSystem;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;

struct XLiveSessionInfo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveSessionInfo) == 0x4);
struct XLiveSystem {
    u8 unknown_0[0x2098];
    XLiveSessionInfo field_2098;
    u8 unknown_209C[0x154];
    s32 field_21F0;
    u8 unknown_21F4[0x1C];
    Ref<Object_3> field_2210;
};
static_assert(sizeof(XLiveSystem) == 0x2214);
struct Object_3 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
    u8 unknown_1FE8[0x8];
    u32 field_1FF0;
};
static_assert(sizeof(Object_3) == 0x1FF4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
#pragma pack(pop)
}
