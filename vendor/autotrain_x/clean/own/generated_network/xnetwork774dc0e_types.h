// xnetwork774dc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork774dc0e {
#pragma pack(push, 1)
struct SessionMessage;
struct Object_2;
struct Session;
struct Object_4;
struct Object_5;
struct SessionFilter;
struct Object_8;
struct Object_6;
struct Length_error_std;
struct Object_10;
struct Object_11;
struct Object_12;
struct GameEmbeddedState;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct PeerManager;
struct Object_20;
struct Object_22;
struct MNetworkServer;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_30;
struct Object_29;
struct Object_31;
struct AwardTracker;
struct Object_33;
struct MNetworkClient;
struct Multiplayer;
struct PlayerRecord;
struct Object_37;

struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 name;
    s32 direction;
    u32 entries;
};
static_assert(sizeof(SessionMessage) == 0x24);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Session {
    u8 unknown_0[0xF4];
    s32 role;
    u8 unknown_F8[0x90];
    Ref<Object_33> transport;
    Ref<MNetworkClient> fallbackTransport;
    u8 unknown_190[0xE8];
    float field_278;
};
static_assert(sizeof(Session) == 0x27C);
struct Object_4 {
    u8 unknown_0[0x28];
    s32 field_28;
    u8 unknown_2C[0x24];
    Ref<Object_5> field_50;
};
static_assert(sizeof(Object_4) == 0x54);
struct Object_5 {
    u8 unknown_0[0xD50];
    Ref<PlayerRecord> playerRecord_D50;
};
static_assert(sizeof(Object_5) == 0xD54);
struct SessionFilter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionFilter) == 0x4);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_6 {
    u8 unknown_0[0x5D4];
    s32 field_5D4;
    u8 unknown_5D8[0x78];
    SessionFilter field_650;
    u8 unknown_654[0x38];
    Object_8 field_68C;
    u8 unknown_694[0x4];
    s32 field_698;
    s32 field_69C;
    Object_8 field_6A0;
    u8 field_6A8;
    u8 field_6A9;
    u8 unknown_6AA[0x7E];
    s32 field_728;
    s32 field_72C;
};
static_assert(sizeof(Object_6) == 0x730);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Ref<Object_10>> field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct GameEmbeddedState {
    u8 unknown_0[0x18C];
    Ref<Object_16> field_18C;
};
static_assert(sizeof(GameEmbeddedState) == 0x190);
struct Object_14 {
    u8 unknown_0[0x1F];
    u8 field_1F;
    u32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
    u8 field_30;
    u8 field_31;
    u32 field_32;
    u8 unknown_36[0x12];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    u8 field_58;
    u8 field_59;
    u8 unknown_5A[0x2];
};
static_assert(sizeof(Object_14) == 0x5C);
struct Object_15 {
    u8 unknown_0[0x358];
    s32 field_358;
    s32 field_35C;
};
static_assert(sizeof(Object_15) == 0x360);
struct Object_16 {
    u8 unknown_0[0xC8];
    Ref<Object_17> field_C8;
};
static_assert(sizeof(Object_16) == 0xCC);
struct Object_17 {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(Object_17) == 0x24);
struct Object_18 {
    u8 unknown_0[0x4C];
    u8 field_4C;
    u8 unknown_4D[0x3];
};
static_assert(sizeof(Object_18) == 0x50);
struct PeerManager {
    u8 unknown_0[0xF4];
    s32 field_F4;
    u8 unknown_F8[0x90];
    Ref<MNetworkServer> mNetworkServer_188;
    Ref<MNetworkServer> mNetworkServer_18C;
};
static_assert(sizeof(PeerManager) == 0x190);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct MNetworkServer {
    u8 unknown_0[0x18];
    Object_22 field_18;
    Ref<Object_27> field_24;
    Object_22 field_28;
    Ref<Object_23> field_34;
};
static_assert(sizeof(MNetworkServer) == 0x38);
struct Object_23 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_23) == 0x1C);
struct Object_24 {
    Ref<Object_24> field_0;
    Ref<Ref<Object_24>> field_4;
    Ref<Object_25> field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0xD50];
    s32 field_D50;
};
static_assert(sizeof(Object_25) == 0xD54);
struct Object_26 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_26) == 0x10);
struct Object_27 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_27) == 0x1C);
struct Object_28 {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_28) == 0xC);
struct Object_30 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_29 {
    Ref<Object_29> field_0;
    Ref<Object_29> field_4;
    Object_30 field_8;
};
static_assert(sizeof(Object_29) == 0x10);
struct Object_31 {
    s32 field_0;
    s32 field_4;
    Object_11 field_8;
};
static_assert(sizeof(Object_31) == 0x14);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct MNetworkClient {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MNetworkClient) == 0x4);
struct Multiplayer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Multiplayer) == 0x4);
struct PlayerRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlayerRecord) == 0x4);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
#pragma pack(pop)
}
