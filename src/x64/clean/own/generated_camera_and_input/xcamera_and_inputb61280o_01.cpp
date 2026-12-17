// xcamera_and_inputb61280o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputb61280o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xcamera_and_inputb61280o {
namespace {
// B61280
// to be polished: plain form, because: plain form asked for
void enter_B61280(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_PixelShader_CompileAndCollectInputUsage);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x5Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    ebp = ecx;
    ecx = memory<u32>(game::exe::var::mission::renderer);
    push(c, edi);
    esi = edx;
    enter(c, esp, game::exe::fn::render::BSP_D3D9Renderer_GetDevice, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x2B);  // D3D9Renderer_GetDevice
    edi = 0;
    ebx = eax;
    eax = memory<u32>(ebp + 4);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x10) = edi;
    memory<u32>(esp + 0x1C) = edi;
    if (zero) goto atB612FA;
    push(c, game::exe::var::text::shore);  // "shore"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x49);  // _strstr
    esp += 8;
    if (eax == edi) goto atB612FA;
    eax -= memory<u32>(ebp + 4);
    if (eax == 0xFFFFFFFFu) goto atB612FA;
    edx = memory<u32>(esp + 0x7C);
    eax = edx;
    edi = eax + 1;
atB612E1:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atB612E1;
    push(c, 0);
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = esp + 0x18;
    push(c, ecx);
    push(c, 0);
    goto atB6131D;
atB612FA:
    edx = memory<u32>(esp + 0x7C);
    eax = edx;
    edi = eax + 1;
atB61303:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atB61303;
    push(c, 0);
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = esp + 0x18;
    push(c, ecx);
    push(c, 0x1400u);
atB6131D:
    push(c, esi);
    push(c, game::exe::var::text::main);  // "main"
    push(c, 0);
    push(c, 0);
    eax -= edi;
    push(c, eax);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::fn_C2E00A, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0xB0);
    ecx = memory<u32>(esp + 0x10);
    if (ecx == 0) goto atB61AF2;
    edx = memory<u32>(esp + 0x80);
    eax = memory<u32>(ecx);
    esi = memory<u32>(ebx);
    push(c, edx);
    push(c, ecx);
    ecx = memory<u32>(eax + 0xC);
    esi += 0x1A8u;
    enter(c, esp, ecx, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0xD4);
    edx = memory<u32>(esi);
    push(c, eax);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0xDA);
    { const u32 left = memory<u32>(esp + 0x84), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = eax;
    if (zero) goto atB61AC6;
    if (memory<u32>(esp + 0x88) == 0) goto atB61AC6;
    eax = esp + 0x80;
    push(c, eax);
    eax = memory<u32>(esp + 0x14);
    push(c, 0);
    memory<u32>(esp + 0x88) = 0;
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 0xC);
    push(c, 0);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x11D);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_C2E004, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x123);
    esi = memory<u32>(game::exe::var::mission::fileSystem);
    memory<u32>(esp + 0x20) = eax;
    eax = memory<u32>(esp + 0x84);
    if (memory<u32>(eax) == 0x1F4u) goto atB614A6;
    push(c, game::exe::var::text::psa1);  // ".psa1"
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x14E);  // NativeString_Assign
    edi = eax;
    push(c, game::exe::var::text::shaderfx_debug);  // "shaderfx/debug/"
    ecx = esp + 0x18;
    memory<u32>(esp + 0x78) = 1;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x166);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x7C) = u8(2);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x178);  // NativeString_Concat
    push(c, edi);
    edx = esp + 0x30;
    setLow(ebx, 3);
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x7C) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x18B);  // NativeString_Concat
    edx = memory<u32>(esi);
    push(c, 0x35u);
    push(c, eax);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u8>(esp + 0x7C) = u8(4);
    enter(c, esp, eax, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x19C);
    esi = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x74) = u8(u8(ebx));
    if (zero) goto atB61441;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x1BA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x1C1);  // SizedStoragePool_ReturnBlock
atB61441:
    ecx = memory<u32>(esp + 0x28);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x74) = u8(2);
    if (zero) goto atB61465;
    eax = memory<u32>(esp + 0x24);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x1DE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x1E5);  // SizedStoragePool_ReturnBlock
atB61465:
    ecx = memory<u32>(esp + 0x18);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x74) = u8(1);
    if (zero) goto atB61489;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x202);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x209);  // SizedStoragePool_ReturnBlock
atB61489:
    ecx = memory<u32>(esp + 0x38);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x74) = 0xFFFFFFFFu;
    if (zero) goto atB61596;
    eax = memory<u32>(esp + 0x34);
    goto atB61583;
