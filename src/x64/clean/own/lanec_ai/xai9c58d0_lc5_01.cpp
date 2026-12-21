// xai9c58d0_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9c58d0_lc5_calls.h"
#include "own/shared/attack_trace.h"
#include "../auto/plain_support.h"

namespace game::xai9c58d0_lc5 {
namespace {
// 9C58D0
// to be polished: plain form, because: plain form asked for
void enter_9C58D0(Cpu& c) {
    using namespace plain;
    constexpr auto aimLimit = game::exe::var::rdata::rdata_CE3880;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word10 = memory<u32>(entry - 0x10), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word24 = memory<u32>(entry - 0x24), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    u32 &word6C = memory<u32>(entry - 0x6C);
    x1 = {};
    word4C = ebx;
    word50 = ebp;
    word54 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 4);
    ebx = 0;
    memory<u32>(eax + 0xCC) = ebx;
    { const u32 bits = memory<u32>(esi + 0x1C); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); }
    word58 = edi;
    memory<u8>(esi + 0x19) = u8(1);
    word34 = x0.u[0];
    if (carry) goto at9C5906;
    fpu.push(part<float>(word34, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg1, 0));
    memory<float>(esi + 0x1C) = float(fpu.pop());
at9C5906:
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx + 4);
    { const u32 bits = memory<u32>(edx + 0xC68); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at9C5921;
    word38 = x0.u[0];
    goto at9C5933;
at9C5921:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x1 = {}; x1.u[0] = bits; }
    x1.f[0] -= x0.f[0];
    word38 = x1.u[0];
at9C5933:
    ecx = esi;
    enter(c, entry - 0x58, game::exe::fn::weapons::BSP_BotDiveBomb_AimHeading, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x6A);  // BotDiveBomb_AimHeading
    part<float>(word48, 0) = float(fpu.pop());
    edi = memory<u32>(esi + 4);
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = entry - 0x24;
    word5C = ecx;
    ecx = edi;
    enter(c, entry - 0x5C, edx, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x7E);
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xD8));
    ebp = memory<u32>(esi + 4);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xE0));
    edi = memory<u32>(ebp + 4);
    { const u8 left = memory<u8>(edi + 0xC8), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    part<float>(word10, 0) = float(fpu.pop());
    if (!zero) goto at9C597C;
    ecx = edi;
    enter(c, entry - 0x58, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0xAC);  // EntityPose_RefreshWorld
at9C597C:
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax);
    ecx = entry - 0x30;
    word5C = ecx;
    ecx = ebp;
    enter(c, entry - 0x5C, edx, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0xBA);
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xFC));
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x104));
    edi = memory<u32>(esi + 4);
    ebp = memory<u32>(edi + 4);
    { const u8 left = memory<u8>(ebp + 0xC8), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    part<float>(word1C, 0) = float(fpu.pop());
    if (!zero) goto at9C59B8;
    ecx = ebp;
    enter(c, entry - 0x58, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0xE8);  // EntityPose_RefreshWorld
at9C59B8:
    eax = memory<u32>(edi);
    fpu.push(memory<float>(ebp + 0x100));
    edx = memory<u32>(eax);
    memory<double>(entry - 0x30) = fpu.pop();
    ecx = entry - 0xC;
    word5C = ecx;
    ecx = edi;
    enter(c, entry - 0x5C, edx, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0xFF);
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(entry - 0x30), fpu[0]);
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu.push(part<float>(word1C, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9C5A11;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word3C, 0) = float(fpu.pop());
    goto at9C5A1C;
at9C5A11:
    x0 = {};
     fpu.drop();
    word3C = x0.u[0];
at9C5A1C:
    fpu.push(part<float>(word18, 0));
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9C5A53;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    goto at9C5A5E;
at9C5A53:
    x0 = {};
     fpu.drop();
    arg1 = x0.u[0];
at9C5A5E:
    fpu.push(part<float>(word1C, 0));
    fpu.push(part<float>(word24, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9C5A95;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
at9C5A95:
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    part<float>(word60, 0) = float(fpu.pop());
    enter(c, entry - 0x60, game::exe::fn::math::turnBetween, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x1D8);  // Math_SubtractWrappedAngle
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu.push(part<float>(word18, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9C5AE3;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
at9C5AE3:
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    part<float>(word60, 0) = float(fpu.pop());
    enter(c, entry - 0x60, game::exe::fn::math::turnBetween, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x226);  // Math_SubtractWrappedAngle
    ecx = memory<u32>(esi + 4);
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    fpu.push(memory<float>(ecx + 0xD4));
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 0x50));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu.push(part<float>(word3C, 0));
    if (carry || zero) goto at9C5B54;
    eax = memory<u32>(ecx + 4);
    { const u32 bits = memory<u32>(eax + 0xC64); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D20338))) goto at9C5B54;
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DC8));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DD8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9C5B54;
    edi = word58;
    fpu[1] = fpu[0]; fpu.drop();
    memory<u8>(esi + 0x19) = u8(u8(ebx));
     fpu.drop();
    memory<u8>(esi + 0x18) = u8(u8(ebx));
    esi = word54;
    ebp = word50;
    ebx = word4C;
    c.esp = entry + 8; return;
