// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h9ed6b0_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9ed6b0 {
namespace {
// 9ED6B0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_9ED6B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C);
    u32 &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C);
    u32 &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C);
    u32 &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC);
    u32 &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC);
    u32 &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4), &wordC8 = memory<u32>(entry - 0xC8), &wordCC = memory<u32>(entry - 0xCC);
    u32 &wordD0 = memory<u32>(entry - 0xD0), &wordD4 = memory<u32>(entry - 0xD4), &wordD8 = memory<u32>(entry - 0xD8), &wordDC = memory<u32>(entry - 0xDC);
    fpu.push(part<float>(arg1, 0));
    wordC0 = ebx;
    wordC4 = ebp;
    wordC8 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 0x3FC);
    eax = memory<u32>(ecx + 0xB40);
    eax = eax * 0x54u;
    wordCC = edi;
    wordD0 = ecx;
    ecx -= eax;
    ecx += 0xAECu;
    part<float>(wordD0, 0) = float(fpu.pop());
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_UnitAiOrderSlot_Step, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x33);  // UnitAiOrderSlot_Step
    x0 = {};
    { const u32 bits = memory<u32>(esi + 0x300); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x2 = {}; x2.u[0] = bits; }
    memory<u32>(esi + 0x344) = x2.u[0];
    memory<u8>(esi + 0x358) = u8(0);
    memory<u32>(esi + 0x328) = x0.u[0];
    memory<u8>(esi + 0xA90) = u8(0);
    wordB0 = x1.u[0];
    if (carry) goto at9ED730;
    fpu.push(part<float>(wordB0, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg1, 0));
    memory<float>(esi + 0x300) = float(fpu.pop());
at9ED730:
    if (memory<u8>(esi + 0x3A5) == 0) goto at9ED759;
    ecx = memory<u32>(esi + 0x3FC);
    enter(c, entry - 0xCC, game::exe::fn::unit::isFormationFollower, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x94);  // Unit_IsFormationFollower
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x2 = {}; x2.u[0] = bits; }
    if (!zero) goto at9ED759;
    memory<u8>(esi + 0x3A5) = u8(u8(eax));
at9ED759:
    { const u32 bits = memory<u32>(esi + 0x368); x1 = {}; x1.u[0] = bits; }
    fpu.push(memory<float>(esi + 0x3C8));
    ecx = 0;
    memory<float>(esi + 0x340) = float(fpu.pop());
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); }
    memory<u8>(esi + 0x2FD) = u8(0);
    memory<u8>(esi + 0x2FE) = u8(0);
    memory<u32>(esi + 0x330) = x0.u[0];
    memory<u8>(esi + 0x36C) = u8(0);
    memory<u32>(esi + 0x304) = ecx;
    memory<u8>(esi + 0x338) = u8(u8(ecx));
    wordB0 = x1.u[0];
    if (carry) goto at9ED7B4;
    fpu.push(part<float>(wordB0, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg1, 0));
    memory<float>(esi + 0x368) = float(fpu.pop());
at9ED7B4:
    { const u32 bits = memory<u32>(esi + 0x360); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); }
    wordB0 = x1.u[0];
    if (carry) goto at9ED7D8;
    fpu.push(part<float>(wordB0, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg1, 0));
    memory<float>(esi + 0x360) = float(fpu.pop());
at9ED7D8:
    eax = memory<u32>(esi + 0x1C4);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x1 = {}; x1.u[0] = bits; }
    setLow(ebx, (eax == 3) ? 1 : 0);
    edi = 2;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word80, 3) = u8(u8(ebx));
    ebp = 1;
    if (zero) goto at9ED9FF;
    if (memory<u32>(esi + 0x1C8) != ecx) goto at9ED889;
    { const u32 bits = memory<u32>(esi + 0x1D0); x3 = {}; x3.u[0] = bits; }
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A270));
    wordB0 = x3.u[0];
    edx = wordB0;
    edx &= 0x7FFFFFFFu;
    wordB0 = edx;
    fpu.push(part<float>(wordB0, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9ED859;
    if (!(x3.f[0] > x0.f[0])) goto at9ED851;
    memory<u32>(esi + 0x1CC) = ebp;
at9ED841:
    if (memory<u32>(esi + 0x35C) == ebp) goto at9ED8BD;
    memory<u32>(esi + 0x35C) = ebp;
    goto at9ED8A5;
at9ED851:
    memory<u32>(esi + 0x1CC) = edi;
    goto at9ED897;
at9ED859:
    if (memory<u32>(esi + 0x35C) == ecx) goto at9ED87F;
    memory<u32>(esi + 0x35C) = ecx;
    memory<u32>(esi + 0x374) = x1.u[0];
    memory<u32>(esi + 0x384) = x0.u[0];
    memory<u32>(esi + 0x360) = x0.u[0];
at9ED87F:
    memory<u32>(esi + 0x1D0) = x0.u[0];
    goto at9ED8BD;
at9ED889:
    eax = memory<u32>(esi + 0x1CC);
    if (eax == ebp) goto at9ED841;
    if (eax != edi) goto at9ED8BD;
at9ED897:
    if (memory<u32>(esi + 0x35C) == edi) goto at9ED8BD;
    memory<u32>(esi + 0x35C) = edi;
at9ED8A5:
    memory<u32>(esi + 0x360) = x2.u[0];
    memory<u32>(esi + 0x384) = x0.u[0];
    memory<u32>(esi + 0x374) = x1.u[0];
at9ED8BD:
    if (memory<u32>(esi + 0x35C) != ecx) goto at9ED918;
    eax = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(eax + 0x1018);
    enter(c, entry - 0xCC, game::exe::fn::body::axisSpeed, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x226);  // UnitController_GetBodyAxisSpeed
    part<float>(wordB0, 0) = float(fpu.pop());
    eax = memory<u32>(esi + 0x3FC);
    fpu.push(part<float>(wordB0, 0));
    ecx = memory<u32>(eax + 0x538);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.div(fpu[0], memory<float>(ecx + 0x508));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x2 = {}; x2.u[0] = bits; }
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x9C8));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    memory<float>(esi + 0x32C) = float(fpu[0]);
    goto at9ED938;
at9ED918:
    { const u32 bits = memory<u32>(esi + 0x3E0); x0 = {}; x0.u[0] = bits; }
    wordB0 = x0.u[0];
    fpu.push(part<float>(wordB0, 0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0DD8));
    memory<u32>(esi + 0x32C) = x0.u[0];
at9ED938:
    { const u32 left = memory<u32>(esi + 0x1C4), right = 0, result = u32(left - right); zero = result == 0; }
    memory<float>(esi + 0x330) = float(fpu.pop());
    if (zero) goto at9ED952;
    fpu.push(memory<float>(esi + 0x1D8));
    goto at9ED9F9;
at9ED952:
    ecx = memory<u32>(esi + 0x3FC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x50);
    enter(c, entry - 0xCC, eax, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x2AF);
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3958); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(esi + 0x354); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<float>(esi + 0x324) = float(fpu[0]);
    if (carry || zero) goto at9ED986;
    memory<u32>(esi + 0x354) = x0.u[0];
