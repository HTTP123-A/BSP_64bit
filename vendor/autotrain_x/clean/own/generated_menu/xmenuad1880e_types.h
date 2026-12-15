// xmenuad1880e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuad1880e {
#pragma pack(push, 1)
struct GuiRecord2C;
struct Object_4;
struct GuiFrameBox;
struct Object_5;
struct SizedStoragePool;
struct Object_7;
struct GuiTextureRef;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_17;
struct GuiAnimIcon;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct TaggedValue;
struct Object_23;
struct LogicalTextureBase;
struct Object_25;

struct GuiRecord2C {
    Ref<Object_14> field_0;
    String field_4;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
    Ref<Object_7> field_30;
};
static_assert(sizeof(GuiRecord2C) == 0x34);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct GuiFrameBox {
    u8 unknown_0[0x18];
    float pivot;
    float field_1C;
    float size;
    float field_24;
    u8 unknown_28[0xC4];
    u16 stateIndex;
    u8 unknown_EE[0x2];
    Object_4 states;
};
static_assert(sizeof(GuiFrameBox) == 0xFC);
struct Object_5 {
    Ref<LogicalTextureBase> logicalTextureBase_0;
    u8 unknown_4[0x28];
    u32 field_2C;
};
static_assert(sizeof(Object_5) == 0x30);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<GuiRecord2C> guiRecord2C_4;
    Ref<GuiRecord2C> guiRecord2C_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct GuiTextureRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiTextureRef) == 0x4);
struct Object_9 {
    Ref<Object_7> field_0;
    Ref<void> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct GuiAnimIcon {
    u8 unknown_0[0xEC];
    u16 field_EC;
    u8 unknown_EE[0x2];
    Object_17 field_F0;
    u8 unknown_FC[0x3C];
    float field_138;
    s32 field_13C;
    u8 field_140;
    u8 field_141;
    u8 startsAtFirst;
    u8 unknown_143[0x1];
};
static_assert(sizeof(GuiAnimIcon) == 0x144);
struct Object_18 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct TaggedValue {
    s32 tag;
    s32 value;
};
static_assert(sizeof(TaggedValue) == 0x8);
struct Object_23 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_23) == 0x8);
struct LogicalTextureBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LogicalTextureBase) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
#pragma pack(pop)
}
