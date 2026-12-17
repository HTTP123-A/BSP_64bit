// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h7b5430_calls.h"
#include "../auto/plain_support.h"

namespace game::h7b5430 {
namespace {
// 7B5430
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_7B5430(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x24u;
    push(c, ebx);
    push(c, ebp);
    ebp = ecx;
    ecx = memory<u32>(ebp + 4);
    eax = memory<u32>(ecx + 0x18);
    fpu.push(memory<float>(ecx + 0x48));
    push(c, esi);
    memory<float>(eax + 0x2B4) = float(fpu.pop());
    esi = ebp + 4;
    memory<u8>(eax + 0x2B0) = u8(0);
    ebx = 1;
    memory<u32>(eax + 0x2D8) = ebx;
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax);
    push(c, edi);
    edx = esp + 0x28;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ai::BotStateRocketAim_Tick + 0x3A);
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::planes::BSP_PilotBot_CommandHeadingToPoint, game::exe::fn::ai::BotStateRocketAim_Tick + 0x46);  // PilotBot_CommandHeadingToPoint
    edx = memory<u32>(esi);
    edi = memory<u32>(edx + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at7B548B;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateRocketAim_Tick + 0x5B);  // EntityPose_RefreshWorld
at7B548B:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax);
    edx = esp + 0x28;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ai::BotStateRocketAim_Tick + 0x68);
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xFC));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x100));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x104));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<float>(esp + 0x24));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(0.0);
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7B54FF;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at7B550A;
at7B54FF:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0x10) = x0.u[0];
at7B550A:
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<float>(esp + 0x10));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx + 0x18);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<u32>(eax + 0x2D0) = ebx;
    memory<float>(eax + 0x2BC) = float(fpu.pop());
    edx = memory<u32>(esi);
    edi = memory<u32>(edx + 4);
    if (memory<u8>(edi + 0x10C) != 0) goto at7B5564;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateRocketAim_Tick + 0x11D);  // EntityPose_RefreshWorld
    edx = edi + 0xCC;
    ecx = edi + 0x110;
    memory<u8>(edi + 0x10C) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::math::invertAffine, game::exe::fn::ai::BotStateRocketAim_Tick + 0x134);  // Matrix_BuildOrthogonalScaledAffineInverse
at7B5564:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax);
    edx = esp + 0x28;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ai::BotStateRocketAim_Tick + 0x141);
    edi += 0x110u;
    push(c, edi);
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::ai::BotStateRocketAim_Tick + 0x156);  // Vector3f_TransformAffinePoint
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<float>(esp + 0x1C));
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x24));
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    memory<u32>(esp + 0x2C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7B55ED;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at7B55F8;
at7B55ED:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0x10) = x0.u[0];
at7B55F8:
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC9D8));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7B561C;
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    goto at7B5622;
at7B561C:
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
at7B5622:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    push(c, ecx);
    ecx = memory<u32>(esi);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::render::BSP_BotApproachRocket_SetLeadFromFlightTime, game::exe::fn::ai::BotStateRocketAim_Tick + 0x207);  // BotApproachRocket_SetLeadFromFlightTime
    edi = memory<u32>(esi);
    { const u32 left = memory<u32>(edi + 0xD4), right = 0, result = u32(left - right); zero = result == 0; }
    x0 = {};
    setLow(edx, (zero) ? 1 : 0);
    { const double left = x0.f[0], right = memory<float>(esp + 0x24); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u8>(ebp + 0x1C) = u8(u8(edx));
    if (!carry && !zero) goto at7B5661;
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(edi + 0x3C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at7B5661;
    ecx = 0;
    goto at7B5663;
at7B5661:
    ecx = ebx;
at7B5663:
    fpu.push(memory<float>(ebp + 0x18));
    memory<u8>(ebp + 0x1D) = u8(u8(ecx));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    memory<float>(ebp + 0x18) = float(fpu[0]);
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7B5733;
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(edi + 0x38));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7B5733;
    if (u8(edx) != 0) goto at7B5733;
    if (u8(ecx) != 0) goto at7B5733;
    ecx = esp + 0x28;
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::ai::BotStateRocketAim_Tick + 0x284);  // Vector3_LengthFloatThreshold
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x10));
    eax = memory<u32>(edi + 0x14);
    fpu.push(memory<float>(eax + 0x110));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7B5733;
    ecx = memory<u32>(edi + 0xD4);
    fpu.push(memory<float>(eax + 0x108));
    ebx = memory<u32>(edi + 0x70);
    push(c, ecx);
    edx = esp + 0x2C;
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(esp + 0x3C) = ecx;
    push(c, edx);
    ecx = edi;
    enter(c, esp, game::exe::fn::weapons::BSP_BotApproachRocket_GetBodyAimOffset, game::exe::fn::ai::BotStateRocketAim_Tick + 0x2BA);  // BotApproachRocket_GetBodyAimOffset
    ecx = memory<u32>(esp + 0x3C);
    push(c, eax);
    push(c, ebx);
    ecx += 0x468u;
    enter(c, esp, game::exe::fn::weapons::BSP_Rocket_SetHomingTarget, game::exe::fn::ai::BotStateRocketAim_Tick + 0x2CB);  // Rocket_SetHomingTarget
    eax = memory<u32>(esi);
    ecx = memory<u32>(eax + 4);
    enter(c, esp, game::exe::fn::planes::releaseOrdnance, game::exe::fn::ai::BotStateRocketAim_Tick + 0x2D5);  // Unit_RequestOrdnanceRelease
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3814));
    ecx = memory<u32>(esi);
    edi = memory<u32>(ecx + 0x14);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 1;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BotStateRocketAim_Tick + 0x2FA);  // Random_UniformFloatRange
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x10C));
    memory<float>(ebp + 0x18) = float(fpu.pop());
at7B5733:
    edx = memory<u32>(esi);
    fpu.push(memory<float>(esp + 0x18));
    eax = memory<u32>(edx + 0x1C);
    x0 = {};
    memory<u32>(eax + 0x40) = x0.u[0];
    esi = memory<u32>(esi);
    ecx = memory<u32>(esi + 0x18);
    esi = memory<u32>(esi + 0x1C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_BotTask_CommandedHeading, game::exe::fn::ai::BotStateRocketAim_Tick + 0x325);  // BotTask_CommandedHeading
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, game::exe::fn::ai::BotStateRocketAim_Tick + 0x330);  // Bot_SetDirectionFromHeadingPitch
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x24u;
    c.esp = esp + 8; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateRocketAim_Tick), "auto_ai", "BotStateRocketAim_Tick", enter_7B5430},
};
const bool installed = install(rows);
}  // namespace
}
