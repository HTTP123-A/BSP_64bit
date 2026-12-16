// xeffectsb45360o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsb45360o_calls.h"
#include "../auto/plain_support.h"

namespace game::xeffectsb45360o {
namespace {
// B45360
// to be polished: plain form, because: plain form asked for
void enter_B45360(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    bool carry = false, zero = false;
    push(c, ecx);
    push(c, ebx);
    ebx = memory<u32>(esp + 0xC);
    edx = memory<u32>(ebx + 0x10);
    eax = memory<u32>(edx + 0x198);
    { const u32 left = eax, right = 2, result = u32(left - right); zero = result == 0; }
    push(c, ebp);
    ebp = ecx;
    if (!zero) goto atB4538F;
    ecx = memory<u32>(ebp + 0x138);
    if (ecx == 0) goto atB4538F;
    push(c, 0);
    push(c, ebx);
    enter(c, esp, game::exe::fn::materialPass::bindGeometryAndDraw, game::exe::fn::render::BSP_MaterialEffect_DispatchEntry + 0x29);  // MaterialPass_BindGeometryAndDraw
    ebp = pop(c);
    ebx = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
atB4538F:
    ecx = memory<u32>(ebp + 0xC4);
    if (memory<u8>(ecx + 0x16) == 0) goto atB453B2;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(ebx + 0x18))) goto atB453B2;
    if (eax == 6) goto atB454C1;
atB453B2:
    { const u8 left = memory<u8>(ebp + 8), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(ebx + 0xC);
    push(c, esi);
    push(c, edi);
    edi = memory<u32>(ecx + 0x170);
    memory<u32>(esp + 0x18) = edi;
    if (zero) goto atB453F0;
    if (eax != 0) goto atB453F0;
    eax = memory<u32>(ebx + 0x1C);
    edi = memory<u32>(game::exe::var::mission::renderer);
    esi = memory<u32>(edi);
    push(c, eax);
    push(c, edx);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x48);
    esi += 0xC8u;
    enter(c, esp, eax, game::exe::fn::render::BSP_MaterialEffect_DispatchEntry + 0x85);
    edx = memory<u32>(esi);
    push(c, eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::render::BSP_MaterialEffect_DispatchEntry + 0x8C);
    edi = memory<u32>(esp + 0x18);
atB453F0:
    if (edi == 0) goto atB45489;
    { const u32 left = memory<u32>(edi + 0x20), right = 0, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x10) = 0;
    if (carry || zero) goto atB454BF;
    goto atB45412;
atB45410:
    edi = ecx;
atB45412:
    eax = memory<u32>(edi + 0x1C);
    esi = memory<u32>(eax);
    if (esi != eax) goto atB45420;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::render::BSP_MaterialEffect_DispatchEntry + 0xC0);  // LIBCRT_unmatched_00bf6713
atB45420:
    edi = memory<u32>(esi + 8);
    esi = memory<u32>(edi);
    esi += 0xCu;
    enter(c, esp, game::exe::fn::render::BSP_Render_GetOverrideContextWord, game::exe::fn::render::BSP_MaterialEffect_DispatchEntry + 0xCD);  // Render_GetOverrideContextWord
    edx = memory<u32>(esi);
    push(c, eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::render::BSP_MaterialEffect_DispatchEntry + 0xD4);
    if (u8(eax) == 0) goto atB4546D;
    eax = memory<u32>(ebx + 0x10);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(ebx + 0x18); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    eax = memory<u32>(eax + 0x198);
    if (carry || zero) goto atB4545B;
    if (eax != 0) goto atB4545B;
    ecx = memory<u32>(ebp + 0x100);
    goto atB45462;
atB4545B:
    ecx = memory<u32>(ebp + eax * 4 + 0xC8);
atB45462:
    if (ecx == 0) goto atB4546D;
    push(c, edi);
    push(c, ebx);
    enter(c, esp, game::exe::fn::materialPass::bindGeometryAndDraw, game::exe::fn::render::BSP_MaterialEffect_DispatchEntry + 0x10D);  // MaterialPass_BindGeometryAndDraw
atB4546D:
    eax = memory<u32>(esp + 0x10);
    ecx = memory<u32>(esp + 0x18);
    eax += 1;
    { const u32 left = eax, right = memory<u32>(ecx + 0x20), result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x10) = eax;
    if (carry) goto atB45410;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
atB45489:
    edx = memory<u32>(ebx + 0x10);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(ebx + 0x18); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    eax = memory<u32>(edx + 0x198);
    if (carry || zero) goto atB454AC;
    if (eax != 0) goto atB454AC;
    ecx = memory<u32>(ebp + 0x100);
    goto atB454B3;
atB454AC:
    ecx = memory<u32>(ebp + eax * 4 + 0xC8);
atB454B3:
    if (ecx == 0) goto atB454BF;
    push(c, 0);
    push(c, ebx);
    enter(c, esp, game::exe::fn::materialPass::bindGeometryAndDraw, game::exe::fn::render::BSP_MaterialEffect_DispatchEntry + 0x15F);  // MaterialPass_BindGeometryAndDraw
atB454BF:
    edi = pop(c);
    esi = pop(c);
atB454C1:
    ebp = pop(c);
    ebx = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_MaterialEffect_DispatchEntry), "auto_effects", "MaterialEffect_DispatchEntry", enter_B45360},
};
const bool installed = install(rows);
}  // namespace
}
