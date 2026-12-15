// xphysicsc320d0w_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc320d0w_calls.h"
#include "../auto/plain_support.h"

namespace game::xphysicsc320d0w {
namespace {
// C320D0
// to be polished: plain form, because: plain form asked for
void enter_C320D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word404 = memory<u32>(entry - 0x404);
    u32 &word408 = memory<u32>(entry - 0x408), &word40C = memory<u32>(entry - 0x40C), &word410 = memory<u32>(entry - 0x410), &word414 = memory<u32>(entry - 0x414);
    u32 &word418 = memory<u32>(entry - 0x418), &word41C = memory<u32>(entry - 0x41C), &word420 = memory<u32>(entry - 0x420), &word424 = memory<u32>(entry - 0x424);
    u32 &word428 = memory<u32>(entry - 0x428), &word42C = memory<u32>(entry - 0x42C), &word430 = memory<u32>(entry - 0x430), &word434 = memory<u32>(entry - 0x434);
    edx = memory<u32>(0x109E9F8u);
    edx = memory<u32>(edx + 0x10);
    word40C = ebx;
    word410 = ebp;
    word414 = esi;
    esi = ecx;
    { const u32 left = memory<u32>(esi + 0x28), right = 0x10u, result = u32(left - right); carry = left < right; }
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(esi + 0x3C);
    word408 = eax;
    word404 = ecx;
    fpu.push(double(memory<int64_t>(entry - 0x408)));
    word418 = edi;
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A220u));
    fpu.push(double(memory<int64_t>(edx + 0x38)));
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    if (carry) goto atC3210D;
    edi = memory<u32>(esi + 0x14);
    goto atC32110;
atC3210D:
    edi = esi + 0x14;
atC32110:
    memory<double>(entry - 0x420) = fpu.pop();
    word424 = 0;
    word428 = 0x3E8u;
    word42C = ecx;
    word430 = eax;
    enter(c, entry - 0x430, 0xBF7D40u, 0xC32124u);
    word424 = eax;
    eax = memory<u32>(esi + 0x40);
    word428 = eax;
    word42C = edi;
    ecx = entry - 0x400;
    word430 = 0xD79DA4u;  // "%s: Calls:%d Time:%d Perc:%.2f%%%%"
    word434 = ecx;
    enter(c, entry - 0x434, 0x40CFC0u, 0xC32139u);  // Mit_FormatString1024_0040CFC0
    ebx = arg3;
    memory<u32>(ebx) += 0x14u;
    ebp = arg2;
    edx = memory<u32>(ebx);
    ecx = memory<u32>(ebp);
    eax = entry - 0x400;
    word41C = eax;
    enter(c, entry - 0x41C, arg1, 0xC3215Eu);
    edi = memory<u32>(esi + 4);
    ecx = memory<u32>(esi + 8);
    edx = edi;
    eax = edx + ecx * 4;
    if (edi == eax) goto atC3219F;
    ecx = ecx;
atC32170:
    ecx = memory<u32>(ebp);
    eax = arg1;
    word41C = ebx;
    ecx += 0x14u;
    edx = entry - 0x408;
    word420 = edx;
    word408 = ecx;
    ecx = memory<u32>(edi);
    word424 = eax;
    enter(c, entry - 0x424, 0xC320D0u, 0xC3218Fu);  // Dyn_ProfileNode_Report_00C320D0
    ecx = memory<u32>(esi + 8);
    edx = memory<u32>(esi + 4);
    edi += 4;
    eax = edx + ecx * 4;
    if (edi != eax) goto atC32170;
atC3219F:
    edi = word418;
    esi = word414;
    ebp = word410;
    ebx = word40C;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {0xC320D0, "auto_physics", "Dyn_ProfileNode_Report", enter_C320D0},
};
const bool installed = install(rows);
}  // namespace
}
