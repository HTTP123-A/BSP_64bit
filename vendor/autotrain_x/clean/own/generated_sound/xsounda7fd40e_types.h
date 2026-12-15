// xsounda7fd40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7fd40e {
#pragma pack(push, 1)
struct SoundListenerTable;
struct Matrix;
struct SoundListenerOwner;
struct Object_4;
struct Object_6;
struct SoundSystem;

struct SoundListenerTable {
    s32 data;
};
static_assert(sizeof(SoundListenerTable) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct SoundListenerOwner {
    s32 nativeVtableA4;
    s32 referencesA8;
    SoundListenerTable field_8;
    s32 field_C;
    s32 field_10;
    float transformC4;
    float field_18;
    float field_1C;
    Matrix field_20;
    u8 unknown_24[0x3C];
    s32 field_60;
    s32 field_64;
};
static_assert(sizeof(SoundListenerOwner) == 0x68);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_4) == 0x40);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct SoundSystem {
    s32 vtable;
    float field_4;
    float field_8;
    float minFrequency;
    float maxFrequency;
    float speakerLayout;
    float field_18;
    float driverCount;
    float distanceBands;
    float queriedOutput;
    float queriedSpeakerMode;
    float requestedSpeakerMode;
    float field_30;
    float memoryFailures;
    s32 types;
    s32 field_3C;
    s32 field_40;
    u8 unknown_44[0x8];
    float field_4C;
    u8 silent;
    u8 unknown_51[0x7];
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    u8 field_68;
    u8 field_69;
    u8 unknown_6A[0x2];
    float field_6C;
    u8 field_70;
    u8 unknown_71[0x3];
    Object_6 field_74;
    u32 field_80;
    u8 unknown_84[0x8];
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    s32 classes;
    s32 field_9C;
    s32 field_A0;
    SoundListenerOwner listeners;
    s32 environment;
    u8 unknown_110[0x8];
    s32 field_118;
    s32 field_11C;
    s32 field_120;
    s32 field_124;
    s32 field_128;
    s32 field_12C;
    s32 field_130;
    s32 field_134;
    s32 field_138;
    s32 field_13C;
    s32 field_140;
    s32 field_144;
    s32 field_148;
    s32 field_14C;
    s32 field_150;
    s32 field_154;
    s32 field_158;
    s32 field_15C;
    s32 field_160;
    s32 field_164;
    s32 field_168;
    s32 field_16C;
};
static_assert(sizeof(SoundSystem) == 0x170);
#pragma pack(pop)
}
