// xshared9b34b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared9b34b0e {
#pragma pack(push, 1)
struct BotTaskLand;
struct Vt00D20838;
struct TargetObserver;
struct BotApproachMoveTo;
struct SquadronAutoTarget;
struct GameSingleton;
struct RefPtrPair;
struct Object_8;
struct Object_9;
struct GraphicsSingleton;
struct Object_11;
struct NamedPointerListArray;
struct Object_13;

struct BotTaskLand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskLand) == 0x4);
struct Vt00D20838 {
    s32 field_0;
};
static_assert(sizeof(Vt00D20838) == 0x4);
struct TargetObserver {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TargetObserver) == 0x4);
struct BotApproachMoveTo {
    s32 field_0;
    u8 unknown_4[0x2C];
    TargetObserver field_30;
};
static_assert(sizeof(BotApproachMoveTo) == 0x34);
struct SquadronAutoTarget {
    s32 vtable00;
    u8 unknown_4[0x8];
    s32 field_C;
    u8 unknown_10[0x4];
    s32 filterCVtable1c;
    u8 unknown_18[0x4];
    s32 selector2c;
};
static_assert(sizeof(SquadronAutoTarget) == 0x20);
struct GameSingleton {
    s32 field_0;
};
static_assert(sizeof(GameSingleton) == 0x4);
struct RefPtrPair {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(RefPtrPair) == 0x8);
struct Object_8 {
    u8 unknown_0[0x68];
    Ref<Object_9> field_68;
};
static_assert(sizeof(Object_8) == 0x6C);
struct Object_9 {
    Ref<Object_9> field_0;
    u8 unknown_4[0x4];
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct GraphicsSingleton {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GraphicsSingleton) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct NamedPointerListArray {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(NamedPointerListArray) == 0xC);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_13) == 0x14);
#pragma pack(pop)
}
