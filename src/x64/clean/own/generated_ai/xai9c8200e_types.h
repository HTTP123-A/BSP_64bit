// xai9c8200e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9c8200e {
#pragma pack(push, 1)
struct BotStateRegistry;
struct BotStateFollow;
struct BotTaskDiveBomb;
struct Object_4;
struct Object_5;
struct Vt00D20E84;
struct BotApproachZone;
struct World;
struct Vector2f;
struct EntityPose;
struct Object_11;
struct Object_12;
struct Object_13;
struct PilotBot;
struct BotApproachRetreat;
struct GameTuning;
struct Object_17;
struct Object_18;
struct Matrix;
struct Object_19;
struct PilotCommand;
struct Object_22;
struct Bot;

struct BotStateRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateFollow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateFollow) == 0x4);
struct BotTaskDiveBomb {
    u8 unknown_0[0x310];
    Ref<BotStateFollow> botStateFollow_310;
    u8 unknown_314[0xE8];
    s32 field_3FC;
    u8 unknown_400[0x4];
    Ref<Object_4> field_404;
    u8 unknown_408[0x1C];
    s32 field_424;
    u8 unknown_428[0xA0];
    u8 field_4C8;
    u8 field_4C9;
    u8 unknown_4CA[0x12];
    BotStateRegistry field_4DC;
    u8 unknown_4E0[0x4C];
    BotStateFollow field_52C;
    u8 unknown_530[0x94];
    BotStateFollow field_5C4;
    u8 unknown_5C8[0x94];
    float field_65C;
    u8 unknown_660[0x4];
    u32 field_664;
    u8 unknown_668[0x110];
    BotStateFollow field_778;
    u8 unknown_77C[0x40];
    BotStateFollow field_7BC;
};
static_assert(sizeof(BotTaskDiveBomb) == 0x7C0);
struct Object_4 {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x6];
    s32 field_370;
};
static_assert(sizeof(Object_4) == 0x374);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Vt00D20E84 {
    s32 field_0;
};
static_assert(sizeof(Vt00D20E84) == 0x4);
struct BotApproachZone {
    s32 field_0;
    Ref<EntityPose> entityPose_4;
    Ref<Object_12> field_8;
    u8 unknown_C[0x20];
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    Ref<Object_11> field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    u8 field_60;
    u8 field_61;
    u8 unknown_62[0x2];
    float field_64;
    float field_68;
};
static_assert(sizeof(BotApproachZone) == 0x6C);
struct World {
    u8 unknown_0[0x4];
    Ref<EntityPose> gravity;
    Ref<Object_18> field_8;
    u8 unknown_C[0x7110];
    float field_711C;
    u8 unknown_7120[0x4];
    float field_7124;
    float field_7128;
    u8 unknown_712C[0x4];
    float field_7130;
};
static_assert(sizeof(World) == 0x7134);
struct Vector2f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Vector2f) == 0x20);
struct EntityPose {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x70];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_11 {
    u8 unknown_0[0x10];
    float field_10;
    u8 unknown_14[0x4];
    float field_18;
    float field_1C;
    u8 unknown_20[0x4];
    float field_24;
    float field_28;
    u8 unknown_2C[0x4];
    float field_30;
    float field_34;
    u8 unknown_38[0x4];
    float field_3C;
};
static_assert(sizeof(Object_11) == 0x40);
struct Object_12 {
    u8 unknown_0[0x268];
    float field_268;
};
static_assert(sizeof(Object_12) == 0x26C);
struct Object_13 {
    u8 unknown_0[0x53C];
    float field_53C;
    u8 unknown_540[0x130];
    float field_670;
};
static_assert(sizeof(Object_13) == 0x674);
struct PilotBot {
    Ref<GameTuning> gameTuning_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotApproachRetreat {
    u8 unknown_0[0x4];
    PilotBot field_4;
    u8 unknown_8[0x10];
    float field_18;
};
static_assert(sizeof(BotApproachRetreat) == 0x1C);
struct GameTuning {
    u8 unknown_0[0x4];
    Ref<Object_19> closeToCameraDist;
    Ref<Object_17> moveDetailLodError;
    Ref<Object_22> moveDetailRadius;
    u8 unknown_10[0x8];
    Ref<PilotCommand> deathModeChancesSpinning;
    Ref<Bot> deathModeChancesPowerloss;
    u8 unknown_20[0xC];
    s32 soundWindPitchMinSpdRatio;
    float soundWindPitchMaxSpdRatio;
    u8 unknown_34[0x30];
    float planeCameraYDistMul;
    float planeCameraYDistSmoothRate;
};
static_assert(sizeof(GameTuning) == 0x6C);
struct Object_17 {
    u8 unknown_0[0x188];
    s32 field_188;
    u8 unknown_18C[0xDC];
    float field_268;
};
static_assert(sizeof(Object_17) == 0x26C);
struct Object_18 {
    u8 unknown_0[0x18C];
    float field_18C;
    u8 unknown_190[0xD8];
    float field_268;
};
static_assert(sizeof(Object_18) == 0x26C);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_19 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_78[0x50];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Matrix field_CC;
    u8 unknown_D0[0x2C];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0x4];
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(Object_19) == 0x110);
struct PilotCommand {
    u8 unknown_0[0x2B0];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x8];
    float field_2C0;
    u8 unknown_2C4[0x8];
    s32 field_2CC;
    u8 unknown_2D0[0x8];
    s32 field_2D8;
};
static_assert(sizeof(PilotCommand) == 0x2DC);
struct Object_22 {
    u8 unknown_0[0x3A0];
    s32 field_3A0;
};
static_assert(sizeof(Object_22) == 0x3A4);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
#pragma pack(pop)
}
