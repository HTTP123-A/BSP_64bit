// xships4a4520e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4a4520e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xships4a4520e {
namespace {
// 4A4520
// to be polished: plain form, because: plain form asked for
void enter_4A4520(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, 0xC63B86u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x48u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    ebp = ecx;
    esi = memory<u32>(ebp + 4);
    push(c, edi);
    push(c, esi);
    memory<u32>(esp + 0x14) = ebp;
    enter(c, esp, memory<u32>(0xCE2218u), 0x4A454Cu);
    memory<u32>(esi + 0x18) += 1;
    edi = memory<u32>(esp + 0x68);
    eax = memory<u32>(edi + 0x200);
    esi = memory<u32>(eax);
    edi += 0x1FCu;
    memory<u32>(esp + 0x68) = edi;
at4A4566:
    { const u32 left = edi, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(edi + 4);
    if (zero) goto at4A4572;
    enter(c, esp, 0xBF6713u, 0x4A4572u);  // LIBCRT_unmatched_00bf6713
at4A4572:
    if (esi == ebx) goto at4A487D;
    if (esi != memory<u32>(edi + 4)) goto at4A4584;
    enter(c, esp, 0xBF6713u, 0x4A4584u);  // LIBCRT_unmatched_00bf6713
at4A4584:
    eax = memory<u32>(esi + 8);
    ecx = memory<u32>(eax);
    if (ecx == 0) goto at4A4591;
    eax = ecx;
    goto at4A4594;
at4A4591:
    eax = memory<u32>(eax + 8);
at4A4594:
    if (eax == 0) goto at4A45A3;
    eax += 0x1E4u;
    memory<u32>(esp + 0x14) = eax;
    goto at4A45AB;
at4A45A3:
    memory<u32>(esp + 0x14) = 0;
at4A45AB:
    eax = esp + 0x14;
    push(c, eax);
    ecx = esp + 0x3C;
    ebp += 0x28u;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, 0x488630u, 0x4A45BFu);  // STL_Tree_Find_00488630
    edi = memory<u32>(eax);
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = memory<u32>(eax + 4);
    ebp = memory<u32>(ebp + 4);
    if (zero) goto at4A45D6;
    eax = memory<u32>(esp + 0x10);
    eax += 0x28u;
    if (edi == eax) goto at4A45DB;
at4A45D6:
    enter(c, esp, 0xBF6713u, 0x4A45DBu);  // LIBCRT_unmatched_00bf6713
at4A45DB:
    if (ebx != ebp) goto at4A46AD;
    ebx = memory<u32>(esp + 0x68);
    if (esi != memory<u32>(ebx + 4)) goto at4A45F1;
    enter(c, esp, 0xBF6713u, 0x4A45F1u);  // LIBCRT_unmatched_00bf6713
at4A45F1:
    edx = memory<u32>(esi + 8);
    memory<u32>(edx + 0x10) = 0;
    if (esi != memory<u32>(ebx + 4)) goto at4A4605;
    enter(c, esp, 0xBF6713u, 0x4A4605u);  // LIBCRT_unmatched_00bf6713
at4A4605:
    eax = memory<u32>(esi + 8);
    push(c, 0xE4u);
    memory<u32>(eax + 0x14) = 1;
    enter(c, esp, 0xBF681Bu, 0x4A4619u);  // operator_new_00bf681b
    edi = eax;
    esp += 4;
    memory<u32>(esp + 0x14) = edi;
    ebp = 0;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x60) = ebp;
    if (zero) goto at4A4657;
    if (esi != memory<u32>(ebx + 4)) goto at4A4636;
    enter(c, esp, 0xBF6713u, 0x4A4636u);  // LIBCRT_unmatched_00bf6713
at4A4636:
    ecx = memory<u32>(esp + 0x70);
    edx = memory<u32>(esp + 0x6C);
    eax = memory<u32>(esi + 8);
    push(c, ecx);
    ecx = memory<u32>(esp + 0x14);
    push(c, edx);
    edx = memory<u32>(ecx + 8);
    push(c, eax);
    push(c, edx);
    ecx = edi;
    enter(c, esp, 0x4A0410u, 0x4A4653u);  // Unknown_VtCE66E0_Construct_004a0410
    edi = eax;
    goto at4A4659;
at4A4657:
    edi = 0;
at4A4659:
    { const u32 left = esi, right = memory<u32>(ebx + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x60) = 0xFFFFFFFFu;
    if (!zero) goto at4A466B;
    enter(c, esp, 0xBF6713u, 0x4A466Bu);  // LIBCRT_unmatched_00bf6713
at4A466B:
    eax = memory<u32>(esi + 8);
    ecx = memory<u32>(eax);
    if (ecx == ebp) goto at4A4678;
    eax = ecx;
    goto at4A467B;
at4A4678:
    eax = memory<u32>(eax + 8);
at4A467B:
    if (eax == ebp) goto at4A468A;
    eax += 0x1E4u;
    memory<u32>(esp + 0x20) = eax;
    goto at4A468E;
at4A468A:
    memory<u32>(esp + 0x20) = ebp;
at4A468E:
    eax = esp + 0x20;
    push(c, eax);
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = memory<u32>(esp + 0x18);
    ecx += 0x28u;
    memory<u32>(esp + 0x2C) = edi;
    enter(c, esp, 0x4926A0u, 0x4A46A8u);  // STL_Tree_InsertEqual_004926A0
    goto at4A4864;
at4A46AD:
    { const u32 result = u32(edi); zero = result == 0; }
    edx = memory<u32>(esp + 0x70);
    ebp = memory<u32>(edx + 0x538);
    if (!zero) goto at4A46C0;
    enter(c, esp, 0xBF6713u, 0x4A46C0u);  // LIBCRT_unmatched_00bf6713
at4A46C0:
    if (ebx != memory<u32>(edi + 4)) goto at4A46CA;
    enter(c, esp, 0xBF6713u, 0x4A46CAu);  // LIBCRT_unmatched_00bf6713
at4A46CA:
    eax = memory<u32>(ebx + 0x10);
    eax = memory<u32>(eax + 0x44);
    if (memory<u32>(ebp + 0x814) != eax) goto at4A46F4;
    if (ebx != memory<u32>(edi + 4)) goto at4A46E2;
    enter(c, esp, 0xBF6713u, 0x4A46E2u);  // LIBCRT_unmatched_00bf6713
at4A46E2:
    ecx = memory<u32>(ebx + 0x10);
    edx = memory<u32>(esp + 0x70);
    memory<u32>(ecx + 0xDC) = edx;
    goto at4A4860;
at4A46F4:
    eax = memory<u32>(esp + 0x68);
    if (esi != memory<u32>(eax + 4)) goto at4A4702;
    enter(c, esp, 0xBF6713u, 0x4A4702u);  // LIBCRT_unmatched_00bf6713
at4A4702:
    eax = memory<u32>(esi + 8);
    ecx = memory<u32>(eax);
    if (ecx == 0) goto at4A470F;
    eax = ecx;
    goto at4A4712;
at4A470F:
    eax = memory<u32>(eax + 8);
at4A4712:
    if (eax == 0) goto at4A4721;
    eax += 0x1E4u;
    memory<u32>(esp + 0x14) = eax;
    goto at4A4729;
at4A4721:
    memory<u32>(esp + 0x14) = 0;
at4A4729:
    ebp = memory<u32>(esp + 0x10);
    ecx = esp + 0x14;
    push(c, ecx);
    edx = esp + 0x1C;
    push(c, edx);
    ecx = ebp + 0x28;
    enter(c, esp, 0x488630u, 0x4A473Fu);  // STL_Tree_Find_00488630
    ecx = memory<u32>(ebp + 0x2C);
    eax = ebp + 0x28;
    ebp = memory<u32>(esp + 0x18);
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u32>(esp + 0x34) = ecx;
    if (zero) goto at4A4755;
    if (ebp == eax) goto at4A475A;
at4A4755:
    enter(c, esp, 0xBF6713u, 0x4A475Au);  // LIBCRT_unmatched_00bf6713
at4A475A:
    edx = memory<u32>(esp + 0x1C);
    if (edx == memory<u32>(esp + 0x34)) goto at4A4787;
    if (ebp != 0) goto at4A476D;
    enter(c, esp, 0xBF6713u, 0x4A476Du);  // LIBCRT_unmatched_00bf6713
at4A476D:
    eax = memory<u32>(esp + 0x1C);
    if (eax != memory<u32>(ebp + 4)) goto at4A477B;
    enter(c, esp, 0xBF6713u, 0x4A477Bu);  // LIBCRT_unmatched_00bf6713
at4A477B:
    ecx = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(ecx + 0x10);
    enter(c, esp, 0x48C190u, 0x4A4787u);  // LandingTroop_OnShipLeft
at4A4787:
    if (ebx != memory<u32>(edi + 4)) goto at4A4791;
    enter(c, esp, 0xBF6713u, 0x4A4791u);  // LIBCRT_unmatched_00bf6713
at4A4791:
    edx = memory<u32>(ebx + 0x10);
    ebx = memory<u32>(esp + 0x68);
    memory<u8>(edx + 0x20) = u8(1);
    if (esi != memory<u32>(ebx + 4)) goto at4A47A6;
    enter(c, esp, 0xBF6713u, 0x4A47A6u);  // LIBCRT_unmatched_00bf6713
at4A47A6:
    eax = memory<u32>(esi + 8);
    memory<u32>(eax + 0x10) = 0;
    if (esi != memory<u32>(ebx + 4)) goto at4A47BA;
    enter(c, esp, 0xBF6713u, 0x4A47BAu);  // LIBCRT_unmatched_00bf6713
at4A47BA:
    ecx = memory<u32>(esi + 8);
    ebp = 1;
    push(c, 0xE4u);
    memory<u32>(ecx + 0x14) = ebp;
    enter(c, esp, 0xBF681Bu, 0x4A47CFu);  // operator_new_00bf681b
    edi = eax;
    esp += 4;
    memory<u32>(esp + 0x14) = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x60) = ebp;
    if (zero) goto at4A480B;
    if (esi != memory<u32>(ebx + 4)) goto at4A47EA;
    enter(c, esp, 0xBF6713u, 0x4A47EAu);  // LIBCRT_unmatched_00bf6713
at4A47EA:
    edx = memory<u32>(esp + 0x70);
    eax = memory<u32>(esp + 0x6C);
    ecx = memory<u32>(esi + 8);
    push(c, edx);
    edx = memory<u32>(esp + 0x14);
    push(c, eax);
    eax = memory<u32>(edx + 8);
    push(c, ecx);
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x4A0410u, 0x4A4807u);  // Unknown_VtCE66E0_Construct_004a0410
    edi = eax;
    goto at4A480D;
