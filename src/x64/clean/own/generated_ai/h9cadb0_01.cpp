// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9cadb0_calls.h"
#include "../auto/plain_support.h"

namespace game::h9cadb0 {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}



// 9CADB0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_9CADB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    word3C = ebx;
    word40 = ebp;
    word44 = esi;
    word48 = edi;
    edi = ecx;
    ebp = memory<u32>(edi + 4);
    ebx = memory<u32>(ebp + 4);
    { const u8 left = memory<u8>(ebx + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    esi = edi + 4;
    if (!zero) goto at9CADD2;
    ecx = ebx;
    enter(c, entry - 0x48, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateStrafeAttackRun_Tick + 0x22);  // EntityPose_RefreshWorld
at9CADD2:
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax);
    ecx = entry - 0xC;
    word4C = ecx;
    ecx = ebp;
    enter(c, entry - 0x4C, edx, game::exe::fn::ai::BotStateStrafeAttackRun_Tick + 0x30);
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x104));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0xFC));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9CAE2E;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    part<float>(word38, 0) = float(fpu.pop());
    goto at9CAE30;
at9CAE2E:
     fpu.drop();
at9CAE30:
    fpu.push(memory<float>(edi + 0x1C));
    x0 = {};
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); }
    if (carry) goto at9CAF52;
    fpu[0] = fpu.sub(memory<float>(edi + 0x18), fpu[0]);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D08); x1 = {}; x1.u[0] = bits; }
    word4C = 0;
    word24 = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB4B0); x1 = {}; x1.u[0] = bits; }
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    ecx = entry - 0x30;
    word50 = ecx;
    edx = entry - 0x18;
    memory<float>(edi + 0x1C) = float(fpu.pop());
    eax = memory<u32>(esi);
    word54 = edx;
    word20 = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D05804); x1 = {}; x1.u[0] = bits; }
    ecx = entry - 0xC;
    word58 = ecx;
    word1C = x1.u[0];
    word30 = x0.u[0];
    word2C = x0.u[0];
    word28 = x0.u[0];
    ecx = memory<u32>(eax + 4);
    edx = entry - 0x24;
    word5C = edx;
    word60 = ecx;
    ecx = memory<u32>(eax + 0xC);
    enter(c, entry - 0x60, game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, game::exe::fn::ai::BotStateStrafeAttackRun_Tick + 0x102);  // Bot_NearFieldUnitAvoidanceProbe
    fpu.push(part<float>(wordC, 0));
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], part<float>(word14, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC730));
    memory<float>(edi + 0x20) = float(fpu.pop());
at9CAED1:
    fpu.push(memory<float>(edi + 0x20));
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    part<float>(word50, 0) = float(fpu.pop());
    enter(c, entry - 0x50, game::exe::fn::math::addWrappedAngle, game::exe::fn::ai::BotStateStrafeAttackRun_Tick + 0x137);  // Math_AddWrappedAngle
    edx = memory<u32>(esi);
    part<float>(arg1, 0) = float(fpu.pop());
    eax = memory<u32>(edx + 0x18);
    fpu.push(part<float>(arg1, 0));
    memory<float>(eax + 0x2C0) = float(fpu.pop());
    memory<u32>(eax + 0x2CC) = 2;
    ecx = memory<u32>(esi);
    enter(c, entry - 0x48, game::exe::fn::other::BSP_BotApproachStrafe_HorizontalDistanceToAim, game::exe::fn::ai::BotStateStrafeAttackRun_Tick + 0x15B);  // BotApproachStrafe_HorizontalDistanceToAim
    part<float>(word38, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::settings::tuning, game::exe::fn::ai::BotStateStrafeAttackRun_Tick + 0x164);  // GameTuning_GetSingleton
    ebx = eax;
    eax = memory<u32>(esi);
    edi = memory<u32>(eax + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at9CAF2B;
    ecx = edi;
    enter(c, entry - 0x48, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateStrafeAttackRun_Tick + 0x17B);  // EntityPose_RefreshWorld
at9CAF2B:
    fpu.push(memory<float>(ebx + 0x210));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A390));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x100));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9CAF5C;
    x0 = {};
     fpu.drop();
    goto at9CAF7A;
at9CAF52:
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(edi + 0x1C) = float(fpu.pop());
    goto at9CAED1;
at9CAF5C:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D90));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9CAF74;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CFD710); x0 = {}; x0.u[0] = bits; }
    goto at9CAF7A;
at9CAF74:
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
at9CAF7A:
    arg1 = x0.u[0];
    enter(c, entry - 0x48, game::exe::fn::settings::tuning, game::exe::fn::ai::BotStateStrafeAttackRun_Tick + 0x1D5);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x658));
    eax += 0x658u;
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    fpu.push(part<float>(word34, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9CAFAA;
    { const u32 bits = word38; x0 = {}; x0.u[0] = bits; }
    goto at9CAFB0;
at9CAFAA:
    { const u32 bits = word34; x0 = {}; x0.u[0] = bits; }
at9CAFB0:
    fpu.push(part<float>(arg1, 0));
    word34 = x0.u[0];
    fpu[0] = fpu.div(fpu[0], part<float>(word34, 0));
    edi = memory<u32>(esi);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    part<float>(word5C, 0) = float(fpu.pop());
    enter(c, entry - 0x5C, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateStrafeAttackRun_Tick + 0x247);  // Math_InterpolateClamped
    part<float>(word4C, 0) = float(fpu.pop());
    ecx = esi;
    fpu.push(part<float>(word38, 0));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x38));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x40));
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude, game::exe::fn::ai::BotStateStrafeAttackRun_Tick + 0x26A);  // PilotBot_CommandCruiseAltitude
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx + 0x18);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE6650); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x278) = x0.u[0];
    x0 = {};
    setLow(ecx, 1);
    memory<u8>(eax + 0x27C) = u8(u8(ecx));
    memory<u32>(eax + 0x2A8) = x0.u[0];
    memory<u8>(eax + 0x2AC) = u8(u8(ecx));
    memory<u32>(eax + 0x2D8) = 0;
    enter(c, entry - 0x48, game::exe::fn::settings::tuning, game::exe::fn::ai::BotStateStrafeAttackRun_Tick + 0x2A7);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x670));
    edx = memory<u32>(esi);
    ecx = memory<u32>(edx + 0x1C);
    memory<float>(ecx + 0x40) = float(fpu.pop());
    esi = memory<u32>(esi);
    edi = memory<u32>(esi + 0x18);
    esi = memory<u32>(esi + 0x1C);
    ecx = edi;
    enter(c, entry - 0x48, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, game::exe::fn::ai::BotStateStrafeAttackRun_Tick + 0x2C4);  // PilotCommand_GetPitchTargetOrLive
    word4C = ecx;
    ecx = edi;
    part<float>(word4C, 0) = float(fpu.pop());
    enter(c, entry - 0x4C, game::exe::fn::ai::BSP_BotTask_CommandedHeading, game::exe::fn::ai::BotStateStrafeAttackRun_Tick + 0x2CF);  // BotTask_CommandedHeading
    word50 = ecx;
    ecx = esi;
    part<float>(word50, 0) = float(fpu.pop());
    enter(c, entry - 0x50, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, game::exe::fn::ai::BotStateStrafeAttackRun_Tick + 0x2DA);  // Bot_SetDirectionFromHeadingPitch
    edi = word48;
    esi = word44;
    ebp = word40;
    ebx = word3C;
    c.esp = entry + 8; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateStrafeAttackRun_Tick), "auto_ai", "BotStateStrafeAttackRun_Tick", enter_9CADB0},
};
const bool installed = install(rows);
}  // namespace
}
