// xshared695760o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared695760o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    word8 = game::exe::fn::other::EHHandler_00c7ea83;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C = ebx;
    word20 = ebp;
    ebp = ecx;
    word24 = esi;
    word28 = edi;
    word18 = ebp;
    memory<u32>(ebp) = game::exe::vtable::ObserversWatched;
    word4 = 0;
    enter(c, entry - 0x28, game::exe::fn::shared::lockOfLinks, game::exe::fn::observerEndpoint::destruct + 0x36);  // ObserverLockOwner_Get
    edi = memory<u32>(eax + 4);
    { const u32 result = u32(edi); zero = result == 0; }
    word14 = game::exe::var::rdata::rdata_CE37FC;
    word10 = edi;
    ebx = 1;
    if (zero) goto at6957B8;
    word2C = edi;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::observerEndpoint::destruct + 0x55);
    memory<u32>(edi + 0x18) += ebx;
at6957B8:
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x28, game::exe::fn::shared::lockOfLinks, game::exe::fn::observerEndpoint::destruct + 0x61);  // ObserverLockOwner_Get
    esi = memory<u32>(eax + 4);
    if (esi == 0) goto at6957D2;
    word2C = esi;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::observerEndpoint::destruct + 0x6F);
    memory<u32>(esi + 0x18) += ebx;
at6957D2:
    { const u32 result = u32(esi); zero = result == 0; }
    ebx = memory<u32>(ebp + 8);
    if (zero) goto at6957E4;
    memory<u32>(esi + 0x18) += 0xFFFFFFFFu;
    word2C = esi;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::observerEndpoint::destruct + 0x84);
at6957E4:
    if (ebx == 0) goto at6957EF;
    ecx = ebp;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_ObservedEndpoint_DetachAll, game::exe::fn::observerEndpoint::destruct + 0x8F);  // ObservedEndpoint_DetachAll
at6957EF:
    if (edi == 0) goto at6957FE;
    memory<u32>(edi + 0x18) += 0xFFFFFFFFu;
    word2C = edi;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::observerEndpoint::destruct + 0x9E);
at6957FE:
    ebp = memory<u32>(ebp + 4);
    if (ebp == 0) goto at69580E;
    word2C = ebp;
    enter(c, entry - 0x2C, game::exe::fn::crt::free, game::exe::fn::observerEndpoint::destruct + 0xAB);  // _free_00bf6989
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
    word8 = game::exe::fn::eh::end;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C = ebx;
    word20 = ebp;
    ebp = ecx;
    word24 = esi;
    word28 = edi;
    word18 = ebp;
    memory<u32>(ebp) = game::exe::vtable::Observer;
    word4 = 0;
    enter(c, entry - 0x28, game::exe::fn::shared::lockOfLinks, game::exe::fn::observer::end + 0x36);  // ObserverLockOwner_Get
    edi = memory<u32>(eax + 4);
    { const u32 result = u32(edi); zero = result == 0; }
    word14 = game::exe::var::rdata::rdata_CE37FC;
    word10 = edi;
    ebx = 1;
    if (zero) goto at6958C8;
    word2C = edi;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::observer::end + 0x55);
    memory<u32>(edi + 0x18) += ebx;
at6958C8:
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x28, game::exe::fn::shared::lockOfLinks, game::exe::fn::observer::end + 0x61);  // ObserverLockOwner_Get
    esi = memory<u32>(eax + 4);
    if (esi == 0) goto at6958E2;
    word2C = esi;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::observer::end + 0x6F);
    memory<u32>(esi + 0x18) += ebx;
at6958E2:
    { const u32 result = u32(esi); zero = result == 0; }
    ebx = memory<u32>(ebp + 8);
    if (zero) goto at6958F4;
    memory<u32>(esi + 0x18) += 0xFFFFFFFFu;
    word2C = esi;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::observer::end + 0x84);
at6958F4:
    if (ebx == 0) goto at6958FF;
    ecx = ebp;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_CallbackOwner_DetachAll, game::exe::fn::observer::end + 0x8F);  // CallbackOwner_DetachAll
at6958FF:
    if (edi == 0) goto at69590E;
    memory<u32>(edi + 0x18) += 0xFFFFFFFFu;
    word2C = edi;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::observer::end + 0x9E);
at69590E:
    ebp = memory<u32>(ebp + 4);
    if (ebp == 0) goto at69591E;
    word2C = ebp;
    enter(c, entry - 0x2C, game::exe::fn::crt::free, game::exe::fn::observer::end + 0xAB);  // _free_00bf6989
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
    {s32(game::exe::fn::observerEndpoint::destruct), "auto_mixed", "ObserverEndpoint_Destruct", enter_695760},
    {s32(game::exe::fn::observer::end), "auto_mixed", "CallbackOwner_Destroy", enter_695870},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00695760 = &::game::xshared695760o::enter_695760; extern "C" void k3_00695760(x32::Cpu& c) { k3a_00695760(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00695870 = &::game::xshared695760o::enter_695870; extern "C" void k3_00695870(x32::Cpu& c) { k3a_00695870(c); }   // K3 direct target (batch 6: adapter of this module)
