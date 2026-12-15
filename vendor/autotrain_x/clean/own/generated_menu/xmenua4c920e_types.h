// xmenua4c920e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenua4c920e {
#pragma pack(push, 1)
struct MovieFileBase;
struct MovieDecoder;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_7;
struct VFS;

struct MovieFileBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieFileBase) == 0x4);
struct MovieDecoder {
    u8 unknown_0[0x4];
    s32 movie;
    u8 playing;
    u8 finished;
    u8 unknown_A[0x2];
    float volume;
    float wantedVolume;
    float volumeDelay;
    float clock;
    float frameSeconds;
};
static_assert(sizeof(MovieDecoder) == 0x20);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_5> field_0;
    s32 field_4;
    MovieDecoder field_8;
};
static_assert(sizeof(Object_4) == 0x28);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    Ref<String> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
