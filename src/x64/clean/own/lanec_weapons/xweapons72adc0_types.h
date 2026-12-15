// xweapons72adc0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons72adc0 {
#pragma pack(push, 1)
struct Gun;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct GunBot;
struct TickSubnodeOwner;
struct RapidFixedSlaveGun;
struct GunShotCommand;
struct RapidTurningGun;
struct Object_11;
struct MSVC;
struct GunDescriptor;
struct CharacterString;
struct Object_16;
struct Object_15;
struct Object_18;
struct MissionNarrative;
struct Object_20;
struct Object_19;
struct NarrativeEntry;
struct Object_22;
struct Object_23;
struct GameResource;

struct Gun {
    u8 unknown_0[0x3A8];
    Ref<Object_3> field_3A8;
    s32 field_3AC;
    u8 unknown_3B0[0x8];
    u8 destroyed;
    u8 unknown_3B9[0x1B];
    Ref<Object_4> barrelsBegin;
    s32 barrelsEnd;
    u8 unknown_3DC[0x20];
    s32 field_3FC;
    s32 throwA;
    s32 throwB;
    u8 unknown_408[0xC];
    Ref<s32> reloadTimers;
    u8 unknown_418[0x4];
    Ref<Object_5> shotOrder;
    u8 unknown_420[0x1C];
    s32 groupSize;
    s32 groupPlace;
    s32 field_444;
    s32 barrelCount;
    s32 torpedoRange;
    s32 field_450;
    u8 triggerHeld;
    u8 unknown_455[0x3];
};
static_assert(sizeof(Gun) == 0x458);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct GunBot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GunBot) == 0x4);
struct TickSubnodeOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TickSubnodeOwner) == 0x4);
struct RapidFixedSlaveGun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RapidFixedSlaveGun) == 0x4);
struct GunShotCommand {
    s32 horz058;
    s32 vert05c;
};
static_assert(sizeof(GunShotCommand) == 0x8);
struct RapidTurningGun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RapidTurningGun) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct MSVC {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MSVC) == 0x4);
struct GunDescriptor {
    u8 unknown_0[0x50];
    Ref<GameResource> gameResource_50;
    u8 unknown_54[0x44];
    MSVC field_98;
};
static_assert(sizeof(GunDescriptor) == 0x9C);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_15 {
    u8 unknown_0[0x44];
    Object_16 field_44;
};
static_assert(sizeof(Object_15) == 0x50);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct MissionNarrative {
    u8 unknown_0[0x4];
    Object_18 field_4;
    u8 unknown_C[0x8];
    u8 field_14;
    u8 unknown_15[0x3];
    Ref<Object_19> field_18;
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    u8 unknown_30[0xC];
    u8 field_3C;
    u8 unknown_3D[0x3];
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4C;
};
static_assert(sizeof(MissionNarrative) == 0x50);
struct Object_20 {
    u8 unknown_0[0x3];
    s32 field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_19 {
    u8 unknown_0[0x1];
    u8 items_1[7];
};
static_assert(sizeof(Object_19) == 0x8);
struct NarrativeEntry {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(NarrativeEntry) == 0x18);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_23>> field_4;
    u8 unknown_8[0x4];
    u32 field_C;
    u8 unknown_10[0x4];
    u32 field_14;
};
static_assert(sizeof(Object_23) == 0x18);
struct GameResource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameResource) == 0x4);
#pragma pack(pop)
}
