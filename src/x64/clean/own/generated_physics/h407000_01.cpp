// by hand: read line by line against the exe, the judge cannot show it (15.12.2026)
#include "h407000_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::h407000 {
namespace {
// 407000
// to be polished: plain form, because: instruction rdtsc
void enter_407000(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool carry = false;
    esp -= 8;
    push(c, esi);
    push(c, edi);
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    push(c, 0x64u);
    edi = edx;
    esi = eax;
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_Sleep), game::exe::fn::app::DYN_ProfileTimer_CalibrateFrequency_00407000 + 0x13);
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    push(c, 0);
    { const u32 left = eax, right = esi, result = u32(left - right); eax = result; carry = left < right; }
    push(c, 0xAu);
    edx = edx - edi - u32(carry);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_BF7DF0, game::exe::fn::app::DYN_ProfileTimer_CalibrateFrequency_00407000 + 0x24);
    memory<u32>(esp + 8) = eax;
    memory<u32>(esp + 0xC) = edx;
    fpu.push(double(memory<int64_t>(esp + 8)));
    edi = pop(c);
    eax = game::exe::var::data::data_109EA44;
    esi = pop(c);
    memory<double>(game::exe::var::data::data_109E9E8) = fpu.pop();
    esp += 8;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::app::DYN_ProfileTimer_CalibrateFrequency_00407000), "auto_physics", "DYN_ProfileTimer_CalibrateFrequency", enter_407000},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00407000 = &::game::h407000::enter_407000; extern "C" void k3_00407000(x32::Cpu& c) { k3a_00407000(c); }   // K3 direct target (batch 6: adapter of this module)
