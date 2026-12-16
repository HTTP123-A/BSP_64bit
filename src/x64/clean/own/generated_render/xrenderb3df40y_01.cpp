// xrenderb3df40y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb3df40y_calls.h"

namespace game::xrenderb3df40y {
namespace {
// B3DF40
void CubeTexture_ReloadFromFile(CubeTexture* self) {
    auto* result = callVirtual<Stream*>(g_109CEEC.get(), 1, {&self->name, 2});
    if (!callVirtual<bool>(result, 6)) {
        callVirtual(result, 1, {1});
        return;
    }
    auto* convertToMemory = exe::Stream_ConvertToMemory(result);
    letGo(result);
    auto* d3D9Renderer = g_F8D394.get();
    callVirtual(d3D9Renderer, 27 /* NotifyTextureNameRemoval */, {exe::LogicalTextureBase_GetNameAddress(self)});
    auto* device = self->device.get();
    auto* p = &self->device;
    if (device) {
        callInterface(device, 2, {});
        (*p).address = 0;
    }
    const s32 device2 = exe::D3D9Renderer_GetDevice(g_F8D394);
    const s32 result2 = callVirtual<s32>(convertToMemory, 12 /* GetSize */);
    exe::function_C2DFE0(device2, exe::MemoryStream_GetData(convertToMemory), result2, p);
    auto* p2 = (*p).get();
    if (p2) {
        struct { Object_2 part; u8 rest[4]; } local_{};
        Object_2& local = local_.part;
        callInterface(p2, 17, {0, &local});
        auto* p3 = (*p).get();
        self->width = local.field_18;
        const s32 result3 = callInterface<s32>(p3, 13, {});
        const s32 value_0 = local.field_0;
        self->levels = result3;
        self->format = value_0;
    }
    letGo(convertToMemory);
}

// B3E080
void VolumeTexture_ReloadFromFile(VolumeTexture* self) {
    auto* result = callVirtual<Stream*>(g_109CEEC.get(), 1, {&self->name, 2});
    if (!callVirtual<bool>(result, 6)) {
        callVirtual(result, 1, {1});
        return;
    }
    auto* convertToMemory = exe::Stream_ConvertToMemory(result);
    letGo(result);
    auto* d3D9Renderer = g_F8D394.get();
    callVirtual(d3D9Renderer, 27 /* NotifyTextureNameRemoval */, {exe::LogicalTextureBase_GetNameAddress(self)});
    auto* device = self->device.get();
    auto* p = &self->device;
    if (device) {
        callInterface(device, 2, {});
        (*p).address = 0;
    }
    const s32 device2 = exe::D3D9Renderer_GetDevice(g_F8D394);
    const s32 result2 = callVirtual<s32>(convertToMemory, 12 /* GetSize */);
    exe::function_C2DFDA(device2, exe::MemoryStream_GetData(convertToMemory), result2, p);
    auto* p2 = (*p).get();
    if (p2) {
        Object_8 local{};
        callInterface(p2, 17, {0, &local});
        const s32 value_10 = local.field_10;
        const s32 value_18 = local.field_18;
        auto* p3 = (*p).get();
        self->height = local.field_14;
        self->width = value_10;
        self->depth = value_18;
        self->levels = callInterface<s32>(p3, 13, {});
        self->format = local.field_0;
    }
    letGo(convertToMemory);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::CubeTexture_ReloadFromFile), "auto_render", "CubeTexture_ReloadFromFile", GAME_MEMBER(CubeTexture_ReloadFromFile)},
    {EXE_ROW(fn::render::VolumeTexture_ReloadFromFile), "auto_render", "VolumeTexture_ReloadFromFile", GAME_MEMBER(VolumeTexture_ReloadFromFile)},
};
const bool installed = install(rows);
}  // namespace
}
