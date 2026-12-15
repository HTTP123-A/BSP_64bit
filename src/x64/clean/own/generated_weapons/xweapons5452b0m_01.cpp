// xweapons5452b0m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons5452b0m_calls.h"
#include "../auto/plain_support.h"

namespace game::xweapons5452b0m {
namespace {
// 550450
// to be polished: plain form, because: stack at ret
void enter_550450(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    bool carry = false, zero = false;
    ebx = memory<u32>(ecx + 0x28);
    eax = eax << 4;
    { const u32 result = u32(ebx); zero = result == 0; }
    ecx = eax;
    if (!zero) goto at550472;
    eax = memory<u32>(ecx + 0xE1932C);
    if (eax == 0) goto at550659;
    edi = memory<u32>(ecx + 0xE19330);
    goto at550486;
at550472:
    eax = memory<u32>(ecx + 0xE193AC);
    if (eax == 0) goto at550659;
    edi = memory<u32>(ecx + 0xE193B0);
at550486:
    edi -= eax;
    eax = 0x92492493u;
    { const int64_t product = int64_t(s32(eax)) * s32(edi); eax = u32(product); edx = u32(product >> 32); }
    edx += edi;
    edx = u32(s32(edx) >> 4);
    edi = edx;
    edi = edi >> 31;
    edi += edx;
    if (edi == 0) goto at550659;
    { const u32 result = u32(ebx); zero = result == 0; }
    push(c, 0);
    if (!zero) goto at5504B1;
    ecx = ecx + 0xE19328;
    goto at5504B7;
at5504B1:
    ecx = ecx + 0xE193A8;
at5504B7:
    enter(c, esp, 0x54ED40u, 0x5504BCu);
    { const u32 bits = memory<u32>(esi + 0x20); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(0xCE6630u); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    ebx = eax;
    if (!carry && !zero) goto at55057E;
    eax = memory<u32>(esi + 0x24);
    edx = eax * 8;
    edx -= eax;
    if (memory<u8>(ebx + edx * 4 + 0x18) == 0) goto at55057E;
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x11Au);
    enter(c, esp, 0x4C43C0u, 0x5504F7u);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at55050F;
    eax = memory<u32>(0xE198C4u);
    ecx = memory<u32>(eax + 0xBC);
    enter(c, esp, 0x6529E0u, 0x55050Bu);
    if (u8(eax) == 0) goto at55057E;
at55050F:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x11Bu);
    enter(c, esp, 0x4C43C0u, 0x55051Fu);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at5505C3;
    ecx = memory<u32>(0xE198C4u);
    ecx = memory<u32>(ecx + 0xBC);
    enter(c, esp, 0x6529E0u, 0x550538u);
    if (u8(eax) != 0) goto at5505C3;
    edx = memory<u32>(esi + 0x24);
    eax = edi + edx - 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(edi); eax = u32(number / by); edx = u32(number % by); }
    eax = edx * 8;
    eax -= edx;
    memory<u32>(esi + 0x24) = edx;
    if (memory<u8>(ebx + eax * 4 + 0x18) != 0) goto at5505BB;
    ecx = ecx;
at550560:
    eax = edx + edi - 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(edi); eax = u32(number / by); edx = u32(number % by); }
    eax = edx;
    ecx = eax * 8;
    ecx -= eax;
    memory<u32>(esi + 0x24) = edx;
    if (memory<u8>(ebx + ecx * 4 + 0x18) == 0) goto at550560;
    goto at5505BB;
at55057E:
    eax = memory<u32>(esi + 0x24);
    eax += 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(edi); eax = u32(number / by); edx = u32(number % by); }
    eax = edx * 8;
    eax -= edx;
    memory<u32>(esi + 0x24) = edx;
    if (memory<u8>(ebx + eax * 4 + 0x18) != 0) goto at5505BB;
    ebx = ebx;
at5505A0:
    eax = edx + 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(edi); eax = u32(number / by); edx = u32(number % by); }
    eax = edx;
    ecx = eax * 8;
    ecx -= eax;
    memory<u32>(esi + 0x24) = edx;
    if (memory<u8>(ebx + ecx * 4 + 0x18) == 0) goto at5505A0;
at5505BB:
    x0 = {};
    memory<u32>(esi + 0x20) = x0.u[0];
at5505C3:
    x0 = {};
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    esp -= 0xCu;
    eax = esp;
    memory<u32>(eax) = x0.u[0];
    memory<u32>(eax + 4) = x1.u[0];
    memory<u32>(eax + 8) = x0.u[0];
    eax = memory<u32>(esi + 0x24);
    edx = eax * 8;
    edx -= eax;
    edi = memory<u32>(ebx + edx * 4 + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at550601;
    ecx = edi;
    enter(c, esp, 0x414DB0u, 0x550601u);  // EntityPose_RefreshWorld
at550601:
    eax = memory<u32>(esi + 0x24);
    ecx = eax * 8;
    ecx -= eax;
    ebx = memory<u32>(ebx + ecx * 4);
    if (memory<u8>(ebx + 0xC8) != 0) goto at550620;
    ecx = ebx;
    enter(c, esp, 0x414DB0u, 0x550620u);  // EntityPose_RefreshWorld
at550620:
    edi += 0xFCu;
    push(c, edi);
    edx = ebx + 0xFC;
    ecx = esp + 0x5C;
    enter(c, esp, 0xB63F10u, 0x550636u);  // Matrix_BuildLookAt
    edx = eax;
    ecx = esp + 0xC;
    enter(c, esp, 0xB63B30u, 0x550641u);  // Matrix_InvertOrthogonalScaledAffine
    ecx = memory<u32>(esi + 0x1C);
    edx = esp + 0xC;
    push(c, edx);
    ecx += 0x74u;
    enter(c, esp, 0x4134F0u, 0x550651u);  // Matrix_Copy4x4X87
    ecx = memory<u32>(esi + 0x1C);
    enter(c, esp, 0x42ED50u, 0x550659u);  // SceneNode_InvalidateSubtreePose
at550659:
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp += 0x80u;
    c.esp = esp + 8; return;
}

// ---- functions whose arguments come in registers

x32::Rep rows[] = {
    {0x550450, "auto_weapons", "sub_550450", enter_550450},
};
const bool installed = install(rows);
}  // namespace
}
