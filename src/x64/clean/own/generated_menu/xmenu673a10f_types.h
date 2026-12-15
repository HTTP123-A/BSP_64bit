// xmenu673a10f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu673a10f {
#pragma pack(push, 1)
struct Object_4;
struct StringVectorHolder;
struct SessionMessage;
struct Object_2;
struct AirOps;
struct Session;
struct HudSupportManager;
struct SessionMessageA9;
struct AirOpsSlotRecord;
struct Game;
struct Object_12;
struct Object_13;
struct Object_14;
struct SupportSite;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct IntMapRecord;
struct Object_21;
struct Object_22;
struct UnitInstance;
struct SizedStoragePool;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Shipyard;
struct Object_30;
struct Object_31;
struct MissionScoring;

struct Object_4 {
    s32 field_0;
};
static_assert(sizeof(Object_4) == 0x4);
struct StringVectorHolder {
    Ref<Object_17> field_0;
};
static_assert(sizeof(StringVectorHolder) == 0x4);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_2 {
    u8 items_0[24];
    String field_18;
    Ref<Object_17> field_20;
    u8 unknown_24[0x4];
    Ref<char> field_28;
    s32 field_2C;
    Object_4 field_30;
    Ref<char> field_34;
    StringVectorHolder field_38;
    Ref<Object_19> field_3C;
    Ref<char> field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    u8 unknown_58[0x4];
    Ref<char> field_5C;
    s32 field_60;
    u32 field_64;
    u8 unknown_68[0x4];
    u32 field_6C;
    Ref<Object_14> field_70;
    u8 unknown_74[0x4];
    SessionMessage field_78;
    s32 field_7C;
    u8 unknown_80[0x4];
    u32 field_84;
    s32 field_88;
    s32 field_8C;
    u16 field_90;
    u8 field_92;
    u8 unknown_93[0x1];
    u8 field_94;
    u8 unknown_95[0x3];
    s32 field_98;
    u8 field_9C;
    u8 unknown_9D[0x3];
};
static_assert(sizeof(Object_2) == 0xA0);
struct AirOps {
    u8 unknown_0[0xC];
    Ref<Object_30> field_C;
    u8 unknown_10[0x3C];
    s32 field_4C;
    s32 field_50;
    u8 unknown_54[0x28];
    Ref<Session> session_7C;
};
static_assert(sizeof(AirOps) == 0x80);
struct Session {
    u32 table;
    u8 unknown_4[0x10];
    s32 overlapped;
    u8 unknown_18[0x9];
    u8 field_21;
    u8 unknown_22[0xA];
    u8 field_2C;
    u8 unknown_2D[0xF];
    u8 field_3C;
    u8 unknown_3D[0x137];
    u16 field_174;
    u8 unknown_176[0x5B6];
    AirOps field_72C;
    u8 unknown_7AC[0x9DC];
    AirOps field_1188;
};
static_assert(sizeof(Session) == 0x1208);
struct HudSupportManager {
    u8 unknown_0[0xA];
    u8 field_A;
    u8 unknown_B[0x35];
    u8 items_40[157];
    u8 unknown_DD[0x117];
    s32 field_1F4;
    u8 unknown_1F8[0x24];
    Ref<UnitInstance> unitInstance_21C;
    u8 unknown_220[0x80];
    Session field_2A0;
};
static_assert(sizeof(HudSupportManager) == 0x14A8);
struct SessionMessageA9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessageA9) == 0x4);
struct AirOpsSlotRecord {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x28];
    SessionMessageA9 field_58;
};
static_assert(sizeof(AirOpsSlotRecord) == 0x5C);
struct Game {
    u8 unknown_0[0x18CC];
    Ref<Object_31> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
    u8 unknown_18F0[0x6F4];
    s32 sessionMode;
    u8 unknown_1FE8[0x1B8];
    Ref<MissionScoring> scoring;
};
static_assert(sizeof(Game) == 0x21A4);
struct Object_12 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_14 {
    Ref<Object_14> field_0;
    u8 unknown_4[0x4];
    Ref<SupportSite> supportSite_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct SupportSite {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(SupportSite) == 0x178);
struct Object_16 {
    Ref<Object_17> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x18];
    Ref<char> field_70;
    u8 unknown_74[0xB0];
    s32 field_124;
};
static_assert(sizeof(Object_17) == 0x128);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<char> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x70];
    Ref<char> field_70;
};
static_assert(sizeof(Object_19) == 0x74);
struct IntMapRecord {
    Ref<Object_17> field_0;
};
static_assert(sizeof(IntMapRecord) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
    StringVectorHolder field_4;
    u8 items_8[157];
    u8 unknown_A5[0x3];
};
static_assert(sizeof(Object_21) == 0xA8);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<char> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x8];
    Ref<Shipyard> shipyard_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    Ref<char> field_8;
    u32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
};
static_assert(sizeof(Object_28) == 0x20);
struct Shipyard {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Shipyard) == 0x178);
struct Object_30 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_30) == 0x1C);
struct Object_31 {
    u8 unknown_0[0x28];
    Ref<Object_2> field_28;
};
static_assert(sizeof(Object_31) == 0x2C);
struct MissionScoring {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionScoring) == 0x4);
#pragma pack(pop)
}
