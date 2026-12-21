// xai72bce0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai72bce0e {
#pragma pack(push, 1)
struct CommandTarget;
struct GunBot;
struct Observer;
struct TickSubnodeOwner;
struct Gun;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Entity;
struct Unit;
struct Object_14;
struct UnitGroup;
struct Object_16;
struct Object_17;
struct SessionMessage;
struct Object_19;
struct Object_20;
struct SlotCounter;

struct CommandTarget {
    u8 isUnit;
    u8 isPlace;
    u16 unitId;
    s32 unit;
    float place;
    float field_C;
    float field_10;
    float radius;
};
static_assert(sizeof(CommandTarget) == 0x18);
struct GunBot {
    u32 table;
    u8 unknown_4[0x18];
    CommandTarget field_1C;
    u8 unknown_34[0x24];
    s32 field_58;
    u8 unknown_5C[0x20];
    u8 field_7C;
    u8 unknown_7D[0x7];
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    u8 unknown_9C[0x18];
    float field_B4;
};
static_assert(sizeof(GunBot) == 0xB8);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct TickSubnodeOwner {
    Ref<Object_20> field_0;
};
static_assert(sizeof(TickSubnodeOwner) == 0x4);
struct Gun {
    u8 unknown_0[0x310];
    u32 field_310;
    u8 unknown_314[0x7C];
    Ref<Object_7> botSlot1;
    Ref<Object_8> botSlot16;
    Ref<GunBot> botSlot4;
    Ref<Object_9> torpedoTarget;
    Ref<Object_10> field_3A0;
    Ref<GunBot> gunBot_3A4;
    u8 unknown_3A8[0x48];
    Ref<Object_11> owner;
    Ref<Object_6> gunClass;
};
static_assert(sizeof(Gun) == 0x3F8);
struct Object_6 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_6) == 0x84);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Entity {
    u8 unknown_0[0x284];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
};
static_assert(sizeof(Entity) == 0x288);
struct Unit {
    u8 unknown_0[0x538];
    Ref<Object_14> unitClass;
};
static_assert(sizeof(Unit) == 0x53C);
struct Object_14 {
    u8 unknown_0[0x510];
    float field_510;
    float field_514;
};
static_assert(sizeof(Object_14) == 0x518);
struct UnitGroup {
    u8 unknown_0[0x14];
    Ref<UnitGroup> unitGroup_14;
    u8 unknown_18[0x44];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x14B];
    u32 field_1AC;
    u8 unknown_1B0[0xD4];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
};
static_assert(sizeof(UnitGroup) == 0x288);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x113];
    u16 field_174;
    u8 unknown_176[0x10E];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
};
static_assert(sizeof(Object_17) == 0x288);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    u16 entries;
    u8 unknown_22[0x2];
};
static_assert(sizeof(SessionMessage) == 0x24);
struct Object_19 {
    u8 unknown_0[0x21A0];
    Ref<SlotCounter> slotCounter_21A0;
};
static_assert(sizeof(Object_19) == 0x21A4);
struct Object_20 {
    u8 unknown_0[0x30];
    s32 field_30;
};
static_assert(sizeof(Object_20) == 0x34);
struct SlotCounter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SlotCounter) == 0x4);
#pragma pack(pop)
}
