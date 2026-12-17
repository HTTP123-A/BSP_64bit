// xai955a40o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai955a40o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai955a40o {
namespace {
// 955A40
// to be polished: plain form, because: plain form asked for
void enter_955A40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const Fpu fpu{c};
    bool carry = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ecx;
    fpu.push(part<float>(arg1, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3938));
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); }
    if (carry) goto at955A69;
    fpu[2] = fpu[0]; fpu.drop();
     fpu.drop();
     fpu.drop();
    fpu.push(memory<float>(ecx));
    ecx = word4;
    c.esp = entry + 8; return;
at955A69:
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.div(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg1, 0) = float(fpu.pop());
    eax = truncated(part<float>(arg1, 0));
    { const u32 left = eax, right = 0x3Bu, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word4 = eax;
    if (less) goto at955A8D;
     fpu.drop();
    fpu.push(memory<float>(ecx + 0xEC));
    ecx = word4;
    c.esp = entry + 8; return;
at955A8D:
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.sub(fpu[0], part<s32>(word4, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + eax * 4 + 4));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + eax * 4));
    part<float>(word14, 0) = float(fpu.pop());
    part<float>(word18, 0) = float(fpu.pop());
    enter(c, entry - 0x18, game::exe::fn::math::rampThroughTwo, game::exe::fn::shipAi::rangeCurveSample + 0x81);  // Math_InterpolateClamped
    ecx = word4;
    c.esp = entry + 8; return;
}

// 97B8C0
// to be polished: plain form, because: plain form asked for
void enter_97B8C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    wordC = ebx;
    word10 = ebp;
    ebp = arg1;
    eax = memory<u32>(ebp + 4);
    word14 = esi;
    word18 = edi;
    edi = memory<u32>(eax);
    esi = ebp;
    word4 = edi;
    word8 = esi;
    ebx = ebx;
at97B8E0:
    { const u32 result = u32(esi); zero = result == 0; }
    ebx = memory<u32>(ebp + 4);
    if (zero) goto at97B8EB;
    if (esi == ebp) goto at97B8F0;
at97B8EB:
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_WarningChannel_Evaluate + 0x30);  // LIBCRT_unmatched_00bf6713
at97B8F0:
    if (edi == ebx) goto at97B947;
    if (esi != 0) goto at97B8FD;
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_WarningChannel_Evaluate + 0x3D);  // LIBCRT_unmatched_00bf6713
at97B8FD:
    if (edi != memory<u32>(esi + 4)) goto at97B907;
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_WarningChannel_Evaluate + 0x47);  // LIBCRT_unmatched_00bf6713
at97B907:
    ecx = memory<u32>(edi + 0x14);
    edx = memory<u32>(ecx);
    eax = arg2;
    edx = memory<u32>(edx + 0xC);
    word1C = eax;
    enter(c, entry - 0x1C, edx, game::exe::fn::script::BSP_WarningChannel_Evaluate + 0x56);
    if (u8(eax) == 0) goto at97B934;
    if (edi != memory<u32>(esi + 4)) goto at97B924;
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_WarningChannel_Evaluate + 0x64);  // LIBCRT_unmatched_00bf6713
at97B924:
    eax = memory<u32>(edi + 0x14);
    ecx = arg3;
    eax += 4;
    word1C = eax;
    enter(c, entry - 0x1C, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, game::exe::fn::script::BSP_WarningChannel_Evaluate + 0x74);  // STL_CheckedNativeStringVector_Append_00450540
at97B934:
    ecx = entry - 8;
    enter(c, entry - 0x18, game::exe::fn::other::fn_966960, game::exe::fn::script::BSP_WarningChannel_Evaluate + 0x7D);
    edi = word4;
    esi = word8;
    goto at97B8E0;
at97B947:
    edi = word18;
    esi = word14;
    ebp = word10;
    ebx = wordC;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shipAi::rangeCurveSample), "auto_ai", "ShipAi_RangeCurveSample", enter_955A40},
    {s32(game::exe::fn::script::BSP_WarningChannel_Evaluate), "auto_ai", "WarningChannel_Evaluate", enter_97B8C0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0097B8C0 = &::game::xai955a40o::enter_97B8C0; extern "C" void k3_0097B8C0(x32::Cpu& c) { k3a_0097B8C0(c); }   // K3 direct target (batch 6: adapter of this module)