atB614A6:
    push(c, game::exe::var::text::psa2);  // ".psa2"
    ecx = esp + 0x58;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x234);  // NativeString_Assign
    edi = eax;
    push(c, game::exe::var::text::shaderfx_debug);  // "shaderfx/debug/"
    ecx = esp + 0x50;
    memory<u32>(esp + 0x78) = 5;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x24C);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x7C) = u8(6);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x25E);  // NativeString_Concat
    push(c, edi);
    edx = esp + 0x40;
    setLow(ebx, 7);
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x7C) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x271);  // NativeString_Concat
    edx = memory<u32>(esi);
    push(c, 0x35u);
    push(c, eax);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u8>(esp + 0x7C) = u8(8);
    enter(c, esp, eax, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x282);
    esi = eax;
    eax = memory<u32>(esp + 0x40);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x74) = u8(u8(ebx));
    if (zero) goto atB61527;
    ecx = memory<u32>(esp + 0x3C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x2A0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x2A7);  // SizedStoragePool_ReturnBlock
atB61527:
    ecx = memory<u32>(esp + 0x48);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x74) = u8(6);
    if (zero) goto atB6154B;
    eax = memory<u32>(esp + 0x44);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x2C4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x2CB);  // SizedStoragePool_ReturnBlock
atB6154B:
    ecx = memory<u32>(esp + 0x50);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x74) = u8(5);
    if (zero) goto atB6156F;
    eax = memory<u32>(esp + 0x4C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x2E8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x2EF);  // SizedStoragePool_ReturnBlock
atB6156F:
    ecx = memory<u32>(esp + 0x58);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x74) = 0xFFFFFFFFu;
    if (zero) goto atB61596;
    eax = memory<u32>(esp + 0x54);
atB61583:
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x30F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x316);  // SizedStoragePool_ReturnBlock
atB61596:
    eax = memory<u32>(esp + 0x80);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 0xC);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x325);
    push(c, eax);
    ecx = esp + 0x60;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x32F);  // NativeString_Assign
    edx = memory<u32>(esi);
    push(c, 0);
    push(c, eax);
    eax = memory<u32>(edx + 0x5C);
    ecx = esi;
    memory<u32>(esp + 0x7C) = 9;
    enter(c, esp, eax, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x343);
    eax = memory<u32>(esp + 0x60);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x74) = 0xFFFFFFFFu;
    if (zero) goto atB615EA;
    ecx = memory<u32>(esp + 0x5C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x363);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x36A);  // SizedStoragePool_ReturnBlock
atB615EA:
    ecx = esi + 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x374);
    if (eax != 0) goto atB61600;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x380);
atB61600:
    ecx = memory<u32>(esp + 0x84);
    if (memory<u32>(ecx) == 0x1F4u) goto atB61AA8;
    eax = memory<u32>(esp + 0x80);
    edx = memory<u32>(eax);
    push(c, eax);
    eax = memory<u32>(edx + 0xC);
    enter(c, esp, eax, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x3A2);
    push(c, eax);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x3AC);  // NativeString_Assign
    eax = 0;
    ebx = 0;
    memory<u32>(esp + 0x74) = 0xAu;
    memory<u32>(esp + 0x2C) = eax;
    memory<u32>(esp + 0x30) = ebx;
    memory<u8>(esp + 0x74) = u8(0xBu);
atB61645:
    esi = memory<u32>(esp + 0x28);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0);
    if (zero) goto atB61850;
    if (s32(eax) >= 0) goto atB6165E;
    eax = 0;
    goto atB61668;
atB6165E:
    if (eax > memory<u32>(esp + 0x24)) goto atB61850;
atB61668:
    eax += esi;
    push(c, game::exe::var::text::dcl_texcoord);  // "dcl_texcoord"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x3F5);  // _strstr
    esp += 8;
    if (eax == 0) goto atB61850;
    eax -= esi;
    esi = eax;
    if (esi == 0xFFFFFFFFu) goto atB61850;
    push(c, 1);
    ecx = esi + 0xC;
    push(c, ecx);
    edx = esp + 0x64;
    push(c, edx);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x421);  // NativeString_Substring
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atB616AD;
    eax = game::exe::var::data::data_108FED4;
atB616AD:
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_BF8417, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x433);
    ecx = memory<u32>(esp + 0x64);
    esp += 4;
    { const u32 result = u32(ecx); zero = result == 0; }
    ebp = eax;
    if (zero) goto atB616D7;
    eax = memory<u32>(esp + 0x5C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x450);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x457);  // SizedStoragePool_ReturnBlock
