// xrenderb3df40y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb3df40y {
#pragma pack(push, 1)
struct CubeTexture;
struct Object_2;
struct Stream;
struct MemoryStream;
struct D3D9Renderer;
struct Object_6;
struct VolumeTexture;
struct Object_8;
struct Object_9;
struct Object_10;

struct CubeTexture {
    u8 unknown_0[0x8];
    u32 name;
    u8 unknown_C[0x4];
    Ref<Object_6> device;
    s32 levels;
    s32 format;
    u8 unknown_1C[0x8];
    s32 width;
};
static_assert(sizeof(CubeTexture) == 0x28);
struct Object_2 {
    s32 field_0;
    u8 unknown_4[0x14];
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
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
struct D3D9Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Renderer) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct VolumeTexture {
    u8 unknown_0[0x8];
    u32 name;
    u8 unknown_C[0x4];
    Ref<Object_9> device;
    s32 levels;
    s32 format;
    u8 unknown_1C[0x8];
    s32 width;
    s32 height;
    s32 depth;
};
static_assert(sizeof(VolumeTexture) == 0x30);
struct Object_8 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_8) == 0x1C);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
#pragma pack(pop)
}
