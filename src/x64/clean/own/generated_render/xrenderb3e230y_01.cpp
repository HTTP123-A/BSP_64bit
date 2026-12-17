// xrenderb3e230y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb3e230y_calls.h"
#include "../auto/plain_support.h"

namespace game::xrenderb3e230y {
namespace {
// B3E230
s32 VolumeTexture_RecreateFromRetainedMemory(VolumeTexture* self) {
    const s32 device = exe::D3D9Renderer_GetDevice(g_F8D394);
    const s32 result = callVirtual<s32>(self->file.get(), 12 /* GetSize */);
    return exe::function_C2DFDA(device, exe::MemoryStream_GetData(self->file), result, &self->device);
}

// B3FA90
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_B3FA90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::render::EHHandler_TextureReload_00cbef88);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x60u;
    push(c, esi);
    push(c, edi);
    esi = ecx;
    ecx = memory<u32>(game::exe::var::mission::fileSystem);
    edx = memory<u32>(ecx);
    eax = esi + 8;
    push(c, 2);
    memory<u32>(esp + 0x20) = eax;
    push(c, eax);
    eax = memory<u32>(edx + 4);
    enter(c, esp, eax, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x33);
    edi = eax;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x18);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x3E);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = edi;
    if (!zero) goto atB3FAEE;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 4);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x4D);
    edi = pop(c);
    esi = pop(c);
    ecx = memory<u32>(esp + 0x60);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x6Cu;
    c.esp = esp + 4; return;
atB3FAEE:
    push(c, ebx);
    push(c, ebp);
    enter(c, esp, game::exe::fn::scene::toMemory, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x65);  // Stream_ConvertToMemory
    ecx = edi + 4;
    push(c, ecx);
    ebx = eax;
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x71);
    if (eax != 0) goto atB3FB0D;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x7D);
atB3FB0D:
    ebp = memory<u32>(game::exe::var::mission::renderer);
    edi = memory<u32>(ebp);
    ecx = esi;
    edi += 0x6Cu;
    enter(c, esp, game::exe::fn::render::BSP_LogicalTextureBase_GetNameAddress, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x90);  // LogicalTextureBase_GetNameAddress
    edx = memory<u32>(edi);
    push(c, eax);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x97);
    ecx = memory<u32>(game::exe::var::mission::renderer);
    push(c, esi);
    enter(c, esp, game::exe::fn::scene::unregisterTexture, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0xA3);  // Renderer_UnregisterTexture
    enter(c, esp, game::exe::fn::files::bsp_resource_support_get_singleton, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0xA8);  // bsp_resource_support_get_singleton
    edx = memory<u32>(ebx);
    eax = esp + 0x34;
    push(c, eax);
    eax = memory<u32>(edx + 0x30);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0xB6);
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::scene::content, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0xBE);  // MemoryStream_GetData
    push(c, eax);
    enter(c, esp, game::exe::fn::scene::pictureInfo, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0xC4);
    eax = memory<u32>(esp + 0x40);
    edx = memory<u32>(esp + 0x38);
    ecx |= 0xFFFFFFFFu;
    { const u32 left = eax, right = 1, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x14) = ecx;
    memory<u32>(esp + 0x10) = ecx;
    ecx = memory<u32>(esp + 0x34);
    ebp = eax;
    memory<u32>(esp + 0x18) = ebp;
    memory<u32>(esp + 0x1C) = ecx;
    memory<u32>(esp + 0x20) = edx;
    if (carry || zero) goto atB3FC54;
    eax = memory<u32>(game::exe::var::mission::renderer);
    if (memory<u32>(eax + 0x1D84) == 0) goto atB3FC54;
    edi = memory<u32>(esp + 0x24);
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto atB3FBBD;
    push(c, game::exe::var::text::detail_dds);  // "detail.dds"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x11A);  // _strstr
    esp += 8;
    if (eax == 0) goto atB3FBBD;
    eax -= memory<u32>(edi + 4);
    if (eax != 0xFFFFFFFFu) goto atB3FC54;
atB3FBBD:
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto atB3FBDE;
    push(c, game::exe::var::text::noseart);  // "noseart"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x13F);  // _strstr
    esp += 8;
    if (eax == 0) goto atB3FBDE;
    eax -= memory<u32>(edi + 4);
    if (eax != 0xFFFFFFFFu) goto atB3FC54;
atB3FBDE:
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto atB3FBFF;
    push(c, game::exe::var::text::interface_textures_gui_units);  // "interface/textures/gui/units"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x160);  // _strstr
    esp += 8;
    if (eax == 0) goto atB3FBFF;
    eax -= memory<u32>(edi + 4);
    if (eax != 0xFFFFFFFFu) goto atB3FC54;
