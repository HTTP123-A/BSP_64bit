// xmenuaafee0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuaafee0e {
#pragma pack(push, 1)
struct GuiMovie;
struct Object_3;
struct GuiText;
struct Object_5;
struct Object_6;
struct LuaObject;
struct Object_8;
struct LuaStateOwner;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct GuiIconState;
struct Object_17;
struct GuiIcon;
struct Object_18;
struct TaggedValue;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct GuiRecord;
struct Object_28;
struct Object_29;
struct Object_30;
struct GuiWidget;
struct MovieDecoder;
struct Object_33;
struct Object_34;

struct GuiMovie {
    u8 unknown_0[0x4];
    u32 playerF0;
    u32 layoutX;
    u8 unknown_C[0xC];
    float pivot;
    float field_1C;
    u8 unknown_20[0x50];
    Ref<GuiWidget> parent;
    u8 unknown_74[0x7C];
    Ref<MovieDecoder> source;
    u8 unknown_F4[0x4];
    s32 field_F8;
    String button;
    u8 subtitlesRunning;
    u8 field_105;
    u8 unknown_106[0x2];
    Ref<GuiText> subtitleText;
    u8 unknown_10C[0x8];
    u32 field_114;
    u8 unknown_118[0x4];
    s32 zero3B8;
};
static_assert(sizeof(GuiMovie) == 0x120);
struct Object_3 {
    float field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct GuiText {
    u8 unknown_0[0x1C];
    float field_1C;
    u8 unknown_20[0xE0];
    s32 alignment;
};
static_assert(sizeof(GuiText) == 0x104);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_8 {
    s32 field_0;
    Ref<char> sizedStoragePool_4;
    LuaObject field_8;
    u8 unknown_C[0x10];
    Object_3 field_1C;
    LuaObject field_24;
    u8 unknown_28[0x10];
    float field_38;
    Ref<Object_13> field_3C;
    float field_40;
    float field_44;
    String field_48;
    LuaObject field_50;
    u8 unknown_54[0x10];
    LuaObject field_64;
    u8 unknown_68[0x10];
    LuaObject field_78;
};
static_assert(sizeof(Object_8) == 0x7C);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_10 {
    u8 unknown_0[0xD];
    u8 field_D;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    Ref<char> sizedStoragePool_0;
    Ref<char> sizedStoragePool_4;
    float field_8;
    float field_C;
    u8 field_10;
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_12 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    Ref<char> sizedStoragePool_0;
    Ref<char> sizedStoragePool_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    Ref<GuiText> guiText_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
    float field_20;
};
static_assert(sizeof(Object_14) == 0x24);
struct GuiIconState {
    Ref<Object_30> texture;
    u8 unknown_4[0x8];
    float left;
    float top;
    float right;
    float bottom;
    float uv;
    float field_20;
    float field_24;
    float field_28;
    u8 unknown_2C[0x10];
    u8 loading;
    u8 field_3D;
    u8 unknown_3E[0x2];
};
static_assert(sizeof(GuiIconState) == 0x40);
struct Object_17 {
    float field_0;
};
static_assert(sizeof(Object_17) == 0x4);
struct GuiIcon {
    u8 unknown_0[0x18];
    Object_17 pivot;
    u8 unknown_1C[0x4];
    Object_17 size;
    float field_24;
    u8 unknown_28[0xC4];
    u16 currentState;
    u8 unknown_EE[0x6];
    s32 firstPair;
    s32 field_F8;
    u8 unknown_FC[0x4];
    u8 filterAllowed;
    u8 loadsDelayed;
    u8 unknown_102[0x2];
    s32 field_104;
    s32 field_108;
    u8 field_10C;
    u8 unknown_10D[0x3];
    s32 blendState;
    float blendAmount;
    u8 unknown_118[0x18];
    float rotationSpeed;
};
static_assert(sizeof(GuiIcon) == 0x134);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct TaggedValue {
    u32 tag;
    s32 value;
};
static_assert(sizeof(TaggedValue) == 0x8);
struct Object_20 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x10];
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    Object_17 field_2C;
    u8 unknown_30[0x4];
    Object_17 field_34;
};
static_assert(sizeof(Object_21) == 0x38);
struct Object_22 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    Ref<Object_23> field_0;
    u8 unknown_4[0x8];
    u32 field_C;
    u8 unknown_10[0x24];
    float field_34;
    float field_38;
    u8 field_3C;
    u8 field_3D;
    u8 unknown_3E[0x2];
};
static_assert(sizeof(Object_25) == 0x40);
struct Object_26 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct GuiRecord {
    Ref<Object_29> field_0;
    String field_4;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    u8 field_3C;
    u8 field_3D;
    u8 unknown_3E[0x2];
};
static_assert(sizeof(GuiRecord) == 0x40);
struct Object_28 {
    Ref<Object_29> field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    u8 field_3C;
    u8 field_3D;
    u8 unknown_3E[0x2];
};
static_assert(sizeof(Object_28) == 0x40);
struct Object_29 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct MovieDecoder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieDecoder) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
#pragma pack(pop)
}
