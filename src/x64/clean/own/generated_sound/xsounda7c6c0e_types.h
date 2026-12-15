// xsounda7c6c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7c6c0e {
#pragma pack(push, 1)
struct SoundSamplePointers;
struct SoundConfiguredType;
struct SoundListener;
struct Object_5;
struct VFS;

struct SoundSamplePointers {
    s32 field_0;
};
static_assert(sizeof(SoundSamplePointers) == 0x4);
struct SoundConfiguredType {
    u8 unknown_0[0x8];
    SoundSamplePointers listener;
};
static_assert(sizeof(SoundConfiguredType) == 0xC);
struct SoundListener {
    s32 nativeVtable00;
    s32 field_4;
    String field_8;
};
static_assert(sizeof(SoundListener) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
