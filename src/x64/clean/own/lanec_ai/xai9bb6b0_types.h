// xai9bb6b0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9bb6b0 {
#pragma pack(push, 1)
struct BotTaskSplitS;
struct BotTaskMoveOnPath;
struct Object_3;
struct BotApproachMoveTo;
struct BotStateMoveToCircle;
struct DebugDraw;
struct Object_7;
struct Object_8;
struct BotStateMoveTo;
struct BotStateDogfightMoveTo;
struct LandMoveToState;
struct BotApproach;
struct BotTaskMoveTo;
struct Object_14;
struct BotTaskMoveToForAttackMove;
struct Object_16;
struct PlaneClass;

struct BotTaskSplitS {
    s32 field_0;
    u8 unknown_4[0x2F0];
    Ref<Object_16> field_2F4;
    Ref<PlaneClass> planeClass_2F8;
    u8 unknown_2FC[0xFC];
    s32 field_3F8;
    float field_3FC;
    float field_400;
};
static_assert(sizeof(BotTaskSplitS) == 0x404);
struct BotTaskMoveOnPath {
    u8 unknown_0[0x3F8];
    Ref<s32> field_3F8;
};
static_assert(sizeof(BotTaskMoveOnPath) == 0x3FC);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_3) == 0x10);
struct BotApproachMoveTo {
    u8 unknown_0[0x48];
    float field_48;
    float field_4C;
    float field_50;
};
static_assert(sizeof(BotApproachMoveTo) == 0x54);
struct BotStateMoveToCircle {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(BotStateMoveToCircle) == 0x8);
struct DebugDraw {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(DebugDraw) == 0x1C);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x268];
    s32 field_268;
};
static_assert(sizeof(Object_8) == 0x26C);
struct BotStateMoveTo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateMoveTo) == 0x4);
struct BotStateDogfightMoveTo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateDogfightMoveTo) == 0x4);
struct LandMoveToState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandMoveToState) == 0x4);
struct BotApproach {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproach) == 0x4);
struct BotTaskMoveTo {
    u8 unknown_0[0x310];
    Ref<Object_14> field_310;
    u8 unknown_314[0xE4];
    BotApproach field_3F8;
};
static_assert(sizeof(BotTaskMoveTo) == 0x3FC);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct BotTaskMoveToForAttackMove {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskMoveToForAttackMove) == 0x4);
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
