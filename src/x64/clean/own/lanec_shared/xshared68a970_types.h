// xshared68a970_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared68a970 {
#pragma pack(push, 1)
struct GuiListbox;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Vtable_CF8390;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct LandingSlotMessage;
struct SessionMessage;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct FrontEnd;

struct GuiListbox {
    u8 vtable;
    u8 unknown_1[0x3];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_3) == 0x18);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Vtable_CF8390 {
    s32 field_0;
};
static_assert(sizeof(Vtable_CF8390) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_12) == 0x14);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_13) == 0x18);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_14) == 0x14);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_16) == 0x14);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_17) == 0x14);
struct LandingSlotMessage {
    s32 field_0;
};
static_assert(sizeof(LandingSlotMessage) == 0x4);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_22) == 0x14);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_23) == 0x18);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_24) == 0x14);
struct Object_25 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_25) == 0x18);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_28> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    s32 field_0;
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    Ref<Object_29> field_0;
    Ref<Ref<Object_29>> field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_29>> field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct FrontEnd {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEnd) == 0x4);
#pragma pack(pop)
}
