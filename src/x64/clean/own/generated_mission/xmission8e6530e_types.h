// xmission8e6530e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission8e6530e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct PowerupModifier;
struct Object_6;
struct Object_8;
struct Object_7;
struct Object_9;
struct Object_10;
struct Object_12;
struct PowerUpManager;
struct Object_14;
struct Object_13;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Out_of_range_std;
struct Object_26;
struct Object_27;
struct CharacterString;
struct Logic_error_std;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_37;
struct Object_38;
struct PowerupConfig;
struct Object_39;
struct PowerupSlotRecord;
struct PowerupItem;
struct Object_42;
struct Object_43;
struct HudPowerupManagerScreen;
struct Object_45;
struct Object_46;
struct AwardTracker;
struct SizedStoragePool;
struct SpawnSpec;
struct WarningManager;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    Ref<Object_1> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_1> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct PowerupModifier {
    Ref<Object_14> item;
    s32 category;
    s32 party;
    u16 unitId;
    u16 centreId;
    s32 slot;
    float multiplier;
    float endTime;
    s32 ownerSlot;
    String field_20;
};
static_assert(sizeof(PowerupModifier) == 0x28);
struct Object_6 {
    u8 unknown_0[0x18];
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
    u8 unknown_38[0x4];
    String field_3C;
};
static_assert(sizeof(Object_6) == 0x44);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_7 {
    u8 unknown_0[0x758];
    Object_8 field_758;
    s32 field_760;
};
static_assert(sizeof(Object_7) == 0x764);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_12 {
    u8 unknown_0[0x20];
    String field_20;
    u8 unknown_28[0x124];
    u32 field_14C;
};
static_assert(sizeof(Object_12) == 0x150);
struct PowerUpManager {
    u8 items_0[312];
    u8 unknown_138[0x8];
    u32 field_140;
};
static_assert(sizeof(PowerUpManager) == 0x144);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_13 {
    Ref<Object_13> field_0;
    u8 unknown_4[0x4];
    Object_14 field_8;
    Ref<Object_8> field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x1C];
    Ref<u16> field_1C;
    s32 field_20;
    u8 unknown_24[0x8];
    s32 field_2C;
};
static_assert(sizeof(Object_17) == 0x30);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    u8 unknown_8[0x14];
    Ref<Object_20> field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_19) == 0x24);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    s32 field_0;
    Ref<Object_24> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Object_24> field_0;
    Ref<Ref<Object_24>> field_4;
    s32 field_8;
    u8 unknown_C[0x1C];
    String field_28;
};
static_assert(sizeof(Object_23) == 0x30);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_24>> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_31> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct Object_26 {
    s32 field_0;
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    Ref<Object_27> field_0;
    Ref<Object_27> field_4;
    Ref<Object_27> field_8;
    u32 field_C;
    u8 unknown_10[0xE8];
    u8 field_F8;
    u8 field_F9;
    u8 unknown_FA[0x2];
};
static_assert(sizeof(Object_27) == 0xFC);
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
struct Object_30 {
    s32 field_0;
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    Ref<Object_27> field_0;
    Ref<Object_27> field_4;
    Ref<Object_27> field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_34) == 0xC);
struct Object_35 {
    Ref<Object_35> field_0;
    u8 unknown_4[0x4];
    Ref<Object_35> field_8;
    u32 field_C;
    u8 unknown_10[0x15];
    u8 field_25;
    u8 unknown_26[0x2];
};
static_assert(sizeof(Object_35) == 0x28);
struct Object_37 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct Object_38 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_38) == 0xC);
struct PowerupConfig {
    s32 field_0;
    u8 unknown_4[0x10];
    Object_37 field_14;
    u32 field_20;
    u8 unknown_24[0x5C];
    u32 field_80;
    u8 unknown_84[0xBC];
    s32 field_140;
    u8 unknown_144[0x8];
    u32 field_14C;
    u8 unknown_150[0x5C];
    Object_38 field_1AC;
    Object_38 field_1B8;
};
static_assert(sizeof(PowerupConfig) == 0x1C4);
struct Object_39 {
    Ref<String> field_0;
    Ref<char> field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_39) == 0xC);
struct PowerupSlotRecord {
    s32 pending0;
    s32 field_4;
    s32 readyTime0c;
    s32 endTime10;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(PowerupSlotRecord) == 0x18);
struct PowerupItem {
    u8 unknown_0[0x10];
    u32 modifiers;
};
static_assert(sizeof(PowerupItem) == 0x14);
struct Object_42 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_42) == 0x1FE8);
struct Object_43 {
    u8 unknown_0[0xC0];
    Ref<HudPowerupManagerScreen> hudPowerupManagerScreen_C0;
};
static_assert(sizeof(Object_43) == 0xC4);
struct HudPowerupManagerScreen {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(HudPowerupManagerScreen) == 0x8);
struct Object_45 {
    u8 unknown_0[0x4];
    Ref<char> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_45) == 0x10);
struct Object_46 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_46) == 0x18);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct SpawnSpec {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(SpawnSpec) == 0x10);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
#pragma pack(pop)
}
