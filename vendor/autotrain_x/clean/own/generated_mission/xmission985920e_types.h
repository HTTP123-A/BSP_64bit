// xmission985920e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission985920e {
#pragma pack(push, 1)
struct WarningManager;
struct Object_3;
struct WarningEventRecord;
struct Object_5;
struct SizedStoragePool;
struct Object_7;
struct LuaVariantVector;
struct Object_9;
struct WarningHook;
struct LuaObject;
struct LuaStateOwner;
struct Object_13;
struct Object_14;
struct Object_17;
struct Object_16;
struct Object_15;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct XLiveSystem;
struct Object_25;
struct PilotCommand;
struct Object_27;
struct MoveToTarget;
struct Object_29;
struct Object_30;
struct MissionLuaHost;

struct WarningManager {
    u8 unknown_0[0x4];
    float field_4;
    float airRaidDeadline;
    float field_C;
    float collisionDeadline;
    float field_14;
    float field_18;
    float field_1C;
    float construction;
    Ref<Object_3> field_24;
    u8 unknown_28[0xA8];
    u8 field_D0;
    u8 unknown_D1[0x33];
    u8 field_104;
    u8 field_105;
    u8 unknown_106[0x2];
    u32 field_108;
    u8 unknown_10C[0x10];
    u32 field_11C;
    u8 unknown_120[0x10];
    u32 field_130;
    u8 unknown_134[0x40];
    float field_174;
    s32 field_178;
    float field_17C;
    s32 field_180;
    u8 unknown_184[0xC];
    Ref<Object_14> field_190;
    Ref<Object_14> field_194;
    float field_198;
};
static_assert(sizeof(WarningManager) == 0x19C);
struct Object_3 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct WarningEventRecord {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(WarningEventRecord) == 0x8);
struct Object_5 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct Object_9 {
    u8 unknown_0[0x1A08];
    Ref<MissionLuaHost> missionLuaHost_1A08;
};
static_assert(sizeof(Object_9) == 0x1A0C);
struct WarningHook {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningHook) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_13 {
    u8 unknown_0[0x230];
    s32 field_230;
};
static_assert(sizeof(Object_13) == 0x234);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_17 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_17) == 0x2);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
    Object_17 field_C;
    u8 unknown_E[0x6];
    Ref<Object_20> field_14;
    s32 field_18;
};
static_assert(sizeof(Object_16) == 0x1C);
struct Object_15 {
    s32 field_0;
    Object_16 field_4;
};
static_assert(sizeof(Object_15) == 0x20);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Object_16 field_10;
};
static_assert(sizeof(Object_18) == 0x2C);
struct Object_19 {
    Ref<Object_19> field_0;
    u8 unknown_4[0x4];
    Ref<Object_19> field_8;
    u8 unknown_C[0x4];
    Object_16 field_10;
};
static_assert(sizeof(Object_19) == 0x2C);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Object_20> field_4;
    Ref<Object_20> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_20) == 0x20);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    Ref<Object_22> field_0;
    Ref<Object_22> field_4;
    Ref<Object_22> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x9];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_22) == 0x20);
struct Object_23 {
    Ref<Object_21> field_0;
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct XLiveSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveSystem) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct PilotCommand {
    u8 unknown_0[0x2BC];
    float field_2BC;
    u8 unknown_2C0[0x10];
    s32 field_2D0;
    u8 unknown_2D4[0x1C];
    Ref<Object_27> field_2F0;
};
static_assert(sizeof(PilotCommand) == 0x2F4);
struct Object_27 {
    u8 unknown_0[0xC64];
    float field_C64;
};
static_assert(sizeof(Object_27) == 0xC68);
struct MoveToTarget {
    u8 field_0;
    u8 field_1;
    u8 unknown_2[0x6];
    Vec3 field_8;
};
static_assert(sizeof(MoveToTarget) == 0x14);
struct Object_29 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct Object_30 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_30) == 0xC);
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaHost) == 0x4);
#pragma pack(pop)
}
