// xshared726574m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared726574m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared726574m {
namespace {
// 726574
// to be polished: plain form, because: stack at ret
void enter_726574(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    ecx = edi + edi * 2;
    edx = eax + ecx * 2;
    memory<u32>(esi + 4) = eax;
    memory<u32>(esi + 8) = eax;
    edi = pop(c);
    memory<u32>(esi + 0xC) = edx;
    setLow(eax, 1);
    esi = pop(c);
    c.esp = esp + 8; return;
}

// 726F74
// to be polished: plain form, because: esp from ebp
void enter_726F74(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    push(c, esi);
    memory<u8>(ebx) = u8(memory<u8>(ebx) | high(ecx));
    memory<u32>(eax + 0x2E8BA2E9) = u32(s32(memory<u32>(eax + 0x2E8BA2E9)) >> 1);
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    eax += ebx;
    if (edi >= eax) goto at7270AC;
    eax = edi;
    eax = eax >> 1;
    edx = 0x5D1745Du;
    edx -= eax;
    if (edx >= edi) goto at726FA6;
    edi = 0;
    goto at726FA8;
at726FA6:
    edi += eax;
at726FA8:
    if (ecx != 0) goto at726FB0;
    eax = 0;
    goto at726FC6;
at726FB0:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x2E8BA2E9u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at726FC6:
    eax += ebx;
    if (edi >= eax) goto at726FD7;
    ecx = esi;
    enter(c, esp, game::exe::fn::other::fn_637640, game::exe::fn::shared::fn_726F74 + 0x5F);
    edi = eax;
    edi += ebx;
at726FD7:
    edx = 0;
    ecx = edi;
    enter(c, esp, game::exe::fn::scene::fn_7227E0, game::exe::fn::shared::fn_726F74 + 0x6C);
    ecx = memory<u32>(esi + 4);
    memory<u8>(ebp - 0x18) = u8(0);
    edx = memory<u32>(ebp - 0x18);
    push(c, edx);
    memory<u32>(ebp + 0x10) = eax;
    edx = memory<u32>(ebp + 0x10);
    push(c, edx);
    edx = memory<u32>(ebp + 0xC);
    push(c, esi);
    push(c, eax);
    memory<u32>(ebp + 0x14) = eax;
    memory<u8>(ebp - 4) = u8(1);
    enter(c, esp, game::exe::fn::models::STL_UninitCopy_GeomMeshElements_00726a80, game::exe::fn::shared::fn_726F74 + 0x8F);  // STL_UninitCopy_GeomMeshElements_00726a80
    ecx = ebp - 0x44;
    push(c, ecx);
    push(c, ebx);
    push(c, eax);
    ecx = esi;
    memory<u32>(ebp + 0x10) = eax;
    enter(c, esp, game::exe::fn::scene::fn_726C80, game::exe::fn::shared::fn_726F74 + 0x9F);
    edx = memory<u32>(esi + 8);
    memory<u8>(ebp - 0x18) = u8(0);
    ecx = memory<u32>(ebp - 0x18);
    push(c, ecx);
    memory<u32>(ebp + 0x10) = eax;
    ecx = memory<u32>(ebp + 0x10);
    push(c, ecx);
    ecx = memory<u32>(ebp + 0xC);
    push(c, esi);
    push(c, eax);
    enter(c, esp, game::exe::fn::models::STL_UninitCopy_GeomMeshElements_00726a80, game::exe::fn::shared::fn_726F74 + 0xBB);  // STL_UninitCopy_GeomMeshElements_00726a80
    ecx = memory<u32>(esi + 4);
    eax = 0;
    { const u32 left = ecx, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 4) = eax;
    if (zero) goto at727051;
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x2E8BA2E9u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at727051:
    ebx += eax;
    if (ecx == 0) goto at72706F;
    edx = memory<u32>(esi + 8);
    push(c, edx);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::models::STL_DestroyRange_GeomMeshElement_00725670, game::exe::fn::shared::fn_726F74 + 0xEF);  // STL_DestroyRange_GeomMeshElement_00725670
    eax = memory<u32>(esi + 4);
    push(c, eax);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_726F74 + 0xF8);  // _free
    esp += 4;
at72706F:
    eax = memory<u32>(ebp + 0x14);
    edi = edi * 0x2Cu;
    ebx = ebx * 0x2Cu;
    edi += eax;
    ebx += eax;
    memory<u32>(esi + 0xC) = edi;
    memory<u32>(esi + 8) = ebx;
    memory<u32>(esi + 4) = eax;
    goto at72718B;
at7270AC:
    ecx = memory<u32>(esi + 8);
    edi = memory<u32>(ebp + 0xC);
    edx = ecx;
    edx -= edi;
    eax = 0x2E8BA2E9u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    { const u32 left = eax, right = ebx, result = u32(left - right); carry = left < right; }
    memory<u32>(ebp + 0x14) = ecx;
    if (!carry) goto at727156;
    eax = ebx;
    eax = eax * 0x2Cu;
    memory<u32>(ebp + 0x14) = eax;
    eax += edi;
    push(c, eax);
    push(c, ecx);
    push(c, edi);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::fn_726D50, game::exe::fn::shared::fn_726F74 + 0x172);
    ecx = memory<u32>(esi + 8);
    edx = ebp - 0x44;
    push(c, edx);
    edx = ecx;
    edx -= edi;
    eax = 0x2E8BA2E9u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    ebx -= eax;
    push(c, ebx);
    push(c, ecx);
    ecx = esi;
    memory<u8>(ebp - 4) = u8(3);
    enter(c, esp, game::exe::fn::scene::fn_726C80, game::exe::fn::shared::fn_726F74 + 0x19D);
    eax = memory<u32>(ebp + 0x14);
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    ecx = ebp - 0x44;
    push(c, ecx);
    esi -= eax;
    push(c, esi);
    push(c, edi);
    memory<u32>(ebp - 4) = 0;
    enter(c, esp, game::exe::fn::models::STL_Copy_GeomMeshElements_00726760, game::exe::fn::shared::fn_726F74 + 0x1BA);  // STL_Copy_GeomMeshElements_00726760
    esp += 0xCu;
    goto at72718B;
at727156:
    ebx = ebx * 0x2Cu;
    push(c, ecx);
    eax = ecx;
    eax -= ebx;
    push(c, ecx);
    push(c, eax);
    ecx = esi;
    memory<u32>(ebp + 0x10) = eax;
    enter(c, esp, game::exe::fn::other::fn_726D50, game::exe::fn::shared::fn_726F74 + 0x1F6);
    ecx = memory<u32>(ebp + 0x10);
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(ebp + 0x14);
    push(c, eax);
    push(c, ecx);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::fn_726C20, game::exe::fn::shared::fn_726F74 + 0x207);
    edx = ebp - 0x44;
    push(c, edx);
    ebx += edi;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, game::exe::fn::models::STL_Copy_GeomMeshElements_00726760, game::exe::fn::shared::fn_726F74 + 0x214);  // STL_Copy_GeomMeshElements_00726760
    esp += 0x18u;
at72718B:
    ecx = ebp - 0x44;
    enter(c, esp, game::exe::fn::models::BSP_GeomMeshElement_Destruct, game::exe::fn::shared::fn_726F74 + 0x21F);  // GeomMeshElement_Destruct
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_726574), "auto_mixed", "sub_726574", enter_726574},
    {s32(game::exe::fn::shared::fn_726F74), "auto_mixed", "sub_726F74", enter_726F74},
};
const bool installed = install(rows);
}  // namespace
}
