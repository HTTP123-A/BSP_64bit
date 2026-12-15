// xshared695760o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared695760o_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared695760o {
namespace {
// 695760
// to be polished: plain form, because: plain form asked for
void enter_695760(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC7EA83u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C = ebx;
    word20 = ebp;
    ebp = ecx;
    word24 = esi;
    word28 = edi;
    word18 = ebp;
    memory<u32>(ebp) = 0xCECCC8u;
    word4 = 0;
    enter(c, entry - 0x28, 0x694280u, 0x695796u);  // ObserverLockOwner_Get
    edi = memory<u32>(eax + 4);
    { const u32 result = u32(edi); zero = result == 0; }
    word14 = 0xCE37FCu;
    word10 = edi;
    ebx = 1;
    if (zero) goto at6957B8;
    word2C = edi;
    enter(c, entry - 0x2C, memory<u32>(0xCE2218u), 0x6957B5u);
    memory<u32>(edi + 0x18) += ebx;
at6957B8:
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x28, 0x694280u, 0x6957C1u);  // ObserverLockOwner_Get
    esi = memory<u32>(eax + 4);
    if (esi == 0) goto at6957D2;
    word2C = esi;
    enter(c, entry - 0x2C, memory<u32>(0xCE2218u), 0x6957CFu);
    memory<u32>(esi + 0x18) += ebx;
at6957D2:
    { const u32 result = u32(esi); zero = result == 0; }
    ebx = memory<u32>(ebp + 8);
    if (zero) goto at6957E4;
    memory<u32>(esi + 0x18) += 0xFFFFFFFFu;
    word2C = esi;
    enter(c, entry - 0x2C, memory<u32>(0xCE2210u), 0x6957E4u);
at6957E4:
    if (ebx == 0) goto at6957EF;
    ecx = ebp;
    enter(c, entry - 0x28, 0x6953C0u, 0x6957EFu);  // ObservedEndpoint_DetachAll
at6957EF:
    if (edi == 0) goto at6957FE;
    memory<u32>(edi + 0x18) += 0xFFFFFFFFu;
    word2C = edi;
    enter(c, entry - 0x2C, memory<u32>(0xCE2210u), 0x6957FEu);
at6957FE:
    ebp = memory<u32>(ebp + 4);
    if (ebp == 0) goto at69580E;
    word2C = ebp;
    enter(c, entry - 0x2C, 0xBF6989u, 0x69580Bu);  // _free_00bf6989
at69580E:
    ecx = wordC;
    edi = word28;
    esi = word24;
    ebp = word20;
    ebx = word1C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 695870
// to be polished: plain form, because: plain form asked for
void enter_695870(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC7EAA3u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C = ebx;
    word20 = ebp;
    ebp = ecx;
    word24 = esi;
    word28 = edi;
    word18 = ebp;
    memory<u32>(ebp) = 0xCE3CD4u;
    word4 = 0;
    enter(c, entry - 0x28, 0x694280u, 0x6958A6u);  // ObserverLockOwner_Get
    edi = memory<u32>(eax + 4);
    { const u32 result = u32(edi); zero = result == 0; }
    word14 = 0xCE37FCu;
    word10 = edi;
    ebx = 1;
    if (zero) goto at6958C8;
    word2C = edi;
    enter(c, entry - 0x2C, memory<u32>(0xCE2218u), 0x6958C5u);
    memory<u32>(edi + 0x18) += ebx;
at6958C8:
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x28, 0x694280u, 0x6958D1u);  // ObserverLockOwner_Get
    esi = memory<u32>(eax + 4);
    if (esi == 0) goto at6958E2;
    word2C = esi;
    enter(c, entry - 0x2C, memory<u32>(0xCE2218u), 0x6958DFu);
    memory<u32>(esi + 0x18) += ebx;
at6958E2:
    { const u32 result = u32(esi); zero = result == 0; }
    ebx = memory<u32>(ebp + 8);
    if (zero) goto at6958F4;
    memory<u32>(esi + 0x18) += 0xFFFFFFFFu;
    word2C = esi;
    enter(c, entry - 0x2C, memory<u32>(0xCE2210u), 0x6958F4u);
at6958F4:
    if (ebx == 0) goto at6958FF;
    ecx = ebp;
    enter(c, entry - 0x28, 0x695530u, 0x6958FFu);  // CallbackOwner_DetachAll
at6958FF:
    if (edi == 0) goto at69590E;
    memory<u32>(edi + 0x18) += 0xFFFFFFFFu;
    word2C = edi;
    enter(c, entry - 0x2C, memory<u32>(0xCE2210u), 0x69590Eu);
at69590E:
    ebp = memory<u32>(ebp + 4);
    if (ebp == 0) goto at69591E;
    word2C = ebp;
    enter(c, entry - 0x2C, 0xBF6989u, 0x69591Bu);  // _free_00bf6989
at69591E:
    ecx = wordC;
    edi = word28;
    esi = word24;
    ebp = word20;
    ebx = word1C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x695760, "auto_mixed", "ObserverEndpoint_Destruct", enter_695760},
    {0x695870, "auto_mixed", "CallbackOwner_Destroy", enter_695870},
};
const bool installed = install(rows);
}  // namespace
}
