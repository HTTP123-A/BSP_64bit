// xnetwork770940e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork770940e {
#pragma pack(push, 1)
struct VoiceMuteTable;
struct Session;
struct SessionMessage;
struct Object_5;
struct Object_7;
struct Object_8;
struct Object_6;
struct Object_9;
struct Object_10;
struct SessionTransport;
struct Object_12;
struct Object_13;
struct SessionMessage08;
struct SessionMessage18;
struct SessionMessage09;
struct MissionCountdown;
struct HudCounters;

struct VoiceMuteTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VoiceMuteTable) == 0x4);
struct Session {
    u8 unknown_0[0xF4];
    s32 role;
    u8 unknown_F8[0x90];
    Ref<SessionTransport> transport;
    Ref<SessionTransport> fallbackTransport;
    VoiceMuteTable field_190;
};
static_assert(sizeof(Session) == 0x194);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    String name;
    float entries;
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(SessionMessage) == 0x2C);
struct Object_5 {
    u8 unknown_0[0x18];
    String field_18;
    s32 field_20;
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_5) == 0x2C);
struct Object_7 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 unknown_A[0x1E];
    s32 field_28;
    u8 unknown_2C[0x24];
    s32 field_50;
    u8 unknown_54[0x2C];
    s32 field_80;
    s32 field_84;
};
static_assert(sizeof(Object_7) == 0x88);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_6 {
    Ref<Object_13> items_0[466];
    u8 items_748[1];
    u8 unknown_749[0x7];
    u8 items_750[72];
    u8 items_798[1];
    u8 unknown_799[0x2F];
    u8 items_7C8[1];
    u8 unknown_7C9[0x1A1F];
    Ref<MissionCountdown> missionCountdown_21E8;
};
static_assert(sizeof(Object_6) == 0x21EC);
struct Object_9 {
    u8 unknown_0[0xC8];
    Ref<HudCounters> hudCounters_C8;
};
static_assert(sizeof(Object_9) == 0xCC);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct SessionTransport {
    u8 unknown_0[0xC];
    Ref<Ref<Object_12>> field_C;
    s32 field_10;
};
static_assert(sizeof(SessionTransport) == 0x14);
struct Object_12 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x1E];
    s32 field_28;
    u8 unknown_2C[0x24];
    s32 field_50;
};
static_assert(sizeof(Object_13) == 0x54);
struct SessionMessage08 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    String field_18;
    String field_20;
    s32 field_28;
};
static_assert(sizeof(SessionMessage08) == 0x2C);
struct SessionMessage18 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    String field_18;
    s32 field_20;
};
static_assert(sizeof(SessionMessage18) == 0x24);
struct SessionMessage09 {
    s32 slots;
    s32 field_4;
    u8 unknown_8[0x10];
    String empty00f1af25;
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(SessionMessage09) == 0x30);
struct MissionCountdown {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionCountdown) == 0x4);
struct HudCounters {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudCounters) == 0x4);
#pragma pack(pop)
}
