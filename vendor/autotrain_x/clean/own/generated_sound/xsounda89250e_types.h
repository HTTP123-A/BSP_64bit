// xsounda89250e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda89250e {
#pragma pack(push, 1)
struct SoundEvent;
struct Object_2;
struct CriticalSection;
struct SoundEventQueryLock;
struct Object_5;
struct SoundEventParameters;
struct Object_7;

struct SoundEvent {
    u8 unknown_0[0x14];
    u8 changed;
    u8 stopped;
    u8 unknown_16[0x2];
    s32 updates;
    u8 paused;
    u8 unknown_1D[0x3];
    float pitch;
    u8 unknown_24[0x14];
    u8 held;
    u8 unknown_39[0x3];
    float holdTime;
    u8 unknown_40[0x4];
    Ref<Object_5> soundClass;
    u8 unknown_48[0xC];
    s32 handle;
};
static_assert(sizeof(SoundEvent) == 0x58);
struct Object_2 {
    s32 field_0;
    float field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct CriticalSection {
    s32 field_0;
};
static_assert(sizeof(CriticalSection) == 0x4);
struct SoundEventQueryLock {
    s32 nativeVtable00;
    CriticalSection field_4;
};
static_assert(sizeof(SoundEventQueryLock) == 0x8);
struct Object_5 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_5) == 0x10);
struct SoundEventParameters {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundEventParameters) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
#pragma pack(pop)
}
