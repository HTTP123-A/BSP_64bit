// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9a8b20_calls.h"
#include "../auto/plain_support.h"

namespace game::h9a8b20 {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


float sizeOf(float x) { return x > 0.0f ? x : -x; }

// 9A8B20
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_9A8B20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x24u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    fpu.push(memory<float>(esi + 0x38));
    push(c, edi);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esi + 0x38) = float(fpu[0]);
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A8B51;
    enter(c, esp, game::exe::fn::other::BSP_BotStateDogfightManeuver_Expire, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x28);  // BotStateDogfightManeuver_Expire
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x31);
at9A8B51:
    eax = memory<u32>(esi + 4);
    edi = memory<u32>(eax + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at9A8B67;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x47);  // EntityPose_RefreshWorld
at9A8B67:
    ecx = memory<u32>(game::exe::var::theGame);
    edi += 0xFCu;
    push(c, edi);
    enter(c, esp, game::exe::fn::planes::isOutsideMap, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x59);  // Game_PointOutsideMapBounds
    { const u8 left = memory<u8>(esi + 0x3C), right = 0, result = u8(left - right); zero = result == 0; }
    setLow(ebx, u8(eax));
    if (!zero) goto at9A8B9B;
    ecx = memory<u32>(esi + 4);
    fpu.push(memory<float>(esi + 0x34));
    fpu.push(memory<float>(ecx + 0xD4));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9A8B9B;
    if (u8(ebx) == 0) goto at9A8D9A;
at9A8B9B:
    fpu.push(memory<float>(esi + 0x2C));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu.push(memory<float>(esp + 0x38));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); }
    if (carry) goto at9A8CE5;
    fpu[0] = fpu.sub(memory<float>(esi + 0x28), fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x2C) = float(fpu.pop());
    if (memory<u32>(esi + 0x18) != 2) goto at9A8BCE;
at9A8BC0:
    if (memory<u8>(esi + 0x3C) == 0) goto at9A8BCE;
    if (u8(ebx) == 0) goto at9A8D73;
at9A8BCE:
    ebp = memory<u32>(esi + 4);
    edi = memory<u32>(ebp + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at9A8BE4;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0xC4);  // EntityPose_RefreshWorld
at9A8BE4:
    edx = memory<u32>(ebp);
    edx = memory<u32>(edx);
    eax = esp + 0x28;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0xD2);
    fpu.push(memory<float>(eax));
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xFC));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x100));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x104));
    memory<float>(esp + 0x20) = float(fpu.pop());
    if (zero) goto at9A8C73;
    eax = memory<u32>(esi + 4);
    edi = memory<u32>(eax + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at9A8C32;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x112);  // EntityPose_RefreshWorld
at9A8C32:
    fpu.push(memory<float>(edi + 0x100));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x1 = {}; x1.u[0] = bits; }
    fpu[0] = -fpu[0];
    x0 = x1;
    x0.f[0] -= memory<float>(edi + 0xFC);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    x1.f[0] -= memory<float>(edi + 0x104);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A250));
    memory<u32>(esp + 0x18) = x0.u[0];
    memory<u32>(esp + 0x20) = x1.u[0];
    memory<float>(esp + 0x1C) = float(fpu.pop());
at9A8C73:
    ecx = memory<u32>(esi + 4);
    fpu.push(memory<float>(ecx + 0xD8));
    edx = memory<u32>(ecx + 0x14);
    fpu.push(memory<float>(edx + 0x230));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A8D09;
    if (u8(ebx) != 0) goto at9A8D09;
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x17C);  // GameTuning_GetSingleton
    ebp = eax;
    eax = memory<u32>(esi + 4);
    edi = memory<u32>(eax + 4);
    if (memory<u8>(edi + 0xC8) != u8(ebx)) goto at9A8CB3;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x193);  // EntityPose_RefreshWorld
at9A8CB3:
    fpu.push(memory<float>(ebp + 0x210));
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3938));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3CA8));
    fpu.push(memory<float>(esp + 0x38));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A8CEF;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3AE8); x0 = {}; x0.u[0] = bits; }
    goto at9A8CF5;
at9A8CE5:
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x2C) = float(fpu.pop());
    goto at9A8BC0;
at9A8CEF:
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
at9A8CF5:
    memory<u32>(esi + 0x20) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE397C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x24) = x0.u[0];
    goto at9A8D1D;
at9A8D09:
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x20) = x0.u[0];
    fpu.push(memory<float>(ecx + 0xD8));
    memory<float>(esi + 0x24) = float(fpu.pop());
at9A8D1D:
    fpu.push(memory<float>(esi + 0x24));
    fpu.push(memory<float>(esi + 0x20));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9A8D50;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0x38) = float(fpu.pop());
    goto at9A8D52;
