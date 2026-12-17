// xrenderb3aea0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb3aea0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xrenderb3aea0b {
namespace {
// B3AEA0
// to be polished: plain form, because: plain form asked for
void enter_B3AEA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    eax = memory<u32>(x32::g_fs);
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_Shader_ReflectConstantBindings);
    push(c, eax);
    eax = 0x3038u;
    memory<u32>(x32::g_fs) = esp;
    esp -= eax;
    ecx = memory<u32>(esp + 0x3048);
    push(c, ebx);
    push(c, ebp);
    push(c, edi);
    eax = esp + 0x14;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::fn_C2DFF2, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x34);
    eax = memory<u32>(esp + 0x14);
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x14);
    ecx = esp + 0x38;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x45);
    ebp = memory<u32>(esp + 0x3058);
    ebx |= 0xFFFFFFFFu;
    edi = 0;
    ecx = 0;
    { const u32 left = memory<u32>(esp + 0x40), right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x18) = ebx;
    memory<u32>(esp + 0x10) = ebx;
    memory<u32>(esp + 0x24) = edi;
    memory<u32>(esp + 0x30) = ecx;
    if (carry || zero) goto atB3B107;
    push(c, esi);
    edi = edi;
atB3AF10:
    eax = memory<u32>(esp + 0x18);
    edx = memory<u32>(eax);
    push(c, ecx);
    push(c, edi);
    push(c, eax);
    eax = memory<u32>(edx + 0x20);
    enter(c, esp, eax, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x7E);
    ecx = memory<u32>(esp + 0x18);
    esi = esp + 0x38;
    push(c, esi);
    esi = esp + 0x4C;
    push(c, esi);
    memory<u32>(esp + 0x40) = 0x100u;
    edx = memory<u32>(ecx);
    push(c, eax);
    eax = memory<u32>(edx + 0x18);
    push(c, ecx);
    enter(c, esp, eax, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x9D);
    if (memory<u32>(esp + 0x5C) != 3) goto atB3B0C8;
    eax = memory<u32>(esp + 0x48);
    esi = eax;
    memory<u32>(esp + 0x2C) = edi;
    memory<u32>(esp + 0x30) = edi;
    edx = eax + 1;
    esp = esp;
atB3AF60:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atB3AF60;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0xD7);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == edi) goto atB3AF91;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, esi);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0xEE);  // _memcpy
    esp += 0xCu;
atB3AF91:
    ecx = memory<u32>(game::exe::var::data::data_108FE94);
    edx = esp + 0x2C;
    push(c, edx);
    memory<u32>(esp + 0x3054) = edi;
    enter(c, esp, game::exe::fn::render::BSP_ShaderConstants_FindByName, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x108);  // ShaderConstants_FindByName
    ecx = memory<u32>(esp + 0x30);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x3050) = ebx;
    if (zero) goto atB3AFD0;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x129);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x130);  // SizedStoragePool_ReturnBlock
atB3AFD0:
    if (esi == edi) goto atB3B027;
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_NativeShaderConstantRecord_GetSourceSemantic, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x13B);  // NativeShaderConstantRecord_GetSourceSemantic_Provisional
    if (memory<u8>(eax + ebp + 8) != 0xFFu) goto atB3B0C8;
    setLow(eax, memory<u8>(esp + 0x50));
    setLow(ebx, memory<u8>(esp + 0x54));
    ecx = esi;
    memory<u8>(esp + 0x10) = u8(u8(eax));
    enter(c, esp, game::exe::fn::render::BSP_NativeShaderConstantRecord_GetSourceSemantic, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x159);  // NativeShaderConstantRecord_GetSourceSemantic_Provisional
    setLow(ecx, memory<u8>(esp + 0x10));
    memory<u8>(eax + ebp + 0x3E) = u8(u8(ebx));
    memory<u8>(eax + ebp + 8) = u8(u8(ecx));
    ebx |= 0xFFFFFFFFu;
atB3B008:
    ecx = memory<u32>(esp + 0x50);
    if (s32(memory<u32>(esp + 0x14)) >= s32(ecx)) goto atB3B0CC;
    edx = memory<u32>(esp + 0x54);
    memory<u32>(esp + 0x14) = ecx;
    memory<u32>(esp + 0x1C) = edx;
    goto atB3B0CC;
atB3B027:
    eax = memory<u32>(esp + 0x48);
    esi = eax;
    memory<u32>(esp + 0x20) = edi;
    memory<u32>(esp + 0x24) = edi;
    edx = eax + 1;
atB3B038:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atB3B038;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x1AF);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == edi) goto atB3B069;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, esi);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x1C6);  // _memcpy
    esp += 0xCu;
atB3B069:
    edx = memory<u32>(esp + 0x68);
    eax = memory<u32>(esp + 0x64);
    ecx = memory<u32>(esp + 0x60);
    push(c, edx);
    push(c, eax);
    eax = memory<u32>(esp + 0x5C);
    push(c, ecx);
    ecx = memory<u32>(esp + 0x5C);
    edx = esp + 0x2C;
    push(c, edx);
    push(c, eax);
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0x3068) = 1;
    enter(c, esp, game::exe::fn::render::BSP_ShaderMetadata_AppendMaterialConstant, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x1F9);  // ShaderMetadata_AppendMaterialConstant
    eax = memory<u32>(esp + 0x24);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3050) = ebx;
    if (zero) goto atB3B008;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x21C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x223);  // SizedStoragePool_ReturnBlock
    goto atB3B008;
