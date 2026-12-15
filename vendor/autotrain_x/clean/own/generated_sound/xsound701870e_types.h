// xsound701870e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound701870e {
#pragma pack(push, 1)
struct Object_2;
struct AlternateVoice;
struct VoiceSlot;
struct Object_4;
struct Object_5;
struct StreamedDialogManager;

struct Object_2 {
    Ref<StreamedDialogManager> streamedDialogManager_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct AlternateVoice {
    u8 unknown_0[0x8];
    Object_2 field_8;
};
static_assert(sizeof(AlternateVoice) == 0x10);
struct VoiceSlot {
    s32 words;
    Ref<Object_5> field_4;
    Ref<Object_4> field_8;
    u32 field_C;
};
static_assert(sizeof(VoiceSlot) == 0x10);
struct Object_4 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0xF];
    float field_24;
};
static_assert(sizeof(Object_4) == 0x28);
struct Object_5 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0xF];
    float field_24;
};
static_assert(sizeof(Object_5) == 0x28);
struct StreamedDialogManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StreamedDialogManager) == 0x4);
#pragma pack(pop)
}