at9ED986:
    if (memory<u32>(esi + 0x35C) != edi) goto at9ED9AB;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    part<float>(wordD0, 0) = float(fpu.pop());
    part<float>(wordD4, 0) = float(fpu.pop());
    enter(c, entry - 0xD4, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x2F3);  // Math_AddWrappedAngle
    memory<float>(esi + 0x324) = float(fpu.pop());
    goto at9ED9AD;
at9ED9AB:
     fpu.drop();
at9ED9AD:
    { const u32 bits = memory<u32>(esi + 0x324); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x3FC);
    wordA0 = x0.u[0];
    enter(c, entry - 0xCC, game::exe::fn::unitInstance::getCurrentCommandYawRate, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x316);  // UnitInstance_GetCurrentCommandYawRate
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    { const u8 left = memory<u8>(esi + 0x364), right = 0, result = u8(left - right); zero = result == 0; }
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    part<float>(wordD4, 0) = float(fpu.pop());
    if (zero) goto at9ED9EC;
    enter(c, entry - 0xD4, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x33A);  // Math_SubtractWrappedAngle
    goto at9ED9F1;
at9ED9EC:
    enter(c, entry - 0xD4, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x341);  // Math_AddWrappedAngle
at9ED9F1:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x2 = {}; x2.u[0] = bits; }
at9ED9F9:
    memory<float>(esi + 0x324) = float(fpu.pop());
at9ED9FF:
    if (memory<u8>(esi + 0x3F5) == 0) goto at9EDA28;
    if (!(x2.f[0] > memory<float>(esi + 0x354))) goto at9EDA19;
    memory<u32>(esi + 0x354) = x2.u[0];
at9EDA19:
    edi = wordCC;
    esi = wordC8;
    ebp = wordC4;
    setLow(eax, 1);
    ebx = wordC0;
    c.esp = entry + 8; return;
at9EDA28:
    { const u8 left = memory<u8>(esi + 0x3A5), right = 0, result = u8(left - right); zero = result == 0; }
    part<u8>(word98, 3) = u8(0);
    if (zero) goto at9EE580;
    if (memory<u8>(esi + 0x3A6) != 0) goto at9EE580;
    fpu.push(memory<float>(esi + 0x3C4));
    ecx = memory<u32>(esi + 0x3FC);
    part<float>(wordB0, 0) = float(fpu.pop());
    edx = memory<u32>(ecx + 0x538);
    fpu.push(part<float>(wordB0, 0));
    { const u32 bits = memory<u32>(esi + 0x38C); x0 = {}; x0.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    eax = memory<u32>(ecx);
    fpu[0] = fpu.div(fpu[0], memory<float>(edx + 0x508));
    wordA0 = x0.u[0];
    edx = memory<u32>(eax + 0x50);
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1DC));
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1E0));
    part<float>(wordB8, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x390));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x184));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB8, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x188));
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word9C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(wordA8, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(wordA0, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word90, 0) = float(fpu.pop());
    std::swap(fpu[0], fpu[1]);
    fpu[0] = -fpu[0];
    part<float>(word64, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word64, 0));
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word74, 0) = float(fpu.pop());
    enter(c, entry - 0xCC, edx, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x44E);
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x394));
    part<float>(wordD4, 0) = float(fpu.pop());
    enter(c, entry - 0xD4, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x463);  // Math_SubtractWrappedAngle
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    part<float>(wordA0, 0) = float(fpu.pop());
    eax = wordA0;
    eax &= 0x7FFFFFFFu;
    { const u8 left = memory<u8>(esi + 0x3A4), right = 0, result = u8(left - right); zero = result == 0; }
    word94 = eax;
    if (zero) goto at9EDB51;
    if (memory<u32>(esi + 0x35C) == ebp) goto at9EDB93;
    x0 = {};
    if (!(x0.f[0] > memory<float>(esi + 0x360))) goto at9EDB93;
    memory<u32>(esi + 0x35C) = ebp;
    goto at9EDB6B;
at9EDB51:
    if (memory<u32>(esi + 0x35C) == edi) goto at9EDB93;
    x0 = {};
    if (!(x0.f[0] > memory<float>(esi + 0x360))) goto at9EDB93;
    memory<u32>(esi + 0x35C) = edi;
at9EDB6B:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x384) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x360) = x0.u[0];
    memory<u32>(esi + 0x374) = x1.u[0];
at9EDB93:
    fpu.push(memory<float>(esi + 0x398));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.div(fpu[0], memory<float>(esi + 0x3C4));
    ecx = entry - 0xA0;
    wordA0 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    wordD0 = ecx;
    edx = entry - 0x6C;
    ecx = entry - 0x88;
    word6C = x0.u[0];
    part<float>(word88, 0) = float(fpu.pop());
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x521);  // Math_ClampFloatByRef
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    fpu.push(part<float>(wordB4, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at9EDBF1;
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A390));
    part<float>(wordB4, 0) = float(fpu.pop());
    goto at9EDC16;
at9EDBF1:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3928));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9EDC09;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A390));
    part<float>(wordB4, 0) = float(fpu.pop());
    goto at9EDC16;
at9EDC09:
    x0 = {};
     fpu.drop();
     fpu.drop();
    wordB4 = x0.u[0];
at9EDC16:
    fpu.push(part<float>(wordB4, 0));
    edi = memory<u32>(esi + 0x3FC);
    fpu[0] = fpu.mul(fpu[0], part<float>(wordB0, 0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D05804); x0 = {}; x0.u[0] = bits; }
    edx = edi + 0x9C8;
    ecx = entry - 0xA0;
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    wordA0 = x0.u[0];
    fpu[0] = fpu.add(fpu[0], part<float>(word90, 0));
    part<float>(word88, 0) = float(fpu.pop());
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x59B);  // Math_MaxFloatByRef
    { const u32 left = memory<u32>(esi + 0x35C), right = 2, result = u32(left - right); zero = result == 0; }
    part<float>(wordB4, 0) = float(fpu.pop());
    setLow(ecx, memory<u8>(esi + 0x389));
    if (!zero) goto at9EDD0B;
    if (u8(ecx) == 0) goto at9EDC6E;
    { const u32 bits = wordB4; x0 = {}; x0.u[0] = bits; }
    goto at9EDC7C;
at9EDC6E:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(wordB4, 0);
at9EDC7C:
    wordA0 = x0.u[0];
    fpu.push(part<float>(wordA0, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word88, 0));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(wordA0, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EDCD4;
    if (u8(ecx) == 0) goto at9EDCB9;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D08); x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(word94, 0));
    wordA0 = x0.u[0];
    fpu.push(part<float>(wordA0, 0));
    goto at9EDD9B;
at9EDCB9:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE5444); x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(word94, 0));
    wordA0 = x0.u[0];
    fpu.push(part<float>(wordA0, 0));
    goto at9EDD9B;
at9EDCD4:
    if (u8(ecx) == 0) goto at9EDCE2;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE5444); x0 = {}; x0.u[0] = bits; }
    goto at9EDCEA;
at9EDCE2:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D08); x0 = {}; x0.u[0] = bits; }
at9EDCEA:
    fpu.push(part<float>(word94, 0));
    wordA0 = x0.u[0];
    fpu.push(part<float>(wordA0, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D20));
    std::swap(fpu[0], fpu[1]);
    goto at9EDDA7;
