// xai9ad5e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9ad5e0e {
#pragma pack(push, 1)
struct BotStateRegistry;
struct BotStateMoveTo;
struct BotStateFollow;
struct BotApproachDropKamikaze;
struct Unit;
struct Object_6;
struct Object_7;
struct ArchiveReaderRef;
struct Object_9;
struct CallbackOwner;
struct LandMoveToState;
struct FollowObserverMember;
struct LandSharedState;
struct BotTaskDropKamikaze;
struct Object_15;
struct BotStateDropKamikazeFollow;
struct PlaneClass;

struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateMoveTo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateMoveTo) == 0x4);
struct BotStateFollow {
    s32 field_0;
    u8 unknown_4[0x94];
    float field_98;
    Ref<BotApproachDropKamikaze> botApproachDropKamikaze_9C;
    u8 field_A0;
    u8 unknown_A1[0x3];
};
static_assert(sizeof(BotStateFollow) == 0xA4);
struct BotApproachDropKamikaze {
    s32 speedRatio24;
    Ref<Unit> roundsPending2c;
    u8 unknown_8[0x10];
    u8 field_18;
    u8 unknown_19[0x3];
    float field_1C;
    float field_20;
    u8 unknown_24[0x84];
    float field_A8;
    s32 field_AC;
    u8 unknown_B0[0x14];
    BotStateRegistry field_C4;
    u8 unknown_C8[0x10];
    BotStateMoveTo field_D8;
    u8 unknown_DC[0x38];
    BotStateFollow field_114;
    s32 field_1B8;
    s32 field_1BC;
    s32 field_1C0;
    float field_1C4;
    BotStateFollow field_1C8;
    BotStateFollow field_26C;
    s32 field_310;
    Ref<BotApproachDropKamikaze> botApproachDropKamikaze_314;
    s32 field_318;
    s32 field_31C;
    s32 field_320;
    s32 field_324;
    u8 unknown_328[0xC];
    s32 field_334;
    Ref<BotApproachDropKamikaze> botApproachDropKamikaze_338;
    s32 field_33C;
    s32 field_340;
    s32 field_344;
    s32 field_348;
    u8 field_34C;
    u8 unknown_34D[0x3];
};
static_assert(sizeof(BotApproachDropKamikaze) == 0x350);
struct Unit {
    u8 unknown_0[0x4];
    Ref<Unit> parent;
    Ref<PlaneClass> right;
    u8 unknown_C[0xC];
    Ref<Unit> paletteRetains;
    u8 unknown_1C[0x10];
    s32 field_2C;
    u8 unknown_30[0x8C];
    s32 field_BC;
    u8 unknown_C0[0x1F0];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x4];
    float field_2BC;
    u8 unknown_2C0[0x4];
    float lastHit;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
    u8 unknown_2DC[0x949];
    u8 field_C25;
    u8 unknown_C26[0x2];
};
static_assert(sizeof(Unit) == 0xC28);
struct Object_6 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_6) == 0x54);
struct Object_7 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_7) == 0x54);
struct ArchiveReaderRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReaderRef) == 0x4);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct LandMoveToState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandMoveToState) == 0x4);
struct FollowObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct LandSharedState {
    Ref<Object_15> field_0;
    u8 unknown_4[0x14];
    FollowObserverMember field_18;
};
static_assert(sizeof(LandSharedState) == 0x1C);
struct BotTaskDropKamikaze {
    s32 field_0;
    u8 unknown_4[0x2C];
    CallbackOwner field_30;
    u8 unknown_34[0x90];
    BotStateRegistry field_C4;
    u8 unknown_C8[0x10];
    LandMoveToState field_D8;
    u8 unknown_DC[0x38];
    LandSharedState field_114;
    u8 unknown_130[0x7C];
    LandSharedState field_1AC;
    LandSharedState field_1C8;
    u8 unknown_1E4[0x88];
    LandSharedState field_26C;
    u8 unknown_288[0x88];
    LandSharedState field_310;
    u8 unknown_32C[0x8];
    LandSharedState field_334;
    u8 unknown_350[0xA8];
    u8 items_3F8[845];
    u8 unknown_745[0x3];
};
static_assert(sizeof(BotTaskDropKamikaze) == 0x748);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct BotStateDropKamikazeFollow {
    u8 unknown_0[0x98];
    float field_98;
    u8 unknown_9C[0x4];
    u8 field_A0;
    u8 unknown_A1[0x3];
};
static_assert(sizeof(BotStateDropKamikazeFollow) == 0xA4);
struct PlaneClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneClass) == 0x4);
#pragma pack(pop)
}
