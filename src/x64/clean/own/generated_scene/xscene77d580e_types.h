// xscene77d580e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene77d580e {
#pragma pack(push, 1)
struct SpawnPoint;
struct SessionMessage;
struct Entity;
struct Object_4;
struct Object_5;
struct CommandTarget;
struct EntityOrderMessage;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct AiGroup;
struct Object_14;
struct Unit;
struct Object_16;
struct Game;
struct Object_18;
struct FrontEndManager;
struct EntityObserver;
struct KeyframeEventNoEntity;
struct Object_22;
struct Object_23;
struct Object_24;
struct Observer;
struct Object_26;
struct Object_27;
struct MParatrooper;
struct SoldierEntity;
struct Object_30;
struct Object_31;
struct Object_32;
struct HudLimboScreen;

struct SpawnPoint {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpawnPoint) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    u8 entries;
    u8 unknown_21[0x3];
};
static_assert(sizeof(SessionMessage) == 0x24);
struct Entity {
    u8 unknown_0[0x16C];
    Ref<AiGroup> aiGroup_16C;
    u8 unknown_170[0x114];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
};
static_assert(sizeof(Entity) == 0x288);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u16 field_0;
    u16 field_2;
    Ref<Object_9> field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_5) == 0x18);
struct CommandTarget {
    u8 isUnit;
    u8 unknown_1[0x1];
    u16 unitId;
    Ref<Object_9> unit;
    float place;
    float field_C;
    float field_10;
    float radius;
};
static_assert(sizeof(CommandTarget) == 0x18);
struct EntityOrderMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityOrderMessage) == 0x4);
struct Object_9 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_9) == 0x178);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x9D4];
    Ref<Object_9> field_9D4;
};
static_assert(sizeof(Object_12) == 0x9D8);
struct AiGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AiGroup) == 0x4);
struct Object_14 {
    u8 unknown_0[0x14];
    Ref<Entity> entity_14;
};
static_assert(sizeof(Object_14) == 0x18);
struct Unit {
    u8 unknown_0[0x308];
    u8 movedSellTime[4];   // +308: units::RoleState::sellTime
};
static_assert(sizeof(Unit) == 0x30C);
struct Object_16 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Game {
    u8 unknown_0[0x1FE4];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct Object_18 {
    u8 unknown_0[0x100];
    float field_100;
    float field_104;
};
static_assert(sizeof(Object_18) == 0x108);
struct FrontEndManager {
    u8 unknown_0[0x4];
    s32 currentInterface;
    u8 unknown_8[0x14];
    s32 currentArgument;
    s32 requestedInterface;
    u8 unknown_24[0x14];
    s32 requestedArgument;
    u8 unknown_3C[0xAC];
    Ref<HudLimboScreen> hudLimboScreen_E8;
};
static_assert(sizeof(FrontEndManager) == 0xEC);
struct EntityObserver {
    s32 active10;
    s32 entity14;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
};
static_assert(sizeof(EntityObserver) == 0x18);
struct KeyframeEventNoEntity {
    s32 field_0;
    String field_4;
    u8 field_C;
    u8 unknown_D[0x3];
    EntityObserver field_10;
};
static_assert(sizeof(KeyframeEventNoEntity) == 0x28);
struct Object_22 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    float field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_24) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    Ref<Object_23> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct Object_27 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    Ref<Object_22> field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct MParatrooper {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x33];
    u32 field_FC;
    u8 unknown_100[0x54];
    String field_154;
    u8 unknown_15C[0x308];
    Ref<Object_30> field_464;
    u8 unknown_468[0x4];
    float field_46C;
    u8 unknown_470[0x4];
    float field_474;
    Ref<SoldierEntity> soldierEntity_478;
    u8 unknown_47C[0x18];
    float field_494;
    s32 field_498;
    s32 field_49C;
    float field_4A0;
    s32 field_4A4;
    float field_4A8;
    s32 field_4AC;
    float field_4B0;
    float field_4B4;
};
static_assert(sizeof(MParatrooper) == 0x4B8);
struct SoldierEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoldierEntity) == 0x4);
struct Object_30 {
    u8 unknown_0[0xC];
    Ref<Object_31> field_C;
};
static_assert(sizeof(Object_30) == 0x10);
struct Object_31 {
    u8 unknown_0[0x130];
    Ref<Object_32> field_130;
};
static_assert(sizeof(Object_31) == 0x134);
struct Object_32 {
    u8 unknown_0[0x2C];
    s32 field_2C;
};
static_assert(sizeof(Object_32) == 0x30);
struct HudLimboScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudLimboScreen) == 0x4);
#pragma pack(pop)
}
