// xships92e8c0_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships92e8c0_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xships92e8c0_lc5 {
namespace {
// 92E8C0
// to be polished: plain form, because: plain form asked for
void enter_92E8C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x58u;
    fpu.push(memory<float>(esp + 0x60));
    push(c, esi);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    push(c, edi);
    esi = ecx;
    esp -= 8;
    memory<float>(esp + 0x18) = float(fpu.pop());
    edi = esi + 0x80;
    fpu.push(memory<float>(esp + 0x18));
    ecx = edi;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x6C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::stepTowards, game::exe::fn::unitController::applySteering + 0x34);  // Math_StepTowards
    ecx = memory<u32>(esi + 0x2C);
    enter(c, esp, game::exe::fn::object::fieldAt8Accessor, game::exe::fn::unitController::applySteering + 0x3C);  // Object_FieldAt8Accessor
    ecx = memory<u32>(eax + 0xC);
    edx = memory<u32>(eax + 0x10);
    memory<u32>(esp + 0x30) = ecx;
    ecx = memory<u32>(eax + 0x14);
    memory<u32>(esp + 0x38) = ecx;
    ecx = memory<u32>(eax + 0x1C);
    memory<u32>(esp + 0x34) = edx;
    edx = memory<u32>(eax + 0x18);
    memory<u32>(esp + 0x1C) = ecx;
    ecx = memory<u32>(eax);
    memory<u32>(esp + 0x18) = edx;
    edx = memory<u32>(eax + 0x20);
    memory<u32>(esp + 0x24) = ecx;
    memory<u32>(esp + 0x20) = edx;
    edx = memory<u32>(eax + 4);
    eax = memory<u32>(eax + 8);
    ecx = esp + 0x54;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x2C);
    memory<u32>(esp + 0x2C) = edx;
    memory<u32>(esp + 0x30) = eax;
    enter(c, esp, game::exe::fn::ships::fn_C31F20, game::exe::fn::unitController::applySteering + 0x87);
    fpu.push(memory<float>(edi));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ship::yawRateNow, game::exe::fn::unitController::applySteering + 0x95);  // UnitInstance_ComputeYawRateFromRudder
    fpu[0] = -fpu[0];
    memory<float>(esp + 8) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0xC));
    ecx = memory<u32>(esi + 0x1C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_UnitInstance_ApplyPropellerTurnAssist, game::exe::fn::unitController::applySteering + 0xAB);  // UnitInstance_ApplyPropellerTurnAssist
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu.push(memory<float>(esp + 0x58));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x54));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x30));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x38));
    fpu.push(memory<float>(esp + 0x5C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x64) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x1C));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x24));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x2C));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    ecx = memory<u32>(esi + 0x1C);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0xEu);
    memory<float>(esp + 0x14) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::unitController::applySteering + 0x119);
    if (u8(eax) == 0) goto at92EA75;
    fpu.push(memory<float>(esp + 0x1C));
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Geometry_AsinClamped, game::exe::fn::unitController::applySteering + 0x12E);  // Geometry_AsinClamped
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    { const u32 bits = memory<u32>(esp + 0xC); x1 = {}; x1.u[0] = bits; }
    fpu.push(memory<float>(esp + 0xC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at92EA09;
    x0 = x1;
    goto at92EA15;
at92EA09:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= x1.f[0];
at92EA15:
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D05AA8))) goto at92EA73;
    x0 = {};
    if (!(x0.f[0] > x1.f[0])) goto at92EA30;
    memory<u32>(esp + 0xC) = 0xFFFFFFFFu;
    goto at92EA45;
at92EA30:
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0xC) = 1;
    if (!carry && !zero) goto at92EA45;
    memory<u32>(esp + 0xC) = 0;
at92EA45:
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<s32>(esp + 0xC));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D19628));
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x68));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DC0));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at92EA75;
at92EA73:
     fpu.drop();
at92EA75:
    fpu.push(memory<float>(esp + 0x68));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x64));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 8));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x68) = float(fpu.pop());
    ecx = memory<u32>(esp + 0x68);
    ecx &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x68) = ecx;
    fpu.push(memory<float>(esp + 0x68));
    fpu.push(memory<float>(esp + 0xC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at92EAC3;
    { const u32 bits = memory<u32>(esp + 8); x0 = {}; x0.u[0] = bits; }
    fpu[2] = fpu[0]; fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    memory<u32>(esp + 0x64) = x0.u[0];
     fpu.drop();
    goto at92EAD3;
at92EAC3:
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at92EACD;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    goto at92EACF;
at92EACD:
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
at92EACF:
    memory<float>(esp + 0x64) = float(fpu.pop());
at92EAD3:
    fpu.push(memory<float>(esp + 0x24));
    ecx = memory<u32>(esi + 0x2C);
    fpu.push(memory<float>(esp + 0x10));
    edx = esp + 0x3C;
    { const double copy = fpu[0]; fpu.push(copy); }
    push(c, edx);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x30));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<float>(esp + 0x18));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x24));
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu.push(memory<float>(esp + 0x68));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x3C));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x44));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x48));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x4C));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x50));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x54));
    memory<float>(esp + 0x48) = float(fpu.pop());
    enter(c, esp, game::exe::fn::physics::setSpin, game::exe::fn::unitController::applySteering + 0x2D4);  // Dyn_Body_SetAngularVelocity
    edi = pop(c);
    esi = pop(c);
    esp += 0x58u;
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::unitController::applySteering), "lanec_ships", "UnitController_ApplySteering", enter_92E8C0},
};
const bool installed = install(rows);
}  // namespace
}
