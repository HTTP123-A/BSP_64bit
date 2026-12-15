// xsound7026f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound7026f0e {
#pragma pack(push, 1)
struct VoiceSlot;
struct Object_2;
struct Object_3;
struct Gun;
struct GunEffectSet;
struct Object_6;
struct Interface;
struct PlayerRecord;
struct Object_8;
struct Object_11;
struct Object_12;
struct VoiceMuteTable;
struct StreamedDialogManager;
struct SoundManager;

struct VoiceSlot {
    s32 words;
    Ref<Object_3> field_4;
    Ref<Object_2> field_8;
};
static_assert(sizeof(VoiceSlot) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Gun {
    u8 unknown_0[0x47C];
    Ref<GunEffectSet> continuousEffect;
};
static_assert(sizeof(Gun) == 0x480);
struct GunEffectSet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GunEffectSet) == 0x4);
struct Object_6 {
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
static_assert(sizeof(Object_6) == 0x40);
struct Interface {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Interface) == 0x4);
struct PlayerRecord {
    u8 unknown_0[0x118];
};
static_assert(sizeof(PlayerRecord) == 0x118);
struct Object_8 {
    u8 unknown_0[0x748];
    PlayerRecord items_748[1];
    u8 unknown_860[0x1068];
    s32 field_18C8;
};
static_assert(sizeof(Object_8) == 0x18CC);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 field_0;
    u8 unknown_1[0x7];
    u32 field_8;
    u8 unknown_C[0x74];
    u8 field_80;
    u8 unknown_81[0x3];
};
static_assert(sizeof(Object_12) == 0x84);
struct VoiceMuteTable {
    u8 muted[64];
    Object_11 xuid;
    u8 unknown_4C[0x34];
    u8 active[1];
    u8 unknown_81[0x3];
};
static_assert(sizeof(VoiceMuteTable) == 0x84);
struct StreamedDialogManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StreamedDialogManager) == 0x4);
struct SoundManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundManager) == 0x4);
#pragma pack(pop)
}
