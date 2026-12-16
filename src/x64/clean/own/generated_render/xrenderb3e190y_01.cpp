// xrenderb3e190y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb3e190y_calls.h"

namespace game::xrenderb3e190y {
namespace {
// B3E190
s32 D3D9Texture_CreateFromRetainedMemory(D3D9Texture* self) {
    const s32 device = exe::D3D9Renderer_GetDevice(g_F8D394);
    const s32 value = self->format != 20 ? 0 : 21;
    void* p = &self->device;
    const s32 height = self->height;
    const s32 levelsWanted = self->levelsWanted;
    const s32 width = self->width;
    const s32 result = callVirtual<s32>(self->memoryStream_4C.get(), 12 /* GetSize */);
    return exe::function_C2DFE6(device, exe::MemoryStream_GetData(self->memoryStream_4C), result, width, height, levelsWanted, 0, value, 1, 0x70004, -1, 0, 0, 0, p);
}

// B3E1F0
s32 CubeTexture_RecreateFromRetainedMemory(CubeTexture* self) {
    const s32 device = exe::D3D9Renderer_GetDevice(g_F8D394);
    const s32 result = callVirtual<s32>(self->file.get(), 12 /* GetSize */);
    return exe::function_C2DFE0(device, exe::MemoryStream_GetData(self->file), result, &self->device);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::D3D9Texture_CreateFromRetainedMemory), "auto_render", "D3D9Texture_CreateFromRetainedMemory", GAME_MEMBER(D3D9Texture_CreateFromRetainedMemory)},
    {EXE_ROW(fn::render::CubeTexture_RecreateFromRetainedMemory), "auto_render", "CubeTexture_RecreateFromRetainedMemory", GAME_MEMBER(CubeTexture_RecreateFromRetainedMemory)},
};
const bool installed = install(rows);
}  // namespace
}
