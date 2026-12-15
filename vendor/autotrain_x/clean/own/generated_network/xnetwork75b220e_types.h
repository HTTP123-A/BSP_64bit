// xnetwork75b220e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75b220e {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage;
struct MovieKeyframe;
struct BitCursor;
struct MovieCameraKeyframe;
struct Object_6;

struct Object_2 {
    Ref<MovieKeyframe> movieKeyframe_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    Object_2 name;
    u8 unknown_1C[0x4];
    u8 entries;
    u8 unknown_21[0x3];
};
static_assert(sizeof(SessionMessage) == 0x24);
struct MovieKeyframe {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieKeyframe) == 0x4);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct MovieCameraKeyframe {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieCameraKeyframe) == 0x4);
struct Object_6 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_6) == 0x18F0);
#pragma pack(pop)
}
