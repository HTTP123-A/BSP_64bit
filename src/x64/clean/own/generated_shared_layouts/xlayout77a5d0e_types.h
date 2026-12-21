// xlayout77a5d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xlayout77a5d0e {
#pragma pack(push, 1)
struct Object_2;
struct Unit;
struct Object_5;
struct Session;
struct Object_3;
struct Object_7;
struct Object_6;
struct Object_8;
struct ReconDetectionSet;
struct Object_11;
struct Object_12;
struct NetEntity;
struct Object_13;
struct ObserverMember;
struct Object_15;
struct Object_17;
struct Object_16;
struct Object_18;
struct Object_19;
struct Object_21;
struct SessionOwner;
struct Object_22;
struct Object_23;
struct SessionMessage;
struct SizedStoragePool;
struct Object_27;
struct UnitInstance;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;

struct Object_2 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x1C];
    s32 field_24;
};
static_assert(sizeof(Object_2) == 0x28);
struct Unit {
    u8 unknown_0[0x188];
    Object_2 ownerSlot;
};
static_assert(sizeof(Unit) == 0x1B0);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Session {
    u8 unknown_0[0x5E];
    u8 field_5E;
    u8 unknown_5F[0x95];
    s32 role;
    u8 unknown_F8[0x7C];
    u16 field_174;
    u8 unknown_176[0x12E];
    Object_5 field_2A4;
    u8 unknown_2AC[0x27C];
    s32 field_528;
};
static_assert(sizeof(Session) == 0x52C);
struct Object_3 {
    u8 unknown_0[0x5D4];
    s32 field_5D4;
    u8 unknown_5D8[0x1314];
    s32 field_18EC;
    u8 unknown_18F0[0x10C];
    s32 field_19FC;
    u8 unknown_1A00[0x4F0];
    Session field_1EF0;
};
static_assert(sizeof(Object_3) == 0x241C);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
    Object_7 field_8;
};
static_assert(sizeof(Object_6) == 0x18);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct ReconDetectionSet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReconDetectionSet) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_30> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct NetEntity {
    u8 unknown_0[0x1E4];
    ReconDetectionSet field_1E4;
    u8 unknown_1E8[0x9C];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
    u8 unknown_288[0x10];
    Object_11 field_298;
    Object_12 field_2A4;
    u8 unknown_2B0[0x18];
    u16 field_2C8;
    u8 unknown_2CA[0xE];
    u8 movedPlayer[4];   // +2D8: units::RoleState::lastHit.player
};
static_assert(sizeof(NetEntity) == 0x2DC);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct ObserverMember {
    u8 unknown_0[0x14];
    Ref<NetEntity> netEntity_14;
};
static_assert(sizeof(ObserverMember) == 0x18);
struct Object_15 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Object_22> field_14;
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_15) == 0x20);
struct Object_17 {
    Ref<Object_18> field_0;
    u8 unknown_4[0x4];
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_16 {
    Ref<Object_16> field_0;
    u8 unknown_4[0x4];
    u8 items_8[10];
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_16) == 0x14);
struct Object_18 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_18) == 0x54);
struct Object_19 {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x4];
    Ref<Object_18> field_14;
};
static_assert(sizeof(Object_19) == 0x18);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct SessionOwner {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x12E];
    Object_21 field_2A4;
};
static_assert(sizeof(SessionOwner) == 0x2AC);
struct Object_22 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_22) == 0x54);
struct Object_23 {
    Ref<Object_23> field_0;
    u8 unknown_4[0x4];
    Ref<Object_22> field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    String entries;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(SessionMessage) == 0x2C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x4F];
    Ref<Object_27> field_54;
};
static_assert(sizeof(Object_27) == 0x58);
struct UnitInstance {
    u8 unknown_0[0x2A8];
    Ref<s32> field_2A8;
    s32 field_2AC;
    u8 unknown_2B0[0x120];
    Ref<UnitInstance> unitInstance_3D0;
};
static_assert(sizeof(UnitInstance) == 0x3D4);
struct Object_29 {
    Ref<Object_12> field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    Ref<Object_30> field_0;
    Ref<Object_31> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_30) == 0xC);
struct Object_31 {
    Ref<Object_30> field_0;
    Ref<Ref<Object_31>> field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    Ref<Object_32> field_0;
    u8 unknown_4[0x4];
    Ref<NetEntity> netEntity_8;
};
static_assert(sizeof(Object_32) == 0xC);
#pragma pack(pop)
}
