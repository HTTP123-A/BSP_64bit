// xsoundacdb70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsoundacdb70e {
#pragma pack(push, 1)
struct Object_1;
struct GuiSoundRefPtr;
struct GuiSound;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct CriticalSection;
struct SingletonLifetime;
struct Object_11;
struct SoundManager;
struct SoundSampleCache;

struct Object_1 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct GuiSoundRefPtr {
    Ref<Object_7> field_0;
};
static_assert(sizeof(GuiSoundRefPtr) == 0x4);
struct GuiSound {
    s32 field_0;
    u8 unknown_4[0xE8];
    GuiSoundRefPtr field_EC;
    Ref<Object_6> field_F0;
    s32 field_F4;
    String field_F8;
    String field_100;
};
static_assert(sizeof(GuiSound) == 0x108);
struct Object_5 {
    u8 unknown_0[0xEC];
    u32 field_EC;
    u32 field_F0;
    s32 field_F4;
};
static_assert(sizeof(Object_5) == 0xF8);
struct Object_6 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct SingletonLifetime {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    CriticalSection field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct SoundManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundManager) == 0x4);
struct SoundSampleCache {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSampleCache) == 0x4);
#pragma pack(pop)
}
