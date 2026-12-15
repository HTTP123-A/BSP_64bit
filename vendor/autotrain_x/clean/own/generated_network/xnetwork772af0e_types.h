// xnetwork772af0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork772af0e {
#pragma pack(push, 1)
struct GamePeerRows;
struct VoiceMuteTable;
struct Session;
struct Object_4;
struct Object_6;
struct OnlineStats;
struct SessionMessage;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct CharacterString;
struct Object_12;
struct Object_14;
struct Length_error_std;
struct Object_15;
struct Object_17;
struct SessionTransport;
struct LanHostRecord;
struct Object_19;
struct Object_21;
struct Object_22;
struct Bad_alloc_std;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_29;
struct Object_28;
struct SessionMessageE4;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct NetworkConsoleSend;
struct XenonSystemManager;

struct GamePeerRows {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GamePeerRows) == 0x4);
struct VoiceMuteTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VoiceMuteTable) == 0x4);
struct Session {
    u8 unknown_0[0x4];
    u8 serverTransport;
    u8 unknown_5[0x3];
    GamePeerRows clientStage9c;
    u8 unknown_C[0xE8];
    s32 role;
    u8 unknown_F8[0x90];
    Ref<SessionTransport> transport;
    Ref<SessionTransport> fallbackTransport;
    VoiceMuteTable field_190;
    u8 unknown_194[0xB8];
    Ref<OnlineStats> onlineStats_24C;
    s32 field_250;
};
static_assert(sizeof(Session) == 0x254);
struct Object_4 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x47];
    s32 field_50;
};
static_assert(sizeof(Object_4) == 0x54);
struct Object_6 {
    s32 field_0;
    Ref<Object_39> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct OnlineStats {
    Ref<Object_14> field_0;
    Ref<Object_14> field_4;
    u8 unknown_8[0x14];
    s32 field_1C;
    u8 unknown_20[0x66C];
    Object_6 field_68C;
    u8 unknown_694[0x4];
    s32 field_698;
    s32 field_69C;
    Object_6 field_6A0;
    u8 unknown_6A8[0xA8];
    u8 items_750[4096];
    u8 unknown_1750[0x178];
    s32 field_18C8;
    Ref<Object_31> items_18CC[393];
    Session field_1EF0;
    u8 unknown_2144[0x48];
    u8 field_218C;
    u8 unknown_218D[0x13];
    s32 field_21A0;
};
static_assert(sizeof(OnlineStats) == 0x21A4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 name;
    s32 direction;
    s32 entries;
    s32 field_24;
    u8 unknown_28[0x10];
    s32 field_38;
    s32 field_3C;
};
static_assert(sizeof(SessionMessage) == 0x40);
struct Object_8 {
    u8 unknown_0[0x50];
    s32 field_50;
    u8 unknown_54[0x35];
    u8 field_89;
    u8 unknown_8A[0x2];
};
static_assert(sizeof(Object_8) == 0x8C);
struct Object_9 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_9) == 0x20);
struct Object_10 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_10) == 0x20);
struct Object_11 {
    u8 unknown_0[0x8];
    Ref<Object_17> field_8;
    u8 unknown_C[0xD44];
    Ref<OnlineStats> onlineStats_D50;
    u8 unknown_D54[0x20];
    u32 field_D74;
    u8 unknown_D78[0x40];
    u32 field_DB8;
    u8 unknown_DBC[0x3];
    u8 field_DBF;
};
static_assert(sizeof(Object_11) == 0xDC0);
struct CharacterString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CharacterString) == 0x4);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    CharacterString field_8;
    u8 field_C;
    u8 unknown_D[0xF];
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_12) == 0x24);
struct Object_14 {
    u8 unknown_0[0x8];
    Ref<Object_11> field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Length_error_std {
    s32 field_0;
};
static_assert(sizeof(Length_error_std) == 0x4);
struct Object_15 {
    u8 unknown_0[0x74];
    u8 field_74;
    u8 unknown_75[0x218B];
    Length_error_std field_2200;
    Ref<Object_33> field_2204;
};
static_assert(sizeof(Object_15) == 0x2208);
struct Object_17 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x28];
    u8 field_58;
    u8 unknown_59[0x3];
};
static_assert(sizeof(Object_17) == 0x5C);
struct SessionTransport {
    u8 unknown_0[0x8];
    Length_error_std field_8;
    Ref<Object_37> field_C;
    u8 unknown_10[0x9BC];
    s32 field_9CC;
};
static_assert(sizeof(SessionTransport) == 0x9D0);
struct LanHostRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LanHostRecord) == 0x4);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    LanHostRecord field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    Ref<Object_26> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_26) == 0x18);
struct Object_27 {
    Ref<Object_24> field_0;
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_29 {
    u8 unknown_0[0x4];
    Ref<Object_32> field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_28 {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
    Object_29 field_1C;
};
static_assert(sizeof(Object_28) == 0x24);
struct SessionMessageE4 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    Length_error_std field_1C;
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(SessionMessageE4) == 0x34);
struct Object_31 {
    u8 unknown_0[0xA4];
    s32 field_A4;
};
static_assert(sizeof(Object_31) == 0xA8);
struct Object_32 {
    Ref<Object_32> field_0;
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    s32 field_0;
    Ref<Object_34> field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_34>> field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    u8 unknown_0[0x8];
    Ref<Object_39> field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Object_36 {
    s32 field_0;
    s32 field_4;
    CharacterString field_8;
    u8 field_C;
    u8 unknown_D[0xF];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_36) == 0x24);
struct Object_37 {
    u8 unknown_0[0x4];
    Ref<Object_38> field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct Object_38 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_38>> field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_39 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x28];
    u8 field_58;
    u8 unknown_59[0x3];
};
static_assert(sizeof(Object_39) == 0x5C);
struct NetworkConsoleSend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkConsoleSend) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