at9C5B54:
    { const u32 bits = word34; x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at9C5B6B;
    word3C = x0.u[0];
    goto at9C5B7D;
at9C5B6B:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x1 = {}; x1.u[0] = bits; }
    x1.f[0] -= x0.f[0];
    word3C = x1.u[0];
at9C5B7D:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3830));
    fpu.push(part<float>(word3C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C5BB8;
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C5BBC;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    part<float>(word60, 0) = float(fpu.pop());
    enter(c, entry - 0x60, game::exe::fn::math::addWrappedAngle, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x2E6);  // Math_AddWrappedAngle
    goto at9C5BBA;
at9C5BB8:
    fpu[1] = fpu[0]; fpu.drop();
at9C5BBA:
     fpu.drop();
at9C5BBC:
    fpu.push(part<float>(word40, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word30, 0) = float(fpu.pop());
    edi = memory<u32>(esi + 4);
    ecx = memory<u32>(edi + 4);
    { const u32 bits = memory<u32>(ecx + 0xC64); x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CEC728)) goto at9C5CEF;
    fpu.push(part<float>(word40, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word3C, 0) = float(fpu.pop());
    edi = memory<u32>(esi + 4);
    fpu.push(memory<float>(edi + 0xA8));
    ebp = memory<u32>(edi + 0x14);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word3C, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x5C));
    part<float>(word60, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0xAC));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x50));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x37E);  // Math_InterpolateClamped
    fpu[0] = fpu.sub(part<float>(word30, 0), fpu[0]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x60));
    part<float>(word60, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0xAC));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x50));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x3C7);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], part<float>(word30, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9C5CD0;
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 0x64));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(word3C, 0));
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C5CC6;
    { const u32 bits = word3C; x0 = {}; x0.u[0] = bits; }
    goto at9C5CF7;
at9C5CC6:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    goto at9C5CF7;
at9C5CD0:
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 0x68));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    fpu.push(part<float>(word3C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C5CEF;
    { const u32 bits = word3C; x0 = {}; x0.u[0] = bits; }
    goto at9C5CF7;
at9C5CEF:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
at9C5CF7:
    edi = memory<u32>(edi + 0x18);
    memory<u32>(edi + 0x29C) = x0.u[0];
    word48 = x0.u[0];
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u8>(edi + 0x2A0) = u8(1);
    memory<u32>(edi + 0x2D0) = ebx;
    if (carry || zero) goto at9C5D60;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D05AAC); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > part<float>(word38, 0))) goto at9C5D60;
    fpu.push(part<float>(word40, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    part<float>(word60, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69D0));
    goto at9C5D8B;
at9C5D60:
    fpu.push(part<float>(word34, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    part<float>(word60, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7804));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F400));
at9C5D8B:
    part<float>(word6C, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x4C3);  // Math_InterpolateClamped
    edx = memory<u32>(esi + 4);
    part<float>(word34, 0) = float(fpu.pop());
    eax = memory<u32>(edx + 0x18);
    { const u32 bits = word34; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x290) = x0.u[0];
    memory<u8>(eax + 0x294) = u8(1);
    memory<u32>(eax + 0x2CC) = ebx;
    ebp = memory<u32>(esi + 4);
    edi = memory<u32>(ebp + 4);
    if (memory<u8>(edi + 0x10C) != u8(ebx)) goto at9C5DE5;
    ecx = edi;
    enter(c, entry - 0x58, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x4FD);  // EntityPose_RefreshWorld
    edx = edi + 0xCC;
    ecx = edi + 0x110;
    memory<u8>(edi + 0x10C) = u8(1);
    enter(c, entry - 0x58, game::exe::fn::math::invertAffine, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x515);  // Matrix_BuildOrthogonalScaledAffineInverse
