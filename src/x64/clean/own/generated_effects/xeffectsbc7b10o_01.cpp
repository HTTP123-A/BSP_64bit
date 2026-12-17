// xeffectsbc7b10o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsbc7b10o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xeffectsbc7b10o {
namespace {
// BC7B10
// to be polished: plain form, because: plain form asked for
void enter_BC7B10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    word4 = ecx;
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE4B48));
    part<u16>(arg1, 0) = c.cw;
    eax = part<u16>(arg1, 0);
    eax |= 0xC00u;
    word4 = eax;
    c.cw = part<u16>(word4, 0);
    word4 = fpu.whole(fpu.pop());
    setLow(eax, part<u8>(word4, 0));
    memory<u8>(ecx + 0x30) = u8(u8(eax));
    c.cw = part<u16>(arg1, 0);
    ecx = word4;
    c.esp = entry + 8; return;
}

// BC7FA0
// to be polished: plain form, because: plain form asked for
void enter_BC7FA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    word4 = esi;
    word8 = edi;
    edi = arg1;
    { const u32 left = edi, right = 1, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    esi = ecx;
    if (!less) goto atBC7FB2;
    edi = 1;
atBC7FB2:
    if (s32(memory<u32>(esi + 8)) >= s32(edi)) goto atBC804F;
    eax = edi + edi * 2;
    eax = eax << 4;
    wordC = ebp;
    word10 = eax;
    enter(c, entry - 0x10, game::exe::fn::memory::takeBytes, game::exe::fn::render::BSP_LightningSegmentVector_Reserve + 0x28);  // operator_new
    edx = 0;
    { const u32 left = memory<u32>(esi + 4), right = edx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    ebp = eax;
    if (less || zero) goto atBC803E;
    word10 = ebx;
    ebx = u32(-28);
    ecx = ebp + 0x1C;
    ebx -= ebp;
atBC7FE0:
    eax = ecx - 0x1C;
    if (eax == 0) goto atBC8032;
    eax = ebx + ecx;
    eax += memory<u32>(esi);
    fpu.push(memory<float>(eax));
    memory<float>(ecx - 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(ecx - 0x18) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ecx - 0x14) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(ecx - 0x10) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(ecx - 0xC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(ecx - 8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(ecx - 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(ecx) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(ecx + 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(ecx + 8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(ecx + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(ecx + 0x10) = float(fpu.pop());
atBC8032:
    edx += 1;
    ecx += 0x30u;
    if (s32(edx) < s32(memory<u32>(esi + 4))) goto atBC7FE0;
    ebx = word10;
atBC803E:
    ecx = memory<u32>(esi);
    word10 = ecx;
    enter(c, entry - 0x10, game::exe::fn::crt::free, game::exe::fn::render::BSP_LightningSegmentVector_Reserve + 0xA6);  // _free_00bf6989
    memory<u32>(esi) = ebp;
    memory<u32>(esi + 8) = edi;
    ebp = wordC;
atBC804F:
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ocean::BSP_CloudPuff_SetAlpha), "auto_effects", "CloudPuff_SetAlpha", enter_BC7B10},
    {s32(game::exe::fn::render::BSP_LightningSegmentVector_Reserve), "auto_effects", "LightningSegmentVector_Reserve", enter_BC7FA0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BC7FA0 = &::game::xeffectsbc7b10o::enter_BC7FA0; extern "C" void k3_00BC7FA0(x32::Cpu& c) { k3a_00BC7FA0(c); }   // K3 direct target (batch 6: adapter of this module)
