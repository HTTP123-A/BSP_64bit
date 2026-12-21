// xai77ca60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai77ca60e {
#pragma pack(push, 1)
struct UnitGroup;
struct SessionMessage;
struct Session;
struct Object_4;
struct Object_5;
struct Object_6;
struct PilotPlanElement;
struct ObserverLink;
struct BotObserverHolder;
struct Observer;
struct Vt00D056D0;
struct OwnedObjectHolder;
struct Object_13;
struct Object_14;
struct BotApproachRocket;
struct Object_16;
struct Object_17;
struct BotTask;
struct Object_19;
struct SlotCounter;

struct UnitGroup {
    u8 unknown_0[0x14];
    Ref<Session> session_14;
    u8 unknown_18[0x45];
    u8 field_5D;
    u8 unknown_5E[0x226];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
    u8 unknown_288[0x270];
    s32 memberCount;
};
static_assert(sizeof(UnitGroup) == 0x4FC);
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
struct Session {
    u8 unknown_0[0x1AC];
    u32 field_1AC;
    u8 unknown_1B0[0xD4];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
};
static_assert(sizeof(Session) == 0x288);
struct Object_4 {
    u8 unknown_0[0x21A0];
    Ref<SlotCounter> slotCounter_21A0;
};
static_assert(sizeof(Object_4) == 0x21A4);
struct Object_5 {
    u8 unknown_0[0x420];
    float field_420;
};
static_assert(sizeof(Object_5) == 0x424);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct PilotPlanElement {
    s32 field_0;
    Ref<Object_14> field_4;
};
static_assert(sizeof(PilotPlanElement) == 0x8);
struct ObserverLink {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverLink) == 0x4);
struct BotObserverHolder {
    s32 field_0;
    u8 unknown_4[0x10];
    Ref<Observer> observer_14;
    u8 unknown_18[0xC];
    ObserverLink field_24;
};
static_assert(sizeof(BotObserverHolder) == 0x28);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Vt00D056D0 {
    s32 field_0;
};
static_assert(sizeof(Vt00D056D0) == 0x4);
struct OwnedObjectHolder {
    s32 field_0;
    Ref<Object_13> field_4;
};
static_assert(sizeof(OwnedObjectHolder) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct BotApproachRocket {
    u8 unknown_0[0xC];
    Ref<Object_16> field_C;
    u8 unknown_10[0x4];
    Ref<Object_17> field_14;
    u8 unknown_18[0x14];
    float field_2C;
    float field_30;
    float field_34;
    u8 unknown_38[0x8];
    float field_40;
};
static_assert(sizeof(BotApproachRocket) == 0x44);
struct Object_16 {
    u8 unknown_0[0x398];
    float field_398;
};
static_assert(sizeof(Object_16) == 0x39C);
struct Object_17 {
    u8 unknown_0[0x100];
    float field_100;
};
static_assert(sizeof(Object_17) == 0x104);
struct BotTask {
    s32 kind;
    u32 ownerBot;
    u8 unknown_8[0x304];
    s32 field_30C;
    Ref<Object_19> field_310;
    u8 unknown_314[0x78];
    BotObserverHolder field_38C;
};
static_assert(sizeof(BotTask) == 0x3B4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct SlotCounter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SlotCounter) == 0x4);
#pragma pack(pop)
}