at9C5DE5:
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax);
    ecx = entry - 0xC;
    word5C = ecx;
    ecx = ebp;
    enter(c, entry - 0x5C, edx, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x523);
    edi += 0x110u;
    word5C = edi;
    ecx = entry - 0x18;
    word60 = ecx;
    ecx = eax;
    enter(c, entry - 0x60, game::exe::fn::ship::showImpact, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x536);  // Vector3f_TransformAffinePoint
    { const u32 bits = word10; x1 = {}; x1.u[0] = bits; }
    x0 = {};
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x2 = {}; x2.u[0] = bits; }
    if (carry || zero) goto at9C5E24;
    word34 = x1.u[0];
    goto at9C5E31;
at9C5E24:
    x3 = x2;
    x3.f[0] -= x1.f[0];
    word34 = x3.u[0];
at9C5E31:
    fpu.push(part<float>(word18, 0));
    edx = memory<u32>(esi + 4);
    fpu[0] = fpu.div(fpu[0], part<float>(word34, 0));
    eax = memory<u32>(edx + 0x18);
    memory<u8>(eax + 0x288) = u8(1);
    x1 = x2;
    word38 = x0.u[0];
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DB0));
    memory<float>(eax + 0x284) = float(fpu.pop());
    memory<u32>(eax + 0x2D4) = ebx;
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax + 4);
    x1.f[0] -= memory<float>(eax + 0xC64);
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    word40 = x1.u[0];
    if (carry || zero) goto at9C5F19;
    { const u32 bits = memory<u32>(eax + 0xC68); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9C5E9B;
    word34 = x1.u[0];
    goto at9C5EA8;
at9C5E9B:
    x0 = x2;
    x0.f[0] -= x1.f[0];
    word34 = x0.u[0];
at9C5EA8:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3830));
    fpu.push(part<float>(word34, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C5EC6;
    fpu.push(part<float>(word40, 0));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3D28), fpu[0]);
    part<float>(word40, 0) = float(fpu.pop());
at9C5EC6:
    fpu.push(part<float>(word40, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word34, 0) = float(fpu.pop());
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    edi = memory<u32>(eax + 8);
    eax = memory<u32>(edx + 0x38);
    enter(c, entry - 0x58, eax, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x610);
    fpu.push(part<float>(word40, 0));
    fpu[0] = fpu.div(fpu[0], memory<float>(edi + 0x1AC));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x2 = {}; x2.u[0] = bits; }
    x0 = {};
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(word34, 0));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word30, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word30, 0));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3938));
    part<float>(word38, 0) = float(fpu.pop());
at9C5F19:
    edi = memory<u32>(esi + 4);
    fpu.push(part<float>(word44, 0));
    fpu.push(memory<float>(edi + 0xA8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C5F4C;
    eax = memory<u32>(edi + 0x18);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE7638); x1 = {}; x1.u[0] = bits; }
    memory<u32>(eax + 0x278) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    goto at9C606A;
at9C5F4C:
    { const u32 bits = word48; x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9C5F5F;
    word34 = x1.u[0];
    goto at9C5F6C;
at9C5F5F:
    x0 = x2;
    x0.f[0] -= x1.f[0];
    word34 = x0.u[0];
at9C5F6C:
    ebp = memory<u32>(edi + 0x14);
    fpu.push(memory<float>(ebp + 0x54));
    fpu[0] = fpu.mul(fpu[0], part<float>(word34, 0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x48));
    part<float>(word60, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x44));
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word6C, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x6D3);  // Math_InterpolateClamped
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x4C));
    part<float>(word60, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x50));
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word6C, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, game::exe::fn::math::rampThroughTwo, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x700);  // Math_InterpolateClamped
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word38, 0));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D1F3F8));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C6000;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A238); x0 = {}; x0.u[0] = bits; }
    goto at9C6016;
