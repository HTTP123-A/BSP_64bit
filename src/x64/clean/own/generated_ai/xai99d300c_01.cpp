// xai99d300c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai99d300c_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai99d300c {
namespace {
// 99D300
// to be polished: plain form, because: plain form asked for
void enter_99D300(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false, less = false;
    esp -= 0x58u;
    push(c, esi);
    push(c, edi);
    esi = ecx;
    edi = 0;
    if (memory<u8>(esi + 0x26C) != 2) goto at99D3C5;
    eax = memory<u16>(game::exe::var::pictureParity);
    ecx = memory<u32>(esi + 0x2F0);
    eax += eax;
    eax += eax;
    eax += eax;
    if (memory<u8>(ecx + eax + 0x9C2) == 0) goto at99D3C5;
    ecx = memory<u32>(esi + 0x270);
    if (ecx == edi) goto at99D3C5;
    if (memory<u8>(ecx + eax + 0x9C2) == 0) goto at99D3C5;
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x284) = x0.u[0];
    memory<u8>(esi + 0x288) = u8(1);
    memory<u32>(esi + 0x2D4) = edi;
    memory<u32>(esi + 0x29C) = x0.u[0];
    memory<u8>(esi + 0x2A0) = u8(1);
    memory<u32>(esi + 0x2D0) = edi;
    memory<u32>(esi + 0x290) = x0.u[0];
    memory<u8>(esi + 0x294) = u8(1);
    memory<u32>(esi + 0x2CC) = edi;
    memory<u32>(esi + 0x278) = x1.u[0];
    memory<u8>(esi + 0x27C) = u8(1);
    memory<u32>(esi + 0x2A8) = x0.u[0];
    memory<u8>(esi + 0x2AC) = u8(1);
    memory<u32>(esi + 0x2D8) = edi;
    edi = pop(c);
    esi = pop(c);
    esp += 0x58u;
    c.esp = esp + 8; return;
at99D3C5:
    eax = memory<u32>(esi + 0x2F0);
    edx = memory<u32>(eax + 0x72C);
    ecx = eax + 0x72C;
    eax = memory<u32>(edx + 0x38);
    push(c, ebx);
    push(c, ebp);
    enter(c, esp, eax, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0xDE);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    x0 = {};
    ebp = 1;
    if (zero) goto at99D42B;
    ecx = memory<u32>(esi + 0x2F0);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D34); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > memory<float>(ecx + 0x908))) goto at99D42B;
    memory<u32>(esi + 0x284) = x0.u[0];
    memory<u8>(esi + 0x288) = u8(1);
    memory<u32>(esi + 0x2D4) = edi;
    memory<u32>(esi + 0x290) = x0.u[0];
    memory<u8>(esi + 0x294) = u8(1);
    memory<u32>(esi + 0x2CC) = edi;
at99D42B:
    edx = memory<u32>(esi + 0x2F0);
    memory<u8>(edx + 0x520) = u8(0);
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2EC); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi + 0x2F0);
    memory<u32>(esi + 0x2EC) = x0.u[0];
    eax = memory<u32>(eax + 0x900);
    if (eax == 4) goto at99D45E;
    if (eax != 5) goto at99D46E;
at99D45E:
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2F4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
at99D46E:
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x173);  // GameTuning_GetSingleton
    ecx = memory<u32>(esi + 0x2F0);
    fpu.push(memory<float>(ecx + 0x340));
    ebx = eax;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    ebx += 0x538u;
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at99D4A7;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    goto at99D4AD;
at99D4A7:
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
at99D4AD:
    memory<u32>(esp + 0x38) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x38));
    { const u32 bits = memory<u32>(ecx + 0xC68); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(ecx + 0xC64); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x48) = x0.u[0];
    eax = memory<u32>(esp + 0x48);
    eax &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x34) = x0.u[0];
    memory<u32>(esp + 0x10) = x1.u[0];
    memory<u32>(esp + 0x1C) = eax;
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x6C));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    x32::x87_sin(&fpu[0]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    x32::x87_cos(&fpu[0]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    x32::x87_cos(&fpu[0]);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x2F0);
    { const u32 bits = memory<u32>(ecx + 0xAE0); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x38);
    memory<u32>(esp + 0x5C) = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 0xAE4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x60) = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 0xAE8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x64) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x24B);
    memory<float>(esp + 0x48) = float(fpu.pop());
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x258);  // Vector3_LengthFloatThreshold
    fpu[0] = fpu.sub(memory<float>(esp + 0x48), fpu[0]);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x4 = {}; x4.u[0] = bits; }
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99D57C;
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    goto at99D585;
at99D57C:
    x0 = x4;
    x0.f[0] -= memory<float>(esp + 0x24);
at99D585:
    ecx = memory<u32>(esi + 0x2F0);
    setLow(eax, memory<u8>(ecx + 0x9B0));
    { const u8 result = u8(u8(eax)); zero = result == 0; less = s8(result) < 0; }
    memory<u32>(esp + 0x48) = x0.u[0];
    if (zero) goto at99D5A4;
    setLow(edx, (!less && !zero) ? 1 : 0);
    memory<u8>(esi + 0x2DC) = u8(u8(edx));
at99D5A4:
    { const u32 bits = memory<u32>(ecx + 0x9A4); x0 = {}; x0.u[0] = bits; }
    x2 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x1 = {}; x1.u[0] = bits; }
    { const double left = x0.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at99D602;
    if (!(x1.f[0] > x0.f[0])) goto at99D5CD;
    memory<u32>(esp + 0x24) = x1.u[0];
    goto at99D5E8;
at99D5CD:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at99D5E2;
    memory<u32>(esp + 0x24) = x1.u[0];
    goto at99D5E8;
at99D5E2:
    memory<u32>(esp + 0x24) = x0.u[0];
at99D5E8:
    fpu.push(memory<float>(esp + 0x24));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::BSP_PilotPlan_SetDirectThrottle, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x2F7);  // PilotPlan_SetDirectThrottle
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x4 = {}; x4.u[0] = bits; }
    x2 = {};
