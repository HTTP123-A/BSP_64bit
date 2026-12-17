// by hand: fix_rest, 15.12.2026; the judge: proven
#include "hb66de0_calls.h"
#include "../auto/plain_support.h"

namespace game::hb66de0 {
namespace {
// B66DE0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void patch122F4A0_B66DE0(Cpu& c);
// a patch of ours
void patch122F4A0_B66DE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &esi = c.esi;
    const u32 entry = c.esp;
    if (memory<u32>(ebx + 0x28) != 0x51A7B10Cu) goto at122F4B5;
    esi = memory<u32>(ebx + 0x14);
    esi += 0x10u;
    eax = 0x154u;
    c.esp = entry + 4; return;
at122F4B5:
    esi = ebx + 0x14;
    eax = 0x32u;
    c.esp = entry + 4; return;
}
void enter_B66DE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    goto at122F649;
at122F649:
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    word10 = edi;
    ebp = arg1;
    if (memory<u8>(ebp + 0x10) == 0) goto at122F73B;
    ebx = ecx;
    edi = memory<u32>(ebx + 0xC);
    edi += arg2;
    enterPatch(c, entry - 0x10, patch122F4A0_B66DE0, 19068521u /* 0x122F669 */);
    if (edi >= eax) goto at122F73B;
    eax = edi + edi * 2;
    edx = esi + eax * 8;
    ecx = memory<u32>(edx + 0x14);
    eax = 0;
at122F67C:
    if (s32(eax) >= s32(ecx)) goto at122F692;
    if (memory<u32>(edx + eax * 4) == ebp) goto at122F688;
    ++eax;
    goto at122F67C;
at122F688:
    --ecx;
    ebp = memory<u32>(edx + ecx * 4);
    memory<u32>(edx + eax * 4) = ebp;
    memory<u32>(edx + 0x14) = ecx;
at122F692:
    if (memory<u32>(edx + 0x14) != 0) goto at122F73B;
    if (part<u8>(arg3, 0) == 0) goto at122F6C9;
    word14 = edx;
    ecx = memory<u32>(ebx + 4);
    enter(c, entry - 0x14, game::exe::fn::other::fn_A673D0, 19068588u /* 0x122F6AC */);
    edx = arg2;
    { const u32 left = edx, right = eax, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(ebx + 4);
    if (!zero) goto at122F6C3;
    edx = 0xFFFFFFFEu;
    enter(c, entry - 0x14, game::exe::fn::other::fn_A673E0, 19068609u /* 0x122F6C1 */);
    goto at122F6C8;
at122F6C3:
    enter(c, entry - 0x14, game::exe::fn::other::fn_A67430, 19068616u /* 0x122F6C8 */);
at122F6C8:
    edx = word14;
at122F6C9:
    ecx = memory<u32>(ebx + 0x4C4);
    eax = ecx - 1;
    if (edi == eax) goto at122F73B;
    if (edi >= ecx) goto at122F73B;
    eax = ecx + ecx * 2;
    eax = esi + eax * 8 - 0x18;
at122F6E1:
    if (edx >= eax) goto at122F70E;
    ebp = memory<u32>(edx + 0x18);
    memory<u32>(edx) = ebp;
    ebp = memory<u32>(edx + 0x1C);
    memory<u32>(edx + 4) = ebp;
    ebp = memory<u32>(edx + 0x20);
    memory<u32>(edx + 8) = ebp;
    ebp = memory<u32>(edx + 0x24);
    memory<u32>(edx + 0xC) = ebp;
    ebp = memory<u32>(edx + 0x28);
    memory<u32>(edx + 0x10) = ebp;
    ebp = memory<u32>(edx + 0x2C);
    memory<u32>(edx + 0x14) = ebp;
    edx += 0x18u;
    goto at122F6E1;
at122F70E:
    memory<u32>(eax + 0x14) = 0;
    edx = edi + edi * 2;
    edx = esi + edx * 8;
    eax = ecx + ecx * 2;
    eax = esi + eax * 8;
at122F721:
    if (edx >= eax) goto at122F73B;
    ecx = 0;
at122F727:
    if (s32(ecx) >= s32(memory<u32>(edx + 0x14))) goto at122F736;
    ebp = memory<u32>(edx + ecx * 4);
    memory<u32>(ebp + 8) += 0xFFFFFFFFu;
    ++ecx;
    goto at122F727;
at122F736:
    edx += 0x18u;
    goto at122F721;
at122F73B:
    edi = word10;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaStateOwner_ReleaseTrackedObject), "auto_script", "LuaStateOwner_ReleaseTrackedObject", enter_B66DE0},
};
const bool installed = install(rows);
}  // namespace
}
