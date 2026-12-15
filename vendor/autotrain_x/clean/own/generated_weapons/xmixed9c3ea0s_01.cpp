// xmixed9c3ea0s_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmixed9c3ea0s_calls.h"
#include "../auto/plain_support.h"

namespace game::xmixed9c3ea0s {
namespace {
// 9C3EA0
// to be polished: plain form, because: plain form asked for
void enter_9C3EA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCAFA3Bu;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = ebp;
    word18 = esi;
    esi = ecx;
    word1C = edi;
    word10 = esi;
    enter(c, entry - 0x1C, 0x42E740u, 0x9C3EC4u);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x4D8));
    edi = arg1;
    word20 = ecx;
    part<float>(word20, 0) = float(fpu.pop());
    word24 = edi;
    ecx = esi;
    enter(c, entry - 0x24, 0x9F9CE0u, 0x9C3EDAu);  // BotApproach_ConstructSpeedReference
    eax = arg2;
    word20 = eax;
    ecx = esi + 0x30;
    memory<u32>(esi) = 0xD20C48u;
    memory<u32>(esi + 0x2C) = 0;
    enter(c, entry - 0x20, 0x9FB200u, 0x9C3EF4u);  // BotApproachTargetRef_Construct
    ecx = memory<u32>(esi + 8);
    fpu.push(memory<float>(ecx + 0x188));
    eax = memory<u32>(esi + 0x14);
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCEFFB0u));
    ecx = 1;
    word4 = 0;
    memory<float>(esi + 0xA4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    part<float>(word24, 0) = float(fpu.pop());
    enter(c, entry - 0x24, 0xBD2F10u, 0x9C3F2Eu);  // Random_UniformFloatRange
    memory<float>(esi + 0xA8) = float(fpu.pop());
    enter(c, entry - 0x1C, 0x42E740u, 0x9C3F39u);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x4CC));
    memory<float>(esi + 0xAC) = float(fpu.pop());
    enter(c, entry - 0x1C, 0x42E740u, 0x9C3F4Au);  // GameTuning_GetSingleton
    ebp = eax;
    enter(c, entry - 0x1C, 0x42E740u, 0x9C3F51u);  // GameTuning_GetSingleton
    fpu.push(memory<float>(ebp + 0x4D0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0x4CC));
    ebp = memory<u32>(esi + 8);
    ecx = 1;
    memory<float>(esi + 0xB0) = float(fpu.pop());
    fpu.push(memory<float>(0xCE74F8u));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(memory<float>(0xCE3D30u));
    part<float>(word24, 0) = float(fpu.pop());
    enter(c, entry - 0x24, 0xBD2F10u, 0x9C3F86u);  // Random_UniformFloatRange
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 0x268));
    ebp = memory<u32>(esi + 8);
    ecx = 1;
    memory<float>(esi + 0xB4) = float(fpu.pop());
    fpu.push(memory<float>(0xCF4848u));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(memory<float>(0xD06BB4u));
    part<float>(word24, 0) = float(fpu.pop());
    enter(c, entry - 0x24, 0xBD2F10u, 0x9C3FB5u);  // Random_UniformFloatRange
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 0x268));
    x0 = {};
    memory<u32>(esi + 0xC0) = x0.u[0];
    { const u32 bits = memory<u32>(0xCFDEB0u); x0 = {}; x0.u[0] = bits; }
    part<float>(arg1, 0) = float(fpu.pop());
    memory<u32>(esi + 0xC4) = x0.u[0];
    fpu.push(part<float>(arg1, 0));
    memory<u32>(esi + 0xCC) = 0xFFu;
    memory<float>(esi + 0xB8) = float(fpu[0]);
    memory<u8>(esi + 0xD0) = u8(0);
    memory<float>(esi + 0xBC) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xA8));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xAC));
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A280u));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF8850u));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C403F;
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    goto at9C4045;
at9C403F:
    { const u32 bits = arg2; x0 = {}; x0.u[0] = bits; }
at9C4045:
    memory<u32>(esi + 0xD4) = x0.u[0];
    if (memory<u8>(edi + 0xC8) != 0) goto at9C405D;
    ecx = edi;
    enter(c, entry - 0x1C, 0x414DB0u, 0x9C405Du);  // EntityPose_RefreshWorld
at9C405D:
    fpu.push(memory<float>(edi + 0xFC));
    ecx = esi;
    memory<float>(esi + 0xD8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    memory<float>(esi + 0xDC) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    memory<float>(esi + 0xE0) = float(fpu.pop());
    enter(c, entry - 0x1C, 0x9C3DA0u, 0x9C4088u);  // BotTaskDiveBombApproach_RedrawAimError
    ecx = wordC;
    edi = word1C;
    eax = esi;
    esi = word18;
    ebp = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {0x9C3EA0, "auto_weapons", "DiveBombApproach_Construct", enter_9C3EA0},
};
const bool installed = install(rows);
}  // namespace
}
