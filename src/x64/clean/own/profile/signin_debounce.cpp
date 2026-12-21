#include "own/shared/owners.h"
#include "signin_debounce_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka3f3e0b {
namespace {
// A3F3E0
// to be polished: plain form, because: plain form asked for
void enter_A3F3E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 36u;
    push(c, esi);
    esi = ecx;
    if (memory<u8>(esi + 4) == 0) goto atA3F432;
    ecx = owners::timer<u32>();
    eax = esi + 8;
    push(c, eax);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 32);
    edx = esp + 12;
    push(c, edx);
    edx = esp + 32;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::network::BSP_XLiveManager_PollSigninDebounce_Provisional + 39);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_Timestamp_Subtract, game::exe::fn::network::BSP_XLiveManager_PollSigninDebounce_Provisional + 46);  // Timestamp_Subtract
    fpu.push(double(memory<int64_t>(eax)));
    fpu.push(double(memory<int64_t>(eax + 8)));
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(1.0);
    fpu.push(memory<float>(esp + 4));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atA3F432;
    push(c, 1);
    ecx = esi;
    memory<u8>(esi + 4) = u8(0);
    enter(c, esp, game::exe::fn::network::BSP_XLiveManager_RefreshCachedLocalUser_Provisio, game::exe::fn::network::BSP_XLiveManager_PollSigninDebounce_Provisional + 82);  // XLiveManager_RefreshCachedLocalUser_Provisional
atA3F432:
    esi = pop(c);
    esp += 36u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_XLiveManager_PollSigninDebounce_Provisional), "auto_network", "XLiveManager_PollSigninDebounce_Provisional", enter_A3F3E0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A3F3E0 = &::game::xnetworka3f3e0b::enter_A3F3E0; extern "C" void k3_00A3F3E0(x32::Cpu& c) { k3a_00A3F3E0(c); }   // K3 direct target (batch 6: adapter of this module)
