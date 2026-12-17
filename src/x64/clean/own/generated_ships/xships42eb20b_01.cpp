// xships42eb20b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships42eb20b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xships42eb20b {
namespace {
// 42EB20
// to be polished: plain form, because: plain form asked for
void enter_42EB20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, esi);
    esi = memory<u32>(esp + 8);
    push(c, edi);
    edi = ecx;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0xAC);
    push(c, esi);
    enter(c, esp, edx, game::exe::fn::ships::BSP_ShipyardCamera_Setup + 0x13);
    if (esi == 0) goto at42EB5D;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x46u);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::ships::BSP_ShipyardCamera_Setup + 0x22);
    if (u8(eax) == 0) goto at42EB5D;
    esi += 0x730u;
    push(c, esi);
    ecx = edi + 0x2B8;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::ships::BSP_ShipyardCamera_Setup + 0x38);  // Matrix_Copy4x4X87
    edi = pop(c);
    esi = pop(c);
    c.esp = esp + 8; return;
at42EB5D:
    setLow(edx, 0);
    ecx = esi;
    enter(c, esp, game::exe::fn::planes::airBaseOf, game::exe::fn::ships::BSP_ShipyardCamera_Setup + 0x46);  // AirOps_GetBlock
    if (eax == 0) goto at42EB7F;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x18);
    enter(c, esp, eax, game::exe::fn::ships::BSP_ShipyardCamera_Setup + 0x53);
    push(c, eax);
    ecx = edi + 0x2B8;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::ships::BSP_ShipyardCamera_Setup + 0x5F);  // Matrix_Copy4x4X87
at42EB7F:
    edi = pop(c);
    esi = pop(c);
    c.esp = esp + 8; return;
}

// 437BD0
// to be polished: plain form, because: plain form asked for
void enter_437BD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebp;
    ebp = arg1;
    word8 = esi;
    esi = ecx;
    if (s32(ebp) <= s32(memory<u32>(esi + 8))) goto at437BE3;
    wordC = ebp;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_VehicleClassRegistry_ReserveCache, game::exe::fn::vehicleClassRegistry::resizeCache + 0x13);  // VehicleClassRegistry_ReserveCache
at437BE3:
    eax = memory<u32>(esi + 4);
    if (s32(eax) >= s32(ebp)) goto at437C06;
    ebx = ebx;
at437BF0:
    ecx = memory<u32>(esi);
    ecx = ecx + eax * 4;
    if (ecx == 0) goto at437BFF;
    memory<u32>(ecx) = 0;
at437BFF:
    eax += 1;
    if (s32(eax) < s32(ebp)) goto at437BF0;
at437C06:
    if (s32(ebp) >= s32(memory<u32>(esi + 4))) goto at437C46;
    wordC = ebx;
    word10 = edi;
    ecx = ecx;
at437C10:
    memory<u32>(esi + 4) += 0xFFFFFFFFu;
    eax = memory<u32>(esi + 4);
    edx = memory<u32>(esi);
    edi = memory<u32>(edx + eax * 4);
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = edx + eax * 4;
    if (zero) goto at437C3F;
    eax = edi + 4;
    word14 = eax;
    enter(c, entry - 0x14, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::vehicleClassRegistry::resizeCache + 0x5D);
    if (eax != 0) goto at437C39;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x10, eax, game::exe::fn::vehicleClassRegistry::resizeCache + 0x69);
at437C39:
    memory<u32>(ebx) = 0;
at437C3F:
    if (s32(ebp) < s32(memory<u32>(esi + 4))) goto at437C10;
    edi = word10;
    ebx = wordC;
at437C46:
    memory<u32>(esi + 4) = ebp;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::BSP_ShipyardCamera_Setup), "auto_ships", "ShipyardCamera_Setup", enter_42EB20},
    {s32(game::exe::fn::vehicleClassRegistry::resizeCache), "auto_ships", "VehicleClassRegistry_ResizeCache", enter_437BD0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0042EB20 = &::game::xships42eb20b::enter_42EB20; extern "C" void k3_0042EB20(x32::Cpu& c) { k3a_0042EB20(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00437BD0 = &::game::xships42eb20b::enter_437BD0; extern "C" void k3_00437BD0(x32::Cpu& c) { k3a_00437BD0(c); }   // K3 direct target (batch 6: adapter of this module)
