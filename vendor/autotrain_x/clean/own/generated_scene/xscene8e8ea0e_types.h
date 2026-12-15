// xscene8e8ea0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8e8ea0e {
#pragma pack(push, 1)
struct Length_error_std;
struct Object_2;
struct Object_4;
struct Object_3;
struct CharacterString;
struct Logic_error_std;
struct Object_7;
struct CommandBuildingPowerupBinding;
struct PowerupClassMap;
struct PowerupClass;
struct SessionMessage69;
struct Object_11;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct PowerupRandomNameMap;
struct Object_18;
struct Object_19;
struct SessionMessage67;
struct PowerupItem;
struct Observer;
struct Unit;
struct Object_25;
struct Object_26;
struct Object_27;
struct SceneProperty;
struct SizedStoragePool;
struct SceneTokenizer;
struct Object_31;
struct Object_32;
struct ScenePropertyBag;
struct PowerUpManager;
struct WarningManager;

struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    u32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_2 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_3> field_4;
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    Object_4 field_C;
    u32 field_14;
    u8 unknown_18[0xE0];
    u8 field_F8;
    u8 field_F9;
    u8 unknown_FA[0x2];
};
static_assert(sizeof(Object_3) == 0xFC);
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
struct Object_7 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_3> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_7) == 0xC);
struct CommandBuildingPowerupBinding {
    s32 field_0;
    Ref<Observer> observer_4;
    Ref<Object_26> field_8;
    u8 unknown_C[0x14];
    Length_error_std items_20[1];
};
static_assert(sizeof(CommandBuildingPowerupBinding) == 0x2C);
struct PowerupClassMap {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(PowerupClassMap) == 0x8);
struct PowerupClass {
    u8 unknown_0[0xE4];
    u32 field_E4;
};
static_assert(sizeof(PowerupClass) == 0xE8);
struct SessionMessage69 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage69) == 0x4);
struct Object_11 {
    s32 field_0;
    SessionMessage69 field_4;
    u8 unknown_8[0x14];
    u32 field_1C;
    u8 unknown_20[0xC];
    u32 field_2C;
};
static_assert(sizeof(Object_11) == 0x30);
struct Object_13 {
    u8 unknown_0[0x19CC];
    Ref<Object_14> field_19CC;
    u8 unknown_19D0[0x520];
    u32 field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_13) == 0x1FE8);
struct Object_14 {
    u8 unknown_0[0x16C];
    Ref<Object_15> field_16C;
};
static_assert(sizeof(Object_14) == 0x170);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    Ref<Object_16> field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x5EA];
    s32 field_760;
};
static_assert(sizeof(Object_16) == 0x764);
struct PowerupRandomNameMap {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(PowerupRandomNameMap) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    Ref<PowerupRandomNameMap> powerupRandomNameMap_0;
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct SessionMessage67 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage67) == 0x4);
struct PowerupItem {
    u8 unknown_0[0x10];
    u32 modifiers;
    u8 unknown_14[0x8];
    SessionMessage67 field_1C;
};
static_assert(sizeof(PowerupItem) == 0x20);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Unit {
    u8 unknown_0[0x54];
    s32 side;
};
static_assert(sizeof(Unit) == 0x58);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
    Ref<CommandBuildingPowerupBinding> commandBuildingPowerupBinding_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct SceneProperty {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneProperty) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct SceneTokenizer {
    u8 base;
    u8 field_1;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(SceneTokenizer) == 0x8);
struct Object_31 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    s32 field_0;
};
static_assert(sizeof(Object_32) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct PowerUpManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PowerUpManager) == 0x4);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
#pragma pack(pop)
}
