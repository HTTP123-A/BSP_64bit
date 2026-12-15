// xmenuad4500e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuad4500e {
#pragma pack(push, 1)
struct Font;
struct Object_2;
struct FontRegistry;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct FontDescriptor;
struct Object_10;
struct SizedStoragePool;
struct TextBuffer;
struct Object_13;
struct Object_14;
struct SystemParameters;
struct Object_16;
struct Object_17;
struct Matrix;
struct Camera;
struct D3D9Surface;
struct Object_20;
struct Object_22;
struct Viewport;
struct Object_24;
struct Object_25;
struct RenderCommandQueue;

struct Font {
    u8 unknown_0[0x4];
    s32 glyphMapHead;
};
static_assert(sizeof(Font) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct FontRegistry {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 head;
    u8 unknown_C[0x14];
    u32 field_20;
    u8 unknown_24[0x4];
    u32 field_28;
    u8 unknown_2C[0x4];
    u32 field_30;
    u8 unknown_34[0x4];
    String field_38;
    String field_40;
    u8 unknown_48[0x1C];
    Ref<Object_7> field_64;
    Ref<Object_8> field_68;
};
static_assert(sizeof(FontRegistry) == 0x6C);
struct Object_5 {
    Ref<FontRegistry> fontRegistry_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_6) == 0x18);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct FontDescriptor {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
    String field_C;
    u16 field_14;
    u8 unknown_16[0x2];
    float field_18;
    float field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    u8 field_48;
    u8 unknown_49[0x3];
};
static_assert(sizeof(FontDescriptor) == 0x4C);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_10) == 0x18);
struct SizedStoragePool {
    u8 config;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(SizedStoragePool) == 0x8);
struct TextBuffer {
    u8 unknown_0[0x4];
    s32 position;
    s32 size;
    u8 unknown_C[0x8];
    Ref<u8> text;
    s32 field_18;
};
static_assert(sizeof(TextBuffer) == 0x1C);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_13) == 0x1C);
struct Object_14 {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0xF8C2C3];
    u8 field_F8C2C8;
    u8 unknown_F8C2C9[0x3];
};
static_assert(sizeof(Object_14) == 0xF8C2CC);
struct SystemParameters {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SystemParameters) == 0x4);
struct Object_16 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct Camera {
    u8 unknown_0[0xA4];
    Ref<RenderCommandQueue> root;
};
static_assert(sizeof(Camera) == 0xA8);
struct D3D9Surface {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Surface) == 0x4);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<String> field_C;
    D3D9Surface field_10;
};
static_assert(sizeof(Object_20) == 0x14);
struct Object_22 {
    s32 field_0;
    Ref<String> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Viewport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Viewport) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct RenderCommandQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderCommandQueue) == 0x4);
#pragma pack(pop)
}
