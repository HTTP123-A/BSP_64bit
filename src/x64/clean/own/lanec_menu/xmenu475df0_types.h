// xmenu475df0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu475df0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Vector4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Entity;
struct Object_18;
struct HudMapScreen;
struct Object_19;
struct Object_20;
struct Object_21;
struct HudShipScreen45;
struct Unit;
struct Object_24;
struct Object_25;
struct RepairTask;
struct Object_27;
struct Object_28;
struct ResourceItem;
struct Object_31;
struct Object_32;
struct FileStore;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_38;
struct Object_37;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct VFS;
struct StringBuilder;
struct PostprocessPairs;
struct Object_47;
struct SkinItem;
struct AirField;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    Ref<Object_2> field_0;
    Ref<Object_2> field_4;
    Ref<Object_2> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Vector4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector4) == 0x10);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_6> field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_6> field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
    Ref<Object_9> field_8;
    s32 field_C;
    u8 unknown_10[0x1];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    Ref<Object_12> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    Ref<Object_15> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct HudMapScreen {
    u8 unknown_0[0x4F4];
    Object_18 field_4F4;
};
static_assert(sizeof(HudMapScreen) == 0x4FC);
struct Object_19 {
    Ref<Object_18> field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    Ref<Object_20> field_0;
    u8 unknown_4[0xC];
    Ref<Object_21> field_10;
};
static_assert(sizeof(Object_20) == 0x14);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<AirField> airField_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct HudShipScreen45 {
    u8 unknown_0[0xF8];
    Ref<Object_24> field_F8;
    u8 unknown_FC[0x88];
    Ref<Unit> unit_184;
};
static_assert(sizeof(HudShipScreen45) == 0x188);
struct Unit {
    u8 unknown_0[0x284];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
};
static_assert(sizeof(Unit) == 0x288);
struct Object_24 {
    u32 table;
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x88];
    s32 field_88;
};
static_assert(sizeof(Object_25) == 0x8C);
struct RepairTask {
    u8 unknown_0[0x18];
    Ref<Object_28> byte44;
    s32 field_1C;
};
static_assert(sizeof(RepairTask) == 0x20);
struct Object_27 {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct Object_28 {
    u8 items_0[1];
};
static_assert(sizeof(Object_28) == 0x1);
struct ResourceItem {
    s32 table;
};
static_assert(sizeof(ResourceItem) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_31) == 0x10);
struct Object_32 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct FileStore {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(FileStore) == 0x8);
struct Object_34 {
    Ref<FileStore> fileStore_0;
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    Ref<FileStore> fileStore_0;
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    u8 unknown_0[0x8];
    Ref<Object_38> field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    Ref<Object_40> field_14;
    s32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    u16 field_34;
    u8 unknown_36[0x1];
    u8 field_37;
    u8 unknown_38[0x3C];
    s32 field_74;
};
static_assert(sizeof(Object_36) == 0x78);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct Object_37 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    u8 items_10[1];
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_37) == 0x14);
struct Object_39 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_39) == 0xC);
struct Object_40 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
};
static_assert(sizeof(Object_40) == 0x10);
struct Object_41 {
    u8 unknown_0[0x4];
    Ref<Object_42> field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    Ref<Object_42> field_0;
};
static_assert(sizeof(Object_42) == 0x4);
struct Object_43 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct VFS {
    u8 unknown_0[0x79];
    u8 field_79;
    u8 unknown_7A[0x2];
};
static_assert(sizeof(VFS) == 0x7C);
struct StringBuilder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StringBuilder) == 0x4);
struct PostprocessPairs {
    Ref<Object_47> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PostprocessPairs) == 0xC);
struct Object_47 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_47) == 0x4);
struct SkinItem {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x4];
    u32 field_10;
    u8 unknown_14[0x8];
    u32 field_1C;
};
static_assert(sizeof(SkinItem) == 0x20);
struct AirField {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirField) == 0x4);
#pragma pack(pop)
}
