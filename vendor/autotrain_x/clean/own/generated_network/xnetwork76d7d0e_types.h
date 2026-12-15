// xnetwork76d7d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork76d7d0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_1;
struct Object_5;
struct PlayerRecord;
struct Object_7;
struct Object_8;
struct VoiceMuteTable;
struct Session;
struct Object_11;
struct SessionMessage40;
struct Object_13;
struct Object_14;
struct SessionTransport;
struct Object_16;
struct Object_17;
struct Object_18;
struct SessionInfo;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct GameEmbeddedState;
struct Object_30;
struct Object_31;
struct SessionMessage;
struct Object_33;
struct Object_34;

struct Object_2 {
    u8 unknown_0[0x50];
    Ref<Object_23> field_50;
};
static_assert(sizeof(Object_2) == 0x54);
struct Object_3 {
    u8 unknown_0[0x50];
    Ref<Object_25> field_50;
};
static_assert(sizeof(Object_3) == 0x54);
struct Object_4 {
    u8 unknown_0[0x50];
    Ref<Object_27> field_50;
};
static_assert(sizeof(Object_4) == 0x54);
struct Object_1 {
    u8 unknown_0[0x750];
    u8 items_750[272];
    u8 items_860[1];
    u8 unknown_861[0x7];
    u8 items_868[272];
    u8 items_978[1];
    u8 unknown_979[0x7];
    u8 items_980[272];
    u8 items_A90[1];
    u8 unknown_A91[0x7];
    u8 items_A98[1];
    u8 unknown_A99[0x3];
};
static_assert(sizeof(Object_1) == 0xA9C);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x110];
    u32 field_118;
};
static_assert(sizeof(Object_5) == 0x11C);
struct PlayerRecord {
    u8 unknown_0[0x50];
    s32 field_50;
    u8 unknown_54[0x35];
    u8 field_89;
    u8 unknown_8A[0x2];
};
static_assert(sizeof(PlayerRecord) == 0x8C);
struct Object_7 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_7) == 0x20);
struct Object_8 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_8) == 0x20);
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
    u8 unknown_194[0xB8];
    Ref<Object_16> field_24C;
    u32 field_250;
    u32 field_254;
    Ref<void> field_258;
};
static_assert(sizeof(Session) == 0x25C);
struct Object_11 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_11) == 0x2C);
struct SessionMessage40 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage40) == 0x4);
struct Object_13 {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x7];
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_13) == 0x28);
struct Object_14 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_14) == 0x20);
struct SessionTransport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionTransport) == 0x4);
struct Object_16 {
    Ref<Object_17> items_0[1];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x14];
    s32 field_14;
    u16 field_18;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_17) == 0x1C);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct SessionInfo {
    u8 unknown_0[0x28];
    u8 field_28;
    u8 unknown_29[0x1];
    u8 field_2A;
    u8 unknown_2B[0x1];
};
static_assert(sizeof(SessionInfo) == 0x2C);
struct Object_20 {
    u8 unknown_0[0x50];
    Ref<Object_21> field_50;
};
static_assert(sizeof(Object_20) == 0x54);
struct Object_21 {
    u8 unknown_0[0x8];
    Ref<Object_22> field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0x58];
    u8 field_58;
    u8 unknown_59[0x3];
};
static_assert(sizeof(Object_22) == 0x5C);
struct Object_23 {
    u8 unknown_0[0x8];
    Ref<Object_24> field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x58];
    u8 field_58;
    u8 unknown_59[0x3];
};
static_assert(sizeof(Object_24) == 0x5C);
struct Object_25 {
    u8 unknown_0[0x8];
    Ref<Object_26> field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    u8 unknown_0[0x58];
    u8 field_58;
    u8 unknown_59[0x3];
};
static_assert(sizeof(Object_26) == 0x5C);
struct Object_27 {
    u8 unknown_0[0x8];
    Ref<Object_28> field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct Object_28 {
    u8 unknown_0[0x58];
    u8 field_58;
    u8 unknown_59[0x3];
};
static_assert(sizeof(Object_28) == 0x5C);
struct GameEmbeddedState {
    u8 unknown_0[0x24C];
    Ref<s32> field_24C;
    u32 field_250;
    u32 field_254;
    u8 unknown_258[0x4];
    Ref<s32> field_25C;
    u32 field_260;
    u32 field_264;
};
static_assert(sizeof(GameEmbeddedState) == 0x268);
struct Object_30 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_30) == 0x18);
struct Object_31 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_31) == 0x178);
struct SessionMessage {
    s32 vtable;
    Ref<u8> field_4;
    s32 mode;
    Ref<u8> source;
    s32 kind;
    u8 sender;
    u8 unknown_15[0x3];
};
static_assert(sizeof(SessionMessage) == 0x18);
struct Object_33 {
    Ref<u8> field_0;
    s32 field_4;
    Ref<u8> field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_33) == 0x14);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
#pragma pack(pop)
}
