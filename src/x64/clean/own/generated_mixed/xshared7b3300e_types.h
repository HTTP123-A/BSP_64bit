// xshared7b3300e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared7b3300e {
#pragma pack(push, 1)
struct Point3PtrArray;
struct NetPath;
struct UnitOwnerEntity;
struct Object_4;
struct PilotPlanElement;
struct ObserverLockedLink;
struct LandSharedState;
struct Vector3;
struct Vt00D05840;
struct BotCondition;

struct Point3PtrArray {
    u32 table;
    u32 field_4;
    u8 unknown_8[0x10];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Point3PtrArray) == 0x1C);
struct NetPath {
    u8 unknown_0[0x310];
    u8 items_310[25];
    u8 unknown_329[0x3];
};
static_assert(sizeof(NetPath) == 0x32C);
struct UnitOwnerEntity {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0xC];
    s32 field_34;
    u8 unknown_38[0x138];
    s32 field_170;
    u8 unknown_174[0xC];
    s32 field_180;
    u8 unknown_184[0x60];
    s32 field_1E4;
    u8 unknown_1E8[0xC];
    s32 field_1F4;
    u8 unknown_1F8[0x118];
    u8 items_310[25];
    u8 unknown_329[0x3];
};
static_assert(sizeof(UnitOwnerEntity) == 0x32C);
struct Object_4 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0xF];
    s32 field_20;
    u32 field_24;
};
static_assert(sizeof(Object_4) == 0x28);
struct PilotPlanElement {
    s32 field_0;
};
static_assert(sizeof(PilotPlanElement) == 0x4);
struct ObserverLockedLink {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverLockedLink) == 0x4);
struct LandSharedState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandSharedState) == 0x4);
struct Vector3 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Vt00D05840 {
    s32 field_0;
};
static_assert(sizeof(Vt00D05840) == 0x4);
struct BotCondition {
    s32 field_0;
};
static_assert(sizeof(BotCondition) == 0x4);
#pragma pack(pop)
}