at99D602:
    ecx = memory<u32>(esi + 0x2F0);
    { const u32 bits = memory<u32>(ecx + 0x998); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x3 = {}; x3.u[0] = bits; }
    { const double left = x0.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at99D650;
    if (!(x1.f[0] > x0.f[0])) goto at99D633;
    x0 = x1;
    goto at99D63B;
at99D633:
    if (!(x0.f[0] > x3.f[0])) goto at99D63B;
    x0 = x3;
at99D63B:
    memory<u32>(esi + 0x284) = x0.u[0];
    memory<u8>(esi + 0x288) = u8(1);
    memory<u32>(esi + 0x2D4) = edi;
at99D650:
    ecx = memory<u32>(esi + 0x2F0);
    { const u32 bits = memory<u32>(ecx + 0x99C); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at99D68E;
    if (!(x1.f[0] > x0.f[0])) goto at99D671;
    x0 = x1;
    goto at99D679;
at99D671:
    if (!(x0.f[0] > x3.f[0])) goto at99D679;
    x0 = x3;
at99D679:
    memory<u32>(esi + 0x29C) = x0.u[0];
    memory<u8>(esi + 0x2A0) = u8(1);
    memory<u32>(esi + 0x2D0) = edi;
at99D68E:
    ecx = memory<u32>(esi + 0x2F0);
    { const u32 bits = memory<u32>(ecx + 0x9A0); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at99D6CC;
    if (!(x1.f[0] > x0.f[0])) goto at99D6AF;
    x0 = x1;
    goto at99D6B7;
at99D6AF:
    if (!(x0.f[0] > x3.f[0])) goto at99D6B7;
    x0 = x3;
at99D6B7:
    memory<u32>(esi + 0x290) = x0.u[0];
    memory<u8>(esi + 0x294) = u8(1);
    memory<u32>(esi + 0x2CC) = edi;
at99D6CC:
    edi = memory<u32>(esi + 0x2F0);
    { const u32 bits = memory<u32>(edi + 0x9A8); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at99D717;
    edx = esp + 0x44;
    ecx = esp + 0x54;
    memory<u32>(esp + 0x44) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_NormalizeAngleToPiByRef, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x3F6);  // Math_NormalizeAngleToPiByRef
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x4 = {}; x4.u[0] = bits; }
    memory<float>(esi + 0x2C4) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x3 = {}; x3.u[0] = bits; }
    x2 = {};
    memory<u32>(esi + 0x2CC) = ebp;
at99D717:
    { const u32 bits = memory<u32>(edi + 0x9AC); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at99D75C;
    edx = esp + 0x44;
    ecx = esp + 0x54;
    memory<u32>(esp + 0x44) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_NormalizeAngleToPiByRef, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x43B);  // Math_NormalizeAngleToPiByRef
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x4 = {}; x4.u[0] = bits; }
    memory<float>(esi + 0x2BC) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x3 = {}; x3.u[0] = bits; }
    x2 = {};
    memory<u32>(esi + 0x2D0) = ebp;
at99D75C:
    { const u32 bits = memory<u32>(esi + 0x2B8); x0 = {}; x0.u[0] = bits; }
    fpu.push(1.0);
    { const double left = x0.f[0], right = x3.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    ebp = esi + 0x2B8;
    memory<u32>(esp + 0x44) = x0.u[0];
    if (carry || zero) goto at99D79F;
    fpu.push(memory<float>(esp + 0x44));
    fpu.push(memory<float>(ebx + 0xB8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x6C));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    memory<float>(ebp) = float(fpu[0]);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at99D79F;
    memory<u32>(ebp) = x3.u[0];
at99D79F:
    ecx = memory<u32>(esi + 0x2D8);
    { const u32 result = u32(ecx); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A23C); x0 = {}; x0.u[0] = bits; }
    if (!zero) goto at99D8C1;
    fpu.push(memory<float>(game::exe::var::data::data_E0E2F4));
    fpu.push(memory<float>(esi + 0x2EC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99D8C1;
    { const u8 left = memory<u8>(esi + 0x27C), right = 0, result = u8(left - right); zero = result == 0; }
     fpu.drop();
    if (zero) goto at99D7E0;
    { const u32 bits = memory<u32>(esi + 0x278); x0 = {}; x0.u[0] = bits; }
    goto at99D7E8;
at99D7E0:
    { const u32 bits = memory<u32>(esi + 0x274); x0 = {}; x0.u[0] = bits; }
at99D7E8:
    memory<u32>(esp + 0x6C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x274));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x6C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at99D80E;
    { const u32 bits = memory<u32>(esp + 0x6C); x0 = {}; x0.u[0] = bits; }
    goto at99D817;
at99D80E:
    x0 = x4;
    x0.f[0] -= memory<float>(esp + 0x6C);
at99D817:
    { const u8 left = memory<u8>(esi + 0x2AC), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x6C) = x0.u[0];
    if (zero) goto at99D830;
    { const u32 bits = memory<u32>(esi + 0x2A8); x1 = {}; x1.u[0] = bits; }
    goto at99D838;
at99D830:
    { const u32 bits = memory<u32>(esi + 0x2A4); x1 = {}; x1.u[0] = bits; }
at99D838:
    memory<u32>(esp + 0x38) = x1.u[0];
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x2A4));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99D85E;
    { const u32 bits = memory<u32>(esp + 0x24); x1 = {}; x1.u[0] = bits; }
    goto at99D867;
