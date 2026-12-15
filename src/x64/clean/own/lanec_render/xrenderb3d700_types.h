// xrenderb3d700_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb3d700 {
#pragma pack(push, 1)
struct CubeTexture;
struct TextureReloadDiagnostic;
struct MaterialRenderRows;
struct MaterialRenderStates;
struct Object_6;
struct D3D9LogicalVertexStream;
struct LogicalVertex;
struct Object_9;

struct CubeTexture {
    u8 unknown_0[0x10];
    Ref<Object_9> device;
};
static_assert(sizeof(CubeTexture) == 0x14);
struct TextureReloadDiagnostic {
    s32 field_0;
    String field_4;
};
static_assert(sizeof(TextureReloadDiagnostic) == 0xC);
struct MaterialRenderRows {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MaterialRenderRows) == 0x4);
struct MaterialRenderStates {
    u8 unknown_0[0x4];
    s32 field_4;
    MaterialRenderRows field_8;
};
static_assert(sizeof(MaterialRenderStates) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct D3D9LogicalVertexStream {
    u8 unknown_0[0x60];
    s32 field_60;
};
static_assert(sizeof(D3D9LogicalVertexStream) == 0x64);
struct LogicalVertex {
    u8 unknown_0[0x58];
    s32 field_58;
};
static_assert(sizeof(LogicalVertex) == 0x5C);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
#pragma pack(pop)
}
