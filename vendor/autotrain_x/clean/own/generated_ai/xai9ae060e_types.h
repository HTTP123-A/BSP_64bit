// xai9ae060e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9ae060e {
#pragma pack(push, 1)
struct BotStateDropKamikazeFollow;
struct Object_2;
struct BotApproachTargetRef;
struct BotApproach;
struct BotApproachDropKamikaze;
struct BotTaskDropKamikaze;
struct PilotControl;
struct WeaponDirector;
struct Object_9;
struct CommandTarget;
struct Unit;
struct ArchiveWriterRef;
struct Object_13;
struct BotStateRegistry;
struct BotTask;
struct Object_16;
struct PlaneClass;

struct BotStateDropKamikazeFollow {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    u8 unknown_8[0x10];
    u8 field_18;
    u8 unknown_19[0x3];
    float field_1C;
    u8 unknown_20[0x78];
    float field_98;
    float field_9C;
};
static_assert(sizeof(BotStateDropKamikazeFollow) == 0xA0);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    Ref<PlaneClass> planeClass_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct BotApproachTargetRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachTargetRef) == 0x4);
struct BotApproach {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproach) == 0x4);
struct BotApproachDropKamikaze {
    s32 speedRatio24;
    Ref<Unit> roundsPending2c;
    u8 unknown_8[0x4];
    Ref<PilotControl> pilotControl_C;
    u8 unknown_10[0x1C];
    s32 field_2C;
    BotApproachTargetRef field_30;
    u8 unknown_34[0x14];
    Ref<Object_9> field_48;
    u8 unknown_4C[0x60];
    s32 field_AC;
    s32 field_B0;
    s32 field_B4;
    s32 field_B8;
    s32 field_BC;
    u8 field_C0;
    u8 field_C1;
    u8 unknown_C2[0x16];
    BotApproach field_D8;
};
static_assert(sizeof(BotApproachDropKamikaze) == 0xDC);
struct BotTaskDropKamikaze {
    u32 table;
    u8 unknown_4[0x308];
    u32 field_30C;
    Ref<BotStateDropKamikazeFollow> botStateDropKamikazeFollow_310;
    u8 unknown_314[0xE4];
    BotApproachDropKamikaze field_3F8;
    u8 unknown_4D4[0x38];
    BotStateDropKamikazeFollow field_50C;
    u8 unknown_5AC[0x14];
    BotStateDropKamikazeFollow field_5C0;
    u8 field_660;
    u8 unknown_661[0x3];
    BotStateDropKamikazeFollow field_664;
    u8 unknown_704[0x4];
    BotStateDropKamikazeFollow field_708;
};
static_assert(sizeof(BotTaskDropKamikaze) == 0x7A8);
struct PilotControl {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x6];
    s32 field_370;
};
static_assert(sizeof(PilotControl) == 0x374);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct Object_9 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_9) == 0x60);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct Unit {
    u8 unknown_0[0xC25];
    u8 field_C25;
    u8 unknown_C26[0x2];
};
static_assert(sizeof(Unit) == 0xC28);
struct ArchiveWriterRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveWriterRef) == 0x4);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTask) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct PlaneClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneClass) == 0x4);
#pragma pack(pop)
}