at99D85E:
    x1 = x4;
    x1.f[0] -= memory<float>(esp + 0x24);
at99D867:
    memory<u32>(esp + 0x38) = x1.u[0];
    fpu.push(memory<float>(esp + 0x38));
    fpu.push(memory<float>(esp + 0x6C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at99D884;
    x0 = x1;
    memory<u32>(esp + 0x6C) = x0.u[0];
at99D884:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    fpu.push(memory<float>(esp + 0x6C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99D8A6;
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2F4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99D8F7;
at99D8A6:
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CE9BAC))) goto at99D8F7;
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99D8F7;
at99D8C1:
    if (ecx != 1) goto at99D8F5;
    if (!(x0.f[0] > memory<float>(esi + 0x2B4))) goto at99D924;
    memory<u32>(esi + 0x278) = x0.u[0];
    memory<u8>(esi + 0x27C) = u8(u8(ecx));
    memory<u32>(esi + 0x2A8) = x3.u[0];
    memory<u8>(esi + 0x2AC) = u8(u8(ecx));
    memory<u32>(esi + 0x2D8) = 0;
at99D8F5:
     fpu.drop();
at99D8F7:
    edx = memory<u32>(esi + 0x2F0);
    if (memory<u32>(edx + 0x900) != 5) goto at99DC9E;
    if (memory<u8>(esi + 0x27C) == 0) goto at99DC7A;
    { const u32 bits = memory<u32>(esi + 0x278); x0 = {}; x0.u[0] = bits; }
    goto at99DC82;
at99D924:
    if (memory<u8>(esi + 0x2B0) != 0) goto at99D975;
    fpu.push(memory<float>(esp + 0x10));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    x0 = x4;
    x0.f[0] -= memory<float>(ebx + 0xB0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0xB4));
    memory<float>(esp + 4) = float(fpu.pop());
    memory<u32>(esp) = x0.u[0];
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x661);  // Math_InterpolateClamped
    memory<float>(esp + 0x44) = float(fpu.pop());
    edx = esp + 0x44;
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x670);  // Math_MaxFloatByRef
    memory<float>(ebp) = float(fpu.pop());
    goto at99D977;
at99D975:
     fpu.drop();
at99D977:
    if (memory<u8>(esi + 0x27C) == 0) goto at99D98A;
    { const u32 bits = memory<u32>(esi + 0x278); x0 = {}; x0.u[0] = bits; }
    goto at99D992;
at99D98A:
    { const u32 bits = memory<u32>(esi + 0x274); x0 = {}; x0.u[0] = bits; }
at99D992:
    ecx = edi + 0xAB0;
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, game::exe::fn::planes::forwardSpeed, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x6A3);  // PlaneFlight_ForwardSpeed
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp));
    edi = memory<u32>(esi + 0x2F0);
    eax = memory<u32>(edi + 0x900);
    { const u32 left = eax, right = 4, result = u32(left - right); zero = result == 0; }
    memory<float>(esp + 0x14) = float(fpu.pop());
    if (zero) goto at99D9C4;
    if (eax != 5) goto at99DA4C;
at99D9C4:
    if (memory<u8>(edi + 0xBF8) == 0) goto at99DA4C;
    if (memory<u32>(edi + 0xBF4) == 0) goto at99DA4C;
    ecx = edi;
    enter(c, esp, game::exe::fn::planes::BSP_Plane_GetGroundContactOwner, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x6DD);  // Plane_GetGroundContactOwner
    if (memory<u32>(eax + 4) == 0) goto at99DA4C;
    ecx = edi;
    enter(c, esp, game::exe::fn::planes::BSP_Plane_GetGroundContactOwner, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x6EA);  // Plane_GetGroundContactOwner
    eax = memory<u32>(eax + 4);
    if (memory<u32>(eax + 0x7C) == 0) goto at99DA4C;
    ecx = edi;
    enter(c, esp, game::exe::fn::planes::BSP_Plane_GetGroundContactOwner, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x6FA);  // Plane_GetGroundContactOwner
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx + 0x7C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 6);
    enter(c, esp, eax, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x709);
    if (u8(eax) == 0) goto at99DA4C;
    ecx = memory<u32>(esi + 0x2F0);
    enter(c, esp, game::exe::fn::planes::BSP_Plane_GetGroundContactOwner, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x718);  // Plane_GetGroundContactOwner
    ecx = memory<u32>(eax + 4);
    edi = memory<u32>(ecx + 0x7C);
    ecx = memory<u32>(edi + 0x1018);
    enter(c, esp, game::exe::fn::body::axisSpeed, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x729);  // UnitController_GetBodyAxisSpeed
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99DA4C;
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(edi + 0x1018);
    memory<double>(esp + 0x54) = fpu.pop();
    enter(c, esp, game::exe::fn::body::axisSpeed, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x744);  // UnitController_GetBodyAxisSpeed
    fpu[0] = fpu.sub(memory<double>(esp + 0x54), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
at99DA4C:
    ecx = memory<u32>(esi + 0x2F0);
    fpu.push(memory<float>(esi + 0x2B4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x14));
    { const u32 bits = memory<u32>(ecx + 0xAE0); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x38);
    memory<u32>(esp + 0x5C) = x0.u[0];
    memory<float>(esp + 0x24) = float(fpu.pop());
    { const u32 bits = memory<u32>(ecx + 0xAE4); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x24));
    memory<u32>(esp + 0x60) = x0.u[0];
    memory<double>(esp + 0x54) = fpu.pop();
    { const u32 bits = memory<u32>(ecx + 0xAE8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x64) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x799);
    memory<float>(esp + 0x44) = float(fpu.pop());
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x7A6);  // Vector3_LengthFloatThreshold
    fpu[0] = fpu.sub(memory<float>(esp + 0x44), fpu[0]);
    { const u32 bits = memory<u32>(esp + 0x14); x1 = {}; x1.u[0] = bits; }
    x2 = {};
    { const double left = x1.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D88));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x6C));
    fpu[0] = fpu.sub(memory<double>(esp + 0x54), fpu[0]);
    memory<float>(esp + 0x24) = float(fpu.pop());
    if (carry || zero) goto at99DADA;
    memory<u32>(esp + 0x38) = x1.u[0];
    goto at99DAEC;
