// xai946fc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai946fc0e {
#pragma pack(push, 1)
struct AiParty;
struct Object_2;
struct Session;
struct Object_3;
struct Object_5;
struct Object_6;
struct Unit;
struct SessionMessage66;
struct Object_10;
struct Object_11;
struct ShipAi;
struct Object_14;
struct TargetSubscription;
struct ArchiveReader;
struct Object_16;
struct BotConditionTimed;
struct Object_18;
struct BotCondition;

struct AiParty {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AiParty) == 0x4);
struct Object_2 {
    float field_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_3 {
    u8 unknown_0[0x19CC];
    Ref<Object_5> field_19CC;
    u8 unknown_19D0[0x520];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_3) == 0x1FE8);
struct Object_5 {
    u8 unknown_0[0x58];
    Ref<Object_6> field_58;
};
static_assert(sizeof(Object_5) == 0x5C);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    Ref<Unit> unit_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Unit {
    u8 unknown_0[0x54];
    Ref<AiParty> side;
    u8 unknown_58[0x4];
    u8 inWorld;
    u8 gone;
    u8 removed;
    u8 unknown_5F[0x1];
    u8 dying;
    u8 unknown_61[0x2A3];
    u8 movedCost[4];   // +304: units::RoleState::cost
    u8 unknown_308[0x6CC];
    Ref<Unit> squadron;
};
static_assert(sizeof(Unit) == 0x9D8);
struct SessionMessage66 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage66) == 0x4);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 unknown_18[0x8];
    u32 field_20;
};
static_assert(sizeof(Object_10) == 0x24);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct ShipAi {
    float turnBudget08[3];
    Object_10 value14c;
    u8 unknown_30[0xB4];
    Object_11 turnCircleCruise3cc;
};
static_assert(sizeof(ShipAi) == 0xF0);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct TargetSubscription {
    s32 vtable;
    String values;
    s32 entity;
    Object_14 field_10;
    s32 target;
    Object_14 field_20;
};
static_assert(sizeof(TargetSubscription) == 0x2C);
struct ArchiveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReader) == 0x4);
struct Object_16 {
    Ref<Object_16> field_0;
    Ref<Object_16> field_4;
    Ref<Object_16> field_8;
    u8 unknown_C[0x3];
    u8 field_F;
};
static_assert(sizeof(Object_16) == 0x10);
struct BotConditionTimed {
    s32 field_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(BotConditionTimed) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct BotCondition {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(BotCondition) == 0x8);
#pragma pack(pop)
}
