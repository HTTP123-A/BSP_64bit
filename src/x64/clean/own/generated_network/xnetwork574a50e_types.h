// xnetwork574a50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork574a50e {
#pragma pack(push, 1)
struct Object_1;
struct SessionRecordVector;
struct Object_6;
struct Object_5;
struct Object_4;
struct Object_7;
struct Object_10;
struct Object_9;
struct Object_8;
struct Object_11;
struct Object_13;
struct Object_12;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_19;
struct Object_18;
struct Object_20;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct MultiLobbyOptionRegistry;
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
struct SizedStoragePool;
struct Object_39;
struct SessionRecord;
struct Object_40;
struct GuiListbox;
struct Object_42;
struct Object_43;
struct GuiIcon;
struct Object_45;
struct Object_46;
struct Object_47;
struct GuiText;
struct SessionBrowserRow;
struct Object_50;
struct Object_51;
struct Object_52;
struct Object_53;

struct Object_1 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct SessionRecordVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SessionRecordVector) == 0xC);
struct Object_6 {
    u8 unknown_0[0x1];
    u8 field_1;
};
static_assert(sizeof(Object_6) == 0x2);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
    Object_6 field_C;
    u8 unknown_E[0x6];
    Ref<Object_7> field_14;
    s32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_4 {
    Ref<Object_4> field_0;
    u8 unknown_4[0x4];
    Ref<Object_4> field_8;
    u8 unknown_C[0x4];
    Object_5 field_10;
};
static_assert(sizeof(Object_4) == 0x2C);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_7) == 0x18);
struct Object_10 {
    u8 unknown_0[0x1];
    u8 field_1;
};
static_assert(sizeof(Object_10) == 0x2);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
    Object_10 field_C;
    u8 unknown_E[0x6];
    Ref<Object_11> field_14;
    s32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_8 {
    Ref<Object_8> field_0;
    u8 unknown_4[0x4];
    Ref<Object_8> field_8;
    u8 unknown_C[0x4];
    Object_9 field_10;
};
static_assert(sizeof(Object_8) == 0x2C);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_11) == 0x18);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_12 {
    u8 unknown_0[0x10];
    Object_13 field_10;
};
static_assert(sizeof(Object_12) == 0x1C);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Object_15> field_0;
    Ref<Object_15> field_4;
    Ref<Object_15> field_8;
    s32 field_C;
    Object_5 field_10;
};
static_assert(sizeof(Object_15) == 0x2C);
struct Object_16 {
    Ref<Object_14> field_0;
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
    Ref<Object_18> field_8;
    s32 field_C;
    Object_19 field_10;
    u8 unknown_18[0x5];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_18) == 0x20);
struct Object_20 {
    Ref<Object_17> field_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_28> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_30> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_28> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct MultiLobbyOptionRegistry {
    s32 field_0;
    Object_22 field_4;
    Object_23 field_10;
    Object_24 field_1C;
    Object_25 field_28;
    Object_26 field_34;
};
static_assert(sizeof(MultiLobbyOptionRegistry) == 0x40);
struct Object_27 {
    Ref<Object_27> field_0;
    Ref<Object_27> field_4;
    Ref<Object_27> field_8;
    u8 unknown_C[0x19];
    u8 field_25;
    u8 unknown_26[0x2];
};
static_assert(sizeof(Object_27) == 0x28);
struct Object_28 {
    Ref<Object_28> field_0;
    Ref<Object_28> field_4;
    Ref<Object_28> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_28) == 0x20);
struct Object_29 {
    Ref<Object_29> field_0;
    Ref<Object_29> field_4;
    Ref<Object_29> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_29) == 0x20);
struct Object_30 {
    Ref<Object_30> field_0;
    Ref<Object_30> field_4;
    Ref<Object_30> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_30) == 0x20);
struct Object_31 {
    u8 unknown_0[0x28];
    s32 field_28;
    u32 field_2C;
    u32 field_30;
    u8 unknown_34[0x20];
    s32 field_54;
    u8 unknown_58[0x38];
    Ref<MultiLobbyOptionRegistry> multiLobbyOptionRegistry_90;
    s32 field_94;
};
static_assert(sizeof(Object_31) == 0x98);
struct Object_32 {
    u8 unknown_0[0x10];
    Object_14 field_10;
    u8 unknown_18[0x4];
    Object_17 field_1C;
    u8 unknown_24[0x10];
    Object_14 field_34;
    u8 unknown_3C[0x7C];
    u32 field_B8;
    float field_BC;
};
static_assert(sizeof(Object_32) == 0xC0);
struct Object_33 {
    u8 unknown_0[0x728];
    u32 field_728;
    u32 field_72C;
    u8 unknown_730[0x18B4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_33) == 0x1FE8);
struct Object_34 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x44];
    s32 field_50;
};
static_assert(sizeof(Object_34) == 0x54);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Object_36 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_39 {
    Ref<Object_39> field_0;
};
static_assert(sizeof(Object_39) == 0x4);
struct SessionRecord {
    u8 unknown_0[0x1];
    SizedStoragePool hasTarget;
    u8 unknown_5[0x7];
    Object_39 field_C;
    u8 unknown_10[0x10];
    u32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x18];
    u8 field_48;
    u8 field_49;
    u8 unknown_4A[0xA];
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x2C];
    u32 field_88;
    u32 field_8C;
    s32 field_90;
    s32 field_94;
};
static_assert(sizeof(SessionRecord) == 0x98);
struct Object_40 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_40) == 0xC);
struct GuiListbox {
    u8 unknown_0[0x148];
    u8 isPaged;
    u8 unknown_149[0x1B];
    s32 firstOfPage;
};
static_assert(sizeof(GuiListbox) == 0x168);
struct Object_42 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct GuiIcon {
    u8 unknown_0[0x118];
    s32 field_118;
    s32 field_11C;
    s32 field_120;
    s32 field_124;
};
static_assert(sizeof(GuiIcon) == 0x128);
struct Object_45 {
    u8 unknown_0[0x5C];
    s32 field_5C;
};
static_assert(sizeof(Object_45) == 0x60);
struct Object_46 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_46) == 0x8);
struct Object_47 {
    u8 unknown_0[0x364];
    float field_364;
    u8 unknown_368[0x4];
    float field_36C;
    Vec3 field_370;
    float field_37C;
    u8 unknown_380[0x4];
    float field_384;
    Vec3 field_388;
    float field_394;
    u8 unknown_398[0x4];
    float field_39C;
    Vec3 field_3A0;
    float field_3AC;
    u8 unknown_3B0[0x4];
    float field_3B4;
    Vec3 field_3B8;
    float field_3C4;
    u8 unknown_3C8[0x4];
    float field_3CC;
    Vec3 field_3D0;
    float field_3DC;
    u8 unknown_3E0[0x4];
    float field_3E4;
    Vec3 field_3E8;
    float field_3F4;
    u8 unknown_3F8[0x4];
    float field_3FC;
    Vec3 field_400;
    float field_40C;
    u8 unknown_410[0x4];
    float field_414;
    Vec3 field_418;
};
static_assert(sizeof(Object_47) == 0x424);
struct GuiText {
    u32 table;
};
static_assert(sizeof(GuiText) == 0x4);
struct SessionBrowserRow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionBrowserRow) == 0x4);
struct Object_50 {
    Ref<Object_51> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_50) == 0x8);
struct Object_51 {
    u8 field_0;
};
static_assert(sizeof(Object_51) == 0x1);
struct Object_52 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_52) == 0x8);
struct Object_53 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_53) == 0x4);
#pragma pack(pop)
}