at9EDD0B:
    if (u8(ecx) == 0) goto at9EDD1F;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(wordB4, 0);
    goto at9EDD25;
at9EDD1F:
    { const u32 bits = wordB4; x0 = {}; x0.u[0] = bits; }
at9EDD25:
    wordA0 = x0.u[0];
    fpu.push(part<float>(wordA0, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word88, 0));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(wordA0, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EDD77;
    if (u8(ecx) == 0) goto at9EDD51;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE5444); x0 = {}; x0.u[0] = bits; }
    goto at9EDD59;
at9EDD51:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D08); x0 = {}; x0.u[0] = bits; }
at9EDD59:
    fpu.push(part<float>(word94, 0));
    wordA0 = x0.u[0];
    fpu.push(part<float>(wordA0, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D20));
    std::swap(fpu[0], fpu[1]);
    goto at9EDDA7;
at9EDD77:
    if (u8(ecx) == 0) goto at9EDD85;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D08); x0 = {}; x0.u[0] = bits; }
    goto at9EDD8D;
at9EDD85:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE5444); x0 = {}; x0.u[0] = bits; }
at9EDD8D:
    fpu.push(part<float>(word94, 0));
    wordA0 = x0.u[0];
    fpu.push(part<float>(wordA0, 0));
at9EDD9B:
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D20));
at9EDDA7:
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EDDB1;
    eax = ebp;
    goto at9EDDB3;
at9EDDB1:
    eax = 0;
at9EDDB3:
    memory<u8>(esi + 0x388) = u8(u8(eax));
    ecx = memory<u32>(edi + 0x538);
    enter(c, entry - 0xCC, game::exe::fn::ship::turnRadius, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x714);  // ShipClass_GetTurnRadius
    part<float>(wordBC, 0) = float(fpu.pop());
    { const u32 bits = word74; x0 = {}; x0.u[0] = bits; }
    ebx = memory<u32>(esi + 0x3FC);
    fpu.push(memory<float>(ebx + 0x9CC));
    wordA0 = x0.u[0];
    edx = wordA0;
    part<float>(wordA0, 0) = float(fpu.pop());
    edx &= 0x7FFFFFFFu;
    word6C = edx;
    fpu.push(part<float>(word6C, 0));
    fpu.push(part<float>(wordA0, 0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF8858); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    wordB4 = x0.u[0];
    fpu[0] = fpu.div(fpu[1], fpu[0]);
    x0 = {};
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(word88, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (!carry && !zero) goto at9EDF5E;
    { const u32 bits = word88; x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9EDF5E;
    std::swap(fpu[0], fpu[1]);
    edx = entry - 0x88;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DE0));
    ecx = entry - 0xA8;
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D40));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordA8, 0) = float(fpu.pop());
    memory<double>(entry - 0x64) = fpu.pop();
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x7B1);  // Math_MinFloatByRef
    fpu[0] = fpu.sub(memory<double>(entry - 0x64), fpu[0]);
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(word88, 0));
    fpu.push(part<float>(wordBC, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at9EDEB0;
    { const double copy = fpu[0]; fpu.push(copy); }
    wordD0 = ecx;
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    part<float>(wordD0, 0) = float(fpu.pop());
    enter(c, entry - 0xD0, game::exe::fn::network::fn_7789D0, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x7DC);
    part<float>(wordBC, 0) = float(fpu.pop());
    eax = wordBC;
    eax &= 0x7FFFFFFFu;
    edx = entry - 0xBC;
    ecx = entry - 0xB4;
    wordBC = eax;
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x7FA);  // Math_MinFloatByRef
    part<float>(wordB4, 0) = float(fpu.pop());
    goto at9EDEB4;
at9EDEB0:
     fpu.drop();
     fpu.drop();
at9EDEB4:
    { const u32 bits = word90; x0 = {}; x0.u[0] = bits; }
    wordBC = x0.u[0];
    ecx = wordBC;
    ecx &= 0x7FFFFFFFu;
    wordBC = ecx;
    { const u32 bits = wordBC; x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A24C))) goto at9EDF29;
    fpu.push(part<float>(word6C, 0));
    wordBC = x0.u[0];
    edx = wordBC;
    edx &= 0x7FFFFFFFu;
    wordBC = edx;
    fpu[0] = fpu.div(fpu[0], part<float>(wordBC, 0));
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    fpu[0] = std::atan(fpu[0]);  // atan
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    edx = entry - 0xBC;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D05850));
    ecx = entry - 0xB4;
    part<float>(wordBC, 0) = float(fpu.pop());
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x875);  // Math_MinFloatByRef
    part<float>(wordB4, 0) = float(fpu.pop());
at9EDF29:
    fpu.push(part<float>(wordA0, 0));
    x0 = {};
at9EDF30:
    { const u8 left = memory<u8>(esi + 0x38A), right = 0, result = u8(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D05AA8); x2 = {}; x2.u[0] = bits; }
    if (zero) goto at9EDF68;
    if (!(x2.f[0] > part<float>(word94, 0))) goto at9EDF89;
    fpu.push(part<float>(word6C, 0));
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EDF8B;
    eax = ebp;
    goto at9EDF8D;
at9EDF5E:
     fpu.drop();
    wordB4 = x0.u[0];
    goto at9EDF30;
at9EDF68:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3990); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > part<float>(word94, 0))) goto at9EDF89;
    fpu.push(part<float>(word6C, 0));
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EDF8B;
    eax = ebp;
    goto at9EDF8D;
at9EDF89:
     fpu.drop();
at9EDF8B:
    eax = 0;
at9EDF8D:
    fpu.push(memory<float>(esi + 0x398));
    setLow(ecx, memory<u8>(esi + 0x3A4));
    { const u8 result = u8(u8(ecx)); zero = result == 0; }
    fpu[0] = fpu.div(fpu[0], memory<float>(esi + 0x3C4));
    edi = esi + 0x39C;
    memory<u8>(esi + 0x38A) = u8(u8(eax));
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    memory<float>(edi) = float(fpu[0]);
    if (zero) goto at9EDFC5;
    fpu.push(part<float>(word90, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x3A0));
    goto at9EDFCF;
at9EDFC5:
    fpu.push(memory<float>(esi + 0x3A0));
    fpu[0] = fpu.add(fpu[0], part<float>(word90, 0));
at9EDFCF:
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x9C8));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3938));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EDFFD;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB4D4); x1 = {}; x1.u[0] = bits; }
    goto at9EE003;
at9EDFFD:
    { const u32 bits = wordA0; x1 = {}; x1.u[0] = bits; }