atB3B0C8:
    ecx = memory<u32>(esp + 0x50);
atB3B0CC:
    if (memory<u32>(esp + 0x4C) != 3) goto atB3B0DE;
    eax = 1;
    eax = eax << (ecx & 31);
    memory<u32>(esp + 0x28) |= eax;
atB3B0DE:
    ecx = memory<u32>(esp + 0x34);
    ecx += 1;
    { const u32 left = ecx, right = memory<u32>(esp + 0x44), result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x34) = ecx;
    if (carry) goto atB3AF10;
    ecx = memory<u32>(esp + 0x14);
    { const u32 left = ecx, right = edi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    esi = pop(c);
    if (less) goto atB3B107;
    setLow(eax, memory<u8>(esp + 0x18));
    setLow(eax, u8(eax) + u8(ecx));
    memory<u8>(ebp + 0x74) = u8(u8(eax));
    goto atB3B10B;
atB3B107:
    memory<u8>(ebp + 0x74) = u8(0);
atB3B10B:
    eax = memory<u32>(esp + 0x14);
    ecx = memory<u32>(esp + 0x24);
    memory<u32>(ebp + 0x84) = ecx;
    edx = memory<u32>(eax);
    push(c, eax);
    eax = memory<u32>(edx + 8);
    enter(c, esp, eax, game::exe::fn::render::BSP_Shader_ReflectConstantBindings + 0x281);
    ecx = memory<u32>(esp + 0x3044);
    edi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x3044u;
    c.esp = esp + 0xC; return;
}

// B4E020
// to be polished: plain form, because: plain form asked for
void enter_B4E020(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::other::EHHandler_00cbfab8);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x14u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    memory<u32>(esi) = game::exe::vtable::EffectsCounted;
    push(c, edi);
    memory<u32>(esp + 0x10) = esi;
    memory<u32>(esi + 4) = 1;
    setLow(eax, memory<u8>(esp + 0x44));
    edi = memory<u32>(esp + 0x3C);
    ebp = memory<u32>(esp + 0x38);
    push(c, 0x10u);
    ebx = 0;
    push(c, edi);
    memory<u8>(esi + 0x14) = u8(u8(eax));
    eax = memory<u32>(esp + 0x3C);
    memory<u32>(esi) = game::exe::var::rdata::rdata_D61EB8;
    memory<u32>(esi + 8) = ebx;
    memory<u32>(esi + 0xC) = ebx;
    memory<u32>(esi + 0x10) = ebx;
    ecx = memory<u32>(game::exe::var::mission::renderer);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x88);
    push(c, 1);
    push(c, ebp);
    push(c, eax);
    memory<u32>(esp + 0x40) = ebx;
    enter(c, esp, edx, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8 + 0x6E);
    { const u8 left = memory<u8>(esi + 0x14), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    ecx = eax;
    memory<u32>(esi + 8) = ecx;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x30);
    push(c, ebx);
    push(c, ebx);
    if (zero) goto atB4E0F5;
    enter(c, esp, edx, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8 + 0x81);
    memory<u32>(esi + 0x10) = eax;
    eax = memory<u32>(esp + 0x48);
    if (eax == ebx) goto atB4E0DC;
    edi = memory<u32>(esi + 0xC);
    if (edi == eax) goto atB4E0FA;
    memory<u32>(esi + 0xC) = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8 + 0xA0);
    if (edi == ebx) goto atB4E0FA;
    eax = edi + 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8 + 0xAE);
    if (eax != 0) goto atB4E0FA;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8 + 0xBA);
    goto atB4E0FA;
atB4E0DC:
    ecx = memory<u32>(esp + 0x40);
    edx = memory<u32>(esp + 0x34);
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::renderer);
    push(c, edi);
    push(c, ebp);
    push(c, edx);
    enter(c, esp, game::exe::fn::render::BSP_D3D9Renderer_CreateRegisteredRenderTarget, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8 + 0xD3);  // D3D9Renderer_CreateRegisteredRenderTarget
    goto atB4E0F7;
atB4E0F5:
    enter(c, esp, edx, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8 + 0xD7);
atB4E0F7:
    memory<u32>(esi + 0xC) = eax;
atB4E0FA:
    x0 = {};
    ecx = memory<u32>(esi + 8);
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    memory<u32>(esp + 0x1C) = x0.u[0];
    memory<u32>(esp + 0x20) = x0.u[0];
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x54);
    edx = esp + 0x14;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8 + 0x104);
    ecx = memory<u32>(esp + 0x24);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x20u;
    c.esp = esp + 0x1C; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_Shader_ReflectConstantBindings), "auto_render", "Shader_ReflectConstantBindings", enter_B3AEA0},
    {s32(game::exe::fn::render::BSP_RenderTextureSurfaceOwner_Construct_D61EB8), "auto_render", "RenderTextureSurfaceOwner_Construct_D61EB8", enter_B4E020},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B3AEA0 = &::game::xrenderb3aea0b::enter_B3AEA0; extern "C" void k3_00B3AEA0(x32::Cpu& c) { k3a_00B3AEA0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B4E020 = &::game::xrenderb3aea0b::enter_B4E020; extern "C" void k3_00B4E020(x32::Cpu& c) { k3a_00B4E020(c); }   // K3 direct target (batch 6: adapter of this module)
