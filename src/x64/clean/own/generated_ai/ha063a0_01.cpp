// by hand: fix_network, 15.12.2026; the judge: proven
#include "ha063a0_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ha063a0 {
namespace {
// A063A0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_A063A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word10 = esi;
    esi = ecx;
    { const u32 left = memory<u32>(esi + 8), right = 0, result = u32(left - right); zero = result == 0; }
    word14 = edi;
    if (!zero) goto atA063CE;
    eax = arg4;
    ecx = memory<u32>(esi + 4);
    edi = arg1;
    word18 = eax;
    word1C = ecx;
    word20 = 1;
    word24 = edi;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::other::fn_A050A0, game::exe::fn::AI::fn_A063A0 + 0x24);
    eax = edi;
    edi = word14;
    esi = word10;
    c.esp = entry + 0x14; return;
atA063CE:
    edx = memory<u32>(esi + 4);
    edi = memory<u32>(edx);
    word18 = ebp;
    ebp = arg2;
    if (ebp == 0) goto atA063E0;
    if (ebp == esi) goto atA063E5;
atA063E0:
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::AI::fn_A063A0 + 0x45);  // LIBCRT_unmatched_00bf6713
atA063E5:
    word1C = ebx;
    ebx = arg3;
    if (ebx != edi) goto atA06422;
    edi = arg4;
    eax = ebx + 0xC;
    word20 = eax;
    word24 = edi;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_AiKey4_Less, game::exe::fn::AI::fn_A063A0 + 0x5E);  // AiKey4_Less
    if (u8(eax) == 0) goto atA0656F;
    word20 = edi;
    edi = arg1;
    word24 = ebx;
    word28 = 1;
    word2C = edi;
    ecx = esi;
    enter(c, entry - 0x2C, game::exe::fn::other::fn_A050A0, game::exe::fn::AI::fn_A063A0 + 0x76);
    ebx = word1C;
    ebp = word18;
    eax = edi;
    edi = word14;
    esi = word10;
    c.esp = entry + 0x14; return;
atA06422:
    { const u32 result = u32(ebp); zero = result == 0; }
    edi = memory<u32>(esi + 4);
    if (zero) goto atA0642D;
    if (ebp == esi) goto atA06432;
atA0642D:
    enter(c, entry - 0x1C, game::exe::fn::crt::invalidParameter, game::exe::fn::AI::fn_A063A0 + 0x92);  // LIBCRT_unmatched_00bf6713
atA06432:
    { const u32 left = ebx, right = edi, result = u32(left - right); zero = result == 0; }
    edi = arg4;
    if (!zero) goto atA06470;
    ecx = memory<u32>(esi + 4);
    ebx = memory<u32>(ecx + 8);
    word20 = edi;
    edx = ebx + 0xC;
    word24 = edx;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_AiKey4_Less, game::exe::fn::AI::fn_A063A0 + 0xAC);  // AiKey4_Less
    if (u8(eax) == 0) goto atA0656F;
    word20 = edi;
    edi = arg1;
    word24 = ebx;
    word28 = 0;
    word2C = edi;
    ecx = esi;
    enter(c, entry - 0x2C, game::exe::fn::other::fn_A050A0, game::exe::fn::AI::fn_A063A0 + 0xC4);
    ebx = word1C;
    ebp = word18;
    eax = edi;
    edi = word14;
    esi = word10;
    c.esp = entry + 0x14; return;
atA06470:
    eax = ebx + 0xC;
    word20 = eax;
    word24 = edi;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_AiKey4_Less, game::exe::fn::AI::fn_A063A0 + 0xDC);  // AiKey4_Less
    if (u8(eax) == 0) goto atA064E3;
    ecx = entry + 8;
    arg2 = ebp;
    arg3 = ebx;
    enter(c, entry - 0x1C, game::exe::fn::other::fn_9FF140, game::exe::fn::AI::fn_A063A0 + 0xF1);
    eax = arg3;
    word20 = edi;
    eax += 0xCu;
    word24 = eax;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_AiKey4_Less, game::exe::fn::AI::fn_A063A0 + 0x101);  // AiKey4_Less
    if (u8(eax) == 0) goto atA064E3;
    eax = arg3;
    ecx = memory<u32>(eax + 8);
    { const u8 left = memory<u8>(ecx + 0x21), right = 0, result = u8(left - right); zero = result == 0; }
    word20 = edi;
    edi = arg1;
    ecx = esi;
    if (zero) goto atA064CE;
    word24 = eax;
    word28 = 0;
    word2C = edi;
    enter(c, entry - 0x2C, game::exe::fn::other::fn_A050A0, game::exe::fn::AI::fn_A063A0 + 0x122);
    ebx = word1C;
    ebp = word18;
    eax = edi;
    edi = word14;
    esi = word10;
    c.esp = entry + 0x14; return;
