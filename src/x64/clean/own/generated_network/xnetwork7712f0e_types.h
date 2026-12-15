// xnetwork7712f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork7712f0e {
#pragma pack(push, 1)
struct Session;
struct SessionMessage;
struct SessionTransport;
struct Object_5;
struct Object_6;
struct Object_4;
struct SessionStartGate;
struct Object_8;
struct SessionMessage17;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct VoiceMuteTable;
struct MMultiPlayer;
struct SessionMessage40;
struct Object_19;
struct Object_21;
struct XenonSystemManager;
struct SessionMessage09;
struct SessionMessage08;
struct Object_25;
struct SessionMessage28;
struct MultiGameLobby;
struct Object_29;
struct MenuManager;
struct Object_31;
struct Object_32;
struct Object_33;
struct InGameInterface;
struct TacticalLibraryScreen;
struct Object_36;

struct Session {
    u8 unknown_0[0xF4];
    s32 role;
    u8 unknown_F8[0x90];
    Ref<SessionTransport> transport;
    Ref<SessionTransport> fallbackTransport;
    u8 unknown_190[0xB8];
    s32 field_248;
};
static_assert(sizeof(Session) == 0x24C);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    Ref<MultiGameLobby> name;
    s32 direction;
    s32 entries;
    s32 field_24;
    u8 unknown_28[0x10];
    Ref<MultiGameLobby> multiGameLobby_38;
    s32 field_3C;
};
static_assert(sizeof(SessionMessage) == 0x40);
struct SessionTransport {
    u8 unknown_0[0x9C];
    s32 field_9C;
};
static_assert(sizeof(SessionTransport) == 0xA0);
struct Object_5 {
    Ref<Object_11> field_0;
    Ref<Object_12> field_4;
    Ref<Object_13> field_8;
    u8 unknown_C[0x4];
    u32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_6 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x16];
    s32 field_20;
    u8 unknown_24[0x34];
    u32 field_58;
};
static_assert(sizeof(Object_6) == 0x5C);
struct Object_4 {
    u8 unknown_0[0x5F0];
    s32 field_5F0;
    Ref<Object_25> field_5F4;
    u8 unknown_5F8[0x4];
    s32 field_5FC;
    u8 unknown_600[0xC];
    s32 field_60C;
    u8 unknown_610[0x138];
    u8 items_748[4096];
    u8 unknown_1748[0x180];
    Ref<MultiGameLobby> multiGameLobby_18C8;
    Ref<SessionStartGate> items_18CC[1];
    Object_5 field_18D0;
    u8 unknown_18E4[0x8];
    s32 field_18EC;
    u8 unknown_18F0[0x4C];
    u8 field_193C;
    u8 unknown_193D[0x723];
    s32 field_2060;
    s32 field_2064;
};
static_assert(sizeof(Object_4) == 0x2068);
struct SessionStartGate {
    u8 unknown_0[0x10];
    u16 field_10;
    u8 unknown_12[0x2];
};
static_assert(sizeof(SessionStartGate) == 0x14);
struct Object_8 {
    u8 unknown_0[0x40];
    Ref<InGameInterface> inGameInterface_40;
};
static_assert(sizeof(Object_8) == 0x44);
struct SessionMessage17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage17) == 0x4);
struct Object_10 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x6];
    u16 field_10;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_11 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x6];
    u16 field_10;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_12 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x6];
    u16 field_10;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_12) == 0x14);
struct Object_13 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x6];
    u16 field_10;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_14 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0xA];
    float field_10;
};
static_assert(sizeof(Object_14) == 0x14);
struct Object_15 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_16 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_16) == 0x10);
struct VoiceMuteTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VoiceMuteTable) == 0x4);
struct MMultiPlayer {
    u8 unknown_0[0xF4];
    s32 field_F4;
    u8 unknown_F8[0x98];
    VoiceMuteTable field_190;
};
static_assert(sizeof(MMultiPlayer) == 0x194);
struct SessionMessage40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage40) == 0x4);
struct Object_19 {
    s32 field_0;
    SessionMessage40 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_21) == 0xC);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct SessionMessage09 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage09) == 0x4);
struct SessionMessage08 {
    u8 unknown_0[0x2C];
    SessionMessage09 field_2C;
};
static_assert(sizeof(SessionMessage08) == 0x30);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct SessionMessage28 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    Ref<MultiGameLobby> multiGameLobby_18;
    s32 field_1C;
    SessionMessage field_20;
};
static_assert(sizeof(SessionMessage28) == 0x60);
struct MultiGameLobby {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiGameLobby) == 0x4);
struct Object_29 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 unknown_A[0x6];
    u16 field_10;
    u8 unknown_12[0x7];
    u8 field_19;
    u8 unknown_1A[0x2];
    Ref<MultiGameLobby> multiGameLobby_1C;
    u8 unknown_20[0x30];
    s32 field_50;
    u8 unknown_54[0x4];
    u32 field_58;
};
static_assert(sizeof(Object_29) == 0x5C);
struct MenuManager {
    u8 unknown_0[0x48];
    Ref<MultiGameLobby> multiGameLobby_48;
};
static_assert(sizeof(MenuManager) == 0x4C);
struct Object_31 {
    u8 unknown_0[0x70];
    Ref<TacticalLibraryScreen> tacticalLibraryScreen_70;
};
static_assert(sizeof(Object_31) == 0x74);
struct Object_32 {
    u8 unknown_0[0x14];
    Ref<Object_33> field_14;
};
static_assert(sizeof(Object_32) == 0x18);
struct Object_33 {
    u8 unknown_0[0x10];
    u16 field_10;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_33) == 0x14);
struct InGameInterface {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameInterface) == 0x4);
struct TacticalLibraryScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TacticalLibraryScreen) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
#pragma pack(pop)
}
