// xsave8d64a0y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave8d64a0y {
#pragma pack(push, 1)
struct Settings;
struct Object_2;
struct Object_3;
struct TaggedValue;
struct Object_5;
struct InputSettings;
struct Object_7;
struct GameSettings;
struct MemoryStream;
struct SceneTokenizer;
struct Object_12;
struct Object_10;
struct Object_13;
struct MemoryBacking;
struct Object_15;
struct CString;
struct Object_17;
struct D3D9Renderer;
struct SizedStoragePool;

struct Settings {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 hasSubtitles;
    u8 unknown_A[0x2];
    s32 hints;
    u8 field_10;
    u8 unknown_11[0xF];
    s32 masterVolume;
    u8 unknown_24[0x4];
    s32 musicVolume;
    s32 effectsVolume;
    s32 speechVolume;
    u8 unknown_34[0xC];
    u8 hasNoRumble;
    u8 swapsSticks;
    u8 invertsCamera;
    u8 invertsPlane;
    u8 swapsMapSticks;
    u8 unknown_45[0x5];
    u8 showsTargetIndicator;
    u8 unknown_4B[0x19];
    s32 gamma;
    u8 unknown_68[0x14];
    u8 hasWaterDrops;
    u8 unknown_7D[0x3];
    s32 markerAlpha;
    u8 unknown_84[0x9];
    u8 hasMotionBlur;
    u8 unknown_8E[0x2];
    s32 oldFilmEffect;
    u8 unknown_94[0x1];
    u8 hasReportedHardware;
    u8 unknown_96[0x2];
    s32 downloadedContent;
    s32 field_9C;
    u8 unknown_A0[0x10];
    u8 isXboxCompatible;
    u8 showsSafeArea;
    u8 hasCockpit;
    u8 unknown_B3[0x5];
    s32 field_B8;
};
static_assert(sizeof(Settings) == 0xBC);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct TaggedValue {
    s32 tag;
    s32 value;
};
static_assert(sizeof(TaggedValue) == 0x8);
struct Object_5 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_5) == 0x8);
struct InputSettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputSettings) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct GameSettings {
    u8 unknown_0[0x14];
    Ref<Settings> antialias;
    Ref<MemoryStream> antialiasIndex;
    u8 textureDetail;
    u8 field_1D;
    u8 field_1E;
    u8 unknown_1F[0x35];
    Ref<Settings> settings_54;
    Ref<Settings> settings_58;
    s32 field_5C;
    u8 field_60;
    u8 unknown_61[0x7];
    Ref<Settings> settings_68;
    u8 field_6C;
    u8 unknown_6D[0x7];
    u8 field_74;
    u8 unknown_75[0x3];
    s32 field_78;
    u8 unknown_7C[0x8];
    u8 field_84;
    u8 field_85;
    u8 field_86;
    u8 unknown_87[0x1];
    Ref<Settings> settings_88;
    u8 field_8C;
    u8 unknown_8D[0x3];
    s32 field_90;
    u8 field_94;
    u8 unknown_95[0x3];
};
static_assert(sizeof(GameSettings) == 0x98);
struct MemoryStream {
    u8 unknown_0[0x4];
    u32 retainedMemory;
    s32 imports;
    s32 field_C;
};
static_assert(sizeof(MemoryStream) == 0x10);
struct SceneTokenizer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneTokenizer) == 0x4);
struct Object_12 {
    u8 field_0;
};
static_assert(sizeof(Object_12) == 0x1);
struct Object_10 {
    u8 unknown_0[0x3];
    u32 field_3;
    u8 unknown_7[0x1];
    s32 field_8;
    Ref<Settings> field_C;
    Ref<Settings> settings_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    SceneTokenizer field_2C;
    u8 field_30;
    Object_12 field_31;
    Object_12 field_32;
    u8 unknown_33[0x803];
    u8 field_836;
    u8 unknown_837[0x1];
};
static_assert(sizeof(Object_10) == 0x838);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct MemoryBacking {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MemoryBacking) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct Object_17 {
    u8 unknown_0[0x28];
    u32 field_28;
};
static_assert(sizeof(Object_17) == 0x2C);
struct D3D9Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Renderer) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
