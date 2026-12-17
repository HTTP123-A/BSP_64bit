// by hand: read line by line against the exe, the judge cannot show it (15.12.2026)
#include "h98c940_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::h98c940 {
namespace {
// 98C940
// to be polished: plain form, because: instruction rdtsc
void enter_98C940(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    esp -= 0x28u;
    push(c, esi);
    eax = esp + 0x14;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_QueryPerformanceFrequency), game::exe::fn::app::BSP_HardwareInfo_MeasureCpuClock + 0xF);
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    memory<u32>(esp + 0x24) = eax;
    memory<u32>(esp + 0x28) = edx;
    esi = memory<u32>(game::exe::var::import::kernel32_QueryPerformanceCounter);
    ecx = esp + 4;
    push(c, ecx);
    enter(c, esp, esi, game::exe::fn::app::BSP_HardwareInfo_MeasureCpuClock + 0x26);
    edx = memory<u32>(esp + 0x14);
    { const u32 left = memory<u32>(esp + 4), right = edx, result = u32(left + right); memory<u32>(esp + 4) = result; carry = result < left; }
    eax = memory<u32>(esp + 0x18);
    memory<u32>(esp + 8) = memory<u32>(esp + 8) + eax + u32(carry);
at98C976:
    ecx = esp + 0xC;
    push(c, ecx);
    enter(c, esp, esi, game::exe::fn::app::BSP_HardwareInfo_MeasureCpuClock + 0x3D);
    edx = memory<u32>(esp + 0x10);
    { const u32 left = edx, right = memory<u32>(esp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    if (carry) goto at98C976;
    if (!carry && !zero) goto at98C993;
    eax = memory<u32>(esp + 0xC);
    if (eax < memory<u32>(esp + 4)) goto at98C976;
at98C993:
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    memory<u32>(esp + 0x1C) = eax;
    memory<u32>(esp + 0x20) = edx;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = memory<u32>(esp + 0x24), result = u32(left - right); eax = result; carry = left < right; }
    ecx = memory<u32>(esp + 0x20);
    ecx = ecx - memory<u32>(esp + 0x28) - u32(carry);
    esi = pop(c);
    eax = x32::shrd(eax, ecx, 20);
    ecx = ecx >> 20;
    esp += 0x28u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::app::BSP_HardwareInfo_MeasureCpuClock), "auto_menu", "HardwareInfo_MeasureCpuClock", enter_98C940},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0098C940 = &::game::h98c940::enter_98C940; extern "C" void k3_0098C940(x32::Cpu& c) { k3a_0098C940(c); }   // K3 direct target (batch 6: adapter of this module)
