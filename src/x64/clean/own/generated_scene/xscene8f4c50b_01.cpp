// xscene8f4c50b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8f4c50b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene8f4c50b {
namespace {
// 8F4C50
// to be polished: plain form, because: plain form asked for
void enter_8F4C50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word10 = ebx;
    word14 = ebp;
    eax = ecx;
    word4 = eax;
    word18 = esi;
    eax += 8;
    word1C = edi;
    wordC = eax;
    word8 = 0x40u;
    ebp = 1;
at8F4C71:
    esi = memory<u32>(eax);
    if (esi == 0) goto at8F4D24;
    goto at8F4C80;
at8F4C80:
    ecx = memory<u32>(esi + 8);
    { const u32 result = u32(ecx); zero = result == 0; }
    ebx = memory<u32>(esi + 0xC);
    if (zero) goto at8F4C98;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    word20 = ebp;
    enter(c, entry - 0x20, edx, game::exe::fn::propertyLibraryMap::clearOwnedBags + 0x41);
    memory<u32>(esi + 8) = 0;
at8F4C98:
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto at8F4CB2;
    eax = memory<u32>(esi);
    word20 = ebp;
    eax += ebp;
    word24 = eax;
    word28 = ecx;
    enter(c, entry - 0x28, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::propertyLibraryMap::clearOwnedBags + 0x5B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::propertyLibraryMap::clearOwnedBags + 0x62);  // SizedStoragePool_ReturnBlock
at8F4CB2:
    word20 = game::exe::var::data::data_E1754C;
    enter(c, entry - 0x20, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::propertyLibraryMap::clearOwnedBags + 0x6D);
    memory<u32>(game::exe::var::data::data_E17564) += ebp;
    edi = memory<u32>(esi + 0x10);
    eax = memory<u32>(game::exe::var::data::data_E17568);
    ecx = memory<u32>(eax + edi * 4);
    esi -= ecx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(esi); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edx = memory<u16>(ecx + 0x580);
    memory<u16>(ecx + edx * 2 + 0x500) = u16(u16(eax));
    memory<u16>(ecx + 0x580) = u16(memory<u16>(ecx + 0x580) + u16(ebp));
    if (edi >= memory<u32>(game::exe::var::data::data_E17574)) goto at8F4D05;
    memory<u32>(game::exe::var::data::data_E17574) = edi;
at8F4D05:
    memory<u32>(game::exe::var::data::data_E17564) -= ebp;
    word20 = game::exe::var::data::data_E1754C;
    enter(c, entry - 0x20, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::propertyLibraryMap::clearOwnedBags + 0xC6);
    { const u32 result = u32(ebx); zero = result == 0; }
    esi = ebx;
    if (!zero) goto at8F4C80;
    eax = wordC;
at8F4D24:
    memory<u32>(eax) = 0;
    eax += 4;
    { const u32 left = word8, right = ebp, result = u32(left - right); word8 = result; zero = result == 0; }
    wordC = eax;
    if (!zero) goto at8F4C71;
    eax = word4;
    edi = word1C;
    esi = word18;
    ebp = word14;
    memory<u32>(eax + 4) = 0;
    ebx = word10;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::propertyLibraryMap::clearOwnedBags), "auto_scene", "PropertyLibraryMap_ClearOwnedBags", enter_8F4C50},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_008F4C50 = &::game::xscene8f4c50b::enter_8F4C50; extern "C" void k3_008F4C50(x32::Cpu& c) { k3a_008F4C50(c); }   // K3 direct target (batch 6: adapter of this module)