at9C6000:
    { const u32 bits = word34; x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at9C6016;
    x0 = x1;
at9C6016:
    fpu.push(part<float>(word3C, 0));
    word40 = x0.u[0];
    fpu.push(part<float>(word40, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9C6030;
    { const u32 bits = word3C; x0 = {}; x0.u[0] = bits; }
at9C6030:
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu.push(part<float>(word48, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9C604E;
    { const u32 bits = word34; x1 = {}; x1.u[0] = bits; }
    goto at9C6054;
at9C604E:
    { const u32 bits = word48; x1 = {}; x1.u[0] = bits; }
at9C6054:
    eax = memory<u32>(edi + 0x18);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x2 = {}; x2.u[0] = bits; }
    memory<u32>(eax + 0x278) = x0.u[0];
    x0 = {};
at9C606A:
    memory<u8>(eax + 0x27C) = u8(1);
    memory<u32>(eax + 0x2A8) = x1.u[0];
    memory<u8>(eax + 0x2AC) = u8(1);
    memory<u32>(eax + 0x2D8) = ebx;
    ecx = memory<u32>(esi + 4);
    edi = memory<u32>(ecx + 4);
    if (memory<u8>(edi + 0xC8) != u8(ebx)) goto at9C60A6;
    ecx = edi;
    enter(c, entry - 0x58, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x7CB);  // EntityPose_RefreshWorld
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x2 = {}; x2.u[0] = bits; }
    x0 = {};
at9C60A6:
    ecx = memory<u32>(esi + 4);
    if (attack_trace::listener) {
        const float local = part<float>(arg1, 0), ceiling = memory<float>(ecx + 0xA8), timer = memory<float>(esi + 0x1C);
        attack_trace::listener->event(edi, "event=gate gate=dive A8=%.9g delay1C=%.9g local=%.9g flag18=%d test.height=%d test.delay=%d test.aim=%d",
            ceiling, timer, local, memory<u8>(esi + 0x18), memory<float>(edi + 0x100) < ceiling, timer <= 0,
            std::fabs(local) < memory<double>(aimLimit));
    }
    fpu.push(memory<float>(edi + 0x100));
    fpu.push(memory<float>(ecx + 0xA8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C611C;
    if (!(x0.f[0] >= memory<float>(esi + 0x1C))) goto at9C611C;
    { const u32 bits = arg1; x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9C60D4;
    arg1 = x1.u[0];
    goto at9C60DE;
at9C60D4:
    x2.f[0] -= x1.f[0];
    arg1 = x2.u[0];
at9C60DE:
    fpu.push(part<float>(arg1, 0));
    fpu.push(memory<double>(aimLimit));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C611C;
    ecx = memory<u32>(ecx + 4);
    enter(c, entry - 0x58, game::exe::fn::planes::releaseOrdnance, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x826);  // Unit_RequestOrdnanceRelease
    fpu.push(1.0);
    eax = memory<u32>(esi + 4);
    memory<u32>(eax + 0x2C) += 0xFFFFFFFFu;
    part<float>(word5C, 0) = float(fpu.pop());
    ecx = 1;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    part<float>(word60, 0) = float(fpu.pop());
    enter(c, entry - 0x60, game::exe::fn::random::between, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x849);  // Random_UniformFloatRange
    memory<float>(esi + 0x1C) = float(fpu.pop());
at9C611C:
    edx = memory<u32>(esi + 4);
    edi = memory<u32>(edx + 4);
    if (memory<u8>(edi + 0xC8) != u8(ebx)) goto at9C6131;
    ecx = edi;
    enter(c, entry - 0x58, game::exe::fn::entity::refreshWorld, game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick + 0x861);  // EntityPose_RefreshWorld
at9C6131:
    fpu.push(memory<float>(edi + 0x100));
    eax = memory<u32>(esi + 4);
    fpu.push(memory<float>(eax + 0xA8));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C6158;
    memory<u8>(esi + 0x18) = u8(1);
at9C6158:
    edi = word58;
    esi = word54;
    ebp = word50;
    ebx = word4C;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_BotStateDiveBombAimDive_Tick), "lanec_ai", "BotStateDiveBombAimDive_Tick", enter_9C58D0},
};
const bool installed = install(rows);
}  // namespace
}