atB616D7:
    edi = esi + 0xE;
    eax = edi;
    if (s32(eax) >= 0) goto atB61704;
    eax = 0;
atB616E2:
    ecx = memory<u32>(esp + 0x28);
    eax += ecx;
    push(c, game::exe::var::rdata::rdata_CE4390);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x473);  // _strstr
    esp += 8;
    if (eax != 0) goto atB61714;
    memory<u32>(esp + 0x14) = 0xFFFFFFFFu;
    goto atB6171C;
atB61704:
    if (eax <= memory<u32>(esp + 0x24)) goto atB616E2;
    memory<u32>(esp + 0x14) = 0xFFFFFFFFu;
    goto atB6171C;
atB61714:
    eax -= memory<u32>(esp + 0x28);
    memory<u32>(esp + 0x14) = eax;
atB6171C:
    edx = memory<u32>(esp + 0x14);
    edx -= esi;
    edx -= 0xEu;
    push(c, edx);
    push(c, edi);
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x4B5);  // NativeString_Substring
    esi = eax;
    ecx = esp + 0x2C;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x74) = u8(0xCu);
    if (zero) goto atB61769;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x4CE);  // NativeString_Resize
    { const u32 left = memory<u32>(esi), right = 0, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esp + 0x30);
    if (zero) goto atB61769;
    edx = memory<u32>(esp + 0x2C);
    eax = memory<u32>(esi + 4);
    push(c, edx);
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x4E6);  // _memcpy
    esp += 0xCu;
atB61769:
    ecx = memory<u32>(esp + 0x58);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x74) = u8(0xBu);
    if (zero) goto atB6178D;
    eax = memory<u32>(esp + 0x54);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x506);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x50D);  // SizedStoragePool_ReturnBlock
atB6178D:
    if (ebx == 0) goto atB6183C;
    push(c, game::exe::var::rdata::rdata_CEB488);
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x520);  // _strstr
    esi = memory<u32>(esp + 0x8C);
    esp += 8;
    if (eax == 0) goto atB617BE;
    eax -= ebx;
    if (eax == 0xFFFFFFFFu) goto atB617BE;
    memory<u32>(esi + ebp * 4) |= 1;
    memory<u8>(esp + 0x7C) = u8(1);
atB617BE:
    push(c, game::exe::var::rdata::rdata_D045F8);
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x549);  // _strstr
    esp += 8;
    if (eax == 0) goto atB617E0;
    eax -= ebx;
    if (eax == 0xFFFFFFFFu) goto atB617E0;
    memory<u32>(esi + ebp * 4) |= 2;
    memory<u8>(esp + 0x7C) = u8(1);
atB617E0:
    push(c, game::exe::var::rdata::rdata_CFD718);
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x56B);  // _strstr
    esp += 8;
    if (eax == 0) goto atB61802;
    eax -= ebx;
    if (eax == 0xFFFFFFFFu) goto atB61802;
    memory<u32>(esi + ebp * 4) |= 4;
    memory<u8>(esp + 0x7C) = u8(1);
atB61802:
    push(c, game::exe::var::rdata::rdata_CE3A2C);
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x58D);  // _strstr
    esp += 8;
    if (eax == 0) goto atB61828;
    eax -= ebx;
    if (eax == 0xFFFFFFFFu) goto atB61828;
    memory<u32>(esi + ebp * 4) |= 8;
    eax = memory<u32>(esp + 0x14);
    goto atB61645;
atB61828:
    if (memory<u8>(esp + 0x7C) != 0) goto atB61847;
    memory<u32>(esi + ebp * 4) |= 0xFu;
    eax = memory<u32>(esp + 0x14);
    goto atB61645;
atB6183C:
    esi = memory<u32>(esp + 0x84);
    memory<u32>(esi + ebp * 4) |= 0xFu;
atB61847:
    eax = memory<u32>(esp + 0x14);
    goto atB61645;
atB61850:
    ebx = memory<u32>(esp + 0x88);
    eax = 0;
atB61859:
    edi = memory<u32>(esp + 0x28);
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0);
    if (zero) goto atB61A61;
    if (s32(eax) >= 0) goto atB61872;
    eax = 0;
    goto atB6187C;
atB61872:
    if (eax > memory<u32>(esp + 0x24)) goto atB61A61;
atB6187C:
    eax += edi;
    push(c, game::exe::var::text::dcl_color);  // "dcl_color"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x609);  // _strstr
    esp += 8;
    if (eax == 0) goto atB61A61;
    eax -= edi;
    esi = eax;
    if (esi == 0xFFFFFFFFu) goto atB61A61;
    push(c, 1);
    ecx = esi + 9;
    push(c, ecx);
    edx = esp + 0x64;
    push(c, edx);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x635);  // NativeString_Substring
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atB618C1;
    eax = game::exe::var::data::data_108FED4;
