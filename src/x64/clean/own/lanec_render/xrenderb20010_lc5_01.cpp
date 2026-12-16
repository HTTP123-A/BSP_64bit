// xrenderb20010_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb20010_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xrenderb20010_lc5 {
namespace {
// B20010
// to be polished: plain form, because: plain form asked for
void enter_B20010(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    esp -= 0x10u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    edi = ecx;
    eax = memory<u32>(edi + 0x1990);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 0x18);
    push(c, 0x16u);
    push(c, 0);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::BSP_D3D9Renderer_HasAdapterMode + 0x1B);
    ebx = eax;
    esi = 0;
    { const u32 result = u32(ebx); carry = false; zero = result == 0; }
    if (carry || zero) goto atB20073;
    ebp = memory<u32>(esp + 0x28);
    goto atB20040;
atB20040:
    eax = memory<u32>(edi + 0x1990);
    ecx = memory<u32>(eax);
    edx = esp + 0x10;
    push(c, edx);
    push(c, esi);
    push(c, 0x16u);
    push(c, 0);
    push(c, eax);
    eax = memory<u32>(ecx + 0x1C);
    enter(c, esp, eax, game::exe::fn::render::BSP_D3D9Renderer_HasAdapterMode + 0x48);
    if (eax != 0) goto atB2006C;
    ecx = memory<u32>(esp + 0x24);
    if (ecx != memory<u32>(esp + 0x10)) goto atB2006C;
    if (ebp == memory<u32>(esp + 0x14)) goto atB2007F;
atB2006C:
    esi += 1;
    if (esi < ebx) goto atB20040;
atB20073:
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    setLow(eax, 0);
    ebx = pop(c);
    esp += 0x10u;
    c.esp = esp + 0xC; return;
atB2007F:
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    setLow(eax, 1);
    ebx = pop(c);
    esp += 0x10u;
    c.esp = esp + 0xC; return;
}

// B24010
// to be polished: plain form, because: plain form asked for
void enter_B24010(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_D3D9Renderer_DrawIndexedPrimitive;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word18 = esi;
    esi = ecx;
    if (memory<u32>(esi + 0x1D90) != 0) goto atB24149;
    if (memory<u8>(esi + 0x1D8A) != 0) goto atB24149;
    ecx = memory<u32>(esi + 0x1904);
    word1C = ebp;
    enter(c, entry - 0x1C, game::exe::fn::render::BSP_Viewport_GetSize, game::exe::fn::render::BSP_D3D9Renderer_DrawIndexedPrimitive + 0x41);  // Viewport_GetSize
    setLow(eax, memory<u8>(game::exe::var::render::guardFlag));
    if (u8(eax) == 0) goto atB24072;
    ebp = esi;
    ecx = esi;
    word10 = ebp;
    enter(c, entry - 0x1C, game::exe::fn::renderer::enterOptionalGuard, game::exe::fn::render::BSP_D3D9Renderer_DrawIndexedPrimitive + 0x57);  // Renderer_EnterOptionalGuard
    part<u8>(word14, 0) = u8(u8(eax));
    setLow(eax, memory<u8>(game::exe::var::render::guardFlag));
    goto atB24076;
atB24072:
    ebp = word10;
atB24076:
    word20 = edi;
    edi = arg3;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0;
    if (!zero) goto atB240B7;
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atB24147;
    eax = word14;
    word24 = eax;
    ecx = ebp;
    enter(c, entry - 0x24, game::exe::fn::renderer::leaveOptionalGuard, game::exe::fn::render::BSP_D3D9Renderer_DrawIndexedPrimitive + 0x93);  // Renderer_LeaveOptionalGuard
    edi = word20;
    ebp = word1C;
    esi = word18;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x18; return;
atB240B7:
    word24 = ebx;
    ebx = arg5;
    if (ebx != 0) goto atB240C4;
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    goto atB24130;
atB240C4:
    ecx = memory<u32>(esi + 0x1774);
    if (ecx == 0) goto atB24100;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x20);
    enter(c, entry - 0x24, eax, game::exe::fn::render::BSP_D3D9Renderer_DrawIndexedPrimitive + 0xC5);
    if (edi <= eax) goto atB24100;
    ecx = memory<u32>(esi + 0x1774);
    if (memory<u32>(ecx + 0x54) != 0x40000001u) goto atB24100;
    { const u8 left = memory<u8>(game::exe::var::render::guardFlag), right = 0, result = u8(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atB24146;
    edx = word14;
    word28 = edx;
    goto atB2413F;
atB24100:
    edx = arg4;
    eax = memory<u32>(esi + 0x1A10);
    ecx = memory<u32>(eax);
    word28 = ebx;
    word2C = edx;
    edx = arg2;
    word30 = edi;
    word34 = edx;
    edx = memory<u32>(esi + 0x17BC);
    word38 = edx;
    edx = arg1;
    word3C = edx;
    word40 = eax;
    eax = memory<u32>(ecx + 0x148);
    enter(c, entry - 0x40, eax, game::exe::fn::render::BSP_D3D9Renderer_DrawIndexedPrimitive + 0x119);
    { const u8 left = memory<u8>(game::exe::var::render::guardFlag), right = 0, result = u8(left - right); zero = result == 0; }
atB24130:
    word4 = 0xFFFFFFFFu;
    if (zero) goto atB24146;
    ecx = word14;
    word28 = ecx;
atB2413F:
    ecx = ebp;
    enter(c, entry - 0x28, game::exe::fn::renderer::leaveOptionalGuard, game::exe::fn::render::BSP_D3D9Renderer_DrawIndexedPrimitive + 0x136);  // Renderer_LeaveOptionalGuard
atB24146:
    ebx = word24;
atB24147:
    edi = word20;
    ebp = word1C;
atB24149:
    ecx = wordC;
    esi = word18;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x18; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_D3D9Renderer_HasAdapterMode), "lanec_render", "D3D9Renderer_HasAdapterMode", enter_B20010},
    {s32(game::exe::fn::render::BSP_D3D9Renderer_DrawIndexedPrimitive), "lanec_render", "D3D9Renderer_DrawIndexedPrimitive", enter_B24010},
};
const bool installed = install(rows);
}  // namespace
}
