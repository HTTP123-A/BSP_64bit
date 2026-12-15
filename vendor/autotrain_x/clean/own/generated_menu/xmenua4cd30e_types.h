// xmenua4cd30e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenua4cd30e {
#pragma pack(push, 1)
struct MovieDecoder;
struct MovieTextureBase;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Platform;
struct Object_11;
struct TextEditor;
struct InputManager;
struct TextOwner;
struct TextContext;
struct Object_17;

struct MovieDecoder {
    s32 vtable;
    s32 movie;
    u8 playing;
    u8 finished;
    u8 loops;
    u8 field_B;
    float volume;
    float wantedVolume;
    float volumeDelay;
    float clock;
    float frameSeconds;
    s32 fileName;
    s32 field_24;
};
static_assert(sizeof(MovieDecoder) == 0x28);
struct MovieTextureBase {
    Ref<Object_3> field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    MovieDecoder field_C;
};
static_assert(sizeof(MovieTextureBase) == 0x34);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Platform {
    u8 unknown_0[0x170];
    u8 field_170;
    u8 unknown_171[0x7];
    Ref<Object_11> field_178;
    s32 field_17C;
};
static_assert(sizeof(Platform) == 0x180);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct TextEditor {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x13];
    String field_18;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(TextEditor) == 0x28);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct TextOwner {
    u8 unknown_0[0x18];
    String field_18;
    s32 field_20;
    Ref<TextContext> textContext_24;
};
static_assert(sizeof(TextOwner) == 0x28);
struct TextContext {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextContext) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
#pragma pack(pop)
}
