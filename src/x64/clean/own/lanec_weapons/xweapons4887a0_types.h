// xweapons4887a0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons4887a0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct WeaponDirector;
struct RenderFrameCounters;
struct PostEffectPass;
struct Object_7;
struct GameUnitMessage;
struct Object_8;
struct Object_9;
struct CommandTarget;
struct Object_11;
struct Object_12;
struct Game;
struct EntityWeaponDirectorRef;
struct Object_15;
struct Object_17;
struct GameParticipant;
struct Observer;
struct SoundEntryArray;
struct Object_20;
struct Object_21;
struct Object_23;
struct LegacySboString;
struct Object_25;
struct Object_24;
struct AwardTracker;
struct Object_28;
struct Object_29;
struct SizedStoragePool;
struct Plane;
struct Object_32;
struct Object_33;
struct Object_34;
struct HudShipScreen45;
struct GuiWidget;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct NetworkPacketStatistics;
struct DebugDraw;
struct Object_44;
struct Object_45;
struct Profiler;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_52;
struct Object_53;
struct Object_54;
struct Object_55;
struct Object_56;
struct PowerupSlotRecord;
struct Object_58;
struct Object_59;
struct Object_60;
struct Object_61;
struct Object_62;
struct Object_63;
struct Object_64;
struct Object_65;
struct LuaStateOwner;
struct Object_67;
struct AwardHint;
struct Object_69;

struct Object_1 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_3 {
    s32 field_0;
};
static_assert(sizeof(Object_3) == 0x4);
struct WeaponDirector {
    u32 table;
    u8 unknown_4[0x30];
    Ref<Object_11> field_34;
    u8 unknown_38[0x28];
    s32 field_60;
    u8 unknown_64[0xEC];
    Object_3 field_150;
};
static_assert(sizeof(WeaponDirector) == 0x154);
struct RenderFrameCounters {
    u8 unknown_0[0xA0];
    u32 field_A0;
};
static_assert(sizeof(RenderFrameCounters) == 0xA4);
struct PostEffectPass {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(PostEffectPass) == 0xC);
struct Object_7 {
    u8 field_0;
    u8 unknown_1[0x2];
    u8 field_3;
};
static_assert(sizeof(Object_7) == 0x4);
struct GameUnitMessage {
    u8 unknown_0[0x20];
    Object_7 field_20;
    s32 field_24;
    u8 unknown_28[0x4];
    u8 field_2C;
    u8 unknown_2D[0x3];
};
static_assert(sizeof(GameUnitMessage) == 0x30);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct CommandTarget {
    u8 isUnit;
    u8 unknown_1[0x3];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x5E];
    u8 field_5E;
    u8 unknown_5F[0x1];
};
static_assert(sizeof(Object_12) == 0x60);
struct Game {
    u8 unknown_0[0x18CC];
    Ref<Object_67> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
    u8 unknown_18F0[0x6F4];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct EntityWeaponDirectorRef {
    s32 field_0;
};
static_assert(sizeof(EntityWeaponDirectorRef) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_17 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_17) == 0x18);
struct GameParticipant {
    u8 unknown_0[0x38];
    Object_17 field_38;
};
static_assert(sizeof(GameParticipant) == 0x50);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct SoundEntryArray {
    Ref<Object_21> field_0;
    s32 field_4;
};
static_assert(sizeof(SoundEntryArray) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_23 {
    u8 items_0[1];
};
static_assert(sizeof(Object_23) == 0x1);
struct LegacySboString {
    u8 unknown_0[0x4];
    Object_23 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_25 {
    u8 items_0[1];
};
static_assert(sizeof(Object_25) == 0x1);
struct Object_24 {
    u8 unknown_0[0x4];
    Object_25 field_4;
    u8 unknown_5[0xF];
    u32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_24) == 0x1C);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct Object_28 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0x50];
    Ref<Object_34> field_50;
    u8 unknown_54[0x14];
    Ref<Object_32> field_68;
    u8 unknown_6C[0xC];
    Ref<Object_33> field_78;
    u8 unknown_7C[0x28];
    Ref<AwardHint> awardHint_A4;
};
static_assert(sizeof(Object_29) == 0xA8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Plane {
    float vtable;
    float field_4;
    float unit;
    float distance;
    u8 unknown_10[0x3C0];
    Ref<Plane> carrier;
    u8 unknown_3D4[0x850];
    u8 hasMachineGun;
    u8 unknown_C25[0x3];
};
static_assert(sizeof(Plane) == 0xC28);
struct Object_32 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_34 {
    u8 unknown_0[0x44];
    s32 field_44;
};
static_assert(sizeof(Object_34) == 0x48);
struct HudShipScreen45 {
    u8 unknown_0[0x3C];
    Ref<GuiWidget> guiWidget_3C;
};
static_assert(sizeof(HudShipScreen45) == 0x40);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_38 {
    u32 field_0;
    u8 unknown_4[0xC];
    u32 field_10;
    u8 unknown_14[0xEDC];
    s32 field_EF0;
    u32 field_EF4;
    u8 unknown_EF8[0xEF0];
    u32 field_1DE8;
};
static_assert(sizeof(Object_38) == 0x1DEC);
struct Object_39 {
    s32 field_0;
    u16 field_4;
    u16 field_6;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u16 field_14;
    u16 field_16;
    u8 unknown_18[0x38];
    u32 field_50;
};
static_assert(sizeof(Object_39) == 0x54);
struct Object_40 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x308];
    u32 field_320;
};
static_assert(sizeof(Object_40) == 0x324);
struct Object_41 {
    float field_0;
    u8 unknown_4[0x4];
    u32 field_8;
};
static_assert(sizeof(Object_41) == 0xC);
struct Object_42 {
    float field_0;
    u8 unknown_4[0x24];
    float field_28;
    u8 unknown_2C[0x24];
    u32 field_50;
};
static_assert(sizeof(Object_42) == 0x54);
struct NetworkPacketStatistics {
    u8 unknown_0[0x18];
    Object_38 field_18;
    u8 unknown_1E04[0x74D230];
    Object_39 field_74F034;
    u8 unknown_74F088[0x2C4];
    Object_40 field_74F34C;
    u8 unknown_74F670[0x13290];
    u8 field_762900;
    u8 unknown_762901[0x57];
    s32 field_762958;
    s32 field_76295C;
    u8 unknown_762960[0xC];
    u32 field_76296C;
    float field_762970;
    u8 unknown_762974[0xC];
    Object_41 field_762980;
    u8 unknown_76298C[0x10];
    Object_42 field_76299C;
    u8 unknown_7629F0[0x1ECC];
    u32 field_7648BC;
    u8 unknown_7648C0[0x24];
    s32 field_7648E4;
    u8 unknown_7648E8[0x4C];
    u8 field_764934;
    u8 unknown_764935[0x3];
    float field_764938;
    u8 unknown_76493C[0x6C];
    u8 field_7649A8;
    u8 unknown_7649A9[0x3];
};
static_assert(sizeof(NetworkPacketStatistics) == 0x7649AC);
struct DebugDraw {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    u8 unknown_10[0x4];
    float field_14;
};
static_assert(sizeof(DebugDraw) == 0x18);
struct Object_44 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_44) == 0x8);
struct Object_45 {
    s32 field_0;
    u8 unknown_4[0x6];
    u16 field_A;
    u8 unknown_C[0x4];
    s32 field_10;
    u8 unknown_14[0x6];
    u16 field_1A;
    u8 unknown_1C[0x34];
    u32 field_50;
};
static_assert(sizeof(Object_45) == 0x54);
struct Profiler {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Object_51> field_14;
    s32 field_18;
    s32 field_1C;
    Ref<float> field_20;
    Ref<s32> field_24;
};
static_assert(sizeof(Profiler) == 0x28);
struct Object_47 {
    s32 field_0;
    s32 field_4;
    float field_8;
};
static_assert(sizeof(Object_47) == 0xC);
struct Object_48 {
    float field_0;
};
static_assert(sizeof(Object_48) == 0x4);
struct Object_49 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_49) == 0x4);
struct Object_50 {
    Ref<Object_50> field_0;
    u8 unknown_4[0x10];
    u32 field_14;
    u8 unknown_18[0x4];
    u32 field_1C;
};
static_assert(sizeof(Object_50) == 0x20);
struct Object_51 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_51) == 0x4);
struct Object_52 {
    u8 unknown_0[0x4];
    Ref<Object_54> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_52) == 0xC);
