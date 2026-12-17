// xnetworka3f3e0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3f3e0b_calls.h"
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
    esp -= 0x24u;
    push(c, esi);
    esi = ecx;
    if (memory<u8>(esi + 4) == 0) goto atA3F432;
    ecx = memory<u32>(game::exe::var::timer);
    eax = esi + 8;
    push(c, eax);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x20);
    edx = esp + 0xC;
    push(c, edx);
    edx = esp + 0x20;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::network::BSP_XLiveManager_PollSigninDebounce_Provisional + 0x27);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_Timestamp_Subtract, game::exe::fn::network::BSP_XLiveManager_PollSigninDebounce_Provisional + 0x2E);  // Timestamp_Subtract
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
    enter(c, esp, game::exe::fn::network::BSP_XLiveManager_RefreshCachedLocalUser_Provisio, game::exe::fn::network::BSP_XLiveManager_PollSigninDebounce_Provisional + 0x52);  // XLiveManager_RefreshCachedLocalUser_Provisional
atA3F432:
    esi = pop(c);
    esp += 0x24u;
    c.esp = esp + 4; return;
}

// A45840
// to be polished: plain form, because: plain form asked for
void enter_A45840(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    wordC = ebx;
    ebx = arg1;
    word10 = ebp;
    word14 = esi;
    word4 = ecx;
    word18 = edi;
    edi = edx;
    ecx = ebx;
    ecx -= edi;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    esi = eax + eax * 4;
    esi = esi << 4;
    eax = ebx - 0x50;
    esi += edi;
    word1C = eax;
    edx = esi;
    ecx = edi;
    word8 = edi;
    enter(c, entry - 0x1C, game::exe::fn::network::fn_A45240, game::exe::fn::network::fn_A45840 + 0x44);
    { const u32 left = edi, right = esi, result = u32(left - right); carry = left < right; }
    ebp = esi + 0x50;
    if (!carry) goto atA458A3;
    goto atA45890;
atA45890:
    eax = memory<u32>(esi + 0x48);
    ecx = memory<u32>(esi - 8);
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto atA458A3;
    if (!less && !zero) goto atA458A3;
    esi -= 0x50u;
    if (edi < esi) goto atA45890;
atA458A3:
    if (ebp >= ebx) goto atA458C0;
    ecx = memory<u32>(esi + 0x48);
    ebx = ebx;
atA458B0:
    eax = memory<u32>(ebp + 0x48);
    { const u32 left = ecx, right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto atA458C0;
    if (!less && !zero) goto atA458C0;
    ebp += 0x50u;
    if (ebp < ebx) goto atA458B0;
atA458C0:
    edi = ebp;
    ebx = esi;
atA458C4:
    if (edi >= arg1) goto atA458F1;
    ebx = ebx;
atA458D0:
    eax = memory<u32>(edi + 0x48);
    ecx = memory<u32>(esi + 0x48);
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto atA458E8;
    if (!less && !zero) goto atA458F1;
    ecx = ebp;
    edx = edi;
    ebp += 0x50u;
    enter(c, entry - 0x18, game::exe::fn::network::fn_A44920, game::exe::fn::network::fn_A45840 + 0xA8);
atA458E8:
    edi += 0x50u;
    if (edi < arg1) goto atA458D0;
atA458F1:
    edx = word8;
    { const u32 left = ebx, right = edx, result = u32(left - right); carry = left < right; zero = result == 0; }
    if (carry || zero) goto atA45926;
atA45900:
    eax = memory<u32>(esi + 0x48);
    ecx = memory<u32>(ebx - 8);
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto atA4591D;
    if (!less && !zero) goto atA45924;
    esi -= 0x50u;
    edx = ebx - 0x50;
    ecx = esi;
    enter(c, entry - 0x18, game::exe::fn::network::fn_A44920, game::exe::fn::network::fn_A45840 + 0xD9);
    edx = word8;
atA4591D:
    ebx -= 0x50u;
    if (edx < ebx) goto atA45900;
atA45924:
    { const u32 left = ebx, right = edx, result = u32(left - right); zero = result == 0; }
atA45926:
    if (!zero) goto atA45952;
    if (edi == arg1) goto atA4598D;
    if (ebp == edi) goto atA4593B;
    edx = ebp;
    ecx = esi;
    enter(c, entry - 0x18, game::exe::fn::network::fn_A44920, game::exe::fn::network::fn_A45840 + 0xFB);
atA4593B:
    edx = edi;
    ecx = esi;
    ebp += 0x50u;
    esi += 0x50u;
    edi += 0x50u;
    enter(c, entry - 0x18, game::exe::fn::network::fn_A44920, game::exe::fn::network::fn_A45840 + 0x10D);
    goto atA458C4;
atA45952:
    ebx -= 0x50u;
    if (edi != arg1) goto atA4597C;
    esi -= 0x50u;
    if (ebx == esi) goto atA4596B;
    edx = esi;
    ecx = ebx;
    enter(c, entry - 0x18, game::exe::fn::network::fn_A44920, game::exe::fn::network::fn_A45840 + 0x12B);
atA4596B:
    ebp -= 0x50u;
    edx = ebp;
    ecx = esi;
    enter(c, entry - 0x18, game::exe::fn::network::fn_A44920, game::exe::fn::network::fn_A45840 + 0x137);
    goto atA458C4;
atA4597C:
    edx = ebx;
    ecx = edi;
    enter(c, entry - 0x18, game::exe::fn::network::fn_A44920, game::exe::fn::network::fn_A45840 + 0x145);
    edi += 0x50u;
    goto atA458C4;
atA4598D:
    eax = word4;
    edi = word18;
    memory<u32>(eax) = esi;
    esi = word14;
    memory<u32>(eax + 4) = ebp;
    ebp = word10;
    ebx = wordC;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_XLiveManager_PollSigninDebounce_Provisional), "auto_network", "XLiveManager_PollSigninDebounce_Provisional", enter_A3F3E0},
    {s32(game::exe::fn::network::fn_A45840), "auto_network", "sub_A45840", enter_A45840},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A3F3E0 = &::game::xnetworka3f3e0b::enter_A3F3E0; extern "C" void k3_00A3F3E0(x32::Cpu& c) { k3a_00A3F3E0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A45840 = &::game::xnetworka3f3e0b::enter_A45840; extern "C" void k3_00A45840(x32::Cpu& c) { k3a_00A45840(c); }   // K3 direct target (batch 6: adapter of this module)
