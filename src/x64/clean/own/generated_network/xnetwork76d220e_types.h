// xnetwork76d220e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork76d220e {
#pragma pack(push, 1)
struct ScoreSyncMessage;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Session;
struct SessionMessage;
struct Object_8;
struct SessionMessage2D;
struct Object_10;
struct MovCam;
struct Object_12;
struct Object_13;
struct Object_14;
struct MovieCameraKeyframe;
struct SessionTransport;
struct HudMovieScreen;

struct ScoreSyncMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScoreSyncMessage) == 0x4);
struct Object_2 {
    u8 unknown_0[0x74];
    u8 field_74;
    u8 unknown_75[0x3];
};
static_assert(sizeof(Object_2) == 0x78);
struct Object_3 {
    u8 unknown_0[0x8];
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0xD50];
    Ref<Object_5> field_D50;
};
static_assert(sizeof(Object_4) == 0xD54);
struct Object_5 {
    u8 unknown_0[0x1A];
    u8 field_1A;
    u8 unknown_1B[0x1];
};
static_assert(sizeof(Object_5) == 0x1C);
struct Session {
    u8 unknown_0[0xF4];
    s32 role;
    u8 unknown_F8[0x90];
    Ref<SessionTransport> transport;
    u8 unknown_18C[0xF4];
    s32 field_280;
    s32 field_284;
};
static_assert(sizeof(Session) == 0x288);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    float name;
    float direction;
    float entries;
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
    float position;
};
static_assert(sizeof(SessionMessage) == 0x30);
struct Object_8 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_8) == 0x178);
struct SessionMessage2D {
    u8 unknown_0[0x1A];
    u8 field_1A;
    u8 field_1B;
};
static_assert(sizeof(SessionMessage2D) == 0x1C);
struct Object_10 {
    u8 unknown_0[0x98];
    Ref<MovCam> movCam_98;
    Ref<HudMovieScreen> hudMovieScreen_9C;
};
static_assert(sizeof(Object_10) == 0xA0);
struct MovCam {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovCam) == 0x4);
struct Object_12 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_12) == 0x178);
struct Object_13 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_13) == 0x178);
struct Object_14 {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x8];
    s32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_14) == 0x20);
struct MovieCameraKeyframe {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieCameraKeyframe) == 0x4);
struct SessionTransport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionTransport) == 0x4);
struct HudMovieScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMovieScreen) == 0x4);
#pragma pack(pop)
}
