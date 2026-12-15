// xmission7f8180e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission7f8180e {
#pragma pack(push, 1)
struct Object_2;
struct GameParticipant;
struct Object_3;
struct RaceRecord;
struct Party;
struct Object_7;
struct SizedStoragePool;
struct UnitHeadingCommand;
struct Object_10;
struct HelmCommand;
struct Object_12;
struct Object_14;
struct SupportSite;
struct Object_15;
struct Object_16;
struct UnitInstance;
struct Game;
struct Object_19;
struct Session;
struct Object_20;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_30;
struct Object_29;
struct SpatialIndex;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct UnitController;
struct DYN;
struct GameDynamicsList;

struct Object_2 {
    Ref<Object_3> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct GameParticipant {
    u8 unknown_0[0x104];
    Object_2 field_104;
};
static_assert(sizeof(GameParticipant) == 0x10C);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct RaceRecord {
    s32 nativeVtable00;
    u8 unknown_4[0x4];
    String field_8;
};
static_assert(sizeof(RaceRecord) == 0x10);
struct Party {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Party) == 0x4);
struct Object_7 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_7) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct UnitHeadingCommand {
    u8 unknown_0[0x44];
    float field_44;
    u8 unknown_48[0x4];
    u8 field_4C;
    u8 unknown_4D[0x3];
    Ref<Object_10> field_50;
};
static_assert(sizeof(UnitHeadingCommand) == 0x54);
struct Object_10 {
    u8 unknown_0[0x1018];
    Ref<UnitController> unitController_1018;
};
static_assert(sizeof(Object_10) == 0x101C);
struct HelmCommand {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(HelmCommand) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct SupportSite {
    u8 unknown_0[0x310];
    Object_14 field_310;
    s32 field_318;
    u8 unknown_31C[0x24];
    u8 field_340;
    u8 unknown_341[0x3];
};
static_assert(sizeof(SupportSite) == 0x344);
struct Object_15 {
    Ref<Object_14> field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<Object_16> field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_16) == 0x14);
struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
struct Object_19 {
    u8 unknown_0[0x8];
    Ref<Object_19> field_8;
    u8 unknown_C[0x1C];
    Ref<Object_28> field_28;
    u8 unknown_2C[0x3C];
    u32 field_68;
};
static_assert(sizeof(Object_19) == 0x6C);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_20 {
    u8 unknown_0[0x18];
    Ref<DYN> dyn_18;
    u8 unknown_1C[0x14];
    Ref<GameDynamicsList> gameDynamicsList_30;
    u8 unknown_34[0x1898];
    Ref<Object_22> items_18CC[393];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
    u8 unknown_1FE8[0x94];
    Ref<Object_23> field_207C;
};
static_assert(sizeof(Object_20) == 0x2080);
struct Object_22 {
    u8 unknown_0[0x10];
    u16 field_10;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_22) == 0x14);
struct Object_23 {
    u8 unknown_0[0x9C];
    s32 field_9C;
};
static_assert(sizeof(Object_23) == 0xA0);
struct Object_24 {
    u8 unknown_0[0x8];
    Ref<Object_24> field_8;
    u8 unknown_C[0x1C];
    Ref<Object_26> field_28;
    u8 unknown_2C[0x3C];
    u32 field_68;
};
static_assert(sizeof(Object_24) == 0x6C);
struct Object_25 {
    u8 unknown_0[0x8];
    Ref<Object_25> field_8;
    u8 unknown_C[0x1C];
    Ref<Object_27> field_28;
    u8 unknown_2C[0x3C];
    u32 field_68;
};
static_assert(sizeof(Object_25) == 0x6C);
struct Object_26 {
    u8 unknown_0[0x5E];
    u8 field_5E;
    u8 unknown_5F[0x5E];
    u8 field_BD;
    u8 unknown_BE[0x2];
};
static_assert(sizeof(Object_26) == 0xC0);
struct Object_27 {
    u8 unknown_0[0x5E];
    u8 field_5E;
    u8 unknown_5F[0x5E];
    u8 field_BD;
    u8 unknown_BE[0x2];
};
static_assert(sizeof(Object_27) == 0xC0);
struct Object_28 {
    u8 unknown_0[0x5E];
    u8 field_5E;
    u8 unknown_5F[0x5E];
    u8 field_BD;
    u8 unknown_BE[0x2];
};
static_assert(sizeof(Object_28) == 0xC0);
struct Object_30 {
    u32 table;
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
    Object_30 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct Object_32 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    u8 unknown_0[0x8];
    Ref<Object_33> field_8;
    u8 unknown_C[0x1C];
    Ref<Object_34> field_28;
    u8 unknown_2C[0x3C];
    u32 field_68;
};
static_assert(sizeof(Object_33) == 0x6C);
struct Object_34 {
    u8 unknown_0[0x5E];
    u8 field_5E;
    u8 unknown_5F[0x1];
};
static_assert(sizeof(Object_34) == 0x60);
struct Object_35 {
    u8 unknown_0[0x54];
    Ref<Object_36> field_54;
};
static_assert(sizeof(Object_35) == 0x58);
struct Object_36 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_36) == 0x8);
struct UnitController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitController) == 0x4);
struct DYN {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DYN) == 0x4);
struct GameDynamicsList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameDynamicsList) == 0x4);
#pragma pack(pop)
}