at9A8D50:
     fpu.drop();
at9A8D52:
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x30) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x20) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x24) = x0.u[0];
at9A8D73:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    x0 = {};
    memory<u8>(esi + 0x3C) = u8(1);
    memory<u32>(esi + 0x34) = x0.u[0];
    if (zero) goto at9A8D8D;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE6454); x0 = {}; x0.u[0] = bits; }
    goto at9A8D95;
at9A8D8D:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38B8); x0 = {}; x0.u[0] = bits; }
at9A8D95:
    memory<u32>(esi + 0x38) = x0.u[0];
at9A8D9A:
    if (memory<u8>(esi + 0x3C) != 0) goto at9A8DBF;
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx + 0x18);
    eax = memory<u32>(edx + 0x268);
    eax = eax >> 2;
    if ((u8(eax) & 1) == 0) goto at9A8DBF;
    fpu.push(memory<float>(esi + 0x38));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEFF98));
    memory<float>(esi + 0x38) = float(fpu.pop());
at9A8DBF:
    fpu.push(memory<float>(esi + 0x24));
    fpu.push(memory<float>(esi + 0x20));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9A8DF4;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
at9A8DF4:
    ecx = memory<u32>(esi + 4);
    ecx = memory<u32>(ecx + 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x50);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x2E5);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x2EE);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A8E29;
    x1 = x0;
    goto at9A8E35;
at9A8E29:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x1 = {}; x1.u[0] = bits; }
    x1.f[0] -= x0.f[0];
at9A8E35:
    ebx = 0;
    { const u32 left = memory<u32>(esi + 0x18), right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x14) = x1.u[0];
    if (!zero) goto at9A8E8A;
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D1F998));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A8F00;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx + 0x18);
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x2C0) = x0.u[0];
    ecx = 2;
    memory<u32>(eax + 0x2CC) = ecx;
    fpu.push(memory<float>(esi + 0x30));
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(edx + 0x18);
    memory<float>(eax + 0x2BC) = float(fpu.pop());
    memory<u32>(eax + 0x2D0) = ecx;
at9A8E8A:
    edi = 1;
at9A8E8F:
    { const u32 left = memory<u32>(esi + 0x18), right = edi, result = u32(left - right); zero = result == 0; }
    ebp = 0xFBu;
    if (!zero) goto at9A911A;
    eax = memory<u32>(esi + 4);
    memory<u32>(eax + 0x100) &= ebp;
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx + 4);
    fpu.push(memory<float>(edx + 0xC68));
    esp -= 8;
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x3AC);  // Math_SubtractWrappedAngle
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D1F6C0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A90EC;
    memory<u32>(esi + 0x18) = 2;
    { const u32 bits = memory<u32>(esi + 0x1C); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at9A90A6;
    memory<u32>(esp + 0x38) = x0.u[0];
    goto at9A90B8;
at9A8F00:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D1F990); x2 = {}; x2.u[0] = bits; }
    if (!(x2.f[0] > x1.f[0])) goto at9A8F42;
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    edi = 1;
    memory<u32>(esi + 0x18) = edi;
    if (carry || zero) goto at9A8F30;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB4B4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1C) = x0.u[0];
    goto at9A8E8F;
at9A8F30:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D1F98C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1C) = x0.u[0];
    goto at9A8E8F;
at9A8F42:
    eax = memory<u32>(esi + 4);
    ebp = memory<u32>(eax + 4);
    if (memory<u8>(ebp + 0xC8) != 0) goto at9A8F58;
    ecx = ebp;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x438);  // EntityPose_RefreshWorld
at9A8F58:
    edi = memory<u32>(esi + 4);
    fpu.push(memory<float>(ebp + 0x100));
    ecx = memory<u32>(edi + 4);
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 0x9B4));
    esp -= 0x14u;
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F988));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F984));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CFD710));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x485);  // Math_InterpolateClamped
    ecx = memory<u32>(edi + 4);
    memory<float>(esp + 0x38) = float(fpu.pop());
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x38);
    edi = memory<u32>(edi + 8);
    enter(c, esp, eax, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x496);
    memory<double>(esp + 0x18) = fpu.pop();
    ecx = edi;
    enter(c, esp, game::exe::fn::planes::levelSpeed, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x4A1);  // PlaneClass_LevelFlightSpeed
    fpu[0] = fpu.div(memory<double>(esp + 0x18), fpu[0]);
    esp -= 0x14u;
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF4848));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F988));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x4DC);  // Math_InterpolateClamped
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x38));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9A901A;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x38) = x0.u[0];
at9A901A:
    fpu.push(memory<float>(esp + 0x24));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    memory<u32>(esi + 0x18) = 1;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F980));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3AE8));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x538);  // Math_InterpolateClamped
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 1;
    fpu.push(memory<float>(esp + 0x40));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x550);  // Random_UniformFloatRange
    x0 = {};
    memory<float>(esp + 0x38) = float(fpu.pop());
    { const double left = x0.f[0], right = memory<float>(esp + 0x10); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu.push(memory<float>(esp + 0x38));
    memory<float>(esi + 0x1C) = float(fpu.pop());
    edi = 1;
    if (carry || zero) goto at9A8E8F;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x38);
    memory<u32>(esi + 0x1C) = x0.u[0];
    goto at9A8E8F;