atB3FBFF:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    ecx = memory<u32>(ecx + 0x1D84);
    eax = memory<u32>(esp + 0x34);
    eax = eax >> (ecx & 31);
    edx = 1;
    { const u32 left = eax, right = edx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x14) = eax;
    if (!less && !zero) goto atB3FC22;
    memory<u32>(esp + 0x14) = edx;
atB3FC22:
    eax = memory<u32>(esp + 0x38);
    eax = eax >> (ecx & 31);
    { const u32 left = eax, right = edx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x10) = eax;
    if (!less && !zero) goto atB3FC34;
    memory<u32>(esp + 0x10) = edx;
atB3FC34:
    eax = memory<u32>(esp + 0x14);
    memory<u32>(esp + 0x1C) = eax;
    eax = memory<u32>(esp + 0x10);
    ebp -= ecx;
    memory<u32>(esp + 0x20) = eax;
    eax = ebp;
    { const u32 left = eax, right = edx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x18) = eax;
    if (!less && !zero) goto atB3FC54;
    memory<u32>(esp + 0x18) = edx;
atB3FC54:
    eax = memory<u32>(esi + 0x10);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = esi + 0x10;
    if (zero) goto atB3FC6C;
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 8);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x1D6);
    memory<u32>(edi) = 0;
atB3FC6C:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    enter(c, esp, game::exe::fn::render::BSP_D3D9Renderer_GetDevice, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x1E7);  // D3D9Renderer_GetDevice
    ecx = memory<u32>(esp + 0x10);
    edx = memory<u32>(esp + 0x14);
    push(c, edi);
    push(c, 0);
    push(c, 0);
    push(c, 0);
    push(c, 0xFFFFFFFFu);
    push(c, 0x70004u);
    push(c, 1);
    push(c, 0);
    ebp = eax;
    eax = memory<u32>(esp + 0x38);
    push(c, 0);
    push(c, eax);
    eax = memory<u32>(ebx);
    push(c, ecx);
    push(c, edx);
    edx = memory<u32>(eax + 0x30);
    ecx = ebx;
    enter(c, esp, edx, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x215);
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::scene::content, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x21D);  // MemoryStream_GetData
    push(c, eax);
    push(c, ebp);
    enter(c, esp, game::exe::fn::scene::makeFlat, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x224);
    ebp = 0;
    if (memory<u32>(edi) == ebp) goto atB3FD09;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x30);
    ecx = ebx;
    enter(c, esp, edx, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x233);
    memory<u32>(esi + 0x24) = eax;
    eax = memory<u32>(edi);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x240);
    memory<u32>(esi + 0x14) = eax;
    eax = memory<u32>(edi);
    ecx = memory<u32>(eax);
    edx = esp + 0x50;
    push(c, edx);
    push(c, ebp);
    push(c, eax);
    eax = memory<u32>(ecx + 0x44);
    enter(c, esp, eax, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x253);
    ecx = memory<u32>(esp + 0x68);
    edx = memory<u32>(esp + 0x6C);
    eax = memory<u32>(esp + 0x50);
    memory<u32>(esi + 0x28) = ecx;
    ecx = memory<u32>(esp + 0x1C);
    memory<u32>(esi + 0x2C) = edx;
    edx = memory<u32>(esp + 0x20);
    memory<u32>(esi + 0x18) = eax;
    memory<u32>(esi + 0x34) = ecx;
    memory<u32>(esi + 0x38) = edx;
    memory<u32>(esi + 0x30) = ebp;
atB3FD09:
    eax = ebx + 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x283);
    if (eax != 0) goto atB3FD1F;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x28F);
atB3FD1F:
    ecx = memory<u32>(edi);
    edx = memory<u32>(esp + 0x24);
    push(c, edx);
    eax = esp + 0x24;
    memory<u32>(esp + 0x24) = ecx;
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::render::BSP_TextureReloadDiagnostic_Construct, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x2A8);  // TextureReloadDiagnostic_Construct
    memory<u32>(esp + 0x78) = ebp;
    enter(c, esp, game::exe::fn::files::bsp_resource_support_get_singleton, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x2B1);  // bsp_resource_support_get_singleton
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    ebp = pop(c);
    memory<u32>(esp + 0x74) = 0xFFFFFFFFu;
    ebx = pop(c);
    if (zero) goto atB3FD6A;
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x2D3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::D3D9Texture_ReloadFromCurrentVfs + 0x2DA);  // SizedStoragePool_ReturnBlock
atB3FD6A:
    ecx = memory<u32>(esp + 0x68);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x6Cu;
    c.esp = esp + 4; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::render::VolumeTexture_RecreateFromRetainedMemory), "auto_render", "VolumeTexture_RecreateFromRetainedMemory", GAME_MEMBER(VolumeTexture_RecreateFromRetainedMemory)},
    {EXE_ROW(fn::render::D3D9Texture_ReloadFromCurrentVfs), "auto_render", "D3D9Texture_ReloadFromCurrentVfs", enter_B3FA90},
};
const bool installed = install(rows);
}  // namespace
}
