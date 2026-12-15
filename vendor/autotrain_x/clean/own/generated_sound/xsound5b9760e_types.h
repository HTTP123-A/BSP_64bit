// xsound5b9760e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound5b9760e {
#pragma pack(push, 1)
struct VoiceManager;
struct Object_3;
struct EffectSoundSamples;
struct Object_5;
struct CharacterString;
struct Logic_error_std;

struct VoiceManager {
    u8 unknown_0[0xD4];
    float field_D4;
    float field_D8;
    float field_DC;
    String field_E0;
};
static_assert(sizeof(VoiceManager) == 0xE8);
struct Object_3 {
    u8 unknown_0[0x6C];
    float field_6C;
};
static_assert(sizeof(Object_3) == 0x70);
struct EffectSoundSamples {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(EffectSoundSamples) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
#pragma pack(pop)
}