at99DADA:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= x1.f[0];
    memory<u32>(esp + 0x38) = x0.u[0];
at99DAEC:
    fpu.push(memory<float>(esi + 0x2B4));
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x38));
    memory<float>(esp + 0x44) = float(fpu.pop());
    if (carry || zero) goto at99DB0D;
    memory<u32>(esp + 0x38) = x0.u[0];
    goto at99DB1F;
at99DB0D:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x2 = {}; x2.u[0] = bits; }
    x2.f[0] -= x0.f[0];
    memory<u32>(esp + 0x38) = x2.u[0];
at99DB1F:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D09450));
    fpu.push(memory<float>(esp + 0x38));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at99DB58;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] > x1.f[0]) goto at99DB58;
    { const u32 bits = memory<u32>(esp + 0x44); x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CE380C)) goto at99DB58;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at99DBCB;
at99DB58:
    edi = esi + 0x2EC;
    edx = game::exe::var::data::data_E0E2F0;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x86A);  // Math_MinFloatByRef
    memory<float>(edi) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D0686C));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7D7C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F3DC));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x8A3);  // Math_InterpolateClamped
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at99DBBF;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEFF98));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
at99DBBF:
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x6C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x18));
    memory<float>(esp + 0x18) = float(fpu.pop());
at99DBCB:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x6C;
    memory<u32>(esp + 0x6C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    edx = esp + 0x48;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x48) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x8F9);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x18);
    memory<u32>(esp + 0x44) = x0.u[0];
    x0 = {};
    memory<u32>(esp + 0x40) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A23C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x18;
    ecx = esp + 0x6C;
    memory<u32>(esp + 0x6C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x931);  // Math_MaxFloatByRef
    memory<float>(esi + 0x278) = float(fpu.pop());
    edx = esp + 0x44;
    ecx = esp + 0x40;
    memory<u8>(esi + 0x27C) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x94B);  // Math_MaxFloatByRef
    memory<float>(esi + 0x2A8) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x4 = {}; x4.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x3 = {}; x3.u[0] = bits; }
    x2 = {};
    memory<u8>(esi + 0x2AC) = u8(1);
    memory<u32>(esi + 0x2D8) = 0;
    goto at99D8F7;
at99DC7A:
    { const u32 bits = memory<u32>(esi + 0x274); x0 = {}; x0.u[0] = bits; }
at99DC82:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D30); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at99DC9E;
    memory<u32>(esi + 0x278) = x1.u[0];
    memory<u8>(esi + 0x27C) = u8(1);
at99DC9E:
    eax = memory<u32>(esi + 0x2D0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x3C) = x2.u[0];
    memory<u32>(esp + 0x14) = x2.u[0];
    if (zero) goto at99DD94;
    if (eax != 2) goto at99DCE0;
    ecx = memory<u32>(esi + 0x2F0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x38);
    enter(c, esp, edx, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0x9CA);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F3D8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99DCE0;
    memory<u32>(esi + 0x2D0) = 1;
at99DCE0:
    if (memory<u32>(esi + 0x2D0) != 2) goto at99DD54;
    ecx = memory<u32>(esi + 0x2F0);
    eax = memory<u32>(ecx);
    fpu.push(memory<float>(ecx + 0xC84));
    edx = memory<u32>(eax + 0x38);
    memory<float>(esp + 0x14) = float(fpu.pop());
    edi = memory<u32>(esi + 0x2F4);
    enter(c, esp, edx, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0xA06);
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    ecx = edi;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE398C));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x18C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEDF5C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::BSP_PlaneClass_MinControlSpeed, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0xA31);  // PlaneClass_MinControlSpeed
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0xA3A);  // Math_InterpolateClamped
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at99DD62;
    memory<float>(esi + 0x2BC) = float(fpu.pop());
at99DD54:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x14) = x0.u[0];
    goto at99DD64;
at99DD62:
     fpu.drop();
at99DD64:
    fpu.push(memory<float>(esi + 0x2BC));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0xA7D);  // Math_SubtractWrappedAngle
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x4 = {}; x4.u[0] = bits; }
    memory<float>(esp + 0x3C) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x3 = {}; x3.u[0] = bits; }
    x2 = {};
at99DD94:
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
    { const double left = x2.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x38) = x2.u[0];
    memory<u32>(esp + 0x40) = x2.u[0];
    if (carry || zero) goto at99DDB0;
    eax |= 0xFFFFFFFFu;
    goto at99DDBE;
at99DDB0:
    if (!(x0.f[0] > x2.f[0])) goto at99DDBC;
    eax = 1;
    goto at99DDBE;
at99DDBC:
    eax = 0;
at99DDBE:
    ecx = memory<u32>(esi + 0x2CC);
    { const u32 result = u32(ecx); zero = result == 0; }
    x0.f[0] = float(s32(eax));
    memory<u32>(esp + 0x44) = x0.u[0];
    memory<u32>(esp + 0x6C) = x2.u[0];
    if (!zero) goto at99DE8A;
    fpu.push(memory<float>(game::exe::var::data::data_E0E2F4));
    fpu.push(memory<float>(esi + 0x2EC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99DE8A;
    if (memory<u8>(esi + 0x294) == u8(ecx)) goto at99DE04;
    { const u32 bits = memory<u32>(esi + 0x290); x0 = {}; x0.u[0] = bits; }
    goto at99DE0C;
at99DE04:
    { const u32 bits = memory<u32>(esi + 0x28C); x0 = {}; x0.u[0] = bits; }
at99DE0C:
    memory<u32>(esp + 0x24) = x0.u[0];
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x28C));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99DE34;
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    goto at99DE3D;
at99DE34:
    x0 = x4;
    x0.f[0] -= memory<float>(esp + 0x24);