at9EE003:
    wordA0 = x1.u[0];
    fpu.push(part<float>(wordA0, 0));
    fpu.push(part<float>(word90, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at9EE021;
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.div(fpu[0], part<float>(wordB0, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(edi) = float(fpu.pop());
    goto at9EE03B;
at9EE021:
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = -fpu[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9EE035;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.div(fpu[0], part<float>(wordB0, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(edi) = float(fpu.pop());
    goto at9EE03B;
at9EE035:
     fpu.drop();
     fpu.drop();
     fpu.drop();
at9EE03B:
    { const u32 bits = memory<u32>(edi); x1 = {}; x1.u[0] = bits; }
    wordBC = x1.u[0];
    eax = wordBC;
    eax &= 0x7FFFFFFFu;
    wordBC = eax;
    fpu.push(part<float>(wordBC, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A270));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EE068;
    memory<u32>(edi) = x0.u[0];
    goto at9EE08F;
at9EE068:
    if (memory<u8>(esi + 0x38A) == 0) goto at9EE08F;
    if (u8(ecx) == 0) goto at9EE07E;
    if (!(x0.f[0] > x1.f[0])) goto at9EE087;
    eax = ebp;
    goto at9EE089;
at9EE07E:
    if (!(x1.f[0] > x0.f[0])) goto at9EE087;
    eax = ebp;
    goto at9EE089;
at9EE087:
    eax = 0;
at9EE089:
    memory<u8>(esi + 0x388) = u8(u8(eax));
at9EE08F:
    setLow(eax, memory<u8>(esi + 0x389));
    { const u8 left = memory<u8>(esi + 0x388), right = u8(eax), result = u8(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CED724); x1 = {}; x1.u[0] = bits; }
    setLow(ebx, (!zero) ? 1 : 0);
    { const u32 left = memory<u32>(esi + 0x35C), right = 2, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x32C) = x1.u[0];
    if (zero) goto at9EE2EB;
    if (u8(eax) != 0) goto at9EE1D2;
    if (u8(ebx) == 0) goto at9EE110;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esi + 0x394));
    memory<u32>(edi) = x0.u[0];
    memory<float>(esi + 0x324) = float(fpu.pop());
    { const u32 bits = word7C; x0 = {}; x0.u[0] = bits; }
    wordBC = x0.u[0];
    ecx = wordBC;
    ecx &= 0x7FFFFFFFu;
    wordBC = ecx;
    if (!(x2.f[0] > part<float>(wordBC, 0))) goto at9EF206;
    memory<u8>(esi + 0x389) = u8(1);
    goto at9EF206;
at9EE110:
    fpu.push(part<float>(wordB4, 0));
    { const u32 bits = word74; x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); }
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x394));
    part<float>(wordD4, 0) = float(fpu.pop());
    if (carry) goto at9EE136;
    enter(c, entry - 0xD4, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xA84);  // Math_SubtractWrappedAngle
    goto at9EE13B;
at9EE136:
    enter(c, entry - 0xD4, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xA8B);  // Math_AddWrappedAngle
at9EE13B:
    { const u8 left = memory<u8>(esi + 0x38A), right = 0, result = u8(left - right); zero = result == 0; }
    memory<float>(esi + 0x324) = float(fpu.pop());
    if (!zero) goto at9EE4CE;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3868); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(edi))) goto at9EE15F;
    memory<u32>(edi) = x0.u[0];
at9EE15F:
    fpu.push(part<float>(word7C, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word74, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EE1A2;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    edx = entry - 0xBC;
    wordBC = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    wordD0 = edx;
    ecx = edi;
    edx = entry - 0xA8;
    wordA8 = x0.u[0];
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xAEB);  // Math_ClampFloatByRef
    memory<float>(edi) = float(fpu.pop());
    goto at9EF206;
at9EE1A2:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF29A8); x0 = {}; x0.u[0] = bits; }
    wordBC = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    wordA8 = x0.u[0];
    fpu.push(part<float>(wordB4, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(wordB0, 0) = float(fpu.pop());
    eax = entry - 0xBC;
    wordD0 = eax;
    goto at9EE3FC;
at9EE1D2:
    if (u8(ebx) == 0) goto at9EE22D;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF00A8); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esi + 0x394));
    ecx = entry - 0xBC;
    memory<float>(esi + 0x324) = float(fpu.pop());
    wordBC = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69D0); x0 = {}; x0.u[0] = bits; }
    wordD0 = ecx;
    edx = entry - 0xA8;
    ecx = edi;
    wordA8 = x0.u[0];
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xB5E);  // Math_ClampFloatByRef
    { const u32 bits = word7C; x0 = {}; x0.u[0] = bits; }
    wordBC = x0.u[0];
    edx = wordBC;
    edx &= 0x7FFFFFFFu;
    wordBC = edx;
    goto at9EE471;
at9EE22D:
    fpu.push(part<float>(wordB4, 0));
    { const u32 bits = word74; x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); }
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x394));
    part<float>(wordD4, 0) = float(fpu.pop());
    if (carry) goto at9EE253;
    enter(c, entry - 0xD4, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xBA1);  // Math_AddWrappedAngle
    goto at9EE258;
at9EE253:
    enter(c, entry - 0xD4, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xBA8);  // Math_SubtractWrappedAngle
at9EE258:
    { const u8 left = memory<u8>(esi + 0x38A), right = 0, result = u8(left - right); zero = result == 0; }
    memory<float>(esi + 0x324) = float(fpu.pop());
    { const u32 bits = memory<u32>(edi); x1 = {}; x1.u[0] = bits; }
    if (zero) goto at9EE280;
at9EE26B:
    x0 = {};
    if (!(x1.f[0] > x0.f[0])) goto at9EF206;
    memory<u32>(edi) = x0.u[0];
    goto at9EF206;
at9EE280:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF00A8); x0 = {}; x0.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9EE291;
    memory<u32>(edi) = x0.u[0];
at9EE291:
    fpu.push(part<float>(word7C, 0));
    wordBC = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], part<float>(word74, 0));
    fpu.push(0.0);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EE2CE;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69D0); x0 = {}; x0.u[0] = bits; }
    wordA8 = x0.u[0];
at9EE2B7:
    eax = entry - 0xBC;
    wordD0 = eax;
    ecx = edi;
    edx = entry - 0xA8;
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xC17);  // Math_ClampFloatByRef
    memory<float>(edi) = float(fpu.pop());
    goto at9EF206;
at9EE2CE:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D21A78); x0 = {}; x0.u[0] = bits; }
    wordA8 = x0.u[0];
    fpu.push(part<float>(wordB4, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(wordB0, 0) = float(fpu.pop());
    goto at9EE3F7;
at9EE2EB:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x394));
    part<float>(wordD4, 0) = float(fpu.pop());
    enter(c, entry - 0xD4, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xC56);  // Math_AddWrappedAngle
    { const u8 left = memory<u8>(esi + 0x389), right = 0, result = u8(left - right); zero = result == 0; }
    part<float>(word94, 0) = float(fpu.pop());
    if (!zero) goto at9EE41A;
    if (u8(ebx) == 0) goto at9EE36E;
    { const u32 bits = word94; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x324) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69D0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi) = x0.u[0];
    { const u32 bits = word7C; x0 = {}; x0.u[0] = bits; }
    wordBC = x0.u[0];
    edx = wordBC;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D05AA8); x0 = {}; x0.u[0] = bits; }
    edx &= 0x7FFFFFFFu;
    wordBC = edx;
    if (!(x0.f[0] > part<float>(wordBC, 0))) goto at9EF206;
    memory<u8>(esi + 0x389) = u8(1);
    goto at9EF206;
