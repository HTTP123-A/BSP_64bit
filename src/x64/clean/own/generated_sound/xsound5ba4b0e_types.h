// xsound5ba4b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound5ba4b0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct VoiceLine;
struct Unit;
struct Object_5;
struct Object_7;
struct SizedStoragePool;
struct Object_9;
struct VoiceManager;
struct VoiceSlot;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    Ref<Object_2> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 items_4[1];
    s32 items_8[1];
};
static_assert(sizeof(Object_2) == 0xC);
struct VoiceLine {
    s32 record;
    Object_1 speaker;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    float field_20;
    float field_24;
    float field_28;
    Ref<Unit> unit_2C;
};
static_assert(sizeof(VoiceLine) == 0x30);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_9 {
    u8 unknown_0[0xA4];
    Ref<VoiceManager> voiceManager_A4;
};
static_assert(sizeof(Object_9) == 0xA8);
struct VoiceManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VoiceManager) == 0x4);
struct VoiceSlot {
    u8 unknown_0[0x18];
    u32 field_18;
};
static_assert(sizeof(VoiceSlot) == 0x1C);
#pragma pack(pop)
}
