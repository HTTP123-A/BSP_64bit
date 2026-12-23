// own/auto_lanef/crt.cpp - lane F 17.12: exe functions that had NO row (the translated exe code ran), in their plain form (autocpp/plain.py,
// written from the machine code). Step 1 of removing the guest layer; readable rewrites come later. One row per function, module lanef_plain;
// a row is switched on by its own line ADDR:lanef_plain=1 in replace.ini only after the fault-sim judge rated it equal.
#include "own/auto/plain_support.h"

namespace game::lanef_plain_crt {
namespace {
using x32::Cpu;
// BF55BE operator_new
void enter_BF55BE(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    { leaveTo(c, entry, 0xBF681Bu); return; }  // operator_new_00bf681b
}

// BF5879 __Getctype
void enter_BF5879(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    word4 = esi;
    enter(c, entry - 4, 0xC047C3u, 0xBF587Fu);
    eax = memory<u32>(eax + 4);
    esi = arg1;
    memory<u32>(esi) = eax;
    enter(c, entry - 4, 0xC04777u, 0xBF588Du);
    word8 = 2;
    wordC = 0x100u;
    memory<u32>(esi + 4) = eax;
    enter(c, entry - 0xC, 0xC0485Au, 0xBF589Cu);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = wordC;
    ecx = word8;
    memory<u32>(esi + 8) = eax;
    if (zero) goto atBF58C4;
    word8 = 0x200u;
    enter(c, entry - 8, 0xC0437Au, 0xBF58AFu);
    wordC = eax;
    word10 = memory<u32>(esi + 8);
    enter(c, entry - 0x10, 0xBF7680u, 0xBF58B8u);  // _memcpy
    memory<u32>(esi + 0xC) = 1;
    goto atBF58D0;
atBF58C4:
    enter(c, entry - 4, 0xC0437Au, 0xBF58C9u);
    memory<u32>(esi + 0xC) &= 0;
    memory<u32>(esi + 8) = eax;
atBF58D0:
    eax = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

// BF65AC _free
void enter_BF65AC(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    { leaveTo(c, entry, 0xBF9DC8u); return; }  // _free_00bf9dc8
}

// BF65BB __invoke_watson
void enter_BF65BB(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, negative = false, overflow = false, parity = false, less = false;
    push(c, ebp);
    ebp = esp - 0x2A8;
    esp -= 0x328u;
    eax = memory<u32>(0xE15590u);
    { const u32 result = u32(eax ^ ebp); eax = result; carry = false; zero = result == 0; negative = s32(result) < 0; overflow = false; parity = even(result); less = s32(result) < 0; }
    memory<u32>(ebp + 0x2A4) = eax;
    push(c, esi);
    memory<u32>(ebp + 0x88) = eax;
    memory<u32>(ebp + 0x84) = ecx;
    memory<u32>(ebp + 0x80) = edx;
    memory<u32>(ebp + 0x7C) = ebx;
    memory<u32>(ebp + 0x78) = esi;
    memory<u32>(ebp + 0x74) = edi;
    memory<u16>(ebp + 0xA0) = u16(0x2Bu);
    memory<u16>(ebp + 0x94) = u16(0x23u);
    memory<u16>(ebp + 0x70) = u16(0x2Bu);
    memory<u16>(ebp + 0x6C) = u16(0x2Bu);
    memory<u16>(ebp + 0x68) = u16(0x53u);
    memory<u16>(ebp + 0x64) = u16(0x2Bu);
    push(c, 0x202u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7 | u32(overflow) << 11);
    memory<u32>(ebp + 0x98) = pop(c);
    esi = memory<u32>(ebp + 0x2AC);
    eax = ebp + 0x2AC;
    memory<u32>(ebp + 0x9C) = eax;
    memory<u32>(ebp - 0x28) = 0x10001u;
    memory<u32>(ebp + 0x90) = esi;
    eax = memory<u32>(eax - 4);
    push(c, 0x50u);
    memory<u32>(ebp + 0x8C) = eax;
    eax = ebp - 0x80;
    push(c, 0);
    push(c, eax);
    enter(c, esp, 0xBF79F0u, 0xBF664Cu);  // _memset
    eax = ebp - 0x80;
    memory<u32>(ebp - 0x30) = eax;
    eax = ebp - 0x28;
    esp += 0xCu;
    memory<u32>(ebp - 0x80) = 0xC000000Du;
    memory<u32>(ebp - 0x74) = esi;
    memory<u32>(ebp - 0x2C) = eax;
    enter(c, esp, memory<u32>(0xCE2108u), 0xBF666Bu);
    push(c, 0);
    esi = eax;
    enter(c, esp, memory<u32>(0xCE222Cu), 0xBF6675u);
    eax = ebp - 0x30;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE210Cu), 0xBF667Fu);
    if (eax != 0) goto atBF668F;
    if (esi != 0) goto atBF668F;
    push(c, 2);
    enter(c, esp, 0xC04EF3u, 0xBF668Eu);  // Crt_ClearDebuggerHookState
    ecx = pop(c);
atBF668F:
    push(c, 0xC000000Du);
    enter(c, esp, memory<u32>(0xCE2228u), 0xBF669Au);
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2224u), 0xBF66A1u);
    ecx = memory<u32>(ebp + 0x2A4);
    ecx ^= ebp;
    esi = pop(c);
    enter(c, esp, 0xBFE120u, 0xBF66AFu);  // __security_check_cookie
    ebp += 0x2A8u;
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// BF6802 bad_alloc
void enter_BF6802(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    word8 = 1;
    wordC = 0xE154B4u;
    esi = ecx;
    enter(c, entry - 0xC, 0xBF638Eu, 0xBF6811u);  // exception_00bf638e
    memory<u32>(esi) = 0xD6923Cu;
    eax = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

// BF681B operator_new_00bf681b
void enter_BF681B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18);
    word4 = ebp;
    ebp = (entry - 4);
    goto atBF6830;
atBF6823:
    word14 = arg1;
    enter(c, entry - 0x14, 0xC055B1u, 0xBF682Bu);  // __callnewh
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = word14;
    if (zero) goto atBF683F;
atBF6830:
    word14 = arg1;
    enter(c, entry - 0x14, 0xBF9F1Au, 0xBF6838u);  // _malloc
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = word14;
    if (zero) goto atBF6823;
    ebp = word4;
    c.esp = entry + 4; return;
atBF683F:
    { const u8 result = u8(memory<u8>(0x109DD74u) & 1); zero = result == 0; }
    esi = 0x109DD68u;
    if (!zero) goto atBF6866;
    memory<u32>(0x109DD74u) |= 1;
    ecx = esi;
    enter(c, entry - 0x10, 0xBF6802u, 0xBF685Bu);  // bad_alloc
    word14 = 0xCE1122u;
    enter(c, entry - 0x14, 0xBF6FF5u, 0xBF6865u);
    ecx = word14;
atBF6866:
    word14 = esi;
    ecx = entry - 0x10;
    enter(c, entry - 0x14, 0xBF63A6u, 0xBF686Fu);  // exception_00bf63a6
    word14 = 0xE03CC0u;
    eax = entry - 0x10;
    word18 = eax;
    word10 = 0xD6923Cu;
    enter(c, entry - 0x18, 0xBF6885u, 0xBF6884u);
    x32::trap(c, 0xBF6884u); return;
}

// BF6989 _free_00bf6989
void enter_BF6989(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    goto atBF6989;
atBF65AC:
    { leaveTo(c, entry, 0xBF9DC8u); return; }  // _free_00bf9dc8
atBF6989:
    goto atBF65AC;
}

// BF6AA6 _CallMemberFunction0
void enter_BF6AA6(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &returnAddress = memory<u32>(entry);
    eax = returnAddress;
    ecx = arg1;
    eax = u32(_InterlockedExchange(&memory<WinLong>(entry + 8), WinLong(eax)));
    { leaveTo(c, entry + 8, eax); return; }
}

// BF704D LIBCRT_sqrt_worker
void enter_BF704D(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    word4 = edx;
    part<u16>(word4, 0) = c.cw;
    eax = arg2;
    if (zero) goto atBF70A9;
    if (part<u16>(word4, 0) == 0x27Fu) goto atBF7065;
    enter(c, entry - 4, 0xC083A5u, 0xBF7065u);  // CRT_X87_PrepareControlWord
atBF7065:
    if ((eax & 0x80000000u) != 0) goto atBF708B;
    fpu[0] = fpu.root(fpu[0]);
atBF706E:
    if (memory<u32>(0x109DD78u) != 0) { leaveTo(c, entry - 4, 0xC0842Eu); return; }  // CRT_X87_RestoreControlTail
    edx = 5;
    ecx = 0xE154E0u;
    goto atC0843B;
atBF708B:
    if ((eax & 0x7FF00000u) != 0) goto atBF70BE;
    if ((eax & 0xFFFFFu) != 0) goto atBF70BE;
    if (arg1 != 0) goto atBF70BE;
    goto atBF706E;
atBF70A2:
    enter(c, entry - 4, 0xC083BCu, 0xBF70A7u);  // LIBCRT_unmatched_00c083bc
    goto atBF70CB;
atBF70A9:
    if ((eax & 0xFFFFFu) != 0) goto atBF70A2;
    if (arg1 != 0) goto atBF70A2;
    eax &= 0x80000000u;
    if (eax == 0) goto atBF706E;
atBF70BE:
     fpu.drop();
    fpu.push(x32::ld80(0xE15C70u));
    eax = 1;
atBF70CB:
    if (memory<u32>(0x109DD78u) != 0) { leaveTo(c, entry - 4, 0xC0842Eu); return; }  // CRT_X87_RestoreControlTail
    edx = 5;
    ecx = 0xE154E0u;
    enter(c, entry - 4, 0xC08347u, 0xBF70E8u);  // __startOneArgErrorHandling
    edx = word4;
    c.esp = entry + 4; return;
atC0843B:
    setWord(eax, part<u16>(word4, 0));
    if (u16(eax) == 0x27Fu) goto atC08463;
    setWord(eax, u16(eax) & 0x20u);
    if (u16(eax) == 0) goto atC08460;
    setWord(eax, fpu.status());
    setWord(eax, u16(eax) & 0x20u);
    if (u16(eax) == 0) goto atC08460;
    eax = 8;
    enter(c, entry - 4, 0xC08347u, 0xC0845Eu);  // __startOneArgErrorHandling
    edx = word4;
    c.esp = entry + 4; return;
atC08460:
    c.cw = part<u16>(word4, 0);
atC08463:
    edx = word4;
    c.esp = entry + 4; return;
}

// BF7EB7 ___ascii_stricmp
void enter_BF7EB7(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    edx = arg2;
    word4 = esi;
    esi = arg1;
    word8 = edi;
atBF7EC1:
    eax = memory<u8>(esi);
    ecx = eax - 0x41;
    ++esi;
    if (ecx > 0x19u) goto atBF7ED0;
    eax += 0x20u;
atBF7ED0:
    ecx = memory<u8>(edx);
    edi = ecx - 0x41;
    ++edx;
    if (edi > 0x19u) goto atBF7EDF;
    ecx += 0x20u;
atBF7EDF:
    if (eax == 0) goto atBF7EE7;
    if (eax == ecx) goto atBF7EC1;
atBF7EE7:
    edi = word8;
    eax -= ecx;
    esi = word4;
    c.esp = entry + 4; return;
}

// BF838E _fopen
void enter_BF838E(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC);
    word4 = 0x40u;
    word8 = arg2;
    wordC = arg1;
    enter(c, entry - 0xC, 0xBF82CAu, 0xBF839Du);
    c.esp = entry + 4; return;
}

// BF9886 __time64
void enter_BF9886(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp;
    u32& esp = c.esp;
    bool carry = false;
    push(c, ebp);
    ebp = esp;
    push(c, ecx);
    push(c, ecx);
    eax = ebp - 8;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2100u), 0xBF9895u);
    eax = memory<u32>(ebp - 8);
    ecx = memory<u32>(ebp - 4);
    push(c, 0);
    { const u32 left = eax, right = 0x2AC18000u, result = u32(left + right); eax = result; carry = result < left; }
    push(c, 0x989680u);
    ecx = ecx + 0xFE624E21u + u32(carry);
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0xC113A0u, 0xBF98B4u);
    ecx = memory<u32>(ebp + 8);
    if (ecx == 0) goto atBF98C0;
    memory<u32>(ecx) = eax;
    memory<u32>(ecx + 4) = edx;
atBF98C0:
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// BF9DC8 _free_00bf9dc8
void enter_BF9DC8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi;
    u32& esp = c.esp;
    push(c, 0xCu);
    push(c, 0xE02DF0u);
    enter(c, esp, 0xC07C00u, 0xBF9DD4u);
    esi = memory<u32>(ebp + 8);
    if (esi == 0) goto atBF9E50;
    if (memory<u32>(0x109ED7Cu) != 3) goto atBF9E27;
    push(c, 4);
    enter(c, esp, 0xC11C21u, 0xBF9DEBu);
    ecx = pop(c);
    memory<u32>(ebp - 4) &= 0;
    push(c, esi);
    enter(c, esp, 0xC11D3Du, 0xBF9DF6u);
    ecx = pop(c);
    memory<u32>(ebp - 0x1C) = eax;
    if (eax == 0) goto atBF9E07;
    push(c, esi);
    push(c, eax);
    enter(c, esp, 0xC11D68u, 0xBF9E05u);  // ___sbh_free_block
    ecx = pop(c);
    ecx = pop(c);
atBF9E07:
    memory<u32>(ebp - 4) = 0xFFFFFFFEu;
    enter(c, esp, 0xBF9E1Eu, 0xBF9E13u);  // LIBCRT_Free_UnlockLock4_00bf9e1e
    if (memory<u32>(ebp - 0x1C) != 0) goto atBF9E50;
    push(c, memory<u32>(ebp + 8));
    goto atBF9E28;
atBF9E27:
    push(c, esi);
atBF9E28:
    push(c, 0);
    push(c, memory<u32>(0x109E1BCu));
    enter(c, esp, memory<u32>(0xCE20FCu), 0xBF9E36u);
    if (eax != 0) goto atBF9E50;
    enter(c, esp, 0xBFFB8Bu, 0xBF9E3Fu);  // LIBCRT_unmatched_00bffb8b
    esi = eax;
    enter(c, esp, memory<u32>(0xCE2258u), 0xBF9E47u);
    push(c, eax);
    enter(c, esp, 0xBFFB50u, 0xBF9E4Du);  // LIBCRT_MapOsErrorToErrno_00bffb50
    memory<u32>(esi) = eax;
    ecx = pop(c);
atBF9E50:
    enter(c, esp, 0xC07C45u, 0xBF9E55u);  // __SEH_epilog4
    c.esp = esp + 4; return;
}

// BF9E1E LIBCRT_Free_UnlockLock4_00bf9e1e
void enter_BF9E1E(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 4;
    enter(c, entry - 4, 0xC11B31u, 0xBF9E25u);  // __unlock
    ecx = word4;
    c.esp = entry + 4; return;
}

// BF9F1A _malloc
void enter_BF9F1A(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebp;
    ebp = arg1;
    if (ebp > 0xFFFFFFE0u) goto atBF9FC7;
    word8 = ebx;
    ebx = memory<u32>(0xCE20F8u);
    wordC = esi;
    word10 = edi;
atBF9F31:
    esi = 0;
    { const u32 left = memory<u32>(0x109E1BCu), right = esi, result = u32(left - right); zero = result == 0; }
    edi = ebp;
    if (!zero) goto atBF9F55;
    enter(c, entry - 0x10, 0xC05B68u, 0xBF9F42u);
    word14 = 0x1Eu;
    enter(c, entry - 0x14, 0xC059A8u, 0xBF9F49u);
    word18 = 0xFFu;
    enter(c, entry - 0x18, 0xBFBA53u, 0xBF9F53u);
    ecx = word18;
    ecx = word14;
atBF9F55:
    eax = memory<u32>(0x109ED7Cu);
    if (eax != 1) goto atBF9F6D;
    if (ebp == esi) goto atBF9F67;
    eax = ebp;
    goto atBF9F6A;
atBF9F67:
    eax = 0;
    ++eax;
atBF9F6A:
    word14 = eax;
    goto atBF9F8B;
atBF9F6D:
    if (eax != 3) goto atBF9F7D;
    word14 = ebp;
    enter(c, entry - 0x14, 0xBF9E56u, 0xBF9F78u);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    ecx = word14;
    if (!zero) goto atBF9F94;
atBF9F7D:
    if (ebp != esi) goto atBF9F84;
    edi = 0;
    ++edi;
atBF9F84:
    edi += 0xFu;
    edi &= 0xFFFFFFF0u;
    word14 = edi;
atBF9F8B:
    word18 = esi;
    word1C = memory<u32>(0x109E1BCu);
    enter(c, entry - 0x1C, ebx, 0xBF9F94u);
atBF9F94:
    esi = eax;
    if (esi != 0) goto atBF9FC0;
    { const u32 left = memory<u32>(0x109E314u), right = eax, result = u32(left - right); zero = result == 0; }
    word14 = 0xCu;
    edi = word14;
    if (zero) goto atBF9FB2;
    word14 = ebp;
    enter(c, entry - 0x14, 0xC055B1u, 0xBF9FABu);  // __callnewh
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = word14;
    if (!zero) goto atBF9F31;
    goto atBF9FB9;
atBF9FB2:
    enter(c, entry - 0x10, 0xBFFB8Bu, 0xBF9FB7u);  // LIBCRT_unmatched_00bffb8b
    memory<u32>(eax) = edi;
atBF9FB9:
    enter(c, entry - 0x10, 0xBFFB8Bu, 0xBF9FBEu);  // LIBCRT_unmatched_00bffb8b
    memory<u32>(eax) = edi;
atBF9FC0:
    edi = word10;
    eax = esi;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 4; return;
atBF9FC7:
    word8 = ebp;
    enter(c, entry - 8, 0xC055B1u, 0xBF9FCDu);  // __callnewh
    ecx = word8;
    enter(c, entry - 4, 0xBFFB8Bu, 0xBF9FD3u);  // LIBCRT_unmatched_00bffb8b
    memory<u32>(eax) = 0xCu;
    eax = 0;
    ebp = word4;
    c.esp = entry + 4; return;
}

// BFA52F __fpclass
void enter_BFA52F(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp;
    const Fpu fpu{c};
    bool carry = false, zero = false, parity = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC);
    word4 = ebp;
    ebp = (entry - 4);
    eax = memory<u32>(entry + 0xA);
    ecx = 0x7FF0u;
    edx = eax;
    edx &= ecx;
    if (u16(edx) != u16(ecx)) goto atBFA570;
    fpu.push(memory<double>(entry + 4));
    word8 = ecx;
    wordC = ecx;
    memory<double>(entry - 0xC) = fpu.pop();
    enter(c, entry - 0xC, 0xC12F3Eu, 0xBFA550u);  // __sptype
    { const u32 left = eax, right = 1, result = u32(left - right); eax = result; zero = result == 0; }
    ecx = wordC;
    ecx = word8;
    if (zero) goto atBFA569;
    --eax;
    if (eax == 0) goto atBFA564;
    --eax;
    if (eax == 0) goto atBFA560;
    eax = 0;
    ++eax;
    ebp = word4;
    c.esp = entry + 4; return;
atBFA560:
    word8 = 2;
    goto atBFA566;
atBFA564:
    word8 = 4;
atBFA566:
    eax = word8;
    ebp = word4;
    c.esp = entry + 4; return;
atBFA569:
    eax = 0x200u;
    ebp = word4;
    c.esp = entry + 4; return;
atBFA570:
    eax &= 0x8000u;
    { const u16 result = u16(u16(edx)); zero = result == 0; }
    ecx = eax;
    if (!zero) goto atBFA599;
    if ((arg2 & 0xFFFFFu) != 0) goto atBFA58B;
    if (arg1 == 0) goto atBFA599;
atBFA58B:
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= 0xFFFFFF90u;
    eax += 0x80u;
    ebp = word4;
    c.esp = entry + 4; return;
atBFA599:
    fpu.push(0.0);
    fpu.compare(fpu[0], memory<double>(entry + 4)); fpu.drop();
    setWord(eax, fpu.status());
    { const u8 result = u8(high(eax) & 0x44u); parity = even(result); }
    eax = ecx;
    if (parity) goto atBFA5B3;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= 0xFFFFFFE0u;
    eax += 0x40u;
    ebp = word4;
    c.esp = entry + 4; return;
atBFA5B3:
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= 0xFFFFFF08u;
    eax += 0x100u;
    ebp = word4;
    c.esp = entry + 4; return;
}

// BFB483 LIBCRT_unmatched_00bfb483
void enter_BFB483(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = arg4;
    word8 = arg3;
    wordC = arg2;
    word10 = 0xFFFFFFFFu;
    word14 = arg1;
    enter(c, entry - 0x14, 0xBFB3EDu, 0xBFB49Au);
    c.esp = entry + 4; return;
}

// BFBAB2 __get_osplatform
void enter_BFBAB2(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    ecx = arg1;
    word4 = esi;
    esi = 0;
    if (ecx != esi) goto atBFBADA;
atBFBABD:
    enter(c, entry - 4, 0xBFFB8Bu, 0xBFBAC2u);  // LIBCRT_unmatched_00bffb8b
    word8 = esi;
    wordC = esi;
    word10 = esi;
    word14 = esi;
    word18 = esi;
    memory<u32>(eax) = 0x16u;
    enter(c, entry - 0x18, 0xBF66EFu, 0xBFBAD2u);
    word8 = 0x16u;
    eax = word8;
    esi = word4;
    c.esp = entry + 4; return;
atBFBADA:
    eax = memory<u32>(0x109DD84u);
    if (eax == esi) goto atBFBABD;
    memory<u32>(ecx) = eax;
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
}

// BFBB61 __get_winmajor
void enter_BFBB61(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    eax = arg1;
    word4 = esi;
    esi = 0;
    if (eax != esi) goto atBFBB89;
atBFBB6C:
    enter(c, entry - 4, 0xBFFB8Bu, 0xBFBB71u);  // LIBCRT_unmatched_00bffb8b
    word8 = esi;
    wordC = esi;
    word10 = esi;
    word14 = esi;
    word18 = esi;
    memory<u32>(eax) = 0x16u;
    enter(c, entry - 0x18, 0xBF66EFu, 0xBFBB81u);
    word8 = 0x16u;
    eax = word8;
    esi = word4;
    c.esp = entry + 4; return;
atBFBB89:
    if (memory<u32>(0x109DD84u) == esi) goto atBFBB6C;
    ecx = memory<u32>(0x109DD90u);
    memory<u32>(eax) = ecx;
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
}

// BFC290 swap
void enter_BFC290(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    word4 = esi;
    esi = edx;
    if (zero) goto atBFC2B6;
    if (esi == 0) goto atBFC2B6;
    word8 = ebx;
atBFC2A0:
    setLow(ebx, memory<u8>(ecx));
    setLow(edx, memory<u8>(eax));
    memory<u8>(eax) = u8(u8(ebx));
    esi -= 1;
    memory<u8>(ecx) = u8(u8(edx));
    eax += 1;
    ecx += 1;
    if (esi != 0) goto atBFC2A0;
    ebx = word8;
atBFC2B6:
    esi = word4;
    c.esp = entry + 4; return;
}

// BFC2C0 shortsort
void enter_BFC2C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    ecx = arg1;
    word4 = ebp;
    ebp = arg2;
    if (ebp <= ecx) goto atBFC345;
    word8 = ebx;
    ebx = arg3;
    wordC = esi;
    eax = ecx + ebx;
    word10 = edi;
    arg2 = eax;
    goto atBFC2E0;
atBFC2E0:
    esi = arg2;
    { const u32 left = esi, right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = ecx;
    if (!carry && !zero) goto atBFC309;
    ebx = ebx;
atBFC2F0:
    word14 = edi;
    word18 = esi;
    enter(c, entry - 0x18, arg4, 0xBFC2F6u);
    if (s32(eax) <= 0) goto atBFC2FF;
    edi = esi;
atBFC2FF:
    esi += ebx;
    if (esi <= ebp) goto atBFC2F0;
    ecx = arg1;
atBFC309:
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    esi = ebx;
    eax = ebp;
    if (zero) goto atBFC33C;
    if (ebx == 0) goto atBFC33C;
    ecx = edi;
    ecx -= ebp;
atBFC320:
    setLow(ebx, memory<u8>(eax));
    setLow(edx, memory<u8>(ecx + eax));
    memory<u8>(ecx + eax) = u8(u8(ebx));
    esi -= 1;
    memory<u8>(eax) = u8(u8(edx));
    eax += 1;
    if (esi != 0) goto atBFC320;
    ebx = arg3;
    ecx = arg1;
atBFC33C:
    ebp -= ebx;
    if (ebp > ecx) goto atBFC2E0;
    edi = word10;
    esi = wordC;
    ebx = word8;
atBFC345:
    ebp = word4;
    c.esp = entry + 4; return;
}

// BFCE5E _flushall
void enter_BFCE5E(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 1;
    enter(c, entry - 4, 0xBFCD31u, 0xBFCE65u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// BFD2C7 _clock
void enter_BFD2C7(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false;
    push(c, ebp);
    ebp = esp;
    push(c, ecx);
    push(c, ecx);
    push(c, edi);
    eax = ebp - 8;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2100u), 0xBFD2D7u);
    push(c, 1);
    push(c, 0);
    push(c, 0);
    push(c, memory<u32>(ebp - 4));
    enter(c, esp, 0xBF7DF0u, 0xBFD2E5u);
    { const u32 left = eax, right = memory<u32>(0x109DDD8u), result = u32(left - right); eax = result; carry = left < right; }
    ecx = memory<u32>(ebp - 8);
    edx = edx - memory<u32>(0x109DDDCu) - u32(carry);
    edi = 0;
    push(c, edi);
    { const u32 left = eax, right = ecx, result = u32(left + right); eax = result; carry = result < left; }
    push(c, 0x2710u);
    edx = edx + edi + u32(carry);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xC113A0u, 0xBFD307u);
    edi = pop(c);
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// BFDCEC LIBCRT_unmatched_00bfdcec
void enter_BFDCEC(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, 0x10u);
    push(c, 0xE03058u);
    enter(c, esp, 0xC07C00u, 0xBFDCF8u);
    ebx = memory<u32>(ebp + 8);
    if (ebx != 0) goto atBFDD0D;
    push(c, memory<u32>(ebp + 0xC));
    enter(c, esp, 0xBF9F1Au, 0xBFDD07u);  // _malloc
    ecx = pop(c);
    goto atBFDED9;
atBFDD0D:
    esi = memory<u32>(ebp + 0xC);
    if (esi != 0) goto atBFDD20;
    push(c, ebx);
    enter(c, esp, 0xBF9DC8u, 0xBFDD1Au);  // _free_00bf9dc8
    ecx = pop(c);
    goto atBFDED7;
atBFDD20:
    if (memory<u32>(0x109ED7Cu) != 3) goto atBFDEC0;
atBFDD2D:
    edi = 0;
    memory<u32>(ebp - 0x1C) = edi;
    if (esi > 0xFFFFFFE0u) goto atBFDEC5;
    push(c, 4);
    enter(c, esp, 0xC11C21u, 0xBFDD42u);
    ecx = pop(c);
    memory<u32>(ebp - 4) = edi;
    push(c, ebx);
    enter(c, esp, 0xC11D3Du, 0xBFDD4Cu);
    ecx = pop(c);
    memory<u32>(ebp - 0x20) = eax;
    if (eax == edi) goto atBFDDF6;
    if (esi > memory<u32>(0x109ED6Cu)) goto atBFDDA9;
    push(c, esi);
    push(c, ebx);
    push(c, eax);
    enter(c, esp, 0xC12232u, 0xBFDD68u);
    esp += 0xCu;
    if (eax == 0) goto atBFDD74;
    memory<u32>(ebp - 0x1C) = ebx;
    goto atBFDDA9;
atBFDD74:
    push(c, esi);
    enter(c, esp, 0xC12968u, 0xBFDD7Au);  // ___sbh_alloc_block
    ecx = pop(c);
    memory<u32>(ebp - 0x1C) = eax;
    if (eax == edi) goto atBFDDA9;
    eax = memory<u32>(ebx - 4);
    --eax;
    if (eax < esi) goto atBFDD8C;
    eax = esi;
atBFDD8C:
    push(c, eax);
    push(c, ebx);
    push(c, memory<u32>(ebp - 0x1C));
    enter(c, esp, 0xBF7680u, 0xBFDD96u);  // _memcpy
    push(c, ebx);
    enter(c, esp, 0xC11D3Du, 0xBFDD9Cu);
    memory<u32>(ebp - 0x20) = eax;
    push(c, ebx);
    push(c, eax);
    enter(c, esp, 0xC11D68u, 0xBFDDA6u);  // ___sbh_free_block
    esp += 0x18u;
atBFDDA9:
    if (memory<u32>(ebp - 0x1C) != edi) goto atBFDDF6;
    if (esi != edi) goto atBFDDB8;
    esi = 0;
    ++esi;
    memory<u32>(ebp + 0xC) = esi;
atBFDDB8:
    esi += 0xFu;
    esi &= 0xFFFFFFF0u;
    memory<u32>(ebp + 0xC) = esi;
    push(c, esi);
    push(c, edi);
    push(c, memory<u32>(0x109E1BCu));
    enter(c, esp, memory<u32>(0xCE20F8u), 0xBFDDCFu);
    memory<u32>(ebp - 0x1C) = eax;
    if (eax == edi) goto atBFDDF6;
    eax = memory<u32>(ebx - 4);
    --eax;
    if (eax < esi) goto atBFDDE0;
    eax = esi;
atBFDDE0:
    push(c, eax);
    push(c, ebx);
    push(c, memory<u32>(ebp - 0x1C));
    enter(c, esp, 0xBF7680u, 0xBFDDEAu);  // _memcpy
    push(c, ebx);
    push(c, memory<u32>(ebp - 0x20));
    enter(c, esp, 0xC11D68u, 0xBFDDF3u);  // ___sbh_free_block
    esp += 0x14u;
atBFDDF6:
    memory<u32>(ebp - 4) = 0xFFFFFFFEu;
    enter(c, esp, 0xBFDE30u, 0xBFDE02u);
    if (memory<u32>(ebp - 0x20) != 0) goto atBFDE39;
    if (esi != 0) goto atBFDE0D;
    ++esi;
atBFDE0D:
    esi += 0xFu;
    esi &= 0xFFFFFFF0u;
    memory<u32>(ebp + 0xC) = esi;
    push(c, esi);
    push(c, ebx);
    push(c, 0);
    push(c, memory<u32>(0x109E1BCu));
    enter(c, esp, memory<u32>(0xCE20E0u), 0xBFDE26u);
    edi = eax;
    goto atBFDE3C;
atBFDE39:
    edi = memory<u32>(ebp - 0x1C);
atBFDE3C:
    if (edi != 0) goto atBFDF03;
    if (memory<u32>(0x109E314u) == edi) goto atBFDE78;
    push(c, esi);
    enter(c, esp, 0xC055B1u, 0xBFDE52u);  // __callnewh
    ecx = pop(c);
    if (eax != 0) goto atBFDD2D;
    enter(c, esp, 0xBFFB8Bu, 0xBFDE60u);  // LIBCRT_unmatched_00bffb8b
    if (memory<u32>(ebp - 0x20) != edi) goto atBFDED1;
atBFDE65:
    esi = eax;
    enter(c, esp, memory<u32>(0xCE2258u), 0xBFDE6Du);
    push(c, eax);
    enter(c, esp, 0xBFFB50u, 0xBFDE73u);  // LIBCRT_MapOsErrorToErrno_00bffb50
    ecx = pop(c);
    memory<u32>(esi) = eax;
    goto atBFDED7;
atBFDE78:
    if (edi != 0) goto atBFDF03;
    enter(c, esp, 0xBFFB8Bu, 0xBFDE85u);  // LIBCRT_unmatched_00bffb8b
    if (memory<u32>(ebp - 0x20) == edi) goto atBFDEF2;
    memory<u32>(eax) = 0xCu;
    goto atBFDF03;
atBFDE92:
    if (esi != 0) goto atBFDE97;
    ++esi;
atBFDE97:
    push(c, esi);
    push(c, ebx);
    push(c, 0);
    push(c, memory<u32>(0x109E1BCu));
    enter(c, esp, memory<u32>(0xCE20E0u), 0xBFDEA7u);
    edi = eax;
    if (edi != 0) goto atBFDF03;
    if (memory<u32>(0x109E314u) == eax) goto atBFDEE9;
    push(c, esi);
    enter(c, esp, 0xC055B1u, 0xBFDEBBu);  // __callnewh
    ecx = pop(c);
    if (eax == 0) goto atBFDEDF;
atBFDEC0:
    if (esi <= 0xFFFFFFE0u) goto atBFDE92;
atBFDEC5:
    push(c, esi);
    enter(c, esp, 0xC055B1u, 0xBFDECBu);  // __callnewh
    ecx = pop(c);
    enter(c, esp, 0xBFFB8Bu, 0xBFDED1u);  // LIBCRT_unmatched_00bffb8b
atBFDED1:
    memory<u32>(eax) = 0xCu;
atBFDED7:
    eax = 0;
atBFDED9:
    enter(c, esp, 0xC07C45u, 0xBFDEDEu);  // __SEH_epilog4
    c.esp = esp + 4; return;
atBFDEDF:
    enter(c, esp, 0xBFFB8Bu, 0xBFDEE4u);  // LIBCRT_unmatched_00bffb8b
    goto atBFDE65;
atBFDEE9:
    if (edi != 0) goto atBFDF03;
    enter(c, esp, 0xBFFB8Bu, 0xBFDEF2u);  // LIBCRT_unmatched_00bffb8b
atBFDEF2:
    esi = eax;
    enter(c, esp, memory<u32>(0xCE2258u), 0xBFDEFAu);
    push(c, eax);
    enter(c, esp, 0xBFFB50u, 0xBFDF00u);  // LIBCRT_MapOsErrorToErrno_00bffb50
    memory<u32>(esi) = eax;
    ecx = pop(c);
atBFDF03:
    eax = edi;
    goto atBFDED9;
}

// BFED32 BSP_CRT_X87_ClassifyPowerExponent
void enter_BFED32(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = std::nearbyint(fpu[0]);
    fpu.compare(fpu[0], fpu[1]); fpu.drop();
    setLow(ecx, 0);
    setWord(eax, fpu.status());
    { const u32 bits = high(eax); zero = (bits & 0x40) != 0; }
    if (!zero) goto atBFED57;
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xE15850u));
    setLow(ecx, u8(ecx) + 1);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = std::nearbyint(fpu[0]);
    fpu.compare(fpu[0], fpu[1]); fpu.drop(); fpu.drop();
    setWord(eax, fpu.status());
    { const u32 bits = high(eax); zero = (bits & 0x40) != 0; }
    if (!zero) goto atBFED56;
    setLow(ecx, u8(ecx) + 1);
atBFED56:
    c.esp = entry + 4; return;
atBFED57:
     fpu.drop();
    c.esp = entry + 4; return;
}

// BFFB50 LIBCRT_MapOsErrorToErrno_00bffb50
void enter_BFFB50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool carry = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    eax = arg1;
    ecx = 0;
atBFFB56:
    if (eax == memory<u32>(ecx * 8 + 0xE15880)) goto atBFFB71;
    ++ecx;
    if (ecx < 0x2Du) goto atBFFB56;
    ecx = eax - 0x13;
    if (ecx > 0x11u) goto atBFFB79;
    word4 = 0xDu;
    eax = word4;
    c.esp = entry + 4; return;
atBFFB71:
    eax = memory<u32>(ecx * 8 + 0xE15884);
    c.esp = entry + 4; return;
atBFFB79:
    eax += 0xFFFFFF44u;
    word4 = 0xEu;
    ecx = word4;
    { const u32 left = ecx, right = eax, result = u32(left - right); carry = left < right; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= ecx;
    eax += 8;
    c.esp = entry + 4; return;
}

// BFFB8B LIBCRT_unmatched_00bffb8b
void enter_BFFB8B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    enter(c, entry, 0xC051B7u, 0xBFFB90u);
    if (eax != 0) goto atBFFB9A;
    eax = 0xE159E8u;
    c.esp = entry + 4; return;
atBFFB9A:
    eax += 8;
    c.esp = entry + 4; return;
}

// C0190B ___addlocaleref
void enter_C0190B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = memory<u32>(esp + 0x10);
    push(c, edi);
    edi = memory<u32>(0xCE221Cu);
    push(c, esi);
    enter(c, esp, edi, 0xC0191Cu);
    eax = memory<u32>(esi + 0xB0);
    if (eax == 0) goto atC01929;
    push(c, eax);
    enter(c, esp, edi, 0xC01929u);
atC01929:
    eax = memory<u32>(esi + 0xB8);
    if (eax == 0) goto atC01936;
    push(c, eax);
    enter(c, esp, edi, 0xC01936u);
atC01936:
    eax = memory<u32>(esi + 0xB4);
    if (eax == 0) goto atC01943;
    push(c, eax);
    enter(c, esp, edi, 0xC01943u);
atC01943:
    eax = memory<u32>(esi + 0xC0);
    if (eax == 0) goto atC01950;
    push(c, eax);
    enter(c, esp, edi, 0xC01950u);
atC01950:
    push(c, 6);
    ebx = esi + 0x50;
    ebp = pop(c);
atC01956:
    if (memory<u32>(ebx - 8) == 0xE161D0u) goto atC01968;
    eax = memory<u32>(ebx);
    if (eax == 0) goto atC01968;
    push(c, eax);
    enter(c, esp, edi, 0xC01968u);
atC01968:
    if (memory<u32>(ebx - 4) == 0) goto atC01978;
    eax = memory<u32>(ebx + 4);
    if (eax == 0) goto atC01978;
    push(c, eax);
    enter(c, esp, edi, 0xC01978u);
atC01978:
    ebx += 0x10u;
    --ebp;
    if (ebp != 0) goto atC01956;
    eax = memory<u32>(esi + 0xD4);
    eax += 0xB4u;
    push(c, eax);
    enter(c, esp, edi, 0xC0198Cu);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    c.esp = esp + 4; return;
}

// C01BAE _free_locale
void enter_C01BAE(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, 8);
    push(c, 0xE03178u);
    enter(c, esp, 0xC07C00u, 0xC01BBAu);
    esi = memory<u32>(ebp + 8);
    edi = 0;
    if (esi == edi) goto atC01C32;
    eax = memory<u32>(esi + 4);
    if (eax == edi) goto atC01BE6;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2220u), 0xC01BD1u);
    if (eax != 0) goto atC01BE6;
    eax = memory<u32>(esi + 4);
    if (eax == 0xE15CA8u) goto atC01BE6;
    push(c, eax);
    enter(c, esp, 0xBF9DC8u, 0xC01BE5u);  // _free_00bf9dc8
    ecx = pop(c);
atC01BE6:
    if (memory<u32>(esi) == edi) goto atC01C21;
    push(c, 0xCu);
    enter(c, esp, 0xC11C21u, 0xC01BF1u);
    ecx = pop(c);
    memory<u32>(ebp - 4) = edi;
    push(c, memory<u32>(esi));
    enter(c, esp, 0xC01991u, 0xC01BFCu);
    ecx = pop(c);
    eax = memory<u32>(esi);
    if (eax == edi) goto atC01C15;
    if (memory<u32>(eax) != edi) goto atC01C15;
    if (eax == 0xE161D8u) goto atC01C15;
    push(c, eax);
    enter(c, esp, 0xC017CBu, 0xC01C14u);
    ecx = pop(c);
atC01C15:
    memory<u32>(ebp - 4) = 0xFFFFFFFEu;
    enter(c, esp, 0xC01C3Bu, 0xC01C21u);  // _free_locale_finally_unlock
atC01C21:
    eax = 0xBAADF00Du;
    memory<u32>(esi) = eax;
    memory<u32>(esi + 4) = eax;
    push(c, esi);
    enter(c, esp, 0xBF9DC8u, 0xC01C31u);  // _free_00bf9dc8
    ecx = pop(c);
atC01C32:
    enter(c, esp, 0xC07C45u, 0xC01C37u);  // __SEH_epilog4
    c.esp = esp + 4; return;
}

// C01C3B _free_locale_finally_unlock
void enter_C01C3B(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCu;
    enter(c, entry - 4, 0xC11B31u, 0xC01C42u);  // __unlock
    ecx = word4;
    c.esp = entry + 4; return;
}

// C0392A __wcsicmp_l
void enter_C0392A(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    word4 = ebp;
    ebp = (entry - 4);
    word18 = ebx;
    word1C = esi;
    word20 = arg3;
    ecx = entry - 0x14;
    enter(c, entry - 0x20, 0xBF7E24u, 0xC0393Du);
    ebx = arg1;
    esi = 0;
    if (ebx != esi) goto atC03975;
    enter(c, entry - 0x1C, 0xBFFB8Bu, 0xC0394Bu);  // LIBCRT_unmatched_00bffb8b
    word20 = esi;
    word24 = esi;
    word28 = esi;
    word2C = esi;
    word30 = esi;
    memory<u32>(eax) = 0x16u;
    enter(c, entry - 0x30, 0xBF66EFu, 0xC0395Bu);
    if (part<u8>(word8, 0) == 0) goto atC0396B;
    eax = wordC;
    memory<u32>(eax + 0x70) &= 0xFFFFFFFDu;
atC0396B:
    eax = 0x7FFFFFFFu;
    goto atC03A35;
atC03975:
    word20 = edi;
    edi = arg2;
    if (edi != esi) goto atC039AC;
    enter(c, entry - 0x20, 0xBFFB8Bu, 0xC03982u);  // LIBCRT_unmatched_00bffb8b
    word24 = esi;
    word28 = esi;
    word2C = esi;
    word30 = esi;
    word34 = esi;
    memory<u32>(eax) = 0x16u;
    enter(c, entry - 0x34, 0xBF66EFu, 0xC03992u);
    if (part<u8>(word8, 0) == 0) goto atC039A2;
    eax = wordC;
    memory<u32>(eax + 0x70) &= 0xFFFFFFFDu;
atC039A2:
    eax = 0x7FFFFFFFu;
    goto atC03A34;
atC039AC:
    eax = word14;
    if (memory<u32>(eax + 0x14) != esi) goto atC039EE;
atC039B4:
    eax = memory<u16>(ebx);
    if (u16(eax) < 0x41u) goto atC039C6;
    if (u16(eax) > 0x5Au) goto atC039C6;
    eax += 0x20u;
atC039C6:
    esi = u16(eax);
    eax = memory<u16>(edi);
    if (u16(eax) < 0x41u) goto atC039DB;
    if (u16(eax) > 0x5Au) goto atC039DB;
    eax += 0x20u;
atC039DB:
    ++ebx;
    ++ebx;
    ++edi;
    ++edi;
    { const u16 result = u16(u16(esi)); zero = result == 0; }
    eax = u16(eax);
    if (zero) goto atC03A1F;
    if (u16(esi) == u16(eax)) goto atC039B4;
    goto atC03A1F;
atC039EE:
    eax = memory<u16>(ebx);
    ecx = entry - 0x14;
    word24 = ecx;
    word28 = eax;
    enter(c, entry - 0x28, 0xBFD39Fu, 0xC039FBu);
    esi = u16(eax);
    eax = memory<u16>(edi);
    ecx = entry - 0x14;
    word2C = ecx;
    ++ebx;
    word30 = eax;
    ++ebx;
    enter(c, entry - 0x30, 0xBFD39Fu, 0xC03A0Du);
    ++edi;
    ++edi;
    { const u16 result = u16(u16(esi)); zero = result == 0; }
    eax = u16(eax);
    if (zero) goto atC03A1F;
    if (u16(esi) == u16(eax)) goto atC039EE;
atC03A1F:
    ecx = u16(eax);
    eax = u16(esi);
    eax -= ecx;
    if (part<u8>(word8, 0) == 0) goto atC03A34;
    ecx = wordC;
    memory<u32>(ecx + 0x70) &= 0xFFFFFFFDu;
atC03A34:
    edi = word20;
atC03A35:
    esi = word1C;
    ebx = word18;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C04EF3 BSP_Crt_ClearDebuggerHookState
void enter_C04EF3(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    memory<u32>(0x109EEA8u) &= 0;
    c.esp = entry + 4; return;
}

// C04EFB BSP_CRT_PointerDecodeModuleGate
void enter_C04EFB(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    push(c, ecx);
    push(c, ecx);
    push(c, ebx);
    push(c, esi);
    esi = 0;
    eax = ebp - 4;
    ++esi;
    ebx = 0;
    push(c, eax);
    memory<u32>(ebp - 8) = esi;
    memory<u32>(ebp - 4) = ebx;
    enter(c, esp, 0xBFBB61u, 0xC04F16u);  // __get_winmajor
    { const u32 left = memory<u32>(ebp - 4), right = 5, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = pop(c);
    if (less || zero) goto atC04F21;
    eax = esi;
    goto atC04F63;
atC04F21:
    push(c, edi);
    push(c, ebx);
    enter(c, esp, memory<u32>(0xCE215Cu), 0xC04F29u);
    esi = memory<u32>(eax + 0x3C);
    esi += eax;
    { const u16 left = memory<u16>(esi + 6), right = u16(ebx), result = u16(left - right); carry = left < right; zero = result == 0; }
    eax = memory<u16>(esi + 0x14);
    edi = eax + esi + 0x18;
    if (carry || zero) goto atC04F5F;
atC04F3C:
    push(c, edi);
    push(c, 0xD69FB8u);  // ".mixcrt"
    enter(c, esp, 0xC05920u, 0xC04F47u);  // _strcmp
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    ecx = pop(c);
    if (zero) goto atC04F5B;
    eax = memory<u16>(esi + 6);
    ++ebx;
    edi += 0x28u;
    if (ebx < eax) goto atC04F3C;
    goto atC04F5F;
atC04F5B:
    memory<u32>(ebp - 8) &= 0;
atC04F5F:
    eax = memory<u32>(ebp - 8);
    edi = pop(c);
atC04F63:
    esi = pop(c);
    ebx = pop(c);
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// C04F67 BSP_CRT_EncodePointerCurrentState
void enter_C04F67(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi;
    u32& esp = c.esp;
    push(c, esi);
    push(c, memory<u32>(0xE15B00u));
    esi = memory<u32>(0xCE20BCu);
    enter(c, esp, esi, 0xC04F76u);
    if (eax == 0) goto atC04F9B;
    eax = memory<u32>(0xE15AFCu);
    if (eax == 0xFFFFFFFFu) goto atC04F9B;
    push(c, eax);
    push(c, memory<u32>(0xE15B00u));
    enter(c, esp, esi, 0xC04F8Du);
    enter(c, esp, eax, 0xC04F8Fu);
    if (eax == 0) goto atC04F9B;
    eax = memory<u32>(eax + 0x1F8);
    goto atC04FC1;
atC04F9B:
    push(c, 0xD69FD0u);  // "KERNEL32.DLL"
    enter(c, esp, memory<u32>(0xCE215Cu), 0xC04FA6u);
    esi = eax;
    if (esi == 0) goto atC04FCF;
    enter(c, esp, 0xC04EFBu, 0xC04FB1u);  // CRT_PointerDecodeModuleGate
    if (eax == 0) goto atC04FCF;
    push(c, 0xD69FC0u);  // "EncodePointer"
    push(c, esi);
    enter(c, esp, memory<u32>(0xCE20F4u), 0xC04FC1u);
atC04FC1:
    if (eax == 0) goto atC04FCF;
    push(c, memory<u32>(esp + 8));
    enter(c, esp, eax, 0xC04FCBu);
    memory<u32>(esp + 8) = eax;
atC04FCF:
    eax = memory<u32>(esp + 8);
    esi = pop(c);
    c.esp = esp + 4; return;
}

// C04FDE BSP_CRT_DecodePointerCurrentState
void enter_C04FDE(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi;
    u32& esp = c.esp;
    push(c, esi);
    push(c, memory<u32>(0xE15B00u));
    esi = memory<u32>(0xCE20BCu);
    enter(c, esp, esi, 0xC04FEDu);
    if (eax == 0) goto atC05012;
    eax = memory<u32>(0xE15AFCu);
    if (eax == 0xFFFFFFFFu) goto atC05012;
    push(c, eax);
    push(c, memory<u32>(0xE15B00u));
    enter(c, esp, esi, 0xC05004u);
    enter(c, esp, eax, 0xC05006u);
    if (eax == 0) goto atC05012;
    eax = memory<u32>(eax + 0x1FC);
    goto atC05038;
atC05012:
    push(c, 0xD69FD0u);  // "KERNEL32.DLL"
    enter(c, esp, memory<u32>(0xCE215Cu), 0xC0501Du);
    esi = eax;
    if (esi == 0) goto atC05046;
    enter(c, esp, 0xC04EFBu, 0xC05028u);  // CRT_PointerDecodeModuleGate
    if (eax == 0) goto atC05046;
    push(c, 0xD69FE0u);  // "DecodePointer"
    push(c, esi);
    enter(c, esp, memory<u32>(0xCE20F4u), 0xC05038u);
atC05038:
    if (eax == 0) goto atC05046;
    push(c, memory<u32>(esp + 8));
    enter(c, esp, eax, 0xC05042u);
    memory<u32>(esp + 8) = eax;
atC05046:
    eax = memory<u32>(esp + 8);
    esi = pop(c);
    c.esp = esp + 4; return;
}

// C0504C BSP_CRT_TlsAllocIgnoringFlsCallback
void enter_C0504C(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    enter(c, entry, memory<u32>(0xCE20B8u), 0xC05052u);
    c.esp = entry + 8; return;
}

// C05070 BSP_CRT_SelectThreadDataGetter
void enter_C05070(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    u32& esp = c.esp;
    push(c, esi);
    push(c, memory<u32>(0xE15B00u));
    enter(c, esp, memory<u32>(0xCE20BCu), 0xC0507Du);
    esi = eax;
    if (esi != 0) goto atC0509E;
    push(c, memory<u32>(0x109DE38u));
    enter(c, esp, 0xC04FDEu, 0xC0508Eu);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    esi = eax;
    push(c, esi);
    push(c, memory<u32>(0xE15B00u));
    enter(c, esp, memory<u32>(0xCE20B4u), 0xC0509Eu);
atC0509E:
    eax = esi;
    esi = pop(c);
    c.esp = esp + 4; return;
}

// C055B1 __callnewh
void enter_C055B1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    u32& esp = c.esp;
    bool zero = false;
    push(c, memory<u32>(0x109DE44u));
    enter(c, esp, 0xC04FDEu, 0xC055BCu);  // CRT_DecodePointerCurrentState
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC055D0;
    push(c, memory<u32>(esp + 4));
    enter(c, esp, eax, 0xC055C7u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC055D0;
    eax = 0;
    ++eax;
    c.esp = esp + 4; return;
atC055D0:
    eax = 0;
    c.esp = esp + 4; return;
}

// C05643 type_info__Name_base
void enter_C05643(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, 0xCu);
    push(c, 0xE03318u);
    enter(c, esp, 0xC07C00u, 0xC0564Fu);
    edi = memory<u32>(ebp + 8);
    ebx = 0;
    if (memory<u32>(edi + 4) != ebx) goto atC05723;
    push(c, 0x2800u);
    push(c, 0xBF9DC8u);
    push(c, 0xBF9F1Au);
    push(c, ebx);
    eax = edi + 9;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0xC2627Au, 0xC05677u);
    esp += 0x18u;
    memory<u32>(ebp - 0x1C) = eax;
    if (eax != ebx) goto atC05688;
    eax = 0;
    goto atC05726;
atC05688:
    push(c, eax);
    enter(c, esp, 0xC03DE0u, 0xC0568Eu);
    ecx = pop(c);
    esi = eax;
    goto atC056A0;
atC05693:
    --esi;
    eax = memory<u32>(ebp - 0x1C);
    eax += esi;
    if (memory<u8>(eax) != 0x20u) goto atC056A5;
    memory<u8>(eax) = u8(u8(ebx));
atC056A0:
    if (esi > ebx) goto atC05693;
    --esi;
atC056A5:
    push(c, 0xEu);
    enter(c, esp, 0xC11C21u, 0xC056ACu);
    ecx = pop(c);
    memory<u32>(ebp - 4) = ebx;
    if (memory<u32>(edi + 4) != ebx) goto atC0570E;
    push(c, 8);
    enter(c, esp, 0xBF9F1Au, 0xC056BCu);  // _malloc
    ecx = pop(c);
    ebx = eax;
    if (ebx == 0) goto atC0570E;
    esi += 2;
    push(c, esi);
    enter(c, esp, 0xBF9F1Au, 0xC056CCu);  // _malloc
    ecx = pop(c);
    memory<u32>(edi + 4) = eax;
    if (eax == 0) goto atC05707;
    push(c, memory<u32>(ebp - 0x1C));
    push(c, esi);
    push(c, eax);
    enter(c, esp, 0xBF93A4u, 0xC056DEu);
    esp += 0xCu;
    ecx = 0;
    if (eax == ecx) goto atC056F4;
    push(c, ecx);
    push(c, ecx);
    push(c, ecx);
    push(c, ecx);
    push(c, ecx);
    enter(c, esp, 0xBF65BBu, 0xC056F1u);  // __invoke_watson
    esp += 0x14u;
atC056F4:
    eax = memory<u32>(edi + 4);
    memory<u32>(ebx) = eax;
    eax = memory<u32>(ebp + 0xC);
    ecx = memory<u32>(eax + 4);
    memory<u32>(ebx + 4) = ecx;
    memory<u32>(eax + 4) = ebx;
    goto atC0570E;
atC05707:
    push(c, ebx);
    enter(c, esp, 0xBF9DC8u, 0xC0570Du);  // _free_00bf9dc8
    ecx = pop(c);
atC0570E:
    push(c, memory<u32>(ebp - 0x1C));
    enter(c, esp, 0xBF9DC8u, 0xC05716u);  // _free_00bf9dc8
    ecx = pop(c);
    memory<u32>(ebp - 4) = 0xFFFFFFFEu;
    enter(c, esp, 0xC0572Fu, 0xC05723u);  // type_info__Name_base_finally_unlock
atC05723:
    eax = memory<u32>(edi + 4);
atC05726:
    enter(c, esp, 0xC07C45u, 0xC0572Bu);  // __SEH_epilog4
    c.esp = esp + 4; return;
}

// C05738 type_info__Type_info_dtor
void enter_C05738(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    u32& esp = c.esp;
    push(c, 0xCu);
    push(c, 0xE03338u);
    enter(c, esp, 0xC07C00u, 0xC05744u);
    push(c, 0xEu);
    enter(c, esp, 0xC11C21u, 0xC0574Bu);
    ecx = pop(c);
    memory<u32>(ebp - 4) &= 0;
    esi = memory<u32>(ebp + 8);
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto atC05789;
    eax = memory<u32>(0x109DE4Cu);
    edx = 0x109DE48u;
atC05764:
    memory<u32>(ebp - 0x1C) = eax;
    if (eax == 0) goto atC0577C;
    if (memory<u32>(eax) != ecx) goto atC0579B;
    ecx = memory<u32>(eax + 4);
    memory<u32>(edx + 4) = ecx;
    push(c, eax);
    enter(c, esp, 0xBF9DC8u, 0xC0577Bu);  // _free_00bf9dc8
    ecx = pop(c);
atC0577C:
    push(c, memory<u32>(esi + 4));
    enter(c, esp, 0xBF9DC8u, 0xC05784u);  // _free_00bf9dc8
    ecx = pop(c);
    memory<u32>(esi + 4) &= 0;
atC05789:
    memory<u32>(ebp - 4) = 0xFFFFFFFEu;
    enter(c, esp, 0xC0579Fu, 0xC05795u);  // type_info__Type_info_dtor_finally_unlock
    enter(c, esp, 0xC07C45u, 0xC0579Au);  // __SEH_epilog4
    c.esp = esp + 4; return;
atC0579B:
    edx = eax;
    goto atC05764;
}

// C057D9 type_info__Name_base_internal
void enter_C057D9(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, 0xCu);
    push(c, 0xE03358u);
    enter(c, esp, 0xC07C00u, 0xC057E5u);
    edi = memory<u32>(ebp + 8);
    ebx = 0;
    if (memory<u32>(edi + 4) != ebx) goto atC058AF;
    push(c, 0x2800u);
    push(c, ebx);
    eax = edi + 9;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0xC057A8u, 0xC05803u);
    esp += 0x10u;
    memory<u32>(ebp - 0x1C) = eax;
    if (eax != ebx) goto atC05814;
    eax = 0;
    goto atC058B2;
atC05814:
    push(c, eax);
    enter(c, esp, 0xC03DE0u, 0xC0581Au);
    ecx = pop(c);
    esi = eax;
    goto atC0582C;
atC0581F:
    --esi;
    eax = memory<u32>(ebp - 0x1C);
    eax += esi;
    if (memory<u8>(eax) != 0x20u) goto atC05831;
    memory<u8>(eax) = u8(u8(ebx));
atC0582C:
    if (esi > ebx) goto atC0581F;
    --esi;
atC05831:
    push(c, 0xEu);
    enter(c, esp, 0xC11C21u, 0xC05838u);
    ecx = pop(c);
    memory<u32>(ebp - 4) = ebx;
    if (memory<u32>(edi + 4) != ebx) goto atC0589A;
    push(c, 8);
    enter(c, esp, 0xBF9F1Au, 0xC05848u);  // _malloc
    ecx = pop(c);
    ebx = eax;
    if (ebx == 0) goto atC0589A;
    esi += 2;
    push(c, esi);
    enter(c, esp, 0xBF9F1Au, 0xC05858u);  // _malloc
    ecx = pop(c);
    memory<u32>(edi + 4) = eax;
    if (eax == 0) goto atC05893;
    push(c, memory<u32>(ebp - 0x1C));
    push(c, esi);
    push(c, eax);
    enter(c, esp, 0xBF93A4u, 0xC0586Au);
    esp += 0xCu;
    ecx = 0;
    if (eax == ecx) goto atC05880;
    push(c, ecx);
    push(c, ecx);
    push(c, ecx);
    push(c, ecx);
    push(c, ecx);
    enter(c, esp, 0xBF65BBu, 0xC0587Du);  // __invoke_watson
    esp += 0x14u;
atC05880:
    eax = memory<u32>(edi + 4);
    memory<u32>(ebx) = eax;
    eax = memory<u32>(ebp + 0xC);
    ecx = memory<u32>(eax + 4);
    memory<u32>(ebx + 4) = ecx;
    memory<u32>(eax + 4) = ebx;
    goto atC0589A;
atC05893:
    push(c, ebx);
    enter(c, esp, 0xBF9DC8u, 0xC05899u);  // _free_00bf9dc8
    ecx = pop(c);
atC0589A:
    push(c, memory<u32>(ebp - 0x1C));
    enter(c, esp, 0xBF9DC8u, 0xC058A2u);  // _free_00bf9dc8
    ecx = pop(c);
    memory<u32>(ebp - 4) = 0xFFFFFFFEu;
    enter(c, esp, 0xC058BBu, 0xC058AFu);  // type_info__Name_base_internal_finally_unlock
atC058AF:
    eax = memory<u32>(edi + 4);
atC058B2:
    enter(c, esp, 0xC07C45u, 0xC058B7u);  // __SEH_epilog4
    c.esp = esp + 4; return;
}

// C08330 BSP_CRT_X87_DispatchBinaryError
void enter_C08330(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg6 = memory<u32>(entry + 0x18), &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    word4 = ebp;
    ebp = (entry - 4);
    word24 = eax;
    eax = arg5;
    word14 = eax;
    eax = arg6;
    word10 = eax;
    goto atC08350;
atC08350:
    memory<double>(entry - 0xC) = fpu.pop();
    word20 = ecx;
    eax = arg3;
    ecx = arg4;
    word1C = eax;
    word18 = ecx;
    eax = entry + 4;
    ecx = entry - 0x24;
    word28 = eax;
    word2C = ecx;
    word30 = edx;
    enter(c, entry - 0x30, 0xC27489u, 0xC08370u);  // __87except
    fpu.push(memory<double>(entry - 0xC));
    if (part<u16>(arg1, 0) == 0x27Fu) goto atC08381;
    c.cw = part<u16>(arg1, 0);
atC08381:
    ebp = word4;
    c.esp = entry + 4; return;
}

// C08347 __startOneArgErrorHandling
void enter_C08347(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    word4 = ebp;
    ebp = (entry - 4);
    word24 = eax;
    memory<double>(entry - 0xC) = fpu.pop();
    word20 = ecx;
    eax = arg3;
    ecx = arg4;
    word1C = eax;
    word18 = ecx;
    eax = entry + 4;
    ecx = entry - 0x24;
    word28 = eax;
    word2C = ecx;
    word30 = edx;
    enter(c, entry - 0x30, 0xC27489u, 0xC08370u);  // __87except
    fpu.push(memory<double>(entry - 0xC));
    if (part<u16>(arg1, 0) == 0x27Fu) goto atC08381;
    c.cw = part<u16>(arg1, 0);
atC08381:
    ebp = word4;
    c.esp = entry + 4; return;
}

// C08390 BSP_CRT_X87_Exp2Sequence
void enter_C08390(Cpu& c) {
    using namespace plain;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = std::nearbyint(fpu[0]);
    fpu[1] = fpu.sub(fpu[0], fpu[1]);
    std::swap(fpu[0], fpu[1]);
    fpu[0] = -fpu[0];
    x32::x87_2xm1(&fpu[0]);
    fpu.push(1.0);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = std::ldexp(fpu[0], int(fpu[1]));
    fpu[1] = fpu[0]; fpu.drop();
    c.esp = entry + 4; return;
}

// C083A5 BSP_CRT_X87_PrepareControlWord
void enter_C083A5(Cpu& c) {
    using namespace plain;
    u32 &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    edx = arg1;
    edx &= 0x300u;
    edx |= 0x7Fu;
    part<u16>(arg1, 2) = u16(u16(edx));
    c.cw = part<u16>(arg1, 2);
    c.esp = entry + 4; return;
}

// C083BC LIBCRT_unmatched_00c083bc
void enter_C083BC(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    if ((eax & 0x80000u) == 0) goto atC083C9;
    eax = 7;
    c.esp = entry + 4; return;
atC083C9:
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD6A670u));
    eax = 1;
    c.esp = entry + 4; return;
}

// C083D5 __fload_withFB
void enter_C083D5(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(edx + 4);
    eax &= 0x7FF00000u;
    if (eax == 0x7FF00000u) goto atC083E7;
    fpu.push(memory<double>(edx));
    c.esp = entry + 4; return;
atC083E7:
    eax = memory<u32>(edx + 4);
    eax |= 0x7FFF0000u;
    word4 = eax;
    eax = memory<u32>(edx + 4);
    ecx = memory<u32>(edx);
    eax = x32::shld(eax, ecx, 11);
    ecx = ecx << 11;
    memory<u32>(entry - 6) = eax;
    memory<u32>(entry - 0xA) = ecx;
    fpu.push(x32::ld80(entry - 0xA));
    eax = memory<u32>(edx + 4);
    c.esp = entry + 4; return;
}

// C08418 LIBCRT_unmatched_00c08418
void enter_C08418(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8);
    eax = arg2;
    eax &= 0x7FF00000u;
    if (eax == 0x7FF00000u) goto atC08429;
    c.esp = entry + 4; return;
atC08429:
    eax = arg2;
    c.esp = entry + 4; return;
}

// C0842E BSP_CRT_X87_RestoreControlTail
void enter_C0842E(Cpu& c) {
    using namespace plain;
    u32 &edx = c.edx;
    u32& esp = c.esp;
    if (memory<u16>(esp) == 0x27Fu) goto atC08439;
    c.cw = memory<u16>(esp);
atC08439:
    edx = pop(c);
    c.esp = esp + 4; return;
}

// C0843B __math_exit
void enter_C0843B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &edx = c.edx;
    u32& esp = c.esp;
    const Fpu fpu{c};
    setWord(eax, memory<u16>(esp));
    if (u16(eax) == 0x27Fu) goto atC08463;
    setWord(eax, u16(eax) & 0x20u);
    if (u16(eax) == 0) goto atC08460;
    setWord(eax, fpu.status());
    setWord(eax, u16(eax) & 0x20u);
    if (u16(eax) == 0) goto atC08460;
    eax = 8;
    enter(c, esp, 0xC08347u, 0xC0845Eu);  // __startOneArgErrorHandling
    edx = pop(c);
    c.esp = esp + 4; return;
atC08460:
    c.cw = memory<u16>(esp);
atC08463:
    edx = pop(c);
    c.esp = esp + 4; return;
}

// C08479 BSP_CRT_X87_FinishResultStatus
void enter_C08479(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &edx = c.edx;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 8;
    memory<double>(esp) = fpu[0];
    eax = memory<u32>(esp + 4);
    esp += 8;
    eax &= 0x7FF00000u;
    if (eax == 0) goto atC084CA;
    if (eax == 0x7FF00000u) goto atC084F3;
    setWord(eax, memory<u16>(esp));
    if (u16(eax) == 0x27Fu) goto atC084C8;
    setWord(eax, u16(eax) & 0x20u);
    if (u16(eax) != 0) goto atC084C5;
    setWord(eax, fpu.status());
    setWord(eax, u16(eax) & 0x20u);
    if (u16(eax) == 0) goto atC084C5;
    eax = 8;
atC084B2:
    if (edx == 0x1Du) goto atC084BE;
    enter(c, esp, 0xC08347u, 0xC084BCu);  // __startOneArgErrorHandling
    edx = pop(c);
    c.esp = esp + 4; return;
atC084BE:
    enter(c, esp, 0xC08330u, 0xC084C3u);  // CRT_X87_DispatchBinaryError
    edx = pop(c);
    c.esp = esp + 4; return;
atC084C5:
    c.cw = memory<u16>(esp);
atC084C8:
    edx = pop(c);
    c.esp = esp + 4; return;
atC084CA:
    fpu.push(memory<double>(0xD6A69Cu));
    std::swap(fpu[0], fpu[1]);
    fpu[0] = std::ldexp(fpu[0], int(fpu[1]));
    fpu[1] = fpu[0]; fpu.drop();
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = std::fabs(fpu[0]);
    fpu.compare(fpu[0], memory<double>(0xD6A68Cu)); fpu.drop();
    setWord(eax, fpu.status());
    { const u32 bits = high(eax); carry = (bits & 1) != 0; }
    eax = 4;
    if (!carry) goto atC084B2;
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD6A6ACu));
    goto atC084B2;
atC084F3:
    fpu.push(memory<double>(0xD6A694u));
    std::swap(fpu[0], fpu[1]);
    fpu[0] = std::ldexp(fpu[0], int(fpu[1]));
    fpu[1] = fpu[0]; fpu.drop();
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = std::fabs(fpu[0]);
    fpu.compare(fpu[0], memory<double>(0xD6A684u)); fpu.drop();
    setWord(eax, fpu.status());
    { const u32 bits = high(eax); carry = (bits & 1) != 0; zero = (bits & 0x40) != 0; }
    eax = 3;
    if (carry || zero) goto atC084B2;
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD6A6A4u));
    goto atC084B2;
}

// C0917D _output_p_l_00c0917d
void enter_C0917D(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp - 0x1F8;
    esp -= 0x278u;
    eax = memory<u32>(0xE15590u);
    eax ^= ebp;
    memory<u32>(ebp + 0x1F4) = eax;
    eax = memory<u32>(ebp + 0x200);
    push(c, ebx);
    ebx = memory<u32>(ebp + 0x204);
    push(c, esi);
    esi = 0;
    push(c, edi);
    edi = memory<u32>(ebp + 0x20C);
    push(c, memory<u32>(ebp + 0x208));
    ecx = ebp - 0x5C;
    memory<u32>(ebp - 0x30) = eax;
    memory<u32>(ebp - 0x2C) = edi;
    memory<u32>(ebp - 0x64) = esi;
    memory<u32>(ebp - 0x18) = esi;
    memory<u32>(ebp - 0x40) = esi;
    memory<u32>(ebp - 0x20) = esi;
    memory<u32>(ebp - 0x3C) = esi;
    memory<u32>(ebp - 0x68) = esi;
    memory<u32>(ebp - 0x44) = esi;
    enter(c, esp, 0xBF7E24u, 0xC091D8u);
    if (memory<u32>(ebp - 0x30) != esi) goto atC0920A;
atC091DD:
    enter(c, esp, 0xBFFB8Bu, 0xC091E2u);  // LIBCRT_unmatched_00bffb8b
    push(c, esi);
    push(c, esi);
    push(c, esi);
    push(c, esi);
    memory<u32>(eax) = 0x16u;
    push(c, esi);
atC091ED:
    enter(c, esp, 0xBF66EFu, 0xC091F2u);
    esp += 0x14u;
    if (memory<u8>(ebp - 0x50) == 0) goto atC09202;
    eax = memory<u32>(ebp - 0x54);
    memory<u32>(eax + 0x70) &= 0xFFFFFFFDu;
atC09202:
    eax |= 0xFFFFFFFFu;
    goto atC09AF4;
atC0920A:
    eax = memory<u32>(ebp - 0x30);
    if ((memory<u8>(eax + 0xC) & 0x40u) != 0) goto atC092BB;
    push(c, eax);
    enter(c, esp, 0xC0D24Eu, 0xC0921Du);
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC09259;
    push(c, memory<u32>(ebp - 0x30));
    enter(c, esp, 0xC0D24Eu, 0xC0922Bu);
    { const u32 left = eax, right = 0xFFFFFFFEu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC09259;
    push(c, memory<u32>(ebp - 0x30));
    enter(c, esp, 0xC0D24Eu, 0xC09239u);
    push(c, memory<u32>(ebp - 0x30));
    eax = u32(s32(eax) >> 5);
    esi = eax * 4 + 0x109EDA0;
    enter(c, esp, 0xC0D24Eu, 0xC0924Bu);
    eax &= 0x1Fu;
    eax = eax * 0x38u;
    eax += memory<u32>(esi);
    ecx = pop(c);
    ecx = pop(c);
    esi = 0;
    goto atC0925E;
atC09259:
    eax = 0xE162C0u;
atC0925E:
    if ((memory<u8>(eax + 0x24) & 0x7Fu) != 0) goto atC091DD;
    push(c, memory<u32>(ebp - 0x30));
    enter(c, esp, 0xC0D24Eu, 0xC09270u);
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC092AC;
    push(c, memory<u32>(ebp - 0x30));
    enter(c, esp, 0xC0D24Eu, 0xC0927Eu);
    { const u32 left = eax, right = 0xFFFFFFFEu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC092AC;
    push(c, memory<u32>(ebp - 0x30));
    enter(c, esp, 0xC0D24Eu, 0xC0928Cu);
    push(c, memory<u32>(ebp - 0x30));
    eax = u32(s32(eax) >> 5);
    esi = eax * 4 + 0x109EDA0;
    enter(c, esp, 0xC0D24Eu, 0xC0929Eu);
    eax &= 0x1Fu;
    eax = eax * 0x38u;
    eax += memory<u32>(esi);
    ecx = pop(c);
    ecx = pop(c);
    esi = 0;
    goto atC092B1;
atC092AC:
    eax = 0xE162C0u;
atC092B1:
    if ((memory<u8>(eax + 0x24) & 0x80u) != 0) goto atC091DD;
atC092BB:
    if (ebx == esi) goto atC091DD;
    setLow(edx, memory<u8>(ebx));
    { const u8 result = u8(u8(edx)); zero = result == 0; }
    memory<u32>(ebp - 0x34) = esi;
    memory<u32>(ebp - 0x28) = esi;
    memory<u32>(ebp - 0x48) = esi;
    memory<u32>(ebp - 0x60) = esi;
    memory<u8>(ebp - 0x19) = u8(u8(edx));
    if (zero) goto atC09AE4;
atC092DC:
    ++ebx;
    eax = 0;
    { const u32 left = memory<u32>(ebp - 0x34), right = eax, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp - 0x4C) = ebx;
    if (less) goto atC09AD3;
    setLow(ecx, u8(edx));
    setLow(ecx, u8(ecx) - 0x20u);
    if (u8(ecx) > 0x58u) goto atC09302;
    eax = u32(s32(s8(u8(edx))));
    eax = memory<u8>(eax + 0xD6A708);
    eax &= 0xFu;
atC09302:
    ecx = memory<u32>(ebp - 0x48);
    eax = eax * 9;
    eax = memory<u8>(eax + ecx + 0xD6A728);
    push(c, 8);
    eax = eax >> 4;
    esi = pop(c);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x48) = eax;
    if (zero) goto atC09ABC;
    push(c, 7);
    ecx = pop(c);
    if (eax > ecx) goto atC09AA6;
    switch (eax) {
    case 0: goto atC094CE;
    case 1: goto atC09333;
    case 2: goto atC09350;
    case 3: goto atC0939D;
    case 4: goto atC093D7;
    case 5: goto atC093E0;
    case 6: goto atC09417;
    case 7: goto atC09511;
    default: x32::trap(c, 0xC0932Cu); return;
    }
atC09333:
    eax = 0;
    memory<u32>(ebp - 0x20) |= 0xFFFFFFFFu;
    memory<u32>(ebp - 0x74) = eax;
    memory<u32>(ebp - 0x68) = eax;
    memory<u32>(ebp - 0x40) = eax;
    memory<u32>(ebp - 0x3C) = eax;
    memory<u32>(ebp - 0x18) = eax;
    memory<u32>(ebp - 0x44) = eax;
    goto atC09AA6;
atC09350:
    eax = u32(s32(s8(u8(edx))));
    eax -= 0x20u;
    if (eax == 0) goto atC09394;
    eax -= 3;
    if (eax == 0) goto atC09388;
    eax -= esi;
    if (eax == 0) goto atC0937F;
    --eax;
    --eax;
    if (eax == 0) goto atC09376;
    eax -= 3;
    if (eax != 0) goto atC09AA6;
    memory<u32>(ebp - 0x18) |= esi;
    goto atC09AA6;
atC09376:
    memory<u32>(ebp - 0x18) |= 4;
    goto atC09AA6;
atC0937F:
    memory<u32>(ebp - 0x18) |= 1;
    goto atC09AA6;
atC09388:
    memory<u32>(ebp - 0x18) |= 0x80u;
    goto atC09AA6;
atC09394:
    memory<u32>(ebp - 0x18) |= 2;
    goto atC09AA6;
atC0939D:
    if (u8(edx) != 0x2Au) goto atC093C2;
    edi += 4;
    memory<u32>(ebp - 0x2C) = edi;
    edi = memory<u32>(edi - 4);
    { const u32 result = u32(edi); less = s32(result) < 0; }
    memory<u32>(ebp - 0x40) = edi;
    if (!less) goto atC09AA6;
    memory<u32>(ebp - 0x18) |= 4;
    memory<u32>(ebp - 0x40) = 0 - memory<u32>(ebp - 0x40);
    goto atC09AA6;
atC093C2:
    eax = memory<u32>(ebp - 0x40);
    eax = eax * 0xAu;
    ecx = u32(s32(s8(u8(edx))));
    eax = eax + ecx - 0x30;
    memory<u32>(ebp - 0x40) = eax;
    goto atC09AA6;
atC093D7:
    memory<u32>(ebp - 0x20) &= 0;
    goto atC09AA6;
atC093E0:
    if (u8(edx) != 0x2Au) goto atC09402;
    edi += 4;
    memory<u32>(ebp - 0x2C) = edi;
    edi = memory<u32>(edi - 4);
    { const u32 result = u32(edi); less = s32(result) < 0; }
    memory<u32>(ebp - 0x20) = edi;
    if (!less) goto atC09AA6;
    memory<u32>(ebp - 0x20) |= 0xFFFFFFFFu;
    goto atC09AA6;
atC09402:
    eax = memory<u32>(ebp - 0x20);
    eax = eax * 0xAu;
    ecx = u32(s32(s8(u8(edx))));
    eax = eax + ecx - 0x30;
    memory<u32>(ebp - 0x20) = eax;
    goto atC09AA6;
atC09417:
    if (u8(edx) == 0x49u) goto atC09462;
    if (u8(edx) == 0x68u) goto atC09459;
    if (u8(edx) == 0x6Cu) goto atC0943B;
    if (u8(edx) != 0x77u) goto atC09AA6;
    memory<u32>(ebp - 0x18) |= 0x800u;
    goto atC09AA6;
atC0943B:
    if (memory<u8>(ebx) != 0x6Cu) goto atC09450;
    ++ebx;
    memory<u32>(ebp - 0x18) |= 0x1000u;
    memory<u32>(ebp - 0x4C) = ebx;
    goto atC09AA6;
atC09450:
    memory<u32>(ebp - 0x18) |= 0x10u;
    goto atC09AA6;
atC09459:
    memory<u32>(ebp - 0x18) |= 0x20u;
    goto atC09AA6;
atC09462:
    setLow(eax, memory<u8>(ebx));
    if (u8(eax) != 0x36u) goto atC0947F;
    if (memory<u8>(ebx + 1) != 0x34u) goto atC0947F;
    ++ebx;
    ++ebx;
    memory<u32>(ebp - 0x18) |= 0x8000u;
    memory<u32>(ebp - 0x4C) = ebx;
    goto atC09AA6;
atC0947F:
    if (u8(eax) != 0x33u) goto atC0949A;
    if (memory<u8>(ebx + 1) != 0x32u) goto atC0949A;
    ++ebx;
    ++ebx;
    memory<u32>(ebp - 0x18) &= 0xFFFF7FFFu;
    memory<u32>(ebp - 0x4C) = ebx;
    goto atC09AA6;
atC0949A:
    if (u8(eax) == 0x64u) goto atC09AA6;
    if (u8(eax) == 0x69u) goto atC09AA6;
    if (u8(eax) == 0x6Fu) goto atC09AA6;
    if (u8(eax) == 0x75u) goto atC09AA6;
    if (u8(eax) == 0x78u) goto atC09AA6;
    if (u8(eax) == 0x58u) goto atC09AA6;
    memory<u32>(ebp - 0x48) &= 0;
atC094CE:
    memory<u32>(ebp - 0x44) &= 0;
    eax = ebp - 0x5C;
    push(c, eax);
    eax = u8(edx);
    push(c, eax);
    enter(c, esp, 0xBFD45Au, 0xC094DFu);
    ecx = pop(c);
    { const u32 result = u32(eax); zero = result == 0; }
    setLow(eax, memory<u8>(ebp - 0x19));
    ecx = pop(c);
    if (zero) goto atC09501;
    ecx = memory<u32>(ebp - 0x30);
    esi = ebp - 0x34;
    enter(c, esp, 0xC090DCu, 0xC094F3u);
    setLow(eax, memory<u8>(ebx));
    ++ebx;
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u32>(ebp - 0x4C) = ebx;
    if (zero) goto atC09ABC;
atC09501:
    ecx = memory<u32>(ebp - 0x30);
    esi = ebp - 0x34;
    enter(c, esp, 0xC090DCu, 0xC0950Cu);
    goto atC09AA6;
atC09511:
    eax = u32(s32(s8(u8(edx))));
    { const u32 left = eax, right = 0x64u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC09691;
    if (zero) goto atC0970C;
    { const u32 left = eax, right = 0x53u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC095D8;
    if (zero) goto atC09589;
    eax -= 0x41u;
    if (eax == 0) goto atC09543;
    --eax;
    --eax;
    if (eax == 0) goto atC09578;
    --eax;
    --eax;
    if (eax == 0) goto atC09543;
    --eax;
    --eax;
    if (eax != 0) goto atC0998E;
atC09543:
    setLow(edx, u8(edx) + 0x20u);
    memory<u32>(ebp - 0x74) = 1;
    memory<u8>(ebp - 0x19) = u8(u8(edx));
atC09550:
    memory<u32>(ebp - 0x18) |= 0x40u;
    { const u32 left = memory<u32>(ebp - 0x20), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    ebx = ebp - 0x14;
    eax = 0x200u;
    memory<u32>(ebp - 0x24) = ebx;
    memory<u32>(ebp - 0x6C) = eax;
    if (!less) goto atC09730;
    memory<u32>(ebp - 0x20) = 6;
    goto atC0977F;
atC09578:
    if ((memory<u16>(ebp - 0x18) & 0x830u) != 0) goto atC095F5;
    memory<u32>(ebp - 0x18) |= 0x800u;
    goto atC095F5;
atC09589:
    if ((memory<u16>(ebp - 0x18) & 0x830u) != 0) goto atC09598;
    memory<u32>(ebp - 0x18) |= 0x800u;
atC09598:
    ecx = memory<u32>(ebp - 0x20);
    if (ecx != 0xFFFFFFFFu) goto atC095A5;
    ecx = 0x7FFFFFFFu;
atC095A5:
    edi += 4;
    { const u16 result = u16(memory<u16>(ebp - 0x18) & 0x810u); zero = result == 0; }
    memory<u32>(ebp - 0x2C) = edi;
    edi = memory<u32>(edi - 4);
    memory<u32>(ebp - 0x24) = edi;
    if (zero) goto atC0996C;
    if (edi != 0) goto atC095C9;
    eax = memory<u32>(0xE15CA4u);
    memory<u32>(ebp - 0x24) = eax;
atC095C9:
    eax = memory<u32>(ebp - 0x24);
    memory<u32>(ebp - 0x44) = 1;
    goto atC09961;
atC095D8:
    eax -= 0x58u;
    if (eax == 0) goto atC09815;
    --eax;
    --eax;
    if (eax == 0) goto atC09642;
    eax -= ecx;
    if (eax == 0) goto atC09550;
    --eax;
    --eax;
    if (eax != 0) goto atC0998E;
atC095F5:
    edi += 4;
    { const u16 result = u16(memory<u16>(ebp - 0x18) & 0x810u); zero = result == 0; }
    memory<u32>(ebp - 0x2C) = edi;
    if (zero) goto atC0962A;
    eax = memory<u16>(edi - 4);
    push(c, eax);
    push(c, 0x200u);
    eax = ebp - 0x14;
    push(c, eax);
    eax = ebp - 0x28;
    push(c, eax);
    enter(c, esp, 0xC27A32u, 0xC0961Au);
    esp += 0x10u;
    if (eax == 0) goto atC09637;
    memory<u32>(ebp - 0x68) = 1;
    goto atC09637;
atC0962A:
    setLow(eax, memory<u8>(edi - 4));
    memory<u8>(ebp - 0x14) = u8(u8(eax));
    memory<u32>(ebp - 0x28) = 1;
atC09637:
    eax = ebp - 0x14;
    memory<u32>(ebp - 0x24) = eax;
    goto atC0998E;
atC09642:
    eax = memory<u32>(edi);
    edi += 4;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ebp - 0x2C) = edi;
    if (zero) goto atC0967D;
    ecx = memory<u32>(eax + 4);
    if (ecx == 0) goto atC0967D;
    { const u16 result = u16(memory<u16>(ebp - 0x18) & 0x800u); zero = result == 0; }
    eax = u32(s32(s16(memory<u16>(eax))));
    memory<u32>(ebp - 0x24) = ecx;
    if (zero) goto atC09674;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    memory<u32>(ebp - 0x44) = 1;
    goto atC0998B;
atC09674:
    memory<u32>(ebp - 0x44) &= 0;
    goto atC0998B;
atC0967D:
    eax = memory<u32>(0xE15CA0u);
    memory<u32>(ebp - 0x24) = eax;
    push(c, eax);
atC09686:
    enter(c, esp, 0xC03DE0u, 0xC0968Bu);
    ecx = pop(c);
    goto atC0998B;
atC09691:
    { const u32 left = eax, right = 0x70u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC0981A;
    if (zero) goto atC09812;
    if (s32(eax) < 101) goto atC0998E;
    if (s32(eax) <= 103) goto atC09550;
    if (eax == 0x69u) goto atC0970C;
    if (eax == 0x6Eu) goto atC096D7;
    if (eax != 0x6Fu) goto atC0998E;
    { const u8 result = u8(memory<u8>(ebp - 0x18) & 0x80u); zero = result == 0; }
    memory<u32>(ebp - 0x28) = esi;
    if (zero) goto atC09717;
    memory<u32>(ebp - 0x18) |= 0x200u;
    goto atC09717;
atC096D7:
    esi = memory<u32>(edi);
    edi += 4;
    memory<u32>(ebp - 0x2C) = edi;
    enter(c, esp, 0xC278BDu, 0xC096E4u);
    if (eax == 0) goto atC09ABC;
    if ((memory<u8>(ebp - 0x18) & 0x20u) == 0) goto atC096FB;
    setWord(eax, memory<u16>(ebp - 0x34));
    memory<u16>(esi) = u16(u16(eax));
    goto atC09700;
atC096FB:
    eax = memory<u32>(ebp - 0x34);
    memory<u32>(esi) = eax;
atC09700:
    memory<u32>(ebp - 0x68) = 1;
    goto atC09A93;
atC0970C:
    memory<u32>(ebp - 0x18) |= 0x40u;
atC09710:
    memory<u32>(ebp - 0x28) = 0xAu;
atC09717:
    ecx = memory<u32>(ebp - 0x18);
    if (s16(u16(ecx)) >= 0) goto atC09864;
atC09723:
    edi += esi;
    eax = memory<u32>(edi - 8);
    edx = memory<u32>(edi - 4);
    goto atC09899;
atC09730:
    if (!zero) goto atC09740;
    if (u8(edx) != 0x67u) goto atC0977F;
    memory<u32>(ebp - 0x20) = 1;
    goto atC0977F;
atC09740:
    if (s32(memory<u32>(ebp - 0x20)) <= s32(eax)) goto atC09748;
    memory<u32>(ebp - 0x20) = eax;
atC09748:
    if (s32(memory<u32>(ebp - 0x20)) <= 163) goto atC0977F;
    esi = memory<u32>(ebp - 0x20);
    esi += 0x15Du;
    push(c, esi);
    enter(c, esp, 0xC0481Au, 0xC09760u);
    { const u32 result = u32(eax); zero = result == 0; }
    setLow(edx, memory<u8>(ebp - 0x19));
    ecx = pop(c);
    memory<u32>(ebp - 0x60) = eax;
    push(c, 8);
    if (zero) goto atC09777;
    memory<u32>(ebp - 0x24) = eax;
    memory<u32>(ebp - 0x6C) = esi;
    ebx = eax;
    goto atC0977E;
atC09777:
    memory<u32>(ebp - 0x20) = 0xA3u;
atC0977E:
    esi = pop(c);
atC0977F:
    edi += esi;
    eax = memory<u32>(edi - 8);
    memory<u32>(ebp - 0x80) = eax;
    eax = memory<u32>(edi - 4);
    memory<u32>(ebp - 0x7C) = eax;
    eax = ebp - 0x5C;
    push(c, eax);
    push(c, memory<u32>(ebp - 0x74));
    eax = u32(s32(s8(u8(edx))));
    push(c, memory<u32>(ebp - 0x20));
    memory<u32>(ebp - 0x2C) = edi;
    push(c, eax);
    push(c, memory<u32>(ebp - 0x6C));
    eax = ebp - 0x80;
    push(c, ebx);
    push(c, eax);
    push(c, memory<u32>(0xE15BE0u));
    enter(c, esp, 0xC04FDEu, 0xC097B1u);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    enter(c, esp, eax, 0xC097B4u);
    edi = memory<u32>(ebp - 0x18);
    esp += 0x1Cu;
    edi &= 0x80u;
    if (edi == 0) goto atC097DD;
    if (memory<u32>(ebp - 0x20) != 0) goto atC097DD;
    eax = ebp - 0x5C;
    push(c, eax);
    push(c, ebx);
    push(c, memory<u32>(0xE15BECu));
    enter(c, esp, 0xC04FDEu, 0xC097D8u);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    enter(c, esp, eax, 0xC097DBu);
    ecx = pop(c);
    ecx = pop(c);
atC097DD:
    if (memory<u8>(ebp - 0x19) != 0x67u) goto atC097FC;
    if (edi != 0) goto atC097FC;
    eax = ebp - 0x5C;
    push(c, eax);
    push(c, ebx);
    push(c, memory<u32>(0xE15BE8u));
    enter(c, esp, 0xC04FDEu, 0xC097F7u);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    enter(c, esp, eax, 0xC097FAu);
    ecx = pop(c);
    ecx = pop(c);
atC097FC:
    if (memory<u8>(ebx) != 0x2Du) goto atC0980C;
    memory<u32>(ebp - 0x18) |= 0x100u;
    ++ebx;
    memory<u32>(ebp - 0x24) = ebx;
atC0980C:
    push(c, ebx);
    goto atC09686;
atC09812:
    memory<u32>(ebp - 0x20) = esi;
atC09815:
    memory<u32>(ebp - 0x64) = ecx;
    goto atC0983B;
atC0981A:
    eax -= 0x73u;
    if (eax == 0) goto atC09598;
    --eax;
    --eax;
    if (eax == 0) goto atC09710;
    eax -= 3;
    if (eax != 0) goto atC0998E;
    memory<u32>(ebp - 0x64) = 0x27u;
atC0983B:
    { const u8 result = u8(memory<u8>(ebp - 0x18) & 0x80u); zero = result == 0; }
    memory<u32>(ebp - 0x28) = 0x10u;
    if (zero) goto atC09717;
    setLow(eax, memory<u8>(ebp - 0x64));
    setLow(eax, u8(eax) + 0x51u);
    memory<u8>(ebp - 0x38) = u8(0x30u);
    memory<u8>(ebp - 0x37) = u8(u8(eax));
    memory<u32>(ebp - 0x3C) = 2;
    goto atC09717;
atC09864:
    if ((u16(ecx) & 0x1000u) != 0) goto atC09723;
    edi += 4;
    if ((u8(ecx) & 0x20u) == 0) goto atC0988C;
    { const u8 result = u8(u8(ecx) & 0x40u); zero = result == 0; }
    memory<u32>(ebp - 0x2C) = edi;
    if (zero) goto atC09885;
    eax = u32(s32(s16(memory<u16>(edi - 4))));
    goto atC09889;
atC09885:
    eax = memory<u16>(edi - 4);
atC09889:
    edx = u32(s32(eax) >> 31);
    goto atC0989C;
atC0988C:
    { const u8 result = u8(u8(ecx) & 0x40u); zero = result == 0; }
    eax = memory<u32>(edi - 4);
    if (zero) goto atC09897;
    edx = u32(s32(eax) >> 31);
    goto atC09899;
atC09897:
    edx = 0;
atC09899:
    memory<u32>(ebp - 0x2C) = edi;
atC0989C:
    if ((u8(ecx) & 0x40u) == 0) goto atC098B9;
    { const u32 result = u32(edx); zero = result == 0; less = s32(result) < 0; }
    if (!less && !zero) goto atC098B9;
    if (less) goto atC098AB;
    { const u32 result = u32(eax); carry = false; }
    if (!carry) goto atC098B9;
atC098AB:
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    edx = edx + 0 + u32(carry);
    edx = 0 - edx;
    memory<u32>(ebp - 0x18) |= 0x100u;
atC098B9:
    { const u16 result = u16(memory<u16>(ebp - 0x18) & 0x9000u); zero = result == 0; }
    ebx = edx;
    edi = eax;
    if (!zero) goto atC098C7;
    ebx = 0;
atC098C7:
    if (s32(memory<u32>(ebp - 0x20)) >= 0) goto atC098D6;
    memory<u32>(ebp - 0x20) = 1;
    goto atC098E7;
atC098D6:
    memory<u32>(ebp - 0x18) &= 0xFFFFFFF7u;
    eax = 0x200u;
    if (s32(memory<u32>(ebp - 0x20)) <= s32(eax)) goto atC098E7;
    memory<u32>(ebp - 0x20) = eax;
atC098E7:
    eax = edi;
    eax |= ebx;
    if (eax != 0) goto atC098F0;
    memory<u32>(ebp - 0x3C) &= eax;
atC098F0:
    esi = ebp + 0x1EB;
atC098F6:
    eax = memory<u32>(ebp - 0x20);
    --memory<u32>(ebp - 0x20);
    if (s32(eax) > 0) goto atC09906;
    eax = edi;
    eax |= ebx;
    if (eax == 0) goto atC0992A;
atC09906:
    eax = memory<u32>(ebp - 0x28);
    edx = u32(s32(eax) >> 31);
    push(c, edx);
    push(c, eax);
    push(c, ebx);
    push(c, edi);
    enter(c, esp, 0xC0F730u, 0xC09913u);
    ecx += 0x30u;
    { const u32 left = ecx, right = 0x39u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp - 0x6C) = ebx;
    edi = eax;
    ebx = edx;
    if (less || zero) goto atC09925;
    ecx += memory<u32>(ebp - 0x64);
atC09925:
    memory<u8>(esi) = u8(u8(ecx));
    --esi;
    goto atC098F6;
atC0992A:
    eax = ebp + 0x1EB;
    eax -= esi;
    ++esi;
    { const u16 result = u16(memory<u16>(ebp - 0x18) & 0x200u); zero = result == 0; }
    memory<u32>(ebp - 0x28) = eax;
    memory<u32>(ebp - 0x24) = esi;
    if (zero) goto atC0998E;
    if (eax == 0) goto atC0994C;
    ecx = esi;
    if (memory<u8>(ecx) == 0x30u) goto atC0998E;
atC0994C:
    --memory<u32>(ebp - 0x24);
    ecx = memory<u32>(ebp - 0x24);
    memory<u8>(ecx) = u8(0x30u);
    ++eax;
    goto atC0998B;
atC09958:
    --ecx;
    if (memory<u16>(eax) == 0) goto atC09965;
    ++eax;
    ++eax;
atC09961:
    if (ecx != 0) goto atC09958;
atC09965:
    eax -= memory<u32>(ebp - 0x24);
    eax = u32(s32(eax) >> 1);
    goto atC0998B;
atC0996C:
    if (edi != 0) goto atC09978;
    eax = memory<u32>(0xE15CA0u);
    memory<u32>(ebp - 0x24) = eax;
atC09978:
    eax = memory<u32>(ebp - 0x24);
    goto atC09984;
atC0997D:
    --ecx;
    if (memory<u8>(eax) == 0) goto atC09988;
    ++eax;
atC09984:
    if (ecx != 0) goto atC0997D;
atC09988:
    eax -= memory<u32>(ebp - 0x24);
atC0998B:
    memory<u32>(ebp - 0x28) = eax;
atC0998E:
    if (memory<u32>(ebp - 0x68) != 0) goto atC09A93;
    eax = memory<u32>(ebp - 0x18);
    if ((u8(eax) & 0x40u) == 0) goto atC099C4;
    if ((u16(eax) & 0x100u) == 0) goto atC099AB;
    memory<u8>(ebp - 0x38) = u8(0x2Du);
    goto atC099BD;
atC099AB:
    if ((u8(eax) & 1) == 0) goto atC099B5;
    memory<u8>(ebp - 0x38) = u8(0x2Bu);
    goto atC099BD;
atC099B5:
    if ((u8(eax) & 2) == 0) goto atC099C4;
    memory<u8>(ebp - 0x38) = u8(0x20u);
atC099BD:
    memory<u32>(ebp - 0x3C) = 1;
atC099C4:
    ebx = memory<u32>(ebp - 0x40);
    ebx -= memory<u32>(ebp - 0x28);
    ebx -= memory<u32>(ebp - 0x3C);
    if ((memory<u8>(ebp - 0x18) & 0xCu) != 0) goto atC099E4;
    push(c, memory<u32>(ebp - 0x30));
    eax = ebp - 0x34;
    push(c, ebx);
    push(c, 0x20u);
    enter(c, esp, 0xC0910Fu, 0xC099E1u);
    esp += 0xCu;
atC099E4:
    push(c, memory<u32>(ebp - 0x3C));
    edi = memory<u32>(ebp - 0x30);
    eax = ebp - 0x34;
    ecx = ebp - 0x38;
    enter(c, esp, 0xC09133u, 0xC099F5u);  // write_string_00c09133
    { const u8 result = u8(memory<u8>(ebp - 0x18) & 8); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC09A11;
    if ((memory<u8>(ebp - 0x18) & 4) != 0) goto atC09A11;
    push(c, edi);
    push(c, ebx);
    push(c, 0x30u);
    eax = ebp - 0x34;
    enter(c, esp, 0xC0910Fu, 0xC09A0Eu);
    esp += 0xCu;
atC09A11:
    { const u32 left = memory<u32>(ebp - 0x44), right = 0, result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(ebp - 0x28);
    if (zero) goto atC09A6B;
    if (s32(eax) <= 0) goto atC09A6B;
    esi = memory<u32>(ebp - 0x24);
    memory<u32>(ebp - 0x6C) = eax;
atC09A24:
    eax = memory<u16>(esi);
    --memory<u32>(ebp - 0x6C);
    push(c, eax);
    push(c, 6);
    eax = ebp + 0x1EC;
    push(c, eax);
    eax = ebp - 0x78;
    ++esi;
    push(c, eax);
    ++esi;
    enter(c, esp, 0xC27A32u, 0xC09A3Fu);
    esp += 0x10u;
    if (eax != 0) goto atC09A65;
    if (memory<u32>(ebp - 0x78) == eax) goto atC09A65;
    push(c, memory<u32>(ebp - 0x78));
    eax = ebp - 0x34;
    ecx = ebp + 0x1EC;
    enter(c, esp, 0xC09133u, 0xC09A5Cu);  // write_string_00c09133
    { const u32 left = memory<u32>(ebp - 0x6C), right = 0, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (!zero) goto atC09A24;
    goto atC09A78;
atC09A65:
    memory<u32>(ebp - 0x34) |= 0xFFFFFFFFu;
    goto atC09A78;
atC09A6B:
    ecx = memory<u32>(ebp - 0x24);
    push(c, eax);
    eax = ebp - 0x34;
    enter(c, esp, 0xC09133u, 0xC09A77u);  // write_string_00c09133
    ecx = pop(c);
atC09A78:
    if (s32(memory<u32>(ebp - 0x34)) < 0) goto atC09A93;
    if ((memory<u8>(ebp - 0x18) & 4) == 0) goto atC09A93;
    push(c, edi);
    push(c, ebx);
    push(c, 0x20u);
    eax = ebp - 0x34;
    enter(c, esp, 0xC0910Fu, 0xC09A90u);
    esp += 0xCu;
atC09A93:
    if (memory<u32>(ebp - 0x60) == 0) goto atC09AA6;
    push(c, memory<u32>(ebp - 0x60));
    enter(c, esp, 0xBF9DC8u, 0xC09AA1u);  // _free_00bf9dc8
    memory<u32>(ebp - 0x60) &= 0;
    ecx = pop(c);
atC09AA6:
    ebx = memory<u32>(ebp - 0x4C);
    setLow(eax, memory<u8>(ebx));
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(ebp - 0x19) = u8(u8(eax));
    if (zero) goto atC09AD3;
    edi = memory<u32>(ebp - 0x2C);
    setLow(edx, u8(eax));
    goto atC092DC;
atC09ABC:
    enter(c, esp, 0xBFFB8Bu, 0xC09AC1u);  // LIBCRT_unmatched_00bffb8b
    memory<u32>(eax) = 0x16u;
    eax = 0;
    push(c, eax);
    push(c, eax);
    push(c, eax);
    push(c, eax);
    push(c, eax);
    goto atC091ED;
atC09AD3:
    esi = 0;
    if (memory<u32>(ebp - 0x48) == esi) goto atC09AE4;
    if (memory<u32>(ebp - 0x48) != 7) goto atC091DD;
atC09AE4:
    if (memory<u8>(ebp - 0x50) == 0) goto atC09AF1;
    eax = memory<u32>(ebp - 0x54);
    memory<u32>(eax + 0x70) &= 0xFFFFFFFDu;
atC09AF1:
    eax = memory<u32>(ebp - 0x34);
atC09AF4:
    ecx = memory<u32>(ebp + 0x1F4);
    edi = pop(c);
    esi = pop(c);
    ecx ^= ebp;
    ebx = pop(c);
    enter(c, esp, 0xBFE120u, 0xC09B04u);  // __security_check_cookie
    ebp += 0x1F8u;
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// C09B2D _validate_param_reuse_00c09b2d
void enter_C09B2D(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ebp;
    ebp = (entry - 4);
    setLow(edx, part<u8>(arg3, 0));
    word8 = esi;
    wordC = edi;
    edi = arg1;
    setLow(eax, memory<u8>(edi + 8));
    if (u8(eax) == 0x70u) goto atC09C49;
    if (u8(edx) == 0x70u) goto atC09C49;
    if (u8(eax) == 0x73u) goto atC09B58;
    if (u8(eax) == 0x53u) goto atC09B58;
    esi = 0;
    goto atC09B5B;
atC09B58:
    esi = 0;
    ++esi;
atC09B5B:
    if (u8(edx) == 0x73u) goto atC09B69;
    if (u8(edx) == 0x53u) goto atC09B69;
    ecx = 0;
    goto atC09B6C;
atC09B69:
    ecx = 0;
    ++ecx;
atC09B6C:
    if (esi != 0) goto atC09C1D;
    if (ecx != 0) goto atC09C45;
    if (u8(eax) == 0x64u) goto atC09BCE;
    if (u8(eax) == 0x69u) goto atC09BB2;
    if (u8(eax) == 0x6Fu) goto atC09BB2;
    if (u8(eax) == 0x75u) goto atC09BB2;
    if (u8(eax) == 0x78u) goto atC09BB2;
    if (u8(eax) == 0x58u) goto atC09BB2;
    if (u8(edx) == 0x64u) goto atC09BB2;
    if (u8(edx) == 0x69u) goto atC09BB2;
    if (u8(edx) == 0x6Fu) goto atC09BB2;
    if (u8(edx) == 0x75u) goto atC09BB2;
    if (u8(edx) == 0x78u) goto atC09BB2;
    if (u8(edx) != 0x58u) goto atC09C11;
atC09BB2:
    if (u8(eax) == 0x64u) goto atC09BCE;
    if (u8(eax) == 0x69u) goto atC09BCE;
    if (u8(eax) == 0x6Fu) goto atC09BCE;
    if (u8(eax) == 0x75u) goto atC09BCE;
    if (u8(eax) == 0x78u) goto atC09BCE;
    if (u8(eax) == 0x58u) goto atC09BCE;
    ecx = 0;
    goto atC09BD1;
atC09BCE:
    ecx = 0;
    ++ecx;
atC09BD1:
    if (u8(edx) == 0x64u) goto atC09BF3;
    if (u8(edx) == 0x69u) goto atC09BF3;
    if (u8(edx) == 0x6Fu) goto atC09BF3;
    if (u8(edx) == 0x75u) goto atC09BF3;
    if (u8(edx) == 0x78u) goto atC09BF3;
    if (u8(edx) == 0x58u) goto atC09BF3;
    eax = 0;
    goto atC09BF6;
atC09BF3:
    eax = 0;
    ++eax;
atC09BF6:
    if (ecx != eax) goto atC09C45;
    eax = memory<u32>(edi + 0xC);
    ecx = eax;
    ecx ^= arg4;
    if ((ecx & 0x10000u) != 0) goto atC09C45;
    eax ^= arg4;
    if ((u8(eax) & 0x20u) != 0) goto atC09C45;
atC09C11:
    ecx = memory<u32>(edi);
    eax = 0;
    setLow(eax, (ecx == arg2) ? 1 : 0);
    goto atC09C52;
atC09C1D:
    if (esi != ecx) goto atC09C45;
    ecx = memory<u32>(edi + 0xC);
    edx = arg4;
    eax = 0x810u;
    ecx &= eax;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    edx &= eax;
    ecx = 0 - ecx;
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    edx = 0 - edx;
    if (ecx != edx) goto atC09C45;
    eax = 0;
    ++eax;
    goto atC09C52;
atC09C45:
    eax = 0;
    goto atC09C52;
atC09C49:
    ecx = 0;
    setLow(ecx, (u8(eax) == u8(edx)) ? 1 : 0);
    eax = ecx;
atC09C52:
    edi = wordC;
    esi = word8;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C09CF7 get_int64_arg_00c09cf7
void enter_C09CF7(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    eax = arg1;
    memory<u32>(eax) += 8;
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx - 8);
    edx = memory<u32>(ecx - 4);
    c.esp = entry + 4; return;
}

// C09D07 _output_l_variant_00c09d07
void enter_C09D07(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp - 0x290;
    esp -= 0x8D0u;
    eax = memory<u32>(0xE15590u);
    eax ^= ebp;
    memory<u32>(ebp + 0x28C) = eax;
    eax = memory<u32>(ebp + 0x2A4);
    push(c, ebx);
    push(c, esi);
    esi = memory<u32>(ebp + 0x29C);
    push(c, edi);
    edi = memory<u32>(ebp + 0x298);
    push(c, memory<u32>(ebp + 0x2A0));
    ebx = 0;
    ecx = ebp + 0x54;
    memory<u32>(ebp + 0x20) = edi;
    memory<u32>(ebp + 0x50) = esi;
    memory<u32>(ebp + 0x7C) = eax;
    memory<u32>(ebp + 0x1C) = ebx;
    memory<u32>(ebp + 0x80) = ebx;
    memory<u32>(ebp + 0x38) = ebx;
    memory<u32>(ebp + 0x18) = ebx;
    memory<u32>(ebp + 0x30) = ebx;
    enter(c, esp, 0xBF7E24u, 0xC09D62u);
    memory<u32>(ebp + 0x6C) |= 0xFFFFFFFFu;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp + 0x34) = ebx;
    if (!zero) goto atC09D99;
atC09D6D:
    enter(c, esp, 0xBFFB8Bu, 0xC09D72u);  // LIBCRT_unmatched_00bffb8b
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    memory<u32>(eax) = 0x16u;
    enter(c, esp, 0xBF66EFu, 0xC09D82u);
    esp += 0x14u;
    { const u8 left = memory<u8>(ebp + 0x60), right = u8(ebx), result = u8(left - right); zero = result == 0; }
atC09D88:
    if (zero) goto atC09D91;
    eax = memory<u32>(ebp + 0x5C);
    memory<u32>(eax + 0x70) &= 0xFFFFFFFDu;
atC09D91:
    eax |= 0xFFFFFFFFu;
    goto atC0AC57;
atC09D99:
    if ((memory<u8>(edi + 0xC) & 0x40u) != 0) goto atC09E34;
    push(c, edi);
    enter(c, esp, 0xC0D24Eu, 0xC09DA9u);
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC09DDD;
    push(c, edi);
    enter(c, esp, 0xC0D24Eu, 0xC09DB5u);
    { const u32 left = eax, right = 0xFFFFFFFEu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC09DDD;
    push(c, edi);
    enter(c, esp, 0xC0D24Eu, 0xC09DC1u);
    eax = u32(s32(eax) >> 5);
    push(c, edi);
    esi = eax * 4 + 0x109EDA0;
    enter(c, esp, 0xC0D24Eu, 0xC09DD1u);
    eax &= 0x1Fu;
    eax = eax * 0x38u;
    eax += memory<u32>(esi);
    ecx = pop(c);
    ecx = pop(c);
    goto atC09DE2;
atC09DDD:
    eax = 0xE162C0u;
atC09DE2:
    if ((memory<u8>(eax + 0x24) & 0x7Fu) != 0) goto atC09D6D;
    push(c, edi);
    enter(c, esp, 0xC0D24Eu, 0xC09DEEu);
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC09E22;
    push(c, edi);
    enter(c, esp, 0xC0D24Eu, 0xC09DFAu);
    { const u32 left = eax, right = 0xFFFFFFFEu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC09E22;
    push(c, edi);
    enter(c, esp, 0xC0D24Eu, 0xC09E06u);
    eax = u32(s32(eax) >> 5);
    push(c, edi);
    esi = eax * 4 + 0x109EDA0;
    enter(c, esp, 0xC0D24Eu, 0xC09E16u);
    eax &= 0x1Fu;
    eax = eax * 0x38u;
    eax += memory<u32>(esi);
    ecx = pop(c);
    ecx = pop(c);
    goto atC09E27;
atC09E22:
    eax = 0xE162C0u;
atC09E27:
    if ((memory<u8>(eax + 0x24) & 0x80u) != 0) goto atC09D6D;
    esi = memory<u32>(ebp + 0x50);
atC09E34:
    if (esi == ebx) goto atC09D6D;
    memory<u32>(ebp + 0x4C) = ebx;
    memory<u32>(ebp) = esi;
    memory<u32>(ebp + 0x68) = ebx;
atC09E45:
    if (memory<u32>(ebp + 0x68) != 1) goto atC09E56;
    if (memory<u32>(ebp + 0x6C) == ebx) goto atC0AC47;
    ebx = 0;
atC09E56:
    eax = memory<u32>(ebp);
    memory<u32>(ebp + 0x3C) |= 0xFFFFFFFFu;
    memory<u32>(ebp + 0x78) |= 0xFFFFFFFFu;
    memory<u32>(ebp + 0x6C) |= 0xFFFFFFFFu;
    memory<u32>(ebp + 0x28) = ebx;
    setLow(edx, memory<u8>(eax));
    { const u8 result = u8(u8(edx)); zero = result == 0; }
    memory<u32>(ebp + 0x2C) = ebx;
    memory<u32>(ebp + 0x14) = ebx;
    memory<u32>(ebp + 0x40) = ebx;
    memory<u32>(ebp + 0x70) = ebx;
    memory<u32>(ebp + 0x50) = eax;
    memory<u8>(ebp + 0x64) = u8(u8(edx));
    if (zero) goto atC0AC37;
    esi = eax;
    goto atC09E8B;
atC09E88:
    setLow(edx, memory<u8>(ebp + 0x64));
atC09E8B:
    ++esi;
    edi = 0;
    { const u32 left = memory<u32>(ebp + 0x4C), right = edi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp + 0x50) = esi;
    if (less) goto atC0ABD8;
    setLow(eax, u8(edx));
    setLow(eax, u8(eax) - 0x20u);
    if (u8(eax) > 0x58u) goto atC09EB1;
    eax = u32(s32(s8(u8(edx))));
    eax = memory<u8>(eax + 0xD6A708);
    eax &= 0xFu;
    goto atC09EB3;
atC09EB1:
    eax = 0;
atC09EB3:
    ecx = memory<u32>(ebp + 0x2C);
    eax = eax * 9;
    eax = memory<u8>(eax + ecx + 0xD6A728);
    ebx = 0;
    eax = eax >> 4;
    ++ebx;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp + 0x2C) = eax;
    if (!zero) goto atC09F78;
    if (memory<u8>(esi) == 0x25u) goto atC09F6E;
    if (memory<u32>(ebp + 0x6C) != 0xFFFFFFFFu) goto atC09F21;
    push(c, 0xAu);
    eax = ebp + 0x34;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0xC03468u, 0xC09EEDu);
    esp += 0xCu;
    if (s32(eax) <= 0) goto atC09F1B;
    eax = memory<u32>(ebp + 0x34);
    if (memory<u8>(eax) != 0x24u) goto atC09F1B;
    if (memory<u32>(ebp + 0x68) != edi) goto atC09F16;
    push(c, 0x640u);
    eax = ebp - 0x640;
    push(c, edi);
    push(c, eax);
    enter(c, esp, 0xBF79F0u, 0xC09F13u);  // _memset
    esp += 0xCu;
atC09F16:
    memory<u32>(ebp + 0x6C) = ebx;
    goto atC09F26;
atC09F1B:
    setLow(edx, memory<u8>(ebp + 0x64));
    memory<u32>(ebp + 0x6C) = edi;
atC09F21:
    if (memory<u32>(ebp + 0x6C) != ebx) goto atC09F6E;
atC09F26:
    push(c, 0xAu);
    eax = ebp + 0x34;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0xC03468u, 0xC09F32u);
    ecx = memory<u32>(ebp + 0x34);
    esp += 0xCu;
    --eax;
    { const u32 left = memory<u32>(ebp + 0x68), right = edi, result = u32(left - right); zero = result == 0; }
    edx = ecx + 1;
    memory<u32>(ebp + 0x78) = eax;
    memory<u32>(ebp + 0x50) = edx;
    if (!zero) goto atC09F69;
    if (s32(eax) < s32(edi)) goto atC0A5E2;
    if (memory<u8>(ecx) != 0x24u) goto atC0A5E2;
    if (s32(eax) >= 100) goto atC0A5E2;
    if (s32(eax) <= s32(memory<u32>(ebp + 0x3C))) goto atC09F69;
    memory<u32>(ebp + 0x3C) = eax;
atC09F69:
    esi = edx;
    setLow(edx, memory<u8>(ebp + 0x64));
atC09F6E:
    eax = memory<u32>(ebp + 0x2C);
    switch (eax) {
    case 0: goto atC09F8C;
    case 1: goto atC09FB2;
    case 2: goto atC09FD0;
    case 3: goto atC0A02D;
    case 4: goto atC0A0E3;
    case 5: goto atC0A0EB;
    case 6: goto atC0A174;
    case 7: goto atC0A277;
    default: x32::trap(c, 0xC09F71u); return;
    }
atC09F78:
    if (eax == 8) goto atC0A5E2;
    if (eax > 7) goto atC0ABC6;
    goto atC09F6E;
atC09F8C:
    if (memory<u32>(ebp + 0x68) != edi) goto atC09F9A;
    if (memory<u32>(ebp + 0x6C) == ebx) goto atC0ABC6;
atC09F9A:
    if (memory<u32>(ebp + 0x68) != ebx) goto atC0A224;
    if (memory<u32>(ebp + 0x6C) != 0xFFFFFFFFu) goto atC0A224;
    goto atC0ABC6;
atC09FB2:
    memory<u32>(ebp + 0x70) |= 0xFFFFFFFFu;
    memory<u32>(ebp + 0x10) = edi;
    memory<u32>(ebp + 0x18) = edi;
    memory<u32>(ebp + 0x40) = edi;
    memory<u32>(ebp + 0x38) = edi;
    memory<u32>(ebp + 0x80) = edi;
    memory<u32>(ebp + 0x30) = edi;
    goto atC0ABC6;
atC09FD0:
    eax = u32(s32(s8(u8(edx))));
    eax -= 0x20u;
    if (eax == 0) goto atC0A021;
    eax -= 3;
    if (eax == 0) goto atC0A012;
    eax -= 8;
    if (eax == 0) goto atC0A007;
    --eax;
    --eax;
    if (eax == 0) goto atC09FFB;
    eax -= 3;
    if (eax != 0) goto atC0ABC6;
    memory<u32>(ebp + 0x80) |= 8;
    goto atC0ABC6;
atC09FFB:
    memory<u32>(ebp + 0x80) |= 4;
    goto atC0ABC6;
atC0A007:
    memory<u32>(ebp + 0x80) |= ebx;
    goto atC0ABC6;
atC0A012:
    memory<u32>(ebp + 0x80) |= 0x80u;
    goto atC0ABC6;
atC0A021:
    memory<u32>(ebp + 0x80) |= 2;
    goto atC0ABC6;
atC0A02D:
    if (u8(edx) != 0x2Au) goto atC0A0CE;
    if (memory<u32>(ebp + 0x6C) != edi) goto atC0A047;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u32>(eax - 4);
    goto atC0A0B4;
atC0A047:
    push(c, 0xAu);
    eax = ebp + 0x34;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0xC03468u, 0xC0A053u);
    ecx = memory<u32>(ebp + 0x34);
    esp += 0xCu;
    --eax;
    { const u32 left = memory<u32>(ebp + 0x68), right = edi, result = u32(left - right); zero = result == 0; }
    edx = ecx + 1;
    memory<u32>(ebp + 0x50) = edx;
    if (!zero) goto atC0A0A8;
atC0A065:
    if (s32(eax) < s32(edi)) goto atC0A5E2;
    if (memory<u8>(ecx) != 0x24u) goto atC0A5E2;
    if (s32(memory<u32>(ebp + 0x78)) >= 100) goto atC0A5E2;
    if (s32(eax) <= s32(memory<u32>(ebp + 0x3C))) goto atC0A088;
    memory<u32>(ebp + 0x3C) = eax;
atC0A088:
    eax = eax << 4;
    ecx = ebp + eax - 0x640;
    if (memory<u32>(ecx) == edi) goto atC0A143;
    push(c, memory<u32>(ebp + 0x80));
    push(c, 0x2Au);
    push(c, ebx);
    goto atC0A5D1;
atC0A0A8:
    eax = eax << 4;
    eax = memory<u32>(ebp + eax - 0x63C);
    eax = memory<u32>(eax);
atC0A0B4:
    { const u32 left = eax, right = edi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp + 0x40) = eax;
    if (!less) goto atC0ABC6;
    memory<u32>(ebp + 0x80) |= 4;
    memory<u32>(ebp + 0x40) = 0 - memory<u32>(ebp + 0x40);
    goto atC0ABC6;
atC0A0CE:
    eax = memory<u32>(ebp + 0x40);
    eax = eax * 0xAu;
    ecx = u32(s32(s8(u8(edx))));
    eax = eax + ecx - 0x30;
    memory<u32>(ebp + 0x40) = eax;
    goto atC0ABC6;
atC0A0E3:
    memory<u32>(ebp + 0x70) = edi;
    goto atC0ABC6;
atC0A0EB:
    if (u8(edx) != 0x2Au) goto atC0A15F;
    if (memory<u32>(ebp + 0x6C) != edi) goto atC0A101;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u32>(eax - 4);
    goto atC0A12F;
atC0A101:
    push(c, 0xAu);
    eax = ebp + 0x34;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0xC03468u, 0xC0A10Du);
    ecx = memory<u32>(ebp + 0x34);
    esp += 0xCu;
    --eax;
    { const u32 left = memory<u32>(ebp + 0x68), right = edi, result = u32(left - right); zero = result == 0; }
    edx = ecx + 1;
    memory<u32>(ebp + 0x50) = edx;
    if (zero) goto atC0A065;
    eax = eax << 4;
    eax = memory<u32>(ebp + eax - 0x63C);
    eax = memory<u32>(eax);
atC0A12F:
    { const u32 left = eax, right = edi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp + 0x70) = eax;
    if (!less) goto atC0ABC6;
    memory<u32>(ebp + 0x70) |= 0xFFFFFFFFu;
    goto atC0ABC6;
atC0A143:
    memory<u32>(ecx) = ebx;
    memory<u8>(ebp + eax - 0x638) = u8(0x2Au);
atC0A14D:
    ecx = memory<u32>(ebp + 0x80);
    memory<u32>(ebp + eax - 0x634) = ecx;
    goto atC0ABC6;
atC0A15F:
    eax = memory<u32>(ebp + 0x70);
    eax = eax * 0xAu;
    ecx = u32(s32(s8(u8(edx))));
    eax = eax + ecx - 0x30;
    memory<u32>(ebp + 0x70) = eax;
    goto atC0ABC6;
atC0A174:
    if (u8(edx) == 0x49u) goto atC0A1CB;
    if (u8(edx) == 0x68u) goto atC0A1BF;
    if (u8(edx) == 0x6Cu) goto atC0A19B;
    if (u8(edx) != 0x77u) goto atC0ABC6;
    memory<u32>(ebp + 0x80) |= 0x800u;
    goto atC0ABC6;
atC0A19B:
    if (memory<u8>(esi) != 0x6Cu) goto atC0A1B3;
    ++esi;
    memory<u32>(ebp + 0x80) |= 0x1000u;
    memory<u32>(ebp + 0x50) = esi;
    goto atC0ABC6;
atC0A1B3:
    memory<u32>(ebp + 0x80) |= 0x10u;
    goto atC0ABC6;
atC0A1BF:
    memory<u32>(ebp + 0x80) |= 0x20u;
    goto atC0ABC6;
atC0A1CB:
    setLow(eax, memory<u8>(esi));
    if (u8(eax) != 0x36u) goto atC0A1EB;
    if (memory<u8>(esi + 1) != 0x34u) goto atC0A1EB;
    ++esi;
    ++esi;
    memory<u32>(ebp + 0x80) |= 0x8000u;
    memory<u32>(ebp + 0x50) = esi;
    goto atC0ABC6;
atC0A1EB:
    if (u8(eax) != 0x33u) goto atC0A209;
    if (memory<u8>(esi + 1) != 0x32u) goto atC0A209;
    ++esi;
    ++esi;
    memory<u32>(ebp + 0x80) &= 0xFFFF7FFFu;
    memory<u32>(ebp + 0x50) = esi;
    goto atC0ABC6;
atC0A209:
    if (u8(eax) == 0x64u) goto atC0A268;
    if (u8(eax) == 0x69u) goto atC0A268;
    if (u8(eax) == 0x6Fu) goto atC0A268;
    if (u8(eax) == 0x75u) goto atC0A268;
    if (u8(eax) == 0x78u) goto atC0A268;
    if (u8(eax) == 0x58u) goto atC0A268;
    memory<u32>(ebp + 0x2C) = edi;
atC0A224:
    eax = ebp + 0x54;
    push(c, eax);
    eax = u8(edx);
    push(c, eax);
    memory<u32>(ebp + 0x30) = edi;
    enter(c, esp, 0xBFD45Au, 0xC0A234u);
    ecx = pop(c);
    { const u32 result = u32(eax); zero = result == 0; }
    setLow(eax, memory<u8>(ebp + 0x64));
    ecx = pop(c);
    if (zero) goto atC0A258;
    ecx = memory<u32>(ebp + 0x20);
    esi = ebp + 0x4C;
    enter(c, esp, 0xC09C56u, 0xC0A248u);
    eax = memory<u32>(ebp + 0x50);
    setLow(eax, memory<u8>(eax));
    ++memory<u32>(ebp + 0x50);
    if (u8(eax) == 0) goto atC0A5E2;
atC0A258:
    ecx = memory<u32>(ebp + 0x20);
    esi = ebp + 0x4C;
    enter(c, esp, 0xC09C56u, 0xC0A263u);
    goto atC0ABC6;
atC0A268:
    memory<u32>(ebp + 0x80) |= 0x10000u;
    goto atC0ABC6;
atC0A277:
    eax = u32(s32(s8(u8(edx))));
    { const u32 left = eax, right = 0x64u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC0A4BC;
    if (zero) goto atC0A58D;
    { const u32 left = eax, right = 0x53u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC0A354;
    if (zero) goto atC0A31A;
    eax -= 0x41u;
    if (eax == 0) goto atC0A2B0;
    push(c, 2);
    esi = pop(c);
    eax -= esi;
    if (eax == 0) goto atC0A303;
    eax -= esi;
    if (eax == 0) goto atC0A2B0;
    eax -= esi;
    if (eax != 0) goto atC0AA94;
atC0A2B0:
    setLow(edx, u8(edx) + 0x20u);
    memory<u32>(ebp + 0x10) = ebx;
    memory<u8>(ebp + 0x64) = u8(u8(edx));
atC0A2B9:
    memory<u32>(ebp + 0x80) |= 0x40u;
    if (memory<u32>(ebp + 0x6C) != ebx) goto atC0A603;
    if (memory<u32>(ebp + 0x68) != edi) goto atC0A603;
    if (memory<u32>(ebp + 0x78) > 0x63u) goto atC0A5E2;
    eax = memory<u32>(ebp + 0x78);
    eax = eax << 4;
    ecx = ebp + eax - 0x640;
    if (memory<u32>(ecx) != edi) goto atC0A5C6;
    memory<u32>(ecx) = 8;
    memory<u8>(ebp + eax - 0x638) = u8(u8(edx));
    goto atC0A14D;
atC0A303:
    if ((memory<u16>(ebp + 0x80) & 0x830u) != 0) goto atC0A379;
    memory<u32>(ebp + 0x80) |= 0x800u;
    goto atC0A379;
atC0A31A:
    if ((memory<u16>(ebp + 0x80) & 0x830u) != 0) goto atC0A32F;
    memory<u32>(ebp + 0x80) |= 0x800u;
atC0A32F:
    ecx = memory<u32>(ebp + 0x70);
    if (ecx != 0xFFFFFFFFu) goto atC0A33C;
    ecx = 0x7FFFFFFFu;
atC0A33C:
    if (memory<u32>(ebp + 0x6C) != edi) goto atC0A9FF;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u32>(eax - 4);
    goto atC0AA20;
atC0A354:
    eax -= 0x58u;
    if (eax == 0) goto atC0A72E;
    --eax;
    --eax;
    if (eax == 0) goto atC0A444;
    eax -= 7;
    if (eax == 0) goto atC0A2B9;
    --eax;
    --eax;
    if (eax != 0) goto atC0AA94;
    push(c, 2);
    esi = pop(c);
atC0A379:
    if ((memory<u16>(ebp + 0x80) & 0x810u) == 0) goto atC0A3F8;
    if (memory<u32>(ebp + 0x6C) != edi) goto atC0A396;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u16>(eax - 4);
    goto atC0A3D6;
atC0A396:
    if (memory<u32>(ebp + 0x78) > 0x63u) goto atC0A5E2;
    eax = memory<u32>(ebp + 0x78);
    eax = eax << 4;
    if (memory<u32>(ebp + 0x68) != edi) goto atC0A3CC;
    ecx = ebp + eax - 0x640;
    if (memory<u32>(ecx) != edi) goto atC0A3BD;
    memory<u32>(ecx) = esi;
    goto atC0AA48;
atC0A3BD:
    push(c, memory<u32>(ebp + 0x80));
    push(c, memory<u32>(ebp + 0x64));
    push(c, esi);
    goto atC0A907;
atC0A3CC:
    eax = memory<u32>(ebp + eax - 0x63C);
    eax = memory<u16>(eax);
atC0A3D6:
    push(c, eax);
    push(c, 0x200u);
    eax = ebp + 0x84;
    push(c, eax);
    eax = ebp + 0x28;
    push(c, eax);
    enter(c, esp, 0xC27A32u, 0xC0A3ECu);
    esp += 0x10u;
    if (eax == 0) goto atC0A436;
    memory<u32>(ebp + 0x18) = ebx;
    goto atC0A436;
atC0A3F8:
    if (memory<u32>(ebp + 0x6C) != edi) goto atC0A40A;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u16>(eax - 4);
    goto atC0A42D;
atC0A40A:
    if (memory<u32>(ebp + 0x78) > 0x63u) goto atC0A5E2;
    eax = memory<u32>(ebp + 0x78);
    eax = eax << 4;
    if (memory<u32>(ebp + 0x68) == edi) goto atC0A8EB;
    eax = memory<u32>(ebp + eax - 0x63C);
    eax = memory<u16>(eax);
atC0A42D:
    memory<u8>(ebp + 0x84) = u8(u8(eax));
    memory<u32>(ebp + 0x28) = ebx;
atC0A436:
    eax = ebp + 0x84;
    memory<u32>(ebp + 0x74) = eax;
    goto atC0AA94;
atC0A444:
    if (memory<u32>(ebp + 0x6C) != edi) goto atC0A455;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u32>(eax - 4);
    goto atC0A477;
atC0A455:
    if (memory<u32>(ebp + 0x78) > 0x63u) goto atC0A5E2;
    eax = memory<u32>(ebp + 0x78);
    eax = eax << 4;
    if (memory<u32>(ebp + 0x68) == edi) goto atC0A53D;
    eax = memory<u32>(ebp + eax - 0x63C);
    eax = memory<u32>(eax);
atC0A477:
    if (eax == edi) goto atC0A4A8;
    ecx = memory<u32>(eax + 4);
    if (ecx == edi) goto atC0A4A8;
    { const u16 result = u16(memory<u16>(ebp + 0x80) & 0x800u); zero = result == 0; }
    eax = u32(s32(s16(memory<u16>(eax))));
    memory<u32>(ebp + 0x74) = ecx;
    if (zero) goto atC0A4A0;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    memory<u32>(ebp + 0x30) = ebx;
    goto atC0AA91;
atC0A4A0:
    memory<u32>(ebp + 0x30) = edi;
    goto atC0AA91;
atC0A4A8:
    eax = memory<u32>(0xE15CA0u);
    memory<u32>(ebp + 0x74) = eax;
    push(c, eax);
atC0A4B1:
    enter(c, esp, 0xC03DE0u, 0xC0A4B6u);
    ecx = pop(c);
    goto atC0AA91;
atC0A4BC:
    { const u32 left = eax, right = 0x70u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC0A737;
    if (zero) goto atC0A727;
    if (s32(eax) < 101) goto atC0AA94;
    if (s32(eax) <= 103) goto atC0A2B9;
    if (eax == 0x69u) goto atC0A58D;
    if (eax == 0x6Eu) goto atC0A517;
    if (eax != 0x6Fu) goto atC0AA94;
    { const u8 result = u8(memory<u8>(ebp + 0x80) & 0x80u); zero = result == 0; }
    memory<u32>(ebp + 0x44) = 8;
    if (zero) goto atC0A59B;
    memory<u32>(ebp + 0x80) |= 0x200u;
    goto atC0A59B;
atC0A517:
    if (memory<u32>(ebp + 0x6C) != edi) goto atC0A528;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    esi = memory<u32>(eax - 4);
    goto atC0A565;
atC0A528:
    if (memory<u32>(ebp + 0x78) > 0x63u) goto atC0A5E2;
    eax = memory<u32>(ebp + 0x78);
    eax = eax << 4;
    if (memory<u32>(ebp + 0x68) != edi) goto atC0A55C;
atC0A53D:
    ecx = ebp + eax - 0x640;
    if (memory<u32>(ecx) == edi) goto atC0AA42;
    push(c, memory<u32>(ebp + 0x80));
    push(c, memory<u32>(ebp + 0x64));
    push(c, 3);
    goto atC0A907;
atC0A55C:
    eax = memory<u32>(ebp + eax - 0x63C);
    esi = memory<u32>(eax);
atC0A565:
    enter(c, esp, 0xC278BDu, 0xC0A56Au);
    if (eax == 0) goto atC0A5E2;
    if ((memory<u8>(ebp + 0x80) & 0x20u) == 0) goto atC0A580;
    setWord(eax, memory<u16>(ebp + 0x4C));
    memory<u16>(esi) = u16(u16(eax));
    goto atC0A585;
atC0A580:
    eax = memory<u32>(ebp + 0x4C);
    memory<u32>(esi) = eax;
atC0A585:
    memory<u32>(ebp + 0x18) = ebx;
    goto atC0AA94;
atC0A58D:
    memory<u32>(ebp + 0x80) |= 0x40u;
atC0A594:
    memory<u32>(ebp + 0x44) = 0xAu;
atC0A59B:
    eax = memory<u32>(ebp + 0x80);
    if (s16(u16(eax)) >= 0) goto atC0A7BF;
    if (memory<u32>(ebp + 0x6C) != edi) goto atC0A784;
atC0A5B3:
    ecx = memory<u32>(ebp + 0x7C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(ecx + 4);
    ecx += 8;
    memory<u32>(ebp + 0x7C) = ecx;
    goto atC0A928;
atC0A5C6:
    push(c, memory<u32>(ebp + 0x80));
    push(c, memory<u32>(ebp + 0x64));
    push(c, 8);
atC0A5D1:
    push(c, ecx);
    enter(c, esp, 0xC09B2Du, 0xC0A5D7u);  // _validate_param_reuse_00c09b2d
    esp += 0x10u;
    if (eax != 0) goto atC0ABC6;
atC0A5E2:
    enter(c, esp, 0xBFFB8Bu, 0xC0A5E7u);  // LIBCRT_unmatched_00bffb8b
    push(c, edi);
    push(c, edi);
    push(c, edi);
    push(c, edi);
    push(c, edi);
    memory<u32>(eax) = 0x16u;
    enter(c, esp, 0xBF66EFu, 0xC0A5F7u);
    esp += 0x14u;
    { const u8 left = memory<u8>(ebp + 0x60), right = 0, result = u8(left - right); zero = result == 0; }
    goto atC09D88;
atC0A603:
    { const u32 left = memory<u32>(ebp + 0x70), right = edi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = ebp + 0x84;
    memory<u32>(ebp + 0x74) = eax;
    eax = 0x200u;
    memory<u32>(ebp + 0x44) = eax;
    if (!less) goto atC0A622;
    memory<u32>(ebp + 0x70) = 6;
    goto atC0A62C;
atC0A622:
    if (!zero) goto atC0A63C;
    if (u8(edx) != 0x67u) goto atC0A62C;
atC0A629:
    memory<u32>(ebp + 0x70) = ebx;
atC0A62C:
    if (memory<u32>(ebp + 0x6C) != edi) goto atC0A670;
    eax = memory<u32>(ebp + 0x7C);
    eax += 8;
    memory<u32>(ebp + 0x7C) = eax;
    goto atC0A68A;
atC0A63C:
    if (s32(memory<u32>(ebp + 0x70)) <= s32(eax)) goto atC0A644;
    memory<u32>(ebp + 0x70) = eax;
atC0A644:
    ebx = 0xA3u;
    if (s32(memory<u32>(ebp + 0x70)) <= s32(ebx)) goto atC0A62C;
    esi = memory<u32>(ebp + 0x70);
    esi += 0x15Du;
    push(c, esi);
    enter(c, esp, 0xC0481Au, 0xC0A65Du);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    setLow(edx, memory<u8>(ebp + 0x64));
    ecx = pop(c);
    memory<u32>(ebp + 0x14) = eax;
    if (zero) goto atC0A629;
    memory<u32>(ebp + 0x74) = eax;
    memory<u32>(ebp + 0x44) = esi;
    goto atC0A62C;
atC0A670:
    if (memory<u32>(ebp + 0x78) > 0x63u) goto atC0A5E2;
    eax = memory<u32>(ebp + 0x78);
    eax = eax << 4;
    eax = memory<u32>(ebp + eax - 0x63C);
    eax += 8;
atC0A68A:
    ecx = memory<u32>(eax - 8);
    memory<u32>(ebp + 4) = ecx;
    eax = memory<u32>(eax - 4);
    memory<u32>(ebp + 8) = eax;
    eax = ebp + 0x54;
    push(c, eax);
    push(c, memory<u32>(ebp + 0x10));
    eax = u32(s32(s8(u8(edx))));
    push(c, memory<u32>(ebp + 0x70));
    push(c, eax);
    push(c, memory<u32>(ebp + 0x44));
    eax = ebp + 4;
    push(c, memory<u32>(ebp + 0x74));
    push(c, eax);
    push(c, memory<u32>(0xE15BE0u));
    enter(c, esp, 0xC04FDEu, 0xC0A6B9u);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    enter(c, esp, eax, 0xC0A6BCu);
    esi = memory<u32>(ebp + 0x80);
    esp += 0x1Cu;
    esi &= 0x80u;
    if (esi == 0) goto atC0A6E9;
    if (memory<u32>(ebp + 0x70) != edi) goto atC0A6E9;
    eax = ebp + 0x54;
    push(c, eax);
    push(c, memory<u32>(ebp + 0x74));
    push(c, memory<u32>(0xE15BECu));
    enter(c, esp, 0xC04FDEu, 0xC0A6E4u);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    enter(c, esp, eax, 0xC0A6E7u);
    ecx = pop(c);
    ecx = pop(c);
atC0A6E9:
    if (memory<u8>(ebp + 0x64) != 0x67u) goto atC0A70A;
    if (esi != edi) goto atC0A70A;
    eax = ebp + 0x54;
    push(c, eax);
    push(c, memory<u32>(ebp + 0x74));
    push(c, memory<u32>(0xE15BE8u));
    enter(c, esp, 0xC04FDEu, 0xC0A705u);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    enter(c, esp, eax, 0xC0A708u);
    ecx = pop(c);
    ecx = pop(c);
atC0A70A:
    eax = memory<u32>(ebp + 0x74);
    if (memory<u8>(eax) != 0x2Du) goto atC0A71F;
    memory<u32>(ebp + 0x80) |= 0x100u;
    ++memory<u32>(ebp + 0x74);
atC0A71F:
    push(c, memory<u32>(ebp + 0x74));
    goto atC0A4B1;
atC0A727:
    memory<u32>(ebp + 0x70) = 8;
atC0A72E:
    memory<u32>(ebp + 0x1C) = 7;
    goto atC0A758;
atC0A737:
    eax -= 0x73u;
    if (eax == 0) goto atC0A32F;
    --eax;
    --eax;
    if (eax == 0) goto atC0A594;
    eax -= 3;
    if (eax != 0) goto atC0AA94;
    memory<u32>(ebp + 0x1C) = 0x27u;
atC0A758:
    { const u8 result = u8(memory<u8>(ebp + 0x80) & 0x80u); zero = result == 0; }
    memory<u32>(ebp + 0x44) = 0x10u;
    if (zero) goto atC0A59B;
    setLow(eax, memory<u8>(ebp + 0x1C));
    setLow(eax, u8(eax) + 0x51u);
    memory<u8>(ebp + 0x48) = u8(0x30u);
    memory<u8>(ebp + 0x49) = u8(u8(eax));
    memory<u32>(ebp + 0x38) = 2;
    goto atC0A59B;
atC0A784:
    if (memory<u32>(ebp + 0x78) > 0x63u) goto atC0A5E2;
    eax = memory<u32>(ebp + 0x78);
    eax = eax << 4;
    if (memory<u32>(ebp + 0x68) != edi) goto atC0A809;
    ecx = ebp + eax - 0x640;
    if (memory<u32>(ecx) != edi) goto atC0A7AF;
    memory<u32>(ecx) = 4;
    goto atC0AA48;
atC0A7AF:
    push(c, memory<u32>(ebp + 0x80));
    push(c, memory<u32>(ebp + 0x64));
    push(c, 4);
    goto atC0A907;
atC0A7BF:
    if ((u16(eax) & 0x1000u) == 0) goto atC0A81A;
    if (memory<u32>(ebp + 0x6C) == edi) goto atC0A5B3;
    if (memory<u32>(ebp + 0x78) > 0x63u) goto atC0A5E2;
    eax = memory<u32>(ebp + 0x78);
    eax = eax << 4;
    if (memory<u32>(ebp + 0x68) != edi) goto atC0A809;
    ecx = ebp + eax - 0x640;
    if (memory<u32>(ecx) != edi) goto atC0A7F9;
    memory<u32>(ecx) = 5;
    goto atC0AA48;
atC0A7F9:
    push(c, memory<u32>(ebp + 0x80));
    push(c, memory<u32>(ebp + 0x64));
    push(c, 5);
    goto atC0A907;
atC0A809:
    ecx = memory<u32>(ebp + eax - 0x63C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(ecx + 4);
    goto atC0A928;
atC0A81A:
    if ((u8(eax) & 0x20u) == 0) goto atC0A88F;
    if ((u8(eax) & 0x40u) == 0) goto atC0A85C;
    if (memory<u32>(ebp + 0x6C) != edi) goto atC0A837;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = u32(s32(s16(memory<u16>(eax - 4))));
    goto atC0A8C2;
atC0A837:
    if (memory<u32>(ebp + 0x78) > 0x63u) goto atC0A5E2;
    eax = memory<u32>(ebp + 0x78);
    eax = eax << 4;
    if (memory<u32>(ebp + 0x68) == edi) goto atC0A8EB;
    eax = memory<u32>(ebp + eax - 0x63C);
    eax = u32(s32(s16(memory<u16>(eax))));
    goto atC0A8C2;
atC0A85C:
    if (memory<u32>(ebp + 0x6C) != edi) goto atC0A86E;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u16>(eax - 4);
    goto atC0A8C2;
atC0A86E:
    if (memory<u32>(ebp + 0x78) > 0x63u) goto atC0A5E2;
    eax = memory<u32>(ebp + 0x78);
    eax = eax << 4;
    if (memory<u32>(ebp + 0x68) == edi) goto atC0A8EB;
    eax = memory<u32>(ebp + eax - 0x63C);
    eax = memory<u16>(eax);
    goto atC0A8C2;
atC0A88F:
    if ((u8(eax) & 0x40u) == 0) goto atC0A8C5;
    if (memory<u32>(ebp + 0x6C) != edi) goto atC0A8A4;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u32>(eax - 4);
    goto atC0A8C2;
atC0A8A4:
    if (memory<u32>(ebp + 0x78) > 0x63u) goto atC0A5E2;
    eax = memory<u32>(ebp + 0x78);
    eax = eax << 4;
    if (memory<u32>(ebp + 0x68) == edi) goto atC0A8EB;
    eax = memory<u32>(ebp + eax - 0x63C);
    eax = memory<u32>(eax);
atC0A8C2:
    edx = u32(s32(eax) >> 31);
    goto atC0A928;
atC0A8C5:
    if (memory<u32>(ebp + 0x6C) != edi) goto atC0A8D6;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u32>(eax - 4);
    goto atC0A926;
atC0A8D6:
    if (memory<u32>(ebp + 0x78) > 0x63u) goto atC0A5E2;
    eax = memory<u32>(ebp + 0x78);
    eax = eax << 4;
    if (memory<u32>(ebp + 0x68) != edi) goto atC0A91D;
atC0A8EB:
    ecx = ebp + eax - 0x640;
    if (memory<u32>(ecx) != edi) goto atC0A8FD;
    memory<u32>(ecx) = ebx;
    goto atC0AA48;
atC0A8FD:
    push(c, memory<u32>(ebp + 0x80));
    push(c, memory<u32>(ebp + 0x64));
    push(c, ebx);
atC0A907:
    push(c, ecx);
    enter(c, esp, 0xC09B2Du, 0xC0A90Du);  // _validate_param_reuse_00c09b2d
    esp += 0x10u;
    if (eax == 0) goto atC0A5E2;
    goto atC0AA94;
atC0A91D:
    eax = memory<u32>(ebp + eax - 0x63C);
    eax = memory<u32>(eax);
atC0A926:
    edx = 0;
atC0A928:
    if ((memory<u8>(ebp + 0x80) & 0x40u) == 0) goto atC0A94C;
    { const u32 left = edx, right = edi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC0A94C;
    if (less) goto atC0A93B;
    if (eax >= edi) goto atC0A94C;
atC0A93B:
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    edx = edx + 0 + u32(carry);
    edx = 0 - edx;
    memory<u32>(ebp + 0x80) |= 0x100u;
atC0A94C:
    { const u16 result = u16(memory<u16>(ebp + 0x80) & 0x9000u); zero = result == 0; }
    ebx = edx;
    edi = eax;
    if (!zero) goto atC0A95D;
    ebx = 0;
atC0A95D:
    if (s32(memory<u32>(ebp + 0x70)) >= 0) goto atC0A96C;
    memory<u32>(ebp + 0x70) = 1;
    goto atC0A980;
atC0A96C:
    memory<u32>(ebp + 0x80) &= 0xFFFFFFF7u;
    eax = 0x200u;
    if (s32(memory<u32>(ebp + 0x70)) <= s32(eax)) goto atC0A980;
    memory<u32>(ebp + 0x70) = eax;
atC0A980:
    eax = edi;
    eax |= ebx;
    if (eax != 0) goto atC0A989;
    memory<u32>(ebp + 0x38) &= eax;
atC0A989:
    esi = ebp + 0x283;
atC0A98F:
    eax = memory<u32>(ebp + 0x70);
    --memory<u32>(ebp + 0x70);
    if (s32(eax) > 0) goto atC0A99F;
    eax = edi;
    eax |= ebx;
    if (eax == 0) goto atC0A9C3;
atC0A99F:
    eax = memory<u32>(ebp + 0x44);
    edx = u32(s32(eax) >> 31);
    push(c, edx);
    push(c, eax);
    push(c, ebx);
    push(c, edi);
    enter(c, esp, 0xC0F730u, 0xC0A9ACu);
    ecx += 0x30u;
    { const u32 left = ecx, right = 0x39u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp + 0x28) = ebx;
    edi = eax;
    ebx = edx;
    if (less || zero) goto atC0A9BE;
    ecx += memory<u32>(ebp + 0x1C);
atC0A9BE:
    memory<u8>(esi) = u8(u8(ecx));
    --esi;
    goto atC0A98F;
atC0A9C3:
    eax = ebp + 0x283;
    eax -= esi;
    ++esi;
    { const u16 result = u16(memory<u16>(ebp + 0x80) & 0x200u); zero = result == 0; }
    memory<u32>(ebp + 0x28) = eax;
    memory<u32>(ebp + 0x74) = esi;
    if (zero) goto atC0AA94;
    if (eax == 0) goto atC0A9F0;
    ecx = esi;
    if (memory<u8>(ecx) == 0x30u) goto atC0AA94;
atC0A9F0:
    --memory<u32>(ebp + 0x74);
    ecx = memory<u32>(ebp + 0x74);
    memory<u8>(ecx) = u8(0x30u);
    ++eax;
    goto atC0AA91;
atC0A9FF:
    eax = memory<u32>(ebp + 0x78);
    if (eax > 0x63u) goto atC0A5E2;
    eax = eax << 4;
    if (memory<u32>(ebp + 0x68) == edi) goto atC0A53D;
    eax = memory<u32>(ebp + eax - 0x63C);
    eax = memory<u32>(eax);
atC0AA20:
    { const u16 result = u16(memory<u16>(ebp + 0x80) & 0x810u); zero = result == 0; }
    memory<u32>(ebp + 0x74) = eax;
    if (zero) goto atC0AA71;
    if (eax != edi) goto atC0AA3A;
    eax = memory<u32>(0xE15CA4u);
    memory<u32>(ebp + 0x74) = eax;
atC0AA3A:
    eax = memory<u32>(ebp + 0x74);
    memory<u32>(ebp + 0x30) = ebx;
    goto atC0AA66;
atC0AA42:
    memory<u32>(ecx) = 3;
atC0AA48:
    ecx = memory<u32>(ebp + 0x80);
    memory<u8>(ebp + eax - 0x638) = u8(u8(edx));
    memory<u32>(ebp + eax - 0x634) = ecx;
    goto atC0AA94;
atC0AA5E:
    --ecx;
    if (memory<u16>(eax) == u16(edi)) goto atC0AA6A;
    ++eax;
    ++eax;
atC0AA66:
    if (ecx != edi) goto atC0AA5E;
atC0AA6A:
    eax -= memory<u32>(ebp + 0x74);
    eax = u32(s32(eax) >> 1);
    goto atC0AA91;
atC0AA71:
    if (memory<u32>(ebp + 0x74) != edi) goto atC0AA7E;
    eax = memory<u32>(0xE15CA0u);
    memory<u32>(ebp + 0x74) = eax;
atC0AA7E:
    eax = memory<u32>(ebp + 0x74);
    goto atC0AA8A;
atC0AA83:
    --ecx;
    if (memory<u8>(eax) == 0) goto atC0AA8E;
    ++eax;
atC0AA8A:
    if (ecx != edi) goto atC0AA83;
atC0AA8E:
    eax -= memory<u32>(ebp + 0x74);
atC0AA91:
    memory<u32>(ebp + 0x28) = eax;
atC0AA94:
    if (memory<u32>(ebp + 0x6C) != 1) goto atC0AAA4;
    if (memory<u32>(ebp + 0x68) == 0) goto atC0ABC6;
atC0AAA4:
    if (memory<u32>(ebp + 0x18) != 0) goto atC0ABB3;
    eax = memory<u32>(ebp + 0x80);
    if ((u8(eax) & 0x40u) == 0) goto atC0AADD;
    if ((u16(eax) & 0x100u) == 0) goto atC0AAC4;
    memory<u8>(ebp + 0x48) = u8(0x2Du);
    goto atC0AAD6;
atC0AAC4:
    if ((u8(eax) & 1) == 0) goto atC0AACE;
    memory<u8>(ebp + 0x48) = u8(0x2Bu);
    goto atC0AAD6;
atC0AACE:
    if ((u8(eax) & 2) == 0) goto atC0AADD;
    memory<u8>(ebp + 0x48) = u8(0x20u);
atC0AAD6:
    memory<u32>(ebp + 0x38) = 1;
atC0AADD:
    ebx = memory<u32>(ebp + 0x40);
    ebx -= memory<u32>(ebp + 0x28);
    ebx -= memory<u32>(ebp + 0x38);
    if ((u8(eax) & 0xCu) != 0) goto atC0AAFB;
    push(c, memory<u32>(ebp + 0x20));
    eax = ebp + 0x4C;
    push(c, ebx);
    push(c, 0x20u);
    enter(c, esp, 0xC09C89u, 0xC0AAF8u);
    esp += 0xCu;
atC0AAFB:
    push(c, memory<u32>(ebp + 0x38));
    edi = memory<u32>(ebp + 0x20);
    eax = ebp + 0x4C;
    ecx = ebp + 0x48;
    enter(c, esp, 0xC09CADu, 0xC0AB0Cu);  // write_string_00c09cad
    { const u8 result = u8(memory<u8>(ebp + 0x80) & 8); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0AB2E;
    if ((memory<u8>(ebp + 0x80) & 4) != 0) goto atC0AB2E;
    push(c, edi);
    push(c, ebx);
    push(c, 0x30u);
    eax = ebp + 0x4C;
    enter(c, esp, 0xC09C89u, 0xC0AB2Bu);
    esp += 0xCu;
atC0AB2E:
    { const u32 left = memory<u32>(ebp + 0x30), right = 0, result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(ebp + 0x28);
    if (zero) goto atC0AB88;
    if (s32(eax) <= 0) goto atC0AB88;
    esi = memory<u32>(ebp + 0x74);
    memory<u32>(ebp + 0x44) = eax;
atC0AB41:
    eax = memory<u16>(esi);
    --memory<u32>(ebp + 0x44);
    push(c, eax);
    push(c, 6);
    eax = ebp + 0x284;
    push(c, eax);
    eax = ebp + 0xC;
    ++esi;
    push(c, eax);
    ++esi;
    enter(c, esp, 0xC27A32u, 0xC0AB5Cu);
    esp += 0x10u;
    if (eax != 0) goto atC0AB82;
    if (memory<u32>(ebp + 0xC) == eax) goto atC0AB82;
    push(c, memory<u32>(ebp + 0xC));
    eax = ebp + 0x4C;
    ecx = ebp + 0x284;
    enter(c, esp, 0xC09CADu, 0xC0AB79u);  // write_string_00c09cad
    { const u32 left = memory<u32>(ebp + 0x44), right = 0, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (!zero) goto atC0AB41;
    goto atC0AB95;
atC0AB82:
    memory<u32>(ebp + 0x4C) |= 0xFFFFFFFFu;
    goto atC0AB95;
atC0AB88:
    ecx = memory<u32>(ebp + 0x74);
    push(c, eax);
    eax = ebp + 0x4C;
    enter(c, esp, 0xC09CADu, 0xC0AB94u);  // write_string_00c09cad
    ecx = pop(c);
atC0AB95:
    if (s32(memory<u32>(ebp + 0x4C)) < 0) goto atC0ABB3;
    if ((memory<u8>(ebp + 0x80) & 4) == 0) goto atC0ABB3;
    push(c, edi);
    push(c, ebx);
    push(c, 0x20u);
    eax = ebp + 0x4C;
    enter(c, esp, 0xC09C89u, 0xC0ABB0u);
    esp += 0xCu;
atC0ABB3:
    if (memory<u32>(ebp + 0x14) == 0) goto atC0ABC6;
    push(c, memory<u32>(ebp + 0x14));
    enter(c, esp, 0xBF9DC8u, 0xC0ABC1u);  // _free_00bf9dc8
    memory<u32>(ebp + 0x14) &= 0;
    ecx = pop(c);
atC0ABC6:
    esi = memory<u32>(ebp + 0x50);
    setLow(eax, memory<u8>(esi));
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(ebp + 0x64) = u8(u8(eax));
    if (!zero) goto atC09E88;
    edi = 0;
atC0ABD8:
    if (memory<u32>(ebp + 0x2C) == edi) goto atC0ABE7;
    if (memory<u32>(ebp + 0x2C) != 7) goto atC0A5E2;
atC0ABE7:
    if (memory<u32>(ebp + 0x6C) != 1) goto atC0AC37;
    if (memory<u32>(ebp + 0x68) != edi) goto atC0AC37;
    esi = 0;
    if (s32(memory<u32>(ebp + 0x3C)) < s32(edi)) goto atC0AC37;
    edx = memory<u32>(ebp + 0x7C);
    eax = ebp - 0x63C;
atC0AC02:
    ecx = memory<u32>(eax - 4);
    --ecx;
    if (ecx == 0) goto atC0AC26;
    --ecx;
    if (ecx == 0) goto atC0AC26;
    --ecx;
    if (ecx == 0) goto atC0AC26;
    --ecx;
    if (ecx == 0) goto atC0AC1F;
    --ecx;
    if (ecx == 0) goto atC0AC1F;
    --ecx;
    if (ecx == 0) goto atC0AC26;
    --ecx;
    --ecx;
    if (ecx != 0) goto atC0A5E2;
atC0AC1F:
    memory<u32>(eax) = edx;
    edx += 8;
    goto atC0AC2B;
atC0AC26:
    memory<u32>(eax) = edx;
    edx += 4;
atC0AC2B:
    ++esi;
    eax += 0x10u;
    { const u32 left = esi, right = memory<u32>(ebp + 0x3C), result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp + 0x7C) = edx;
    if (less || zero) goto atC0AC02;
atC0AC37:
    ++memory<u32>(ebp + 0x68);
    if (s32(memory<u32>(ebp + 0x68)) >= 2) goto atC0AC47;
    ebx = 0;
    goto atC09E45;
atC0AC47:
    if (memory<u8>(ebp + 0x60) == 0) goto atC0AC54;
    eax = memory<u32>(ebp + 0x5C);
    memory<u32>(eax + 0x70) &= 0xFFFFFFFDu;
atC0AC54:
    eax = memory<u32>(ebp + 0x4C);
atC0AC57:
    ecx = memory<u32>(ebp + 0x28C);
    edi = pop(c);
    esi = pop(c);
    ecx ^= ebp;
    ebx = pop(c);
    enter(c, esp, 0xBFE120u, 0xC0AC67u);  // __security_check_cookie
    ebp += 0x290u;
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// C0ACB7 __check_float_string_00c0acb7
void enter_C0ACB7(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    eax = memory<u32>(esi);
    if (arg1 != eax) goto atC0AD07;
    ecx = memory<u32>(edi);
    { const u32 left = ecx, right = arg2, result = u32(left - right); zero = result == 0; }
    word4 = 2;
    word8 = eax;
    if (!zero) goto atC0ACF6;
    enter(c, entry - 8, 0xC0485Au, 0xC0ACCFu);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = word8;
    ecx = word4;
    memory<u32>(edi) = eax;
    if (!zero) goto atC0ACDA;
atC0ACD7:
    eax = 0;
    c.esp = entry + 4; return;
atC0ACDA:
    eax = arg3;
    memory<u32>(eax) = 1;
    word4 = memory<u32>(esi);
    word8 = arg2;
    wordC = memory<u32>(edi);
    enter(c, entry - 0xC, 0xBF7680u, 0xC0ACF1u);  // _memcpy
    goto atC0AD05;
atC0ACF6:
    wordC = ecx;
    enter(c, entry - 0xC, 0xC048EDu, 0xC0ACFCu);
    if (eax == 0) goto atC0ACD7;
    memory<u32>(edi) = eax;
atC0AD05:
    memory<u32>(esi) = memory<u32>(esi) << 1;
atC0AD07:
    eax = 0;
    ++eax;
    c.esp = entry + 4; return;
}

// C0AD30 _inc_00c0ad30
void enter_C0AD30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    bool negative = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    { const u32 left = memory<u32>(edx + 4), right = 1, result = u32(left - right); memory<u32>(edx + 4) = result; negative = s32(result) < 0; }
    if (negative) goto atC0AD3E;
    ecx = memory<u32>(edx);
    eax = memory<u8>(ecx);
    ++ecx;
    memory<u32>(edx) = ecx;
    c.esp = entry + 4; return;
atC0AD3E:
    word4 = edx;
    enter(c, entry - 4, 0xC15E03u, 0xC0AD44u);
    ecx = word4;
    c.esp = entry + 4; return;
}

// C0AD53 _whiteout_00c0ad53
void enter_C0AD53(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = ebx;
atC0AD54:
    edx = arg1;
    ++memory<u32>(esi);
    enter(c, entry - 4, 0xC0AD30u, 0xC0AD5Fu);  // _inc_00c0ad30
    ebx = eax;
    if (ebx == 0xFFFFFFFFu) goto atC0AD74;
    eax = u8(ebx);
    word8 = eax;
    enter(c, entry - 8, 0xBFD998u, 0xC0AD6Fu);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = word8;
    if (!zero) goto atC0AD54;
atC0AD74:
    eax = ebx;
    ebx = word4;
    c.esp = entry + 4; return;
}

// C0AD78 _input_l_variant_00c0ad78
void enter_C0AD78(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp - 0x18C;
    esp -= 0x1FCu;
    eax = memory<u32>(0xE15590u);
    eax ^= ebp;
    memory<u32>(ebp + 0x188) = eax;
    eax = memory<u32>(ebp + 0x1A0);
    push(c, ebx);
    push(c, esi);
    esi = memory<u32>(ebp + 0x194);
    ebx = 0;
    push(c, edi);
    edi = memory<u32>(ebp + 0x198);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x58) = eax;
    eax = ebp + 8;
    memory<u32>(ebp - 0x14) = esi;
    memory<u32>(ebp - 0x28) = edi;
    memory<u32>(ebp - 0x24) = eax;
    memory<u32>(ebp - 0x4C) = 0x15Eu;
    memory<u32>(ebp - 0x44) = ebx;
    memory<u32>(ebp - 0x5C) = ebx;
    memory<u32>(ebp - 4) = ebx;
    if (!zero) goto atC0ADED;
atC0ADCD:
    enter(c, esp, 0xBFFB8Bu, 0xC0ADD2u);  // LIBCRT_unmatched_00bffb8b
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    memory<u32>(eax) = 0x16u;
    enter(c, esp, 0xBF66EFu, 0xC0ADE2u);
    esp += 0x14u;
    eax |= 0xFFFFFFFFu;
    goto atC0B9AD;
atC0ADED:
    if (esi == ebx) goto atC0ADCD;
    if ((memory<u8>(esi + 0xC) & 0x40u) != 0) goto atC0AE8C;
    push(c, esi);
    enter(c, esp, 0xC0D24Eu, 0xC0AE01u);
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0AE35;
    push(c, esi);
    enter(c, esp, 0xC0D24Eu, 0xC0AE0Du);
    { const u32 left = eax, right = 0xFFFFFFFEu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0AE35;
    push(c, esi);
    enter(c, esp, 0xC0D24Eu, 0xC0AE19u);
    eax = u32(s32(eax) >> 5);
    push(c, esi);
    edi = eax * 4 + 0x109EDA0;
    enter(c, esp, 0xC0D24Eu, 0xC0AE29u);
    eax &= 0x1Fu;
    eax = eax * 0x38u;
    eax += memory<u32>(edi);
    ecx = pop(c);
    ecx = pop(c);
    goto atC0AE3A;
atC0AE35:
    eax = 0xE162C0u;
atC0AE3A:
    if ((memory<u8>(eax + 0x24) & 0x7Fu) != 0) goto atC0ADCD;
    push(c, esi);
    enter(c, esp, 0xC0D24Eu, 0xC0AE46u);
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0AE7A;
    push(c, esi);
    enter(c, esp, 0xC0D24Eu, 0xC0AE52u);
    { const u32 left = eax, right = 0xFFFFFFFEu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0AE7A;
    push(c, esi);
    enter(c, esp, 0xC0D24Eu, 0xC0AE5Eu);
    eax = u32(s32(eax) >> 5);
    push(c, esi);
    edi = eax * 4 + 0x109EDA0;
    enter(c, esp, 0xC0D24Eu, 0xC0AE6Eu);
    eax &= 0x1Fu;
    eax = eax * 0x38u;
    eax += memory<u32>(edi);
    ecx = pop(c);
    ecx = pop(c);
    goto atC0AE7F;
atC0AE7A:
    eax = 0xE162C0u;
atC0AE7F:
    if ((memory<u8>(eax + 0x24) & 0x80u) != 0) goto atC0ADCD;
    edi = memory<u32>(ebp - 0x28);
atC0AE8C:
    push(c, memory<u32>(ebp + 0x19C));
    ecx = ebp - 0x6C;
    enter(c, esp, 0xBF7E24u, 0xC0AE9Au);
    setLow(eax, memory<u8>(edi));
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(ebp - 0x15) = u8(u8(ebx));
    memory<u32>(ebp + 4) = ebx;
    memory<u32>(ebp - 0x3C) = ebx;
    if (zero) goto atC0B99D;
    edi = memory<u32>(ebp - 0x28);
atC0AEB0:
    eax = u8(eax);
    push(c, eax);
    enter(c, esp, 0xBFD998u, 0xC0AEB9u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0AEF1;
    push(c, memory<u32>(ebp - 0x14));
    --memory<u32>(ebp + 4);
    esi = ebp + 4;
    enter(c, esp, 0xC0AD53u, 0xC0AECCu);  // _whiteout_00c0ad53
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0AEDD;
    push(c, memory<u32>(ebp - 0x14));
    push(c, eax);
    enter(c, esp, 0xBFCAFDu, 0xC0AEDBu);
    ecx = pop(c);
    ecx = pop(c);
atC0AEDD:
    ++edi;
    eax = memory<u8>(edi);
    push(c, eax);
    enter(c, esp, 0xBFD998u, 0xC0AEE7u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (!zero) goto atC0AEDD;
    goto atC0B936;
atC0AEF1:
    if (memory<u8>(edi) != 0x25u) goto atC0B8DE;
    eax = 0;
    memory<u32>(ebp - 0x54) = eax;
    memory<u8>(ebp - 0x3D) = u8(u8(eax));
    memory<u32>(ebp - 0x1C) = eax;
    memory<u32>(ebp - 0x2C) = eax;
    memory<u32>(ebp - 0xC) = eax;
    memory<u8>(ebp - 0x18) = u8(u8(eax));
    memory<u8>(ebp - 0x17) = u8(u8(eax));
    memory<u8>(ebp - 0xD) = u8(u8(eax));
    memory<u8>(ebp + 3) = u8(u8(eax));
    memory<u8>(ebp - 0x16) = u8(u8(eax));
    memory<u8>(ebp - 5) = u8(u8(eax));
    memory<u8>(ebp - 0xE) = u8(1);
    memory<u32>(ebp - 0x48) = eax;
    esi = 0;
atC0AF26:
    ++edi;
    ebx = memory<u8>(edi);
    eax = u8(ebx);
    push(c, eax);
    enter(c, esp, 0xBFD8A1u, 0xC0AF33u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0AF4D;
    eax = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp - 0x2C);
    eax = eax * 0xAu;
    eax = eax + ebx - 0x30;
    memory<u32>(ebp - 0xC) = eax;
    goto atC0AFED;
atC0AF4D:
    { const u32 left = ebx, right = 0x4Eu, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC0AFC3;
    if (zero) goto atC0AFED;
    if (ebx == 0x2Au) goto atC0AFBE;
    if (ebx == 0x46u) goto atC0AFED;
    if (ebx == 0x49u) goto atC0AF75;
    if (ebx != 0x4Cu) goto atC0AFD2;
    memory<u8>(ebp - 0xE) = u8(memory<u8>(ebp - 0xE) + 1);
    goto atC0AFED;
atC0AF75:
    setLow(ecx, memory<u8>(edi + 1));
    if (u8(ecx) != 0x36u) goto atC0AF92;
    eax = edi + 2;
    if (memory<u8>(eax) != 0x34u) goto atC0AF92;
atC0AF85:
    ++memory<u32>(ebp - 0x48);
    edi = eax;
    memory<u32>(ebp - 0x34) = esi;
    memory<u32>(ebp - 0x30) = esi;
    goto atC0AFED;
atC0AF92:
    if (u8(ecx) != 0x33u) goto atC0AFA3;
    eax = edi + 2;
    if (memory<u8>(eax) != 0x32u) goto atC0AFA3;
    edi = eax;
    goto atC0AFED;
atC0AFA3:
    if (u8(ecx) == 0x64u) goto atC0AFED;
    if (u8(ecx) == 0x69u) goto atC0AFED;
    if (u8(ecx) == 0x6Fu) goto atC0AFED;
    if (u8(ecx) == 0x78u) goto atC0AFED;
    if (u8(ecx) != 0x58u) goto atC0AFD2;
    goto atC0AFED;
atC0AFBE:
    memory<u8>(ebp - 0xD) = u8(memory<u8>(ebp - 0xD) + 1);
    goto atC0AFED;
atC0AFC3:
    if (ebx == 0x68u) goto atC0AFE7;
    if (ebx == 0x6Cu) goto atC0AFD7;
    if (ebx == 0x77u) goto atC0AFE2;
atC0AFD2:
    memory<u8>(ebp + 3) = u8(memory<u8>(ebp + 3) + 1);
    goto atC0AFED;
atC0AFD7:
    eax = edi + 1;
    if (memory<u8>(eax) == 0x6Cu) goto atC0AF85;
    memory<u8>(ebp - 0xE) = u8(memory<u8>(ebp - 0xE) + 1);
atC0AFE2:
    memory<u8>(ebp - 5) = u8(memory<u8>(ebp - 5) + 1);
    goto atC0AFED;
atC0AFE7:
    memory<u8>(ebp - 0xE) = u8(memory<u8>(ebp - 0xE) - 1);
    memory<u8>(ebp - 5) = u8(memory<u8>(ebp - 5) - 1);
atC0AFED:
    if (memory<u8>(ebp + 3) == 0) goto atC0AF26;
    { const u8 left = memory<u8>(ebp - 0xD), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x28) = edi;
    if (!zero) goto atC0B00E;
    eax = memory<u32>(ebp - 0x58);
    esi = memory<u32>(eax);
    memory<u32>(ebp - 0x70) = eax;
    eax += 4;
    memory<u32>(ebp - 0x58) = eax;
atC0B00E:
    { const u8 left = memory<u8>(ebp - 5), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x38) = esi;
    memory<u8>(ebp + 3) = u8(0);
    if (!zero) goto atC0B02D;
    setLow(eax, memory<u8>(edi));
    if (u8(eax) == 0x53u) goto atC0B029;
    { const u8 left = u8(eax), right = 0x43u, result = u8(left - right); zero = result == 0; }
    memory<u8>(ebp - 5) = u8(0xFFu);
    if (!zero) goto atC0B02D;
atC0B029:
    memory<u8>(ebp - 5) = u8(1);
atC0B02D:
    ebx = memory<u8>(edi);
    ebx |= 0x20u;
    { const u32 left = ebx, right = 0x6Eu, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x20) = ebx;
    if (zero) goto atC0B070;
    if (ebx == 0x63u) goto atC0B053;
    if (ebx == 0x7Bu) goto atC0B053;
    push(c, memory<u32>(ebp - 0x14));
    esi = ebp + 4;
    enter(c, esp, 0xC0AD53u, 0xC0B050u);  // _whiteout_00c0ad53
    ecx = pop(c);
    goto atC0B05E;
atC0B053:
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B05Eu);  // _inc_00c0ad30
atC0B05E:
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 4) = eax;
    if (zero) goto atC0B96A;
    esi = memory<u32>(ebp - 0x38);
    edi = memory<u32>(ebp - 0x28);
atC0B070:
    ecx = memory<u32>(ebp - 0x2C);
    if (ecx == 0) goto atC0B081;
    if (memory<u32>(ebp - 0xC) == 0) goto atC0B942;
atC0B081:
    { const u32 left = ebx, right = 0x6Fu, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC0B48D;
    if (zero) goto atC0B6B8;
    if (ebx == 0x63u) goto atC0B37F;
    push(c, 0x64u);
    eax = pop(c);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (zero) goto atC0B6B8;
    if (less || zero) goto atC0B4B7;
    if (s32(ebx) <= 103) goto atC0B0E7;
    if (ebx == 0x69u) goto atC0B0CF;
    if (ebx != 0x6Eu) goto atC0B4B7;
    { const u8 left = memory<u8>(ebp - 0xD), right = 0, result = u8(left - right); zero = result == 0; }
    edi = memory<u32>(ebp + 4);
    if (zero) goto atC0B8B2;
    goto atC0B8D2;
atC0B0CF:
    memory<u32>(ebp - 0x20) = eax;
atC0B0D2:
    ebx = memory<u32>(ebp - 4);
    if (ebx != 0x2Du) goto atC0B5A0;
    memory<u8>(ebp - 0x17) = u8(1);
    goto atC0B5A5;
atC0B0E7:
    ebx = 0;
    if (memory<u32>(ebp - 4) != 0x2Du) goto atC0B0F8;
    eax = memory<u32>(ebp - 0x24);
    memory<u8>(eax) = u8(0x2Du);
    ++ebx;
    goto atC0B0FE;
atC0B0F8:
    if (memory<u32>(ebp - 4) != 0x2Bu) goto atC0B10F;
atC0B0FE:
    --memory<u32>(ebp - 0xC);
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B10Cu);  // _inc_00c0ad30
    memory<u32>(ebp - 4) = eax;
atC0B10F:
    if (memory<u32>(ebp - 0x2C) != 0) goto atC0B119;
    memory<u32>(ebp - 0xC) |= 0xFFFFFFFFu;
atC0B119:
    eax = memory<u8>(ebp - 4);
    goto atC0B166;
atC0B11F:
    eax = memory<u32>(ebp - 0xC);
    --memory<u32>(ebp - 0xC);
    if (eax == 0) goto atC0B171;
    setLow(eax, memory<u8>(ebp - 4));
    ecx = memory<u32>(ebp - 0x24);
    ++memory<u32>(ebp - 0x1C);
    memory<u8>(ebx + ecx) = u8(u8(eax));
    eax = ebp - 0x44;
    push(c, eax);
    eax = ebp + 8;
    push(c, eax);
    ++ebx;
    push(c, ebx);
    edi = ebp - 0x24;
    esi = ebp - 0x4C;
    enter(c, esp, 0xC0ACB7u, 0xC0B14Au);  // __check_float_string_00c0acb7
    esp += 0xCu;
    if (eax == 0) goto atC0B96A;
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B160u);  // _inc_00c0ad30
    memory<u32>(ebp - 4) = eax;
    eax = u8(eax);
atC0B166:
    push(c, eax);
    enter(c, esp, 0xBFD8A1u, 0xC0B16Cu);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (!zero) goto atC0B11F;
atC0B171:
    eax = memory<u32>(ebp - 0x6C);
    eax = memory<u32>(eax + 0xBC);
    eax = memory<u32>(eax);
    setLow(eax, memory<u8>(eax));
    { const u8 left = u8(eax), right = memory<u8>(ebp - 4), result = u8(left - right); zero = result == 0; }
    memory<u8>(ebp - 0x18) = u8(u8(eax));
    if (!zero) goto atC0B227;
    eax = memory<u32>(ebp - 0xC);
    --memory<u32>(ebp - 0xC);
    if (eax == 0) goto atC0B227;
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B1A3u);  // _inc_00c0ad30
    ecx = memory<u32>(ebp - 0x24);
    memory<u32>(ebp - 4) = eax;
    setLow(eax, memory<u8>(ebp - 0x18));
    memory<u8>(ebx + ecx) = u8(u8(eax));
    eax = ebp - 0x44;
    push(c, eax);
    eax = ebp + 8;
    push(c, eax);
    ++ebx;
    push(c, ebx);
    edi = ebp - 0x24;
    esi = ebp - 0x4C;
    enter(c, esp, 0xC0ACB7u, 0xC0B1C4u);  // __check_float_string_00c0acb7
    esp += 0xCu;
    if (eax == 0) goto atC0B96A;
    eax = memory<u8>(ebp - 4);
    goto atC0B21C;
atC0B1D5:
    eax = memory<u32>(ebp - 0xC);
    --memory<u32>(ebp - 0xC);
    if (eax == 0) goto atC0B227;
    eax = memory<u32>(ebp - 0x24);
    setLow(ecx, memory<u8>(ebp - 4));
    ++memory<u32>(ebp - 0x1C);
    memory<u8>(ebx + eax) = u8(u8(ecx));
    eax = ebp - 0x44;
    push(c, eax);
    eax = ebp + 8;
    push(c, eax);
    ++ebx;
    push(c, ebx);
    edi = ebp - 0x24;
    esi = ebp - 0x4C;
    enter(c, esp, 0xC0ACB7u, 0xC0B200u);  // __check_float_string_00c0acb7
    esp += 0xCu;
    if (eax == 0) goto atC0B96A;
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B216u);  // _inc_00c0ad30
    memory<u32>(ebp - 4) = eax;
    eax = u8(eax);
atC0B21C:
    push(c, eax);
    enter(c, esp, 0xBFD8A1u, 0xC0B222u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (!zero) goto atC0B1D5;
atC0B227:
    if (memory<u32>(ebp - 0x1C) == 0) goto atC0B327;
    if (memory<u32>(ebp - 4) == 0x65u) goto atC0B241;
    if (memory<u32>(ebp - 4) != 0x45u) goto atC0B327;
atC0B241:
    eax = memory<u32>(ebp - 0xC);
    --memory<u32>(ebp - 0xC);
    if (eax == 0) goto atC0B327;
    eax = memory<u32>(ebp - 0x24);
    memory<u8>(ebx + eax) = u8(0x65u);
    eax = ebp - 0x44;
    push(c, eax);
    eax = ebp + 8;
    push(c, eax);
    ++ebx;
    push(c, ebx);
    edi = ebp - 0x24;
    esi = ebp - 0x4C;
    enter(c, esp, 0xC0ACB7u, 0xC0B26Bu);  // __check_float_string_00c0acb7
    esp += 0xCu;
    if (eax == 0) goto atC0B96A;
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B281u);  // _inc_00c0ad30
    { const u32 left = eax, right = 0x2Du, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 4) = eax;
    if (!zero) goto atC0B2AC;
    eax = memory<u32>(ebp - 0x24);
    memory<u8>(ebx + eax) = u8(0x2Du);
    eax = ebp - 0x44;
    push(c, eax);
    eax = ebp + 8;
    push(c, eax);
    ++ebx;
    push(c, ebx);
    enter(c, esp, 0xC0ACB7u, 0xC0B29Fu);  // __check_float_string_00c0acb7
    esp += 0xCu;
    if (eax == 0) goto atC0B96A;
    goto atC0B2B2;
atC0B2AC:
    if (memory<u32>(ebp - 4) != 0x2Bu) goto atC0B2CF;
atC0B2B2:
    eax = memory<u32>(ebp - 0xC);
    --memory<u32>(ebp - 0xC);
    if (eax != 0) goto atC0B2C1;
    memory<u32>(ebp - 0xC) &= eax;
    goto atC0B2CF;
atC0B2C1:
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B2CCu);  // _inc_00c0ad30
    memory<u32>(ebp - 4) = eax;
atC0B2CF:
    eax = memory<u8>(ebp - 4);
    goto atC0B31C;
atC0B2D5:
    eax = memory<u32>(ebp - 0xC);
    --memory<u32>(ebp - 0xC);
    if (eax == 0) goto atC0B327;
    eax = memory<u32>(ebp - 0x24);
    setLow(ecx, memory<u8>(ebp - 4));
    ++memory<u32>(ebp - 0x1C);
    memory<u8>(ebx + eax) = u8(u8(ecx));
    eax = ebp - 0x44;
    push(c, eax);
    eax = ebp + 8;
    push(c, eax);
    ++ebx;
    push(c, ebx);
    edi = ebp - 0x24;
    esi = ebp - 0x4C;
    enter(c, esp, 0xC0ACB7u, 0xC0B300u);  // __check_float_string_00c0acb7
    esp += 0xCu;
    if (eax == 0) goto atC0B96A;
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B316u);  // _inc_00c0ad30
    memory<u32>(ebp - 4) = eax;
    eax = u8(eax);
atC0B31C:
    push(c, eax);
    enter(c, esp, 0xBFD8A1u, 0xC0B322u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (!zero) goto atC0B2D5;
atC0B327:
    --memory<u32>(ebp + 4);
    if (memory<u32>(ebp - 4) == 0xFFFFFFFFu) goto atC0B33D;
    push(c, memory<u32>(ebp - 0x14));
    push(c, memory<u32>(ebp - 4));
    enter(c, esp, 0xBFCAFDu, 0xC0B33Bu);
    ecx = pop(c);
    ecx = pop(c);
atC0B33D:
    if (memory<u32>(ebp - 0x1C) == 0) goto atC0B96A;
    if (memory<u8>(ebp - 0xD) != 0) goto atC0B8D2;
    eax = memory<u32>(ebp - 0x24);
    ++memory<u32>(ebp - 0x3C);
    ecx = ebp - 0x6C;
    push(c, ecx);
    push(c, eax);
    push(c, memory<u32>(ebp - 0x38));
    memory<u8>(ebx + eax) = u8(0);
    eax = u32(s32(s8(memory<u8>(ebp - 0xE))));
    --eax;
    push(c, eax);
    push(c, memory<u32>(0xE15BE4u));
    enter(c, esp, 0xC04FDEu, 0xC0B374u);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    enter(c, esp, eax, 0xC0B377u);
    esp += 0x10u;
    goto atC0B8D2;
atC0B37F:
    if (ecx != 0) goto atC0B38D;
    ++memory<u32>(ebp - 0xC);
    memory<u32>(ebp - 0x2C) = 1;
atC0B38D:
    if (s8(memory<u8>(ebp - 5)) <= 0) goto atC0B397;
    memory<u8>(ebp - 0x16) = u8(1);
atC0B397:
    --memory<u32>(ebp + 4);
    { const u32 left = memory<u32>(ebp - 4), right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    edi = esi;
    if (zero) goto atC0B3AF;
    push(c, memory<u32>(ebp - 0x14));
    push(c, memory<u32>(ebp - 4));
    enter(c, esp, 0xBFCAFDu, 0xC0B3ADu);
    ecx = pop(c);
    ecx = pop(c);
atC0B3AF:
    if (memory<u32>(ebp - 0x2C) == 0) goto atC0B3C3;
    eax = memory<u32>(ebp - 0xC);
    --memory<u32>(ebp - 0xC);
    if (eax == 0) goto atC0B67C;
atC0B3C3:
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B3CEu);  // _inc_00c0ad30
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 4) = eax;
    if (zero) goto atC0B669;
    if (ebx == 0x63u) goto atC0B428;
    if (ebx != 0x73u) goto atC0B3F7;
    if (s32(eax) < 9) goto atC0B3F2;
    if (s32(eax) <= 13) goto atC0B669;
atC0B3F2:
    if (eax != 0x20u) goto atC0B428;
atC0B3F7:
    if (ebx != 0x7Bu) goto atC0B669;
    ebx = u32(s32(s8(memory<u8>(ebp - 0x18))));
    edx = 0;
    ecx = eax;
    ecx &= 7;
    ++edx;
    edx = edx << (ecx & 31);
    ecx = eax;
    ecx = u32(s32(ecx) >> 3);
    ecx = u32(s32(s8(memory<u8>(ebp + ecx + 0x168))));
    ecx ^= ebx;
    { const u32 result = u32(ecx & edx); zero = result == 0; }
    ebx = memory<u32>(ebp - 0x20);
    if (zero) goto atC0B669;
atC0B428:
    if (memory<u8>(ebp - 0xD) != 0) goto atC0B663;
    if (memory<u8>(ebp - 0x16) == 0) goto atC0B658;
    memory<u8>(ebp - 0x50) = u8(u8(eax));
    eax = u8(eax);
    push(c, eax);
    enter(c, esp, 0xBFD490u, 0xC0B448u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0B45B;
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B458u);  // _inc_00c0ad30
    memory<u8>(ebp - 0x4F) = u8(u8(eax));
atC0B45B:
    eax = ebp - 0x6C;
    push(c, eax);
    eax = memory<u32>(ebp - 0x6C);
    memory<u32>(ebp - 0x5C) = 0x3Fu;
    push(c, memory<u32>(eax + 0xAC));
    eax = ebp - 0x50;
    push(c, eax);
    eax = ebp - 0x5C;
    push(c, eax);
    enter(c, esp, 0xC27B89u, 0xC0B47Cu);
    setWord(eax, memory<u16>(ebp - 0x5C));
    esp += 0x10u;
    memory<u16>(esi) = u16(u16(eax));
    ++esi;
    ++esi;
    goto atC0B65B;
atC0B48D:
    eax = ebx;
    eax -= 0x70u;
    if (eax == 0) goto atC0B6B4;
    eax -= 3;
    if (eax == 0) goto atC0B38D;
    --eax;
    --eax;
    if (eax == 0) goto atC0B6B8;
    eax -= 3;
    if (eax == 0) goto atC0B0D2;
    eax -= 3;
    if (eax == 0) goto atC0B4DB;
atC0B4B7:
    eax = memory<u8>(edi);
    if (eax != memory<u32>(ebp - 4)) goto atC0B942;
    memory<u8>(ebp - 0x15) = u8(memory<u8>(ebp - 0x15) - 1);
    if (memory<u8>(ebp - 0xD) != 0) goto atC0B8D2;
    eax = memory<u32>(ebp - 0x70);
    memory<u32>(ebp - 0x58) = eax;
    goto atC0B8D2;
atC0B4DB:
    if (s8(memory<u8>(ebp - 5)) <= 0) goto atC0B4E5;
    memory<u8>(ebp - 0x16) = u8(1);
atC0B4E5:
    ++edi;
    { const u8 left = memory<u8>(edi), right = 0x5Eu, result = u8(left - right); zero = result == 0; }
    esi = edi;
    if (!zero) goto atC0B4F4;
    esi = edi + 1;
    memory<u8>(ebp - 0x18) = u8(0xFFu);
atC0B4F4:
    push(c, 0x20u);
    eax = ebp + 0x168;
    push(c, 0);
    push(c, eax);
    enter(c, esp, 0xBF79F0u, 0xC0B504u);  // _memset
    esp += 0xCu;
    if (memory<u8>(esi) != 0x5Du) goto atC0B518;
    setLow(edx, 0x5Du);
    ++esi;
    memory<u8>(ebp + 0x173) = u8(0x20u);
    goto atC0B587;
atC0B518:
    setLow(edx, memory<u8>(ebp - 0x3D));
    goto atC0B587;
atC0B51D:
    ++esi;
    if (u8(eax) != 0x2Du) goto atC0B56A;
    if (u8(edx) == 0) goto atC0B56A;
    setLow(ecx, memory<u8>(esi));
    if (u8(ecx) == 0x5Du) goto atC0B56A;
    ++esi;
    if (u8(edx) >= u8(ecx)) goto atC0B536;
    setLow(eax, u8(ecx));
    goto atC0B53A;
atC0B536:
    setLow(eax, u8(edx));
    setLow(edx, u8(ecx));
atC0B53A:
    if (u8(edx) > u8(eax)) goto atC0B566;
    setLow(eax, u8(eax) - u8(edx));
    setLow(eax, u8(eax) + 1);
    edi = u8(edx);
    edx = u8(eax);
atC0B548:
    ecx = edi;
    ecx &= 7;
    eax = edi;
    setLow(ebx, 1);
    setLow(ebx, u8(ebx) << (ecx & 31));
    eax = eax >> 3;
    eax = ebp + eax + 0x168;
    memory<u8>(eax) = u8(memory<u8>(eax) | u8(ebx));
    ++edi;
    --edx;
    if (edx != 0) goto atC0B548;
    ebx = memory<u32>(ebp - 0x20);
atC0B566:
    setLow(edx, 0);
    goto atC0B587;
atC0B56A:
    ecx = u8(eax);
    setLow(edx, u8(eax));
    eax = ecx;
    ecx &= 7;
    setLow(ebx, 1);
    setLow(ebx, u8(ebx) << (ecx & 31));
    eax = eax >> 3;
    eax = ebp + eax + 0x168;
    memory<u8>(eax) = u8(memory<u8>(eax) | u8(ebx));
    ebx = memory<u32>(ebp - 0x20);
atC0B587:
    setLow(eax, memory<u8>(esi));
    if (u8(eax) != 0x5Du) goto atC0B51D;
    if (u8(eax) == 0) goto atC0B96A;
    memory<u32>(ebp - 0x28) = esi;
    esi = memory<u32>(ebp - 0x38);
    goto atC0B397;
atC0B5A0:
    if (ebx != 0x2Bu) goto atC0B5C4;
atC0B5A5:
    { const u32 left = memory<u32>(ebp - 0xC), right = 1, result = u32(left - right); memory<u32>(ebp - 0xC) = result; zero = result == 0; }
    if (!zero) goto atC0B5B4;
    if (ecx == 0) goto atC0B5B4;
    memory<u8>(ebp + 3) = u8(1);
    goto atC0B5C4;
atC0B5B4:
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B5BFu);  // _inc_00c0ad30
    ebx = eax;
    memory<u32>(ebp - 4) = ebx;
atC0B5C4:
    if (ebx != 0x30u) goto atC0B6EA;
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B5D8u);  // _inc_00c0ad30
    ebx = eax;
    { const u8 left = u8(ebx), right = 0x78u, result = u8(left - right); zero = result == 0; }
    memory<u32>(ebp - 4) = ebx;
    if (zero) goto atC0B629;
    if (u8(ebx) == 0x58u) goto atC0B629;
    { const u32 left = memory<u32>(ebp - 0x20), right = 0x78u, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x1C) = 1;
    if (zero) goto atC0B60E;
    if (memory<u32>(ebp - 0x2C) == 0) goto atC0B602;
    { const u32 left = memory<u32>(ebp - 0xC), right = 1, result = u32(left - right); memory<u32>(ebp - 0xC) = result; zero = result == 0; }
    if (!zero) goto atC0B602;
    memory<u8>(ebp + 3) = u8(memory<u8>(ebp + 3) + 1);
atC0B602:
    memory<u32>(ebp - 0x20) = 0x6Fu;
    goto atC0B6EA;
atC0B60E:
    --memory<u32>(ebp + 4);
    if (ebx == 0xFFFFFFFFu) goto atC0B621;
    push(c, memory<u32>(ebp - 0x14));
    push(c, ebx);
    enter(c, esp, 0xBFCAFDu, 0xC0B61Fu);
    ecx = pop(c);
    ecx = pop(c);
atC0B621:
    push(c, 0x30u);
    ebx = pop(c);
    goto atC0B6E7;
atC0B629:
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B634u);  // _inc_00c0ad30
    { const u32 left = memory<u32>(ebp - 0x2C), right = 0, result = u32(left - right); zero = result == 0; }
    ebx = eax;
    memory<u32>(ebp - 4) = ebx;
    if (zero) goto atC0B64C;
    memory<u32>(ebp - 0xC) -= 2;
    if (s32(memory<u32>(ebp - 0xC)) >= 1) goto atC0B64C;
    memory<u8>(ebp + 3) = u8(memory<u8>(ebp + 3) + 1);
atC0B64C:
    memory<u32>(ebp - 0x20) = 0x78u;
    goto atC0B6EA;
atC0B658:
    memory<u8>(esi) = u8(u8(eax));
    ++esi;
atC0B65B:
    memory<u32>(ebp - 0x38) = esi;
    goto atC0B3AF;
atC0B663:
    ++edi;
    goto atC0B3AF;
atC0B669:
    --memory<u32>(ebp + 4);
    if (eax == 0xFFFFFFFFu) goto atC0B67C;
    push(c, memory<u32>(ebp - 0x14));
    push(c, eax);
    enter(c, esp, 0xBFCAFDu, 0xC0B67Au);
    ecx = pop(c);
    ecx = pop(c);
atC0B67C:
    if (edi == esi) goto atC0B96A;
    if (memory<u8>(ebp - 0xD) != 0) goto atC0B8D2;
    ++memory<u32>(ebp - 0x3C);
    if (ebx == 0x63u) goto atC0B8D2;
    { const u8 left = memory<u8>(ebp - 0x16), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(ebp - 0x38);
    if (zero) goto atC0B6AC;
    memory<u16>(eax) = u16(memory<u16>(eax) & 0);
    goto atC0B8D2;
atC0B6AC:
    memory<u8>(eax) = u8(0);
    goto atC0B8D2;
atC0B6B4:
    memory<u8>(ebp - 0xE) = u8(1);
atC0B6B8:
    ebx = memory<u32>(ebp - 4);
    if (ebx != 0x2Du) goto atC0B6C6;
    memory<u8>(ebp - 0x17) = u8(1);
    goto atC0B6CB;
atC0B6C6:
    if (ebx != 0x2Bu) goto atC0B6EA;
atC0B6CB:
    { const u32 left = memory<u32>(ebp - 0xC), right = 1, result = u32(left - right); memory<u32>(ebp - 0xC) = result; zero = result == 0; }
    if (!zero) goto atC0B6DA;
    if (ecx == 0) goto atC0B6DA;
    memory<u8>(ebp + 3) = u8(1);
    goto atC0B6EA;
atC0B6DA:
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B6E5u);  // _inc_00c0ad30
    ebx = eax;
atC0B6E7:
    memory<u32>(ebp - 4) = ebx;
atC0B6EA:
    if (memory<u32>(ebp - 0x48) == 0) goto atC0B7EF;
    if (memory<u8>(ebp + 3) != 0) goto atC0B7CA;
atC0B6FE:
    if (memory<u32>(ebp - 0x20) == 0x78u) goto atC0B753;
    if (memory<u32>(ebp - 0x20) == 0x70u) goto atC0B753;
    eax = u8(ebx);
    push(c, eax);
    enter(c, esp, 0xBFD8A1u, 0xC0B713u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0B7B7;
    if (memory<u32>(ebp - 0x20) != 0x6Fu) goto atC0B73D;
    if (s32(ebx) >= 56) goto atC0B7B7;
    eax = memory<u32>(ebp - 0x30);
    esi = memory<u32>(ebp - 0x34);
    eax = x32::shld(eax, esi, 3);
    esi = esi << 3;
    memory<u32>(ebp - 0x30) = eax;
    goto atC0B788;
atC0B73D:
    push(c, 0);
    push(c, 0xAu);
    push(c, memory<u32>(ebp - 0x30));
    push(c, memory<u32>(ebp - 0x34));
    enter(c, esp, 0xBF7DF0u, 0xC0B74Cu);
    esi = eax;
    memory<u32>(ebp - 0x30) = edx;
    goto atC0B788;
atC0B753:
    edi = u8(ebx);
    push(c, edi);
    enter(c, esp, 0xBFD91Eu, 0xC0B75Cu);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0B7B7;
    eax = memory<u32>(ebp - 0x30);
    esi = memory<u32>(ebp - 0x34);
    eax = x32::shld(eax, esi, 4);
    push(c, edi);
    esi = esi << 4;
    memory<u32>(ebp - 0x30) = eax;
    enter(c, esp, 0xBFD8A1u, 0xC0B777u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    ebx = u32(s32(s8(u8(ebx))));
    if (!zero) goto atC0B785;
    ebx &= 0xFFFFFFDFu;
    ebx -= 7;
atC0B785:
    memory<u32>(ebp - 4) = ebx;
atC0B788:
    ++memory<u32>(ebp - 0x1C);
    eax = ebx - 0x30;
    edx = u32(s32(eax) >> 31);
    { const u32 left = esi, right = eax, result = u32(left + right); esi = result; carry = result < left; }
    memory<u32>(ebp - 0x30) = memory<u32>(ebp - 0x30) + edx + u32(carry);
    { const u32 left = memory<u32>(ebp - 0x2C), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x34) = esi;
    if (zero) goto atC0B7A2;
    { const u32 left = memory<u32>(ebp - 0xC), right = 1, result = u32(left - right); memory<u32>(ebp - 0xC) = result; zero = result == 0; }
    if (zero) goto atC0B7CA;
atC0B7A2:
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B7ADu);  // _inc_00c0ad30
    ebx = eax;
    memory<u32>(ebp - 4) = ebx;
    goto atC0B6FE;
atC0B7B7:
    --memory<u32>(ebp + 4);
    if (ebx == 0xFFFFFFFFu) goto atC0B7CA;
    push(c, memory<u32>(ebp - 0x14));
    push(c, ebx);
    enter(c, esp, 0xBFCAFDu, 0xC0B7C8u);
    ecx = pop(c);
    ecx = pop(c);
atC0B7CA:
    { const u8 left = memory<u8>(ebp - 0x17), right = 0, result = u8(left - right); zero = result == 0; }
    edi = memory<u32>(ebp - 0x54);
    if (zero) goto atC0B892;
    eax = memory<u32>(ebp - 0x34);
    ecx = memory<u32>(ebp - 0x30);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    ecx = ecx + 0 + u32(carry);
    ecx = 0 - ecx;
    memory<u32>(ebp - 0x34) = eax;
    memory<u32>(ebp - 0x30) = ecx;
    goto atC0B892;
atC0B7EF:
    { const u8 left = memory<u8>(ebp + 3), right = 0, result = u8(left - right); zero = result == 0; }
    edi = memory<u32>(ebp - 0x54);
    if (!zero) goto atC0B88A;
atC0B7FC:
    if (memory<u32>(ebp - 0x20) == 0x78u) goto atC0B82B;
    if (memory<u32>(ebp - 0x20) == 0x70u) goto atC0B82B;
    eax = u8(ebx);
    push(c, eax);
    enter(c, esp, 0xBFD8A1u, 0xC0B811u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0B877;
    if (memory<u32>(ebp - 0x20) != 0x6Fu) goto atC0B826;
    if (s32(ebx) >= 56) goto atC0B877;
    edi = edi << 3;
    goto atC0B853;
atC0B826:
    edi = edi * 0xAu;
    goto atC0B853;
atC0B82B:
    esi = u8(ebx);
    push(c, esi);
    enter(c, esp, 0xBFD91Eu, 0xC0B834u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0B877;
    push(c, esi);
    edi = edi << 4;
    enter(c, esp, 0xBFD8A1u, 0xC0B842u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    ebx = u32(s32(s8(u8(ebx))));
    if (!zero) goto atC0B850;
    ebx &= 0xFFFFFFDFu;
    ebx -= 7;
atC0B850:
    memory<u32>(ebp - 4) = ebx;
atC0B853:
    ++memory<u32>(ebp - 0x1C);
    { const u32 left = memory<u32>(ebp - 0x2C), right = 0, result = u32(left - right); zero = result == 0; }
    edi = edi + ebx - 0x30;
    if (zero) goto atC0B865;
    { const u32 left = memory<u32>(ebp - 0xC), right = 1, result = u32(left - right); memory<u32>(ebp - 0xC) = result; zero = result == 0; }
    if (zero) goto atC0B88A;
atC0B865:
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B870u);  // _inc_00c0ad30
    ebx = eax;
    memory<u32>(ebp - 4) = ebx;
    goto atC0B7FC;
atC0B877:
    --memory<u32>(ebp + 4);
    if (ebx == 0xFFFFFFFFu) goto atC0B88A;
    push(c, memory<u32>(ebp - 0x14));
    push(c, ebx);
    enter(c, esp, 0xBFCAFDu, 0xC0B888u);
    ecx = pop(c);
    ecx = pop(c);
atC0B88A:
    if (memory<u8>(ebp - 0x17) == 0) goto atC0B892;
    edi = 0 - edi;
atC0B892:
    if (memory<u32>(ebp - 0x20) != 0x46u) goto atC0B89C;
    memory<u32>(ebp - 0x1C) &= 0;
atC0B89C:
    if (memory<u32>(ebp - 0x1C) == 0) goto atC0B96A;
    if (memory<u8>(ebp - 0xD) != 0) goto atC0B8D2;
    ++memory<u32>(ebp - 0x3C);
    esi = memory<u32>(ebp - 0x38);
atC0B8B2:
    if (memory<u32>(ebp - 0x48) == 0) goto atC0B8C5;
    eax = memory<u32>(ebp - 0x34);
    memory<u32>(esi) = eax;
    eax = memory<u32>(ebp - 0x30);
    memory<u32>(esi + 4) = eax;
    goto atC0B8D2;
atC0B8C5:
    if (memory<u8>(ebp - 0xE) == 0) goto atC0B8CF;
    memory<u32>(esi) = edi;
    goto atC0B8D2;
atC0B8CF:
    memory<u16>(esi) = u16(u16(edi));
atC0B8D2:
    edi = memory<u32>(ebp - 0x28);
    memory<u8>(ebp - 0x15) = u8(memory<u8>(ebp - 0x15) + 1);
    ++edi;
    memory<u32>(ebp - 0x28) = edi;
    goto atC0B920;
atC0B8DE:
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B8E9u);  // _inc_00c0ad30
    ebx = eax;
    eax = memory<u8>(edi);
    ++edi;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 4) = ebx;
    memory<u32>(ebp - 0x28) = edi;
    if (!zero) goto atC0B958;
    eax = u8(ebx);
    push(c, eax);
    enter(c, esp, 0xBFD490u, 0xC0B902u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0B920;
    edx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp + 4);
    enter(c, esp, 0xC0AD30u, 0xC0B912u);  // _inc_00c0ad30
    ecx = memory<u8>(edi);
    ++edi;
    { const u32 left = ecx, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x28) = edi;
    if (!zero) goto atC0B948;
    --memory<u32>(ebp + 4);
atC0B920:
    if (memory<u32>(ebp - 4) != 0xFFFFFFFFu) goto atC0B936;
    if (memory<u8>(edi) != 0x25u) goto atC0B96A;
    eax = memory<u32>(ebp - 0x28);
    if (memory<u8>(eax + 1) != 0x6Eu) goto atC0B96A;
    edi = eax;
atC0B936:
    setLow(eax, memory<u8>(edi));
    if (u8(eax) != 0) goto atC0AEB0;
    goto atC0B96A;
atC0B942:
    { const u32 left = memory<u32>(ebp - 4), right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    goto atC0B95B;
atC0B948:
    if (eax == 0xFFFFFFFFu) goto atC0B958;
    push(c, memory<u32>(ebp - 0x14));
    push(c, eax);
    enter(c, esp, 0xBFCAFDu, 0xC0B956u);
    ecx = pop(c);
    ecx = pop(c);
atC0B958:
    { const u32 left = ebx, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
atC0B95B:
    if (zero) goto atC0B96A;
    push(c, memory<u32>(ebp - 0x14));
    push(c, memory<u32>(ebp - 4));
    enter(c, esp, 0xBFCAFDu, 0xC0B968u);
    ecx = pop(c);
    ecx = pop(c);
atC0B96A:
    if (memory<u32>(ebp - 0x44) != 1) goto atC0B979;
    push(c, memory<u32>(ebp - 0x24));
    enter(c, esp, 0xBF9DC8u, 0xC0B978u);  // _free_00bf9dc8
    ecx = pop(c);
atC0B979:
    if (memory<u32>(ebp - 4) != 0xFFFFFFFFu) goto atC0B99D;
    eax = memory<u32>(ebp - 0x3C);
    if (eax != 0) goto atC0B98E;
    if (memory<u8>(ebp - 0x15) != u8(eax)) goto atC0B98E;
    eax |= 0xFFFFFFFFu;
atC0B98E:
    if (memory<u8>(ebp - 0x60) == 0) goto atC0B9AD;
    ecx = memory<u32>(ebp - 0x64);
    memory<u32>(ecx + 0x70) &= 0xFFFFFFFDu;
    goto atC0B9AD;
atC0B99D:
    if (memory<u8>(ebp - 0x60) == 0) goto atC0B9AA;
    eax = memory<u32>(ebp - 0x64);
    memory<u32>(eax + 0x70) &= 0xFFFFFFFDu;
atC0B9AA:
    eax = memory<u32>(ebp - 0x3C);
atC0B9AD:
    ecx = memory<u32>(ebp + 0x188);
    edi = pop(c);
    esi = pop(c);
    ecx ^= ebp;
    ebx = pop(c);
    enter(c, esp, 0xBFE120u, 0xC0B9BDu);  // __security_check_cookie
    ebp += 0x18Cu;
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// C0BA79 _input_l_variant_00c0ba79
void enter_C0BA79(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp - 0x194;
    esp -= 0x204u;
    eax = memory<u32>(0xE15590u);
    eax ^= ebp;
    memory<u32>(ebp + 0x190) = eax;
    eax = memory<u32>(ebp + 0x1A8);
    push(c, ebx);
    push(c, esi);
    esi = memory<u32>(ebp + 0x19C);
    ebx = 0;
    push(c, edi);
    edi = memory<u32>(ebp + 0x1A0);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x50) = eax;
    eax = ebp + 0x10;
    memory<u32>(ebp - 0xC) = esi;
    memory<u32>(ebp - 0x1C) = edi;
    memory<u32>(ebp - 0x14) = eax;
    memory<u32>(ebp - 0x44) = 0x15Eu;
    memory<u32>(ebp - 0x3C) = ebx;
    memory<u32>(ebp - 0x5C) = ebx;
    memory<u32>(ebp + 4) = ebx;
    memory<u32>(ebp - 0x60) = ebx;
    if (!zero) goto atC0BAF1;
atC0BAD1:
    enter(c, esp, 0xBFFB8Bu, 0xC0BAD6u);  // LIBCRT_unmatched_00bffb8b
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    memory<u32>(eax) = 0x16u;
    enter(c, esp, 0xBF66EFu, 0xC0BAE6u);
    esp += 0x14u;
    eax |= 0xFFFFFFFFu;
    goto atC0C78C;
atC0BAF1:
    if (esi == ebx) goto atC0BAD1;
    if ((memory<u8>(esi + 0xC) & 0x40u) != 0) goto atC0BB90;
    push(c, esi);
    enter(c, esp, 0xC0D24Eu, 0xC0BB05u);
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0BB39;
    push(c, esi);
    enter(c, esp, 0xC0D24Eu, 0xC0BB11u);
    { const u32 left = eax, right = 0xFFFFFFFEu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0BB39;
    push(c, esi);
    enter(c, esp, 0xC0D24Eu, 0xC0BB1Du);
    eax = u32(s32(eax) >> 5);
    push(c, esi);
    edi = eax * 4 + 0x109EDA0;
    enter(c, esp, 0xC0D24Eu, 0xC0BB2Du);
    eax &= 0x1Fu;
    eax = eax * 0x38u;
    eax += memory<u32>(edi);
    ecx = pop(c);
    ecx = pop(c);
    goto atC0BB3E;
atC0BB39:
    eax = 0xE162C0u;
atC0BB3E:
    if ((memory<u8>(eax + 0x24) & 0x7Fu) != 0) goto atC0BAD1;
    push(c, esi);
    enter(c, esp, 0xC0D24Eu, 0xC0BB4Au);
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0BB7E;
    push(c, esi);
    enter(c, esp, 0xC0D24Eu, 0xC0BB56u);
    { const u32 left = eax, right = 0xFFFFFFFEu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0BB7E;
    push(c, esi);
    enter(c, esp, 0xC0D24Eu, 0xC0BB62u);
    eax = u32(s32(eax) >> 5);
    push(c, esi);
    edi = eax * 4 + 0x109EDA0;
    enter(c, esp, 0xC0D24Eu, 0xC0BB72u);
    eax &= 0x1Fu;
    eax = eax * 0x38u;
    eax += memory<u32>(edi);
    ecx = pop(c);
    ecx = pop(c);
    goto atC0BB83;
atC0BB7E:
    eax = 0xE162C0u;
atC0BB83:
    if ((memory<u8>(eax + 0x24) & 0x80u) != 0) goto atC0BAD1;
    edi = memory<u32>(ebp - 0x1C);
atC0BB90:
    push(c, memory<u32>(ebp + 0x1A4));
    ecx = ebp - 0x70;
    enter(c, esp, 0xBF7E24u, 0xC0BB9Eu);
    setLow(eax, memory<u8>(edi));
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(ebp - 0xE) = u8(u8(ebx));
    memory<u32>(ebp + 0xC) = ebx;
    memory<u32>(ebp - 0x34) = ebx;
    if (zero) goto atC0C77C;
atC0BBB1:
    eax = u8(eax);
    push(c, eax);
    enter(c, esp, 0xBFD998u, 0xC0BBBAu);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0BBF8;
    push(c, memory<u32>(ebp - 0xC));
    --memory<u32>(ebp + 0xC);
    esi = ebp + 0xC;
    enter(c, esp, 0xC0BA54u, 0xC0BBCDu);  // _whiteout_00c0ba54
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0BBDE;
    push(c, memory<u32>(ebp - 0xC));
    push(c, eax);
    enter(c, esp, 0xBFCAFDu, 0xC0BBDCu);
    ecx = pop(c);
    ecx = pop(c);
atC0BBDE:
    esi = memory<u32>(ebp - 0x1C);
atC0BBE1:
    ++esi;
    eax = memory<u8>(esi);
    push(c, eax);
    enter(c, esp, 0xBFD998u, 0xC0BBEBu);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (!zero) goto atC0BBE1;
    memory<u32>(ebp - 0x1C) = esi;
    goto atC0C6A1;
atC0BBF8:
    esi = memory<u32>(ebp - 0x1C);
    if (memory<u8>(esi) != 0x25u) goto atC0C639;
    edi = 0;
    memory<u32>(ebp - 0x28) = edi;
    memory<u8>(ebp - 0x3D) = u8(0);
    memory<u32>(ebp - 0x18) = edi;
    memory<u32>(ebp - 0x30) = edi;
    memory<u32>(ebp - 4) = edi;
    memory<u32>(ebp - 0x38) = edi;
    memory<u8>(ebp - 0xF) = u8(0);
    memory<u8>(ebp - 0x10) = u8(0);
    memory<u8>(ebp + 2) = u8(0);
    memory<u8>(ebp + 0xB) = u8(0);
    memory<u8>(ebp - 0xD) = u8(0);
    memory<u8>(ebp + 3) = u8(0);
    memory<u8>(ebp - 5) = u8(1);
    memory<u32>(ebp - 0x48) = edi;
atC0BC38:
    ++esi;
    ebx = memory<u8>(esi);
    eax = u8(ebx);
    push(c, eax);
    enter(c, esp, 0xBFD8A1u, 0xC0BC45u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0BC5F;
    eax = memory<u32>(ebp - 4);
    ++memory<u32>(ebp - 0x30);
    eax = eax * 0xAu;
    eax = eax + ebx - 0x30;
    memory<u32>(ebp - 4) = eax;
    goto atC0BCFF;
atC0BC5F:
    { const u32 left = ebx, right = 0x4Eu, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC0BCD5;
    if (zero) goto atC0BCFF;
    if (ebx == 0x2Au) goto atC0BCD0;
    if (ebx == 0x46u) goto atC0BCFF;
    if (ebx == 0x49u) goto atC0BC87;
    if (ebx != 0x4Cu) goto atC0BCE4;
    memory<u8>(ebp - 5) = u8(memory<u8>(ebp - 5) + 1);
    goto atC0BCFF;
atC0BC87:
    setLow(ecx, memory<u8>(esi + 1));
    if (u8(ecx) != 0x36u) goto atC0BCA4;
    eax = esi + 2;
    if (memory<u8>(eax) != 0x34u) goto atC0BCA4;
atC0BC97:
    ++memory<u32>(ebp - 0x48);
    esi = eax;
    memory<u32>(ebp - 0x24) = edi;
    memory<u32>(ebp - 0x20) = edi;
    goto atC0BCFF;
atC0BCA4:
    if (u8(ecx) != 0x33u) goto atC0BCB5;
    eax = esi + 2;
    if (memory<u8>(eax) != 0x32u) goto atC0BCB5;
    esi = eax;
    goto atC0BCFF;
atC0BCB5:
    if (u8(ecx) == 0x64u) goto atC0BCFF;
    if (u8(ecx) == 0x69u) goto atC0BCFF;
    if (u8(ecx) == 0x6Fu) goto atC0BCFF;
    if (u8(ecx) == 0x78u) goto atC0BCFF;
    if (u8(ecx) != 0x58u) goto atC0BCE4;
    goto atC0BCFF;
atC0BCD0:
    memory<u8>(ebp + 2) = u8(memory<u8>(ebp + 2) + 1);
    goto atC0BCFF;
atC0BCD5:
    if (ebx == 0x68u) goto atC0BCF9;
    if (ebx == 0x6Cu) goto atC0BCE9;
    if (ebx == 0x77u) goto atC0BCF4;
atC0BCE4:
    memory<u8>(ebp + 0xB) = u8(memory<u8>(ebp + 0xB) + 1);
    goto atC0BCFF;
atC0BCE9:
    eax = esi + 1;
    if (memory<u8>(eax) == 0x6Cu) goto atC0BC97;
    memory<u8>(ebp - 5) = u8(memory<u8>(ebp - 5) + 1);
atC0BCF4:
    memory<u8>(ebp + 3) = u8(memory<u8>(ebp + 3) + 1);
    goto atC0BCFF;
atC0BCF9:
    memory<u8>(ebp - 5) = u8(memory<u8>(ebp - 5) - 1);
    memory<u8>(ebp + 3) = u8(memory<u8>(ebp + 3) - 1);
atC0BCFF:
    if (memory<u8>(ebp + 0xB) == 0) goto atC0BC38;
    { const u8 left = memory<u8>(ebp + 2), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x1C) = esi;
    if (!zero) goto atC0BD22;
    eax = memory<u32>(ebp - 0x50);
    ebx = memory<u32>(eax);
    memory<u32>(ebp - 0x58) = eax;
    eax += 4;
    memory<u32>(ebp - 0x50) = eax;
    goto atC0BD24;
atC0BD22:
    ebx = 0;
atC0BD24:
    { const u8 left = memory<u8>(ebp + 3), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x2C) = ebx;
    memory<u8>(ebp + 0xB) = u8(0);
    if (!zero) goto atC0BD43;
    setLow(eax, memory<u8>(esi));
    if (u8(eax) == 0x53u) goto atC0BD3F;
    { const u8 left = u8(eax), right = 0x43u, result = u8(left - right); zero = result == 0; }
    memory<u8>(ebp + 3) = u8(0xFFu);
    if (!zero) goto atC0BD43;
atC0BD3F:
    memory<u8>(ebp + 3) = u8(1);
atC0BD43:
    edi = memory<u8>(esi);
    edi |= 0x20u;
    { const u32 left = edi, right = 0x6Eu, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x54) = edi;
    if (zero) goto atC0BD89;
    if (edi == 0x63u) goto atC0BD69;
    if (edi == 0x7Bu) goto atC0BD69;
    push(c, memory<u32>(ebp - 0xC));
    esi = ebp + 0xC;
    enter(c, esp, 0xC0BA54u, 0xC0BD66u);  // _whiteout_00c0ba54
    ecx = pop(c);
    goto atC0BD74;
atC0BD69:
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0BD74u);  // _inc_00c0ba31
atC0BD74:
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp + 4) = eax;
    if (zero) goto atC0C729;
    ebx = memory<u32>(ebp - 0x2C);
    esi = memory<u32>(ebp - 0x1C);
    edi = memory<u32>(ebp - 0x54);
atC0BD89:
    ecx = memory<u32>(ebp - 0x30);
    if (ecx == 0) goto atC0BD9A;
    if (memory<u32>(ebp - 4) == 0) goto atC0C6AD;
atC0BD9A:
    if (memory<u8>(ebp + 2) != 0) goto atC0BDD2;
    if (edi == 0x63u) goto atC0BDAF;
    if (edi == 0x73u) goto atC0BDAF;
    if (edi != 0x7Bu) goto atC0BDD2;
atC0BDAF:
    eax = memory<u32>(ebp - 0x58);
    ebx = memory<u32>(eax);
    eax += 4;
    memory<u32>(ebp - 0x58) = eax;
    eax += 4;
    memory<u32>(ebp - 0x50) = eax;
    eax = memory<u32>(eax - 4);
    { const u32 left = eax, right = 1, result = u32(left - right); carry = left < right; }
    memory<u32>(ebp - 0x2C) = ebx;
    memory<u32>(ebp - 0x38) = eax;
    if (carry) goto atC0C6B3;
atC0BDD2:
    { const u32 left = edi, right = 0x6Fu, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC0C1EE;
    if (zero) goto atC0C406;
    if (edi == 0x63u) goto atC0C0CE;
    { const u32 left = edi, right = 0x64u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (zero) goto atC0C406;
    if (less || zero) goto atC0C218;
    if (s32(edi) <= 103) goto atC0BE36;
    if (edi == 0x69u) goto atC0BE1E;
    if (edi != 0x6Eu) goto atC0C218;
    { const u8 left = memory<u8>(ebp + 2), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(ebp + 0xC);
    if (zero) goto atC0C60D;
    goto atC0C62D;
atC0BE1E:
    push(c, 0x64u);
    edi = pop(c);
atC0BE21:
    ebx = memory<u32>(ebp + 4);
    if (ebx != 0x2Du) goto atC0C2FA;
    memory<u8>(ebp - 0x10) = u8(1);
    goto atC0C2FF;
atC0BE36:
    ebx = 0;
    if (memory<u32>(ebp + 4) != 0x2Du) goto atC0BE47;
    eax = memory<u32>(ebp - 0x14);
    memory<u8>(eax) = u8(0x2Du);
    ++ebx;
    goto atC0BE4D;
atC0BE47:
    if (memory<u32>(ebp + 4) != 0x2Bu) goto atC0BE5E;
atC0BE4D:
    --memory<u32>(ebp - 4);
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0BE5Bu);  // _inc_00c0ba31
    memory<u32>(ebp + 4) = eax;
atC0BE5E:
    if (memory<u32>(ebp - 0x30) != 0) goto atC0BE68;
    memory<u32>(ebp - 4) |= 0xFFFFFFFFu;
atC0BE68:
    eax = memory<u8>(ebp + 4);
    goto atC0BEB5;
atC0BE6E:
    eax = memory<u32>(ebp - 4);
    --memory<u32>(ebp - 4);
    if (eax == 0) goto atC0BEC0;
    setLow(eax, memory<u8>(ebp + 4));
    ecx = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp - 0x18);
    memory<u8>(ebx + ecx) = u8(u8(eax));
    eax = ebp - 0x3C;
    push(c, eax);
    eax = ebp + 0x10;
    push(c, eax);
    ++ebx;
    push(c, ebx);
    edi = ebp - 0x14;
    esi = ebp - 0x44;
    enter(c, esp, 0xC0B9C5u, 0xC0BE99u);  // __check_float_string_00c0b9c5
    esp += 0xCu;
    if (eax == 0) goto atC0C729;
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0BEAFu);  // _inc_00c0ba31
    memory<u32>(ebp + 4) = eax;
    eax = u8(eax);
atC0BEB5:
    push(c, eax);
    enter(c, esp, 0xBFD8A1u, 0xC0BEBBu);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (!zero) goto atC0BE6E;
atC0BEC0:
    eax = memory<u32>(ebp - 0x70);
    eax = memory<u32>(eax + 0xBC);
    eax = memory<u32>(eax);
    setLow(eax, memory<u8>(eax));
    { const u8 left = u8(eax), right = memory<u8>(ebp + 4), result = u8(left - right); zero = result == 0; }
    memory<u8>(ebp - 0xF) = u8(u8(eax));
    if (!zero) goto atC0BF76;
    eax = memory<u32>(ebp - 4);
    --memory<u32>(ebp - 4);
    if (eax == 0) goto atC0BF76;
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0BEF2u);  // _inc_00c0ba31
    ecx = memory<u32>(ebp - 0x14);
    memory<u32>(ebp + 4) = eax;
    setLow(eax, memory<u8>(ebp - 0xF));
    memory<u8>(ebx + ecx) = u8(u8(eax));
    eax = ebp - 0x3C;
    push(c, eax);
    eax = ebp + 0x10;
    push(c, eax);
    ++ebx;
    push(c, ebx);
    edi = ebp - 0x14;
    esi = ebp - 0x44;
    enter(c, esp, 0xC0B9C5u, 0xC0BF13u);  // __check_float_string_00c0b9c5
    esp += 0xCu;
    if (eax == 0) goto atC0C729;
    eax = memory<u8>(ebp + 4);
    goto atC0BF6B;
atC0BF24:
    eax = memory<u32>(ebp - 4);
    --memory<u32>(ebp - 4);
    if (eax == 0) goto atC0BF76;
    eax = memory<u32>(ebp - 0x14);
    setLow(ecx, memory<u8>(ebp + 4));
    ++memory<u32>(ebp - 0x18);
    memory<u8>(ebx + eax) = u8(u8(ecx));
    eax = ebp - 0x3C;
    push(c, eax);
    eax = ebp + 0x10;
    push(c, eax);
    ++ebx;
    push(c, ebx);
    edi = ebp - 0x14;
    esi = ebp - 0x44;
    enter(c, esp, 0xC0B9C5u, 0xC0BF4Fu);  // __check_float_string_00c0b9c5
    esp += 0xCu;
    if (eax == 0) goto atC0C729;
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0BF65u);  // _inc_00c0ba31
    memory<u32>(ebp + 4) = eax;
    eax = u8(eax);
atC0BF6B:
    push(c, eax);
    enter(c, esp, 0xBFD8A1u, 0xC0BF71u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (!zero) goto atC0BF24;
atC0BF76:
    if (memory<u32>(ebp - 0x18) == 0) goto atC0C076;
    if (memory<u32>(ebp + 4) == 0x65u) goto atC0BF90;
    if (memory<u32>(ebp + 4) != 0x45u) goto atC0C076;
atC0BF90:
    eax = memory<u32>(ebp - 4);
    --memory<u32>(ebp - 4);
    if (eax == 0) goto atC0C076;
    eax = memory<u32>(ebp - 0x14);
    memory<u8>(ebx + eax) = u8(0x65u);
    eax = ebp - 0x3C;
    push(c, eax);
    eax = ebp + 0x10;
    push(c, eax);
    ++ebx;
    push(c, ebx);
    edi = ebp - 0x14;
    esi = ebp - 0x44;
    enter(c, esp, 0xC0B9C5u, 0xC0BFBAu);  // __check_float_string_00c0b9c5
    esp += 0xCu;
    if (eax == 0) goto atC0C729;
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0BFD0u);  // _inc_00c0ba31
    { const u32 left = eax, right = 0x2Du, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp + 4) = eax;
    if (!zero) goto atC0BFFB;
    eax = memory<u32>(ebp - 0x14);
    memory<u8>(ebx + eax) = u8(0x2Du);
    eax = ebp - 0x3C;
    push(c, eax);
    eax = ebp + 0x10;
    push(c, eax);
    ++ebx;
    push(c, ebx);
    enter(c, esp, 0xC0B9C5u, 0xC0BFEEu);  // __check_float_string_00c0b9c5
    esp += 0xCu;
    if (eax == 0) goto atC0C729;
    goto atC0C001;
atC0BFFB:
    if (memory<u32>(ebp + 4) != 0x2Bu) goto atC0C01E;
atC0C001:
    eax = memory<u32>(ebp - 4);
    --memory<u32>(ebp - 4);
    if (eax != 0) goto atC0C010;
    memory<u32>(ebp - 4) &= eax;
    goto atC0C01E;
atC0C010:
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0C01Bu);  // _inc_00c0ba31
    memory<u32>(ebp + 4) = eax;
atC0C01E:
    eax = memory<u8>(ebp + 4);
    goto atC0C06B;
atC0C024:
    eax = memory<u32>(ebp - 4);
    --memory<u32>(ebp - 4);
    if (eax == 0) goto atC0C076;
    eax = memory<u32>(ebp - 0x14);
    setLow(ecx, memory<u8>(ebp + 4));
    ++memory<u32>(ebp - 0x18);
    memory<u8>(ebx + eax) = u8(u8(ecx));
    eax = ebp - 0x3C;
    push(c, eax);
    eax = ebp + 0x10;
    push(c, eax);
    ++ebx;
    push(c, ebx);
    edi = ebp - 0x14;
    esi = ebp - 0x44;
    enter(c, esp, 0xC0B9C5u, 0xC0C04Fu);  // __check_float_string_00c0b9c5
    esp += 0xCu;
    if (eax == 0) goto atC0C729;
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0C065u);  // _inc_00c0ba31
    memory<u32>(ebp + 4) = eax;
    eax = u8(eax);
atC0C06B:
    push(c, eax);
    enter(c, esp, 0xBFD8A1u, 0xC0C071u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (!zero) goto atC0C024;
atC0C076:
    --memory<u32>(ebp + 0xC);
    if (memory<u32>(ebp + 4) == 0xFFFFFFFFu) goto atC0C08C;
    push(c, memory<u32>(ebp - 0xC));
    push(c, memory<u32>(ebp + 4));
    enter(c, esp, 0xBFCAFDu, 0xC0C08Au);
    ecx = pop(c);
    ecx = pop(c);
atC0C08C:
    if (memory<u32>(ebp - 0x18) == 0) goto atC0C729;
    if (memory<u8>(ebp + 2) != 0) goto atC0C62D;
    eax = memory<u32>(ebp - 0x14);
    ++memory<u32>(ebp - 0x34);
    ecx = ebp - 0x70;
    push(c, ecx);
    push(c, eax);
    push(c, memory<u32>(ebp - 0x2C));
    memory<u8>(ebx + eax) = u8(0);
    eax = u32(s32(s8(memory<u8>(ebp - 5))));
    --eax;
    push(c, eax);
    push(c, memory<u32>(0xE15BE4u));
    enter(c, esp, 0xC04FDEu, 0xC0C0C3u);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    enter(c, esp, eax, 0xC0C0C6u);
    esp += 0x10u;
    goto atC0C62D;
atC0C0CE:
    if (ecx != 0) goto atC0C0DC;
    ++memory<u32>(ebp - 4);
    memory<u32>(ebp - 0x30) = 1;
atC0C0DC:
    if (s8(memory<u8>(ebp + 3)) <= 0) goto atC0C0E6;
    memory<u8>(ebp - 0xD) = u8(1);
atC0C0E6:
    --memory<u32>(ebp + 0xC);
    { const u32 left = memory<u32>(ebp + 4), right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    esi = ebx;
    if (zero) goto atC0C0FE;
    push(c, memory<u32>(ebp - 0xC));
    push(c, memory<u32>(ebp + 4));
    enter(c, esp, 0xBFCAFDu, 0xC0C0FCu);
    ecx = pop(c);
    ecx = pop(c);
atC0C0FE:
    if (edi == 0x63u) goto atC0C106;
atC0C103:
    --memory<u32>(ebp - 0x38);
atC0C106:
    if (memory<u32>(ebp - 0x30) == 0) goto atC0C11A;
    eax = memory<u32>(ebp - 4);
    --memory<u32>(ebp - 4);
    if (eax == 0) goto atC0C3C9;
atC0C11A:
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0C125u);  // _inc_00c0ba31
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp + 4) = eax;
    if (zero) goto atC0C3B6;
    if (edi == 0x63u) goto atC0C17F;
    if (edi != 0x73u) goto atC0C14E;
    if (s32(eax) < 9) goto atC0C149;
    if (s32(eax) <= 13) goto atC0C3B6;
atC0C149:
    if (eax != 0x20u) goto atC0C17F;
atC0C14E:
    if (edi != 0x7Bu) goto atC0C3B6;
    edi = u32(s32(s8(memory<u8>(ebp - 0xF))));
    edx = 0;
    ecx = eax;
    ecx &= 7;
    ++edx;
    edx = edx << (ecx & 31);
    ecx = eax;
    ecx = u32(s32(ecx) >> 3);
    ecx = u32(s32(s8(memory<u8>(ebp + ecx + 0x170))));
    ecx ^= edi;
    if ((ecx & edx) == 0) goto atC0C3B6;
    edi = memory<u32>(ebp - 0x54);
atC0C17F:
    if (memory<u8>(ebp + 2) != 0) goto atC0C3B0;
    if (memory<u32>(ebp - 0x38) == 0) goto atC0C6EB;
    if (memory<u8>(ebp - 0xD) == 0) goto atC0C3A5;
    memory<u8>(ebp - 0x4C) = u8(u8(eax));
    eax = u8(eax);
    push(c, eax);
    enter(c, esp, 0xBFD490u, 0xC0C1A9u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0C1BC;
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0C1B9u);  // _inc_00c0ba31
    memory<u8>(ebp - 0x4B) = u8(u8(eax));
atC0C1BC:
    eax = ebp - 0x70;
    push(c, eax);
    eax = memory<u32>(ebp - 0x70);
    memory<u32>(ebp - 0x5C) = 0x3Fu;
    push(c, memory<u32>(eax + 0xAC));
    eax = ebp - 0x4C;
    push(c, eax);
    eax = ebp - 0x5C;
    push(c, eax);
    enter(c, esp, 0xC27B89u, 0xC0C1DDu);
    setWord(eax, memory<u16>(ebp - 0x5C));
    esp += 0x10u;
    memory<u16>(ebx) = u16(u16(eax));
    ++ebx;
    ++ebx;
    goto atC0C3A8;
atC0C1EE:
    eax = edi;
    eax -= 0x70u;
    if (eax == 0) goto atC0C402;
    eax -= 3;
    if (eax == 0) goto atC0C0DC;
    --eax;
    --eax;
    if (eax == 0) goto atC0C406;
    eax -= 3;
    if (eax == 0) goto atC0BE21;
    eax -= 3;
    if (eax == 0) goto atC0C23C;
atC0C218:
    eax = memory<u8>(esi);
    if (eax != memory<u32>(ebp + 4)) goto atC0C6CF;
    memory<u8>(ebp - 0xE) = u8(memory<u8>(ebp - 0xE) - 1);
    if (memory<u8>(ebp + 2) != 0) goto atC0C62D;
    eax = memory<u32>(ebp - 0x58);
    memory<u32>(ebp - 0x50) = eax;
    goto atC0C62D;
atC0C23C:
    if (s8(memory<u8>(ebp + 3)) <= 0) goto atC0C246;
    memory<u8>(ebp - 0xD) = u8(1);
atC0C246:
    ++esi;
    if (memory<u8>(esi) != 0x5Eu) goto atC0C251;
    ++esi;
    memory<u8>(ebp - 0xF) = u8(0xFFu);
atC0C251:
    push(c, 0x20u);
    eax = ebp + 0x170;
    push(c, 0);
    push(c, eax);
    enter(c, esp, 0xBF79F0u, 0xC0C261u);  // _memset
    esp += 0xCu;
    if (memory<u8>(esi) != 0x5Du) goto atC0C275;
    setLow(edx, 0x5Du);
    ++esi;
    memory<u8>(ebp + 0x17B) = u8(0x20u);
    goto atC0C2DE;
atC0C275:
    setLow(edx, memory<u8>(ebp - 0x3D));
    goto atC0C2DE;
atC0C27A:
    ++esi;
    if (u8(eax) != 0x2Du) goto atC0C2C4;
    if (u8(edx) == 0) goto atC0C2C4;
    setLow(ecx, memory<u8>(esi));
    if (u8(ecx) == 0x5Du) goto atC0C2C4;
    ++esi;
    if (u8(edx) >= u8(ecx)) goto atC0C293;
    setLow(eax, u8(ecx));
    goto atC0C297;
atC0C293:
    setLow(eax, u8(edx));
    setLow(edx, u8(ecx));
atC0C297:
    if (u8(edx) > u8(eax)) goto atC0C2C0;
    setLow(eax, u8(eax) - u8(edx));
    setLow(eax, u8(eax) + 1);
    edi = u8(edx);
    edx = u8(eax);
atC0C2A5:
    ecx = edi;
    ecx &= 7;
    eax = edi;
    setLow(ebx, 1);
    setLow(ebx, u8(ebx) << (ecx & 31));
    eax = eax >> 3;
    eax = ebp + eax + 0x170;
    memory<u8>(eax) = u8(memory<u8>(eax) | u8(ebx));
    ++edi;
    --edx;
    if (edx != 0) goto atC0C2A5;
atC0C2C0:
    setLow(edx, 0);
    goto atC0C2DE;
atC0C2C4:
    ecx = u8(eax);
    setLow(edx, u8(eax));
    eax = ecx;
    ecx &= 7;
    setLow(ebx, 1);
    eax = eax >> 3;
    setLow(ebx, u8(ebx) << (ecx & 31));
    eax = ebp + eax + 0x170;
    memory<u8>(eax) = u8(memory<u8>(eax) | u8(ebx));
atC0C2DE:
    setLow(eax, memory<u8>(esi));
    if (u8(eax) != 0x5Du) goto atC0C27A;
    if (u8(eax) == 0) goto atC0C729;
    ebx = memory<u32>(ebp - 0x2C);
    edi = memory<u32>(ebp - 0x54);
    memory<u32>(ebp - 0x1C) = esi;
    goto atC0C0E6;
atC0C2FA:
    if (ebx != 0x2Bu) goto atC0C31E;
atC0C2FF:
    { const u32 left = memory<u32>(ebp - 4), right = 1, result = u32(left - right); memory<u32>(ebp - 4) = result; zero = result == 0; }
    if (!zero) goto atC0C30E;
    if (ecx == 0) goto atC0C30E;
    memory<u8>(ebp + 0xB) = u8(1);
    goto atC0C31E;
atC0C30E:
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0C319u);  // _inc_00c0ba31
    ebx = eax;
    memory<u32>(ebp + 4) = ebx;
atC0C31E:
    if (ebx != 0x30u) goto atC0C438;
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0C332u);  // _inc_00c0ba31
    ebx = eax;
    { const u8 left = u8(ebx), right = 0x78u, result = u8(left - right); zero = result == 0; }
    memory<u32>(ebp + 4) = ebx;
    if (zero) goto atC0C37A;
    if (u8(ebx) == 0x58u) goto atC0C37A;
    { const u32 left = edi, right = 0x78u, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x18) = 1;
    if (zero) goto atC0C35F;
    if (memory<u32>(ebp - 0x30) == 0) goto atC0C35B;
    { const u32 left = memory<u32>(ebp - 4), right = 1, result = u32(left - right); memory<u32>(ebp - 4) = result; zero = result == 0; }
    if (!zero) goto atC0C35B;
    memory<u8>(ebp + 0xB) = u8(memory<u8>(ebp + 0xB) + 1);
atC0C35B:
    push(c, 0x6Fu);
    goto atC0C39F;
atC0C35F:
    --memory<u32>(ebp + 0xC);
    if (ebx == 0xFFFFFFFFu) goto atC0C372;
    push(c, memory<u32>(ebp - 0xC));
    push(c, ebx);
    enter(c, esp, 0xBFCAFDu, 0xC0C370u);
    ecx = pop(c);
    ecx = pop(c);
atC0C372:
    push(c, 0x30u);
    ebx = pop(c);
    goto atC0C435;
atC0C37A:
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0C385u);  // _inc_00c0ba31
    { const u32 left = memory<u32>(ebp - 0x30), right = 0, result = u32(left - right); zero = result == 0; }
    ebx = eax;
    memory<u32>(ebp + 4) = ebx;
    if (zero) goto atC0C39D;
    memory<u32>(ebp - 4) -= 2;
    if (s32(memory<u32>(ebp - 4)) >= 1) goto atC0C39D;
    memory<u8>(ebp + 0xB) = u8(memory<u8>(ebp + 0xB) + 1);
atC0C39D:
    push(c, 0x78u);
atC0C39F:
    edi = pop(c);
    goto atC0C438;
atC0C3A5:
    memory<u8>(ebx) = u8(u8(eax));
    ++ebx;
atC0C3A8:
    memory<u32>(ebp - 0x2C) = ebx;
    goto atC0C103;
atC0C3B0:
    ++esi;
    goto atC0C106;
atC0C3B6:
    --memory<u32>(ebp + 0xC);
    if (eax == 0xFFFFFFFFu) goto atC0C3C9;
    push(c, memory<u32>(ebp - 0xC));
    push(c, eax);
    enter(c, esp, 0xBFCAFDu, 0xC0C3C7u);
    ecx = pop(c);
    ecx = pop(c);
atC0C3C9:
    if (esi == ebx) goto atC0C729;
    if (memory<u8>(ebp + 2) != 0) goto atC0C62D;
    ++memory<u32>(ebp - 0x34);
    if (memory<u32>(ebp - 0x54) == 0x63u) goto atC0C62D;
    { const u8 left = memory<u8>(ebp - 0xD), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(ebp - 0x2C);
    if (zero) goto atC0C3FA;
    memory<u16>(eax) = u16(memory<u16>(eax) & 0);
    goto atC0C62D;
atC0C3FA:
    memory<u8>(eax) = u8(0);
    goto atC0C62D;
atC0C402:
    memory<u8>(ebp - 5) = u8(1);
atC0C406:
    ebx = memory<u32>(ebp + 4);
    if (ebx != 0x2Du) goto atC0C414;
    memory<u8>(ebp - 0x10) = u8(1);
    goto atC0C419;
atC0C414:
    if (ebx != 0x2Bu) goto atC0C438;
atC0C419:
    { const u32 left = memory<u32>(ebp - 4), right = 1, result = u32(left - right); memory<u32>(ebp - 4) = result; zero = result == 0; }
    if (!zero) goto atC0C428;
    if (ecx == 0) goto atC0C428;
    memory<u8>(ebp + 0xB) = u8(1);
    goto atC0C438;
atC0C428:
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0C433u);  // _inc_00c0ba31
    ebx = eax;
atC0C435:
    memory<u32>(ebp + 4) = ebx;
atC0C438:
    if (memory<u32>(ebp - 0x48) == 0) goto atC0C53C;
    if (memory<u8>(ebp + 0xB) != 0) goto atC0C51A;
atC0C44C:
    if (edi == 0x78u) goto atC0C4A2;
    if (edi == 0x70u) goto atC0C4A2;
    eax = u8(ebx);
    push(c, eax);
    enter(c, esp, 0xBFD8A1u, 0xC0C45Fu);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0C507;
    if (edi != 0x6Fu) goto atC0C48B;
    if (s32(ebx) >= 56) goto atC0C507;
    eax = memory<u32>(ebp - 0x24);
    ecx = memory<u32>(ebp - 0x20);
    ecx = x32::shld(ecx, eax, 3);
    eax = eax << 3;
    memory<u32>(ebp - 0x24) = eax;
    memory<u32>(ebp - 0x20) = ecx;
    goto atC0C4DA;
atC0C48B:
    push(c, 0);
    push(c, 0xAu);
    push(c, memory<u32>(ebp - 0x20));
    push(c, memory<u32>(ebp - 0x24));
    enter(c, esp, 0xBF7DF0u, 0xC0C49Au);
    memory<u32>(ebp - 0x24) = eax;
    memory<u32>(ebp - 0x20) = edx;
    goto atC0C4DA;
atC0C4A2:
    esi = u8(ebx);
    push(c, esi);
    enter(c, esp, 0xBFD91Eu, 0xC0C4ABu);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0C507;
    eax = memory<u32>(ebp - 0x24);
    ecx = memory<u32>(ebp - 0x20);
    ecx = x32::shld(ecx, eax, 4);
    eax = eax << 4;
    push(c, esi);
    memory<u32>(ebp - 0x24) = eax;
    memory<u32>(ebp - 0x20) = ecx;
    enter(c, esp, 0xBFD8A1u, 0xC0C4C9u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    ebx = u32(s32(s8(u8(ebx))));
    if (!zero) goto atC0C4D7;
    ebx &= 0xFFFFFFDFu;
    ebx -= 7;
atC0C4D7:
    memory<u32>(ebp + 4) = ebx;
atC0C4DA:
    ++memory<u32>(ebp - 0x18);
    eax = ebx - 0x30;
    edx = u32(s32(eax) >> 31);
    { const u32 left = memory<u32>(ebp - 0x24), right = eax, result = u32(left + right); memory<u32>(ebp - 0x24) = result; carry = result < left; }
    memory<u32>(ebp - 0x20) = memory<u32>(ebp - 0x20) + edx + u32(carry);
    if (memory<u32>(ebp - 0x30) == 0) goto atC0C4F2;
    { const u32 left = memory<u32>(ebp - 4), right = 1, result = u32(left - right); memory<u32>(ebp - 4) = result; zero = result == 0; }
    if (zero) goto atC0C51A;
atC0C4F2:
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0C4FDu);  // _inc_00c0ba31
    ebx = eax;
    memory<u32>(ebp + 4) = ebx;
    goto atC0C44C;
atC0C507:
    --memory<u32>(ebp + 0xC);
    if (ebx == 0xFFFFFFFFu) goto atC0C51A;
    push(c, memory<u32>(ebp - 0xC));
    push(c, ebx);
    enter(c, esp, 0xBFCAFDu, 0xC0C518u);
    ecx = pop(c);
    ecx = pop(c);
atC0C51A:
    if (memory<u8>(ebp - 0x10) == 0) goto atC0C5EB;
    eax = memory<u32>(ebp - 0x24);
    ecx = memory<u32>(ebp - 0x20);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    ecx = ecx + 0 + u32(carry);
    ecx = 0 - ecx;
    memory<u32>(ebp - 0x24) = eax;
    memory<u32>(ebp - 0x20) = ecx;
    goto atC0C5EB;
atC0C53C:
    if (memory<u8>(ebp + 0xB) != 0) goto atC0C5E2;
atC0C546:
    if (edi == 0x78u) goto atC0C579;
    if (edi == 0x70u) goto atC0C579;
    eax = u8(ebx);
    push(c, eax);
    enter(c, esp, 0xBFD8A1u, 0xC0C559u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0C5CF;
    if (edi != 0x6Fu) goto atC0C56E;
    if (s32(ebx) >= 56) goto atC0C5CF;
    memory<u32>(ebp - 0x28) = memory<u32>(ebp - 0x28) << 3;
    goto atC0C5A2;
atC0C56E:
    eax = memory<u32>(ebp - 0x28);
    eax = eax * 0xAu;
    memory<u32>(ebp - 0x28) = eax;
    goto atC0C5A2;
atC0C579:
    esi = u8(ebx);
    push(c, esi);
    enter(c, esp, 0xBFD91Eu, 0xC0C582u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0C5CF;
    memory<u32>(ebp - 0x28) = memory<u32>(ebp - 0x28) << 4;
    push(c, esi);
    enter(c, esp, 0xBFD8A1u, 0xC0C591u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    ebx = u32(s32(s8(u8(ebx))));
    if (!zero) goto atC0C59F;
    ebx &= 0xFFFFFFDFu;
    ebx -= 7;
atC0C59F:
    memory<u32>(ebp + 4) = ebx;
atC0C5A2:
    eax = memory<u32>(ebp - 0x28);
    ++memory<u32>(ebp - 0x18);
    { const u32 left = memory<u32>(ebp - 0x30), right = 0, result = u32(left - right); zero = result == 0; }
    eax = eax + ebx - 0x30;
    memory<u32>(ebp - 0x28) = eax;
    if (zero) goto atC0C5BA;
    { const u32 left = memory<u32>(ebp - 4), right = 1, result = u32(left - right); memory<u32>(ebp - 4) = result; zero = result == 0; }
    if (zero) goto atC0C5E2;
atC0C5BA:
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0C5C5u);  // _inc_00c0ba31
    ebx = eax;
    memory<u32>(ebp + 4) = ebx;
    goto atC0C546;
atC0C5CF:
    --memory<u32>(ebp + 0xC);
    if (ebx == 0xFFFFFFFFu) goto atC0C5E2;
    push(c, memory<u32>(ebp - 0xC));
    push(c, ebx);
    enter(c, esp, 0xBFCAFDu, 0xC0C5E0u);
    ecx = pop(c);
    ecx = pop(c);
atC0C5E2:
    if (memory<u8>(ebp - 0x10) == 0) goto atC0C5EB;
    memory<u32>(ebp - 0x28) = 0 - memory<u32>(ebp - 0x28);
atC0C5EB:
    if (edi != 0x46u) goto atC0C5F4;
    memory<u32>(ebp - 0x18) &= 0;
atC0C5F4:
    if (memory<u32>(ebp - 0x18) == 0) goto atC0C729;
    if (memory<u8>(ebp + 2) != 0) goto atC0C62D;
    ++memory<u32>(ebp - 0x34);
    ebx = memory<u32>(ebp - 0x2C);
    eax = memory<u32>(ebp - 0x28);
atC0C60D:
    if (memory<u32>(ebp - 0x48) == 0) goto atC0C620;
    eax = memory<u32>(ebp - 0x24);
    memory<u32>(ebx) = eax;
    eax = memory<u32>(ebp - 0x20);
    memory<u32>(ebx + 4) = eax;
    goto atC0C62D;
atC0C620:
    if (memory<u8>(ebp - 5) == 0) goto atC0C62A;
    memory<u32>(ebx) = eax;
    goto atC0C62D;
atC0C62A:
    memory<u16>(ebx) = u16(u16(eax));
atC0C62D:
    esi = memory<u32>(ebp - 0x1C);
    memory<u8>(ebp - 0xE) = u8(memory<u8>(ebp - 0xE) + 1);
    ++esi;
    memory<u32>(ebp - 0x1C) = esi;
    goto atC0C683;
atC0C639:
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0C644u);  // _inc_00c0ba31
    ebx = eax;
    eax = memory<u8>(esi);
    ++esi;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp + 4) = ebx;
    memory<u32>(ebp - 0x1C) = esi;
    if (!zero) goto atC0C717;
    eax = u8(ebx);
    push(c, eax);
    enter(c, esp, 0xBFD490u, 0xC0C661u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC0C683;
    edx = memory<u32>(ebp - 0xC);
    ++memory<u32>(ebp + 0xC);
    enter(c, esp, 0xC0BA31u, 0xC0C671u);  // _inc_00c0ba31
    ecx = memory<u8>(esi);
    ++esi;
    { const u32 left = ecx, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x1C) = esi;
    if (!zero) goto atC0C707;
    --memory<u32>(ebp + 0xC);
atC0C683:
    if (memory<u32>(ebp + 4) != 0xFFFFFFFFu) goto atC0C6A1;
    if (memory<u8>(esi) != 0x25u) goto atC0C729;
    eax = memory<u32>(ebp - 0x1C);
    if (memory<u8>(eax + 1) != 0x6Eu) goto atC0C729;
    esi = eax;
atC0C6A1:
    setLow(eax, memory<u8>(esi));
    if (u8(eax) != 0) goto atC0BBB1;
    goto atC0C729;
atC0C6AD:
    { const u32 left = memory<u32>(ebp + 4), right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    goto atC0C71A;
atC0C6B3:
    if (s8(memory<u8>(ebp + 3)) <= 0) goto atC0C6BF;
    memory<u16>(ebx) = u16(memory<u16>(ebx) & 0);
    goto atC0C6C2;
atC0C6BF:
    memory<u8>(ebx) = u8(0);
atC0C6C2:
    enter(c, esp, 0xBFFB8Bu, 0xC0C6C7u);  // LIBCRT_unmatched_00bffb8b
    memory<u32>(eax) = 0xCu;
    goto atC0C729;
atC0C6CF:
    if (memory<u32>(ebp + 4) == 0xFFFFFFFFu) goto atC0C6E2;
    push(c, memory<u32>(ebp - 0xC));
    push(c, memory<u32>(ebp + 4));
    enter(c, esp, 0xBFCAFDu, 0xC0C6E0u);
    ecx = pop(c);
    ecx = pop(c);
atC0C6E2:
    memory<u32>(ebp - 0x60) = 1;
    goto atC0C729;
atC0C6EB:
    enter(c, esp, 0xBFFB8Bu, 0xC0C6F0u);  // LIBCRT_unmatched_00bffb8b
    { const u8 left = memory<u8>(ebp - 0xD), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(eax) = 0xCu;
    if (zero) goto atC0C702;
    memory<u16>(esi) = u16(memory<u16>(esi) & 0);
    goto atC0C729;
atC0C702:
    memory<u8>(esi) = u8(0);
    goto atC0C729;
atC0C707:
    if (eax == 0xFFFFFFFFu) goto atC0C717;
    push(c, memory<u32>(ebp - 0xC));
    push(c, eax);
    enter(c, esp, 0xBFCAFDu, 0xC0C715u);
    ecx = pop(c);
    ecx = pop(c);
atC0C717:
    { const u32 left = ebx, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
atC0C71A:
    if (zero) goto atC0C729;
    push(c, memory<u32>(ebp - 0xC));
    push(c, memory<u32>(ebp + 4));
    enter(c, esp, 0xBFCAFDu, 0xC0C727u);
    ecx = pop(c);
    ecx = pop(c);
atC0C729:
    if (memory<u32>(ebp - 0x3C) != 1) goto atC0C738;
    push(c, memory<u32>(ebp - 0x14));
    enter(c, esp, 0xBF9DC8u, 0xC0C737u);  // _free_00bf9dc8
    ecx = pop(c);
atC0C738:
    if (memory<u32>(ebp + 4) != 0xFFFFFFFFu) goto atC0C75C;
    eax = memory<u32>(ebp - 0x34);
    if (eax != 0) goto atC0C74D;
    if (memory<u8>(ebp - 0xE) != u8(eax)) goto atC0C74D;
    eax |= 0xFFFFFFFFu;
atC0C74D:
    if (memory<u8>(ebp - 0x64) == 0) goto atC0C78C;
    ecx = memory<u32>(ebp - 0x68);
    memory<u32>(ecx + 0x70) &= 0xFFFFFFFDu;
    goto atC0C78C;
atC0C75C:
    if (memory<u32>(ebp - 0x60) != 1) goto atC0C77C;
    enter(c, esp, 0xBFFB8Bu, 0xC0C767u);  // LIBCRT_unmatched_00bffb8b
    memory<u32>(eax) = 0x16u;
    eax = 0;
    push(c, eax);
    push(c, eax);
    push(c, eax);
    push(c, eax);
    push(c, eax);
    enter(c, esp, 0xBF66EFu, 0xC0C779u);
    esp += 0x14u;
atC0C77C:
    if (memory<u8>(ebp - 0x64) == 0) goto atC0C789;
    eax = memory<u32>(ebp - 0x68);
    memory<u32>(eax + 0x70) &= 0xFFFFFFFDu;
atC0C789:
    eax = memory<u32>(ebp - 0x34);
atC0C78C:
    ecx = memory<u32>(ebp + 0x190);
    edi = pop(c);
    esi = pop(c);
    ecx ^= ebp;
    ebx = pop(c);
    enter(c, esp, 0xBFE120u, 0xC0C79Cu);  // __security_check_cookie
    ebp += 0x194u;
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// C0C7A4 BSP_CrtCopyAligned128Chunks
void enter_C0C7A4(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4], &x5 = c.x[5], &x6 = c.x[6], &x7 = c.x[7];
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = edi;
    wordC = esi;
    esi = arg2;
    edi = arg1;
    ecx = arg3;
    ecx = ecx >> 7;
    goto atC0C7C4;
atC0C7C4:
    x0 = memory<x32::Xmm>(esi);
    x1 = memory<x32::Xmm>(esi + 0x10);
    x2 = memory<x32::Xmm>(esi + 0x20);
    x3 = memory<x32::Xmm>(esi + 0x30);
    memory<x32::Xmm>(edi) = x0;
    memory<x32::Xmm>(edi + 0x10) = x1;
    memory<x32::Xmm>(edi + 0x20) = x2;
    memory<x32::Xmm>(edi + 0x30) = x3;
    x4 = memory<x32::Xmm>(esi + 0x40);
    x5 = memory<x32::Xmm>(esi + 0x50);
    x6 = memory<x32::Xmm>(esi + 0x60);
    x7 = memory<x32::Xmm>(esi + 0x70);
    memory<x32::Xmm>(edi + 0x40) = x4;
    memory<x32::Xmm>(edi + 0x50) = x5;
    memory<x32::Xmm>(edi + 0x60) = x6;
    memory<x32::Xmm>(edi + 0x70) = x7;
    esi = esi + 0x80;
    edi = edi + 0x80;
    --ecx;
    if (ecx != 0) goto atC0C7C4;
    esi = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C0C82B __VEC_memcpy
void enter_C0C82B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = ebp;
    ebp = (entry - 4);
    word10 = edi;
    wordC = esi;
    word8 = ebx;
    ebx = arg2;
    eax = ebx;
    edx = u32(s32(eax) >> 31);
    ecx = eax;
    eax = arg1;
    ecx ^= edx;
    ecx -= edx;
    ecx &= 0xFu;
    ecx ^= edx;
    ecx -= edx;
    edx = u32(s32(eax) >> 31);
    edi = eax;
    edi ^= edx;
    edi -= edx;
    edi &= 0xFu;
    edi ^= edx;
    edi -= edx;
    edx = ecx;
    edx |= edi;
    if (edx != 0) goto atC0C8AE;
    esi = arg3;
    ecx = esi;
    ecx &= 0x7Fu;
    word1C = ecx;
    if (esi == ecx) goto atC0C886;
    esi -= ecx;
    word24 = esi;
    word28 = ebx;
    word2C = eax;
    enter(c, entry - 0x2C, 0xC0C7A4u, 0xC0C87Du);  // CrtCopyAligned128Chunks
    eax = arg1;
    ecx = word1C;
atC0C886:
    if (ecx == 0) goto atC0C901;
    ebx = arg3;
    edx = arg2;
    edx += ebx;
    edx -= ecx;
    word18 = edx;
    ebx += eax;
    ebx -= ecx;
    word14 = ebx;
    esi = word18;
    edi = word14;
    ecx = word1C;
    for (; ecx; --ecx) { memory<u8>(edi) = memory<u8>(esi); edi += 1; esi += 1; }
    eax = arg1;
    goto atC0C901;
atC0C8AE:
    if (ecx != edi) goto atC0C8E7;
    ecx = 0 - ecx;
    ecx += 0x10u;
    word20 = ecx;
    esi = arg2;
    edi = arg1;
    ecx = word20;
    for (; ecx; --ecx) { memory<u8>(edi) = memory<u8>(esi); edi += 1; esi += 1; }
    ecx = arg1;
    ecx += word20;
    edx = arg2;
    edx += word20;
    eax = arg3;
    eax -= word20;
    word24 = eax;
    word28 = edx;
    word2C = ecx;
    enter(c, entry - 0x2C, 0xC0C82Bu, 0xC0C8DFu);  // __VEC_memcpy
    eax = arg1;
    goto atC0C901;
atC0C8E7:
    esi = arg2;
    edi = arg1;
    ecx = arg3;
    edx = ecx;
    ecx = ecx >> 2;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    ecx = edx;
    ecx &= 3;
    for (; ecx; --ecx) { memory<u8>(edi) = memory<u8>(esi); edi += 1; esi += 1; }
    eax = arg1;
atC0C901:
    ebx = word8;
    esi = wordC;
    edi = word10;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C0C90E fastzero_I
void enter_C0C90E(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = edi;
    edi = arg1;
    ecx = arg2;
    ecx = ecx >> 7;
    x0 = {};
    goto atC0C92E;
atC0C92E:
    memory<x32::Xmm>(edi) = x0;
    memory<x32::Xmm>(edi + 0x10) = x0;
    memory<x32::Xmm>(edi + 0x20) = x0;
    memory<x32::Xmm>(edi + 0x30) = x0;
    memory<x32::Xmm>(edi + 0x40) = x0;
    memory<x32::Xmm>(edi + 0x50) = x0;
    memory<x32::Xmm>(edi + 0x60) = x0;
    memory<x32::Xmm>(edi + 0x70) = x0;
    edi = edi + 0x80;
    --ecx;
    if (ecx != 0) goto atC0C92E;
    edi = word8;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C0C965 __VEC_memzero
void enter_C0C965(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = edi;
    eax = arg1;
    edx = u32(s32(eax) >> 31);
    edi = eax;
    edi ^= edx;
    edi -= edx;
    edi &= 0xFu;
    edi ^= edx;
    edi -= edx;
    if (edi != 0) goto atC0C9BF;
    ecx = arg3;
    edx = ecx;
    edx &= 0x7Fu;
    word10 = edx;
    if (ecx == edx) goto atC0C9A4;
    ecx -= edx;
    word18 = ecx;
    word1C = eax;
    enter(c, entry - 0x1C, 0xC0C90Eu, 0xC0C99Bu);  // fastzero_I
    eax = arg1;
    edx = word10;
atC0C9A4:
    if (edx == 0) goto atC0C9ED;
    eax += arg3;
    eax -= edx;
    wordC = eax;
    eax = 0;
    edi = wordC;
    ecx = word10;
    for (; ecx; --ecx) { memory<u8>(edi) = u8(eax); edi += 1; }
    eax = arg1;
    goto atC0C9ED;
atC0C9BF:
    edi = 0 - edi;
    edi += 0x10u;
    word14 = edi;
    eax = 0;
    edi = arg1;
    ecx = word14;
    for (; ecx; --ecx) { memory<u8>(edi) = u8(eax); edi += 1; }
    eax = word14;
    ecx = arg1;
    edx = arg3;
    ecx += eax;
    edx -= eax;
    word18 = edx;
    word1C = 0;
    word20 = ecx;
    enter(c, entry - 0x20, 0xC0C965u, 0xC0C9E7u);  // __VEC_memzero
    eax = arg1;
atC0C9ED:
    edi = word8;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C0F0E4 ___libm_error_support
void enter_C0F0E4(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp -= 0x28u;
    eax = 0;
    { const u32 left = memory<u32>(0x109E1B8u), right = eax, result = u32(left - right); zero = result == 0; }
    push(c, ebx);
    ebx = memory<u32>(ebp + 0xC);
    push(c, esi);
    esi = memory<u32>(ebp + 0x10);
    push(c, edi);
    edi = memory<u32>(ebp + 8);
    memory<u8>(ebp - 8) = u8(u8(eax));
    memory<u8>(ebp - 7) = u8(u8(eax));
    memory<u8>(ebp - 6) = u8(u8(eax));
    memory<u8>(ebp - 5) = u8(u8(eax));
    memory<u8>(ebp - 4) = u8(u8(eax));
    memory<u8>(ebp - 3) = u8(u8(eax));
    memory<u8>(ebp - 2) = u8(u8(eax));
    memory<u8>(ebp - 1) = u8(u8(eax));
    if (zero) goto atC0F126;
    push(c, memory<u32>(0x109ED80u));
    enter(c, esp, 0xC04FDEu, 0xC0F123u);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    goto atC0F12B;
atC0F126:
    eax = 0xC28545u;
atC0F12B:
    ecx = memory<u32>(ebp + 0x14);
    edx = 0xA6u;
    { const u32 left = ecx, right = edx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC0F2AF;
    if (zero) goto atC0F29C;
    { const u32 left = ecx, right = 0x19u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC0F242;
    if (zero) goto atC0F239;
    edx = ecx;
    push(c, 2);
    ecx = pop(c);
    edx -= ecx;
    if (edx == 0) goto atC0F22A;
    --edx;
    if (edx == 0) goto atC0F221;
    edx -= 5;
    if (edx == 0) goto atC0F212;
    --edx;
    if (edx == 0) goto atC0F1FA;
    edx -= 5;
    if (edx == 0) goto atC0F1EA;
    --edx;
    if (edx == 0) goto atC0F1C1;
    edx -= 9;
    if (edx != 0) goto atC0F359;
    memory<u32>(ebp - 0x28) = 3;
atC0F18C:
    memory<u32>(ebp - 0x24) = 0xD571C4u;  // "pow"
atC0F193:
    fpu.push(memory<double>(edi));
    ecx = ebp - 0x28;
    memory<double>(ebp - 0x20) = fpu.pop();
    push(c, ecx);
    fpu.push(memory<double>(ebx));
    memory<double>(ebp - 0x18) = fpu.pop();
    fpu.push(memory<double>(esi));
    memory<double>(ebp - 0x10) = fpu.pop();
    enter(c, esp, eax, 0xC0F1A8u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (!zero) goto atC0F354;
    enter(c, esp, 0xBFFB8Bu, 0xC0F1B6u);  // LIBCRT_unmatched_00bffb8b
    memory<u32>(eax) = 0x22u;
    goto atC0F354;
atC0F1C1:
    memory<u32>(ebp - 0x24) = 0xD571FCu;  // "exp"
atC0F1C8:
    fpu.push(memory<double>(edi));
    ecx = ebp - 0x28;
    memory<double>(ebp - 0x20) = fpu.pop();
    push(c, ecx);
    fpu.push(memory<double>(ebx));
    memory<u32>(ebp - 0x28) = 4;
    memory<double>(ebp - 0x18) = fpu.pop();
    fpu.push(memory<double>(esi));
    memory<double>(ebp - 0x10) = fpu.pop();
    enter(c, esp, eax, 0xC0F1E4u);
    ecx = pop(c);
    goto atC0F354;
atC0F1EA:
    memory<u32>(ebp - 0x28) = 3;
    memory<u32>(ebp - 0x24) = 0xD571FCu;  // "exp"
    goto atC0F193;
atC0F1FA:
    memory<u32>(ebp - 0x24) = 0xD571D4u;  // "log10"
atC0F201:
    fpu.push(memory<double>(edi));
    memory<double>(ebp - 0x20) = fpu.pop();
    fpu.push(memory<double>(ebx));
    memory<double>(ebp - 0x18) = fpu.pop();
    fpu.push(memory<double>(esi));
    goto atC0F334;
atC0F212:
    memory<u32>(ebp - 0x28) = ecx;
    memory<u32>(ebp - 0x24) = 0xD571D4u;  // "log10"
    goto atC0F193;
atC0F221:
    memory<u32>(ebp - 0x24) = 0xD571D0u;  // "log"
    goto atC0F201;
atC0F22A:
    memory<u32>(ebp - 0x28) = ecx;
    memory<u32>(ebp - 0x24) = 0xD571D0u;  // "log"
    goto atC0F193;
atC0F239:
    memory<u32>(ebp - 0x24) = 0xD571C4u;  // "pow"
    goto atC0F1C8;
atC0F242:
    ecx -= 0x1Au;
    if (ecx == 0) goto atC0F295;
    --ecx;
    if (ecx == 0) goto atC0F289;
    --ecx;
    if (ecx == 0) goto atC0F27D;
    --ecx;
    if (ecx == 0) goto atC0F270;
    ecx -= 0x1Du;
    if (ecx == 0) goto atC0F267;
    ecx -= 3;
    if (ecx != 0) goto atC0F359;
atC0F25E:
    memory<u32>(ebp - 0x24) = 0xD57228u;  // "asin"
    goto atC0F201;
atC0F267:
    memory<u32>(ebp - 0x24) = 0xD57230u;  // "acos"
    goto atC0F201;
atC0F270:
    memory<u32>(ebp - 0x24) = 0xD571C4u;  // "pow"
atC0F277:
    fpu.push(memory<double>(edi));
    memory<double>(esi) = fpu.pop();
    goto atC0F201;
atC0F27D:
    memory<u32>(ebp - 0x24) = 0xD571C4u;  // "pow"
    goto atC0F201;
atC0F289:
    memory<u32>(ebp - 0x28) = 2;
    goto atC0F18C;
atC0F295:
    fpu.push(1.0);
    goto atC0F357;
atC0F29C:
    memory<u32>(ebp - 0x28) = 3;
    memory<u32>(ebp - 0x24) = 0xD6A968u;  // "exp10"
    goto atC0F193;
atC0F2AF:
    ecx += 0xFFFFFC18u;
    if (ecx > 0xCu) goto atC0F359;
    switch (ecx) {
    case 0: goto atC0F2C5;
    case 1: goto atC0F2CE;
    case 2: goto atC0F2D7;
    case 3: goto atC0F2E0;
    case 4: goto atC0F2E9;
    case 5: goto atC0F2F2;
    case 6: goto atC0F27D;
    case 7: goto atC0F2FE;
    case 8: goto atC0F267;
    case 9: goto atC0F25E;
    case 10: goto atC0F30A;
    case 11: goto atC0F313;
    case 12: goto atC0F31C;
    default: x32::trap(c, 0xC0F2BEu); return;
    }
atC0F2C5:
    memory<u32>(ebp - 0x24) = 0xD571D0u;  // "log"
    goto atC0F277;
atC0F2CE:
    memory<u32>(ebp - 0x24) = 0xD571D4u;  // "log10"
    goto atC0F277;
atC0F2D7:
    memory<u32>(ebp - 0x24) = 0xD571FCu;  // "exp"
    goto atC0F277;
atC0F2E0:
    memory<u32>(ebp - 0x24) = 0xD57218u;  // "atan"
    goto atC0F277;
atC0F2E9:
    memory<u32>(ebp - 0x24) = 0xD57210u;  // "ceil"
    goto atC0F277;
atC0F2F2:
    memory<u32>(ebp - 0x24) = 0xD571F4u;  // "floor"
    goto atC0F277;
atC0F2FE:
    memory<u32>(ebp - 0x24) = 0xD571C8u;  // "modf"
    goto atC0F277;
atC0F30A:
    memory<u32>(ebp - 0x24) = 0xD571B4u;  // "sin"
    goto atC0F323;
atC0F313:
    memory<u32>(ebp - 0x24) = 0xD57204u;  // "cos"
    goto atC0F323;
atC0F31C:
    memory<u32>(ebp - 0x24) = 0xD571A0u;  // "tan"
atC0F323:
    fpu.push(memory<double>(edi));
    fpu[0] = fpu.mul(fpu[0], memory<double>(ebp - 8));
    memory<double>(esi) = fpu[0];
    fpu.push(memory<double>(edi));
    memory<double>(ebp - 0x20) = fpu.pop();
    fpu.push(memory<double>(ebx));
    memory<double>(ebp - 0x18) = fpu.pop();
atC0F334:
    ecx = ebp - 0x28;
    memory<double>(ebp - 0x10) = fpu.pop();
    push(c, ecx);
    memory<u32>(ebp - 0x28) = 1;
    enter(c, esp, eax, 0xC0F344u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    if (!zero) goto atC0F354;
    enter(c, esp, 0xBFFB8Bu, 0xC0F34Eu);  // LIBCRT_unmatched_00bffb8b
    memory<u32>(eax) = 0x21u;
atC0F354:
    fpu.push(memory<double>(ebp - 0x10));
atC0F357:
    memory<double>(esi) = fpu.pop();
atC0F359:
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// C10440 _woutput_p_l
void enter_C10440(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, negative = false, less = false;
    push(c, ebp);
    ebp = esp - 0x488;
    esp -= 0xAD4u;
    eax = memory<u32>(0xE15590u);
    eax ^= ebp;
    memory<u32>(ebp + 0x484) = eax;
    eax = memory<u32>(ebp + 0x49C);
    push(c, ebx);
    push(c, esi);
    esi = memory<u32>(ebp + 0x494);
    push(c, edi);
    edi = memory<u32>(ebp + 0x490);
    push(c, memory<u32>(ebp + 0x498));
    ebx = 0;
    ecx = ebp + 0x58;
    memory<u32>(ebp + 0x28) = edi;
    memory<u32>(ebp + 0x7C) = eax;
    memory<u32>(ebp + 0x1C) = ebx;
    memory<u32>(ebp + 0x80) = ebx;
    memory<u32>(ebp + 0x3C) = ebx;
    memory<u32>(ebp + 0x20) = ebx;
    memory<u32>(ebp + 0x34) = ebx;
    enter(c, esp, 0xBF7E24u, 0xC10498u);
    memory<u32>(ebp + 0x74) |= 0xFFFFFFFFu;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp + 0x38) = ebx;
    if (!zero) goto atC104CF;
atC104A3:
    enter(c, esp, 0xBFFB8Bu, 0xC104A8u);  // LIBCRT_unmatched_00bffb8b
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    memory<u32>(eax) = 0x16u;
    enter(c, esp, 0xBF66EFu, 0xC104B8u);
    esp += 0x14u;
    { const u8 left = memory<u8>(ebp + 0x64), right = u8(ebx), result = u8(left - right); zero = result == 0; }
atC104BE:
    if (zero) goto atC104C7;
    eax = memory<u32>(ebp + 0x60);
    memory<u32>(eax + 0x70) &= 0xFFFFFFFDu;
atC104C7:
    eax |= 0xFFFFFFFFu;
    goto atC11366;
atC104CF:
    if (esi == ebx) goto atC104A3;
    memory<u32>(ebp + 0x4C) = ebx;
    memory<u32>(ebp - 4) = esi;
    memory<u32>(ebp + 0x6C) = ebx;
atC104DC:
    if (memory<u32>(ebp + 0x6C) != 1) goto atC104EB;
    if (memory<u32>(ebp + 0x74) == ebx) goto atC11356;
atC104EB:
    edx = memory<u16>(esi);
    memory<u32>(ebp + 0x40) |= 0xFFFFFFFFu;
    memory<u32>(ebp + 0x68) |= 0xFFFFFFFFu;
    memory<u32>(ebp + 0x74) |= 0xFFFFFFFFu;
    { const u16 left = u16(edx), right = u16(ebx), result = u16(left - right); zero = result == 0; }
    memory<u32>(ebp + 0x50) = ebx;
    memory<u32>(ebp + 0x30) = ebx;
    memory<u32>(ebp + 0x18) = ebx;
    memory<u32>(ebp + 0x44) = ebx;
    memory<u32>(ebp + 0x78) = ebx;
    memory<u32>(ebp + 0x48) = esi;
    memory<u32>(ebp + 0x54) = edx;
    if (zero) goto atC1131D;
    goto atC1051D;
atC1051A:
    edx = memory<u32>(ebp + 0x54);
atC1051D:
    push(c, 2);
    edi = pop(c);
    esi += edi;
    { const u32 left = memory<u32>(ebp + 0x4C), right = 0, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp + 0x48) = esi;
    if (less) goto atC112B6;
    eax = edx - 0x20;
    if (u16(eax) > 0x58u) goto atC10547;
    eax = u16(edx);
    eax = memory<u8>(eax + 0xD6A708);
    eax &= 0xFu;
    goto atC10549;
atC10547:
    eax = 0;
atC10549:
    ecx = memory<u32>(ebp + 0x30);
    eax = eax * 9;
    ebx = memory<u8>(eax + ecx + 0xD6A728);
    ebx = ebx >> 4;
    { const u32 left = ebx, right = 1, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp + 0x30) = ebx;
    if (!zero) goto atC1061A;
    if (memory<u16>(esi) == 0x25u) goto atC10610;
    if (memory<u32>(ebp + 0x74) != 0xFFFFFFFFu) goto atC105BE;
    push(c, 0xAu);
    eax = ebp + 0x38;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0xC28BB8u, 0xC10582u);
    esp += 0xCu;
    if (s32(eax) <= 0) goto atC105B7;
    eax = memory<u32>(ebp + 0x38);
    if (memory<u16>(eax) != 0x24u) goto atC105B7;
    if (memory<u32>(ebp + 0x6C) != 0) goto atC105AE;
    push(c, 0x640u);
    eax = ebp - 0x64C;
    push(c, 0);
    push(c, eax);
    enter(c, esp, 0xBF79F0u, 0xC105ABu);  // _memset
    esp += 0xCu;
atC105AE:
    memory<u32>(ebp + 0x74) = 1;
    goto atC105C4;
atC105B7:
    memory<u32>(ebp + 0x74) &= 0;
    edx = memory<u32>(ebp + 0x54);
atC105BE:
    if (memory<u32>(ebp + 0x74) != 1) goto atC10610;
atC105C4:
    push(c, 0xAu);
    eax = ebp + 0x38;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0xC28BB8u, 0xC105D0u);
    ecx = memory<u32>(ebp + 0x38);
    esp += 0xCu;
    --eax;
    { const u32 left = memory<u32>(ebp + 0x6C), right = 0, result = u32(left - right); zero = result == 0; }
    edx = ecx + 2;
    memory<u32>(ebp + 0x68) = eax;
    memory<u32>(ebp + 0x48) = edx;
    if (!zero) goto atC1060B;
    esi = 0;
    if (s32(eax) < s32(esi)) goto atC10C86;
    if (memory<u16>(ecx) != 0x24u) goto atC10C86;
    if (s32(eax) >= 100) goto atC10C86;
    if (s32(eax) <= s32(memory<u32>(ebp + 0x40))) goto atC1060B;
    memory<u32>(ebp + 0x40) = eax;
atC1060B:
    esi = edx;
    edx = memory<u32>(ebp + 0x54);
atC10610:
    ecx = memory<u32>(ebp + 0x68);
    switch (ebx) {
    case 0: goto atC1062E;
    case 1: goto atC10657;
    case 2: goto atC10677;
    case 3: goto atC106D4;
    case 4: goto atC10790;
    case 5: goto atC10799;
    case 6: goto atC1082C;
    case 7: goto atC1091E;
    default: x32::trap(c, 0xC10613u); return;
    }
atC1061A:
    if (ebx == 8) goto atC11330;
    if (ebx > 7) goto atC112A4;
    goto atC10610;
atC1062E:
    if (memory<u32>(ebp + 0x6C) != 0) goto atC1063E;
    if (memory<u32>(ebp + 0x74) == 1) goto atC112A4;
atC1063E:
    if (memory<u32>(ebp + 0x6C) != 1) goto atC108F7;
    if (memory<u32>(ebp + 0x74) != 0xFFFFFFFFu) goto atC108F7;
    goto atC112A4;
atC10657:
    eax = 0;
    memory<u32>(ebp + 0x78) |= 0xFFFFFFFFu;
    memory<u32>(ebp + 8) = eax;
    memory<u32>(ebp + 0x20) = eax;
    memory<u32>(ebp + 0x44) = eax;
    memory<u32>(ebp + 0x3C) = eax;
    memory<u32>(ebp + 0x80) = eax;
    memory<u32>(ebp + 0x34) = eax;
    goto atC112A4;
atC10677:
    eax = u16(edx);
    eax -= 0x20u;
    if (eax == 0) goto atC106C9;
    eax -= 3;
    if (eax == 0) goto atC106BA;
    eax -= 8;
    if (eax == 0) goto atC106AE;
    eax -= edi;
    if (eax == 0) goto atC106A2;
    eax -= 3;
    if (eax != 0) goto atC112A4;
    memory<u32>(ebp + 0x80) |= 8;
    goto atC112A4;
atC106A2:
    memory<u32>(ebp + 0x80) |= 4;
    goto atC112A4;
atC106AE:
    memory<u32>(ebp + 0x80) |= 1;
    goto atC112A4;
atC106BA:
    memory<u32>(ebp + 0x80) |= 0x80u;
    goto atC112A4;
atC106C9:
    memory<u32>(ebp + 0x80) |= edi;
    goto atC112A4;
atC106D4:
    if (u16(edx) != 0x2Au) goto atC1077B;
    if (memory<u32>(ebp + 0x74) != 0) goto atC106F0;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u32>(eax - 4);
    goto atC10761;
atC106F0:
    push(c, 0xAu);
    eax = ebp + 0x38;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0xC28BB8u, 0xC106FCu);
    ecx = memory<u32>(ebp + 0x38);
    esp += 0xCu;
    esi = 0;
    --eax;
    { const u32 left = memory<u32>(ebp + 0x6C), right = esi, result = u32(left - right); zero = result == 0; }
    edx = ecx + 2;
    memory<u32>(ebp + 0x48) = edx;
    if (!zero) goto atC10755;
atC10710:
    if (s32(eax) < s32(esi)) goto atC10C86;
    if (memory<u16>(ecx) != 0x24u) goto atC10C86;
    if (s32(memory<u32>(ebp + 0x68)) >= 100) goto atC10C86;
    if (s32(eax) <= s32(memory<u32>(ebp + 0x40))) goto atC10734;
    memory<u32>(ebp + 0x40) = eax;
atC10734:
    eax = eax << 4;
    ecx = ebp + eax - 0x64C;
    if (memory<u32>(ecx) == esi) goto atC107F5;
    push(c, memory<u32>(ebp + 0x80));
    push(c, 0x2Au);
    push(c, 1);
    goto atC10C75;
atC10755:
    eax = eax << 4;
    eax = memory<u32>(ebp + eax - 0x648);
    eax = memory<u32>(eax);
atC10761:
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(ebp + 0x44) = eax;
    if (!less) goto atC112A4;
    memory<u32>(ebp + 0x80) |= 4;
    memory<u32>(ebp + 0x44) = 0 - memory<u32>(ebp + 0x44);
    goto atC112A4;
atC1077B:
    eax = memory<u32>(ebp + 0x44);
    eax = eax * 0xAu;
    ecx = u16(edx);
    eax = eax + ecx - 0x30;
    memory<u32>(ebp + 0x44) = eax;
    goto atC112A4;
atC10790:
    memory<u32>(ebp + 0x78) &= 0;
    goto atC112A4;
atC10799:
    if (u16(edx) != 0x2Au) goto atC10817;
    if (memory<u32>(ebp + 0x74) != 0) goto atC107B1;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u32>(eax - 4);
    goto atC107E1;
atC107B1:
    push(c, 0xAu);
    eax = ebp + 0x38;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0xC28BB8u, 0xC107BDu);
    ecx = memory<u32>(ebp + 0x38);
    esp += 0xCu;
    esi = 0;
    --eax;
    { const u32 left = memory<u32>(ebp + 0x6C), right = esi, result = u32(left - right); zero = result == 0; }
    edx = ecx + 2;
    memory<u32>(ebp + 0x48) = edx;
    if (zero) goto atC10710;
    eax = eax << 4;
    eax = memory<u32>(ebp + eax - 0x648);
    eax = memory<u32>(eax);
atC107E1:
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(ebp + 0x78) = eax;
    if (!less) goto atC112A4;
    memory<u32>(ebp + 0x78) |= 0xFFFFFFFFu;
    goto atC112A4;
atC107F5:
    memory<u32>(ecx) = 1;
    memory<u16>(ebp + eax - 0x644) = u16(0x2Au);
atC10805:
    ecx = memory<u32>(ebp + 0x80);
    memory<u32>(ebp + eax - 0x640) = ecx;
    goto atC112A4;
atC10817:
    eax = memory<u32>(ebp + 0x78);
    eax = eax * 0xAu;
    ecx = u16(edx);
    eax = eax + ecx - 0x30;
    memory<u32>(ebp + 0x78) = eax;
    goto atC112A4;
atC1082C:
    eax = u16(edx);
    if (eax == 0x49u) goto atC10888;
    if (eax == 0x68u) goto atC1087C;
    if (eax == 0x6Cu) goto atC10856;
    if (eax != 0x77u) goto atC112A4;
    memory<u32>(ebp + 0x80) |= 0x800u;
    goto atC112A4;
atC10856:
    if (memory<u16>(esi) != 0x6Cu) goto atC10870;
    esi += edi;
    memory<u32>(ebp + 0x80) |= 0x1000u;
    memory<u32>(ebp + 0x48) = esi;
    goto atC112A4;
atC10870:
    memory<u32>(ebp + 0x80) |= 0x10u;
    goto atC112A4;
atC1087C:
    memory<u32>(ebp + 0x80) |= 0x20u;
    goto atC112A4;
atC10888:
    eax = memory<u16>(esi);
    if (u16(eax) != 0x36u) goto atC108AD;
    if (memory<u16>(esi + 2) != 0x34u) goto atC108AD;
    esi += 4;
    memory<u32>(ebp + 0x80) |= 0x8000u;
    memory<u32>(ebp + 0x48) = esi;
    goto atC112A4;
atC108AD:
    if (u16(eax) != 0x33u) goto atC108CF;
    if (memory<u16>(esi + 2) != 0x32u) goto atC108CF;
    esi += 4;
    memory<u32>(ebp + 0x80) &= 0xFFFF7FFFu;
    memory<u32>(ebp + 0x48) = esi;
    goto atC112A4;
atC108CF:
    if (u16(eax) == 0x64u) goto atC1090F;
    if (u16(eax) == 0x69u) goto atC1090F;
    if (u16(eax) == 0x6Fu) goto atC1090F;
    if (u16(eax) == 0x75u) goto atC1090F;
    if (u16(eax) == 0x78u) goto atC1090F;
    if (u16(eax) == 0x58u) goto atC1090F;
    memory<u32>(ebp + 0x30) &= 0;
atC108F7:
    eax = memory<u32>(ebp + 0x28);
    push(c, edx);
    esi = ebp + 0x4C;
    memory<u32>(ebp + 0x34) = 1;
    enter(c, esp, 0xC103A7u, 0xC1090Au);
    goto atC112A3;
atC1090F:
    memory<u32>(ebp + 0x80) |= 0x10000u;
    goto atC112A4;
atC1091E:
    eax = u16(edx);
    { const u32 left = eax, right = 0x64u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC10B52;
    if (zero) goto atC10C31;
    { const u32 left = eax, right = 0x53u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC109FC;
    if (zero) goto atC109C3;
    eax -= 0x41u;
    if (eax == 0) goto atC10954;
    eax -= edi;
    if (eax == 0) goto atC109AF;
    eax -= edi;
    if (eax == 0) goto atC10954;
    eax -= edi;
    if (eax != 0) goto atC11169;
atC10954:
    edx += 0x20u;
    memory<u32>(ebp + 8) = 1;
    memory<u32>(ebp + 0x54) = edx;
atC10961:
    memory<u32>(ebp + 0x80) |= 0x40u;
    if (memory<u32>(ebp + 0x74) != 1) goto atC10CA7;
    if (memory<u32>(ebp + 0x6C) != 0) goto atC10CA7;
    if (ecx > 0x63u) goto atC11330;
    eax = memory<u32>(ebp + 0x68);
    eax = eax << 4;
    ecx = ebp + eax - 0x64C;
    esi = 0;
    if (memory<u32>(ecx) != esi) goto atC10C6C;
    memory<u32>(ecx) = 7;
    memory<u16>(ebp + eax - 0x644) = u16(u16(edx));
    goto atC10805;
atC109AF:
    if ((memory<u16>(ebp + 0x80) & 0x830u) != 0) goto atC10A1E;
    memory<u32>(ebp + 0x80) |= 0x20u;
    goto atC10A1E;
atC109C3:
    if ((memory<u16>(ebp + 0x80) & 0x830u) != 0) goto atC109D5;
    memory<u32>(ebp + 0x80) |= 0x20u;
atC109D5:
    ebx = memory<u32>(ebp + 0x78);
    if (ebx != 0xFFFFFFFFu) goto atC109E2;
    ebx = 0x7FFFFFFFu;
atC109E2:
    esi = 0;
    if (memory<u32>(ebp + 0x74) != esi) goto atC110BD;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u32>(eax - 4);
    goto atC110DB;
atC109FC:
    eax -= 0x58u;
    if (eax == 0) goto atC10DD8;
    eax -= edi;
    if (eax == 0) goto atC10AD9;
    eax -= 7;
    if (eax == 0) goto atC10961;
    eax -= edi;
    if (eax != 0) goto atC11169;
atC10A1E:
    { const u32 left = memory<u32>(ebp + 0x74), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp + 0x34) = 1;
    if (!zero) goto atC10A38;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u16>(eax - 4);
    goto atC10A7D;
atC10A38:
    if (ecx > 0x63u) goto atC11330;
    if (memory<u32>(ebp + 0x6C) != 0) goto atC10A70;
    eax = memory<u32>(ebp + 0x68);
    eax = eax << 4;
    ecx = ebp + eax - 0x64C;
    esi = 0;
    if (memory<u32>(ecx) != esi) goto atC10A65;
    memory<u32>(ecx) = 1;
    goto atC11125;
atC10A65:
    push(c, memory<u32>(ebp + 0x80));
    goto atC10F6F;
atC10A70:
    ecx = ecx << 4;
    eax = memory<u32>(ebp + ecx - 0x648);
    eax = memory<u16>(eax);
atC10A7D:
    { const u8 result = u8(memory<u8>(ebp + 0x80) & 0x20u); zero = result == 0; }
    memory<u32>(ebp + 0x14) = eax;
    if (zero) goto atC10ABD;
    memory<u8>(ebp + 0x24) = u8(u8(eax));
    eax = ebp + 0x58;
    push(c, eax);
    eax = memory<u32>(ebp + 0x58);
    memory<u8>(ebp + 0x25) = u8(0);
    push(c, memory<u32>(eax + 0xAC));
    eax = ebp + 0x24;
    push(c, eax);
    eax = ebp + 0x84;
    push(c, eax);
    enter(c, esp, 0xC27B89u, 0xC10AADu);
    esp += 0x10u;
    if (s32(eax) >= 0) goto atC10AC4;
    memory<u32>(ebp + 0x20) = 1;
    goto atC10AC4;
atC10ABD:
    memory<u16>(ebp + 0x84) = u16(u16(eax));
atC10AC4:
    eax = ebp + 0x84;
    memory<u32>(ebp + 0x70) = eax;
    memory<u32>(ebp + 0x50) = 1;
    goto atC11169;
atC10AD9:
    if (memory<u32>(ebp + 0x74) != 0) goto atC10AEB;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u32>(eax - 4);
    goto atC10B0A;
atC10AEB:
    if (ecx > 0x63u) goto atC11330;
    if (memory<u32>(ebp + 0x6C) == 0) goto atC10BD1;
    ecx = ecx << 4;
    eax = memory<u32>(ebp + ecx - 0x648);
    eax = memory<u32>(eax);
atC10B0A:
    if (eax == 0) goto atC10B3E;
    ecx = memory<u32>(eax + 4);
    if (ecx == 0) goto atC10B3E;
    { const u16 result = u16(memory<u16>(ebp + 0x80) & 0x800u); zero = result == 0; }
    eax = u32(s32(s16(memory<u16>(eax))));
    memory<u32>(ebp + 0x70) = ecx;
    if (zero) goto atC10B35;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    memory<u32>(ebp + 0x34) = 1;
    goto atC11164;
atC10B35:
    memory<u32>(ebp + 0x34) &= 0;
    goto atC11166;
atC10B3E:
    eax = memory<u32>(0xE15CA0u);
    memory<u32>(ebp + 0x70) = eax;
    push(c, eax);
atC10B47:
    enter(c, esp, 0xC03DE0u, 0xC10B4Cu);
    ecx = pop(c);
    goto atC11166;
atC10B52:
    { const u32 left = eax, right = 0x70u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC10DE1;
    if (zero) goto atC10DD1;
    if (s32(eax) < 101) goto atC11169;
    if (s32(eax) <= 103) goto atC10961;
    if (eax == 0x69u) goto atC10C31;
    if (eax == 0x6Eu) goto atC10BB0;
    if (eax != 0x6Fu) goto atC11169;
    ebx = memory<u32>(ebp + 0x80);
    { const u8 result = u8(u8(ebx)); negative = s8(result) < 0; }
    memory<u32>(ebp + 0x54) = 8;
    if (!negative) goto atC10C45;
    ebx |= 0x200u;
    memory<u32>(ebp + 0x80) = ebx;
    goto atC10C45;
atC10BB0:
    if (memory<u32>(ebp + 0x74) != 0) goto atC10BC2;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    esi = memory<u32>(eax - 4);
    goto atC10C01;
atC10BC2:
    if (ecx > 0x63u) goto atC11330;
    if (memory<u32>(ebp + 0x6C) != 0) goto atC10BF5;
atC10BD1:
    eax = memory<u32>(ebp + 0x68);
    eax = eax << 4;
    esi = 0;
    ecx = ebp + eax - 0x64C;
    if (memory<u32>(ecx) == esi) goto atC11123;
    push(c, memory<u32>(ebp + 0x80));
    push(c, edx);
    push(c, edi);
    goto atC10F72;
atC10BF5:
    ecx = ecx << 4;
    eax = memory<u32>(ebp + ecx - 0x648);
    esi = memory<u32>(eax);
atC10C01:
    enter(c, esp, 0xC278BDu, 0xC10C06u);
    if (eax == 0) goto atC11330;
    if ((memory<u8>(ebp + 0x80) & 0x20u) == 0) goto atC10C20;
    setWord(eax, memory<u16>(ebp + 0x4C));
    memory<u16>(esi) = u16(u16(eax));
    goto atC10C25;
atC10C20:
    eax = memory<u32>(ebp + 0x4C);
    memory<u32>(esi) = eax;
atC10C25:
    memory<u32>(ebp + 0x20) = 1;
    goto atC11169;
atC10C31:
    memory<u32>(ebp + 0x80) |= 0x40u;
atC10C38:
    memory<u32>(ebp + 0x54) = 0xAu;
atC10C3F:
    ebx = memory<u32>(ebp + 0x80);
atC10C45:
    if (s16(u16(ebx)) >= 0) goto atC10E64;
    if (memory<u32>(ebp + 0x74) != 0) goto atC10E2E;
atC10C58:
    ecx = memory<u32>(ebp + 0x7C);
    ecx += 8;
    memory<u32>(ebp + 0x7C) = ecx;
    eax = memory<u32>(ecx - 8);
    edx = memory<u32>(ecx - 4);
    goto atC10FC6;
atC10C6C:
    push(c, memory<u32>(ebp + 0x80));
    push(c, edx);
    push(c, 7);
atC10C75:
    push(c, ecx);
    enter(c, esp, 0xC10253u, 0xC10C7Bu);
    esp += 0x10u;
    if (eax != 0) goto atC112A4;
atC10C86:
    enter(c, esp, 0xBFFB8Bu, 0xC10C8Bu);  // LIBCRT_unmatched_00bffb8b
    push(c, esi);
    push(c, esi);
    push(c, esi);
    push(c, esi);
    push(c, esi);
atC10C90:
    memory<u32>(eax) = 0x16u;
atC10C96:
    enter(c, esp, 0xBF66EFu, 0xC10C9Bu);
    esp += 0x14u;
    { const u8 left = memory<u8>(ebp + 0x64), right = 0, result = u8(left - right); zero = result == 0; }
    goto atC104BE;
atC10CA7:
    { const u32 left = memory<u32>(ebp + 0x78), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    edi = ebp + 0x84;
    eax = 0x200u;
    memory<u32>(ebp + 0x70) = edi;
    memory<u32>(ebp + 0x50) = eax;
    if (!less) goto atC10CC7;
    memory<u32>(ebp + 0x78) = 6;
    goto atC10D11;
atC10CC7:
    if (!zero) goto atC10CD8;
    if (u16(edx) != 0x67u) goto atC10D11;
    memory<u32>(ebp + 0x78) = 1;
    goto atC10D11;
atC10CD8:
    if (s32(memory<u32>(ebp + 0x78)) <= s32(eax)) goto atC10CE0;
    memory<u32>(ebp + 0x78) = eax;
atC10CE0:
    ebx = 0xA3u;
    if (s32(memory<u32>(ebp + 0x78)) <= s32(ebx)) goto atC10D11;
    esi = memory<u32>(ebp + 0x78);
    esi += 0x15Du;
    push(c, esi);
    enter(c, esp, 0xC0481Au, 0xC10CF9u);
    { const u32 result = u32(eax); zero = result == 0; }
    edx = memory<u32>(ebp + 0x54);
    ecx = pop(c);
    memory<u32>(ebp + 0x18) = eax;
    if (zero) goto atC10D0E;
    memory<u32>(ebp + 0x70) = eax;
    memory<u32>(ebp + 0x50) = esi;
    edi = eax;
    goto atC10D11;
atC10D0E:
    memory<u32>(ebp + 0x78) = ebx;
atC10D11:
    ebx = 0;
    if (memory<u32>(ebp + 0x74) != ebx) goto atC10D23;
    eax = memory<u32>(ebp + 0x7C);
    eax += 8;
    memory<u32>(ebp + 0x7C) = eax;
    goto atC10D3D;
atC10D23:
    if (memory<u32>(ebp + 0x68) > 0x63u) goto atC11347;
    eax = memory<u32>(ebp + 0x68);
    eax = eax << 4;
    eax = memory<u32>(ebp + eax - 0x648);
    eax += 8;
atC10D3D:
    ecx = memory<u32>(eax - 8);
    memory<u32>(ebp) = ecx;
    eax = memory<u32>(eax - 4);
    memory<u32>(ebp + 4) = eax;
    eax = ebp + 0x58;
    push(c, eax);
    push(c, memory<u32>(ebp + 8));
    eax = u32(s32(s8(u8(edx))));
    push(c, memory<u32>(ebp + 0x78));
    push(c, eax);
    push(c, memory<u32>(ebp + 0x50));
    eax = ebp;
    push(c, edi);
    push(c, eax);
    push(c, memory<u32>(0xE15BE0u));
    enter(c, esp, 0xC04FDEu, 0xC10D6Au);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    enter(c, esp, eax, 0xC10D6Du);
    esi = memory<u32>(ebp + 0x80);
    esp += 0x1Cu;
    esi &= 0x80u;
    if (esi == 0) goto atC10D98;
    if (memory<u32>(ebp + 0x78) != ebx) goto atC10D98;
    eax = ebp + 0x58;
    push(c, eax);
    push(c, edi);
    push(c, memory<u32>(0xE15BECu));
    enter(c, esp, 0xC04FDEu, 0xC10D93u);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    enter(c, esp, eax, 0xC10D96u);
    ecx = pop(c);
    ecx = pop(c);
atC10D98:
    if (memory<u16>(ebp + 0x54) != 0x67u) goto atC10DB8;
    if (esi != ebx) goto atC10DB8;
    eax = ebp + 0x58;
    push(c, eax);
    push(c, edi);
    push(c, memory<u32>(0xE15BE8u));
    enter(c, esp, 0xC04FDEu, 0xC10DB3u);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    enter(c, esp, eax, 0xC10DB6u);
    ecx = pop(c);
    ecx = pop(c);
atC10DB8:
    if (memory<u8>(edi) != 0x2Du) goto atC10DCB;
    memory<u32>(ebp + 0x80) |= 0x100u;
    ++edi;
    memory<u32>(ebp + 0x70) = edi;
atC10DCB:
    push(c, edi);
    goto atC10B47;
atC10DD1:
    memory<u32>(ebp + 0x78) = 8;
atC10DD8:
    memory<u32>(ebp + 0x1C) = 7;
    goto atC10E02;
atC10DE1:
    eax -= 0x73u;
    if (eax == 0) goto atC109D5;
    eax -= edi;
    if (eax == 0) goto atC10C38;
    eax -= 3;
    if (eax != 0) goto atC11169;
    memory<u32>(ebp + 0x1C) = 0x27u;
atC10E02:
    { const u8 result = u8(memory<u8>(ebp + 0x80) & 0x80u); zero = result == 0; }
    memory<u32>(ebp + 0x54) = 0x10u;
    if (zero) goto atC10C3F;
    eax = memory<u32>(ebp + 0x1C);
    eax += 0x51u;
    memory<u16>(ebp + 0x2C) = u16(0x30u);
    memory<u16>(ebp + 0x2E) = u16(u16(eax));
    memory<u32>(ebp + 0x3C) = edi;
    goto atC10C3F;
atC10E2E:
    if (ecx > 0x63u) goto atC11330;
    eax = memory<u32>(ebp + 0x68);
    eax = eax << 4;
    if (memory<u32>(ebp + 0x6C) != 0) goto atC10EAB;
    ecx = ebp + eax - 0x64C;
    esi = 0;
    if (memory<u32>(ecx) != esi) goto atC10E5B;
    memory<u32>(ecx) = 3;
    goto atC1100D;
atC10E5B:
    push(c, ebx);
    push(c, edx);
    push(c, 3);
    goto atC10F72;
atC10E64:
    if ((u16(ebx) & 0x1000u) == 0) goto atC10EBC;
    if (memory<u32>(ebp + 0x74) == 0) goto atC10C58;
    if (ecx > 0x63u) goto atC11330;
    eax = memory<u32>(ebp + 0x68);
    eax = eax << 4;
    if (memory<u32>(ebp + 0x6C) != 0) goto atC10EAB;
    ecx = ebp + eax - 0x64C;
    esi = 0;
    if (memory<u32>(ecx) != esi) goto atC10EA2;
    memory<u32>(ecx) = 4;
    goto atC1100D;
atC10EA2:
    push(c, ebx);
    push(c, edx);
    push(c, 4);
    goto atC10F72;
atC10EAB:
    ecx = memory<u32>(ebp + eax - 0x648);
    eax = memory<u32>(ecx);
    edx = memory<u32>(ecx + 4);
    goto atC10FC6;
atC10EBC:
    if ((u8(ebx) & 0x20u) == 0) goto atC10F31;
    if ((u8(ebx) & 0x40u) == 0) goto atC10EFD;
    if (memory<u32>(ebp + 0x74) != 0) goto atC10EDC;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = u32(s32(s16(memory<u16>(eax - 4))));
    goto atC10F94;
atC10EDC:
    if (ecx > 0x63u) goto atC11330;
    if (memory<u32>(ebp + 0x6C) == 0) goto atC10F57;
    ecx = ecx << 4;
    eax = memory<u32>(ebp + ecx - 0x648);
    eax = u32(s32(s16(memory<u16>(eax))));
    goto atC10F94;
atC10EFD:
    if (memory<u32>(ebp + 0x74) != 0) goto atC10F13;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u16>(eax - 4);
    goto atC10F94;
atC10F13:
    if (ecx > 0x63u) goto atC11330;
    if (memory<u32>(ebp + 0x6C) == 0) goto atC10F57;
    ecx = ecx << 4;
    eax = memory<u32>(ebp + ecx - 0x648);
    eax = memory<u16>(eax);
    goto atC10F94;
atC10F31:
    if ((u8(ebx) & 0x40u) == 0) goto atC10F97;
    if (memory<u32>(ebp + 0x74) != 0) goto atC10F48;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u32>(eax - 4);
    goto atC10F94;
atC10F48:
    if (ecx > 0x63u) goto atC11330;
    if (memory<u32>(ebp + 0x6C) != 0) goto atC10F88;
atC10F57:
    eax = memory<u32>(ebp + 0x68);
    eax = eax << 4;
    esi = 0;
    ecx = ebp + eax - 0x64C;
    if (memory<u32>(ecx) == esi) goto atC11007;
    push(c, ebx);
atC10F6F:
    push(c, edx);
    push(c, 1);
atC10F72:
    push(c, ecx);
    enter(c, esp, 0xC10253u, 0xC10F78u);
    esp += 0x10u;
    if (eax == 0) goto atC10C86;
    goto atC11169;
atC10F88:
    ecx = ecx << 4;
    eax = memory<u32>(ebp + ecx - 0x648);
    eax = memory<u32>(eax);
atC10F94:
    edx = u32(s32(eax) >> 31);
    goto atC10FC6;
atC10F97:
    if (memory<u32>(ebp + 0x74) != 0) goto atC10FA9;
    memory<u32>(ebp + 0x7C) += 4;
    eax = memory<u32>(ebp + 0x7C);
    eax = memory<u32>(eax - 4);
    goto atC10FC4;
atC10FA9:
    if (ecx > 0x63u) goto atC11330;
    if (memory<u32>(ebp + 0x6C) == 0) goto atC10F57;
    ecx = ecx << 4;
    eax = memory<u32>(ebp + ecx - 0x648);
    eax = memory<u32>(eax);
atC10FC4:
    edx = 0;
atC10FC6:
    if ((u8(ebx) & 0x40u) == 0) goto atC10FE8;
    { const u32 result = u32(edx); zero = result == 0; less = s32(result) < 0; }
    if (!less && !zero) goto atC10FE8;
    if (less) goto atC10FD5;
    { const u32 result = u32(eax); carry = false; }
    if (!carry) goto atC10FE8;
atC10FD5:
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    edx = edx + 0 + u32(carry);
    edx = 0 - edx;
    ebx |= 0x100u;
    memory<u32>(ebp + 0x80) = ebx;
atC10FE8:
    { const u16 result = u16(u16(ebx) & 0x9000u); zero = result == 0; }
    memory<u32>(ebp + 0x10) = edx;
    edi = eax;
    if (!zero) goto atC10FF8;
    memory<u32>(ebp + 0x10) &= 0;
atC10FF8:
    if (s32(memory<u32>(ebp + 0x78)) >= 0) goto atC11021;
    memory<u32>(ebp + 0x78) = 1;
    goto atC11037;
atC11007:
    memory<u32>(ecx) = 1;
atC1100D:
    memory<u16>(ebp + eax - 0x644) = u16(u16(edx));
    memory<u32>(ebp + eax - 0x640) = ebx;
    goto atC11169;
atC11021:
    ebx &= 0xFFFFFFF7u;
    eax = 0x200u;
    { const u32 left = memory<u32>(ebp + 0x78), right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp + 0x80) = ebx;
    if (less || zero) goto atC11037;
    memory<u32>(ebp + 0x78) = eax;
atC11037:
    eax = edi;
    eax |= memory<u32>(ebp + 0x10);
    if (eax != 0) goto atC11041;
    memory<u32>(ebp + 0x3C) &= eax;
atC11041:
    esi = ebp + 0x283;
atC11047:
    eax = memory<u32>(ebp + 0x78);
    --memory<u32>(ebp + 0x78);
    if (s32(eax) > 0) goto atC11058;
    eax = edi;
    eax |= memory<u32>(ebp + 0x10);
    if (eax == 0) goto atC11085;
atC11058:
    eax = memory<u32>(ebp + 0x54);
    edx = u32(s32(eax) >> 31);
    push(c, edx);
    push(c, eax);
    push(c, memory<u32>(ebp + 0x10));
    push(c, edi);
    enter(c, esp, 0xC0F730u, 0xC11067u);
    ecx += 0x30u;
    { const u32 left = ecx, right = 0x39u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp - 8) = ebx;
    edi = eax;
    memory<u32>(ebp + 0x10) = edx;
    if (less || zero) goto atC1107A;
    ecx += memory<u32>(ebp + 0x1C);
atC1107A:
    ebx = memory<u32>(ebp + 0x80);
    memory<u8>(esi) = u8(u8(ecx));
    --esi;
    goto atC11047;
atC11085:
    eax = ebp + 0x283;
    eax -= esi;
    ++esi;
    { const u16 result = u16(u16(ebx) & 0x200u); zero = result == 0; }
    memory<u32>(ebp + 0x50) = eax;
    memory<u32>(ebp + 0x70) = esi;
    if (zero) goto atC11169;
    if (eax == 0) goto atC110AE;
    ecx = esi;
    if (memory<u8>(ecx) == 0x30u) goto atC11169;
atC110AE:
    --memory<u32>(ebp + 0x70);
    ecx = memory<u32>(ebp + 0x70);
    memory<u8>(ecx) = u8(0x30u);
    ++eax;
    goto atC11166;
atC110BD:
    if (ecx > 0x63u) goto atC11330;
    if (memory<u32>(ebp + 0x6C) == esi) goto atC10BD1;
    ecx = ecx << 4;
    eax = memory<u32>(ebp + ecx - 0x648);
    eax = memory<u32>(eax);
atC110DB:
    { const u8 result = u8(memory<u8>(ebp + 0x80) & 0x20u); zero = result == 0; }
    memory<u32>(ebp + 0x70) = eax;
    if (zero) goto atC1113C;
    if (eax != esi) goto atC110F3;
    eax = memory<u32>(0xE15CA0u);
    memory<u32>(ebp + 0x70) = eax;
atC110F3:
    memory<u32>(ebp + 0x50) &= 0;
    { const u32 result = u32(ebx); zero = result == 0; less = s32(result) < 0; }
    esi = memory<u32>(ebp + 0x70);
    if (less || zero) goto atC11169;
atC110FE:
    setLow(eax, memory<u8>(esi));
    if (u8(eax) == 0) goto atC11169;
    ecx = ebp + 0x58;
    eax = u8(eax);
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0xBFD45Au, 0xC11111u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    ecx = pop(c);
    if (zero) goto atC11118;
    ++esi;
atC11118:
    ++esi;
    ++memory<u32>(ebp + 0x50);
    if (s32(memory<u32>(ebp + 0x50)) < s32(ebx)) goto atC110FE;
    goto atC11169;
atC11123:
    memory<u32>(ecx) = edi;
atC11125:
    ecx = memory<u32>(ebp + 0x80);
    memory<u16>(ebp + eax - 0x644) = u16(u16(edx));
    memory<u32>(ebp + eax - 0x640) = ecx;
    goto atC11169;
atC1113C:
    if (memory<u32>(ebp + 0x70) != esi) goto atC11149;
    eax = memory<u32>(0xE15CA4u);
    memory<u32>(ebp + 0x70) = eax;
atC11149:
    eax = memory<u32>(ebp + 0x70);
    memory<u32>(ebp + 0x34) = 1;
    goto atC1115D;
atC11155:
    --ebx;
    if (memory<u16>(eax) == u16(esi)) goto atC11161;
    eax += edi;
atC1115D:
    if (ebx != esi) goto atC11155;
atC11161:
    eax -= memory<u32>(ebp + 0x70);
atC11164:
    eax = u32(s32(eax) >> 1);
atC11166:
    memory<u32>(ebp + 0x50) = eax;
atC11169:
    if (memory<u32>(ebp + 0x74) != 1) goto atC11179;
    if (memory<u32>(ebp + 0x6C) == 0) goto atC112A4;
atC11179:
    if (memory<u32>(ebp + 0x20) != 0) goto atC11291;
    eax = memory<u32>(ebp + 0x80);
    if ((u8(eax) & 0x40u) == 0) goto atC111B8;
    if ((u16(eax) & 0x100u) == 0) goto atC1119B;
    memory<u16>(ebp + 0x2C) = u16(0x2Du);
    goto atC111B1;
atC1119B:
    if ((u8(eax) & 1) == 0) goto atC111A7;
    memory<u16>(ebp + 0x2C) = u16(0x2Bu);
    goto atC111B1;
atC111A7:
    if ((u8(eax) & 2) == 0) goto atC111B8;
    memory<u16>(ebp + 0x2C) = u16(0x20u);
atC111B1:
    memory<u32>(ebp + 0x3C) = 1;
atC111B8:
    ebx = memory<u32>(ebp + 0x44);
    esi = memory<u32>(ebp + 0x50);
    ebx -= esi;
    ebx -= memory<u32>(ebp + 0x3C);
    if ((memory<u8>(ebp + 0x80) & 0xCu) != 0) goto atC111DD;
    push(c, memory<u32>(ebp + 0x28));
    eax = ebp + 0x4C;
    push(c, ebx);
    push(c, 0x20u);
    enter(c, esp, 0xC103CCu, 0xC111DAu);
    esp += 0xCu;
atC111DD:
    push(c, memory<u32>(ebp + 0x3C));
    edi = memory<u32>(ebp + 0x28);
    eax = ebp + 0x4C;
    ecx = ebp + 0x2C;
    enter(c, esp, 0xC103F1u, 0xC111EEu);  // write_wstring_00c103f1
    { const u8 result = u8(memory<u8>(ebp + 0x80) & 8); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC11210;
    if ((memory<u8>(ebp + 0x80) & 4) != 0) goto atC11210;
    push(c, edi);
    push(c, ebx);
    push(c, 0x30u);
    eax = ebp + 0x4C;
    enter(c, esp, 0xC103CCu, 0xC1120Du);
    esp += 0xCu;
atC11210:
    if (memory<u32>(ebp + 0x34) != 0) goto atC11264;
    if (s32(esi) <= 0) goto atC11264;
    edi = memory<u32>(ebp + 0x70);
    memory<u32>(ebp + 0x54) = esi;
atC11220:
    --memory<u32>(ebp + 0x54);
    eax = ebp + 0x58;
    push(c, eax);
    eax = memory<u32>(ebp + 0x58);
    push(c, memory<u32>(eax + 0xAC));
    eax = ebp + 0x14;
    push(c, edi);
    push(c, eax);
    enter(c, esp, 0xC27B89u, 0xC1123Au);
    esp += 0x10u;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    memory<u32>(ebp - 8) = eax;
    if (less || zero) goto atC1125E;
    push(c, memory<u32>(ebp + 0x14));
    eax = memory<u32>(ebp + 0x28);
    esi = ebp + 0x4C;
    enter(c, esp, 0xC103A7u, 0xC11252u);
    edi += memory<u32>(ebp - 8);
    { const u32 left = memory<u32>(ebp + 0x54), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = pop(c);
    if (!less && !zero) goto atC11220;
    goto atC11271;
atC1125E:
    memory<u32>(ebp + 0x4C) |= 0xFFFFFFFFu;
    goto atC11271;
atC11264:
    ecx = memory<u32>(ebp + 0x70);
    push(c, esi);
    eax = ebp + 0x4C;
    enter(c, esp, 0xC103F1u, 0xC11270u);  // write_wstring_00c103f1
    ecx = pop(c);
atC11271:
    if (s32(memory<u32>(ebp + 0x4C)) < 0) goto atC11291;
    if ((memory<u8>(ebp + 0x80) & 4) == 0) goto atC11291;
    push(c, memory<u32>(ebp + 0x28));
    eax = ebp + 0x4C;
    push(c, ebx);
    push(c, 0x20u);
    enter(c, esp, 0xC103CCu, 0xC1128Eu);
    esp += 0xCu;
atC11291:
    if (memory<u32>(ebp + 0x18) == 0) goto atC112A4;
    push(c, memory<u32>(ebp + 0x18));
    enter(c, esp, 0xBF9DC8u, 0xC1129Fu);  // _free_00bf9dc8
    memory<u32>(ebp + 0x18) &= 0;
atC112A3:
    ecx = pop(c);
atC112A4:
    esi = memory<u32>(ebp + 0x48);
    eax = memory<u16>(esi);
    { const u16 result = u16(u16(eax)); zero = result == 0; }
    memory<u32>(ebp + 0x54) = eax;
    if (!zero) goto atC1051A;
atC112B6:
    if (memory<u32>(ebp + 0x30) == 0) goto atC112C2;
    if (memory<u32>(ebp + 0x30) != 7) goto atC11330;
atC112C2:
    if (memory<u32>(ebp + 0x74) != 1) goto atC1131D;
    if (memory<u32>(ebp + 0x6C) != 0) goto atC1131D;
    edi = 0;
    if (s32(memory<u32>(ebp + 0x40)) < s32(edi)) goto atC1131D;
    eax = memory<u32>(ebp + 0x7C);
    esi = ebp - 0x648;
atC112DE:
    ecx = memory<u32>(esi - 4);
    --ecx;
    if (ecx == 0) goto atC1130C;
    --ecx;
    if (ecx == 0) goto atC1130C;
    --ecx;
    if (ecx == 0) goto atC11305;
    --ecx;
    if (ecx == 0) goto atC11305;
    --ecx;
    if (ecx == 0) goto atC1130C;
    --ecx;
    --ecx;
    if (ecx != 0) goto atC11330;
    memory<u32>(esi) = eax;
    eax = ebp + 0x7C;
    push(c, eax);
    enter(c, esp, 0xC09CF7u, 0xC112FFu);  // get_int64_arg_00c09cf7
    eax = memory<u32>(ebp + 0x7C);
    ecx = pop(c);
    goto atC11314;
atC11305:
    memory<u32>(esi) = eax;
    eax += 8;
    goto atC11311;
atC1130C:
    memory<u32>(esi) = eax;
    eax += 4;
atC11311:
    memory<u32>(ebp + 0x7C) = eax;
atC11314:
    ++edi;
    esi += 0x10u;
    if (s32(edi) <= s32(memory<u32>(ebp + 0x40))) goto atC112DE;
atC1131D:
    ++memory<u32>(ebp + 0x6C);
    if (s32(memory<u32>(ebp + 0x6C)) >= 2) goto atC11356;
    esi = memory<u32>(ebp - 4);
    ebx = 0;
    goto atC104DC;
atC11330:
    enter(c, esp, 0xBFFB8Bu, 0xC11335u);  // LIBCRT_unmatched_00bffb8b
    memory<u32>(eax) = 0x16u;
    eax = 0;
    push(c, eax);
    push(c, eax);
    push(c, eax);
    push(c, eax);
    push(c, eax);
    goto atC10C96;
atC11347:
    enter(c, esp, 0xBFFB8Bu, 0xC1134Cu);  // LIBCRT_unmatched_00bffb8b
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    push(c, ebx);
    goto atC10C90;
atC11356:
    if (memory<u8>(ebp + 0x64) == 0) goto atC11363;
    eax = memory<u32>(ebp + 0x60);
    memory<u32>(eax + 0x70) &= 0xFFFFFFFDu;
atC11363:
    eax = memory<u32>(ebp + 0x4C);
atC11366:
    ecx = memory<u32>(ebp + 0x484);
    edi = pop(c);
    esi = pop(c);
    ecx ^= ebp;
    ebx = pop(c);
    enter(c, esp, 0xBFE120u, 0xC11376u);  // __security_check_cookie
    ebp += 0x488u;
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// C11964 ___heap_select
void enter_C11964(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    wordC = ecx;
    word10 = esi;
    eax = entry - 8;
    esi = 0;
    word14 = eax;
    word8 = esi;
    wordC = esi;
    enter(c, entry - 0x14, 0xBFBAB2u, 0xC1197Bu);  // __get_osplatform
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = word14;
    if (zero) goto atC1198D;
    word14 = esi;
    word18 = esi;
    word1C = esi;
    word20 = esi;
    word24 = esi;
    enter(c, entry - 0x24, 0xBF65BBu, 0xC1198Au);  // __invoke_watson
atC1198D:
    eax = entry - 0xC;
    word14 = eax;
    enter(c, entry - 0x14, 0xBFBB61u, 0xC11996u);  // __get_winmajor
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = word14;
    if (zero) goto atC119A8;
    word14 = esi;
    word18 = esi;
    word1C = esi;
    word20 = esi;
    word24 = esi;
    enter(c, entry - 0x24, 0xBF65BBu, 0xC119A5u);  // __invoke_watson
atC119A8:
    { const u32 left = word8, right = 2, result = u32(left - right); zero = result == 0; }
    esi = word10;
    if (!zero) goto atC119BA;
    if (wordC < 5) goto atC119BA;
    eax = 0;
    ++eax;
    ebp = word4;
    c.esp = entry + 4; return;
atC119BA:
    word10 = 3;
    eax = word10;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C11B31 __unlock
void enter_C11B31(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebp = c.ebp;
    u32& esp = c.esp;
    push(c, ebp);
    ebp = esp;
    eax = memory<u32>(ebp + 8);
    push(c, memory<u32>(eax * 8 + 0xE16478));
    enter(c, esp, memory<u32>(0xCE2210u), 0xC11B44u);
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// C11D68 ___sbh_free_block
void enter_C11D68(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp -= 0x10u;
    ecx = memory<u32>(ebp + 8);
    eax = memory<u32>(ecx + 0x10);
    push(c, esi);
    esi = memory<u32>(ebp + 0xC);
    push(c, edi);
    edi = esi;
    edi -= memory<u32>(ecx + 0xC);
    esi += 0xFFFFFFFCu;
    edi = edi >> 15;
    ecx = edi;
    ecx = ecx * 0x204u;
    ecx = ecx + eax + 0x144;
    memory<u32>(ebp - 0x10) = ecx;
    ecx = memory<u32>(esi);
    --ecx;
    { const u8 result = u8(u8(ecx) & 1); zero = result == 0; }
    memory<u32>(ebp - 4) = ecx;
    if (!zero) goto atC12078;
    push(c, ebx);
    ebx = ecx + esi;
    edx = memory<u32>(ebx);
    memory<u32>(ebp - 0xC) = edx;
    edx = memory<u32>(esi - 4);
    memory<u32>(ebp - 8) = edx;
    edx = memory<u32>(ebp - 0xC);
    { const u8 result = u8(u8(edx) & 1); zero = result == 0; }
    memory<u32>(ebp + 0xC) = ebx;
    if (!zero) goto atC11E33;
    edx = u32(s32(edx) >> 4);
    --edx;
    if (edx <= 0x3Fu) goto atC11DCB;
    push(c, 0x3Fu);
    edx = pop(c);
atC11DCB:
    ecx = memory<u32>(ebx + 4);
    if (ecx != memory<u32>(ebx + 8)) goto atC11E15;
    { const u32 left = edx, right = 0x20u, result = u32(left - right); carry = left < right; }
    ebx = 0x80000000u;
    if (!carry) goto atC11DF6;
    ecx = edx;
    ebx = ebx >> (ecx & 31);
    ecx = edx + eax + 4;
    ebx = ~ebx;
    memory<u32>(eax + edi * 4 + 0x44) &= ebx;
    { const u8 left = memory<u8>(ecx), right = 1, result = u8(left - right); memory<u8>(ecx) = u8(result); zero = result == 0; }
    if (!zero) goto atC11E12;
    ecx = memory<u32>(ebp + 8);
    memory<u32>(ecx) &= ebx;
    goto atC11E12;
atC11DF6:
    ecx = edx - 0x20;
    ebx = ebx >> (ecx & 31);
    ecx = edx + eax + 4;
    ebx = ~ebx;
    memory<u32>(eax + edi * 4 + 0xC4) &= ebx;
    { const u8 left = memory<u8>(ecx), right = 1, result = u8(left - right); memory<u8>(ecx) = u8(result); zero = result == 0; }
    if (!zero) goto atC11E12;
    ecx = memory<u32>(ebp + 8);
    memory<u32>(ecx + 4) &= ebx;
atC11E12:
    ebx = memory<u32>(ebp + 0xC);
atC11E15:
    edx = memory<u32>(ebx + 8);
    ebx = memory<u32>(ebx + 4);
    ecx = memory<u32>(ebp - 4);
    ecx += memory<u32>(ebp - 0xC);
    memory<u32>(edx + 4) = ebx;
    edx = memory<u32>(ebp + 0xC);
    ebx = memory<u32>(edx + 4);
    edx = memory<u32>(edx + 8);
    memory<u32>(ebx + 8) = edx;
    memory<u32>(ebp - 4) = ecx;
atC11E33:
    edx = ecx;
    edx = u32(s32(edx) >> 4);
    --edx;
    if (edx <= 0x3Fu) goto atC11E41;
    push(c, 0x3Fu);
    edx = pop(c);
atC11E41:
    ebx = memory<u32>(ebp - 8);
    { const u32 result = u32(ebx & 1); ebx = result; zero = result == 0; }
    memory<u32>(ebp - 0xC) = ebx;
    if (!zero) goto atC11EDF;
    esi -= memory<u32>(ebp - 8);
    ebx = memory<u32>(ebp - 8);
    ebx = u32(s32(ebx) >> 4);
    push(c, 0x3Fu);
    memory<u32>(ebp + 0xC) = esi;
    --ebx;
    esi = pop(c);
    if (ebx <= esi) goto atC11E66;
    ebx = esi;
atC11E66:
    ecx += memory<u32>(ebp - 8);
    edx = ecx;
    edx = u32(s32(edx) >> 4);
    --edx;
    { const u32 left = edx, right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(ebp - 4) = ecx;
    if (carry || zero) goto atC11E78;
    edx = esi;
atC11E78:
    if (ebx == edx) goto atC11EDA;
    ecx = memory<u32>(ebp + 0xC);
    esi = memory<u32>(ecx + 4);
    if (esi != memory<u32>(ecx + 8)) goto atC11EC2;
    { const u32 left = ebx, right = 0x20u, result = u32(left - right); carry = left < right; }
    esi = 0x80000000u;
    if (!carry) goto atC11EA8;
    ecx = ebx;
    esi = esi >> (ecx & 31);
    esi = ~esi;
    memory<u32>(eax + edi * 4 + 0x44) &= esi;
    { const u8 left = memory<u8>(ebx + eax + 4), right = 1, result = u8(left - right); memory<u8>(ebx + eax + 4) = u8(result); zero = result == 0; }
    if (!zero) goto atC11EC2;
    ecx = memory<u32>(ebp + 8);
    memory<u32>(ecx) &= esi;
    goto atC11EC2;
atC11EA8:
    ecx = ebx - 0x20;
    esi = esi >> (ecx & 31);
    esi = ~esi;
    memory<u32>(eax + edi * 4 + 0xC4) &= esi;
    { const u8 left = memory<u8>(ebx + eax + 4), right = 1, result = u8(left - right); memory<u8>(ebx + eax + 4) = u8(result); zero = result == 0; }
    if (!zero) goto atC11EC2;
    ecx = memory<u32>(ebp + 8);
    memory<u32>(ecx + 4) &= esi;
atC11EC2:
    ecx = memory<u32>(ebp + 0xC);
    esi = memory<u32>(ecx + 8);
    ecx = memory<u32>(ecx + 4);
    memory<u32>(esi + 4) = ecx;
    ecx = memory<u32>(ebp + 0xC);
    esi = memory<u32>(ecx + 4);
    ecx = memory<u32>(ecx + 8);
    memory<u32>(esi + 8) = ecx;
atC11EDA:
    esi = memory<u32>(ebp + 0xC);
    goto atC11EE2;
atC11EDF:
    ebx = memory<u32>(ebp + 8);
atC11EE2:
    if (memory<u32>(ebp - 0xC) != 0) goto atC11EF0;
    if (ebx == edx) goto atC11F70;
atC11EF0:
    ecx = memory<u32>(ebp - 0x10);
    ecx = ecx + edx * 8;
    ebx = memory<u32>(ecx + 4);
    memory<u32>(esi + 8) = ecx;
    memory<u32>(esi + 4) = ebx;
    memory<u32>(ecx + 4) = esi;
    ecx = memory<u32>(esi + 4);
    memory<u32>(ecx + 8) = esi;
    ecx = memory<u32>(esi + 4);
    if (ecx != memory<u32>(esi + 8)) goto atC11F70;
    setLow(ecx, memory<u8>(edx + eax + 4));
    memory<u8>(ebp + 0xF) = u8(u8(ecx));
    setLow(ecx, u8(ecx) + 1);
    { const u32 left = edx, right = 0x20u, result = u32(left - right); carry = left < right; }
    memory<u8>(edx + eax + 4) = u8(u8(ecx));
    if (!carry) goto atC11F47;
    if (memory<u8>(ebp + 0xF) != 0) goto atC11F36;
    ecx = edx;
    ebx = 0x80000000u;
    ebx = ebx >> (ecx & 31);
    ecx = memory<u32>(ebp + 8);
    memory<u32>(ecx) |= ebx;
atC11F36:
    ebx = 0x80000000u;
    ecx = edx;
    ebx = ebx >> (ecx & 31);
    eax = eax + edi * 4 + 0x44;
    memory<u32>(eax) |= ebx;
    goto atC11F70;
atC11F47:
    if (memory<u8>(ebp + 0xF) != 0) goto atC11F5D;
    ecx = edx - 0x20;
    ebx = 0x80000000u;
    ebx = ebx >> (ecx & 31);
    ecx = memory<u32>(ebp + 8);
    memory<u32>(ecx + 4) |= ebx;
atC11F5D:
    ecx = edx - 0x20;
    edx = 0x80000000u;
    edx = edx >> (ecx & 31);
    eax = eax + edi * 4 + 0xC4;
    memory<u32>(eax) |= edx;
atC11F70:
    eax = memory<u32>(ebp - 4);
    memory<u32>(esi) = eax;
    memory<u32>(eax + esi - 4) = eax;
    eax = memory<u32>(ebp - 0x10);
    { const u32 left = memory<u32>(eax), right = 1, result = u32(left - right); memory<u32>(eax) = result; zero = result == 0; }
    if (!zero) goto atC12077;
    eax = memory<u32>(0x109E310u);
    if (eax == 0) goto atC12069;
    ecx = memory<u32>(0x109ED78u);
    esi = memory<u32>(0xCE2088u);
    push(c, 0x4000u);
    ecx = ecx << 15;
    ecx += memory<u32>(eax + 0xC);
    ebx = 0x8000u;
    push(c, ebx);
    push(c, ecx);
    enter(c, esp, esi, 0xC11FB1u);
    ecx = memory<u32>(0x109ED78u);
    eax = memory<u32>(0x109E310u);
    edx = 0x80000000u;
    edx = edx >> (ecx & 31);
    memory<u32>(eax + 8) |= edx;
    eax = memory<u32>(0x109E310u);
    eax = memory<u32>(eax + 0x10);
    ecx = memory<u32>(0x109ED78u);
    memory<u32>(eax + ecx * 4 + 0xC4) &= 0;
    eax = memory<u32>(0x109E310u);
    eax = memory<u32>(eax + 0x10);
    memory<u8>(eax + 0x43) = u8(memory<u8>(eax + 0x43) - 1);
    eax = memory<u32>(0x109E310u);
    ecx = memory<u32>(eax + 0x10);
    if (memory<u8>(ecx + 0x43) != 0) goto atC11FFE;
    memory<u32>(eax + 4) &= 0xFFFFFFFEu;
    eax = memory<u32>(0x109E310u);
atC11FFE:
    if (memory<u32>(eax + 8) != 0xFFFFFFFFu) goto atC12069;
    push(c, ebx);
    push(c, 0);
    push(c, memory<u32>(eax + 0xC));
    enter(c, esp, esi, 0xC1200Cu);
    eax = memory<u32>(0x109E310u);
    push(c, memory<u32>(eax + 0x10));
    push(c, 0);
    push(c, memory<u32>(0x109E1BCu));
    enter(c, esp, memory<u32>(0xCE20FCu), 0xC12022u);
    ecx = memory<u32>(0x109ED64u);
    eax = memory<u32>(0x109E310u);
    ecx = ecx * 0x14u;
    edx = memory<u32>(0x109ED68u);
    ecx -= eax;
    ecx = ecx + edx - 0x14;
    push(c, ecx);
    ecx = eax + 0x14;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0xBF87E0u, 0xC12047u);  // _memmove
    eax = memory<u32>(ebp + 8);
    esp += 0xCu;
    --memory<u32>(0x109ED64u);
    if (eax <= memory<u32>(0x109E310u)) goto atC1205F;
    memory<u32>(ebp + 8) -= 0x14u;
atC1205F:
    eax = memory<u32>(0x109ED68u);
    memory<u32>(0x109ED70u) = eax;
atC12069:
    eax = memory<u32>(ebp + 8);
    memory<u32>(0x109E310u) = eax;
    memory<u32>(0x109ED78u) = edi;
atC12077:
    ebx = pop(c);
atC12078:
    edi = pop(c);
    esi = pop(c);
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// C1207C ___sbh_alloc_new_region
void enter_C1207C(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    eax = memory<u32>(0x109ED74u);
    word4 = esi;
    esi = memory<u32>(0x109ED64u);
    word8 = edi;
    edi = 0;
    if (esi != eax) goto atC120C3;
    eax += 0x10u;
    eax = eax * 0x14u;
    wordC = eax;
    word10 = memory<u32>(0x109ED68u);
    word14 = edi;
    word18 = memory<u32>(0x109E1BCu);
    enter(c, entry - 0x18, memory<u32>(0xCE20E0u), 0xC120A9u);
    if (eax != edi) goto atC120B1;
atC120AD:
    eax = 0;
    goto atC12129;
atC120B1:
    memory<u32>(0x109ED74u) += 0x10u;
    esi = memory<u32>(0x109ED64u);
    memory<u32>(0x109ED68u) = eax;
atC120C3:
    esi = esi * 0x14u;
    esi += memory<u32>(0x109ED68u);
    wordC = 0x41C4u;
    word10 = 8;
    word14 = memory<u32>(0x109E1BCu);
    enter(c, entry - 0x14, memory<u32>(0xCE20F8u), 0xC120DFu);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x10) = eax;
    if (zero) goto atC120AD;
    wordC = 4;
    word10 = 0x2000u;
    word14 = 0x100000u;
    word18 = edi;
    enter(c, entry - 0x18, memory<u32>(0xCE2080u), 0xC120F9u);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0xC) = eax;
    if (!zero) goto atC12112;
    wordC = memory<u32>(esi + 0x10);
    word10 = edi;
    word14 = memory<u32>(0x109E1BCu);
    enter(c, entry - 0x14, memory<u32>(0xCE20FCu), 0xC12110u);
    goto atC120AD;
atC12112:
    memory<u32>(esi + 8) |= 0xFFFFFFFFu;
    memory<u32>(esi) = edi;
    memory<u32>(esi + 4) = edi;
    ++memory<u32>(0x109ED64u);
    eax = memory<u32>(esi + 0x10);
    memory<u32>(eax) |= 0xFFFFFFFFu;
    eax = esi;
atC12129:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// C1212C ___sbh_alloc_new_group
void enter_C1212C(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    push(c, ecx);
    push(c, ecx);
    ecx = memory<u32>(ebp + 8);
    eax = memory<u32>(ecx + 8);
    push(c, ebx);
    push(c, esi);
    esi = memory<u32>(ecx + 0x10);
    push(c, edi);
    ebx = 0;
    goto atC12144;
atC12141:
    eax += eax;
    ++ebx;
atC12144:
    if (s32(eax) >= 0) goto atC12141;
    eax = ebx;
    eax = eax * 0x204u;
    eax = eax + esi + 0x144;
    push(c, 0x3Fu);
    memory<u32>(ebp - 8) = eax;
    edx = pop(c);
atC1215D:
    memory<u32>(eax + 8) = eax;
    memory<u32>(eax + 4) = eax;
    eax += 8;
    --edx;
    if (edx != 0) goto atC1215D;
    push(c, 4);
    edi = ebx;
    push(c, 0x1000u);
    edi = edi << 15;
    edi += memory<u32>(ecx + 0xC);
    push(c, 0x8000u);
    push(c, edi);
    enter(c, esp, memory<u32>(0xCE2080u), 0xC12184u);
    if (eax != 0) goto atC12190;
    eax |= 0xFFFFFFFFu;
    goto atC1222D;
atC12190:
    edx = edi + 0x7000;
    { const u32 left = edi, right = edx, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(ebp - 4) = edx;
    if (!carry && !zero) goto atC121E0;
    ecx = edx;
    ecx -= edi;
    ecx = ecx >> 12;
    eax = edi + 0x10;
    ++ecx;
atC121A8:
    memory<u32>(eax - 8) |= 0xFFFFFFFFu;
    memory<u32>(eax + 0xFEC) |= 0xFFFFFFFFu;
    edx = eax + 0xFFC;
    memory<u32>(eax) = edx;
    edx = eax - 0x1004;
    memory<u32>(eax - 4) = 0xFF0u;
    memory<u32>(eax + 4) = edx;
    memory<u32>(eax + 0xFE8) = 0xFF0u;
    eax += 0x1000u;
    --ecx;
    if (ecx != 0) goto atC121A8;
    edx = memory<u32>(ebp - 4);
atC121E0:
    eax = memory<u32>(ebp - 8);
    eax += 0x1F8u;
    ecx = edi + 0xC;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(ecx + 8) = eax;
    ecx = edx + 0xC;
    memory<u32>(eax + 8) = ecx;
    memory<u32>(ecx + 4) = eax;
    memory<u32>(esi + ebx * 4 + 0x44) &= 0;
    edi = 0;
    ++edi;
    memory<u32>(esi + ebx * 4 + 0xC4) = edi;
    setLow(eax, memory<u8>(esi + 0x43));
    setLow(ecx, u8(eax));
    setLow(ecx, u8(ecx) + 1);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(ebp + 8);
    memory<u8>(esi + 0x43) = u8(u8(ecx));
    if (!zero) goto atC1221D;
    memory<u32>(eax + 4) |= edi;
atC1221D:
    edx = 0x80000000u;
    ecx = ebx;
    edx = edx >> (ecx & 31);
    edx = ~edx;
    memory<u32>(eax + 8) &= edx;
    eax = ebx;
atC1222D:
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// C12968 ___sbh_alloc_block
void enter_C12968(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word4 = ebp;
    ebp = (entry - 4);
    eax = memory<u32>(0x109ED64u);
    ecx = arg1;
    eax = eax * 0x14u;
    eax += memory<u32>(0x109ED68u);
    ecx += 0x17u;
    ecx &= 0xFFFFFFF0u;
    word14 = ecx;
    ecx = u32(s32(ecx) >> 4);
    word1C = ebx;
    --ecx;
    { const u32 left = ecx, right = 0x20u, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word20 = esi;
    word24 = edi;
    if (!less) goto atC1299F;
    esi |= 0xFFFFFFFFu;
    esi = esi >> (ecx & 31);
    wordC |= 0xFFFFFFFFu;
    goto atC129AC;
atC1299F:
    ecx += 0xFFFFFFE0u;
    edx |= 0xFFFFFFFFu;
    esi = 0;
    edx = edx >> (ecx & 31);
    wordC = edx;
atC129AC:
    ecx = memory<u32>(0x109ED70u);
    ebx = ecx;
    goto atC129C7;
atC129B6:
    edx = memory<u32>(ebx + 4);
    edi = memory<u32>(ebx);
    edx &= wordC;
    edi &= esi;
    edx |= edi;
    if (edx != 0) goto atC129CE;
    ebx += 0x14u;
atC129C7:
    { const u32 left = ebx, right = eax, result = u32(left - right); carry = left < right; }
    arg1 = ebx;
    if (carry) goto atC129B6;
atC129CE:
    if (ebx != eax) goto atC12A51;
    ebx = memory<u32>(0x109ED68u);
    goto atC129EB;
atC129DA:
    edx = memory<u32>(ebx + 4);
    edi = memory<u32>(ebx);
    edx &= wordC;
    edi &= esi;
    edx |= edi;
    if (edx != 0) goto atC129F2;
    ebx += 0x14u;
atC129EB:
    { const u32 left = ebx, right = ecx, result = u32(left - right); carry = left < right; }
    arg1 = ebx;
    if (carry) goto atC129DA;
atC129F2:
    if (ebx != ecx) goto atC12A51;
    goto atC12A04;
atC129F8:
    if (memory<u32>(ebx + 8) != 0) goto atC12A08;
    ebx += 0x14u;
    arg1 = ebx;
atC12A04:
    if (ebx < eax) goto atC129F8;
atC12A08:
    if (ebx != eax) goto atC12A3D;
    ebx = memory<u32>(0x109ED68u);
    goto atC12A1D;
atC12A14:
    if (memory<u32>(ebx + 8) != 0) goto atC12A24;
    ebx += 0x14u;
atC12A1D:
    { const u32 left = ebx, right = ecx, result = u32(left - right); carry = left < right; }
    arg1 = ebx;
    if (carry) goto atC12A14;
atC12A24:
    if (ebx != ecx) goto atC12A3D;
    enter(c, entry - 0x24, 0xC1207Cu, 0xC12A2Du);  // ___sbh_alloc_new_region
    ebx = eax;
    { const u32 result = u32(ebx); zero = result == 0; }
    arg1 = ebx;
    if (!zero) goto atC12A3D;
atC12A36:
    eax = 0;
    goto atC12C46;
atC12A3D:
    word28 = ebx;
    enter(c, entry - 0x28, 0xC1212Cu, 0xC12A43u);  // ___sbh_alloc_new_group
    ecx = word28;
    ecx = memory<u32>(ebx + 0x10);
    memory<u32>(ecx) = eax;
    eax = memory<u32>(ebx + 0x10);
    if (memory<u32>(eax) == 0xFFFFFFFFu) goto atC12A36;
atC12A51:
    memory<u32>(0x109ED70u) = ebx;
    eax = memory<u32>(ebx + 0x10);
    edx = memory<u32>(eax);
    { const u32 left = edx, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    word8 = edx;
    if (zero) goto atC12A78;
    ecx = memory<u32>(eax + edx * 4 + 0xC4);
    edi = memory<u32>(eax + edx * 4 + 0x44);
    ecx &= wordC;
    edi &= esi;
    ecx |= edi;
    if (ecx != 0) goto atC12AA1;
atC12A78:
    word8 &= 0;
    edx = memory<u32>(eax + 0xC4);
    ecx = eax + 0x44;
atC12A85:
    edi = memory<u32>(ecx);
    edx &= wordC;
    edi &= esi;
    edx |= edi;
    if (edx != 0) goto atC12A9E;
    ++word8;
    edx = memory<u32>(ecx + 0x84);
    ecx += 4;
    goto atC12A85;
atC12A9E:
    edx = word8;
atC12AA1:
    ecx = edx;
    ecx = ecx * 0x204u;
    ecx = ecx + eax + 0x144;
    word10 = ecx;
    ecx = memory<u32>(eax + edx * 4 + 0x44);
    edi = 0;
    ecx &= esi;
    if (ecx != 0) goto atC12ACF;
    ecx = memory<u32>(eax + edx * 4 + 0xC4);
    ecx &= wordC;
    word28 = 0x20u;
    edi = word28;
    goto atC12ACF;
atC12ACC:
    ecx += ecx;
    ++edi;
atC12ACF:
    if (s32(ecx) >= 0) goto atC12ACC;
    ecx = word10;
    edx = memory<u32>(ecx + edi * 8 + 4);
    ecx = memory<u32>(edx);
    ecx -= word14;
    esi = ecx;
    esi = u32(s32(esi) >> 4);
    --esi;
    { const u32 left = esi, right = 0x3Fu, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    wordC = ecx;
    if (less || zero) goto atC12AF0;
    word28 = 0x3Fu;
    esi = word28;
atC12AF0:
    if (esi == edi) goto atC12BF9;
    ecx = memory<u32>(edx + 4);
    if (ecx != memory<u32>(edx + 8)) goto atC12B5C;
    { const u32 left = edi, right = 0x20u, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    ebx = 0x80000000u;
    if (!less) goto atC12B30;
    ecx = edi;
    ebx = ebx >> (ecx & 31);
    ecx = word8;
    edi = eax + edi + 4;
    ebx = ~ebx;
    word18 = ebx;
    ebx &= memory<u32>(eax + ecx * 4 + 0x44);
    memory<u32>(eax + ecx * 4 + 0x44) = ebx;
    { const u8 left = memory<u8>(edi), right = 1, result = u8(left - right); memory<u8>(edi) = u8(result); zero = result == 0; }
    if (!zero) goto atC12B59;
    ecx = word18;
    ebx = arg1;
    memory<u32>(ebx) &= ecx;
    goto atC12B5C;
atC12B30:
    ecx = edi - 0x20;
    ebx = ebx >> (ecx & 31);
    ecx = word8;
    ecx = eax + ecx * 4 + 0xC4;
    edi = eax + edi + 4;
    ebx = ~ebx;
    memory<u32>(ecx) &= ebx;
    { const u8 left = memory<u8>(edi), right = 1, result = u8(left - right); memory<u8>(edi) = u8(result); zero = result == 0; }
    word18 = ebx;
    if (!zero) goto atC12B59;
    ebx = arg1;
    ecx = word18;
    memory<u32>(ebx + 4) &= ecx;
    goto atC12B5C;
atC12B59:
    ebx = arg1;
atC12B5C:
    { const u32 left = wordC, right = 0, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(edx + 8);
    edi = memory<u32>(edx + 4);
    memory<u32>(ecx + 4) = edi;
    ecx = memory<u32>(edx + 4);
    edi = memory<u32>(edx + 8);
    memory<u32>(ecx + 8) = edi;
    if (zero) goto atC12C05;
    ecx = word10;
    ecx = ecx + esi * 8;
    edi = memory<u32>(ecx + 4);
    memory<u32>(edx + 8) = ecx;
    memory<u32>(edx + 4) = edi;
    memory<u32>(ecx + 4) = edx;
    ecx = memory<u32>(edx + 4);
    memory<u32>(ecx + 8) = edx;
    ecx = memory<u32>(edx + 4);
    if (ecx != memory<u32>(edx + 8)) goto atC12BF6;
    setLow(ecx, memory<u8>(esi + eax + 4));
    part<u8>(arg1, 3) = u8(u8(ecx));
    setLow(ecx, u8(ecx) + 1);
    { const u32 left = esi, right = 0x20u, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u8>(esi + eax + 4) = u8(u8(ecx));
    if (!less) goto atC12BCD;
    if (part<u8>(arg1, 3) != 0) goto atC12BBB;
    edi = 0x80000000u;
    ecx = esi;
    edi = edi >> (ecx & 31);
    memory<u32>(ebx) |= edi;
atC12BBB:
    ecx = esi;
    edi = 0x80000000u;
    edi = edi >> (ecx & 31);
    ecx = word8;
    memory<u32>(eax + ecx * 4 + 0x44) |= edi;
    goto atC12BF6;
atC12BCD:
    if (part<u8>(arg1, 3) != 0) goto atC12BE0;
    ecx = esi - 0x20;
    edi = 0x80000000u;
    edi = edi >> (ecx & 31);
    memory<u32>(ebx + 4) |= edi;
atC12BE0:
    ecx = word8;
    edi = eax + ecx * 4 + 0xC4;
    ecx = esi - 0x20;
    esi = 0x80000000u;
    esi = esi >> (ecx & 31);
    memory<u32>(edi) |= esi;
atC12BF6:
    ecx = wordC;
atC12BF9:
    if (ecx == 0) goto atC12C08;
    memory<u32>(edx) = ecx;
    memory<u32>(ecx + edx - 4) = ecx;
    goto atC12C08;
atC12C05:
    ecx = wordC;
atC12C08:
    esi = word14;
    edx += ecx;
    ecx = esi + 1;
    memory<u32>(edx) = ecx;
    memory<u32>(edx + esi - 4) = ecx;
    esi = word10;
    ecx = memory<u32>(esi);
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = ecx + 1;
    memory<u32>(esi) = edi;
    if (!zero) goto atC12C3E;
    if (ebx != memory<u32>(0x109E310u)) goto atC12C3E;
    ecx = word8;
    if (ecx != memory<u32>(0x109ED78u)) goto atC12C3E;
    memory<u32>(0x109E310u) &= 0;
atC12C3E:
    ecx = word8;
    memory<u32>(eax) = ecx;
    eax = edx + 4;
atC12C46:
    edi = word24;
    esi = word20;
    ebx = word1C;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C12EB0 __set_exp
void enter_C12EB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    wordC = ecx;
    eax = arg3;
    fpu.push(memory<double>(entry + 4));
    ecx = memory<u32>(entry + 0xA);
    memory<double>(entry - 0xC) = fpu.pop();
    eax += 0x3FEu;
    eax = eax << 4;
    ecx &= 0xFFFF800Fu;
    eax |= ecx;
    part<u16>(word8, 2) = u16(u16(eax));
    fpu.push(memory<double>(entry - 0xC));
    ebp = word4;
    c.esp = entry + 4; return;
}

// C12F3E __sptype
void enter_C12F3E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = ebp;
    ebp = (entry - 4);
    edx = 0;
    if (arg2 != 0x7FF00000u) goto atC12F56;
    if (arg1 != edx) goto atC12F69;
    eax = 0;
    ++eax;
    ebp = word4;
    c.esp = entry + 4; return;
atC12F56:
    if (arg2 != 0xFFF00000u) goto atC12F69;
    if (arg1 != edx) goto atC12F69;
    word8 = 2;
atC12F66:
    eax = word8;
    ebp = word4;
    c.esp = entry + 4; return;
atC12F69:
    ecx = memory<u32>(entry + 0xA);
    eax = 0x7FF8u;
    ecx &= eax;
    if (u16(ecx) != u16(eax)) goto atC12F7C;
    word8 = 3;
    goto atC12F66;
atC12F7C:
    if (u16(ecx) != 0x7FF0u) goto atC12F95;
    if ((arg2 & 0x7FFFFu) != 0) goto atC12F91;
    if (arg1 == edx) goto atC12F95;
atC12F91:
    word8 = 4;
    goto atC12F66;
atC12F95:
    eax = 0;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C12F99 LIBCRT_unmatched_00c12f99
void enter_C12F99(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebp;
    ebp = (entry - 4);
    fpu.push(0.0);
    fpu.compare(fpu[0], memory<double>(entry + 4));
    setWord(eax, fpu.status());
    if (even((high(eax) & 0x44u))) goto atC12FAF;
    edx = 0;
    goto atC13041;
atC12FAF:
    ecx = 0;
    if ((part<u16>(arg2, 2) & 0x7FF0u) != 0) goto atC1301C;
    if ((arg2 & 0xFFFFFu) != 0) goto atC12FC7;
    if (arg1 == ecx) goto atC1301C;
atC12FC7:
    fpu.compare(fpu[0], memory<double>(entry + 4)); fpu.drop();
    edx = 0xFFFFFC03u;
    setWord(eax, fpu.status());
    if ((high(eax) & 0x41u) != 0) goto atC12FDB;
    eax = 0;
    ++eax;
    goto atC12FF3;
atC12FDB:
    eax = 0;
    goto atC12FF3;
atC12FDF:
    arg2 = arg2 << 1;
    if ((arg1 & 0x80000000u) == 0) goto atC12FEF;
    arg2 |= 1;
atC12FEF:
    arg1 = arg1 << 1;
    --edx;
atC12FF3:
    if ((part<u8>(arg2, 2) & 0x10u) == 0) goto atC12FDF;
    part<u16>(arg2, 2) = u16(part<u16>(arg2, 2) & 0xFFEFu);
    if (eax == ecx) goto atC13009;
    part<u16>(arg2, 2) = u16(part<u16>(arg2, 2) | 0x8000u);
atC13009:
    fpu.push(memory<double>(entry + 4));
    word8 = ecx;
    wordC = ecx;
    word10 = ecx;
    memory<double>(entry - 0x10) = fpu.pop();
    enter(c, entry - 0x10, 0xC12EB0u, 0xC13017u);  // __set_exp
    goto atC13041;
atC1301C:
    word8 = ecx;
     fpu.drop();
    fpu.push(memory<double>(entry + 4));
    wordC = ecx;
    word10 = ecx;
    memory<double>(entry - 0x10) = fpu.pop();
    enter(c, entry - 0x10, 0xC12EB0u, 0xC1302Cu);  // __set_exp
    edx = memory<u32>(entry + 0xA);
    edx = edx >> 4;
    edx &= 0x7FFu;
    edx -= 0x3FEu;
atC13041:
    eax = arg3;
    memory<u32>(eax) = edx;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C13545 __set_errno_from_matherr
void enter_C13545(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    eax = arg1;
    { const u32 left = eax, right = 1, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (zero) goto atC13561;
    if (less || zero) goto atC1356C;
    if (s32(eax) > 3) goto atC1356C;
    enter(c, entry, 0xBFFB8Bu, 0xC1355Au);  // LIBCRT_unmatched_00bffb8b
    memory<u32>(eax) = 0x22u;
    c.esp = entry + 4; return;
atC13561:
    enter(c, entry, 0xBFFB8Bu, 0xC13566u);  // LIBCRT_unmatched_00bffb8b
    memory<u32>(eax) = 0x21u;
atC1356C:
    c.esp = entry + 4; return;
}

// C13890 __statfp
void enter_C13890(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = ecx;
    part<u16>(word4, 0) = u16(fpu.status());
    eax = u32(s32(s16(part<u16>(word4, 0))));
    ecx = word4;
    c.esp = entry + 4; return;
}

// C1389B __clrfp
void enter_C1389B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = ecx;
    part<u16>(word4, 0) = u16(fpu.status());
    c.sw = 0;
    eax = u32(s32(s16(part<u16>(word4, 0))));
    ecx = word4;
    c.esp = entry + 4; return;
}

// C138A7 __ctrlfp
void enter_C138A7(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    part<u16>(word8, 0) = c.cw;
    eax = arg2;
    ecx = arg1;
    ecx &= arg2;
    eax = ~eax;
    eax &= word8;
    eax |= ecx;
    eax = u16(eax);
    arg2 = eax;
    c.cw = part<u16>(arg2, 0);
    eax = u32(s32(s16(part<u16>(word8, 0))));
    ebp = word4;
    c.esp = entry + 4; return;
}

// C138CE LIBCRT_unmatched_00c138ce
void enter_C138CE(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = ecx;
    word8 = ecx;
    setLow(ecx, part<u8>(arg1, 0));
    if ((u8(ecx) & 1) == 0) goto atC138E4;
    fpu.push(x32::ld80(0xE166B0u));
    arg1 = fpu.whole(fpu.pop());
atC138E4:
    if ((u8(ecx) & 8) == 0) goto atC138F9;
    setWord(eax, fpu.status());
    fpu.push(x32::ld80(0xE166B0u));
    memory<double>(entry - 8) = fpu.pop();
    setWord(eax, fpu.status());
atC138F9:
    if ((u8(ecx) & 0x10u) == 0) goto atC13908;
    fpu.push(x32::ld80(0xE166BCu));
    memory<double>(entry - 8) = fpu.pop();
atC13908:
    if ((u8(ecx) & 4) == 0) goto atC13916;
    fpu.push(0.0);
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
     fpu.drop();
atC13916:
    if ((u8(ecx) & 0x20u) == 0) goto atC13921;
    fpu.push(3.14159265358979323846);
    memory<double>(entry - 8) = fpu.pop();
atC13921:
    ecx = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

// C14DE0 _woutput_s_l
void enter_C14DE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp - 0x3F4;
    esp -= 0x474u;
    eax = memory<u32>(0xE15590u);
    eax ^= ebp;
    memory<u32>(ebp + 0x3F0) = eax;
    push(c, ebx);
    ebx = memory<u32>(ebp + 0x408);
    push(c, esi);
    esi = memory<u32>(ebp + 0x3FC);
    eax = 0;
    push(c, edi);
    push(c, memory<u32>(ebp + 0x404));
    edi = memory<u32>(ebp + 0x400);
    ecx = ebp - 0x58;
    memory<u32>(ebp - 0x48) = esi;
    memory<u32>(ebp - 0x24) = ebx;
    memory<u32>(ebp - 0x60) = eax;
    memory<u32>(ebp - 0x14) = eax;
    memory<u32>(ebp - 0x38) = eax;
    memory<u32>(ebp - 0x18) = eax;
    memory<u32>(ebp - 0x30) = eax;
    memory<u32>(ebp - 0x5C) = eax;
    memory<u32>(ebp - 0x34) = eax;
    enter(c, esp, 0xBF7E24u, 0xC14E3Bu);
    if (esi != 0) goto atC14E6E;
atC14E3F:
    enter(c, esp, 0xBFFB8Bu, 0xC14E44u);  // LIBCRT_unmatched_00bffb8b
    memory<u32>(eax) = 0x16u;
    eax = 0;
    push(c, eax);
    push(c, eax);
    push(c, eax);
    push(c, eax);
    push(c, eax);
atC14E51:
    enter(c, esp, 0xBF66EFu, 0xC14E56u);
    esp += 0x14u;
    if (memory<u8>(ebp - 0x4C) == 0) goto atC14E66;
    eax = memory<u32>(ebp - 0x50);
    memory<u32>(eax + 0x70) &= 0xFFFFFFFDu;
atC14E66:
    eax |= 0xFFFFFFFFu;
    goto atC156C4;
atC14E6E:
    esi = 0;
    if (edi != esi) goto atC14E86;
    enter(c, esp, 0xBFFB8Bu, 0xC14E79u);  // LIBCRT_unmatched_00bffb8b
    push(c, esi);
    push(c, esi);
    push(c, esi);
    push(c, esi);
    memory<u32>(eax) = 0x16u;
    push(c, esi);
    goto atC14E51;
atC14E86:
    ecx = memory<u16>(edi);
    { const u16 left = u16(ecx), right = u16(esi), result = u16(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x2C) = esi;
    memory<u32>(ebp - 0x20) = esi;
    memory<u32>(ebp - 0x40) = esi;
    memory<u32>(ebp - 0x64) = esi;
    memory<u32>(ebp - 0x28) = ecx;
    if (zero) goto atC156B4;
atC14EA1:
    push(c, 2);
    esi = pop(c);
    edi += esi;
    eax = 0;
    { const u32 left = memory<u32>(ebp - 0x2C), right = eax, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp - 0x6C) = edi;
    if (less) goto atC156A4;
    edx = ecx - 0x20;
    if (u16(edx) > 0x58u) goto atC14ECA;
    eax = u16(ecx);
    eax = memory<u8>(eax + 0xD6A708);
    eax &= 0xFu;
atC14ECA:
    edx = memory<u32>(ebp - 0x40);
    eax = eax * 9;
    eax = memory<u8>(eax + edx + 0xD6A728);
    push(c, 8);
    eax = eax >> 4;
    edx = pop(c);
    { const u32 left = eax, right = edx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x40) = eax;
    if (zero) goto atC14E3F;
    if (eax > 7) goto atC1568C;
    switch (eax) {
    case 0: goto atC150A4;
    case 1: goto atC14EF9;
    case 2: goto atC14F16;
    case 3: goto atC14F62;
    case 4: goto atC14F9C;
    case 5: goto atC14FA5;
    case 6: goto atC14FDC;
    case 7: goto atC150BD;
    default: x32::trap(c, 0xC14EF2u); return;
    }
atC14EF9:
    eax = 0;
    memory<u32>(ebp - 0x18) |= 0xFFFFFFFFu;
    memory<u32>(ebp - 0x68) = eax;
    memory<u32>(ebp - 0x5C) = eax;
    memory<u32>(ebp - 0x38) = eax;
    memory<u32>(ebp - 0x30) = eax;
    memory<u32>(ebp - 0x14) = eax;
    memory<u32>(ebp - 0x34) = eax;
    goto atC15692;
atC14F16:
    eax = u16(ecx);
    eax -= 0x20u;
    if (eax == 0) goto atC14F5A;
    eax -= 3;
    if (eax == 0) goto atC14F4E;
    eax -= edx;
    if (eax == 0) goto atC14F45;
    eax -= esi;
    if (eax == 0) goto atC14F3C;
    eax -= 3;
    if (eax != 0) goto atC1568C;
    memory<u32>(ebp - 0x14) |= edx;
    goto atC15692;
atC14F3C:
    memory<u32>(ebp - 0x14) |= 4;
    goto atC15692;
atC14F45:
    memory<u32>(ebp - 0x14) |= 1;
    goto atC15692;
atC14F4E:
    memory<u32>(ebp - 0x14) |= 0x80u;
    goto atC15692;
atC14F5A:
    memory<u32>(ebp - 0x14) |= esi;
    goto atC15692;
atC14F62:
    if (u16(ecx) != 0x2Au) goto atC14F87;
    eax = memory<u32>(ebx);
    ebx += 4;
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(ebp - 0x24) = ebx;
    memory<u32>(ebp - 0x38) = eax;
    if (!less) goto atC15692;
    memory<u32>(ebp - 0x14) |= 4;
    memory<u32>(ebp - 0x38) = 0 - memory<u32>(ebp - 0x38);
    goto atC15692;
atC14F87:
    eax = memory<u32>(ebp - 0x38);
    eax = eax * 0xAu;
    ecx = u16(ecx);
    eax = eax + ecx - 0x30;
    memory<u32>(ebp - 0x38) = eax;
    goto atC15692;
atC14F9C:
    memory<u32>(ebp - 0x18) &= 0;
    goto atC15692;
atC14FA5:
    if (u16(ecx) != 0x2Au) goto atC14FC7;
    eax = memory<u32>(ebx);
    ebx += 4;
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(ebp - 0x24) = ebx;
    memory<u32>(ebp - 0x18) = eax;
    if (!less) goto atC15692;
    memory<u32>(ebp - 0x18) |= 0xFFFFFFFFu;
    goto atC15692;
atC14FC7:
    eax = memory<u32>(ebp - 0x18);
    eax = eax * 0xAu;
    ecx = u16(ecx);
    eax = eax + ecx - 0x30;
    memory<u32>(ebp - 0x18) = eax;
    goto atC15692;
atC14FDC:
    eax = u16(ecx);
    if (eax == 0x49u) goto atC15029;
    if (eax == 0x68u) goto atC15020;
    if (eax == 0x6Cu) goto atC15003;
    if (eax != 0x77u) goto atC15692;
    memory<u32>(ebp - 0x14) |= 0x800u;
    goto atC15692;
atC15003:
    if (memory<u16>(edi) != 0x6Cu) goto atC15017;
    edi += esi;
    memory<u32>(ebp - 0x14) |= 0x1000u;
    goto atC15692;
atC15017:
    memory<u32>(ebp - 0x14) |= 0x10u;
    goto atC15692;
atC15020:
    memory<u32>(ebp - 0x14) |= 0x20u;
    goto atC15692;
atC15029:
    eax = memory<u16>(edi);
    if (u16(eax) != 0x36u) goto atC15048;
    if (memory<u16>(edi + 2) != 0x34u) goto atC15048;
    edi += 4;
    memory<u32>(ebp - 0x14) |= 0x8000u;
    goto atC15692;
atC15048:
    if (u16(eax) != 0x33u) goto atC15064;
    if (memory<u16>(edi + 2) != 0x32u) goto atC15064;
    edi += 4;
    memory<u32>(ebp - 0x14) &= 0xFFFF7FFFu;
    goto atC15692;
atC15064:
    if (u16(eax) == 0x64u) goto atC15692;
    if (u16(eax) == 0x69u) goto atC15692;
    if (u16(eax) == 0x6Fu) goto atC15692;
    if (u16(eax) == 0x75u) goto atC15692;
    if (u16(eax) == 0x78u) goto atC15692;
    if (u16(eax) == 0x58u) goto atC15692;
    memory<u32>(ebp - 0x40) &= 0;
atC150A4:
    eax = memory<u32>(ebp - 0x48);
    push(c, ecx);
    esi = ebp - 0x2C;
    memory<u32>(ebp - 0x34) = 1;
    enter(c, esp, 0xC14D47u, 0xC150B7u);
    ecx = pop(c);
    goto atC15692;
atC150BD:
    eax = u16(ecx);
    { const u32 left = eax, right = 0x64u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC15271;
    if (zero) goto atC152EC;
    { const u32 left = eax, right = 0x53u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC151AF;
    if (zero) goto atC15139;
    eax -= 0x41u;
    if (eax == 0) goto atC150EF;
    eax -= esi;
    if (eax == 0) goto atC15124;
    eax -= esi;
    if (eax == 0) goto atC150EF;
    eax -= esi;
    if (eax != 0) goto atC15570;
atC150EF:
    ecx += 0x20u;
    memory<u32>(ebp - 0x68) = 1;
    memory<u32>(ebp - 0x28) = ecx;
atC150FC:
    memory<u32>(ebp - 0x14) |= 0x40u;
    { const u32 left = memory<u32>(ebp - 0x18), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    esi = ebp - 0x10;
    eax = 0x200u;
    memory<u32>(ebp - 0x1C) = esi;
    memory<u32>(ebp - 0x20) = eax;
    if (!less) goto atC15310;
    memory<u32>(ebp - 0x18) = 6;
    goto atC15360;
atC15124:
    if ((memory<u16>(ebp - 0x14) & 0x830u) != 0) goto atC151CD;
    memory<u32>(ebp - 0x14) |= 0x20u;
    goto atC151CD;
atC15139:
    if ((memory<u16>(ebp - 0x14) & 0x830u) != 0) goto atC15145;
    memory<u32>(ebp - 0x14) |= 0x20u;
atC15145:
    edi = memory<u32>(ebp - 0x18);
    if (edi != 0xFFFFFFFFu) goto atC15152;
    edi = 0x7FFFFFFFu;
atC15152:
    ebx += 4;
    { const u8 result = u8(memory<u8>(ebp - 0x14) & 0x20u); zero = result == 0; }
    memory<u32>(ebp - 0x24) = ebx;
    ebx = memory<u32>(ebx - 4);
    memory<u32>(ebp - 0x1C) = ebx;
    if (zero) goto atC15543;
    if (ebx != 0) goto atC15174;
    eax = memory<u32>(0xE15CA0u);
    memory<u32>(ebp - 0x1C) = eax;
atC15174:
    memory<u32>(ebp - 0x20) &= 0;
    { const u32 result = u32(edi); zero = result == 0; less = s32(result) < 0; }
    esi = memory<u32>(ebp - 0x1C);
    if (less || zero) goto atC15570;
atC15183:
    setLow(eax, memory<u8>(esi));
    if (u8(eax) == 0) goto atC15570;
    ecx = ebp - 0x58;
    eax = u8(eax);
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0xBFD45Au, 0xC1519Au);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    ecx = pop(c);
    if (zero) goto atC151A1;
    ++esi;
atC151A1:
    ++esi;
    ++memory<u32>(ebp - 0x20);
    if (s32(memory<u32>(ebp - 0x20)) < s32(edi)) goto atC15183;
    goto atC15570;
atC151AF:
    eax -= 0x58u;
    if (eax == 0) goto atC153F7;
    eax -= esi;
    if (eax == 0) goto atC15224;
    eax -= 7;
    if (eax == 0) goto atC150FC;
    eax -= esi;
    if (eax != 0) goto atC15570;
atC151CD:
    eax = memory<u16>(ebx);
    ebx += 4;
    esi = 0;
    ++esi;
    { const u8 result = u8(memory<u8>(ebp - 0x14) & 0x20u); zero = result == 0; }
    memory<u32>(ebp - 0x34) = esi;
    memory<u32>(ebp - 0x24) = ebx;
    memory<u32>(ebp - 0x70) = eax;
    if (zero) goto atC15212;
    memory<u8>(ebp - 0x44) = u8(u8(eax));
    eax = ebp - 0x58;
    push(c, eax);
    eax = memory<u32>(ebp - 0x58);
    memory<u8>(ebp - 0x43) = u8(0);
    push(c, memory<u32>(eax + 0xAC));
    eax = ebp - 0x44;
    push(c, eax);
    eax = ebp - 0x10;
    push(c, eax);
    enter(c, esp, 0xC27B89u, 0xC15206u);
    esp += 0x10u;
    if (s32(eax) >= 0) goto atC15216;
    memory<u32>(ebp - 0x5C) = esi;
    goto atC15216;
atC15212:
    memory<u16>(ebp - 0x10) = u16(u16(eax));
atC15216:
    eax = ebp - 0x10;
    memory<u32>(ebp - 0x1C) = eax;
    memory<u32>(ebp - 0x20) = esi;
    goto atC15570;
atC15224:
    eax = memory<u32>(ebx);
    ebx += 4;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ebp - 0x24) = ebx;
    if (zero) goto atC1525D;
    ecx = memory<u32>(eax + 4);
    if (ecx == 0) goto atC1525D;
    { const u16 result = u16(memory<u16>(ebp - 0x14) & 0x800u); zero = result == 0; }
    eax = u32(s32(s16(memory<u16>(eax))));
    memory<u32>(ebp - 0x1C) = ecx;
    if (zero) goto atC15254;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    memory<u32>(ebp - 0x34) = 1;
    goto atC1556B;
atC15254:
    memory<u32>(ebp - 0x34) &= 0;
    goto atC1556D;
atC1525D:
    eax = memory<u32>(0xE15CA0u);
    memory<u32>(ebp - 0x1C) = eax;
    push(c, eax);
atC15266:
    enter(c, esp, 0xC03DE0u, 0xC1526Bu);
    ecx = pop(c);
    goto atC1556D;
atC15271:
    { const u32 left = eax, right = 0x70u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less && !zero) goto atC15400;
    if (zero) goto atC153F4;
    if (s32(eax) < 101) goto atC15570;
    if (s32(eax) <= 103) goto atC150FC;
    if (eax == 0x69u) goto atC152EC;
    if (eax == 0x6Eu) goto atC152B7;
    if (eax != 0x6Fu) goto atC15570;
    { const u8 result = u8(memory<u8>(ebp - 0x14) & 0x80u); zero = result == 0; }
    memory<u32>(ebp - 0x28) = edx;
    if (zero) goto atC152F7;
    memory<u32>(ebp - 0x14) |= 0x200u;
    goto atC152F7;
atC152B7:
    esi = memory<u32>(ebx);
    ebx += 4;
    memory<u32>(ebp - 0x24) = ebx;
    enter(c, esp, 0xC278BDu, 0xC152C4u);
    if (eax == 0) goto atC14E3F;
    if ((memory<u8>(ebp - 0x14) & 0x20u) == 0) goto atC152DB;
    setWord(eax, memory<u16>(ebp - 0x2C));
    memory<u16>(esi) = u16(u16(eax));
    goto atC152E0;
atC152DB:
    eax = memory<u32>(ebp - 0x2C);
    memory<u32>(esi) = eax;
atC152E0:
    memory<u32>(ebp - 0x5C) = 1;
    goto atC15679;
atC152EC:
    memory<u32>(ebp - 0x14) |= 0x40u;
atC152F0:
    memory<u32>(ebp - 0x28) = 0xAu;
atC152F7:
    if ((memory<u16>(ebp - 0x14) & 0x8000u) == 0) goto atC1544A;
atC15303:
    ebx += edx;
    eax = memory<u32>(ebx - 8);
    edx = memory<u32>(ebx - 4);
    goto atC15483;
atC15310:
    if (!zero) goto atC15321;
    if (u16(ecx) != 0x67u) goto atC15360;
    memory<u32>(ebp - 0x18) = 1;
    goto atC15360;
atC15321:
    if (s32(memory<u32>(ebp - 0x18)) <= s32(eax)) goto atC15329;
    memory<u32>(ebp - 0x18) = eax;
atC15329:
    if (s32(memory<u32>(ebp - 0x18)) <= 163) goto atC15360;
    edi = memory<u32>(ebp - 0x18);
    edi += 0x15Du;
    push(c, edi);
    enter(c, esp, 0xC0481Au, 0xC15341u);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = pop(c);
    ecx = memory<u32>(ebp - 0x28);
    push(c, 8);
    memory<u32>(ebp - 0x64) = eax;
    edx = pop(c);
    if (zero) goto atC15359;
    memory<u32>(ebp - 0x1C) = eax;
    memory<u32>(ebp - 0x20) = edi;
    esi = eax;
    goto atC15360;
atC15359:
    memory<u32>(ebp - 0x18) = 0xA3u;
atC15360:
    ebx += edx;
    eax = memory<u32>(ebx - 8);
    memory<u32>(ebp - 0x78) = eax;
    eax = memory<u32>(ebx - 4);
    memory<u32>(ebp - 0x74) = eax;
    eax = ebp - 0x58;
    push(c, eax);
    push(c, memory<u32>(ebp - 0x68));
    eax = u32(s32(s8(u8(ecx))));
    push(c, memory<u32>(ebp - 0x18));
    memory<u32>(ebp - 0x24) = ebx;
    push(c, eax);
    push(c, memory<u32>(ebp - 0x20));
    eax = ebp - 0x78;
    push(c, esi);
    push(c, eax);
    push(c, memory<u32>(0xE15BE0u));
    enter(c, esp, 0xC04FDEu, 0xC15392u);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    enter(c, esp, eax, 0xC15395u);
    ebx = memory<u32>(ebp - 0x14);
    esp += 0x1Cu;
    ebx &= 0x80u;
    if (ebx == 0) goto atC153BE;
    if (memory<u32>(ebp - 0x18) != 0) goto atC153BE;
    eax = ebp - 0x58;
    push(c, eax);
    push(c, esi);
    push(c, memory<u32>(0xE15BECu));
    enter(c, esp, 0xC04FDEu, 0xC153B9u);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    enter(c, esp, eax, 0xC153BCu);
    ecx = pop(c);
    ecx = pop(c);
atC153BE:
    if (memory<u16>(ebp - 0x28) != 0x67u) goto atC153DE;
    if (ebx != 0) goto atC153DE;
    eax = ebp - 0x58;
    push(c, eax);
    push(c, esi);
    push(c, memory<u32>(0xE15BE8u));
    enter(c, esp, 0xC04FDEu, 0xC153D9u);  // CRT_DecodePointerCurrentState
    ecx = pop(c);
    enter(c, esp, eax, 0xC153DCu);
    ecx = pop(c);
    ecx = pop(c);
atC153DE:
    if (memory<u8>(esi) != 0x2Du) goto atC153EE;
    memory<u32>(ebp - 0x14) |= 0x100u;
    ++esi;
    memory<u32>(ebp - 0x1C) = esi;
atC153EE:
    push(c, esi);
    goto atC15266;
atC153F4:
    memory<u32>(ebp - 0x18) = edx;
atC153F7:
    memory<u32>(ebp - 0x60) = 7;
    goto atC15421;
atC15400:
    eax -= 0x73u;
    if (eax == 0) goto atC15145;
    eax -= esi;
    if (eax == 0) goto atC152F0;
    eax -= 3;
    if (eax != 0) goto atC15570;
    memory<u32>(ebp - 0x60) = 0x27u;
atC15421:
    { const u8 result = u8(memory<u8>(ebp - 0x14) & 0x80u); zero = result == 0; }
    memory<u32>(ebp - 0x28) = 0x10u;
    if (zero) goto atC152F7;
    eax = memory<u32>(ebp - 0x60);
    eax += 0x51u;
    memory<u16>(ebp - 0x3C) = u16(0x30u);
    memory<u16>(ebp - 0x3A) = u16(u16(eax));
    memory<u32>(ebp - 0x30) = esi;
    goto atC152F7;
atC1544A:
    if ((memory<u16>(ebp - 0x14) & 0x1000u) != 0) goto atC15303;
    ebx += 4;
    if ((memory<u8>(ebp - 0x14) & 0x20u) == 0) goto atC15475;
    { const u8 result = u8(memory<u8>(ebp - 0x14) & 0x40u); zero = result == 0; }
    memory<u32>(ebp - 0x24) = ebx;
    if (zero) goto atC1546E;
    eax = u32(s32(s16(memory<u16>(ebx - 4))));
    goto atC15472;
atC1546E:
    eax = memory<u16>(ebx - 4);
atC15472:
    edx = u32(s32(eax) >> 31);
    goto atC15486;
atC15475:
    { const u8 result = u8(memory<u8>(ebp - 0x14) & 0x40u); zero = result == 0; }
    eax = memory<u32>(ebx - 4);
    if (zero) goto atC15481;
    edx = u32(s32(eax) >> 31);
    goto atC15483;
atC15481:
    edx = 0;
atC15483:
    memory<u32>(ebp - 0x24) = ebx;
atC15486:
    if ((memory<u8>(ebp - 0x14) & 0x40u) == 0) goto atC154A4;
    { const u32 result = u32(edx); zero = result == 0; less = s32(result) < 0; }
    if (!less && !zero) goto atC154A4;
    if (less) goto atC15496;
    { const u32 result = u32(eax); carry = false; }
    if (!carry) goto atC154A4;
atC15496:
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    edx = edx + 0 + u32(carry);
    edx = 0 - edx;
    memory<u32>(ebp - 0x14) |= 0x100u;
atC154A4:
    { const u16 result = u16(memory<u16>(ebp - 0x14) & 0x9000u); zero = result == 0; }
    ebx = edx;
    edi = eax;
    if (!zero) goto atC154B2;
    ebx = 0;
atC154B2:
    if (s32(memory<u32>(ebp - 0x18)) >= 0) goto atC154C1;
    memory<u32>(ebp - 0x18) = 1;
    goto atC154D2;
atC154C1:
    memory<u32>(ebp - 0x14) &= 0xFFFFFFF7u;
    eax = 0x200u;
    if (s32(memory<u32>(ebp - 0x18)) <= s32(eax)) goto atC154D2;
    memory<u32>(ebp - 0x18) = eax;
atC154D2:
    eax = edi;
    eax |= ebx;
    if (eax != 0) goto atC154DB;
    memory<u32>(ebp - 0x30) &= eax;
atC154DB:
    esi = ebp + 0x1EF;
atC154E1:
    eax = memory<u32>(ebp - 0x18);
    --memory<u32>(ebp - 0x18);
    if (s32(eax) > 0) goto atC154F1;
    eax = edi;
    eax |= ebx;
    if (eax == 0) goto atC15515;
atC154F1:
    eax = memory<u32>(ebp - 0x28);
    edx = u32(s32(eax) >> 31);
    push(c, edx);
    push(c, eax);
    push(c, ebx);
    push(c, edi);
    enter(c, esp, 0xC0F730u, 0xC154FEu);
    ecx += 0x30u;
    { const u32 left = ecx, right = 0x39u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp - 0x7C) = ebx;
    edi = eax;
    ebx = edx;
    if (less || zero) goto atC15510;
    ecx += memory<u32>(ebp - 0x60);
atC15510:
    memory<u8>(esi) = u8(u8(ecx));
    --esi;
    goto atC154E1;
atC15515:
    eax = ebp + 0x1EF;
    eax -= esi;
    ++esi;
    { const u16 result = u16(memory<u16>(ebp - 0x14) & 0x200u); zero = result == 0; }
    memory<u32>(ebp - 0x20) = eax;
    memory<u32>(ebp - 0x1C) = esi;
    if (zero) goto atC15570;
    if (eax == 0) goto atC15537;
    ecx = esi;
    if (memory<u8>(ecx) == 0x30u) goto atC15570;
atC15537:
    --memory<u32>(ebp - 0x1C);
    ecx = memory<u32>(ebp - 0x1C);
    memory<u8>(ecx) = u8(0x30u);
    ++eax;
    goto atC1556D;
atC15543:
    if (ebx != 0) goto atC1554F;
    eax = memory<u32>(0xE15CA4u);
    memory<u32>(ebp - 0x1C) = eax;
atC1554F:
    eax = memory<u32>(ebp - 0x1C);
    memory<u32>(ebp - 0x34) = 1;
    goto atC15564;
atC1555B:
    --edi;
    if (memory<u16>(eax) == 0) goto atC15568;
    eax += esi;
atC15564:
    if (edi != 0) goto atC1555B;
atC15568:
    eax -= memory<u32>(ebp - 0x1C);
atC1556B:
    eax = u32(s32(eax) >> 1);
atC1556D:
    memory<u32>(ebp - 0x20) = eax;
atC15570:
    if (memory<u32>(ebp - 0x5C) != 0) goto atC15679;
    eax = memory<u32>(ebp - 0x14);
    if ((u8(eax) & 0x40u) == 0) goto atC155AC;
    if ((u16(eax) & 0x100u) == 0) goto atC1558F;
    memory<u16>(ebp - 0x3C) = u16(0x2Du);
    goto atC155A5;
atC1558F:
    if ((u8(eax) & 1) == 0) goto atC1559B;
    memory<u16>(ebp - 0x3C) = u16(0x2Bu);
    goto atC155A5;
atC1559B:
    if ((u8(eax) & 2) == 0) goto atC155AC;
    memory<u16>(ebp - 0x3C) = u16(0x20u);
atC155A5:
    memory<u32>(ebp - 0x30) = 1;
atC155AC:
    ebx = memory<u32>(ebp - 0x38);
    esi = memory<u32>(ebp - 0x20);
    ebx -= esi;
    ebx -= memory<u32>(ebp - 0x30);
    if ((memory<u8>(ebp - 0x14) & 0xCu) != 0) goto atC155CE;
    push(c, memory<u32>(ebp - 0x48));
    eax = ebp - 0x2C;
    push(c, ebx);
    push(c, 0x20u);
    enter(c, esp, 0xC14D6Cu, 0xC155CBu);
    esp += 0xCu;
atC155CE:
    push(c, memory<u32>(ebp - 0x30));
    edi = memory<u32>(ebp - 0x48);
    eax = ebp - 0x2C;
    ecx = ebp - 0x3C;
    enter(c, esp, 0xC14D91u, 0xC155DFu);  // write_wstring_00c14d91
    { const u8 result = u8(memory<u8>(ebp - 0x14) & 8); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC155FB;
    if ((memory<u8>(ebp - 0x14) & 4) != 0) goto atC155FB;
    push(c, edi);
    push(c, ebx);
    push(c, 0x30u);
    eax = ebp - 0x2C;
    enter(c, esp, 0xC14D6Cu, 0xC155F8u);
    esp += 0xCu;
atC155FB:
    if (memory<u32>(ebp - 0x34) != 0) goto atC1564F;
    if (s32(esi) <= 0) goto atC1564F;
    edi = memory<u32>(ebp - 0x1C);
    memory<u32>(ebp - 0x28) = esi;
atC1560B:
    --memory<u32>(ebp - 0x28);
    eax = ebp - 0x58;
    push(c, eax);
    eax = memory<u32>(ebp - 0x58);
    push(c, memory<u32>(eax + 0xAC));
    eax = ebp - 0x70;
    push(c, edi);
    push(c, eax);
    enter(c, esp, 0xC27B89u, 0xC15625u);
    esp += 0x10u;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    memory<u32>(ebp - 0x7C) = eax;
    if (less || zero) goto atC15649;
    push(c, memory<u32>(ebp - 0x70));
    eax = memory<u32>(ebp - 0x48);
    esi = ebp - 0x2C;
    enter(c, esp, 0xC14D47u, 0xC1563Du);
    edi += memory<u32>(ebp - 0x7C);
    { const u32 left = memory<u32>(ebp - 0x28), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = pop(c);
    if (!less && !zero) goto atC1560B;
    goto atC1565C;
atC15649:
    memory<u32>(ebp - 0x2C) |= 0xFFFFFFFFu;
    goto atC1565C;
atC1564F:
    ecx = memory<u32>(ebp - 0x1C);
    push(c, esi);
    eax = ebp - 0x2C;
    enter(c, esp, 0xC14D91u, 0xC1565Bu);  // write_wstring_00c14d91
    ecx = pop(c);
atC1565C:
    if (s32(memory<u32>(ebp - 0x2C)) < 0) goto atC15679;
    if ((memory<u8>(ebp - 0x14) & 4) == 0) goto atC15679;
    push(c, memory<u32>(ebp - 0x48));
    eax = ebp - 0x2C;
    push(c, ebx);
    push(c, 0x20u);
    enter(c, esp, 0xC14D6Cu, 0xC15676u);
    esp += 0xCu;
atC15679:
    if (memory<u32>(ebp - 0x64) == 0) goto atC1568C;
    push(c, memory<u32>(ebp - 0x64));
    enter(c, esp, 0xBF9DC8u, 0xC15687u);  // _free_00bf9dc8
    memory<u32>(ebp - 0x64) &= 0;
    ecx = pop(c);
atC1568C:
    edi = memory<u32>(ebp - 0x6C);
    ebx = memory<u32>(ebp - 0x24);
atC15692:
    eax = memory<u16>(edi);
    { const u16 result = u16(u16(eax)); zero = result == 0; }
    memory<u32>(ebp - 0x28) = eax;
    if (zero) goto atC156A4;
    ecx = eax;
    goto atC14EA1;
atC156A4:
    if (memory<u32>(ebp - 0x40) == 0) goto atC156B4;
    if (memory<u32>(ebp - 0x40) != 7) goto atC14E3F;
atC156B4:
    if (memory<u8>(ebp - 0x4C) == 0) goto atC156C1;
    eax = memory<u32>(ebp - 0x50);
    memory<u32>(eax + 0x70) &= 0xFFFFFFFDu;
atC156C1:
    eax = memory<u32>(ebp - 0x2C);
atC156C4:
    ecx = memory<u32>(ebp + 0x3F0);
    edi = pop(c);
    esi = pop(c);
    ecx ^= ebp;
    ebx = pop(c);
    enter(c, esp, 0xBFE120u, 0xC156D4u);  // __security_check_cookie
    ebp += 0x3F4u;
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// C15700 ___ascii_strnicmp
void enter_C15700(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = edi;
    wordC = esi;
    word10 = ebx;
    ecx = arg3;
    ecx |= ecx;
    if (ecx == 0) goto atC1575A;
    esi = arg1;
    edi = arg2;
    setHigh(ebx, 0x41u);
    setLow(ebx, 0x5Au);
    setHigh(edx, 0x20u);
    ecx = ecx;
atC1571C:
    setHigh(eax, memory<u8>(esi));
    { const u8 result = u8(high(eax) | high(eax)); setHigh(eax, result); zero = result == 0; }
    setLow(eax, memory<u8>(edi));
    if (zero) goto atC1574B;
    setLow(eax, u8(eax) | u8(eax));
    if (u8(eax) == 0) goto atC1574B;
    esi += 1;
    edi += 1;
    if (high(eax) < high(ebx)) goto atC15738;
    if (high(eax) > u8(ebx)) goto atC15738;
    setHigh(eax, high(eax) + high(edx));
atC15738:
    if (u8(eax) < high(ebx)) goto atC15742;
    if (u8(eax) > u8(ebx)) goto atC15742;
    setLow(eax, u8(eax) + high(edx));
atC15742:
    { const u8 left = high(eax), right = u8(eax), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atC15751;
    ecx -= 1;
    if (ecx != 0) goto atC1571C;
atC1574B:
    ecx = 0;
    { const u8 left = high(eax), right = u8(eax), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (zero) goto atC1575A;
atC15751:
    ecx = 0xFFFFFFFFu;
    if (carry) goto atC1575A;
    ecx = 0 - ecx;
atC1575A:
    eax = ecx;
    ebx = word10;
    esi = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C16898 BSP_CrtCallCleanupInheritedFrame
void enter_C16898(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    enter(c, entry, eax, 0xC1689Au);
    c.esp = entry + 4; return;
}

// C16B4C BSP_CrtEh3ValidationAccessViolationFilter
void enter_C16B4C(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp;
    const u32 entry = c.esp;
    ecx = memory<u32>(ebp - 0x14);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    ecx = 0;
    setLow(ecx, (eax == 0xC0000005u) ? 1 : 0);
    eax = ecx;
    c.esp = entry + 4; return;
}

// C17639 BSP_Crt_StoreEncodedCriticalSectionInitializer
void enter_C17639(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    eax = arg1;
    memory<u32>(0x109E454u) = eax;
    c.esp = entry + 4; return;
}

// C186A8 _fcloseall
void enter_C186A8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, 0x10u);
    push(c, 0xE03838u);
    enter(c, esp, 0xC07C00u, 0xC186B4u);
    ebx = 0;
    memory<u32>(ebp - 0x1C) = ebx;
    push(c, 1);
    enter(c, esp, 0xC11C21u, 0xC186C0u);
    ecx = pop(c);
    memory<u32>(ebp - 4) = ebx;
    push(c, 3);
    edi = pop(c);
atC186C7:
    memory<u32>(ebp - 0x20) = edi;
    if (s32(edi) >= s32(memory<u32>(0x109FEC0u))) goto atC18729;
    esi = edi;
    esi = esi << 2;
    eax = memory<u32>(0x109EEB8u);
    eax += esi;
    if (memory<u32>(eax) == ebx) goto atC18726;
    eax = memory<u32>(eax);
    if ((memory<u8>(eax + 0xC) & 0x83u) == 0) goto atC186F9;
    push(c, eax);
    enter(c, esp, 0xBF8081u, 0xC186F0u);
    ecx = pop(c);
    if (eax == 0xFFFFFFFFu) goto atC186F9;
    ++memory<u32>(ebp - 0x1C);
atC186F9:
    if (s32(edi) < 20) goto atC18726;
    eax = memory<u32>(0x109EEB8u);
    eax = memory<u32>(esi + eax);
    eax += 0x20u;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2214u), 0xC18710u);
    eax = memory<u32>(0x109EEB8u);
    push(c, memory<u32>(esi + eax));
    enter(c, esp, 0xBF9DC8u, 0xC1871Du);  // _free_00bf9dc8
    ecx = pop(c);
    eax = memory<u32>(0x109EEB8u);
    memory<u32>(esi + eax) = ebx;
atC18726:
    ++edi;
    goto atC186C7;
atC18729:
    memory<u32>(ebp - 4) = 0xFFFFFFFEu;
    enter(c, esp, 0xC1873Eu, 0xC18735u);  // _fcloseall_finally_unlock
    eax = memory<u32>(ebp - 0x1C);
    enter(c, esp, 0xC07C45u, 0xC1873Du);  // __SEH_epilog4
    c.esp = esp + 4; return;
}

// C19260 BSP_CRT_PowSSE2X87Entry
void enter_C19260(Cpu& c) {
    using namespace plain;
    u32 &ebp = c.ebp;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    const u32 aligned = (entry - 0x14) & 0xFFFFFFF0u;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = ebp;
    ebp = (entry - 4);
    std::swap(fpu[0], fpu[1]);
    memory<double>(aligned) = fpu.pop();
    memory<double>(aligned + 8) = fpu.pop();
    enter(c, aligned, 0xC19279u, 0xC19277u);  // CRT_PowSSE2Core
    ebp = word4;
    c.esp = entry + 4; return;
}

// C19DC0 __d_inttype
void enter_C19DC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    wordC = ecx;
    fpu.push(memory<double>(entry + 4));
    word10 = ecx;
    word14 = ecx;
    memory<double>(entry - 0x14) = fpu.pop();
    enter(c, entry - 0x14, 0xBFA52Fu, 0xC19DD2u);  // __fpclass
    { const u8 result = u8(u8(eax) & 0x90u); zero = result == 0; }
    ecx = word14;
    ecx = word10;
    if (!zero) goto atC19E20;
    fpu.push(memory<double>(entry + 4));
    word10 = ecx;
    word14 = ecx;
    memory<double>(entry - 0x14) = fpu.pop();
    enter(c, entry - 0x14, 0xC28548u, 0xC19DE5u);  // __frnd
    fpu.compare(fpu[0], memory<double>(entry + 4)); fpu.drop();
    ecx = word14;
    ecx = word10;
    setWord(eax, fpu.status());
    if (even((high(eax) & 0x44u))) goto atC19E20;
    fpu.push(memory<double>(entry + 4));
    word10 = ecx;
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A280u));
    word14 = ecx;
    memory<double>(entry - 0xC) = fpu.pop();
    fpu.push(memory<double>(entry - 0xC));
    memory<double>(entry - 0x14) = fpu.pop();
    enter(c, entry - 0x14, 0xC28548u, 0xC19E0Au);  // __frnd
    fpu.compare(fpu[0], memory<double>(entry - 0xC)); fpu.drop();
    ecx = word14;
    ecx = word10;
    setWord(eax, fpu.status());
    if (even((high(eax) & 0x44u))) goto atC19E1B;
    word10 = 2;
    eax = word10;
    ebp = word4;
    c.esp = entry + 4; return;
atC19E1B:
    eax = 0;
    ++eax;
    ebp = word4;
    c.esp = entry + 4; return;
atC19E20:
    eax = 0;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C19E24 BSP_CRT_Pow_HandleSpecialOperands
void enter_C19E24(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    const Fpu fpu{c};
    bool zero = false, parity = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    word4 = ebp;
    ebp = (entry - 4);
    fpu.push(0.0);
    word8 = esi;
    fpu.compare(fpu[0], memory<double>(entry + 4));
    edx = 0;
    esi = 0;
    setWord(eax, fpu.status());
    fpu.push(memory<double>(entry + 4));
    if ((high(eax) & 0x41u) != 0) goto atC19E3D;
    fpu[0] = -fpu[0];
atC19E3D:
    eax = 0x7FF00000u;
    { const u32 left = arg4, right = eax, result = u32(left - right); zero = result == 0; }
    ecx = 0xFFF00000u;
    if (!zero) goto atC19E89;
    if (arg3 != edx) goto atC19ED0;
    fpu.push(1.0);
    fpu.compare(fpu[0], fpu[1]);
    setWord(eax, fpu.status());
    if (even((high(eax) & 5))) goto atC19E6D;
    fpu[2] = fpu[0]; fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
atC19E60:
     fpu.drop();
    fpu.push(memory<double>(0xE165A0u));
    goto atC19F4E;
atC19E6D:
    fpu.compare(fpu[0], fpu[1]);
    setWord(eax, fpu.status());
    fpu[1] = fpu[0]; fpu.drop();
    { const u8 result = u8(high(eax) & 0x41u); zero = result == 0; }
    eax = arg5;
    if (!zero) goto atC19E82;
     fpu.drop();
    goto atC19F51;
atC19E82:
    fpu[1] = fpu[0]; fpu.drop();
    goto atC19F51;
atC19E89:
    if (arg4 != ecx) goto atC19ED0;
    if (arg3 != edx) goto atC19ED0;
    fpu.push(1.0);
    fpu.compare(fpu[0], fpu[1]);
    setWord(eax, fpu.status());
    if (even((high(eax) & 5))) goto atC19EA7;
     fpu.drop();
     fpu.drop();
    goto atC19F4E;
atC19EA7:
    fpu[2] = fpu[0]; fpu.drop();
    fpu.compare(fpu[0], fpu[1]); fpu.drop(); fpu.drop();
    setWord(eax, fpu.status());
    { const u8 result = u8(high(eax) & 5); parity = even(result); }
    eax = arg5;
    if (parity) goto atC19EC0;
    fpu.push(memory<double>(0xE165A0u));
    goto atC19F51;
atC19EC0:
    fpu.push(memory<double>(0xE165A8u));
    esi = 0;
    memory<double>(eax) = fpu.pop();
    ++esi;
    goto atC19F5D;
atC19ED0:
    { const u32 left = arg2, right = eax, result = u32(left - right); zero = result == 0; }
     fpu.drop();
    if (!zero) goto atC19EFD;
    if (arg1 != edx) goto atC19F5B;
    fpu.compare(fpu[0], memory<double>(entry + 0xC));
    setWord(eax, fpu.status());
    if (!even((high(eax) & 5))) goto atC19E60;
    fpu.compare(fpu[0], memory<double>(entry + 0xC));
    setWord(eax, fpu.status());
    { const u8 result = u8(high(eax) & 0x41u); zero = result == 0; }
    eax = arg5;
    if (zero) goto atC19F51;
     fpu.drop();
    fpu.push(1.0);
    goto atC19F51;
atC19EFD:
    { const u32 left = arg2, right = ecx, result = u32(left - right); zero = result == 0; }
     fpu.drop();
    if (!zero) goto atC19F5D;
    if (arg1 != edx) goto atC19F5D;
    fpu.push(memory<double>(entry + 0xC));
    wordC = ecx;
    word10 = ecx;
    memory<double>(entry - 0x10) = fpu.pop();
    enter(c, entry - 0x10, 0xC19DC0u, 0xC19F16u);  // __d_inttype
    fpu.push(0.0);
    ecx = word10;
    fpu.compare(fpu[0], memory<double>(entry + 0xC));
    ecx = wordC;
    ecx = eax;
    setWord(eax, fpu.status());
    if (even((high(eax) & 5))) goto atC19F37;
    { const u32 left = ecx, right = 1, result = u32(left - right); zero = result == 0; }
     fpu.drop();
    fpu.push(memory<double>(0xE165A0u));
    if (!zero) goto atC19F4E;
    fpu[0] = -fpu[0];
    goto atC19F4E;
atC19F37:
    fpu.compare(fpu[0], memory<double>(entry + 0xC));
    setWord(eax, fpu.status());
    if ((high(eax) & 0x41u) != 0) goto atC19F55;
    if (ecx != 1) goto atC19F4E;
     fpu.drop();
    fpu.push(memory<double>(0xE165C0u));
atC19F4E:
    eax = arg5;
atC19F51:
    memory<double>(eax) = fpu.pop();
    goto atC19F5D;
atC19F55:
     fpu.drop();
    fpu.push(1.0);
    goto atC19F4E;
atC19F5B:
     fpu.drop();
atC19F5D:
    eax = esi;
    esi = word8;
    ebp = word4;
    c.esp = entry + 4; return;
}

// C28548 __frnd
void enter_C28548(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = ecx;
    word8 = ecx;
    fpu.push(memory<double>(entry + 4));
    fpu[0] = std::nearbyint(fpu[0]);
    memory<double>(entry - 8) = fpu.pop();
    fpu.push(memory<double>(entry - 8));
    ecx = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x00BF55BE, "lanef_plain", "operator_new", enter_BF55BE},
    {0x00BF5879, "lanef_plain", "__Getctype", enter_BF5879},
    {0x00BF65AC, "lanef_plain", "_free", enter_BF65AC},
    {0x00BF65BB, "lanef_plain", "__invoke_watson", enter_BF65BB},
    {0x00BF6802, "lanef_plain", "bad_alloc", enter_BF6802},
    {0x00BF681B, "lanef_plain", "operator_new_00bf681b", enter_BF681B},
    {0x00BF6989, "lanef_plain", "_free_00bf6989", enter_BF6989},
    {0x00BF6AA6, "lanef_plain", "_CallMemberFunction0", enter_BF6AA6},
    {0x00BF704D, "lanef_plain", "LIBCRT_sqrt_worker", enter_BF704D},
    {0x00BF7EB7, "lanef_plain", "___ascii_stricmp", enter_BF7EB7},
    {0x00BF838E, "lanef_plain", "_fopen", enter_BF838E},
    {0x00BF9886, "lanef_plain", "__time64", enter_BF9886},
    {0x00BF9DC8, "lanef_plain", "_free_00bf9dc8", enter_BF9DC8},
    {0x00BF9E1E, "lanef_plain", "LIBCRT_Free_UnlockLock4_00bf9e1e", enter_BF9E1E},
    {0x00BF9F1A, "lanef_plain", "_malloc", enter_BF9F1A},
    {0x00BFA52F, "lanef_plain", "__fpclass", enter_BFA52F},
    {0x00BFB483, "lanef_plain", "LIBCRT_unmatched_00bfb483", enter_BFB483},
    {0x00BFBAB2, "lanef_plain", "__get_osplatform", enter_BFBAB2},
    {0x00BFBB61, "lanef_plain", "__get_winmajor", enter_BFBB61},
    {0x00BFC290, "lanef_plain", "swap", enter_BFC290},
    {0x00BFC2C0, "lanef_plain", "shortsort", enter_BFC2C0},
    {0x00BFCE5E, "lanef_plain", "_flushall", enter_BFCE5E},
    {0x00BFD2C7, "lanef_plain", "_clock", enter_BFD2C7},
    {0x00BFDCEC, "lanef_plain", "LIBCRT_unmatched_00bfdcec", enter_BFDCEC},
    {0x00BFED32, "lanef_plain", "BSP_CRT_X87_ClassifyPowerExponent", enter_BFED32},
    {0x00BFFB50, "lanef_plain", "LIBCRT_MapOsErrorToErrno_00bffb50", enter_BFFB50},
    {0x00BFFB8B, "lanef_plain", "LIBCRT_unmatched_00bffb8b", enter_BFFB8B},
    {0x00C0190B, "lanef_plain", "___addlocaleref", enter_C0190B},
    {0x00C01BAE, "lanef_plain", "_free_locale", enter_C01BAE},
    {0x00C01C3B, "lanef_plain", "_free_locale_finally_unlock", enter_C01C3B},
    {0x00C0392A, "lanef_plain", "__wcsicmp_l", enter_C0392A},
    {0x00C04EF3, "lanef_plain", "BSP_Crt_ClearDebuggerHookState", enter_C04EF3},
    {0x00C04EFB, "lanef_plain", "BSP_CRT_PointerDecodeModuleGate", enter_C04EFB},
    {0x00C04F67, "lanef_plain", "BSP_CRT_EncodePointerCurrentState", enter_C04F67},
    {0x00C04FDE, "lanef_plain", "BSP_CRT_DecodePointerCurrentState", enter_C04FDE},
    {0x00C0504C, "lanef_plain", "BSP_CRT_TlsAllocIgnoringFlsCallback", enter_C0504C},
    {0x00C05070, "lanef_plain", "BSP_CRT_SelectThreadDataGetter", enter_C05070},
    {0x00C055B1, "lanef_plain", "__callnewh", enter_C055B1},
    {0x00C05643, "lanef_plain", "type_info__Name_base", enter_C05643},
    {0x00C05738, "lanef_plain", "type_info__Type_info_dtor", enter_C05738},
    {0x00C057D9, "lanef_plain", "type_info__Name_base_internal", enter_C057D9},
    {0x00C08330, "lanef_plain", "BSP_CRT_X87_DispatchBinaryError", enter_C08330},
    {0x00C08347, "lanef_plain", "__startOneArgErrorHandling", enter_C08347},
    {0x00C08390, "lanef_plain", "BSP_CRT_X87_Exp2Sequence", enter_C08390},
    {0x00C083A5, "lanef_plain", "BSP_CRT_X87_PrepareControlWord", enter_C083A5},
    {0x00C083BC, "lanef_plain", "LIBCRT_unmatched_00c083bc", enter_C083BC},
    {0x00C083D5, "lanef_plain", "__fload_withFB", enter_C083D5},
    {0x00C08418, "lanef_plain", "LIBCRT_unmatched_00c08418", enter_C08418},
    {0x00C0842E, "lanef_plain", "BSP_CRT_X87_RestoreControlTail", enter_C0842E},
    {0x00C0843B, "lanef_plain", "__math_exit", enter_C0843B},
    {0x00C08479, "lanef_plain", "BSP_CRT_X87_FinishResultStatus", enter_C08479},
    {0x00C0917D, "lanef_plain", "_output_p_l_00c0917d", enter_C0917D},
    {0x00C09B2D, "lanef_plain", "_validate_param_reuse_00c09b2d", enter_C09B2D},
    {0x00C09CF7, "lanef_plain", "get_int64_arg_00c09cf7", enter_C09CF7},
    {0x00C09D07, "lanef_plain", "_output_l_variant_00c09d07", enter_C09D07},
    {0x00C0ACB7, "lanef_plain", "__check_float_string_00c0acb7", enter_C0ACB7},
    {0x00C0AD30, "lanef_plain", "_inc_00c0ad30", enter_C0AD30},
    {0x00C0AD53, "lanef_plain", "_whiteout_00c0ad53", enter_C0AD53},
    {0x00C0AD78, "lanef_plain", "_input_l_variant_00c0ad78", enter_C0AD78},
    {0x00C0BA79, "lanef_plain", "_input_l_variant_00c0ba79", enter_C0BA79},
    {0x00C0C7A4, "lanef_plain", "BSP_CrtCopyAligned128Chunks", enter_C0C7A4},
    {0x00C0C82B, "lanef_plain", "__VEC_memcpy", enter_C0C82B},
    {0x00C0C90E, "lanef_plain", "fastzero_I", enter_C0C90E},
    {0x00C0C965, "lanef_plain", "__VEC_memzero", enter_C0C965},
    {0x00C0F0E4, "lanef_plain", "___libm_error_support", enter_C0F0E4},
    {0x00C10440, "lanef_plain", "_woutput_p_l", enter_C10440},
    {0x00C11964, "lanef_plain", "___heap_select", enter_C11964},
    {0x00C11B31, "lanef_plain", "__unlock", enter_C11B31},
    {0x00C11D68, "lanef_plain", "___sbh_free_block", enter_C11D68},
    {0x00C1207C, "lanef_plain", "___sbh_alloc_new_region", enter_C1207C},
    {0x00C1212C, "lanef_plain", "___sbh_alloc_new_group", enter_C1212C},
    {0x00C12968, "lanef_plain", "___sbh_alloc_block", enter_C12968},
    {0x00C12EB0, "lanef_plain", "__set_exp", enter_C12EB0},
    {0x00C12F3E, "lanef_plain", "__sptype", enter_C12F3E},
    {0x00C12F99, "lanef_plain", "LIBCRT_unmatched_00c12f99", enter_C12F99},
    {0x00C13545, "lanef_plain", "__set_errno_from_matherr", enter_C13545},
    {0x00C13890, "lanef_plain", "__statfp", enter_C13890},
    {0x00C1389B, "lanef_plain", "__clrfp", enter_C1389B},
    {0x00C138A7, "lanef_plain", "__ctrlfp", enter_C138A7},
    {0x00C138CE, "lanef_plain", "LIBCRT_unmatched_00c138ce", enter_C138CE},
    {0x00C14DE0, "lanef_plain", "_woutput_s_l", enter_C14DE0},
    {0x00C15700, "lanef_plain", "___ascii_strnicmp", enter_C15700},
    {0x00C16898, "lanef_plain", "BSP_CrtCallCleanupInheritedFrame", enter_C16898},
    {0x00C16B4C, "lanef_plain", "BSP_CrtEh3ValidationAccessViolationFilter", enter_C16B4C},
    {0x00C17639, "lanef_plain", "BSP_Crt_StoreEncodedCriticalSectionInitializer", enter_C17639},
    {0x00C186A8, "lanef_plain", "_fcloseall", enter_C186A8},
    {0x00C19260, "lanef_plain", "BSP_CRT_PowSSE2X87Entry", enter_C19260},
    {0x00C19DC0, "lanef_plain", "__d_inttype", enter_C19DC0},
    {0x00C19E24, "lanef_plain", "BSP_CRT_Pow_HandleSpecialOperands", enter_C19E24},
    {0x00C28548, "lanef_plain", "__frnd", enter_C28548},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::lanef_plain_crt