atB618C1:
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_BF8417, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x647);
    ecx = memory<u32>(esp + 0x64);
    esp += 4;
    { const u32 result = u32(ecx); zero = result == 0; }
    ebp = eax;
    if (zero) goto atB618EB;
    eax = memory<u32>(esp + 0x5C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x664);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x66B);  // SizedStoragePool_ReturnBlock
atB618EB:
    edi = esi + 0xB;
    eax = edi;
    if (s32(eax) >= 0) goto atB6191B;
    eax = 0;
atB618F6:
    ecx = memory<u32>(esp + 0x28);
    eax += ecx;
    push(c, game::exe::var::rdata::rdata_CE4390);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x687);  // _strstr
    esp += 8;
    if (eax != 0) goto atB6192E;
    memory<u32>(esp + 0x84) = 0xFFFFFFFFu;
    goto atB61939;
atB6191B:
    if (eax <= memory<u32>(esp + 0x24)) goto atB618F6;
    memory<u32>(esp + 0x84) = 0xFFFFFFFFu;
    goto atB61939;
atB6192E:
    eax -= memory<u32>(esp + 0x28);
    memory<u32>(esp + 0x84) = eax;
atB61939:
    edx = memory<u32>(esp + 0x84);
    edx -= esi;
    edx -= 0xBu;
    push(c, edx);
    push(c, edi);
    eax = esp + 0x6C;
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x6D5);  // NativeString_Substring
    esi = eax;
    ecx = esp + 0x2C;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x74) = u8(0xDu);
    if (zero) goto atB6198B;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x6EE);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto atB6198B;
    edx = memory<u32>(esp + 0x2C);
    eax = memory<u32>(esi + 4);
    esi = memory<u32>(esp + 0x30);
    push(c, edx);
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x706);  // _memcpy
    esp += 0xCu;
    goto atB6198F;
atB6198B:
    esi = memory<u32>(esp + 0x30);
atB6198F:
    ecx = memory<u32>(esp + 0x68);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x74) = u8(0xBu);
    if (zero) goto atB619B3;
    eax = memory<u32>(esp + 0x64);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x72C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x733);  // SizedStoragePool_ReturnBlock
atB619B3:
    if (esi == 0) goto atB61A51;
    push(c, game::exe::var::rdata::rdata_CEB488);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x746);  // _strstr
    esp += 8;
    if (eax == 0) goto atB619DD;
    eax -= esi;
    if (eax == 0xFFFFFFFFu) goto atB619DD;
    memory<u32>(ebx + ebp * 4) |= 1;
    memory<u8>(esp + 0x7C) = u8(1);
atB619DD:
    push(c, game::exe::var::rdata::rdata_D045F8);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x768);  // _strstr
    esp += 8;
    if (eax == 0) goto atB619FF;
    eax -= esi;
    if (eax == 0xFFFFFFFFu) goto atB619FF;
    memory<u32>(ebx + ebp * 4) |= 2;
    memory<u8>(esp + 0x7C) = u8(1);
atB619FF:
    push(c, game::exe::var::rdata::rdata_CFD718);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x78A);  // _strstr
    esp += 8;
    if (eax == 0) goto atB61A21;
    eax -= esi;
    if (eax == 0xFFFFFFFFu) goto atB61A21;
    memory<u32>(ebx + ebp * 4) |= 4;
    memory<u8>(esp + 0x7C) = u8(1);
atB61A21:
    push(c, game::exe::var::rdata::rdata_CE3A2C);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x7AC);  // _strstr
    esp += 8;
    if (eax == 0) goto atB61A4A;
    eax -= esi;
    if (eax == 0xFFFFFFFFu) goto atB61A4A;
    memory<u32>(ebx + ebp * 4) |= 8;
    eax = memory<u32>(esp + 0x84);
    goto atB61859;
atB61A4A:
    if (memory<u8>(esp + 0x7C) != 0) goto atB61A55;
atB61A51:
    memory<u32>(ebx + ebp * 4) |= 0xFu;
atB61A55:
    eax = memory<u32>(esp + 0x84);
    goto atB61859;
atB61A61:
    ecx = memory<u32>(esp + 0x30);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x74) = u8(0xAu);
    if (zero) goto atB61A85;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x7FE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x805);  // SizedStoragePool_ReturnBlock
