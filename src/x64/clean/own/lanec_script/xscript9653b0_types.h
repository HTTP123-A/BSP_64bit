// xscript9653b0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript9653b0 {
#pragma pack(push, 1)
struct VehicleClass;
struct LuaObject;
struct WarningManager;
struct LeakSubscription;
struct Object_5;
struct Object_6;
struct RepairSubscription;
struct Object_8;
struct Object_9;
struct ZoneSubscription;
struct Object_11;
struct Object_12;
struct CommandEventSubscription;
struct Object_14;
struct Object_15;
struct TargetSubscription;
struct Object_17;
struct Object_18;
struct AmmoTypeSubscription;
struct Object_20;
struct Object_21;
struct StockSubscription;
struct Object_23;
struct Object_24;
struct GuiSubscription;
struct Object_26;
struct Object_27;
struct PlayerSubscription;
struct Object_29;
struct Object_30;
struct MusicOverSubscription;
struct Object_32;
struct ChatSubscription;
struct Object_34;
struct Object_35;
struct ShipLandedSubscription;
struct Object_37;

struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct WarningManager {
    s32 periodicAccumulator;
};
static_assert(sizeof(WarningManager) == 0x4);
struct LeakSubscription {
    u8 unknown_0[0xC];
    Ref<s32> entity;
    u8 unknown_10[0xC];
    Ref<s32> duration;
};
static_assert(sizeof(LeakSubscription) == 0x20);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct RepairSubscription {
    u8 unknown_0[0xC];
    Ref<s32> entity;
    u8 unknown_10[0xC];
    Ref<s32> repairSetting;
};
static_assert(sizeof(RepairSubscription) == 0x20);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct ZoneSubscription {
    u8 unknown_0[0xC];
    Ref<s32> entity;
    u8 unknown_10[0xC];
    Ref<s32> zoneName;
    u8 unknown_20[0xC];
    Ref<s32> enter;
};
static_assert(sizeof(ZoneSubscription) == 0x30);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct CommandEventSubscription {
    u8 unknown_0[0xC];
    Ref<s32> entity;
    u8 unknown_10[0xC];
    Ref<s32> target;
    u8 unknown_20[0xC];
    Ref<s32> command;
    u8 unknown_30[0xC];
    Ref<s32> status;
};
static_assert(sizeof(CommandEventSubscription) == 0x40);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct TargetSubscription {
    u8 unknown_0[0xC];
    Ref<s32> entity;
    u8 unknown_10[0xC];
    Ref<s32> target;
};
static_assert(sizeof(TargetSubscription) == 0x20);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct AmmoTypeSubscription {
    u8 unknown_0[0xC];
    Ref<s32> entity;
    u8 unknown_10[0xC];
    Ref<s32> ammoType;
};
static_assert(sizeof(AmmoTypeSubscription) == 0x20);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct StockSubscription {
    u8 unknown_0[0xC];
    Ref<s32> entity;
    u8 unknown_10[0xC];
    Ref<s32> vehicleClass;
    u8 unknown_20[0xC];
    Ref<s32> stock;
};
static_assert(sizeof(StockSubscription) == 0x30);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct GuiSubscription {
    u8 unknown_0[0xC];
    Ref<s32> guiName;
    u8 unknown_10[0xC];
    Ref<s32> enter;
};
static_assert(sizeof(GuiSubscription) == 0x20);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct PlayerSubscription {
    u8 unknown_0[0xC];
    Ref<s32> playerIndex;
    u8 unknown_10[0xC];
    Ref<s32> event;
};
static_assert(sizeof(PlayerSubscription) == 0x20);
struct Object_29 {
    u8 unknown_0[0x4];
    Ref<Object_30> field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct MusicOverSubscription {
    u8 unknown_0[0xC];
    Ref<s32> conditions;
};
static_assert(sizeof(MusicOverSubscription) == 0x10);
struct Object_32 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct ChatSubscription {
    u8 unknown_0[0xC];
    Ref<s32> playerIndex;
    u8 unknown_10[0xC];
    Ref<s32> message;
    u8 unknown_20[0xC];
    Ref<s32> messageType;
};
static_assert(sizeof(ChatSubscription) == 0x30);
struct Object_34 {
    u8 unknown_0[0x4];
    Ref<Object_35> field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct ShipLandedSubscription {
    u8 unknown_0[0xC];
    Ref<s32> entity;
};
static_assert(sizeof(ShipLandedSubscription) == 0x10);
struct Object_37 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_37) == 0x8);
#pragma pack(pop)
}
