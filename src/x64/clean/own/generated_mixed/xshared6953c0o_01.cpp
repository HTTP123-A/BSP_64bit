// xshared6953c0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6953c0o_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared6953c0o {
namespace {
// 6953C0
// to be polished: plain form, because: plain form asked for
void enter_6953C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::other::EHHandler_00c7ea20;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word30 = esi;
    word34 = edi;
    word2C = ecx;
    enter(c, entry - 0x34, game::exe::fn::shared::lockOfLinks, game::exe::fn::other::BSP_ObservedEndpoint_DetachAll + 0x23);  // ObserverLockOwner_Get
    esi = memory<u32>(eax + 4);
    { const u32 result = u32(esi); zero = result == 0; }
    word24 = esi;
    word20 = game::exe::var::rdata::rdata_CE37FC;
    word1C = esi;
    if (zero) goto at695405;
    word38 = esi;
    enter(c, entry - 0x38, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::other::BSP_ObservedEndpoint_DetachAll + 0x41);
    memory<u32>(esi + 0x18) += 1;
at695405:
    word38 = ebx;
    word3C = ebp;
    ebx = memory<u32>(game::exe::var::shared::telling);
    esi = memory<u32>(ebx + 4);
    word28 = ebx;
    ebx += 8;
    { const u32 left = esi, right = memory<u32>(ebx), result = u32(left - right); carry = left < right; zero = result == 0; }
    word4 = 0;
    if (carry || zero) goto at695430;
    enter(c, entry - 0x3C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_ObservedEndpoint_DetachAll + 0x68);  // LIBCRT_unmatched_00bf6713
    goto at695430;
at695430:
    ebp = memory<u32>(game::exe::var::shared::telling);
    edi = memory<u32>(ebp + 8);
    if (memory<u32>(ebp + 4) <= edi) goto at695443;
    enter(c, entry - 0x3C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_ObservedEndpoint_DetachAll + 0x83);  // LIBCRT_unmatched_00bf6713
at695443:
    if (word28 == ebp) goto at69544E;
    enter(c, entry - 0x3C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_ObservedEndpoint_DetachAll + 0x8E);  // LIBCRT_unmatched_00bf6713
at69544E:
    if (esi == edi) goto at695487;
    if (esi < memory<u32>(ebx)) goto at69545B;
    enter(c, entry - 0x3C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_ObservedEndpoint_DetachAll + 0x9B);  // LIBCRT_unmatched_00bf6713
at69545B:
    eax = memory<u32>(esi);
    if (eax == 0) goto at695479;
    ecx = word2C;
    if (memory<u32>(eax + 4) != ecx) goto at695479;
    if (esi < memory<u32>(ebx)) goto at695473;
    enter(c, entry - 0x3C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_ObservedEndpoint_DetachAll + 0xB3);  // LIBCRT_unmatched_00bf6713
at695473:
    memory<u32>(esi) = 0;
at695479:
    if (esi < memory<u32>(ebx)) goto at695482;
    enter(c, entry - 0x3C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_ObservedEndpoint_DetachAll + 0xC2);  // LIBCRT_unmatched_00bf6713
at695482:
    esi += 4;
    goto at695430;
at695487:
    esi = 0;
    word18 = esi;
    word14 = esi;
    word10 = esi;
    edx = word2C;
    edx += 4;
    ecx = entry - 0x18;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_ObserverEdgeArray_ExchangeContents, game::exe::fn::other::BSP_ObservedEndpoint_DetachAll + 0xEA);  // ObserverEdgeArray_ExchangeContents
    edi = word18;
    edx = word14;
    ebp = edi + edx * 4;
    if (edi == ebp) goto at6954F3;
at6954C0:
    esi = memory<u32>(edi);
    ecx = memory<u32>(esi + 4);
    ebx = memory<u32>(esi + 8);
    ecx += 4;
    edx = esi;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_ObserverEdgeArray_Erase, game::exe::fn::other::BSP_ObservedEndpoint_DetachAll + 0x112);  // ObserverEdgeArray_Erase
    ecx = ebx + 4;
    edx = esi;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_ObserverEdgeArray_Erase, game::exe::fn::other::BSP_ObservedEndpoint_DetachAll + 0x11C);  // ObserverEdgeArray_Erase
    eax = memory<u32>(esi);
    edx = memory<u32>(eax);
    word40 = 1;
    ecx = esi;
    enter(c, entry - 0x40, edx, game::exe::fn::other::BSP_ObservedEndpoint_DetachAll + 0x126);
    edi += 4;
    if (edi != ebp) goto at6954C0;
    edi = word18;
    esi = 0;
at6954F3:
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    ebp = word3C;
    ebx = word38;
    if (zero) goto at695502;
    word38 = edi;
    enter(c, entry - 0x38, game::exe::fn::crt::free, game::exe::fn::other::BSP_ObservedEndpoint_DetachAll + 0x13F);  // _free_00bf6989
at695502:
    eax = word24;
    edi = word34;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    esi = word30;
    if (zero) goto at695517;
    memory<u32>(eax + 0x18) += 0xFFFFFFFFu;
    word30 = eax;
    enter(c, entry - 0x30, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::other::BSP_ObservedEndpoint_DetachAll + 0x157);
at695517:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_ObservedEndpoint_DetachAll), "auto_mixed", "ObservedEndpoint_DetachAll", enter_6953C0},
};
const bool installed = install(rows);
}  // namespace
}