atB61A85:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x74) = 0xFFFFFFFFu;
    if (zero) goto atB61AA8;
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x821);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x828);  // SizedStoragePool_ReturnBlock
atB61AA8:
    eax = memory<u32>(esp + 0x80);
    if (eax == 0) goto atB61AC6;
    edx = memory<u32>(eax);
    push(c, eax);
    eax = memory<u32>(edx + 8);
    enter(c, esp, eax, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x83B);
    memory<u32>(esp + 0x80) = 0;
atB61AC6:
    eax = memory<u32>(esp + 0x10);
    if (eax == 0) goto atB61ADE;
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 8);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x856);
    memory<u32>(esp + 0x10) = 0;
atB61ADE:
    eax = memory<u32>(esp + 0x1C);
    if (eax == 0) goto atB61AEE;
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 8);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage + 0x86E);
atB61AEE:
    eax = memory<u32>(esp + 0x20);
atB61AF2:
    ecx = memory<u32>(esp + 0x6C);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x68u;
    c.esp = esp + 0x14; return;
}

// B63B30
// to be polished: plain form, because: plain form asked for
void enter_B63B30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word38 = esi;
    eax = ecx;
    word3C = edi;
    ecx = 0x10u;
    esi = edx;
    edi = eax;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    fpu.push(memory<float>(edx + 4));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 8));
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    { const u32 bits = memory<u32>(edx + 0x20); x0 = {}; x0.u[0] = bits; }
    word18 = x0.u[0];
    { const u32 bits = memory<u32>(edx + 0x24); x0 = {}; x0.u[0] = bits; }
    word1C = x0.u[0];
    { const u32 bits = memory<u32>(edx + 0x28); x0 = {}; x0.u[0] = bits; }
    word14 = x0.u[0];
    { const u32 bits = memory<u32>(edx + 0x10); x0 = {}; x0.u[0] = bits; }
    word24 = x0.u[0];
    { const u32 bits = memory<u32>(edx + 0x14); x0 = {}; x0.u[0] = bits; }
    word28 = x0.u[0];
    { const u32 bits = memory<u32>(edx + 0x18); x0 = {}; x0.u[0] = bits; }
    word20 = x0.u[0];
    { const u32 bits = memory<u32>(edx); x0 = {}; x0.u[0] = bits; }
    word30 = x0.u[0];
    fpu.push(part<float>(word30, 0));
    word10 = x0.u[0];
    fpu.push(part<float>(word2C, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word2C, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    fpu.push(part<float>(word24, 0));
    fpu.push(part<float>(word20, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word20, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word20, 0));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    fpu.push(part<float>(word18, 0));
    fpu.push(part<float>(word14, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word14, 0));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu.push(part<float>(wordC, 0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    x1 = x0;
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    x2 = x0;
    edi = word3C;
    esi = word38;
    std::swap(fpu[0], fpu[1]);
    memory<float>(eax) = float(fpu.pop());
    fpu.push(memory<float>(edx + 4));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(eax + 0x10) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(edx + 8), fpu[0]);
    memory<float>(eax + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x10));
    fpu.push(part<float>(word8, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x14));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(eax + 0x14) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(edx + 0x18), fpu[0]);
    memory<float>(eax + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x20));
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(eax + 8) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x24));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(eax + 0x18) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(edx + 0x28), fpu[0]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    memory<float>(eax + 0x28) = float(fpu[0]);
    fpu.push(memory<float>(eax + 0x34));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax));
    fpu.push(part<float>(word14, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x10));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word18, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x20));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(wordC, 0) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    x1.f[0] -= part<float>(wordC, 0);
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 4));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x14));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x24));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    x2.f[0] -= part<float>(word8, 0);
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x18));
    memory<u32>(eax + 0x30) = x1.u[0];
    memory<u32>(eax + 0x34) = x2.u[0];
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word4, 0) = float(fpu.pop());
    x0.f[0] -= part<float>(word4, 0);
    memory<u32>(eax + 0x38) = x0.u[0];
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_PixelShader_CompileAndCollectInputUsage), "auto_camera_and_input", "PixelShader_CompileAndCollectInputUsage", enter_B61280},
    {s32(game::exe::fn::cameraInput::inverseOfPose), "auto_camera_and_input", "Matrix_InvertOrthogonalScaledAffine", enter_B63B30},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B61280 = &::game::xcamera_and_inputb61280o::enter_B61280; extern "C" void k3_00B61280(x32::Cpu& c) { k3a_00B61280(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B63B30 = &::game::xcamera_and_inputb61280o::enter_B63B30; extern "C" void k3_00B63B30(x32::Cpu& c) { k3a_00B63B30(c); }   // K3 direct target (batch 6: adapter of this module)
