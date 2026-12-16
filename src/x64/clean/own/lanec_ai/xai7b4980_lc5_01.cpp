// xai7b4980_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai7b4980_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xai7b4980_lc5 {
namespace {
// 7B4980
// to be polished: plain form, because: plain form asked for
void enter_7B4980(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x54u;
    push(c, ebx);
    ebx = ecx;
    ecx = memory<u32>(ebx + 4);
    eax = memory<u32>(ecx + 0x18);
    fpu.push(memory<float>(ecx + 0x48));
    push(c, esi);
    memory<float>(eax + 0x2B4) = float(fpu.pop());
    esi = ebx + 4;
    memory<u8>(eax + 0x2B0) = u8(0);
    memory<u32>(eax + 0x2D8) = 1;
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax);
    push(c, edi);
    edx = esp + 0x30;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::weapons::BSP_BotStateRocketGoTowards_Tick_Provisional + 0x38);
    ecx = memory<u32>(esi);
    edi = memory<u32>(ecx + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at7B49CD;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotStateRocketGoTowards_Tick_Provisional + 0x4D);  // EntityPose_RefreshWorld
at7B49CD:
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xFC));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x100));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x104));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    memory<double>(esp + 0x18) = fpu[0];
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    memory<double>(esp + 0xC) = fpu[0];
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.add(fpu[0], fpu[2]);
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7B4A52;
    fpu[1] = fpu[0]; fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<double>(esp + 0x18));
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<double>(esp + 0xC));
    goto at7B4A57;
at7B4A52:
    x0 = {};
     fpu.drop();
at7B4A57:
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<u32>(ebx + 0x18) = x0.u[0];
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7B4A8B;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x20) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    goto at7B4A90;
at7B4A8B:
    x0 = {};
     fpu.drop();
at7B4A90:
    fpu.push(memory<float>(esp + 0x2C));
    memory<u32>(ebx + 0x1C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x24));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at7B4ACA;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0x18) = float(fpu.pop());
    goto at7B4ACC;
at7B4ACA:
     fpu.drop();
at7B4ACC:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3808); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi);
    push(c, 0);
    memory<u32>(esp + 0x40) = x0.u[0];
    memory<u32>(esp + 0x44) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE397C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x10;
    push(c, edx);
    ecx = esp + 0x5C;
    push(c, ecx);
    memory<u32>(esp + 0x50) = x0.u[0];
    x0 = {};
    edx = esp + 0x54;
    push(c, edx);
    memory<u32>(esp + 0x1C) = x0.u[0];
    memory<u32>(esp + 0x20) = x0.u[0];
    memory<u32>(esp + 0x24) = x0.u[0];
    edx = memory<u32>(eax + 4);
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = memory<u32>(eax + 0xC);
    push(c, edx);
    enter(c, esp, game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, game::exe::fn::weapons::BSP_BotStateRocketGoTowards_Tick_Provisional + 0x1A7);  // Bot_NearFieldUnitAvoidanceProbe
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A270));
    x0 = {};
    memory<u32>(esp + 0x20) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x48); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC) = x0.u[0];
    eax = memory<u32>(esp + 0xC);
    eax &= 0x7FFFFFFFu;
    memory<u32>(esp + 0xC) = eax;
    fpu.push(memory<float>(esp + 0xC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7B4BB1;
    fpu.push(memory<float>(esp + 0x48));
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x58));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x5C));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0xC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7B4B7F;
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    goto at7B4B8D;
at7B4B7F:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0xC);
at7B4B8D:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    memory<u32>(esp + 0xC) = x0.u[0];
    fpu.push(memory<float>(esp + 0xC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7B4BAF;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D057E0));
    memory<float>(esp + 0x20) = float(fpu.pop());
    goto at7B4BB1;
at7B4BAF:
     fpu.drop();
at7B4BB1:
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3828));
    fpu[1] = std::fmod(fpu[1], fpu[0]); fpu.drop();  // fmod
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
    if (carry) goto at7B4BF2;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0xC) = float(fpu.pop());
    goto at7B4C0E;
at7B4BF2:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D28));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7B4C0C;
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0xC) = float(fpu.pop());
    goto at7B4C0E;
at7B4C0C:
     fpu.drop();
at7B4C0E:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx + 0x18);
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x2C0) = x0.u[0];
    memory<u32>(eax + 0x2CC) = 2;
    edx = memory<u32>(esi);
    ecx = memory<u32>(edx + 4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x50);
    enter(c, esp, edx, game::exe::fn::weapons::BSP_BotStateRocketGoTowards_Tick_Provisional + 0x2B7);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::weapons::BSP_BotStateRocketGoTowards_Tick_Provisional + 0x2CA);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7B4C70;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x20) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    goto at7B4C87;
at7B4C70:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x1 = x0;
    x1.f[0] -= memory<float>(esp + 0x18);
    memory<u32>(esp + 0x20) = x1.u[0];
at7B4C87:
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D057D8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7B4C9E;
    eax = 1;
    goto at7B4CA0;
at7B4C9E:
    eax = 0;
at7B4CA0:
    fpu.push(memory<float>(esp + 0x28));
    memory<u8>(ebx + 0x20) = u8(u8(eax));
    eax = memory<u32>(esi);
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x1C));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); }
    if (carry) goto at7B4D25;
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D78));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7B4D0F;
    { const u32 bits = memory<u32>(esp + 0x20); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x20) = x1.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0x18) = float(fpu.pop());
    goto at7B4D29;
at7B4D0F:
    { const u32 bits = memory<u32>(esp + 0x18); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x20) = x1.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0x18) = float(fpu.pop());
    goto at7B4D29;
at7B4D25:
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
at7B4D29:
    x0.f[0] -= memory<float>(esp + 0x18);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = esi;
    memory<u32>(esp) = x0.u[0];
    enter(c, esp, game::exe::fn::planes::BSP_PilotBot_CommandPitchToPoint_Provisional, game::exe::fn::weapons::BSP_BotStateRocketGoTowards_Tick_Provisional + 0x3C2);  // PilotBot_CommandPitchToPoint_Provisional
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::weapons::BSP_BotStateRocketGoTowards_Tick_Provisional + 0x3C7);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x678));
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx + 0x1C);
    memory<float>(edx + 0x40) = float(fpu.pop());
    esi = memory<u32>(esi);
    ecx = memory<u32>(esi + 0x18);
    esi = memory<u32>(esi + 0x1C);
    enter(c, esp, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, game::exe::fn::weapons::BSP_BotStateRocketGoTowards_Tick_Provisional + 0x3E2);  // PilotCommand_GetPitchTargetOrLive
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = esi;
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, game::exe::fn::weapons::BSP_BotStateRocketGoTowards_Tick_Provisional + 0x3F7);  // Bot_SetDirectionFromHeadingPitch
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp += 0x54u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_BotStateRocketGoTowards_Tick_Provisional), "lanec_ai", "BotStateRocketGoTowards_Tick_Provisional", enter_7B4980},
};
const bool installed = install(rows);
}  // namespace
}