at9EE36E:
    fpu.push(part<float>(wordB4, 0));
    { const u32 bits = word74; x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); }
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    part<float>(wordD4, 0) = float(fpu.pop());
    if (carry) goto at9EE396;
    enter(c, entry - 0xD4, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xCE4);  // Math_AddWrappedAngle
    goto at9EE39B;
at9EE396:
    enter(c, entry - 0xD4, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xCEB);  // Math_SubtractWrappedAngle
at9EE39B:
    { const u8 left = memory<u8>(esi + 0x38A), right = 0, result = u8(left - right); zero = result == 0; }
    memory<float>(esi + 0x324) = float(fpu.pop());
    { const u32 bits = memory<u32>(edi); x1 = {}; x1.u[0] = bits; }
    if (!zero) goto at9EE26B;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF00A8); x0 = {}; x0.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9EE3C3;
    memory<u32>(edi) = x0.u[0];
at9EE3C3:
    fpu.push(part<float>(word7C, 0));
    wordBC = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], part<float>(word74, 0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D21A78); x0 = {}; x0.u[0] = bits; }
    fpu.push(0.0);
    wordA8 = x0.u[0];
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9EE2B7;
    fpu.push(part<float>(wordB4, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(wordB0, 0) = float(fpu.pop());
at9EE3F7:
    ecx = entry - 0xBC;
    wordD0 = ecx;
at9EE3FC:
    fpu.push(memory<float>(edi));
    ecx = entry - 0xB0;
    fpu[0] = fpu.div(fpu[0], part<float>(wordB0, 0));
    edx = entry - 0xA8;
    part<float>(wordB0, 0) = float(fpu.pop());
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xD63);  // Math_ClampFloatByRef
    memory<float>(edi) = float(fpu.pop());
    goto at9EF206;
at9EE41A:
    if (u8(ebx) == 0) goto at9EE492;
    { const u32 bits = word94; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x324) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    edx = entry - 0xBC;
    wordBC = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    wordD0 = edx;
    edx = entry - 0xA8;
    ecx = edi;
    wordA8 = x0.u[0];
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xDA8);  // Math_ClampFloatByRef
    { const u32 bits = word7C; x0 = {}; x0.u[0] = bits; }
    wordBC = x0.u[0];
    eax = wordBC;
    eax &= 0x7FFFFFFFu;
    wordBC = eax;
at9EE471:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D05AA8); x0 = {}; x0.u[0] = bits; }
    memory<float>(edi) = float(fpu.pop());
    if (!(x0.f[0] > part<float>(wordBC, 0))) goto at9EF206;
    memory<u8>(esi + 0x389) = u8(0);
    goto at9EF206;
at9EE492:
    fpu.push(part<float>(wordB4, 0));
    { const u32 bits = word74; x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); }
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    part<float>(wordD4, 0) = float(fpu.pop());
    if (carry) goto at9EE4BA;
    enter(c, entry - 0xD4, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xE08);  // Math_SubtractWrappedAngle
    goto at9EE4BF;
at9EE4BA:
    enter(c, entry - 0xD4, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xE0F);  // Math_AddWrappedAngle
at9EE4BF:
    { const u8 left = memory<u8>(esi + 0x38A), right = 0, result = u8(left - right); zero = result == 0; }
    memory<float>(esi + 0x324) = float(fpu.pop());
    if (zero) goto at9EE4E3;
at9EE4CE:
    x0 = {};
    if (!(x0.f[0] > memory<float>(edi))) goto at9EF206;
    memory<u32>(edi) = x0.u[0];
    goto at9EF206;
at9EE4E3:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3868); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(edi))) goto at9EE4F4;
    memory<u32>(edi) = x0.u[0];
at9EE4F4:
    fpu.push(part<float>(word7C, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word74, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EE537;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0xBC;
    wordBC = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    wordD0 = ecx;
    edx = entry - 0xA8;
    ecx = edi;
    wordA8 = x0.u[0];
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xE80);  // Math_ClampFloatByRef
    memory<float>(edi) = float(fpu.pop());
    goto at9EF206;
at9EE537:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF29A8); x0 = {}; x0.u[0] = bits; }
    wordBC = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    wordA8 = x0.u[0];
    fpu.push(part<float>(wordB4, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi));
    fpu[0] = fpu.div(fpu[0], part<float>(wordB0, 0));
    edx = entry - 0xBC;
    wordD0 = edx;
    edx = entry - 0xA8;
    ecx = entry - 0xB0;
    part<float>(wordB0, 0) = float(fpu.pop());
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xEC9);  // Math_ClampFloatByRef
    memory<float>(edi) = float(fpu.pop());
    goto at9EF206;
at9EE580:
    { const u32 left = memory<u32>(esi + 0x1C4), right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esi + 0x38A) = u8(0);
    memory<u8>(esi + 0x388) = u8(0);
    memory<u8>(esi + 0x389) = u8(0);
    if (zero) goto at9EE5A5;
    if (u8(ebx) == 0) goto at9EF206;
at9EE5A5:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF29A8); x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(arg1, 0));
    wordD0 = ecx;
    ecx = esi;
    part<float>(wordD0, 0) = float(fpu.pop());
    memory<u32>(esi + 0x39C) = x0.u[0];
    enter(c, entry - 0xD0, game::exe::fn::ships::BSP_ShipAi_RefreshPathPlan, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xF17);  // ShipAi_RefreshPathPlan
    { const u32 bits = memory<u32>(esi + 0x184); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x2F4);
    ebx = esi + 0x184;
    eax = entry - 0x54;
    word54 = x0.u[0];
    { const u32 bits = memory<u32>(ebx + 4); x0 = {}; x0.u[0] = bits; }
    wordD0 = eax;
    word50 = x0.u[0];
    enter(c, entry - 0xD0, game::exe::fn::shipAiPathPlan::nextPathPoint, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xF49);  // ShipAiPathPlan_NextPathPoint
    edi = word3C;
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = word38;
    if (zero) goto at9EE671;
    { const u32 left = ebp, right = 1, result = u32(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0E304); x0 = {}; x0.u[0] = bits; }
    wordB0 = x0.u[0];
    if (!zero) goto at9EE634;
    edx = memory<u32>(esi + 0x2F4);
    edx += 8;
    ecx = entry - 0xB0;
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xF80);  // Math_MaxFloatByRef
    part<float>(wordB0, 0) = float(fpu.pop());
at9EE634:
    ecx = memory<u32>(esi + 0x3FC);
    fpu.push(memory<float>(edi + 0x20));
    edx = memory<u32>(ecx + 0xB40);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D21A88));
    edx = edx * 0x54u;
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    ecx -= edx;
    ecx += 0xAECu;
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    part<float>(wordD4, 0) = float(fpu.pop());
    wordD8 = ebp;
    wordDC = edi;
    enter(c, entry - 0xDC, game::exe::fn::other::BSP_UnitAiOrder_PushTurnLimit, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0xFC1);  // UnitAiOrder_PushTurnLimit
