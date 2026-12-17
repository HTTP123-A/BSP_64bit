// by hand: fix_scene, 15.12.2026; the judge: weak
#include "hadfd70_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hadfd70 {
namespace {
// ADFD70
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_ADFD70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_TerrainTile_ReadU16Block;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = esi;
    word18 = edi;
    word1C = 0x44u;
    edi = ecx;
    enter(c, entry - 0x1C, game::exe::fn::crt::newMemory, game::exe::fn::ocean::BSP_TerrainTile_ReadU16Block + 0x21);  // operator_new_00bf681b
    esi = eax;
    word10 = esi;
    { const u32 result = u32(esi); zero = result == 0; }
    word4 = 0;
    if (zero) goto atADFDC0;
    word1C = 0x21u;
    word20 = 0x21u;
    ecx = esi;
    enter(c, entry - 0x20, game::exe::fn::ocean::BSP_TerrainU16Block_Construct, game::exe::fn::ocean::BSP_TerrainTile_ReadU16Block + 0x41);  // TerrainU16Block_Construct
    memory<u32>(esi) = game::exe::var::rdata::rdata_D5D314;
    memory<u32>(esi + 0xC) = 2;
    goto atADFDC2;
atADFDC0:
    esi = 0;
atADFDC2:
    ecx = arg1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    word1C = ecx;
    ecx = esi;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x1C, edx, game::exe::fn::ocean::BSP_TerrainTile_ReadU16Block + 0x68);
    word1C = esi;
    ecx = edi;
    enter(c, entry - 0x1C, game::exe::fn::ocean::BSP_TerrainTile_SetBlock, game::exe::fn::ocean::BSP_TerrainTile_ReadU16Block + 0x70);  // TerrainTile_SetBlock
    eax = esi + 4;
    word1C = eax;
    enter(c, entry - 0x1C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::BSP_TerrainTile_ReadU16Block + 0x7A);
    if (eax != 0) goto atADFDF6;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, entry - 0x18, eax, game::exe::fn::ocean::BSP_TerrainTile_ReadU16Block + 0x86);
atADFDF6:
    ecx = wordC;
    edi = word18;
    esi = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_TerrainTile_ReadU16Block), "auto_scene", "TerrainTile_ReadU16Block", enter_ADFD70},
};
extern "C" const x32::Fn k3a_00ADFD70 = enter_ADFD70; extern "C" void k3_00ADFD70(x32::Cpu& c) { k3a_00ADFD70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
