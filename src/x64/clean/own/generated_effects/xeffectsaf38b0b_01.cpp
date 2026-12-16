// xeffectsaf38b0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsaf38b0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xeffectsaf38b0b {
namespace {
// AF38B0
// to be polished: plain form, because: plain form asked for
void enter_AF38B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word104 = memory<u32>(entry - 0x104), &word108 = memory<u32>(entry - 0x108), &word10C = memory<u32>(entry - 0x10C), &word110 = memory<u32>(entry - 0x110);
    u32 &word114 = memory<u32>(entry - 0x114), &word118 = memory<u32>(entry - 0x118), &word11C = memory<u32>(entry - 0x11C);
    word108 = ebp;
    word10C = esi;
    eax = edx;
    word110 = edi;
    esi = ecx;
    word104 = 0;
    ebp = 0;
    edi = eax + 1;
    ebx = ebx;
atAF38D0:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atAF38D0;
    eax -= edi;
    eax += 0xFFFFFFFFu;
    if (s32(eax) <= 0) goto atAF38F3;
atAF38E2:
    if (memory<u8>(eax + edx) == 0x2Eu) goto atAF38F1;
    eax -= 1;
    if (s32(eax) > 0) goto atAF38E2;
    goto atAF38F3;
atAF38F1:
    ebp = eax;
atAF38F3:
    eax = edx + ebp;
    edx = entry - 0x100;
    edx -= eax;
atAF3900:
    setLow(ecx, memory<u8>(eax));
    memory<u8>(edx + eax) = u8(u8(ecx));
    eax += 1;
    if (u8(ecx) != 0) goto atAF3900;
    eax = entry - 0x100;
    memory<u32>(esi) = 0;
    memory<u32>(esi + 4) = 0;
    edx = eax + 1;
atAF3920:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atAF3920;
    eax -= edx;
    word114 = 1;
    word118 = eax;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_ParticleTexture_ConstructExtension + 0x85);  // NativeString_Resize
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto atAF3950;
    ecx = memory<u32>(esi);
    ecx += 1;
    word114 = ecx;
    edx = entry - 0x100;
    word118 = edx;
    word11C = eax;
    enter(c, entry - 0x11C, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_ParticleTexture_ConstructExtension + 0x9D);  // _memcpy
atAF3950:
    edi = word110;
    eax = esi;
    esi = word10C;
    ebp = word108;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_ParticleTexture_ConstructExtension), "auto_effects", "ParticleTexture_ConstructExtension", enter_AF38B0},
};
const bool installed = install(rows);
}  // namespace
}