at9EE671:
    { const u32 bits = word4C; x0 = {}; x0.u[0] = bits; }
    memory<u8>(esi + 0xA90) = u8(1);
    memory<u32>(esi + 0xA94) = x0.u[0];
    x0 = {};
    memory<u32>(esi + 0xA98) = x0.u[0];
    { const u32 bits = word48; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0xA9C) = x0.u[0];
    ecx = memory<u32>(esi + 0x2F4);
    wordD0 = ebx;
    enter(c, entry - 0xD0, game::exe::fn::ships::BSP_ShipAiPathPlan_RemainingLength, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x1001);  // ShipAiPathPlan_RemainingLength
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1F0));
    fpu.push(part<float>(wordA0, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EE6D3;
    { const u32 bits = wordA0; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1F0) = x0.u[0];
at9EE6D3:
    setLow(ecx, part<u8>(word34, 0));
    if (u8(ecx) == 0) goto at9EE6EC;
    { const u8 left = memory<u8>(esi + 0x1E4), right = 0, result = u8(left - right); zero = result == 0; }
    part<u8>(word8C, 3) = u8(1);
    if (!zero) goto at9EE6F1;
at9EE6EC:
    part<u8>(word8C, 3) = u8(0);
at9EE6F1:
    fpu.push(part<float>(word4C, 0));
    eax = memory<u32>(esi + 0x2F4);
    { const u32 left = memory<u32>(eax + 0x1C), right = 0, result = u32(left - right); zero = result == 0; }
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 4));
    part<float>(wordAC, 0) = float(fpu.pop());
    if (!zero) goto at9EE721;
    memory<u8>(esi + 0x2FD) = u8(1);
    goto at9EE756;
at9EE721:
    edx = memory<u32>(esi + 0x310);
    setLow(eax, (s32(edx) >= s32(memory<u32>(esi + 0x30C))) ? 1 : 0);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esi + 0x2FD) = u8(u8(eax));
    if (zero) goto at9EE756;
    if (memory<u8>(esi + 0x2FC) != 0) goto at9EE74E;
    if (u8(ecx) == 0) goto at9EE74E;
    eax = 1;
    goto at9EE750;
at9EE74E:
    eax = 0;
at9EE750:
    memory<u8>(esi + 0x2FD) = u8(u8(eax));
at9EE756:
    if (part<u8>(word80, 3) != 0) goto at9EF206;
    ecx = entry - 0xB0;
    memory<u32>(esi + 0x304) = ebp;
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x10C0);  // Vector2f_LengthWithCutoff
    memory<float>(esi + 0x32C) = float(fpu.pop());
    setLow(eax, (part<u8>(word34, 0) == 0) ? 1 : 0);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esi + 0x338) = u8(u8(eax));
    if (zero) goto at9EE7EB;
    fpu.push(part<float>(word44, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word4C, 0));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word48, 0));
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA4, 0));
    fpu.push(part<float>(wordA8, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A220));
    fpu.push(part<float>(wordBC, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EE7E4;
    ecx = entry - 0xA8;
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Geometry_HeadingAngle, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x112C);  // Geometry_HeadingAngle
    memory<float>(esi + 0x334) = float(fpu.pop());
    goto at9EE7EB;
at9EE7E4:
    memory<u8>(esi + 0x338) = u8(0);
at9EE7EB:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    fpu.push(memory<float>(esi + 0x32C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EE9E7;
    if (part<u8>(word34, 1) == 0) goto at9EE9E7;
    ecx = entry - 0xB0;
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Geometry_HeadingAngle, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x1168);  // Geometry_HeadingAngle
    memory<float>(esi + 0x324) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x32C));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3804); x0 = {}; x0.u[0] = bits; }
    part<float>(wordB0, 0) = float(fpu.pop());
    wordA8 = x0.u[0];
    fpu.push(part<float>(wordB0, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE47A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9EE9E5;
    fpu.push(memory<float>(esi + 0x1F0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D78));
    wordB0 = x0.u[0];
    x0 = {};
    edx = entry - 0xBC;
    part<float>(wordBC, 0) = float(fpu.pop());
    ecx = entry - 0xA8;
    word90 = x0.u[0];
    memory<double>(entry - 0x64) = fpu.pop();
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x11D0);  // Math_MinFloatByRef
    fpu[0] = fpu.div(memory<double>(entry - 0x64), fpu[0]);
    eax = entry - 0xB0;
    wordD0 = eax;
    edx = entry - 0x90;
    ecx = entry - 0xBC;
    part<float>(wordBC, 0) = float(fpu.pop());
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x11EA);  // Math_ClampFloatByRef
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x3FC);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x50);
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    fpu.push(memory<float>(esi + 0x3D0));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word90, 0) = float(fpu.pop());
    enter(c, entry - 0xCC, eax, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x1219);
    { const u32 left = memory<u32>(esi + 0x35C), right = 2, result = u32(left - right); zero = result == 0; }
    part<float>(wordB0, 0) = float(fpu.pop());
    if (!zero) goto at9EE8F3;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    part<float>(wordD4, 0) = float(fpu.pop());
    enter(c, entry - 0xD4, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x123F);  // Math_AddWrappedAngle
    part<float>(wordB0, 0) = float(fpu.pop());
at9EE8F3:
    fpu.push(memory<float>(esi + 0x324));
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    part<float>(wordD4, 0) = float(fpu.pop());
    enter(c, entry - 0xD4, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x125C);  // Math_SubtractWrappedAngle
    eax = memory<u32>(esi + 0x304);
    part<float>(wordB4, 0) = float(fpu.pop());
    { const u32 left = eax, right = 2, result = u32(left - right); zero = result == 0; }
    { const u32 bits = wordB4; x1 = {}; x1.u[0] = bits; }
    x0 = {};
    if (!zero) goto at9EE929;
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    goto at9EE931;
at9EE929:
    if (eax != 1) goto at9EE93C;
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
at9EE931:
    if (carry || zero) goto at9EE93C;
    x1 = x0;
    wordB4 = x1.u[0];
at9EE93C:
    fpu.push(memory<float>(esi + 0x3D0));
    wordBC = x1.u[0];
    ecx = wordBC;
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    ecx &= 0x7FFFFFFFu;
    wordBC = ecx;
    fpu.push(part<float>(wordBC, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9EE9EC;
    if (!(x1.f[0] > x0.f[0])) goto at9EE986;
    fpu[0] = fpu.sub(part<float>(wordB4, 0), fpu[0]);
    edx = entry - 0x90;
    ecx = entry - 0xBC;
    part<float>(wordBC, 0) = float(fpu.pop());
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x12D4);  // Math_MinFloatByRef
    goto at9EE9AF;
at9EE986:
    fpu[0] = fpu.add(fpu[0], part<float>(wordB4, 0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word90, 0);
    edx = entry - 0xBC;
    ecx = entry - 0xA8;
    part<float>(wordA8, 0) = float(fpu.pop());
    wordBC = x0.u[0];
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x12FF);  // Math_MaxFloatByRef
at9EE9AF:
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB4, 0));
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x324));
    part<float>(wordD4, 0) = float(fpu.pop());
    enter(c, entry - 0xD4, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x131C);  // Math_AddWrappedAngle
    { const u32 bits = wordB4; x0 = {}; x0.u[0] = bits; }
    memory<float>(esi + 0x324) = float(fpu.pop());
    memory<u32>(esi + 0x328) = x0.u[0];
    x0 = {};
    goto at9EE9EE;
