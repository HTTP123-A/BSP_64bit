// xrenderb3e190y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb3e190y {
#pragma pack(push, 1)
struct D3D9Texture;
struct CubeTexture;
struct MemoryStream;
struct D3D9Renderer;

struct D3D9Texture {
    u8 unknown_0[0x10];
    u32 device;
    u8 unknown_14[0x4];
    s32 format;
    u8 unknown_1C[0xC];
    s32 width;
    s32 height;
    u8 unknown_30[0xC];
    s32 levelsWanted;
    u8 unknown_40[0xC];
    Ref<MemoryStream> memoryStream_4C;
};
static_assert(sizeof(D3D9Texture) == 0x50);
struct CubeTexture {
    u8 unknown_0[0x10];
    u32 device;
    u8 unknown_14[0x18];
    Ref<MemoryStream> file;
};
static_assert(sizeof(CubeTexture) == 0x30);
struct MemoryStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MemoryStream) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Renderer) == 0x4);
#pragma pack(pop)
}