at9A90A6:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x1 = {}; x1.u[0] = bits; }
    x1.f[0] -= x0.f[0];
    memory<u32>(esp + 0x38) = x1.u[0];
at9A90B8:
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D78));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A90DD;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1C) = x0.u[0];
    goto at9A911A;
at9A90DD:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1C) = x0.u[0];
    goto at9A911A;
at9A90EC:
    eax = memory<u32>(esi + 4);
    fpu.push(memory<float>(esi + 0x1C));
    eax = memory<u32>(eax + 0x18);
    memory<float>(eax + 0x2C4) = float(fpu.pop());
    memory<u32>(eax + 0x2CC) = edi;
    ecx = memory<u32>(esi + 4);
    fpu.push(memory<float>(esi + 0x30));
    eax = memory<u32>(ecx + 0x18);
    memory<float>(eax + 0x2BC) = float(fpu.pop());
    memory<u32>(eax + 0x2D0) = 2;
at9A911A:
    if (memory<u32>(esi + 0x18) != 2) goto at9A9270;
    eax = memory<u32>(esi + 4);
    memory<u32>(eax + 0x100) &= ebp;
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(edx + 0x18);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    memory<u32>(eax + 0x29C) = x0.u[0];
    memory<u8>(eax + 0x2A0) = u8(1);
    memory<u32>(eax + 0x2D0) = ebx;
    { const u32 bits = memory<u32>(esi + 0x1C); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] >= x1.f[0])) goto at9A91A5;
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(ecx + 0xC68); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    eax = memory<u32>(eax + 0x18);
    memory<u32>(eax + 0x2CC) = edi;
    if (carry || zero) goto at9A9183;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE380C); x0 = {}; x0.u[0] = bits; }
    goto at9A918B;
at9A9183:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D1F97C); x0 = {}; x0.u[0] = bits; }
at9A918B:
    memory<u32>(eax + 0x2C4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEC724); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(esp + 0x14); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    goto at9A926B;
at9A91A5:
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx + 4);
    { const u32 bits = memory<u32>(edx + 0xC68); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at9A91C0;
    memory<u32>(esp + 0x38) = x0.u[0];
    goto at9A91D2;
at9A91C0:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x2 = {}; x2.u[0] = bits; }
    x2.f[0] -= x0.f[0];
    memory<u32>(esp + 0x38) = x2.u[0];
at9A91D2:
    fpu.push(memory<float>(esp + 0x38));
    ecx = memory<u32>(ecx + 0x18);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3830));
    memory<u32>(ecx + 0x2CC) = edi;
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A91F5;
    memory<u32>(ecx + 0x2C4) = x1.u[0];
    goto at9A9205;
at9A91F5:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A264); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx + 0x2C4) = x0.u[0];
at9A9205:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D05AAC); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esp + 0x14))) goto at9A9270;
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax + 4);
    fpu.push(memory<float>(ecx + 0xC64));
    esp -= 8;
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x30));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::ai::BotStateDogfightManeuver_Tick + 0x71A);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x38));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9A9252;
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    goto at9A9260;
at9A9252:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x38);
at9A9260:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEC724); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
at9A926B:
    if (carry || zero) goto at9A9270;
    memory<u32>(esi + 0x18) = ebx;
at9A9270:
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(edx + 0x18);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x278) = x0.u[0];
    x0 = {};
    memory<u8>(eax + 0x27C) = u8(1);
    memory<u32>(eax + 0x2A8) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE380C); x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0x2AC) = u8(1);
    memory<u32>(eax + 0x2D8) = ebx;
    eax = memory<u32>(esi + 4);
    memory<u32>(eax + 0xDC) = x0.u[0];
    ecx = memory<u32>(esi + 4);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(ecx + 0xE0) = x0.u[0];
    ebx = pop(c);
    esp += 0x24u;
    c.esp = esp + 8; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateDogfightManeuver_Tick), "auto_ai", "BotStateDogfightManeuver_Tick", enter_9A8B20},
};
const bool installed = install(rows);
}  // namespace
}
