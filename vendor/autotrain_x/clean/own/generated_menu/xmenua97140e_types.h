// xmenua97140e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenua97140e {
#pragma pack(push, 1)
struct Object_3;
struct TextListenerBase;
struct Object_4;
struct Object_7;
struct Object_6;
struct InputInstanceGuid;
struct Object_10;
struct Object_9;
struct Object_8;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Bad_alloc_std;
struct GuiListbox;
struct Object_19;
struct Object_20;
struct TaggedValue;
struct Object_22;
struct Object_23;

struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct TextListenerBase {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    String field_8;
    String field_10;
    String field_18;
    u8 unknown_20[0x8];
    Object_3 field_28;
};
static_assert(sizeof(TextListenerBase) == 0x34);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_4) == 0x1C);
struct Object_7 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_7) == 0x2);
struct Object_6 {
    u8 field_0;
    Object_7 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_6) == 0x4);
struct InputInstanceGuid {
    u8 field_0;
    u8 items_1[3];
    u32 field_4;
};
static_assert(sizeof(InputInstanceGuid) == 0x8);
struct Object_10 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_10) == 0x2);
struct Object_9 {
    u8 field_0;
    Object_10 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_8 {
    u8 field_0;
    u8 items_1[3];
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    Ref<Object_13> field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x114];
    s32 field_114;
    u8 unknown_118[0x4];
    u8 field_11C;
    u8 field_11D;
    u8 field_11E;
    u8 unknown_11F[0x9];
    float field_128;
    u8 unknown_12C[0x10];
    float field_13C;
    u8 unknown_140[0x4];
    s32 field_144;
    u8 unknown_148[0x28];
    s32 field_170;
    s32 field_174;
};
static_assert(sizeof(GuiListbox) == 0x178);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct TaggedValue {
    s32 tag;
    s32 value;
};
static_assert(sizeof(TaggedValue) == 0x8);
struct Object_22 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
#pragma pack(pop)
}