at99DE3D:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    memory<u32>(esp + 0x24) = x0.u[0];
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99DE68;
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2F4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99E26E;
at99DE68:
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CE9BAC))) goto at99E26E;
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99E26E;
at99DE8A:
    if (ecx != 2) goto at99E26E;
    ecx = memory<u32>(esi + 0x2F0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x50);
    enter(c, esp, edx, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0xBA0);
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x6C));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x2C0));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0xBBD);  // Math_SubtractWrappedAngle
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x3C));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu.push(memory<float>(esp + 0x6C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); }
    if (carry) goto at99DEE6;
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x6C) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x6C); x0 = {}; x0.u[0] = bits; }
    goto at99DF09;
at99DEE6:
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = -fpu[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
    if (carry) goto at99DEFC;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x6C) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x6C); x0 = {}; x0.u[0] = bits; }
    goto at99DF09;
at99DEFC:
    x0 = {};
     fpu.drop();
     fpu.drop();
    memory<u32>(esp + 0x6C) = x0.u[0];
at99DF09:
    eax = memory<u32>(esi + 0x2F4);
    fpu.push(memory<float>(eax + 0x1C8));
    x1 = {};
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x1AC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 0x38));
    memory<float>(esp + 0x40) = float(fpu.pop());
    if (carry || zero) goto at99DF32;
    memory<u32>(esp + 0x38) = x0.u[0];
    goto at99DF44;
at99DF32:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x2 = {}; x2.u[0] = bits; }
    x2.f[0] -= x0.f[0];
    memory<u32>(esp + 0x38) = x2.u[0];
at99DF44:
    fpu.push(memory<float>(esp + 0x38));
    fpu.push(memory<float>(esp + 0x40));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at99DF5D;
     fpu.drop();
    fpu.push(memory<float>(ebx + 0x34));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x6C));
    goto at99DF81;
at99DF5D:
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu.push(memory<float>(ebx + 0x34));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x38) = float(fpu.pop());
    if (carry || zero) goto at99DF79;
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    goto at99DF81;
at99DF79:
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x6C));
at99DF81:
    ecx = memory<u32>(esi + 0x2F0);
    memory<float>(esp + 0x6C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::BSP_Plane_IsLeaderWithActiveWingmen, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0xC90);  // Plane_IsLeaderWithActiveWingmen
    if (u8(eax) == 0) goto at99DFA4;
    eax = memory<u32>(esi + 0x2F4);
    { const u32 bits = memory<u32>(eax + 0x260); x0 = {}; x0.u[0] = bits; }
    goto at99DFB2;
at99DFA4:
    ecx = memory<u32>(esi + 0x2F4);
    { const u32 bits = memory<u32>(ecx + 0x25C); x0 = {}; x0.u[0] = bits; }
at99DFB2:
    fpu.push(memory<float>(esi + 0x2E8));
    ecx = memory<u32>(esi + 0x2F0);
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::turnsWell, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0xCD1);  // Unit_UsesSmallTurnRollLimit
    if (u8(eax) == 0) goto at99DFDC;
    { const u32 bits = memory<u32>(ebx + 0x64); x0 = {}; x0.u[0] = bits; }
    goto at99DFE1;
at99DFDC:
    { const u32 bits = memory<u32>(ebx + 0x68); x0 = {}; x0.u[0] = bits; }
at99DFE1:
    fpu.push(memory<float>(esp + 0x10));
    memory<u32>(esp + 0x38) = x0.u[0];
    fpu.push(memory<float>(esp + 0x38));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at99DFFB;
    memory<u32>(esp + 0x10) = x0.u[0];
at99DFFB:
    fpu.push(memory<float>(esp + 0x1C));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x80));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x7C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0xD27);  // Math_InterpolateClamped
    memory<float>(esp + 0x38) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x6C); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at99E042;
    memory<u32>(esp + 0x24) = x0.u[0];
    goto at99E054;
at99E042:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x1 = {}; x1.u[0] = bits; }
    x1.f[0] -= x0.f[0];
    memory<u32>(esp + 0x24) = x1.u[0];
at99E054:
    fpu.push(memory<float>(esp + 0x24));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x90));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x8C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0xD83);  // Math_InterpolateClamped
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D78));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E0AB;
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    goto at99E0B1;
at99E0AB:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
at99E0B1:
    memory<u32>(esp + 0x24) = x0.u[0];
    fpu.push(memory<float>(esp + 0x24));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::BSP_PilotBot_HeadingDiffCalc, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0xDC6);  // PilotBot_HeadingDiffCalc
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
    if (carry) goto at99E10E;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] >= memory<float>(game::exe::var::rdata::rdata_D7A300))) goto at99E10E;
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); }
     fpu.drop();
    if (carry) goto at99E0FC;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A238); x0 = {}; x0.u[0] = bits; }
    goto at99E104;
at99E0FC:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3CB4); x0 = {}; x0.u[0] = bits; }
at99E104:
    memory<u32>(esp + 0x18) = x0.u[0];
    fpu.push(memory<float>(esp + 0x18));
