// xrenderb3e230y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb3e230y {
#pragma pack(push, 1)
struct VolumeTexture;
struct Object_3;
struct D3D9Texture;
struct Object_4;
struct TextureReloadDiagnostic;
struct Object_7;
struct Stream;
struct MemoryStream;
struct Object_10;
struct D3D9Renderer;
struct Object_12;

struct VolumeTexture {
    u8 unknown_0[0x10];
    u32 device;
    u8 unknown_14[0x1C];
    Ref<MemoryStream> file;
};
static_assert(sizeof(VolumeTexture) == 0x34);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct D3D9Texture {
    u8 unknown_0[0x8];
    Object_3 name;
    Ref<Object_10> device;
    s32 levels;
    s32 format;
    u8 unknown_1C[0x8];
    s32 bytes;
    s32 width;
    s32 height;
    s32 unused;
    s32 fileWidth;
    Ref<Object_10> fileHeight;
};
static_assert(sizeof(D3D9Texture) == 0x3C);
struct Object_4 {
    Ref<Object_10> field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct TextureReloadDiagnostic {
    u8 unknown_0[0x4];
    String field_4;
    s32 field_C;
    Ref<Object_10> field_10;
    u8 unknown_14[0x4];
    s32 field_18;
};
static_assert(sizeof(TextureReloadDiagnostic) == 0x1C);
struct Object_7 {
    s32 field_0;
    u8 unknown_4[0x14];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_7) == 0x20);
struct Stream {
    u8 unknown_0[0x4];
    s32 actual;
};
static_assert(sizeof(Stream) == 0x8);
struct MemoryStream {
    u8 unknown_0[0x4];
    s32 retainedMemory;
};
static_assert(sizeof(MemoryStream) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct D3D9Renderer {
    s32 field_0;
    u8 unknown_4[0x1D80];
    u32 field_1D84;
};
static_assert(sizeof(D3D9Renderer) == 0x1D88);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
#pragma pack(pop)
}
