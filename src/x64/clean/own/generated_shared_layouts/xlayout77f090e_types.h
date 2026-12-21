// xlayout77f090e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xlayout77f090e {
#pragma pack(push, 1)
struct Replication;
struct Object_2;
struct Object_3;
struct MParatrooper;
struct WarningManager;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct Object_11;
struct Object_13;
struct ReconDetection;
struct Session;
struct Object_17;
struct Object_16;
struct Object_18;
struct EntityHandleTable;
struct UnitGroup;
struct Object_21;
struct Object_22;
struct SessionMessage;
struct EntityWeaponDirectorRef;
struct Object_25;
struct Object_27;
struct GameParticipant;
struct Object_28;
struct Object_29;
struct SessionDeferred;
struct MultiScore;
struct Object_32;
struct Object_33;
struct NetEntityCreateMessage;
struct Object_35;
struct LuaStateOwner;
struct Object_37;
struct Object_38;
struct MissionLua;
struct MultiScoreHolder;

struct Replication {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Replication) == 0x4);
struct Object_2 {
    u8 unknown_0[0x5D4];
    s32 field_5D4;
    u8 unknown_5D8[0x12F0];
    s32 field_18C8;
    Ref<GameParticipant> gameParticipant_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0x118];
    Ref<Object_37> field_1A08;
    u8 unknown_1A0C[0x5D8];
    s32 field_1FE4;
};
static_assert(sizeof(Object_2) == 0x1FE8);
struct Object_3 {
    u8 unknown_0[0xB];
    u8 field_B;
};
static_assert(sizeof(Object_3) == 0xC);
struct MParatrooper {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x130];
    s32 field_188;
};
static_assert(sizeof(MParatrooper) == 0x18C);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
struct Object_6 {
    s32 field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    Ref<Object_9> field_0;
    u8 unknown_4[0x4];
    Ref<Object_11> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_10) == 0x54);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_11 {
    u8 unknown_0[0x298];
    Object_12 field_298;
};
static_assert(sizeof(Object_11) == 0x2A4);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_10> field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct ReconDetection {
    u8 unknown_0[0x34];
};
static_assert(sizeof(ReconDetection) == 0x34);
struct Session {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x12];
    u32 field_70;
    u8 unknown_74[0x49];
    u8 field_BD;
    u8 unknown_BE[0xC6];
    u8 field_184;
    u8 unknown_185[0x3];
    Ref<Object_18> transport[9];
    Ref<Object_18> items_1AC[15];
    ReconDetection items_1E8[1];
    u8 unknown_21C[0x68];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
    u8 unknown_288[0x2A0];
    Ref<Object_18> field_528;
};
static_assert(sizeof(Session) == 0x52C);
struct Object_17 {
    Ref<Object_18> field_0;
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_16 {
    u32 table;
    u8 unknown_4[0x8];
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x5];
    Object_17 field_20;
    u32 field_24;
    Ref<Object_18> field_28;
    Ref<Object_22> field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
};
static_assert(sizeof(Object_16) == 0x34);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct EntityHandleTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityHandleTable) == 0x4);
struct UnitGroup {
    u8 unknown_0[0x4F8];
    s32 memberCount;
};
static_assert(sizeof(UnitGroup) == 0x4FC);
struct Object_21 {
    u8 unknown_0[0x10];
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_21) == 0x30);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct SessionMessage {
    u8 unknown_0[0x1C];
    u16 direction;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(SessionMessage) == 0x20);
struct EntityWeaponDirectorRef {
    Ref<Object_16> field_0;
};
static_assert(sizeof(EntityWeaponDirectorRef) == 0x4);
struct Object_25 {
    u8 unknown_0[0x184];
    u8 field_184;
    u8 unknown_185[0x3];
};
static_assert(sizeof(Object_25) == 0x188);
struct Object_27 {
    u8 unknown_0[0x14];
    Ref<Session> session_14;
};
static_assert(sizeof(Object_27) == 0x18);
struct GameParticipant {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x1E];
    s32 field_28;
    u8 unknown_2C[0xC];
    Object_27 field_38;
};
static_assert(sizeof(GameParticipant) == 0x50);
struct Object_28 {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_29>> field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct SessionDeferred {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SessionDeferred) == 0xC);
struct MultiScore {
    u8 unknown_0[0x310];
    u8 field_310;
    u8 unknown_311[0x3];
};
static_assert(sizeof(MultiScore) == 0x314);
struct Object_32 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    u8 unknown_0[0xF26E50];
    u8 field_F26E50;
    u8 unknown_F26E51[0x3];
};
static_assert(sizeof(Object_33) == 0xF26E54);
struct NetEntityCreateMessage {
    s32 field_0;
    u8 unknown_4[0xC0];
    u8 field_C4;
    u8 unknown_C5[0x47];
    s32 field_10C;
};
static_assert(sizeof(NetEntityCreateMessage) == 0x110);
struct Object_35 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_35) == 0x30);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_37 {
    u8 unknown_0[0x4];
    Ref<Object_38> field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct Object_38 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct MissionLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLua) == 0x4);
struct MultiScoreHolder {
    u8 unknown_0[0x4];
    String field_4;
    u8 unknown_C[0x4];
    MissionLua field_10;
};
static_assert(sizeof(MultiScoreHolder) == 0x14);
#pragma pack(pop)
}
