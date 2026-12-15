// xships815600e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships815600e {
#pragma pack(push, 1)
struct Object_2;
struct UnitPoseHistoryRing;
struct SubmarineUnit;
struct SessionMessage;
struct Object_5;
struct Object_7;
struct LeakManager;
struct Object_9;
struct ShipUnit;
struct Object_10;
struct TaggedValue;
struct Object_12;
struct WeaponDirector;
struct UnitInstance;
struct Object_16;
struct Object_18;
struct Object_17;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct UnitController;
struct Model;

struct Object_2 {
    float field_0;
    u8 unknown_4[0x14];
    u32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct UnitPoseHistoryRing {
    s32 vptr;
    s32 criticalSection;
    u8 unknown_8[0x10];
    Object_2 field_18;
    u8 unknown_34[0x39C];
    float field_3D0;
    float field_3D4;
    float field_3D8;
};
static_assert(sizeof(UnitPoseHistoryRing) == 0x3DC);
struct SubmarineUnit {
    u8 unknown_0[0x538];
    Ref<Object_5> field_538;
};
static_assert(sizeof(SubmarineUnit) == 0x53C);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x10C];
    s32 field_110;
    s32 field_114;
};
static_assert(sizeof(SessionMessage) == 0x118);
struct Object_5 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_5) == 0x74);
struct Object_7 {
    s32 field_0;
    u8 unknown_4[0x14];
    u32 field_18;
};
static_assert(sizeof(Object_7) == 0x1C);
struct LeakManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LeakManager) == 0x4);
struct Object_9 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct ShipUnit {
    u8 unknown_0[0x738];
    Ref<WeaponDirector> weaponDirector_738;
    u8 unknown_73C[0xEC];
    float field_828;
    u8 unknown_82C[0x154];
    s32 field_980;
    s32 field_984;
    u8 unknown_988[0x18];
    s32 field_9A0;
    s32 field_9A4;
    u8 unknown_9A8[0x18];
    s32 field_9C0;
    u8 unknown_9C4[0x14];
    float field_9D8;
    float field_9DC;
    u8 unknown_9E0[0x4];
    u8 field_9E4;
    u8 field_9E5;
    u8 unknown_9E6[0x202];
    Object_7 field_BE8;
    u8 unknown_C04[0x394];
    s32 field_F98;
    u8 unknown_F9C[0x7C];
    Ref<UnitController> unitController_1018;
    u8 unknown_101C[0x30];
    s32 field_104C;
    u8 unknown_1050[0x84];
    LeakManager field_10D4;
    u8 unknown_10D8[0x58];
    s32 field_1130;
    Object_9 field_1134;
    u8 unknown_113C[0x10];
    s32 field_114C;
    u8 unknown_1150[0xC];
    s32 field_115C;
    u32 field_1160;
};
static_assert(sizeof(ShipUnit) == 0x1164);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct TaggedValue {
    s32 tag;
    s32 value;
};
static_assert(sizeof(TaggedValue) == 0x8);
struct Object_12 {
    s32 field_0;
    float field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct UnitInstance {
    u8 unknown_0[0x48];
    Ref<Object_24> field_48;
    u8 unknown_4C[0x4EC];
    Ref<Object_16> field_538;
};
static_assert(sizeof(UnitInstance) == 0x53C);
struct Object_16 {
    u8 unknown_0[0x710];
    Ref<Ref<Object_17>> field_710;
    s32 field_714;
};
static_assert(sizeof(Object_16) == 0x718);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_17 {
    u8 unknown_0[0x8];
    Object_18 field_8;
    u8 unknown_14[0x4];
    u8 field_18;
    u8 unknown_19[0x3];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_17) == 0x2C);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0xC];
    Ref<Model> model_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u32 table;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_23) == 0x18);
struct Object_24 {
    u8 unknown_0[0x44];
    Ref<Object_24> field_44;
    u8 unknown_48[0x318];
    Ref<Object_25> field_360;
};
static_assert(sizeof(Object_24) == 0x364);
struct Object_25 {
    u8 unknown_0[0x160];
    Ref<Object_26> field_160;
};
static_assert(sizeof(Object_25) == 0x164);
struct Object_26 {
    u8 unknown_0[0xC];
    Ref<Model> model_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct Object_27 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct UnitController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitController) == 0x4);
struct Model {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Model) == 0x4);
#pragma pack(pop)
}