at99E10E:
    { const double copy = fpu[0]; fpu.push(copy); }
    esp -= 0x14u;
    fpu[0] = -fpu[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x60) = float(fpu.pop());
    memory<u32>(esp + 0x64) = x0.u[0];
    fpu.push(memory<float>(esp + 0x80));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    memory<double>(esp + 0x70) = fpu[0];
    memory<u32>(esp + 0x68) = x0.u[0];
    memory<float>(esp + 0x10) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3DC8));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    memory<float>(esp + 0xC) = float(fpu.pop());
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x60));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x60) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x60));
    memory<float>(esp + 4) = float(fpu.pop());
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0xE80);  // Math_InterpolateClamped
    fpu[0] = fpu.sub(memory<double>(esp + 0x5C), fpu[0]);
    edx = esp + 0x50;
    push(c, edx);
    edx = esp + 0x58;
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x1C));
    ecx = esp + 0x50;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::planes::BSP_PilotBot_PlanControls + 0xE9E);  // Math_ClampFloatByRef
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x10));
    esp -= 0x14u;
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x50));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x74));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x70));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x78));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x6C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x5);  // Math_InterpolateClamped
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at99E1EF;
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
at99E1EF:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3958); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0x54;
    memory<u32>(esp + 0x54) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE7D7C); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    edx = esp + 0x54;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x54) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x51);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x18);
    ecx = esp + 0x18;
    push(c, ecx);
    edx = esp + 0x58;
    ecx = esp + 0x28;
    memory<u32>(esp + 0x58) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x77);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x4 = {}; x4.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x3 = {}; x3.u[0] = bits; }
    x2 = {};
    memory<u32>(esi + 0x2C4) = x0.u[0];
    memory<u32>(esi + 0x2CC) = 1;
at99E26E:
    if (memory<u32>(esi + 0x2CC) != 1) goto at99E3BF;
    fpu.push(memory<float>(esi + 0x2C8));
    ecx = esi + 0x2C8;
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D28));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E2BA;
    x0 = x4;
    x0.f[0] -= memory<float>(esp + 0x3C);
    push(c, ecx);
    ecx = esi + 0x2C4;
    edx = esp + 0x58;
    memory<u32>(esp + 0x58) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0xEE);  // Math_ClampInPlace
at99E2BA:
    fpu.push(memory<float>(esp + 0x34));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x2C4));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x107);  // Math_SubtractWrappedAngle
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x18) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at99E2F5;
    memory<u32>(esp + 0x3C) = x0.u[0];
    goto at99E307;
at99E2F5:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x1 = {}; x1.u[0] = bits; }
    x1.f[0] -= x0.f[0];
    memory<u32>(esp + 0x3C) = x1.u[0];
at99E307:
    fpu.push(memory<float>(esp + 0x3C));
    fpu.push(memory<float>(ebx + 0x40));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E319;
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 0x44));
    goto at99E33A;
at99E319:
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2F4); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x1.u[0];
    if (carry || zero) goto at99E337;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x48));
    goto at99E33A;
at99E337:
    fpu[0] = fpu.add(fpu[0], memory<float>(ebx + 0x48));
at99E33A:
    eax = memory<u32>(esi + 0x2F4);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1A8));
    esp -= 0x14u;
    memory<float>(esp + 0x68) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x68));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x1BC));
    fpu[0] = fpu.div(fpu[0], memory<float>(ebx));
    memory<float>(esp + 0x68) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x68));
    memory<float>(esp + 0x68) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x68));
    memory<float>(esp + 8) = float(fpu[0]);
    fpu.push(1.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu[0] = -fpu[0];
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x1C9);  // Math_InterpolateClamped
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x4 = {}; x4.u[0] = bits; }
    memory<float>(esi + 0x290) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x3 = {}; x3.u[0] = bits; }
    x2 = {};
    memory<u8>(esi + 0x294) = u8(1);
    memory<u32>(esi + 0x2CC) = 0;
at99E3BF:
    ecx = memory<u32>(esi + 0x2D0);
    fpu.push(memory<float>(esp + 0x20));
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x10) = x2.u[0];
    if (!zero) goto at99E490;
    fpu.push(memory<float>(game::exe::var::data::data_E0E2F4));
    fpu.push(memory<float>(esi + 0x2EC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E488;
    { const u8 left = memory<u8>(esi + 0x2A0), right = 0, result = u8(left - right); zero = result == 0; }
     fpu.drop();
    if (zero) goto at99E402;
    { const u32 bits = memory<u32>(esi + 0x29C); x0 = {}; x0.u[0] = bits; }
    goto at99E40A;
at99E402:
    { const u32 bits = memory<u32>(esi + 0x298); x0 = {}; x0.u[0] = bits; }
at99E40A:
    memory<u32>(esp + 0x3C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x298));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x34));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E432;
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    goto at99E43B;
at99E432:
    x0 = x4;
    x0.f[0] -= memory<float>(esp + 0x34);
at99E43B:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    memory<u32>(esp + 0x3C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x3C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E466;
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2F4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99E756;
at99E466:
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CE9BAC))) goto at99E756;
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99E756;
at99E488:
    if (ecx == 0) goto at99E754;
at99E490:
    ecx = memory<u32>(esi + 0x2F4);
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.div(fpu[0], memory<float>(ecx + 0x25C));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(1.0);
    fpu.push(memory<float>(esp + 0x3C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at99E4B6;
    memory<u32>(esp + 0x3C) = x3.u[0];
    goto at99E4C2;
at99E4B6:
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x3C) = x0.u[0];
at99E4C2:
    fpu.push(memory<float>(ebx + 0x88));
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x54));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DE0));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x2BC));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu.push(memory<float>(esp + 0x40));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E508;
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    goto at99E50E;
at99E508:
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
at99E50E:
    fpu.push(memory<float>(esp + 0x2C));
    memory<u32>(esi + 0x2BC) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    esp -= 8;
    memory<u32>(esp + 0x48) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 0x1B8));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ecx + 0x1B0));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebx + 0xA0));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(esp + 0x1C), fpu[0]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x38D);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E571;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    goto at99E57F;
