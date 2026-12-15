// xscripta13a60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscripta13a60e {
#pragma pack(push, 1)
struct AiCommandAttack;
struct LuaObject;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_8;
struct Object_9;
struct AiGroup;
struct Object_10;
struct Object_11;
struct EntityHandleTable;
struct Object_13;
struct LuaReference;
struct Object_15;
struct ObjectHandle;
struct LuaBinding;
struct LuaStateOwner;
struct SizedStoragePool;
struct Object_20;
struct MissionEntity;
struct Object_22;
struct AiPlanner;
struct Game;

struct AiCommandAttack {
    u8 unknown_0[0x1C];
    Ref<Object_4> field_1C;
};
static_assert(sizeof(AiCommandAttack) == 0x20);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_4 {
    u8 unknown_0[0x5640];
    Ref<Ref<Object_5>> field_5640;
};
static_assert(sizeof(Object_4) == 0x5644);
struct Object_5 {
    u8 unknown_0[0x8];
    Ref<MissionEntity> missionEntity_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x16C];
    s32 field_16C;
};
static_assert(sizeof(Object_6) == 0x170);
struct Object_8 {
    u8 unknown_0[0x3];
    Ref<char> unit_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct AiGroup {
    u8 unknown_0[0x1];
    u8 items_1[7];
    s32 place;
    u32 field_C;
    Ref<Object_15> field_10;
    s32 context;
    Ref<AiGroup> aiGroup_18;
    LuaObject field_1C;
    u8 unknown_20[0x10];
    LuaObject field_30;
    u8 unknown_34[0x10];
    LuaObject field_44;
    u8 unknown_48[0x10];
    LuaObject field_58;
    u8 unknown_5C[0x10];
    LuaObject field_6C;
    u8 unknown_70[0x55C4];
    s32 field_5634;
    s32 field_5638;
    Object_9 field_563C;
    s32 field_5644;
    u8 field_5648;
    u8 unknown_5649[0x3];
    Ref<Object_22> field_564C;
};
static_assert(sizeof(AiGroup) == 0x5650);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<char> unit_4;
    Ref<char> unit_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    Ref<AiPlanner> aiPlanner_0;
    u8 unknown_4[0x8];
    Ref<AiPlanner> aiPlanner_C;
    Ref<AiPlanner> aiPlanner_10;
    Ref<AiPlanner> aiPlanner_14;
    Ref<AiPlanner> aiPlanner_18;
    Ref<AiPlanner> aiPlanner_1C;
};
static_assert(sizeof(Object_11) == 0x20);
struct EntityHandleTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityHandleTable) == 0x4);
struct Object_13 {
    Ref<Object_13> field_0;
    u8 unknown_4[0x4];
    Ref<MissionEntity> missionEntity_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct LuaReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReference) == 0x4);
struct Object_15 {
    Ref<Object_15> field_0;
    Ref<Object_15> field_4;
    Ref<MissionEntity> missionEntity_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct ObjectHandle {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(ObjectHandle) == 0x14);
struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_20 {
    u8 field_0;
    u8 unknown_1[0x3];
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct AiPlanner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AiPlanner) == 0x4);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
#pragma pack(pop)
}
