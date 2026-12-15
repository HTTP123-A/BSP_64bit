// xnetwork76e710e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork76e710e {
#pragma pack(push, 1)
struct Object_1;
struct Session;
struct Object_3;
struct SessionMessage;
struct WideString;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_15;
struct Object_14;
struct Object_16;
struct Game;
struct Object_19;
struct SessionTransport;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct PlayerRecord;
struct Object_27;
struct Object_29;
struct SessionMessage2E;
struct MovCam;
struct HudNarrativeScreen;
struct XenonSystemManager;

struct Object_1 {
    u8 unknown_0[0x1C];
    s32 field_1C;
    u8 unknown_20[0x8];
    s32 field_28;
};
static_assert(sizeof(Object_1) == 0x2C);
struct Session {
    u8 unknown_0[0xF4];
    s32 role;
    u8 unknown_F8[0x8];
    u32 field_100;
    u8 unknown_104[0x23];
    u8 field_127;
    u8 field_128;
    u8 field_129;
    u8 field_12A;
    u8 unknown_12B[0x1];
    u8 field_12C;
    u8 field_12D;
    u8 unknown_12E[0x42];
    s32 field_170;
    s32 field_174;
    u8 unknown_178[0x10];
    Ref<SessionTransport> transport;
    Ref<Object_20> fallbackTransport;
};
static_assert(sizeof(Session) == 0x190);
struct Object_3 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 name;
    float direction;
    float entries;
    float field_24;
    float field_28;
};
static_assert(sizeof(SessionMessage) == 0x2C);
struct WideString {
    u32 length;
    s32 text;
};
static_assert(sizeof(WideString) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u16 field_0;
    u16 field_2;
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u32 field_A;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_14>> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_15 {
    Ref<Object_15> field_0;
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_14 {
    u8 unknown_0[0xC];
    Object_15 field_C;
    u8 unknown_10[0x10];
    u32 field_20;
};
static_assert(sizeof(Object_14) == 0x24);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Game {
    u8 unknown_0[0x68C];
    Object_16 field_68C;
    u8 unknown_694[0xC];
    Object_16 field_6A0;
};
static_assert(sizeof(Game) == 0x6A8);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct SessionTransport {
    u8 unknown_0[0x8];
    Object_19 field_8;
    u8 unknown_14[0x84];
    s32 field_98;
};
static_assert(sizeof(SessionTransport) == 0x9C);
struct Object_20 {
    u8 unknown_0[0x9C];
    s32 field_9C;
};
static_assert(sizeof(Object_20) == 0xA0);
struct Object_21 {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_21) == 0x24);
struct Object_22 {
    Ref<Object_22> field_0;
    u8 unknown_4[0x4];
    Ref<Object_23> field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0x180];
    s32 field_180;
    u8 unknown_184[0x28];
    s32 field_1AC;
};
static_assert(sizeof(Object_23) == 0x1B0);
struct Object_24 {
    Ref<Object_24> field_0;
    u8 unknown_4[0x4];
    Ref<Object_25> field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0xD50];
    Ref<PlayerRecord> playerRecord_D50;
};
static_assert(sizeof(Object_25) == 0xD54);
struct PlayerRecord {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(PlayerRecord) == 0x54);
struct Object_27 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_27) == 0x20);
struct Object_29 {
    u8 unknown_0[0x98];
    Ref<MovCam> movCam_98;
    u8 unknown_9C[0x8];
    Ref<HudNarrativeScreen> hudNarrativeScreen_A4;
};
static_assert(sizeof(Object_29) == 0xA8);
struct SessionMessage2E {
    u8 unknown_0[0x1C];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 field_28;
    u8 unknown_29[0x3];
    s32 field_2C;
};
static_assert(sizeof(SessionMessage2E) == 0x30);
struct MovCam {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovCam) == 0x4);
struct HudNarrativeScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudNarrativeScreen) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