struct Object_53 {
    s32 field_0;
    Ref<Object_55> field_4;
};
static_assert(sizeof(Object_53) == 0x8);
struct Object_54 {
    Ref<Object_55> field_0;
    Ref<Ref<Object_55>> field_4;
};
static_assert(sizeof(Object_54) == 0x8);
struct Object_55 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_55>> field_4;
};
static_assert(sizeof(Object_55) == 0x8);
struct Object_56 {
    u8 unknown_0[0x4];
    Ref<Object_59> field_4;
};
static_assert(sizeof(Object_56) == 0x8);
struct PowerupSlotRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PowerupSlotRecord) == 0x4);
struct Object_58 {
    u32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_58) == 0x1C);
struct Object_59 {
    Ref<Object_59> field_0;
    Ref<Object_59> field_4;
    Ref<Object_59> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x15];
    u8 field_29;
    u8 unknown_2A[0x2];
};
static_assert(sizeof(Object_59) == 0x2C);
struct Object_60 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_60) == 0x18);
struct Object_61 {
    Ref<Object_56> field_0;
    Ref<Object_59> field_4;
};
static_assert(sizeof(Object_61) == 0x8);
struct Object_62 {
    u8 unknown_0[0x4];
    Ref<Object_64> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_62) == 0xC);
struct Object_63 {
    s32 field_0;
    Ref<Object_65> field_4;
};
static_assert(sizeof(Object_63) == 0x8);
struct Object_64 {
    Ref<Object_65> field_0;
    Ref<Ref<Object_65>> field_4;
};
static_assert(sizeof(Object_64) == 0x8);
struct Object_65 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_65>> field_4;
};
static_assert(sizeof(Object_65) == 0x8);
struct LuaStateOwner {
    u8 ownsState;
    u8 unknown_1[0x3];
    s32 state;
};
static_assert(sizeof(LuaStateOwner) == 0x8);
struct Object_67 {
    u8 unknown_0[0x19];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_67) == 0x1C);
struct AwardHint {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardHint) == 0x4);
struct Object_69 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_69) == 0x4);
#pragma pack(pop)
}
