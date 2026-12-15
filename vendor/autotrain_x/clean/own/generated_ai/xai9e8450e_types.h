// xai9e8450e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9e8450e {
#pragma pack(push, 1)
struct Object_2;
struct ShipAi;
struct SizedStoragePool;
struct Math;
struct Object_6;
struct Object_5;
struct DebugDraw;
struct EntityPose;
struct BotStateRegistry;
struct ShipAiPlanner;
struct ShipAiBrain;
struct CharacterString;
struct Logic_error_std;
struct ShipAiSubAttack;
struct Vector2f;
struct Geometry;
struct Object_18;
struct Object_19;
struct CollisionNode;
struct UnitController;
struct Object_22;
struct Object_24;
struct Object_23;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct ShipAiPathSearch;
struct Object_31;

struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct ShipAi {
    u8 unknown_0[0x34];
    Object_2 field_34;
    Object_2 field_4C;
    float field_64;
    u8 field_68;
    u8 field_69;
    u8 unknown_6A[0xE];
    float field_78;
    u8 unknown_7C[0x4];
    float field_80;
    float field_84;
    s32 field_88;
    u8 unknown_8C[0x1434];
    s32 field_14C0;
    s32 field_14C4;
    u8 field_14C8;
    u8 unknown_14C9[0x3];
    s32 field_14CC;
    s32 field_14D0;
    u8 unknown_14D4[0xC];
    s32 field_14E0;
    s32 field_14E4;
    u8 unknown_14E8[0x14];
    float field_14FC;
    float field_1500;
    s32 field_1504;
    Ref<ShipAi> shipAi_1508;
};
static_assert(sizeof(ShipAi) == 0x150C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Math {
    float field_0;
    float field_4;
};
static_assert(sizeof(Math) == 0x8);
struct Object_6 {
    u8 unknown_0[0x14];
    float field_14;
    u8 unknown_18[0x8];
    Math field_20;
    float field_28;
    float field_2C;
    Math field_30;
    u8 unknown_38[0x4];
    float field_3C;
    float field_40;
    Math field_44;
    u8 unknown_4C[0x4];
    float field_50;
};
static_assert(sizeof(Object_6) == 0x54);
struct Object_5 {
    u8 unknown_0[0x180];
    Object_6 field_180;
    u8 unknown_1D4[0x4];
    float field_1D8;
    u8 unknown_1DC[0x14];
    float field_1F0;
    u8 unknown_1F4[0x4FC];
    s32 field_6F0;
    s32 field_6F4;
    s32 field_6F8;
    u8 unknown_6FC[0x3AC];
    s32 field_AA8;
    u8 unknown_AAC[0x7C];
    u8 field_B28;
    u8 unknown_B29[0x3];
    float field_B2C;
    float field_B30;
    float field_B34;
};
static_assert(sizeof(Object_5) == 0xB38);
struct DebugDraw {
    float field_0;
};
static_assert(sizeof(DebugDraw) == 0x4);
struct EntityPose {
    u8 unknown_0[0x5E];
    u8 field_5E;
    u8 unknown_5F[0x69];
    u8 worldValid;
    u8 unknown_C9[0x33];
    DebugDraw field_FC;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0x8C0];
    Math field_9C8;
    u8 unknown_9D0[0x648];
    Ref<UnitController> unitController_1018;
};
static_assert(sizeof(EntityPose) == 0x101C);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct ShipAiPlanner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipAiPlanner) == 0x4);
struct ShipAiBrain {
    s32 field_0;
    u8 unknown_4[0xB58];
    BotStateRegistry field_B5C;
    float field_B60;
    float field_B64;
    float field_B68;
    float field_B6C;
    s32 field_B70;
    float field_B74;
    float field_B78;
    float field_B7C;
    float field_B80;
    float field_B84;
    float field_B88;
    float field_B8C;
    u8 unknown_B90[0x50];
    s32 field_BE0;
    u8 unknown_BE4[0x20];
    s32 field_C04;
    u8 unknown_C08[0x4];
    s32 field_C0C;
    u8 unknown_C10[0x8];
    ShipAiPlanner field_C18;
    u8 unknown_C1C[0x15E0];
    s32 field_21FC;
};
static_assert(sizeof(ShipAiBrain) == 0x2200);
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
struct ShipAiSubAttack {
    u8 unknown_0[0x4];
    Ref<ShipAiSubAttack> countdownCc;
    u8 unknown_8[0x18];
    BotStateRegistry field_20;
    u8 unknown_24[0x34];
    u32 field_58;
    u8 unknown_5C[0x2C];
    u8 field_88;
    u8 unknown_89[0x7];
    u8 field_90;
    u8 unknown_91[0x2B];
    float field_BC;
    u8 unknown_C0[0x14];
    Ref<void> field_D4;
};
static_assert(sizeof(ShipAiSubAttack) == 0xD8);
struct Vector2f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector2f) == 0xC);
struct Geometry {
    float field_0;
    float field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_18 {
    float field_0;
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    float field_0;
};
static_assert(sizeof(Object_19) == 0x4);
struct CollisionNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CollisionNode) == 0x4);
struct UnitController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitController) == 0x4);
struct Object_22 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_24 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_23 {
    u8 unknown_0[0x184];
    Object_24 field_184;
    u8 unknown_18C[0x10];
    float field_19C;
    float field_1A0;
    float field_1A4;
    float field_1A8;
    float field_1AC;
    float field_1B0;
    u8 unknown_1B4[0x248];
    Ref<Object_31> field_3FC;
    u8 unknown_400[0x204];
    s32 field_604;
    ShipAi field_608;
    u8 unknown_1B14[0x198];
};
static_assert(sizeof(Object_23) == 0x1CAC);
struct Object_25 {
    u8 unknown_0[0x2];
    u8 field_2;
    u8 field_3;
    float field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    s32 field_28;
};
static_assert(sizeof(Object_28) == 0x2C);
struct Object_29 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct ShipAiPathSearch {
    u8 unknown_0[0x4];
    Ref<ShipAiPathSearch> shipAiPathSearch_4;
    u8 unknown_8[0xC];
    u8 field_14;
    u8 unknown_15[0x3];
    float field_18;
    s32 field_1C;
    Ref<ShipAiPathSearch> shipAiPathSearch_20;
    Ref<ShipAiPathSearch> shipAiPathSearch_24;
    u8 unknown_28[0x4];
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    float field_34;
    float field_38;
    float field_3C;
    u8 unknown_40[0x5];
    u8 field_45;
    u8 unknown_46[0x2];
    float field_48;
    Math field_4C;
};
static_assert(sizeof(ShipAiPathSearch) == 0x54);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
#pragma pack(pop)
}