at4A480B:
    edi = 0;
at4A480D:
    { const u32 left = esi, right = memory<u32>(ebx + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x60) = 0xFFFFFFFFu;
    if (!zero) goto at4A481F;
    enter(c, esp, 0xBF6713u, 0x4A481Fu);  // LIBCRT_unmatched_00bf6713
at4A481F:
    eax = memory<u32>(esi + 8);
    ecx = memory<u32>(eax);
    if (ecx == 0) goto at4A482C;
    eax = ecx;
    goto at4A482F;
at4A482C:
    eax = memory<u32>(eax + 8);
at4A482F:
    if (eax == 0) goto at4A483E;
    eax += 0x1E4u;
    memory<u32>(esp + 0x28) = eax;
    goto at4A4846;
at4A483E:
    memory<u32>(esp + 0x28) = 0;
at4A4846:
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = memory<u32>(esp + 0x14);
    edx = esp + 0x50;
    push(c, edx);
    ecx += 0x28u;
    memory<u32>(esp + 0x34) = edi;
    enter(c, esp, 0x4926A0u, 0x4A4860u);  // STL_Tree_InsertEqual_004926A0
at4A4860:
    ebx = memory<u32>(esp + 0x68);
at4A4864:
    if (esi != memory<u32>(ebx + 4)) goto at4A486E;
    enter(c, esp, 0xBF6713u, 0x4A486Eu);  // LIBCRT_unmatched_00bf6713
at4A486E:
    esi = memory<u32>(esi);
    edi = memory<u32>(esp + 0x68);
    ebp = memory<u32>(esp + 0x10);
    goto at4A4566;
at4A487D:
    eax = memory<u32>(ebp + 4);
    memory<u32>(eax + 0x18) += 0xFFFFFFFFu;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2210u), 0x4A488Bu);
    ecx = memory<u32>(esp + 0x58);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x54u;
    c.esp = esp + 0x10; return;
}

// 4A48D0
void function_4A48D0(Object_1* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Object_3& local2 = argumentObject<Object_3>(2);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 4) : 0u;
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            if (arg1 < u32(value_8 - value_4 >> 4)) {
                const s32 value_42 = self->field_4;
                const s32 value2 = s32(arg1 * 16) + value_42;
                Object_2 local{};
                local.field_4 = value_42;
                exe::function_49CD60(self, &local, self, value2, self, value_8);
            }
        }
    }
    else {
        const s32 value3 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        const s32 value_82 = self->field_8;
        exe::STL_Vector_InsertN_VectorElements(self, self, value_82, s32(arg1) - value3, &local2);
    }
    const s32 value_43 = local2.field_4;
    if (value_43 != 0) exe::free(value_43);
}

x32::Rep rows[] = {
    {0x4A4520, "auto_ships", "LandingTroopManager_LaunchTroops", enter_4A4520},
    {0x4A48D0, "auto_ships", "function_4A48D0", GAME_MEMBER(function_4A48D0)},
};
extern "C" const x32::Fn k3a_004A48D0 = GAME_MEMBER(function_4A48D0); extern "C" void k3_004A48D0(x32::Cpu& c) { k3a_004A48D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
