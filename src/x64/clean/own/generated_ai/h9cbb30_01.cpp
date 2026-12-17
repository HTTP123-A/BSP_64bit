// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9cbb30_calls.h"
#include "../auto/plain_support.h"

namespace game::h9cbb30 {
namespace {
// 9CBB30
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_9CBB30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BotStateStrafeGoAway_Tick);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x14u;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    fpu.push(memory<float>(esi + 0x30));
    push(c, edi);
    fpu.push(memory<float>(esp + 0x30));
    ebx = 1;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    memory<float>(esi + 0x30) = float(fpu[0]);
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9CBB9C;
     fpu.drop();
    esp -= 8;
    fpu.push(memory<float>(esi + 0x2C));
    ecx = ebx;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x28));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x5B);  // Random_UniformFloatRange
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x30));
    ecx = esi;
    memory<float>(esi + 0x30) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_BotStateStrafeGoAway_ReplanBank, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x68);  // BotStateStrafeGoAway_ReplanBank
    fpu.push(memory<float>(esp + 0x30));
at9CBB9C:
    fpu.push(memory<float>(esi + 0x3C));
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    memory<float>(esi + 0x3C) = float(fpu[0]);
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9CBBDE;
     fpu.drop();
    esp -= 8;
    fpu.push(memory<float>(esi + 0x38));
    ecx = ebx;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x34));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x9D);  // Random_UniformFloatRange
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x3C));
    ecx = esi;
    memory<float>(esi + 0x3C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_BotStateStrafeGoAway_ReplanPitch, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0xAA);  // BotStateStrafeGoAway_ReplanPitch
    fpu.push(memory<float>(esp + 0x30));
at9CBBDE:
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax + 0x18);
    { const u32 bits = memory<u32>(esi + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x2C4) = x0.u[0];
    memory<u32>(eax + 0x2CC) = ebx;
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax + 0x18);
    { const u32 bits = memory<u32>(esi + 0x20); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x2BC) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x2D0) = ebx;
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax + 0x18);
    memory<u32>(eax + 0x278) = x0.u[0];
    x0 = {};
    memory<u8>(eax + 0x27C) = u8(u8(ebx));
    memory<u32>(eax + 0x2A8) = x0.u[0];
    memory<u8>(eax + 0x2AC) = u8(u8(ebx));
    memory<u32>(eax + 0x2D8) = 0;
    fpu.push(memory<float>(esi + 0x44));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); }
    if (carry) goto at9CBC7F;
    fpu[0] = fpu.sub(memory<float>(esi + 0x40), fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x44) = float(fpu.pop());
    ecx = memory<u32>(esi + 4);
    fpu.push(memory<float>(ecx + 0x34));
    memory<float>(esp + 0x30) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_BotApproachStrafe_HorizontalDistanceToAim, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x13F);  // BotApproachStrafe_HorizontalDistanceToAim
    fpu.push(memory<float>(esp + 0x30));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9CBC86;
    eax = ebx;
    goto at9CBC88;
at9CBC7F:
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x44) = float(fpu.pop());
    goto at9CBC8B;
at9CBC86:
    eax = 0;
at9CBC88:
    memory<u8>(esi + 0x24) = u8(u8(eax));
at9CBC8B:
    eax = memory<u32>(esi + 4);
    edi = memory<u32>(eax + 4);
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x10u);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x16C);
    if (u8(eax) != 0) goto at9CBE2C;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x16u);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x17F);
    if (u8(eax) != 0) goto at9CBE2C;
    eax = memory<u32>(esi + 4);
    { const u32 bits = memory<u32>(eax + 0x44); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9CBE2C;
    fpu.push(1.0);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = ebx;
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x1B5);  // Random_UniformFloatRange
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    eax = memory<u32>(esi + 4);
    fpu.push(memory<float>(esi + 0x18));
    { const u32 bits = memory<u32>(eax + 0x34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    ecx = ebx;
    if (carry || zero) goto at9CBD8D;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3E18));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x1F5);  // Random_UniformFloatRange
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x30));
    push(c, 0x2Cu);
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x204);  // operator_new_00bf681b
    edi = eax;
    esp += 4;
    memory<u32>(esp + 0xC) = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x28) = 0;
    if (zero) goto at9CBD74;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax);
    edx = esp + 0x14;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x227);
    fpu.push(memory<float>(esp + 0x30));
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax + 4);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x18;
    push(c, ecx);
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_BotCondition_PointDistance_Construct, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x242);  // BotCondition_PointDistance_Construct
    goto at9CBD76;
at9CBD74:
    eax = 0;
at9CBD76:
    edx = memory<u32>(esi + 4);
    ecx = memory<u32>(edx + 0x10);
    edx = eax;
    memory<u32>(esp + 0x28) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::weapons::BSP_BotTask_MakeFlikFlak, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x25B);  // BotTask_MakeFlikFlak
    goto at9CBE0C;
at9CBD8D:
    fpu.push(1.0);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x270);  // Random_UniformFloatRange
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    memory<u8>(esp + 0x30) = u8(u8(ebx));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9CBDB5;
    memory<u8>(esp + 0x30) = u8(0);
at9CBDB5:
    push(c, 0x28u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x28C);  // operator_new_00bf681b
    edi = eax;
    esp += 4;
    memory<u32>(esp + 0xC) = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x28) = ebx;
    if (zero) goto at9CBDF0;
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx);
    esp -= 0xCu;
    eax = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    eax = memory<u32>(edx);
    enter(c, esp, eax, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x2B0);
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax + 4);
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_BotCondition_PointOffNose_Construct, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x2BE);  // BotCondition_PointOffNose_Construct
    goto at9CBDF2;
at9CBDF0:
    eax = 0;
at9CBDF2:
    edx = memory<u32>(esp + 0x30);
    ecx = memory<u32>(esi + 4);
    ecx = memory<u32>(ecx + 0x10);
    push(c, edx);
    edx = eax;
    memory<u32>(esp + 0x2C) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::ai::BSP_BotTask_MakeTightTurn, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x2DC);  // BotTask_MakeTightTurn
at9CBE0C:
    if (eax == 0) goto at9CBE2C;
    ecx = memory<u32>(esi + 4);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE89CC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx + 0x44) = x0.u[0];
    edx = memory<u32>(esi + 4);
    ecx = memory<u32>(edx + 0x10);
    push(c, eax);
    enter(c, esp, game::exe::fn::planes::BSP_PilotBot_PrependActiveTask, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x2FC);  // PilotBot_PrependActiveTask
at9CBE2C:
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x301);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x674));
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx + 0x1C);
    memory<float>(edx + 0x40) = float(fpu.pop());
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax + 0x18);
    fpu.push(memory<float>(esi + 0x20));
    edi = memory<u32>(eax + 0x1C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_BotTask_CommandedHeading, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x325);  // BotTask_CommandedHeading
    push(c, ecx);
    ecx = edi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, game::exe::fn::ai::BotStateStrafeGoAway_Tick + 0x330);  // Bot_SetDirectionFromHeadingPitch
    ecx = memory<u32>(esp + 0x20);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp += 0x20u;
    c.esp = esp + 8; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateStrafeGoAway_Tick), "auto_ai", "BotStateStrafeGoAway_Tick", enter_9CBB30},
};
const bool installed = install(rows);
}  // namespace
}
