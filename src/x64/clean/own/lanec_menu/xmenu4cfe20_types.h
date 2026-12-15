// xmenu4cfe20_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu4cfe20 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct CommandList;
struct Object_10;
struct SubmarineClass;
struct Object_12;
struct CharacterString;
struct Logic_error_std;
struct Object_17;
struct Object_16;
struct NetworkPacketStatistics;
struct SessionMessage;
struct BitCursor;
struct Object_18;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_48;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_2> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_2> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_5> field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_5> field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
    s32 field_C;
    u8 unknown_10[0x9];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_8) == 0x1C);
struct CommandList {
    s32 field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
};
static_assert(sizeof(CommandList) == 0xC);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct SubmarineClass {
    u8 unknown_0[0x80C];
    Ref<Object_12> field_80C;
};
static_assert(sizeof(SubmarineClass) == 0x810);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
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
struct Object_17 {
    u8 unknown_0[0xC];
    u16 field_C;
    u16 field_E;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_16 {
    u8 items_0[1];
    u8 unknown_1[0xEEF];
    u16 field_EF0;
    u16 field_EF2;
};
static_assert(sizeof(Object_16) == 0xEF4);
struct NetworkPacketStatistics {
    u8 unknown_0[0x4];
    u8 items_4[1];
    u8 unknown_5[0x7628F7];
    Ref<Object_23> field_7628FC;
    u8 field_762900;
    u8 unknown_762901[0x57];
    u32 field_762958;
    u32 field_76295C;
    s32 field_762960;
    float field_762964;
    s32 field_762968;
    u8 unknown_76296C[0x202C];
    u32 field_764998;
    u8 unknown_76499C[0xC];
    u8 field_7649A8;
    u8 unknown_7649A9[0x3];
};
static_assert(sizeof(NetworkPacketStatistics) == 0x7649AC);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct BitCursor {
    s32 field_0;
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_18 {
    u16 field_0;
    u8 unknown_2[0x6];
    u32 field_8;
    u8 unknown_C[0xC];
    SessionMessage field_18;
    BitCursor field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_18) == 0x2C);
struct Object_21 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_22) == 0x14);
struct Object_23 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_23) == 0x1C);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    Ref<Object_24> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    Ref<Object_26> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    Ref<Object_30> field_0;
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    Ref<Object_33> field_0;
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct Object_38 {
    Ref<Object_37> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    Ref<Object_41> field_0;
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
struct Object_42 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_42) == 0xC);
struct Object_43 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_44 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_44) == 0xC);
struct Object_45 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_45) == 0x8);
struct Object_46 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_46) == 0xC);
struct Object_47 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_47) == 0x8);
struct Object_48 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_48) == 0x4);
#pragma pack(pop)
}
