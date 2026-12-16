// xrenderb3e230y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb3e230y_calls.h"

namespace game::xrenderb3e230y {
namespace {
// B3E230
s32 VolumeTexture_RecreateFromRetainedMemory(VolumeTexture* self) {
    const s32 device = exe::D3D9Renderer_GetDevice(g_F8D394);
    const s32 result = callVirtual<s32>(self->file.get(), 12 /* GetSize */);
    return exe::function_C2DFDA(device, exe::MemoryStream_GetData(self->file), result, &self->device);
}

// B3FA90
// to polish: block left with break
void D3D9Texture_ReloadFromCurrentVfs(D3D9Texture* self) {
    auto* object = &self->name;
    Object_4 local{};
    local.field_4.address = addressOf(object);
    auto* result = callVirtual<Stream*>(g_109CEEC.get(), 1, {object, 2});
    if (!callVirtual<bool>(result, 6)) {
        callVirtual(result, 1, {1});
        return;
    }
    auto* convertToMemory = exe::Stream_ConvertToMemory(result);
    letGo(result);
    struct { TextureReloadDiagnostic part; u8 rest[12]; } textureReloadDiagnostic_{};
    TextureReloadDiagnostic& textureReloadDiagnostic = textureReloadDiagnostic_.part;
    s32 value_C{};
    Ref<Object_10>* p{};
    bool leave{};
    Object_10* object2{};
    s32 value{};
    Object_10* device{};
    s32 value_18{};
    do {
        auto* d3D9Renderer = g_F8D394.get();
        s32* p2 = pointer<s32>(d3D9Renderer->field_0 + 108);
        const s32 nameAddress = exe::LogicalTextureBase_GetNameAddress(self);
        call(u32(*p2), d3D9Renderer, {nameAddress});
        exe::Renderer_UnregisterTexture(g_F8D394, p2, self);
        exe::bsp_resource_support_get_singleton(0);
        const s32 result2 = callVirtual<s32>(convertToMemory, 12 /* GetSize */);
        exe::function_C2DFEC(exe::MemoryStream_GetData(convertToMemory), result2, &textureReloadDiagnostic.field_C);
        value_18 = textureReloadDiagnostic.field_18;
        value_C = textureReloadDiagnostic.field_C;
        local.field_0.address = textureReloadDiagnostic.field_10.address;
        leave = false;
        if (u32(value_18) > 1u && g_F8D394->field_1D84 != 0u) {
            auto* child_4 = local.field_4.get();
            const s32 value_4 = child_4->field_4;
            if (value_4 != 0) {
                const s32 strstr = exe::strstr(value_4, kText_detail_dds);
                if (strstr != 0 && strstr - child_4->field_4 != -1) break;
            }
            const s32 value_42 = child_4->field_4;
            if (value_42 != 0) {
                const s32 strstr2 = exe::strstr(value_42, kText_noseart);
                if (strstr2 != 0 && strstr2 - child_4->field_4 != -1) break;
            }
            const s32 value_43 = child_4->field_4;
            if (value_43 != 0) {
                const s32 strstr3 = exe::strstr(value_43, kText_interface_textures_gui_units);
                if (strstr3 != 0 && strstr3 - child_4->field_4 != -1) break;
            }
            const u32 value_1D84 = g_F8D394->field_1D84;
            value = u32(textureReloadDiagnostic.field_C) >> s32(value_1D84 & 0x1Fu);
            if (value <= 1) value = 1;
            object2 = pointer<Object_10>(textureReloadDiagnostic.field_10.address >> s32(value_1D84 & 0x1Fu));
            if (s32(addressOf(object2)) <= 1) object2 = pointer<Object_10>(0x1);
            value_18 -= s32(value_1D84);
            local.field_0.address = addressOf(object2);
            if (value_18 > 1) {
                value_C = value;
                device = self->device.get();
                p = &self->device;
                if (!device) {
                    leave = true;
                    break;
                }
            }
            else {
                value_18 = 1;
                value_C = value;
                device = self->device.get();
                p = &self->device;
                if (!device) {
                    leave = true;
                    break;
                }
            }
            callInterface(device, 2, {});
            (*p).address = 0;
            leave = true;
        }
    } while (false);
    while (!leave) {
        object2 = pointer<Object_10>(0xFFFFFFFF);
        value = -1;
        device = self->device.get();
        p = &self->device;
        if (!device) break;
        callInterface(device, 2, {});
        (*p).address = 0;
        leave = true;
    }
    const s32 device2 = exe::D3D9Renderer_GetDevice(g_F8D394);
    const s32 result3 = callVirtual<s32>(convertToMemory, 12 /* GetSize */);
    exe::function_C2DFE6(device2, exe::MemoryStream_GetData(convertToMemory), result3, value, object2, value_18, 0, 0, 1, 0x70004, -1, 0, 0, 0, p);
    if (*p) {
        self->bytes = callVirtual<s32>(convertToMemory, 12 /* GetSize */);
        self->levels = callInterface<s32>((*p).get(), 13, {});
        Object_7 local2{};
        callInterface((*p).get(), 17, {0, &local2});
        const s32 value_1C = local2.field_1C;
        const s32 value_0 = local2.field_0;
        self->width = local2.field_18;
        self->height = value_1C;
        auto* child_0 = local.field_0.get();
        self->format = value_0;
        self->fileWidth = value_C;
        self->fileHeight.address = addressOf(child_0);
        self->unused = 0;
    }
    letGo(convertToMemory);
    local.field_0.address = (*p).address;
    exe::TextureReloadDiagnostic_Construct(&textureReloadDiagnostic, &local, local.field_4);
    exe::bsp_resource_support_get_singleton(0);
    textureReloadDiagnostic.field_4.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::VolumeTexture_RecreateFromRetainedMemory), "auto_render", "VolumeTexture_RecreateFromRetainedMemory", GAME_MEMBER(VolumeTexture_RecreateFromRetainedMemory)},
    {EXE_ROW(fn::render::D3D9Texture_ReloadFromCurrentVfs), "auto_render", "D3D9Texture_ReloadFromCurrentVfs", GAME_MEMBER(D3D9Texture_ReloadFromCurrentVfs)},
};
const bool installed = install(rows);
}  // namespace
}