atA064CE:
    word24 = ebx;
    word28 = 1;
    word2C = edi;
    enter(c, entry - 0x2C, game::exe::fn::other::fn_A050A0, game::exe::fn::AI::fn_A063A0 + 0x137);
    ebx = word1C;
    ebp = word18;
    eax = edi;
    edi = word14;
    esi = word10;
    c.esp = entry + 0x14; return;
atA064E3:
    word20 = edi;
    eax = ebx + 0xC;
    word24 = eax;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_AiKey4_Less, game::exe::fn::AI::fn_A063A0 + 0x14F);  // AiKey4_Less
    if (u8(eax) == 0) goto atA0656F;
    edx = memory<u32>(esi + 4);
    ecx = entry + 8;
    arg2 = ebp;
    arg3 = ebx;
    word8 = edx;
    wordC = esi;
    enter(c, entry - 0x1C, game::exe::fn::other::fn_9FEF90, game::exe::fn::AI::fn_A063A0 + 0x16F);
    eax = entry - 0xC;
    word20 = eax;
    ecx = entry + 8;
    enter(c, entry - 0x20, game::exe::fn::other::fn_9FEC90, game::exe::fn::AI::fn_A063A0 + 0x17D);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ebp = arg3;
    if (!zero) goto atA06535;
    ecx = ebp + 0xC;
    word20 = ecx;
    word24 = edi;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_AiKey4_Less, game::exe::fn::AI::fn_A063A0 + 0x191);  // AiKey4_Less
    if (u8(eax) == 0) goto atA0656F;
atA06535:
    edx = memory<u32>(ebx + 8);
    { const u8 left = memory<u8>(edx + 0x21), right = 0, result = u8(left - right); zero = result == 0; }
    word20 = edi;
    edi = arg1;
    ecx = esi;
    if (zero) goto atA0655A;
    word24 = ebx;
    word28 = 0;
    word2C = edi;
    enter(c, entry - 0x2C, game::exe::fn::other::fn_A050A0, game::exe::fn::AI::fn_A063A0 + 0x1AE);
    ebx = word1C;
    ebp = word18;
    eax = edi;
    edi = word14;
    esi = word10;
    c.esp = entry + 0x14; return;
atA0655A:
    word24 = ebp;
    word28 = 1;
    word2C = edi;
    enter(c, entry - 0x2C, game::exe::fn::other::fn_A050A0, game::exe::fn::AI::fn_A063A0 + 0x1C3);
    ebx = word1C;
    ebp = word18;
    eax = edi;
    edi = word14;
    esi = word10;
    c.esp = entry + 0x14; return;
atA0656F:
    word20 = edi;
    eax = entry - 0xC;
    word24 = eax;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::AI::fn_A05870, game::exe::fn::AI::fn_A063A0 + 0x1DC);
    edx = memory<u32>(eax);
    ecx = arg1;
    ebx = word1C;
    ebp = word18;
    memory<u32>(ecx) = edx;
    eax = memory<u32>(eax + 4);
    edi = word14;
    memory<u32>(ecx + 4) = eax;
    eax = ecx;
    esi = word10;
    c.esp = entry + 0x14; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::AI::fn_A063A0), "auto_ai", "function_A063A0", enter_A063A0},
};
extern "C" const x32::Fn k3a_00A063A0 = enter_A063A0; extern "C" void k3_00A063A0(x32::Cpu& c) { k3a_00A063A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
