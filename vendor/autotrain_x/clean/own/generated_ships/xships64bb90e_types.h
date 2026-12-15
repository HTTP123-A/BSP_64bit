// xships64bb90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships64bb90e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Unknown;
struct EffectHandle;
struct Object_6;
struct Object_7;
struct Object_8;
struct Observer;
struct Object_10;
struct Object_11;
struct Object_12;
struct GuiWidget;
struct SoundSampleCache;

struct Object_2 {
    Ref<Object_11> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_3) == 0x18);
struct Unknown {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x3];
    Ref<Object_7> field_C;
    Ref<Object_7> field_10;
    Ref<Object_7> field_14;
    Ref<Object_7> field_18;
    Ref<Object_10> field_1C;
    u8 unknown_20[0x4];
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    u8 unknown_34[0xC];
    Ref<Object_12> field_40;
    float field_44;
    u8 unknown_48[0x90];
    Object_2 field_D8;
    u8 unknown_E0[0x18];
    Ref<GuiWidget> guiWidget_F8;
    u8 unknown_FC[0x4];
    s32 field_100;
    u8 field_104;
    u8 field_105;
    u8 field_106;
    u8 field_107;
    u8 unknown_108[0x11];
    u8 field_119;
    u8 unknown_11A[0xA];
    float field_124;
    float field_128;
    float field_12C;
    u8 unknown_130[0x14];
    u8 field_144;
    u8 unknown_145[0x7];
    s32 field_14C;
    s32 field_150;
    u8 unknown_154[0x1];
    u8 field_155;
    u8 field_156;
    u8 field_157;
    float field_158;
    u8 unknown_15C[0x4];
    float field_160;
    u8 unknown_164[0xC];
    Object_3 field_170;
};
static_assert(sizeof(Unknown) == 0x188);
struct EffectHandle {
    Ref<Object_8> field_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct SoundSampleCache {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSampleCache) == 0x4);
#pragma pack(pop)
}
