// xsound93ff10f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound93ff10f {
#pragma pack(push, 1)
struct SoundSampleParameters;
struct Camera;
struct DebugDraw;
struct SoundSampleOptions;
struct Object_6;
struct Object_7;
struct Matrix44;
struct DiagnosticSink;
struct Object_11;
struct Object_10;
struct SoundOverlay;
struct Object_13;
struct SizedStoragePool;
struct SoundSample;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_21;
struct Object_20;
struct Object_22;
struct FrontEnd;
struct Transform;
struct Object_25;
struct Object_26;
struct StreamedDialogManager;

struct SoundSampleParameters {
    s32 field_0;
};
static_assert(sizeof(SoundSampleParameters) == 0x4);
struct Camera {
    float vtable;
    float references;
    float bounds;
};
static_assert(sizeof(Camera) == 0xC);
struct DebugDraw {
    float field_0;
};
static_assert(sizeof(DebugDraw) == 0x4);
struct SoundSampleOptions {
    s32 field_0;
    float field_4;
    s32 field_8;
    float field_C;
    float field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    SoundSampleParameters field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    String field_4C;
    float field_54;
    Camera field_58;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    String field_78;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    float field_A4;
    float field_A8;
    float field_AC;
    DebugDraw field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
    u32 field_C0;
};
static_assert(sizeof(SoundSampleOptions) == 0xC4);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    Ref<SoundOverlay> soundOverlay_C;
    Ref<Object_10> field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_7 {
    Ref<Object_10> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Matrix44 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix44) == 0x4);
struct DiagnosticSink {
    u8 unknown_0[0x44];
    s32 field_44;
    u8 unknown_48[0x44];
    Ref<Object_10> field_8C;
    s32 field_90;
    u8 unknown_94[0x60];
    float field_F4;
    float field_F8;
    float field_FC;
    u8 unknown_100[0x60];
    s32 field_160;
    s32 field_164;
    s32 field_168;
};
static_assert(sizeof(DiagnosticSink) == 0x16C);
struct Object_11 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_10 {
    u8 items_0[4];
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct SoundOverlay {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x44];
    Ref<SoundSample> soundSample_4C;
};
static_assert(sizeof(SoundOverlay) == 0x50);
struct Object_13 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct SoundSample {
    u8 unknown_0[0x50];
    String name;
};
static_assert(sizeof(SoundSample) == 0x58);
struct Object_16 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x24];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_18) == 0x2C);
struct Object_19 {
    u8 unknown_0[0x24];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_19) == 0x2C);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_22>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_20 {
    u8 unknown_0[0x6C];
    Object_21 field_6C;
};
static_assert(sizeof(Object_20) == 0x78);
struct Object_22 {
    u8 unknown_0[0x32];
    u8 field_32;
    u8 unknown_33[0xFF];
    u8 field_132;
    u8 unknown_133[0x1];
};
static_assert(sizeof(Object_22) == 0x134);
struct FrontEnd {
    u8 unknown_0[0x19FC];
    Ref<Transform> transform_19FC;
    u8 unknown_1A00[0x4D4];
    Ref<Object_26> field_1ED4;
};
static_assert(sizeof(FrontEnd) == 0x1ED8);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
};
static_assert(sizeof(Transform) == 0xF4);
struct Object_25 {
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
static_assert(sizeof(Object_25) == 0x40);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct StreamedDialogManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StreamedDialogManager) == 0x4);
#pragma pack(pop)
}