at99E571:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x18);
at99E57F:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3E00));
    memory<u32>(esp + 0x40) = x0.u[0];
    fpu.push(memory<float>(esp + 0x40));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at99E5A9;
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2F4); x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99E5CB;
at99E5A9:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D1A8A0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E5CB;
    edi = esi + 0x2EC;
    edx = game::exe::var::data::data_E0E2F0;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x3FD);  // Math_MinFloatByRef
    memory<float>(edi) = float(fpu.pop());
at99E5CB:
    ecx = memory<u32>(esi + 0x2F0);
    ecx += 0xAB0u;
    enter(c, esp, game::exe::fn::planes::authority, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x410);  // PlaneFlight_ControlAuthority
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A390));
    x2 = {};
    { const u32 bits = memory<u32>(esp + 0x44); x1 = {}; x1.u[0] = bits; }
    { const double left = x2.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x3 = {}; x3.u[0] = bits; }
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x18) = float(fpu.pop());
    if (carry || zero) goto at99E624;
    edx = memory<u32>(esi + 0x2F4);
    { const u32 bits = memory<u32>(edx + 0x1D8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x40) = x0.u[0];
    goto at99E62A;
at99E624:
    memory<u32>(esp + 0x40) = x3.u[0];
at99E62A:
    eax = memory<u32>(esi + 0x2F4);
    fpu.push(memory<float>(eax + 0x1AC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x54));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x30));
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 0xA0));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x54));
    memory<float>(esp + 0x54) = float(fpu[0]);
    ecx = memory<u32>(esp + 0x54);
    ecx &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x54) = ecx;
    { const u32 bits = memory<u32>(esp + 0x54); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A23C))) goto at99E679;
    fpu[0] = fpu.div(memory<float>(esp + 0x18), fpu[0]);
    goto at99E689;
at99E679:
     fpu.drop();
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x44));
at99E689:
    memory<float>(esp + 0x44) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x44); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > x3.f[0])) goto at99E6EE;
    { const double left = x2.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    x0 = x3;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x2C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x1B8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x1B0));
    memory<float>(esp + 0x10) = float(fpu.pop());
    if (carry || zero) goto at99E6D8;
    { const u32 bits = memory<u32>(eax + 0x1D8); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x44) = x1.u[0];
    fpu.push(memory<float>(esp + 0x44));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(esp + 0x10), fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at99E731;
at99E6D8:
    memory<u32>(esp + 0x44) = x3.u[0];
    fpu.push(memory<float>(esp + 0x44));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(esp + 0x10), fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at99E731;
at99E6EE:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x4 = {}; x4.u[0] = bits; }
    if (!(x4.f[0] > x0.f[0])) goto at99E72F;
    { const double left = x2.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    x0 = x4;
    if (carry || zero) goto at99E72F;
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x2C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x1B8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x1B0));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1D8));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x54));
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at99E731;
at99E72F:
     fpu.drop();
at99E731:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x4 = {}; x4.u[0] = bits; }
    memory<u32>(esi + 0x29C) = x0.u[0];
    memory<u8>(esi + 0x2A0) = u8(1);
    memory<u32>(esi + 0x2D0) = 0;
    goto at99E756;
at99E754:
     fpu.drop();
at99E756:
    ecx = memory<u32>(esi + 0x2D4);
    if (ecx != 0) goto at99E81A;
    fpu.push(memory<float>(game::exe::var::data::data_E0E2F4));
    fpu.push(memory<float>(esi + 0x2EC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E812;
    if (memory<u8>(esi + 0x288) == u8(ecx)) goto at99E78C;
    { const u32 bits = memory<u32>(esi + 0x284); x0 = {}; x0.u[0] = bits; }
    goto at99E794;
at99E78C:
    { const u32 bits = memory<u32>(esi + 0x280); x0 = {}; x0.u[0] = bits; }
at99E794:
    memory<u32>(esp + 0x6C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x280));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x6C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E7BC;
    { const u32 bits = memory<u32>(esp + 0x6C); x0 = {}; x0.u[0] = bits; }
    goto at99E7C5;
at99E7BC:
    x0 = x4;
    x0.f[0] -= memory<float>(esp + 0x6C);
at99E7C5:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    memory<u32>(esp + 0x6C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x6C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E7F0;
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2F4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99EA57;
at99E7F0:
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CE9BAC))) goto at99EA57;
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99EA57;
at99E812:
    if (ecx == 0) goto at99EA57;
at99E81A:
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x18) = x2.u[0];
    if (carry || zero) goto at99E888;
    fpu.push(memory<float>(esp + 0x6C));
    edx = memory<u32>(esi + 0x2F4);
    fpu.push(memory<float>(edx + 0x1B0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x30));
    eax = esp + 0x6C;
    push(c, eax);
    edx = esp + 0x58;
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 0x9C));
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x70) = x3.u[0];
    memory<u32>(esp + 0x58) = x0.u[0];
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x1C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x6A5);  // Math_ClampInPlace
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x38));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x3 = {}; x3.u[0] = bits; }
    x2 = {};
    memory<float>(esp + 0x18) = float(fpu.pop());
at99E888:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x6C) = x2.u[0];
    if (carry || zero) goto at99E960;
    fpu.push(memory<float>(esp + 0x1C));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3854));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x80));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x7C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x701);  // Math_InterpolateClamped
    memory<float>(esp + 0x38) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x38;
    ecx = esp + 0x6C;
    memory<u32>(esp + 0x6C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x720);  // Math_MinFloatByRef
    memory<float>(esp + 0x38) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x2F4);
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(ecx + 0x1B0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    edx = esp + 0x54;
    memory<u32>(esp + 0x54) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 0x9C));
    push(c, edx);
    edx = esp + 0x54;
    ecx = esp + 0x70;
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<u32>(esp + 0x54) = x0.u[0];
    memory<float>(esp + 0x70) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x772);  // Math_ClampInPlace
    fpu.push(memory<float>(esp + 0x38));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x3 = {}; x3.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x6C));
    memory<float>(esp + 0x6C) = float(fpu.pop());
