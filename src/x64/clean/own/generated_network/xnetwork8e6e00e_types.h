// xnetwork8e6e00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork8e6e00e {
#pragma pack(push, 1)
struct SessionMessage67;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct SessionMessage68;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_14;
struct SessionMessage69;
struct Object_15;
struct BitCursor;
struct Object_17;
struct LuaBinding;
struct Object_20;
struct MissionProgress;
struct Object_21;
struct Object_22;
struct Object_24;
struct BSP;
struct Landscape;

struct SessionMessage67 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 field_18;
    String field_1C;
    s32 field_24;
    s32 field_28;
    u16 field_2C;
    u16 field_2E;
};
static_assert(sizeof(SessionMessage67) == 0x30);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<String> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_4) == 0x178);
struct Object_5 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_5) == 0x178);
struct Object_6 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_6) == 0x178);
struct Object_7 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_7) == 0x178);
struct SessionMessage68 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 field_18;
    u16 field_1C;
    u8 unknown_1E[0x2];
    float field_20;
    u16 field_24;
    u16 field_26;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    float field_34;
    s32 field_38;
    String field_3C;
};
static_assert(sizeof(SessionMessage68) == 0x44);
struct Object_9 {
    Ref<Object_10> field_0;
    s32 field_4;
    s32 field_8;
    u16 field_C;
    u16 field_E;
    s32 field_10;
    float field_14;
    float field_18;
    s32 field_1C;
    String field_20;
};
static_assert(sizeof(Object_9) == 0x28);
struct Object_10 {
    u8 unknown_0[0x8];
    Ref<Object_11> field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_12) == 0x178);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_17> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct SessionMessage69 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    Object_14 field_18;
    u32 field_28;
};
static_assert(sizeof(SessionMessage69) == 0x2C);
struct Object_15 {
    u16 field_0;
    u8 unknown_2[0x2];
    s32 field_4;
    s32 field_8;
    Ref<void> field_C;
    String field_10;
    u32 field_18;
};
static_assert(sizeof(Object_15) == 0x1C);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_17 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_17) == 0x8);
struct LuaBinding {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    s32 maximum00d7a248;
    s32 count;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    u8 unknown_80[0x9C];
    s32 field_11C;
    s32 field_120;
    s32 field_124;
    s32 field_128;
    s32 field_12C;
    s32 field_130;
    u8 field_134;
    u8 unknown_135[0x47];
    s32 field_17C;
    s32 field_180;
    s32 field_184;
    s32 field_188;
    s32 field_18C;
};
static_assert(sizeof(LuaBinding) == 0x190);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct MissionProgress {
    u8 unknown_0[0x18];
    Object_20 sumOnline;
};
static_assert(sizeof(MissionProgress) == 0x20);
struct Object_21 {
    Ref<Object_20> field_0;
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    Ref<Object_22> field_0;
    u8 unknown_4[0x10];
    s32 field_14;
};
static_assert(sizeof(Object_22) == 0x18);
struct Object_24 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct BSP {
    u8 unknown_0[0x2C];
    s32 field_2C;
    u8 unknown_30[0x17C];
    Object_24 field_1AC;
};
static_assert(sizeof(BSP) == 0x1B4);
struct Landscape {
    u8 unknown_0[0x180];
    s32 field_180;
};
static_assert(sizeof(Landscape) == 0x184);
#pragma pack(pop)
}
