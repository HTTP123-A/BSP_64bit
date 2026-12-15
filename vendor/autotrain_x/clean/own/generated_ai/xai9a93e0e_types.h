// xai9a93e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9a93e0e {
#pragma pack(push, 1)
struct BotStateRegistry;
struct LandMoveToState;
struct FollowObserverMember;
struct LandSharedState;
struct BotStateFollow;
struct BotTaskDogfight;
struct ArchiveReaderRef;
struct Object_8;
struct BotStateDogfightAim;
struct BotStateDogfightManeuver;
struct Object_11;
struct Unit;

struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct LandMoveToState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandMoveToState) == 0x4);
struct FollowObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct LandSharedState {
    Ref<BotStateFollow> botStateFollow_0;
    Ref<BotTaskDogfight> botTaskDogfight_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    FollowObserverMember field_18;
};
static_assert(sizeof(LandSharedState) == 0x1C);
struct BotStateFollow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateFollow) == 0x4);
struct BotTaskDogfight {
    s32 field_0;
    u8 unknown_4[0x100];
    BotStateRegistry field_104;
    u8 unknown_108[0x10];
    LandMoveToState field_118;
    u8 unknown_11C[0x38];
    LandSharedState field_154;
    u8 unknown_170[0x7C];
    LandSharedState field_1EC;
    u8 unknown_208[0x7C];
    LandSharedState field_284;
    u8 unknown_2A0[0xC];
    LandSharedState field_2AC;
    u8 unknown_2C8[0x24];
    LandSharedState field_2EC;
    u8 unknown_308[0x8];
    LandSharedState field_310;
    u8 unknown_32C[0xC];
    LandSharedState field_338;
    u8 unknown_354[0xA8];
    Ref<Unit> unit_3FC;
    u8 unknown_400[0xE0];
    float field_4E0;
    u8 unknown_4E4[0x18];
    s32 field_4FC;
    u8 unknown_500[0x10];
    BotStateFollow field_510;
    u8 unknown_514[0x38];
    BotStateFollow field_54C;
};
static_assert(sizeof(BotTaskDogfight) == 0x550);
struct ArchiveReaderRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReaderRef) == 0x4);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct BotStateDogfightAim {
    u8 unknown_0[0x18];
    float field_18;
    float field_1C;
};
static_assert(sizeof(BotStateDogfightAim) == 0x20);
struct BotStateDogfightManeuver {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(BotStateDogfightManeuver) == 0x8);
struct Object_11 {
    u8 unknown_0[0xF4];
    float field_F4;
    float field_F8;
    float field_FC;
};
static_assert(sizeof(Object_11) == 0x100);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
#pragma pack(pop)
}
