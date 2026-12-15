// xai9b09a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9b09a0e {
#pragma pack(push, 1)
struct PilotBot;
struct BotStateRegistry;
struct BotStateMoveTo;
struct BotStateFollow;
struct BotApproachLand;
struct Math;
struct Object_7;
struct Object_8;
struct PlaneFlight;
struct Plane;
struct Object_11;
struct PlaneClass;
struct AirOpsHolder;
struct Vector3;
struct Object_15;
struct Object_16;
struct AirOpsBlock;
struct BotState;
struct BotTaskLand;
struct ArchiveReaderRef;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct BotStateLandFinal;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;

struct PilotBot {
    Ref<BotApproachLand> botApproachLand_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateMoveTo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateMoveTo) == 0x4);
struct BotStateFollow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateFollow) == 0x4);
struct BotApproachLand {
    u32 table;
    PilotBot field_4;
    Ref<PlaneClass> planeClass_8;
    u8 unknown_C[0xC];
    Ref<Object_8> field_18;
    float field_1C;
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
    float field_24;
    float field_28;
    Ref<AirOpsBlock> airOpsBlock_2C;
    Ref<Object_15> field_30;
    Ref<AirOpsHolder> airOpsHolder_34;
    u8 unknown_38[0x4];
    s32 field_3C;
    u8 unknown_40[0x78];
    BotStateRegistry field_B8;
    u8 unknown_BC[0x10];
    BotStateMoveTo field_CC;
    u8 unknown_D0[0x38];
    BotStateFollow field_108;
    u8 unknown_10C[0x94];
    s32 field_1A0;
    Ref<BotApproachLand> botApproachLand_1A4;
    s32 field_1A8;
    s32 field_1AC;
    s32 field_1B0;
    s32 field_1B4;
    u8 field_1B8;
    u8 unknown_1B9[0x7];
    s32 field_1C0;
    Ref<BotApproachLand> botApproachLand_1C4;
    s32 field_1C8;
    s32 field_1CC;
    s32 field_1D0;
    s32 field_1D4;
    u8 field_1D8;
    u8 unknown_1D9[0x7];
    s32 field_1E0;
    Ref<BotApproachLand> botApproachLand_1E4;
    s32 field_1E8;
    s32 field_1EC;
    s32 field_1F0;
    s32 field_1F4;
    u8 field_1F8;
    u8 unknown_1F9[0x7];
    s32 field_200;
    Ref<BotApproachLand> botApproachLand_204;
    s32 field_208;
    s32 field_20C;
    s32 field_210;
    s32 field_214;
    u8 field_218;
    u8 unknown_219[0xF];
    s32 field_228;
    Ref<BotApproachLand> botApproachLand_22C;
    s32 field_230;
    s32 field_234;
    s32 field_238;
    s32 field_23C;
    u8 field_240;
    u8 unknown_241[0x13];
    s32 field_254;
    Ref<BotApproachLand> botApproachLand_258;
    s32 field_25C;
    s32 field_260;
    s32 field_264;
    s32 field_268;
    u8 field_26C;
    u8 unknown_26D[0x7];
    u8 field_274;
    u8 field_275;
    u8 unknown_276[0x2C2];
    Ref<PlaneClass> planeClass_538;
    u8 unknown_53C[0x308];
    u8 field_844;
    u8 unknown_845[0xBB];
    s32 field_900;
    u8 unknown_904[0xEC];
    float field_9F0;
    u8 unknown_9F4[0x200];
    s32 field_BF4;
    u8 field_BF8;
    u8 unknown_BF9[0x3];
};
static_assert(sizeof(BotApproachLand) == 0xBFC);
struct Math {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Math) == 0xC);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_7) == 0x18);
struct Object_8 {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x7];
    float field_284;
    u8 field_288;
    u8 unknown_289[0x1F];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0xF];
    float field_2BC;
    float field_2C0;
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    s32 field_2D4;
    s32 field_2D8;
};
static_assert(sizeof(Object_8) == 0x2DC);
struct PlaneFlight {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneFlight) == 0x4);
struct Plane {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x33];
    Math worldPosition;
    u8 unknown_108[0x624];
    Ref<Object_11> wheels;
    u8 unknown_730[0x380];
    PlaneFlight field_AB0;
};
static_assert(sizeof(Plane) == 0xAB4);
struct Object_11 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_11) == 0x3C);
struct PlaneClass {
    u8 unknown_0[0x18C];
    u32 cruiseSpeed;
    u8 unknown_190[0x20];
    float yawRate;
    u8 unknown_1B4[0x38];
    float field_1EC;
};
static_assert(sizeof(PlaneClass) == 0x1F0);
struct AirOpsHolder {
    u8 unknown_0[0x88];
    float field_88;
    u8 unknown_8C[0x24];
    float field_B0;
};
static_assert(sizeof(AirOpsHolder) == 0xB4);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
    u32 field_C;
};
static_assert(sizeof(Vector3) == 0x10);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct AirOpsBlock {
    u8 unknown_0[0x3C];
    Ref<Object_29> field_3C;
};
static_assert(sizeof(AirOpsBlock) == 0x40);
struct BotState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotState) == 0x4);
struct BotTaskLand {
    s32 field_0;
    u8 unknown_4[0xB4];
    BotStateRegistry field_B8;
    u8 unknown_BC[0x10];
    BotState field_CC;
    u8 unknown_D0[0x38];
    BotStateFollow field_108;
    u8 unknown_10C[0x94];
    s32 field_1A0;
    Ref<BotTaskLand> botTaskLand_1A4;
    s32 field_1A8;
    s32 field_1AC;
    s32 field_1B0;
    s32 field_1B4;
    u8 field_1B8;
    u8 unknown_1B9[0x7];
    s32 field_1C0;
    Ref<BotTaskLand> botTaskLand_1C4;
    s32 field_1C8;
    s32 field_1CC;
    s32 field_1D0;
    s32 field_1D4;
    u8 field_1D8;
    u8 unknown_1D9[0x7];
    s32 field_1E0;
    Ref<BotTaskLand> botTaskLand_1E4;
    s32 field_1E8;
    s32 field_1EC;
    s32 field_1F0;
    s32 field_1F4;
    u8 field_1F8;
    u8 unknown_1F9[0x7];
    s32 field_200;
    Ref<BotTaskLand> botTaskLand_204;
    s32 field_208;
    s32 field_20C;
    s32 field_210;
    s32 field_214;
    u8 field_218;
    u8 unknown_219[0xF];
    s32 field_228;
    Ref<BotTaskLand> botTaskLand_22C;
    s32 field_230;
    s32 field_234;
    s32 field_238;
    s32 field_23C;
    u8 field_240;
    u8 unknown_241[0x13];
    s32 field_254;
    Ref<BotTaskLand> botTaskLand_258;
    s32 field_25C;
    s32 field_260;
    s32 field_264;
    s32 field_268;
    u8 field_26C;
    u8 unknown_26D[0x7];
    u8 field_274;
    u8 field_275;
    u8 unknown_276[0x9A];
    Ref<Object_24> field_310;
    u8 unknown_314[0xE4];
    u8 items_3F8[3065];
    u8 unknown_FF1[0x3];
};
static_assert(sizeof(BotTaskLand) == 0xFF4);
struct ArchiveReaderRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReaderRef) == 0x4);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_22) == 0x54);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct BotStateLandFinal {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
    u8 unknown_8[0x18];
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(BotStateLandFinal) == 0x24);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0x72C];
    Ref<Object_28> field_72C;
};
static_assert(sizeof(Object_27) == 0x730);
struct Object_28 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_28) == 0x3C);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
#pragma pack(pop)
}