at9EE9E5:
     fpu.drop();
at9EE9E7:
    x0 = {};
    goto at9EE9EE;
at9EE9EC:
     fpu.drop();
at9EE9EE:
    fpu.push(memory<float>(esi + 0x32C));
    { const u32 bits = wordA0; x1 = {}; x1.u[0] = bits; }
    fpu.push(memory<float>(esi + 0x340));
    memory<u32>(esi + 0x330) = x1.u[0];
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EEAAB;
    ecx = esi + 0x19C;
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Geometry_HeadingAngle, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x136F);  // Geometry_HeadingAngle
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x324));
    part<float>(wordD4, 0) = float(fpu.pop());
    enter(c, entry - 0xD4, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x138C);  // Math_SubtractWrappedAngle
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(wordB0, 0) = float(fpu.pop());
    { const u32 bits = wordB0; x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esi + 0x32C));
    wordBC = x0.u[0];
    memory<double>(entry - 0x64) = fpu.pop();
    edx = wordBC;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A23C); x0 = {}; x0.u[0] = bits; }
    edx &= 0x7FFFFFFFu;
    wordBC = edx;
    edx = entry - 0xBC;
    ecx = entry - 0xA8;
    wordA8 = x0.u[0];
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x13D9);  // Math_MaxFloatByRef
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    edx = entry - 0xBC;
    ecx = esi + 0x3C8;
    fpu[0] = fpu.div(memory<double>(entry - 0x64), fpu[0]);
    part<float>(wordBC, 0) = float(fpu.pop());
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x13F2);  // Math_MinFloatByRef
    memory<float>(esi + 0x340) = float(fpu.pop());
    x0 = {};
at9EEAAB:
    eax = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(eax + 0x73C);
    { const u8 left = memory<u8>(ecx + 0x21), right = 0, result = u8(left - right); zero = result == 0; }
    wordB4 = x0.u[0];
    if (zero) goto at9EECDB;
    if (part<u8>(word34, 0) == 0) goto at9EECDB;
    if (s32(memory<u32>(esi + 0x604)) <= 0) goto at9EECDB;
    fpu.push(memory<float>(esi + 0x32C));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CF0DD8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9EEEF1;
    { const u32 bits = memory<u32>(esi + 0x328); x0 = {}; x0.u[0] = bits; }
    wordBC = x0.u[0];
    edx = wordBC;
    edx &= 0x7FFFFFFFu;
    wordBC = edx;
    fpu[0] = fpu.mul(fpu[0], part<float>(wordBC, 0));
    edx = entry - 0x5C;
    ecx = entry - 0x64;
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1DC));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1E0));
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 4));
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(part<float>(word88, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordA8, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordA4, 0));
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Vector2f_Normalize, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x14B8);  // Vector2f_Normalize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word6C = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    word68 = x0.u[0];
    ecx = ecx;
at9EEB80:
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x19CC);
    ebx = memory<u32>(ecx + 0x60);
    ebp = 0;
    if (s32(ebx) <= 0) goto at9EECD8;
    goto at9EEBA0;
at9EEBA0:
    edx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(edx + 0x19CC);
    wordD0 = ebp;
    ecx += 0x60u;
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_LinkedList_ElementAt, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x1505);  // LinkedList_ElementAt
    edi = eax;
    if (edi == 0) goto at9EECCD;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    wordD0 = 6;
    ecx = edi;
    enter(c, entry - 0xD0, edx, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x151A);
    if (u8(eax) == 0) goto at9EECCD;
    eax = memory<u32>(esi + 0x3FC);
    if (edi == eax) goto at9EECCD;
    fpu.push(memory<float>(edi + 0x9C8));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB4B0); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x9C8));
    word90 = x0.u[0];
    x0 = {};
    edx = entry - 0xA8;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    ecx = entry - 0xA0;
    wordA0 = x0.u[0];
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordB4, 0));
    part<float>(wordA8, 0) = float(fpu.pop());
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x1576);  // Math_MaxFloatByRef
    edx = entry - 0xB0;
    part<float>(wordA8, 0) = float(fpu.pop());
    ecx = entry - 0x90;
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x1587);  // Math_MaxFloatByRef
    fpu[0] = fpu.add(fpu[0], part<float>(wordA8, 0));
    ecx = edi;
    part<float>(wordB0, 0) = float(fpu.pop());
    enter(c, entry - 0xCC, game::exe::fn::entity::worldPosition, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x1596);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(memory<float>(eax));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word88, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word18, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word14, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu.push(part<float>(word28, 0));
    fpu.push(part<float>(wordB0, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9EED62;
    fpu[2] = fpu[0]; fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
     fpu.drop();
at9EECCD:
    ebp += 1;
    if (s32(ebp) < s32(ebx)) goto at9EEBA0;
at9EECD8:
    x0 = {};
at9EECDB:
    if (part<u8>(word8C, 3) == 0) goto at9EEEF8;
    fpu.push(memory<float>(esi + 0x3C4));
    eax = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(eax + 0x538);
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x330));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(wordB0, 0));
    edx = entry - 0xA8;
    { const double copy = fpu[0]; fpu.push(copy); }
    wordA8 = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(ecx + 0x508));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3868); x0 = {}; x0.u[0] = bits; }
    wordD0 = edx;
    edx = entry - 0xA0;
    ecx = entry - 0xBC;
    wordA0 = x0.u[0];
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu[0] = fpu.div(fpu[0], part<float>(wordBC, 0));
    part<float>(wordBC, 0) = float(fpu.pop());
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x16A0);  // Math_ClampFloatByRef
    part<float>(wordBC, 0) = float(fpu.pop());
    { const u32 bits = wordBC; x1 = {}; x1.u[0] = bits; }
    x0 = {};
    goto at9EEF00;
at9EED62:
    { const double copy = fpu[2]; fpu.push(copy); }
    ecx = entry - 0x64;
    fpu[0] = fpu.sub(fpu[0], fpu[4]);
    part<float>(word30, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], fpu[2]);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    fpu.push(part<float>(word68, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word30, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word6C, 0));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB4, 0));
    fpu.push(part<float>(word94, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordB4, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word6C, 0));
    part<float>(word8, 0) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[4] = fpu.add(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    part<float>(word74, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word4, 0));
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    part<float>(word7C, 0) = float(fpu[0]);
    fpu.push(part<float>(word70, 0));
    part<float>(word78, 0) = float(fpu[0]);
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word64, 0) = float(fpu.pop());
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word60, 0) = float(fpu.pop());
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x1755);  // Vector2f_LengthWithCutoff
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    fpu.push(part<float>(wordB0, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at9EEE7C;
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], part<float>(wordB4, 0));
    part<float>(wordB4, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word6C, 0));
    part<float>(word20, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word68, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word20, 0));
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(part<float>(word70, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word1C, 0));
    part<float>(word78, 0) = float(fpu.pop());
    goto at9EEE80;
at9EEE7C:
     fpu.drop();
     fpu.drop();