at99E960:
    fpu.push(memory<float>(esp + 0x6C));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x18));
    eax = esp + 0x54;
    push(c, eax);
    edx = esp + 0x54;
    ecx = esp + 0x70;
    memory<float>(esp + 0x70) = float(fpu.pop());
    memory<u32>(esp + 0x58) = x3.u[0];
    memory<u32>(esp + 0x54) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x7C6);  // Math_ClampFloatByRef
    memory<float>(esp + 0x44) = float(fpu.pop());
    if (memory<u8>(esi + 0x288) == 0) goto at99E9A9;
    { const u32 bits = memory<u32>(esi + 0x284); x0 = {}; x0.u[0] = bits; }
    goto at99E9B1;
at99E9A9:
    { const u32 bits = memory<u32>(esi + 0x280); x0 = {}; x0.u[0] = bits; }
at99E9B1:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x4 = {}; x4.u[0] = bits; }
    memory<u32>(esp + 0x6C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x6C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E9DF;
    { const u32 bits = memory<u32>(esp + 0x6C); x0 = {}; x0.u[0] = bits; }
    goto at99E9E8;
at99E9DF:
    x0 = x4;
    x0.f[0] -= memory<float>(esp + 0x6C);
at99E9E8:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D10));
    memory<u32>(esp + 0x6C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x6C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99EA10;
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2F4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99EA35;
at99EA10:
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D05B50))) goto at99EA35;
    edi = esi + 0x2EC;
    edx = game::exe::var::data::data_E0E2F0;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x85F);  // Math_MinFloatByRef
    memory<float>(edi) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x4 = {}; x4.u[0] = bits; }
at99EA35:
    { const u32 bits = memory<u32>(esp + 0x44); x0 = {}; x0.u[0] = bits; }
    x2 = {};
    memory<u32>(esi + 0x284) = x0.u[0];
    memory<u8>(esi + 0x288) = u8(1);
    memory<u32>(esi + 0x2D4) = 0;
at99EA57:
    edi = memory<u32>(esi + 0x2F0);
    eax = memory<u32>(edi + 0x900);
    { const u32 left = eax, right = 4, result = u32(left - right); zero = result == 0; }
    ebp = pop(c);
    ebx = pop(c);
    if (zero) goto at99EA6F;
    if (eax != 5) goto at99EA84;
at99EA6F:
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2F4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99EB8C;
at99EA84:
    if (memory<u8>(esi + 0x26C) == 0) goto at99EB8C;
    fpu.push(memory<float>(edi + 0x908));
    memory<float>(esp + 0x64) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x64));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D70));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (!carry && !zero) goto at99EABD;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D1F3D0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99EB8C;
    goto at99EABF;
at99EABD:
     fpu.drop();
at99EABF:
    if (memory<u8>(esi + 0x288) == 0) goto at99EAD2;
    { const u32 bits = memory<u32>(esi + 0x284); x1 = {}; x1.u[0] = bits; }
    goto at99EADA;
at99EAD2:
    { const u32 bits = memory<u32>(esi + 0x280); x1 = {}; x1.u[0] = bits; }
at99EADA:
    if (!(x1.f[0] > x2.f[0])) goto at99EAE4;
    x0 = x1;
    goto at99EAEB;
at99EAE4:
    x0 = x4;
    x0.f[0] -= x1.f[0];
at99EAEB:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D1F3C8); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at99EB8C;
    if (memory<u8>(esi + 0x2A0) == 0) goto at99EB0F;
    { const u32 bits = memory<u32>(esi + 0x29C); x0 = {}; x0.u[0] = bits; }
    goto at99EB17;
at99EB0F:
    { const u32 bits = memory<u32>(esi + 0x298); x0 = {}; x0.u[0] = bits; }
at99EB17:
    if (x0.f[0] > x2.f[0]) goto at99EB23;
    x4.f[0] -= x0.f[0];
    x0 = x4;
at99EB23:
    if (!(x1.f[0] > x0.f[0])) goto at99EB8C;
    ecx = esi + 0x28C;
    enter(c, esp, game::exe::fn::planes::BSP_PilotBot_OverrideOrValue, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x967);  // PilotBot_OverrideOrValue
    memory<float>(esp + 0x64) = float(fpu.pop());
    ecx = esp + 0x64;
    enter(c, esp, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, game::exe::fn::planes::BSP_PilotBot_RollLimitFromPitchError + 0x974);  // Math_AbsFloatByRef_Provisional
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F3C8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99EB89;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3958); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esp + 0x40))) goto at99EB89;
    ecx = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(ecx + 0x5FC);
    eax = memory<u32>(edx + 0x908);
    setLow(ecx, (eax == memory<u32>(edi + 0x54)) ? 1 : 0);
    memory<u8>(edi + 0x520) = u8(u8(ecx));
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E2EC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
at99EB89:
    x2 = {};
at99EB8C:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE81A8); x0 = {}; x0.u[0] = bits; }
    edi = pop(c);
    memory<u32>(esi + 0x260) = x0.u[0];
    memory<u32>(esi + 0x264) = x2.u[0];
    esi = pop(c);
    esp += 0x58u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_PilotBot_PlanControls), "auto_ai", "PilotBot_PlanControls", enter_99D300},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0099D300 = &::game::xai99d300c::enter_99D300; extern "C" void k3_0099D300(x32::Cpu& c) { k3a_0099D300(c); }   // K3 direct target (batch 6: adapter of this module)
