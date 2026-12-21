// xmenu73c960e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu73c960e {
#pragma pack(push, 1)
struct Object_2;
struct StringMap;
struct LocaleTableManager;
struct Unit;
struct Object_6;
struct LargeReconPlaneUnitInstance;
struct SessionMessage;
struct Object_9;
struct Object_10;
struct MovieKeyframe;
struct Object_12;
struct MovieCameraKeyframe;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct BitCursor;
struct Object_20;
struct Object_21;
struct Object_22;
struct MissionLuaHost;
struct Object_24;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct StringMap {
    u8 unknown_0[0x4000];
    s32 field_4000;
};
static_assert(sizeof(StringMap) == 0x4004);
struct LocaleTableManager {
    s32 vtable;
    Object_2 tableNames;
    StringMap buckets;
    String languageName;
    u8 unknown_4020[0x4];
    s32 field_4024;
    s32 field_4028;
    s32 field_402C;
    u8 unknown_4030[0x4];
    s32 field_4034;
    s32 field_4038;
    s32 field_403C;
};
static_assert(sizeof(LocaleTableManager) == 0x4040);
struct Unit {
    u8 unknown_0[0x2F4];
    u8 unknown_2F4[0x8];                     // the visibility and its target: units::RoleState (own/ships/role_state.h)
};
static_assert(sizeof(Unit) == 0x2FC);
struct Object_6 {
    u8 unknown_0[0x2F0];
    u8 unknown_2F0[0xC];                     // forced visibility, visibility and its target: units::RoleState (own/ships/role_state.h)
};
static_assert(sizeof(Object_6) == 0x2FC);
struct LargeReconPlaneUnitInstance {
    u8 unknown_0[0x15C];
    String field_15C;
};
static_assert(sizeof(LargeReconPlaneUnitInstance) == 0x164);
struct SessionMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_9 {
    u8 unknown_0[0x1A08];
    Ref<MissionLuaHost> missionLuaHost_1A08;
    u8 unknown_1A0C[0x5D8];
    s32 field_1FE4;
};
static_assert(sizeof(Object_9) == 0x1FE8);
struct Object_10 {
    u8 unknown_0[0x38C];
    s32 field_38C;
};
static_assert(sizeof(Object_10) == 0x390);
struct MovieKeyframe {
    u8 unknown_0[0x1C];
    Ref<Object_20> field_1C;
    u8 unknown_20[0x4];
    u8 eval4c;
    u8 field_25;
    u8 field_26;
    u8 field_27;
    u8 field_28;
    u8 unknown_29[0x3];
    s32 field_2C;
    u8 up58;
    u8 unknown_31[0x3];
    u32 field_34;
    u8 unknown_38[0x20];
    u32 zoomC4;
    u8 unknown_5C[0x68];
    s32 field_C4;
    u8 unknown_C8[0x4];
    s32 field_CC;
    u8 unknown_D0[0x4];
    s32 field_D4;
    u8 field_D8;
    u8 field_D9;
    u8 unknown_DA[0x2];
    u8 field_DC;
    u8 unknown_DD[0x7];
    Ref<Object_24> field_E4;
    u8 unknown_E8[0x4];
    Ref<Object_12> field_EC;
    s32 field_F0;
    s32 field_F4;
    s32 field_F8;
};
static_assert(sizeof(MovieKeyframe) == 0xFC);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct MovieCameraKeyframe {
    u8 unknown_0[0x4];
    Ref<Object_16> idDa;
    u8 unknown_8[0x2C];
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    u8 unknown_4C[0x78];
    float field_C4;
    float field_C8;
    u8 unknown_CC[0x18];
    Ref<Object_18> field_E4;
    u8 unknown_E8[0x8];
    float field_F0;
    float field_F4;
    s32 field_F8;
    s32 field_FC;
    u8 unknown_100[0x710];
    float field_810;
    float field_814;
    float field_818;
};
static_assert(sizeof(MovieCameraKeyframe) == 0x81C);
struct Object_14 {
    u8 unknown_0[0x74];
    Ref<Object_15> field_74;
};
static_assert(sizeof(Object_14) == 0x78);
struct Object_15 {
    u8 unknown_0[0x394];
    u32 field_394;
    u8 unknown_398[0x18];
    float field_3B0;
};
static_assert(sizeof(Object_15) == 0x3B4);
struct Object_16 {
    u8 unknown_0[0x74];
    Ref<Object_17> field_74;
};
static_assert(sizeof(Object_16) == 0x78);
struct Object_17 {
    u8 unknown_0[0x390];
    u8 field_390;
    u8 unknown_391[0x3];
};
static_assert(sizeof(Object_17) == 0x394);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_20 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_20) == 0x178);
struct Object_21 {
    s32 field_0;
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    Ref<Object_22> field_0;
};
static_assert(sizeof(Object_22) == 0x4);
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaHost) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
#pragma pack(pop)
}