at9EEE80:
    fpu.push(part<float>(word6C, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D88));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word68, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word10, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word78, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordC, 0));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word5C, 0));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    part<float>(word84, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(wordB4, 0));
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x330));
    fpu.push(part<float>(wordB4, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at9EEB80;
    goto at9EECD8;
at9EEEF1:
     fpu.drop();
    goto at9EECDB;
at9EEEF8:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
at9EEF00:
    edi = 0;
    setLow(ebx, 0);
    { const u32 left = memory<u32>(esi + 0x35C), right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x344) = x1.u[0];
    if (!zero) goto at9EEF45;
    if (part<u8>(word34, 1) == 0) goto at9EF007;
    fpu.push(memory<float>(esi + 0x330));
    fpu.push(memory<float>(esi + 0x3D8));
    fpu[0] = fpu.add(fpu[0], part<float>(wordB4, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EF007;
    setLow(ebx, 1);
    goto at9EF002;
at9EEF45:
    if (memory<u8>(esi + 0x3A5) != 0) goto at9EF007;
    if (part<u8>(word34, 1) == 0) goto at9EEFD3;
    fpu.push(memory<float>(esi + 0x330));
    fpu.push(memory<float>(esi + 0x3D4));
    fpu[0] = fpu.add(fpu[0], part<float>(wordB4, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9EEFD3;
    if (memory<u8>(esi + 0x2FD) == 0) goto at9EF007;
    if (part<u8>(word34, 0) == 0) goto at9EF007;
    fpu.push(memory<float>(esi + 0x1F0));
    edx = entry - 0xBC;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    ecx = entry - 0xA8;
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x3CC));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A348));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x340));
    memory<double>(entry - 0x64) = fpu.pop();
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x1914);  // Math_MinFloatByRef
    fpu.push(memory<double>(entry - 0x64));
    x0 = {};
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EF007;
at9EEFD3:
    if (!(x0.f[0] > memory<float>(esi + 0x360))) goto at9EF002;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x35C) = edi;
    memory<u32>(esi + 0x360) = x0.u[0];
    memory<u32>(esi + 0x384) = x0.u[0];
    memory<u32>(esi + 0x374) = x1.u[0];
at9EF002:
    part<u8>(word98, 3) = u8(1);
at9EF007:
    ecx = memory<u32>(esi + 0x35C);
    if (ecx != edi) goto at9EF051;
    if (u8(ebx) != 0) goto at9EF051;
    if (part<u8>(word34, 1) == u8(ebx)) goto at9EF206;
    if (memory<u8>(esi + 0x2FC) != u8(ebx)) goto at9EF206;
    eax = memory<u32>(esi + 0x2F4);
    memory<u8>(esi + 0x2FE) = u8(1);
    if (s32(memory<u32>(eax + 0x1C)) <= 3) goto at9EF206;
    memory<u8>(esi + 0x2FD) = u8(1);
    goto at9EF206;
at9EF051:
    eax = memory<u32>(esi + 0x1CC);
    if (eax == edi) goto at9EF0A8;
    edx = 0;
    setLow(edx, (eax != 1) ? 1 : 0);
    edx += 1;
    eax = edx;
    if (eax == ecx) goto at9EF206;
    if (!(x0.f[0] > memory<float>(esi + 0x360))) goto at9EF206;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x35C) = eax;
    memory<u32>(esi + 0x374) = x1.u[0];
    memory<u32>(esi + 0x384) = x0.u[0];
    if (zero) goto at9EF1FE;
    goto at9EF1F6;
at9EF0A8:
    if (memory<u8>(esi + 0x3A5) == 0) goto at9EF0BE;
    if (memory<u8>(esi + 0x3A6) == 0) goto at9EF206;
at9EF0BE:
    if (!(x0.f[0] > memory<float>(esi + 0x360))) goto at9EF206;
    ecx = memory<u32>(esi + 0x3FC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x50);
    enter(c, entry - 0xCC, edx, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x1A28);
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x324));
    part<float>(wordD4, 0) = float(fpu.pop());
    enter(c, entry - 0xD4, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x1A45);  // Math_SubtractWrappedAngle
    ecx = memory<u32>(esi + 0x3FC);
    part<float>(wordBC, 0) = float(fpu.pop());
    eax = wordBC;
    ecx = memory<u32>(ecx + 0x538);
    eax &= 0x7FFFFFFFu;
    wordA0 = eax;
    enter(c, entry - 0xCC, game::exe::fn::ship::turnRadius, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x1A67);  // ShipClass_GetTurnRadius
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    edx = memory<u32>(esi + 0x3FC);
    ecx = entry - 0xA8;
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x9C8));
    edx = entry - 0xBC;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    part<float>(wordA8, 0) = float(fpu.pop());
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x1A90);  // Math_MaxFloatByRef
    ecx = memory<u32>(esi + 0x35C);
    part<float>(wordB0, 0) = float(fpu.pop());
    if (ecx != 2) goto at9EF15D;
    fpu.push(part<float>(wordB0, 0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF1440));
    part<float>(wordB0, 0) = float(fpu.pop());
at9EF15D:
    fpu.push(memory<float>(esi + 0x330));
    fpu.push(part<float>(wordB0, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EF1BE;
    fpu.push(part<float>(wordA0, 0));
    eax = ecx;
    eax -= 2;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= 0xAu;
    eax += 0x78u;
    wordBC = eax;
    fpu.push(part<s32>(wordBC, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D20));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EF1BE;
    if (ecx == 2) goto at9EF206;
    x0 = {};
    { const double left = x0.f[0], right = memory<float>(esi + 0x360); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    part<u8>(word98, 3) = u8(1);
    if (carry || zero) goto at9EF206;
    memory<u32>(esi + 0x35C) = 2;
    goto at9EF1DE;
at9EF1BE:
    if (ecx == 1) goto at9EF206;
    x0 = {};
    { const double left = x0.f[0], right = memory<float>(esi + 0x360); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    part<u8>(word98, 3) = u8(1);
    if (carry || zero) goto at9EF206;
    memory<u32>(esi + 0x35C) = 1;
at9EF1DE:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x384) = x0.u[0];
    memory<u32>(esi + 0x374) = x1.u[0];
at9EF1F6:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
at9EF1FE:
    memory<u32>(esi + 0x360) = x0.u[0];
at9EF206:
    fpu.push(part<float>(arg1, 0));
    wordD0 = ecx;
    ecx = esi;
    part<float>(wordD0, 0) = float(fpu.pop());
    enter(c, entry - 0xD0, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass, game::exe::fn::ships::BSP_ShipAi_ControlsStep + 0x1B68);  // ShipAi_HeadingTargetFinalPass
    setLow(eax, part<u8>(word98, 3));
    edi = wordCC;
    esi = wordC8;
    ebp = wordC4;
    ebx = wordC0;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_ControlsStep), "auto_ai", "ShipAi_ControlsStep", enter_9ED6B0},
};
// k3_009ED6B0 moved to ai/ship_avoidance.cpp (17/12 lane A: lane E2 made that row the winner, auto text pinned off; was K3_BYPASS)
const bool installed = install(rows);
}  // namespace
}
