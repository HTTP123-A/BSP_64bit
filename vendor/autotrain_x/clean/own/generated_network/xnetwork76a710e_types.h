// xnetwork76a710e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork76a710e {
#pragma pack(push, 1)
struct GameEmbeddedState;
struct Object_2;
struct Object_3;
struct MovCam;
struct Object_5;
struct MovCamInterpolator;
struct Object_7;
struct Object_8;
struct HudMovieScreen;
struct HudEngineMovieScreen;
struct Session;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct MNetwork;
struct Object_17;
struct Object_18;
struct SessionStartGate;
struct Object_21;
struct SessionMessage05;
struct MNetworkClient;

struct GameEmbeddedState {
    u8 unknown_0[0x12B];
    u8 field_12B;
};
static_assert(sizeof(GameEmbeddedState) == 0x12C);
struct Object_2 {
    u8 unknown_0[0x18C];
    Ref<MNetworkClient> mNetworkClient_18C;
};
static_assert(sizeof(Object_2) == 0x190);
struct Object_3 {
    u8 unknown_0[0x98];
    Ref<MovCam> movCam_98;
    Ref<HudMovieScreen> hudMovieScreen_9C;
    Ref<HudEngineMovieScreen> hudEngineMovieScreen_A0;
};
static_assert(sizeof(Object_3) == 0xA4);
struct MovCam {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovCam) == 0x4);
struct Object_5 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_5) == 0x2C);
struct MovCamInterpolator {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovCamInterpolator) == 0x4);
struct Object_7 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_7) == 0x1C);
struct Object_8 {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_8) == 0x1C);
struct HudMovieScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMovieScreen) == 0x4);
struct HudEngineMovieScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudEngineMovieScreen) == 0x4);
struct Session {
    s32 mode;
    s32 serverTransport;
    u8 unknown_8[0xC];
    u8 overlapped;
    u8 unknown_15[0x173];
    Ref<Object_12> transport;
    Ref<Object_14> fallbackTransport;
};
static_assert(sizeof(Session) == 0x190);
struct Object_12 {
    u8 unknown_0[0xA4];
    Ref<Object_13> field_A4;
};
static_assert(sizeof(Object_12) == 0xA8);
struct Object_13 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_13) == 0x1C);
struct Object_14 {
    u8 unknown_0[0xC8];
    Ref<Object_15> field_C8;
};
static_assert(sizeof(Object_14) == 0xCC);
struct Object_15 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_15) == 0x1C);
struct MNetwork {
    u8 unknown_0[0x18];
    u32 field_18;
    u8 unknown_1C[0x8];
    Ref<Object_18> field_24;
    u32 field_28;
    u8 unknown_2C[0x8];
    Ref<Object_17> field_34;
};
static_assert(sizeof(MNetwork) == 0x38);
struct Object_17 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_17) == 0x1C);
struct Object_18 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_18) == 0x1C);
struct SessionStartGate {
    u8 unknown_0[0x10];
    u16 field_10;
    u8 unknown_12[0x2];
};
static_assert(sizeof(SessionStartGate) == 0x14);
struct Object_21 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct SessionMessage05 {
    s32 slots;
    s32 field_4;
    u8 unknown_8[0x10];
    u8 field_18;
    u8 field_19;
    u32 field_1A;
    u8 unknown_1E[0x1C];
    u8 field_3A;
    u8 field_3B;
    u8 field_3C;
    u8 field_3D;
    u8 unknown_3E[0x2];
    float field_40;
    u8 field_44;
    u8 field_45;
    u8 unknown_46[0x2];
    s32 field_48;
    s32 field_4C;
    Object_21 field_50;
};
static_assert(sizeof(SessionMessage05) == 0x58);
struct MNetworkClient {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MNetworkClient) == 0x4);
#pragma pack(pop)
}
