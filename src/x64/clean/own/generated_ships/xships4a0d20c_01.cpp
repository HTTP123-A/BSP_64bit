// xships4a0d20c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4a0d20c_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

#include "own/ships/landing_rows.h"

namespace game::xships4a0d20c {
namespace {
// 4A0D20
// to be polished: plain form, because: plain form asked for
void enter_4A0D20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    const Fpu fpu{c};
    bool carry = false, zero = false, overflow = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    eax = memory<u32>(x32::g_fs);
    push(c, game::exe::fn::eh::BSP_LandingTroop_DisembarkSoldiers);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x4CCu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    ebx = ecx;
    esi = 0;
    { const u32 left = memory<u32>(ebx + 0xDC), right = esi, result = u32(left - right); zero = result == 0; }
    push(c, edi);
    if (zero) goto at4A2F9D;
    if (memory<u8>(ebx + 0x20) != 0) goto at4A2F9D;
    eax = 0;
    memory<u32>(esp + 0x8C) = eax;
    memory<u32>(esp + 0x90) = eax;
    eax = memory<u32>(ebx + 0x4C);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x88) = esi;
    memory<u32>(esp + 0x2C) = esi;
    if (less || zero) goto at4A0EB5;
at4A0D85:
    eax = memory<u32>(ebx + 0x48);
    ecx = memory<u32>(eax + esi * 4);
    { const u8 left = memory<u8>(ecx + 0x38), right = 0, result = u8(left - right); zero = result == 0; }
    edi = eax + esi * 4;
    if (zero) goto at4A0E22;
    if (memory<u32>(ebx + 0xBC) != 0) goto at4A0DAD;
    edx = memory<u32>(ebx + 0xD8);
    if (s32(memory<u32>(edx + 0x10)) > 0) goto at4A0DC2;
at4A0DAD:
    if (memory<u32>(ebx + 0xC8) != 0) goto at4A0E15;
    eax = memory<u32>(ebx + 0xD8);
    if (s32(memory<u32>(eax + 0x14)) <= 0) goto at4A0E15;
at4A0DC2:
    ecx = memory<u32>(ebx + 0x48);
    eax = memory<u32>(ecx + esi * 4);
    fpu.push(memory<s32>(eax + 0x2C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<s32>(esp + 0x2C));
    eax = truncated(fpu.pop());  // to a whole number
    memory<u32>(esp + 0x2C) = eax;
    eax = memory<u32>(edi);
    if (memory<u8>(eax + 0x38) == 0) goto at4A0DEF;
    edx = 0;
    setLow(edx, (memory<u8>(eax + 0x39) != u8(edx)) ? 1 : 0);
    eax = edx;
    goto at4A0DF4;
at4A0DEF:
    eax = 2;
at4A0DF4:
    edi = esp + eax * 4 + 0x88;
    eax = memory<u32>(ebx + 0x48);
    eax = memory<u32>(eax + esi * 4);
    fpu.push(memory<s32>(eax + 0x2C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<s32>(edi));
    eax = truncated(fpu.pop());  // to a whole number
    memory<u32>(edi) = eax;
    goto at4A0E9D;
at4A0E15:
    if (esi < 3u) memory<u32>(esp + esi * 4 + 0x88) = 0;                   // memreview: three numbers, one for a kind of soldier; esi is the number of the group
    goto at4A0E9D;
at4A0E22:
    if (memory<u32>(ebx + 0xD4) != 0) goto at4A0E9D;
    ecx = memory<u32>(ebx + 0xD8);
    ebp = memory<u32>(ecx + 0x10);
    if (s32(ebp) <= 0) goto at4A0E9D;
    edx = memory<u32>(ebx + 0x48);
    eax = memory<u32>(edx + esi * 4);
    fpu.push(memory<s32>(eax + 0x2C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<s32>(esp + 0x2C));
    eax = truncated(fpu.pop());  // to a whole number
    memory<u32>(esp + 0x2C) = eax;
    eax = memory<u32>(edi);
    if (memory<u8>(eax + 0x38) == 0) goto at4A0E65;
    ecx = 0;
    setLow(ecx, (memory<u8>(eax + 0x39) != u8(ecx)) ? 1 : 0);
    eax = ecx;
    goto at4A0E6A;
at4A0E65:
    eax = 2;
at4A0E6A:
    edx = memory<u32>(ebx + 0x48);
    edi = esp + eax * 4 + 0x88;
    eax = memory<u32>(edx + esi * 4);
    fpu.push(memory<s32>(eax + 0x2C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<s32>(edi));
    eax = truncated(fpu.pop());  // to a whole number
    { const u32 left = memory<u32>(ebx + 0xBC), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(edi) = eax;
    if (!zero) goto at4A0E9D;
    if (ebp != 1) goto at4A0E9D;
    eax = memory<u32>(ebx + 0xD8);
    memory<u32>(eax + 0x10) += ebp;
at4A0E9D:
    esi += 1;
    if (s32(esi) < s32(memory<u32>(ebx + 0x4C))) goto at4A0D85;
    esi = 0;
    if (s32(memory<u32>(esp + 0x2C)) > s32(esi)) goto at4A0F7B;
at4A0EB5:
    eax = memory<u32>(ebx + 0xD8);
    if (s32(memory<u32>(eax + 0x10)) <= s32(esi)) goto at4A2F9D;
    eax = memory<u32>(ebx + 0xB8);
    esi = memory<u32>(eax);
    edi = ebx + 0xB4;
at4A0ED2:
    { const u32 left = edi, right = edi, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(edi + 4);
    if (zero) goto at4A0EDE;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1BE);  // LIBCRT_unmatched_00bf6713
at4A0EDE:
    if (esi == ebp) goto at4A0F18;
    if (esi != memory<u32>(edi + 4)) goto at4A0EEC;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1CC);  // LIBCRT_unmatched_00bf6713
at4A0EEC:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38B8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x38) = x0.u[0];
    if (esi != memory<u32>(edi + 4)) goto at4A0F03;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1E3);  // LIBCRT_unmatched_00bf6713
at4A0F03:
    memory<u32>(esi + 0x34) = 6;
    if (esi != memory<u32>(edi + 4)) goto at4A0F14;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1F4);  // LIBCRT_unmatched_00bf6713
at4A0F14:
    esi = memory<u32>(esi);
    goto at4A0ED2;
at4A0F18:
    if (memory<u32>(ebx + 0xDC) == 0) goto at4A0F7B;
    esi = 0;
    if (s32(memory<u32>(ebx + 0x4C)) <= s32(esi)) goto at4A0F7B;
    ebp = memory<u32>(ebx + 0x48);
    goto at4A0F30;
at4A0F30:
    ecx = memory<u32>(ebp + esi * 4);
    if (memory<u8>(ecx + 0x38) == 0) goto at4A0F73;
    edx = ecx;
    if (memory<u8>(edx + 0x39) != 0) goto at4A0F73;
    eax = edx;
    if (memory<u8>(eax + 0x38) == 0) goto at4A0F56;
    ecx = 0;
    setLow(ecx, (memory<u8>(eax + 0x39) != u8(ecx)) ? 1 : 0);
    edi = ecx;
    goto at4A0F5B;
at4A0F56:
    edi = 2;
at4A0F5B:
    edx = memory<u32>(ebx + 0x48);
    eax = memory<u32>(edx + esi * 4);
    fpu.push(memory<s32>(eax + 0x2C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x14));
    eax = truncated(fpu.pop());  // to a whole number
    memory<u32>(esp + edi * 4 + 0x88) = eax;
at4A0F73:
    esi += 1;
    if (s32(esi) < s32(memory<u32>(ebx + 0x4C))) goto at4A0F30;
at4A0F7B:
    ebp = memory<u32>(ebx + 0x4C);
    x0 = {};
    eax = 0;
    esi = 0;
    { const u32 result = u32(ebp); zero = result == 0; less = s32(result) < 0; }
    memory<u32>(esp + 0x7C) = x0.u[0];
    memory<u32>(esp + 0x80) = eax;
    memory<u32>(esp + 0x84) = eax;
    if (less || zero) goto at4A0FCE;
    ecx = memory<u32>(ebx + 0x48);
at4A0FA0:
    edi = memory<u32>(ecx);
    if (memory<u8>(edi + 0x38) == 0) goto at4A0FB2;
    eax = 0;
    setLow(eax, (memory<u8>(edi + 0x39) != u8(eax)) ? 1 : 0);
    goto at4A0FB7;
at4A0FB2:
    eax = 2;
at4A0FB7:
    edx = edi;
    fpu.push(memory<float>(edx + 0x14));
    eax = esp + eax * 4 + 0x7C;
    fpu[0] = fpu.add(fpu[0], memory<float>(eax));
    esi += 1;
    ecx += 4;
    { const u32 left = esi, right = ebp, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<float>(eax) = float(fpu.pop());
    if (less) goto at4A0FA0;
at4A0FCE:
    fpu.push(memory<float>(esp + 0x7C));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 0;
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x2C5);  // Random_UniformFloatRange
    memory<float>(esp + 0x7C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x80));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 0;
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x2E3);  // Random_UniformFloatRange
    memory<float>(esp + 0x80) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x84));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 0;
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x304);  // Random_UniformFloatRange
    memory<float>(esp + 0x84) = float(fpu.pop());
    ebp = 0;
    { const u32 left = memory<u32>(ebx + 0x4C), right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x30) = ebp;
    if (less || zero) goto at4A2F9D;
    edx = ebp + 1;
    ecx = ecx;
at4A1040:
    eax = memory<u32>(ebx + 0x48);
    edi = ebp * 4;
    esi = memory<u32>(eax + edi);
    eax += edi;
    { const u8 left = memory<u8>(esi + 0x38), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x14) = edi;
    if (zero) goto at4A1067;
    ecx = 0;
    setLow(ecx, (memory<u8>(esi + 0x39) != u8(ecx)) ? 1 : 0);
    memory<u32>(esp + 0x78) = ecx;
    goto at4A106F;
at4A1067:
    memory<u32>(esp + 0x78) = 2;
at4A106F:
    if (memory<u8>(esi + 0x38) == 0) goto at4A107F;
    ecx = 0;
    setLow(ecx, (memory<u8>(esi + 0x39) != u8(ecx)) ? 1 : 0);
    goto at4A1084;
at4A107F:
    ecx = 2;
at4A1084:
    if (s32(memory<u32>(esp + ecx * 4 + 0x88)) <= 0) goto at4A2F89;
    ecx = esi;
    if (memory<u8>(ecx + 0x39) == 0) goto at4A10A9;
    ecx = memory<u32>(ebx + 0xD8);
    if (s32(memory<u32>(ecx + 0x14)) < s32(edx)) goto at4A2F89;
at4A10A9:
    ecx = esi;
    if (memory<u8>(ecx + 0x39) != 0) goto at4A10C0;
    ecx = memory<u32>(ebx + 0xD8);
    if (s32(memory<u32>(ecx + 0x10)) < s32(edx)) goto at4A2F89;
at4A10C0:
    if (memory<u8>(esi + 0x38) == 0) goto at4A10D0;
    ecx = 0;
    setLow(ecx, (memory<u8>(esi + 0x39) != u8(ecx)) ? 1 : 0);
    goto at4A10D5;
at4A10D0:
    ecx = 2;
at4A10D5:
    { const u8 left = memory<u8>(esi + 0x38), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<float>(esp + ecx * 4 + 0x7C));
    ecx = esp + ecx * 4 + 0x7C;
    edx = esi;
    fpu[0] = fpu.sub(fpu[0], memory<float>(edx + 0x14));
    memory<float>(ecx) = float(fpu.pop());
    if (zero) goto at4A10F4;
    ecx = 0;
    setLow(ecx, (memory<u8>(esi + 0x39) != u8(ecx)) ? 1 : 0);
    goto at4A10F9;
at4A10F4:
    ecx = 2;
at4A10F9:
    x0 = {};
    if (!(x0.f[0] > memory<float>(esp + ecx * 4 + 0x7C))) goto at4A2F89;
    eax = esi;
    if (memory<u8>(eax + 0x39) != 0) goto at4A1121;
    ecx = memory<u32>(ebx + 0xD8);
    if (s32(memory<u32>(ecx + 0x10)) <= 0) goto at4A1121;
    eax = ecx;
    memory<u32>(eax + 0x10) += 0xFFFFFFFFu;
at4A1121:
    edx = memory<u32>(ebx + 0x48);
    eax = memory<u32>(edi + edx);
    if (memory<u8>(eax + 0x39) == 0) goto at4A113F;
    ecx = memory<u32>(ebx + 0xD8);
    if (s32(memory<u32>(ecx + 0x14)) <= 0) goto at4A113F;
    eax = ecx;
    memory<u32>(eax + 0x14) += 0xFFFFFFFFu;
at4A113F:
    edx = memory<u32>(ebx + 0x48);
    eax = memory<u32>(edx + edi);
    edx += edi;
    { const u8 left = memory<u8>(eax + 0x39), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(ebx + 0xD8);
    if (!zero) goto at4A1157;
    ecx = memory<u32>(eax);
    goto at4A115A;
at4A1157:
    ecx = memory<u32>(eax + 8);
at4A115A:
    if (ecx == 0) goto at4A1166;
    ecx += 0x1E4u;
    goto at4A1168;
at4A1166:
    ecx = 0;
at4A1168:
    edx = memory<u32>(edx);
    { const u8 left = memory<u8>(edx + 0x39), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = ecx;
    if (zero) goto at4A117F;
    edx = memory<u32>(eax + 0xC);
    if (edx == 0) goto at4A117F;
    eax = edx;
    goto at4A1182;
at4A117F:
    eax = memory<u32>(eax + 4);
at4A1182:
    if (eax == 0) goto at4A118E;
    esi = eax + 0x1E4;
    goto at4A1190;
at4A118E:
    esi = 0;
at4A1190:
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x48) = esi;
    if (zero) goto at4A2F89;
    if (esi == 0) goto at4A2F89;
    ecx = memory<u32>(esi + 8);
    if (ecx == 0) goto at4A125C;
    eax = memory<u32>(esi + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax != 4) goto at4A125C;
    eax = ecx;
    if (eax != 0) goto at4A11CA;
    ebp = 0;
    goto at4A11D2;
at4A11CA:
    ebp = memory<u32>(esi + 0xC);
    ebp -= eax;
    ebp = u32(s32(ebp) >> 2);
at4A11D2:
    push(c, 0);
    eax = esp + 0x3BC;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::planes::pointOfPath, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x4C3);  // ScenePath_TransformPointToWorld
    ebp += 0xFFFFFFFFu;
    push(c, ebp);
    ecx = esp + 0x3EC;
    push(c, ecx);
    ecx = esi;
    edi = eax;
    enter(c, esp, game::exe::fn::planes::pointOfPath, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x4D8);  // ScenePath_TransformPointToWorld
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 4));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 8));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x1C));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x40));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at4A1281;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x40) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38B8); x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] > memory<float>(esp + 0x40)) goto at4A1283;
at4A125C:
    memory<u8>(esp + 0x1B) = u8(1);
at4A1261:
    edx = memory<u32>(ebx + 0x48);
    eax = memory<u32>(esp + 0x14);
    ecx = memory<u32>(eax + edx);
    setLow(edx, memory<u8>(ecx + 0x39));
    eax = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(eax + 8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x37) = u8(u8(edx));
    if (!zero) goto at4A128A;
    eax = 0;
    goto at4A1292;
at4A1281:
     fpu.drop();
at4A1283:
    memory<u8>(esp + 0x1B) = u8(0);
    goto at4A1261;
at4A128A:
    eax = memory<u32>(eax + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
at4A1292:
    esi = eax + 1;
    ecx = 0;
    eax = esi;
    edx = 0x40u;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    ecx = 0 - ecx;
    ecx |= eax;
    push(c, ecx);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x58D);  // operator_new
    edi = memory<u32>(esp + 0x40);
    esi = eax;
    esp += 4;
    ecx = edi;
    memory<u32>(esp + 0x40) = esi;
    ebp = 0;
    enter(c, esp, game::exe::fn::script::pathPointCountCall, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x5A3);
    if (s32(eax) <= 0) goto at4A13A5;
    esi += 8;
    edi = edi;
at4A12D0:
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    push(c, ebp);
    ecx = edi;
    memory<u32>(esi - 8) = x1.u[0];
    memory<u32>(esi - 4) = x0.u[0];
    memory<u32>(esi) = x0.u[0];
    memory<u32>(esi + 4) = x0.u[0];
    memory<u32>(esi + 8) = x0.u[0];
    memory<u32>(esi + 0xC) = x1.u[0];
    memory<u32>(esi + 0x10) = x0.u[0];
    memory<u32>(esi + 0x14) = x0.u[0];
    memory<u32>(esi + 0x18) = x0.u[0];
    memory<u32>(esi + 0x1C) = x0.u[0];
    memory<u32>(esi + 0x20) = x1.u[0];
    memory<u32>(esi + 0x24) = x0.u[0];
    memory<u32>(esi + 0x28) = x0.u[0];
    memory<u32>(esi + 0x2C) = x0.u[0];
    memory<u32>(esi + 0x30) = x0.u[0];
    memory<u32>(esi + 0x34) = x1.u[0];
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x612);
    memory<float>(esp + 0x38) = float(fpu.pop());
    { const u32 bits = memory<u32>(edi + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x200) = x0.u[0];
    fpu.push(memory<float>(esp + 0x200));
    memory<u32>(esp + 0x18C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x38));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at4A1377;
    fpu.push(memory<float>(esp + 0x18C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE6638));
    memory<float>(esp + 0x38) = float(fpu.pop());
at4A1377:
    fpu.push(memory<float>(esp + 0x38));
    push(c, 1);
    eax = esi + 0x18;
    push(c, eax);
    eax = esi + 0x28;
    push(c, eax);
    push(c, ecx);
    ecx = edi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::camera::BSP_CameraPath_SampleWorld, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x670);  // CameraPath_SampleWorld
    ecx = edi;
    ebp += 1;
    esi += 0x40u;
    enter(c, esp, game::exe::fn::script::pathPointCountCall, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x67D);
    if (s32(ebp) < s32(eax)) goto at4A12D0;
at4A13A5:
    if (memory<u8>(esp + 0x1B) != 0) goto at4A16D6;
    esi = memory<u32>(esp + 0x48);
    push(c, 0);
    eax = esp + 0x3D4;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::planes::pointOfPath, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x6A5);  // ScenePath_TransformPointToWorld
    push(c, eax);
    push(c, 4);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_PathPoints_SetPointLocal, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x6AF);  // PathPoints_SetPointLocal
    ecx = memory<u32>(edi + 8);
    if (ecx != 0) goto at4A13DA;
    eax = 0;
    goto at4A13E2;
at4A13DA:
    eax = memory<u32>(edi + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
at4A13E2:
    eax += 0xFFFFFFFFu;
    push(c, eax);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::planes::pointOfPath, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x6D5);  // ScenePath_TransformPointToWorld
    ecx = memory<u32>(esp + 0x48);
    ebp = 0;
    esi = 0;
    enter(c, esp, game::exe::fn::script::pathPointCountCall, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x6E2);
    eax -= 2;
    if (s32(eax) <= 0) goto at4A14FF;
    fpu.push(memory<float>(esp + 0xDC));
    edi = 0;
    fpu.push(memory<float>(esp + 0xD8));
    memory<u32>(esp + 0x1C) = edi;
    fpu.push(memory<float>(esp + 0xD4));
    goto at4A1447;
at4A1430:
    fpu.push(memory<float>(esp + 0xD4));
    fpu.push(memory<float>(esp + 0xD8));
    fpu.push(memory<float>(esp + 0xDC));
    std::swap(fpu[0], fpu[2]);
at4A1447:
    fpu.push(memory<float>(esp + edi + 0x358));
    eax = memory<u32>(esp + 0x1C);
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    eax = esp + eax + 0x358;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + edi + 0x35C));
    fpu[0] = fpu.sub(fpu[0], fpu[2]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + edi + 0x360));
    fpu[0] = fpu.sub(fpu[0], fpu[3]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(eax), fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(eax + 4), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(eax + 8), fpu[0]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x44));
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at4A14E5;
    ebp = esi;
    memory<u32>(esp + 0x1C) = edi;
at4A14E5:
    ecx = memory<u32>(esp + 0x48);
    esi += 1;
    edi += 0xCu;
    enter(c, esp, game::exe::fn::script::pathPointCountCall, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x7D4);
    eax -= 2;
    if (s32(esi) < s32(eax)) goto at4A1430;
at4A14FF:
    esi = memory<u32>(esp + 0x48);
    edx = ebp - 1;
    ecx = esi;
    memory<u32>(esp + 0x1C) = edx;
    enter(c, esp, game::exe::fn::script::pathPointCountCall, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x7F1);
    eax += memory<u32>(esp + 0x1C);
    if (s32(ebp) >= s32(eax)) goto at4A1567;
    edi = esp + 0x360;
at4A1520:
    ecx = esi;
    enter(c, esp, game::exe::fn::script::pathPointCountCall, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x807);
    ecx = eax;
    eax = ebp;
    ecx -= 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    ecx = esi;
    push(c, edx);
    edx = esp + 0x3A4;
    push(c, edx);
    enter(c, esp, game::exe::fn::planes::pointOfPath, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x821);  // ScenePath_TransformPointToWorld
    fpu.push(memory<float>(eax));
    memory<float>(edi - 8) = float(fpu.pop());
    ecx = esi;
    fpu.push(memory<float>(eax + 4));
    ebp += 1;
    memory<float>(edi - 4) = float(fpu.pop());
    edi += 0xCu;
    fpu.push(memory<float>(eax + 8));
    memory<float>(edi - 0xC) = float(fpu.pop());
    enter(c, esp, game::exe::fn::script::pathPointCountCall, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x83F);
    eax += memory<u32>(esp + 0x1C);
    if (s32(ebp) < s32(eax)) goto at4A1520;
at4A1567:
    ecx = esi;
    edi = 0;
    enter(c, esp, game::exe::fn::script::pathPointCountCall, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x850);
    eax -= 1;
    if (s32(eax) <= 0) goto at4A159D;
    ebp = esp + 0x358;
    edi = edi;
at4A1580:
    push(c, ebp);
    push(c, edi);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_PathPoints_SetPointLocal, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x869);  // PathPoints_SetPointLocal
    ecx = esi;
    edi += 1;
    ebp += 0xCu;
    enter(c, esp, game::exe::fn::script::pathPointCountCall, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x876);
    eax -= 1;
    if (s32(edi) < s32(eax)) goto at4A1580;
at4A159D:
    fpu.push(memory<float>(esp + 0x364));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x358));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x368));
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    memory<u32>(esp + 0x204) = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x35C));
    memory<u32>(esp + 0x54) = x0.u[0];
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x36C));
    { const u32 bits = memory<u32>(esp + 0x10); x1 = {}; x1.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    memory<u32>(esp + 0x17C) = x1.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x360));
    memory<u32>(esp + 0x58) = x1.u[0];
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x370));
    { const u32 bits = memory<u32>(esp + 0x10); x2 = {}; x2.u[0] = bits; }
    fpu[3] = fpu.sub(fpu[0], fpu[3]); fpu.drop();
    memory<u32>(esp + 0x144) = x2.u[0];
    std::swap(fpu[0], fpu[2]);
    memory<u32>(esp + 0x5C) = x2.u[0];
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(esp + 0x374), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(esp + 0x378), fpu[0]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x6C) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x70) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x74) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0x17C));
    fpu.push(memory<float>(esp + 0x204));
    fpu.push(memory<float>(esp + 0x144));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at4A16D6;
    { const u32 bits = memory<u32>(esp + 0x1C); x3 = {}; x3.u[0] = bits; }
    memory<u32>(esp + 0x54) = x3.u[0];
    { const u32 bits = memory<u32>(esp + 0x14); x3 = {}; x3.u[0] = bits; }
    memory<u32>(esp + 0x58) = x3.u[0];
    { const u32 bits = memory<u32>(esp + 0x28); x3 = {}; x3.u[0] = bits; }
    memory<u32>(esp + 0x5C) = x3.u[0];
    memory<u32>(esp + 0x6C) = x0.u[0];
    memory<u32>(esp + 0x70) = x1.u[0];
    memory<u32>(esp + 0x74) = x2.u[0];
at4A16D6:
    fpu.push(memory<float>(esp + 0x58));
    fpu.push(memory<float>(esp + 0x54));
    fpu.push(memory<float>(esp + 0x5C));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at4A1724;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0xA0) = float(fpu.pop());
    goto at4A1732;
at4A1724:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0xA0) = x0.u[0];
at4A1732:
    fpu.push(memory<float>(esp + 0x70));
    fpu.push(memory<float>(esp + 0x6C));
    fpu.push(memory<float>(esp + 0x74));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x68) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x68));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at4A1780;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0xC0) = float(fpu.pop());
    goto at4A178E;
at4A1780:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0xC0) = x0.u[0];
at4A178E:
    { const u8 left = memory<u8>(esp + 0x1B), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<float>(esp + 0xA0));
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0xC0));
    memory<float>(esp + 0x14) = float(fpu.pop());
    if (zero) goto at4A18F1;
    esi = memory<u32>(esp + 0x48);
    ecx = memory<u32>(esi + 8);
    if (ecx != 0) goto at4A17BA;
    eax = 0;
    goto at4A17C2;
at4A17BA:
    eax = memory<u32>(esi + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
at4A17C2:
    ebp = eax - 1;
    eax = ebp - 1;
    push(c, eax);
    memory<u32>(esp + 0x48) = eax;
    eax = esp + 0x404;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::planes::pointOfPath, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xABC);  // ScenePath_TransformPointToWorld
    push(c, ebp);
    ecx = esp + 0x3E0;
    push(c, ecx);
    ecx = esi;
    edi = eax;
    enter(c, esp, game::exe::fn::planes::pointOfPath, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xACE);  // ScenePath_TransformPointToWorld
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 4));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 8));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at4A1870;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0xA8) = float(fpu.pop());
    goto at4A187E;
at4A1870:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0xA8) = x0.u[0];
at4A187E:
    { const u8 left = memory<u8>(esi + 0x18), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<float>(esp + 0xA8));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x1C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x14));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    if (!zero) goto at4A18C6;
    ecx = esi;
    enter(c, esp, game::exe::fn::camera::BSP_CameraPath_DeriveKnots, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xBA6);  // CameraPath_DeriveKnots
at4A18C6:
    eax = memory<u32>(esp + 0x30);
    edx = memory<u32>(esp + 0x44);
    edi = memory<u32>(ebx + 0x48);
    eax += eax;
    eax += eax;
    push(c, edx);
    ecx = esi;
    edi += eax;
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xBBF);
    eax = memory<u32>(edi);
    ecx = memory<u32>(eax + 0x2C);
    ecx += 1;
    memory<u32>(esp + 0x10) = ecx;
    fpu[0] = fpu.div(fpu[0], memory<s32>(esp + 0x10));
    goto at4A1938;
at4A18F1:
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at4A191F;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0xAC) = float(fpu.pop());
    goto at4A192D;
at4A191F:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0xAC) = x0.u[0];
at4A192D:
    fpu.push(memory<float>(esp + 0xAC));
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x14));
at4A1938:
    edx = memory<u32>(ebx + 0x48);
    memory<float>(esp + 0x60) = float(fpu.pop());
    eax = 0;
    memory<u32>(esp + 0x44) = eax;
    memory<u32>(esp + 0x64) = eax;
    memory<u32>(esp + 0x38) = eax;
    memory<u32>(esp + 0x2C) = eax;
    eax = memory<u32>(esp + 0x30);
    eax += eax;
    eax += eax;
    ecx = memory<u32>(eax + edx);
    eax += edx;
    edx = memory<u32>(ecx + 0x34);
    eax = ecx;
    eax = u32(::ships::placesOfRow(memory<s32>(eax + 0x30), memory<s32>(eax + 0x34)));   // memreview: MininRow may be the larger one
    memory<u32>(esp + 0x28) = edx;
    ecx = 0;
    eax += 1;
    edx = 4;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    ecx = 0 - ecx;
    ecx |= eax;
    push(c, ecx);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xC63);  // operator_new
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69D0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x98) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69CC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xA0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    esp += 4;
    { const u32 left = memory<u32>(ebx + 0xDC), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x164) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69C8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x1C) = eax;
    memory<u32>(esp + 0x16C) = x0.u[0];
    if (zero) goto at4A1AF8;
    ecx = memory<u32>(ebx + 0xDC);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x24C);
    push(c, 1);
    edx = esp + 0x3F8;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xCD5);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(ebx + 0xDC);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x24C);
    memory<u32>(esp + 0x94) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    push(c, 0);
    eax = esp + 0x410;
    push(c, eax);
    memory<u32>(esp + 0xA4) = x0.u[0];
    enter(c, esp, edx, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xD0A);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(ebx + 0x48);
    memory<u32>(esp + 0x300) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x30);
    eax += eax;
    eax += eax;
    esi = memory<u32>(eax + ecx);
    eax += ecx;
    { const u8 left = memory<u8>(esi + 0x38), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x308) = x0.u[0];
    if (zero) goto at4A1A65;
    ecx = 0;
    setLow(ecx, (memory<u8>(esi + 0x39) != u8(ecx)) ? 1 : 0);
    goto at4A1A6A;
at4A1A65:
    ecx = 2;
at4A1A6A:
    fpu.push(memory<float>(esp + 0x300));
    edx = esi;
    fpu.push(memory<float>(esp + 0x94));
    eax = memory<u32>(edx + 0x30);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<s32>(edx + 0x34));
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x308));
    fpu.push(memory<float>(esp + 0x9C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<s32>(esp + ecx * 4 + 0x88));
    ecx = edx;
    eax += memory<u32>(ecx + 0x34);
    fpu[0] = fpu.div(fpu[0], memory<float>(ecx + 0x14));
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    memory<u32>(esp + 0x10) = eax;
    fpu[0] = fpu.div(fpu[0], memory<s32>(esp + 0x10));
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x164) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x16C) = float(fpu[0]);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x9C) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x94) = float(fpu.pop());
at4A1AF8:
    memory<u32>(esp + 0x14) = 0;
at4A1B00:
    eax = memory<u32>(esp + 0x30);
    edx = memory<u32>(ebx + 0x48);
    eax += eax;
    eax += eax;
    ecx = memory<u32>(eax + edx);
    eax += edx;
    edx = memory<u32>(esp + 0x14);
    if (s32(edx) >= s32(memory<u32>(ecx + 0x2C))) goto at4A2BD7;
    esi = ecx;
    if (memory<u8>(esi + 0x38) == 0) goto at4A1B2F;
    ecx = 0;
    setLow(ecx, (memory<u8>(esi + 0x39) != u8(ecx)) ? 1 : 0);
    goto at4A1B34;
at4A1B2F:
    ecx = 2;
at4A1B34:
    if (s32(memory<u32>(esp + ecx * 4 + 0x88)) <= 0) goto at4A2BD7;
    eax = esi;
    eax = memory<u32>(eax + 0x34);
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    esp -= 8;
    ecx = 0;
    if (s32(memory<u32>(esp + 0x34)) >= s32(eax)) goto at4A1B71;
    fpu.push(0.0);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(ebx + 0x28);
    memory<float>(esp + 4) = float(fpu.pop());
    memory<u32>(esp) = x0.u[0];
    goto at4A1B7D;
at4A1B71:
    fpu.push(memory<float>(ebx + 0x28));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
at4A1B7D:
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xE62);  // Random_UniformFloatRange
    memory<float>(esp + 0x50) = float(fpu.pop());
    ecx = memory<u32>(esp + 0x30);
    fpu.push(memory<float>(ebx + 0x34));
    eax = memory<u32>(ebx + 0x48);
    ecx += ecx;
    esp -= 8;
    ecx += ecx;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x30));
    esi = memory<u32>(eax + ecx);
    eax += ecx;
    memory<float>(esp) = float(fpu.pop());
    ecx = 0;
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xE8D);  // Random_UniformFloatRange
    memory<float>(esp + 0x10) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x10));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<float>(esp + 0x1E4) = float(fpu.pop());
    eax = 0;
    memory<u32>(esp + 0x1B8) = eax;
    memory<u32>(esp + 0x1E0) = eax;
    eax = memory<u32>(esp + 0x78);
    ecx = eax + eax * 2 + 0x2D;
    edi = memory<u32>(ebx + ecx * 4 + 4);
    eax = memory<u32>(edi + 4);
    memory<u32>(esp + 0x1B4) = esi;
    esi = ebx + ecx * 4;
    edx = esp + 0x1B4;
    push(c, edx);
    memory<u32>(esp + 0x1C0) = x0.u[0];
    x0 = {};
    push(c, eax);
    memory<u32>(esp + 0x1C8) = x0.u[0];
    memory<u32>(esp + 0x1D0) = x0.u[0];
    memory<u32>(esp + 0x1D4) = x0.u[0];
    memory<u32>(esp + 0x1D8) = x0.u[0];
    memory<u32>(esp + 0x1E0) = x0.u[0];
    memory<u32>(esp + 0x1E4) = x0.u[0];
    memory<u32>(esp + 0x1F4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE6448); x0 = {}; x0.u[0] = bits; }
    push(c, edi);
    ecx = esi;
    memory<u32>(esp + 0x1E0) = x1.u[0];
    memory<u32>(esp + 0x1FC) = x0.u[0];
    enter(c, esp, game::exe::fn::ships::fn_488E30, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xF49);
    push(c, 1);
    ecx = esi;
    ebp = eax;
    enter(c, esp, game::exe::fn::other::fn_490130, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xF54);
    x0.f[0] = float(s32(memory<u32>(esp + 0x2C)));
    memory<u32>(edi + 4) = ebp;
    eax = memory<u32>(ebp + 4);
    memory<u32>(eax) = ebp;
    eax = memory<u32>(esi + 4);
    edi = memory<u32>(eax + 4);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = x0.u[0];
    memory<u32>(esp + 0x2E8) = x0.u[0];
    x0.f[0] = float(s32(memory<u32>(esp + 0x38)));
    memory<u32>(esp + 0x154) = x0.u[0];
    memory<u32>(esp + 0x2F0) = x0.u[0];
    if (!zero) goto at4A1CBB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xF9B);  // LIBCRT_unmatched_00bf6713
at4A1CBB:
    if (edi != memory<u32>(esi + 4)) goto at4A1CC5;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xFA5);  // LIBCRT_unmatched_00bf6713
at4A1CC5:
    { const u32 bits = memory<u32>(esp + 0x2E8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x1C) = x0.u[0];
    x0 = {};
    memory<u32>(edi + 0x20) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x2F0); x0 = {}; x0.u[0] = bits; }
    push(c, 0x2Cu);
    memory<u32>(edi + 0x24) = x0.u[0];
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xFD0);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x20) = eax;
    ebp = 0;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4E4) = ebp;
    if (zero) goto at4A1D15;
    ecx = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(ecx + 0x14);
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_PathComponent_Construct, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0xFF3);  // PathComponent_Construct
    ebp = eax;
at4A1D15:
    eax = memory<u32>(esi + 4);
    edi = memory<u32>(eax + 4);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4E4) = 0xFFFFFFFFu;
    if (!zero) goto at4A1D2F;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x100F);  // LIBCRT_unmatched_00bf6713
at4A1D2F:
    if (edi != memory<u32>(esi + 4)) goto at4A1D39;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1019);  // LIBCRT_unmatched_00bf6713
at4A1D39:
    ecx = memory<u32>(esp + 0x3C);
    memory<u32>(edi + 0x18) = ebp;
    memory<u32>(esp + 0x4C) = 0;
    enter(c, esp, game::exe::fn::script::pathPointCountCall, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x102D);
    if (s32(eax) <= 0) goto at4A2662;
    ebp = memory<u32>(esp + 0x40);
    ebp += 8;
at4A1D5C:
    if (s32(memory<u32>(esp + 0x4C)) >= 1) goto at4A211F;
    if (memory<u8>(esp + 0x37) != 0) goto at4A211F;
    fpu.push(memory<float>(esp + 0x224));
    edi = memory<u32>(ebx + 0xDC);
    { const u8 left = memory<u8>(edi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x164));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x94));
    memory<float>(esp + 0xC8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x154));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x16C));
    memory<double>(esp + 0x20) = fpu[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x9C));
    memory<float>(esp + 0xD0) = float(fpu.pop());
    if (zero) goto at4A1DC8;
    ecx = edi + 0xCC;
    goto at4A1E68;
at4A1DC8:
    ecx = memory<u32>(edi + 0x3C);
    if (ecx == 0) goto at4A1DD4;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x10B4);  // EntityPose_RefreshWorld
at4A1DD4:
    eax = memory<u32>(edi + 0x3C);
    if (eax == 0) goto at4A1DF3;
    eax += 0xCCu;
    push(c, eax);
    edx = esp + 0x45C;
    push(c, edx);
    ecx = edi + 0x74;
    enter(c, esp, game::exe::fn::ship::multiplied, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x10D1);  // Matrix_Multiply4x4
    goto at4A1DF6;
at4A1DF3:
    eax = edi + 0x74;
at4A1DF6:
    fpu.push(memory<float>(eax));
    ecx = edi + 0xCC;
    memory<float>(ecx) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(ecx + 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ecx + 8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(ecx + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(ecx + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(ecx + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(ecx + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(ecx + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(ecx + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(ecx + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(ecx + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(ecx + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    memory<float>(ecx + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    memory<float>(ecx + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(ecx + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    memory<float>(ecx + 0x3C) = float(fpu.pop());
    memory<u8>(edi + 0xC8) = u8(1);
    memory<u8>(edi + 0x10C) = u8(0);
at4A1E68:
    { const u32 bits = memory<u32>(esp + 0xC8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x318) = x0.u[0];
    x0 = {};
    memory<u32>(esp + 0x31C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    eax = esp + 0x41C;
    memory<u32>(esp + 0x324) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = esp + 0x320;
    memory<u32>(esp + 0x32C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Vector4f_Transform, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x119E);  // Vector4f_Transform
    fpu.push(memory<float>(eax));
    memory<float>(esp + 0x214) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esp + 0x218) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esp + 0x21C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    eax = memory<u32>(esi + 4);
    memory<float>(esp + 0x220) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x220));
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x214));
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x2D0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x218));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x2D4) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x21C));
    memory<float>(esp + 0x2D8) = float(fpu.pop());
    edi = memory<u32>(eax + 4);
    if (edi != eax) goto at4A1F39;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1219);  // LIBCRT_unmatched_00bf6713
at4A1F39:
    if (edi != memory<u32>(esi + 4)) goto at4A1F43;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1223);  // LIBCRT_unmatched_00bf6713
at4A1F43:
    ecx = esp + 0x2D0;
    push(c, ecx);
    ecx = memory<u32>(edi + 0x18);
    enter(c, esp, game::exe::fn::other::BSP_PathPoints_AddPointLocal, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1233);  // PathPoints_AddPointLocal
    fpu.push(memory<double>(esp + 0x20));
    edi = memory<u32>(ebx + 0xDC);
    memory<float>(esp + 0x10) = float(fpu.pop());
    { const u8 left = memory<u8>(edi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = std::fabs(fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xD0));
    memory<float>(esp + 0xD0) = float(fpu.pop());
    if (zero) goto at4A1F97;
    ecx = edi + 0xCC;
    goto at4A2037;
at4A1F97:
    ecx = memory<u32>(edi + 0x3C);
    if (ecx == 0) goto at4A1FA3;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1283);  // EntityPose_RefreshWorld
at4A1FA3:
    eax = memory<u32>(edi + 0x3C);
    if (eax == 0) goto at4A1FC2;
    eax += 0xCCu;
    push(c, eax);
    edx = esp + 0x49C;
    push(c, edx);
    ecx = edi + 0x74;
    enter(c, esp, game::exe::fn::ship::multiplied, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x12A0);  // Matrix_Multiply4x4
    goto at4A1FC5;
at4A1FC2:
    eax = edi + 0x74;
at4A1FC5:
    fpu.push(memory<float>(eax));
    ecx = edi + 0xCC;
    memory<float>(ecx) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(ecx + 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ecx + 8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(ecx + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(ecx + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(ecx + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(ecx + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(ecx + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(ecx + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(ecx + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(ecx + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(ecx + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    memory<float>(ecx + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    memory<float>(ecx + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(ecx + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    memory<float>(ecx + 0x3C) = float(fpu.pop());
    memory<u8>(edi + 0xC8) = u8(1);
    memory<u8>(edi + 0x10C) = u8(0);
at4A2037:
    { const u32 bits = memory<u32>(esp + 0xC8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x338) = x0.u[0];
    x0 = {};
    memory<u32>(esp + 0x33C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    eax = esp + 0x43C;
    memory<u32>(esp + 0x344) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = esp + 0x340;
    memory<u32>(esp + 0x34C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Vector4f_Transform, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x136D);  // Vector4f_Transform
    fpu.push(memory<float>(eax));
    memory<float>(esp + 0x228) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esp + 0x22C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esp + 0x230) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    eax = memory<u32>(esi + 4);
    memory<float>(esp + 0x234) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x234));
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x228));
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x2DC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x22C));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x2E0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x230));
    memory<float>(esp + 0x2E4) = float(fpu.pop());
    edi = memory<u32>(eax + 4);
    if (edi != eax) goto at4A2108;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x13E8);  // LIBCRT_unmatched_00bf6713
at4A2108:
    if (edi != memory<u32>(esi + 4)) goto at4A2112;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x13F2);  // LIBCRT_unmatched_00bf6713
at4A2112:
    ecx = esp + 0x2DC;
    push(c, ecx);
    goto at4A263B;
at4A211F:
    { const u32 bits = memory<u32>(ebp - 8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE0) = x0.u[0];
    { const u32 bits = memory<u32>(ebp - 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE4) = x0.u[0];
    { const u32 bits = memory<u32>(ebp); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE8) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xEC) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xF0) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0xC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xF4) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x10); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xF8) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x14); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xFC) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x100) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x104) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x20); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x108) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x24); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x10C) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x28); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x110) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x2C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x114) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x30); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x118) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x11C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8758C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xF0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87590); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xF4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87594); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xE0;
    memory<u32>(esp + 0xF8) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x151E);  // Matrix_OrthonormalizeFromRowYThenZ
    if (s32(memory<u32>(esp + 0x4C)) > 0) goto at4A24B7;
    if (memory<u8>(esp + 0x37) == 0) goto at4A24B7;
    ecx = memory<u32>(esp + 0x3C);
    push(c, 0);
    edx = esp + 0x3B0;
    push(c, edx);
    enter(c, esp, game::exe::fn::planes::pointOfPath, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1547);  // ScenePath_TransformPointToWorld
    ecx = memory<u32>(esp + 0x3C);
    edi = eax;
    push(c, 1);
    eax = esp + 0x3C8;
    push(c, eax);
    enter(c, esp, game::exe::fn::planes::pointOfPath, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x155C);  // ScenePath_TransformPointToWorld
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi));
    memory<float>(esp + 0xB4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 4));
    memory<float>(esp + 0xB8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 8));
    memory<float>(esp + 0xBC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xB8));
    fpu.push(memory<float>(esp + 0xB4));
    fpu.push(memory<float>(esp + 0xBC));
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x10));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at4A2312;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0xB0) = float(fpu.pop());
    goto at4A2320;
at4A2312:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0xB0) = x0.u[0];
at4A2320:
    fpu.push(memory<float>(esp + 0xB0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    ecx = ebx + 0x58;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xB4));
    push(c, ecx);
    edx = esp + 0x44C;
    push(c, edx);
    memory<float>(esp + 0x178) = float(fpu.pop());
    ecx = esp + 0x350;
    memory<u32>(esp + 0x35C) = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xC0));
    memory<float>(esp + 0x17C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xC4));
    memory<float>(esp + 0x180) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x178));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A308));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x25C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x17C));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x260) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x180));
    memory<float>(esp + 0x264) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x118));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x25C));
    memory<float>(esp + 0x128) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x11C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x260));
    memory<float>(esp + 0x12C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x120));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x264));
    memory<float>(esp + 0x130) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x128));
    memory<float>(esp + 0x350) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x12C));
    memory<float>(esp + 0x354) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x130));
    memory<float>(esp + 0x358) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Vector4f_Transform, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x16FD);  // Vector4f_Transform
    fpu.push(memory<float>(eax));
    memory<float>(esp + 0x244) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esp + 0x248) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esp + 0x24C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    eax = memory<u32>(esi + 4);
    memory<float>(esp + 0x250) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x250));
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x244));
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x2C4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x248));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x2C8) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x24C));
    memory<float>(esp + 0x2CC) = float(fpu.pop());
    edi = memory<u32>(eax + 4);
    if (edi != eax) goto at4A2498;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1778);  // LIBCRT_unmatched_00bf6713
at4A2498:
    if (edi != memory<u32>(esi + 4)) goto at4A24A2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1782);  // LIBCRT_unmatched_00bf6713
at4A24A2:
    ecx = memory<u32>(edi + 0x18);
    eax = esp + 0x2C4;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_PathPoints_AddPointLocal, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1792);  // PathPoints_AddPointLocal
    goto at4A254F;
at4A24B7:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 0;
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x17B0);  // Random_UniformFloatRange
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE69C0));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x50));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xE0));
    memory<float>(esp + 0x208) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xE4));
    memory<float>(esp + 0x20C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xE8));
    memory<float>(esp + 0x210) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x208));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x110));
    memory<float>(esp + 0x110) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x114));
    memory<float>(esp + 0x114) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x210));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x118));
    memory<float>(esp + 0x118) = float(fpu.pop());
at4A254F:
    { const u32 bits = memory<u32>(esp + 0x110); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x328) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x114); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x32C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x118); x0 = {}; x0.u[0] = bits; }
    ecx = ebx + 0x58;
    push(c, ecx);
    edx = esp + 0x42C;
    memory<u32>(esp + 0x334) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esp + 0x330;
    memory<u32>(esp + 0x33C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Vector4f_Transform, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x188E);  // Vector4f_Transform
    fpu.push(memory<float>(eax));
    memory<float>(esp + 0x260) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esp + 0x264) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esp + 0x268) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    eax = memory<u32>(esi + 4);
    memory<float>(esp + 0x26C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x26C));
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x260));
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x2F4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x264));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x2F8) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x268));
    memory<float>(esp + 0x2FC) = float(fpu.pop());
    edi = memory<u32>(eax + 4);
    if (edi != eax) goto at4A2629;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1909);  // LIBCRT_unmatched_00bf6713
at4A2629:
    if (edi != memory<u32>(esi + 4)) goto at4A2633;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1913);  // LIBCRT_unmatched_00bf6713
at4A2633:
    eax = esp + 0x2F4;
    push(c, eax);
at4A263B:
    ecx = memory<u32>(edi + 0x18);
    enter(c, esp, game::exe::fn::other::BSP_PathPoints_AddPointLocal, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1923);  // PathPoints_AddPointLocal
    edi = memory<u32>(esp + 0x4C);
    ecx = memory<u32>(esp + 0x3C);
    edi += 1;
    memory<u32>(esp + 0x4C) = edi;
    ebp += 0x40u;
    enter(c, esp, game::exe::fn::script::pathPointCountCall, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x193A);
    if (s32(edi) < s32(eax)) goto at4A1D5C;
at4A2662:
    fpu.push(memory<float>(esp + 0x54));
    ecx = 1;
    { const double copy = fpu[0]; fpu.push(copy); }
    memory<u32>(esp + 0x64) += ecx;
    fpu.push(memory<float>(esp + 0x60));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x50));
    memory<float>(esp + 0x19C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x58));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.div(fpu[0], fpu[2]);
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp + 0x1A0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x5C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.div(fpu[0], fpu[3]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x1A4) = float(fpu.pop());
    fpu.push(memory<s32>(esp + 0x64));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x19C));
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x238) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x1A0));
    memory<float>(esp + 0x23C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x1A4));
    memory<float>(esp + 0x240) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x238));
    fpu.push(memory<float>(esp + 0x23C));
    fpu.push(memory<float>(esp + 0x240));
    { const double copy = fpu[5]; fpu.push(copy); }
    fpu[6] = fpu.mul(fpu[6], fpu[0]); fpu.drop();
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[5]);
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at4A275B;
    memory<u32>(esp + 0x44) += ecx;
    memory<u32>(esp + 0x64) = 0;
at4A275B:
    if (memory<u8>(esp + 0x1B) != 0) goto at4A2A01;
    fpu.push(memory<float>(esp + 0x68));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at4A2794;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0xA4) = float(fpu.pop());
    goto at4A27A2;
at4A2794:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0xA4) = x0.u[0];
at4A27A2:
    fpu.push(memory<float>(esp + 0x68));
    ecx = memory<u32>(ebx + 0x48);
    ebp = memory<u32>(esp + 0x30);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    edi = ecx + ebp * 4;
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at4A27DA;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0xC4) = float(fpu.pop());
    goto at4A27E8;
at4A27DA:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0xC4) = x0.u[0];
at4A27E8:
    edx = memory<u32>(edi);
    fpu.push(memory<float>(esp + 0xC4));
    fpu[0] = fpu.div(fpu[0], memory<float>(edx + 0x20));
    eax = edx;
    esp -= 8;
    ecx = 0;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x74));
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x134) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x78));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(esp + 0x138) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(esp + 0x7C), fpu[0]);
    memory<float>(esp + 0x13C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xAC));
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x24));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1B38);  // Random_UniformFloatRange
    fpu[0] = fpu.add(fpu[0], memory<s32>(esp + 0x44));
    ecx = memory<u32>(ebx + 0x48);
    edx = memory<u32>(ecx + ebp * 4);
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = ecx + ebp * 4;
    eax = edx;
    esp -= 8;
    memory<u32>(esp + 0x144) = x0.u[0];
    memory<float>(esp + 0x28) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x134));
    ecx = 0;
    fpu.push(memory<float>(esp + 0x28));
    memory<u32>(esp + 0x148) = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x160) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x138));
    memory<float>(esp + 0x164) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x13C));
    memory<float>(esp + 0x168) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x58));
    memory<float>(esp + 0x140) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x24));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0x20));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1BCB);  // Random_UniformFloatRange
    fpu.push(memory<s32>(esp + 0x64));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x138));
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x148) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x13C));
    memory<float>(esp + 0x14C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x140));
    memory<float>(esp + 0x150) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x148));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x158));
    memory<float>(esp + 0x180) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14C));
    eax = memory<u32>(esi + 4);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x15C));
    memory<float>(esp + 0x184) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x150));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x160));
    memory<float>(esp + 0x188) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x180));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x358));
    memory<float>(esp + 0x30C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x184));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x35C));
    memory<float>(esp + 0x310) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x188));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x360));
    memory<float>(esp + 0x314) = float(fpu.pop());
    edi = memory<u32>(eax + 4);
    if (edi != eax) goto at4A29BE;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1C9E);  // LIBCRT_unmatched_00bf6713
at4A29BE:
    if (edi != memory<u32>(esi + 4)) goto at4A29C8;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1CA8);  // LIBCRT_unmatched_00bf6713
at4A29C8:
    ecx = esp + 0x30C;
    push(c, ecx);
    ecx = memory<u32>(edi + 0x18);
    enter(c, esp, game::exe::fn::other::BSP_PathPoints_AddPointLocal, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1CB8);  // PathPoints_AddPointLocal
    eax = memory<u32>(esi + 4);
    edi = memory<u32>(eax + 4);
    if (edi != eax) goto at4A29E7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1CC7);  // LIBCRT_unmatched_00bf6713
at4A29E7:
    if (edi != memory<u32>(esi + 4)) goto at4A29F1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1CD1);  // LIBCRT_unmatched_00bf6713
at4A29F1:
    ecx = memory<u32>(edi + 0x18);
    if (memory<u8>(ecx + 0x18) != 0) goto at4A2A05;
    enter(c, esp, game::exe::fn::camera::BSP_CameraPath_DeriveKnots, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1CDF);  // CameraPath_DeriveKnots
    goto at4A2A05;
at4A2A01:
    ebp = memory<u32>(esp + 0x30);
at4A2A05:
    edx = memory<u32>(ebx + 0x48);
    ecx = memory<u32>(edx + ebp * 4);
    { const u32 left = memory<u32>(ecx + 0xC), right = 0, result = u32(left - right); zero = result == 0; }
    eax = edx + ebp * 4;
    if (zero) goto at4A2A9C;
    edx = ecx;
    edi = memory<u32>(edx + 0xC);
    ecx = 0;
    enter(c, esp, game::exe::fn::random::bits, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1D04);  // RandomThreads_NextU32
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = edi; eax = u32(number / by); edx = u32(number % by); }
    eax = memory<u32>(esp + 0x30);
    ecx = memory<u32>(ebx + 0x48);
    eax += eax;
    eax += eax;
    eax += ecx;
    ecx = edx * 4;
    edx = memory<u32>(eax);
    edi = memory<u32>(edx + 8);
    eax = edx;
    ebp = memory<u32>(eax + 8);
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax + 4);
    edi += ecx;
    ebp += ecx;
    { const u32 left = eax, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x2B4) = eax;
    if (!zero) goto at4A2A61;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1D41);  // LIBCRT_unmatched_00bf6713
at4A2A61:
    ecx = memory<u32>(esp + 0x2B4);
    if (ecx != memory<u32>(esi + 4)) goto at4A2A72;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1D52);  // LIBCRT_unmatched_00bf6713
at4A2A72:
    edx = memory<u32>(edi);
    fpu.push(memory<float>(edx + 4));
    eax = memory<u32>(ebp);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 0;
    fpu.push(memory<float>(eax + 8));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1D6E);  // Random_UniformFloatRange
    ecx = memory<u32>(esp + 0x2B4);
    ebp = memory<u32>(esp + 0x30);
    memory<float>(ecx + 0x3C) = float(fpu.pop());
at4A2A9C:
    eax = memory<u32>(ebx + 0x48);
    edi = ebp * 4;
    ecx = 0;
    esp -= 8;
    eax += edi;
    if (memory<u32>(esp + 0x40) != ecx) goto at4A2AC8;
    edx = memory<u32>(eax);
    fpu.push(memory<float>(edx + 0x28));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1DA6);  // Random_UniformFloatRange
    goto at4A2AEA;
at4A2AC8:
    eax = memory<u32>(eax);
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3868));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1DBF);  // Random_UniformFloatRange
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(esp + 0x2C);
    fpu[0] = fpu.add(fpu[0], memory<s32>(ecx + edx * 4));
at4A2AEA:
    eax = memory<u32>(esi + 4);
    memory<double>(esp + 0x20) = fpu.pop();
    ebp = memory<u32>(eax + 4);
    if (ebp != eax) goto at4A2AFD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1DDD);  // LIBCRT_unmatched_00bf6713
at4A2AFD:
    if (ebp != memory<u32>(esi + 4)) goto at4A2B07;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1DE7);  // LIBCRT_unmatched_00bf6713
at4A2B07:
    fpu.push(memory<double>(esp + 0x20));
    memory<float>(ebp + 0x40) = float(fpu.pop());
    eax = memory<u32>(esi + 4);
    ebp = memory<u32>(eax + 4);
    if (ebp != eax) goto at4A2B1D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1DFD);  // LIBCRT_unmatched_00bf6713
at4A2B1D:
    if (ebp != memory<u32>(esi + 4)) goto at4A2B27;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1E07);  // LIBCRT_unmatched_00bf6713
at4A2B27:
    ecx = memory<u32>(esp + 0x2C);
    eax = truncated(memory<float>(ebp + 0x40));
    edx = memory<u32>(esp + 0x1C);
    memory<u32>(edx + ecx * 4) = eax;
    eax = memory<u32>(esp + 0x28);
    eax -= 1;
    ecx += 1;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    memory<u32>(esp + 0x28) = eax;
    memory<u32>(esp + 0x2C) = ecx;
    if (!less && !zero) goto at4A2B91;
    eax = memory<u32>(ebx + 0x48);
    ecx = memory<u32>(eax + edi);
    edx = memory<u32>(ecx + 0x34);
    eax += edi;
    edx += 1;
    esp -= 8;
    x0.f[0] = float(s32(edx));
    eax = ecx;
    memory<u32>(esp + 4) = x0.u[0];
    x0.f[0] = float(s32(memory<u32>(eax + 0x30)));
    ecx = 0;
    memory<u32>(esp) = x0.u[0];
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1E5B);  // Random_UniformFloatRange
    eax = truncated(fpu.pop());  // to a whole number
    memory<u32>(esp + 0x38) += 1;
    memory<u32>(esp + 0x28) = eax;
    memory<u32>(esp + 0x2C) = 0;
at4A2B91:
    ecx = memory<u32>(ebx + 0x48);
    eax = memory<u32>(edi + ecx);
    memory<u32>(esp + 0x14) += 1;
    edi += ecx;
    if (memory<u8>(eax + 0x38) == 0) goto at4A2BB0;
    edx = 0;
    setLow(edx, (memory<u8>(eax + 0x39) != u8(edx)) ? 1 : 0);
    eax = edx;
    goto at4A2BB5;
at4A2BB0:
    eax = 2;
at4A2BB5:
    x0.f[0] = float(s32(memory<u32>(esp + eax * 4 + 0x88)));
    ecx = memory<u32>(edi);
    x0.f[0] -= memory<float>(ecx + 0x14);
    eax = esp + eax * 4 + 0x88;
    edx = truncated(x0.f[0]);
    memory<u32>(eax) = edx;
    goto at4A1B00;
at4A2BD7:
    if (memory<u8>(esp + 0x1B) == 0) goto at4A2F6E;
    eax = memory<u32>(esp + 0x78);
    eax = eax + eax * 2 + 0x2D;
    edi = ebx + eax * 4;
    push(c, game::exe::fn::other::Unknown_Blob40_GreaterByFloat8_0047b9f0);
    ecx = edi;
    memory<u32>(esp + 0x18) = 0;
    enter(c, esp, game::exe::fn::other::STL_List_Sort_0049f6a0, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1EE1);  // STL_List_Sort_0049f6a0
    ecx = memory<u32>(edi + 4);
    esi = memory<u32>(ecx);
at4A2C06:
    { const u32 left = edi, right = edi, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(edi + 4);
    if (zero) goto at4A2C12;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1EF2);  // LIBCRT_unmatched_00bf6713
at4A2C12:
    if (esi == ebp) goto at4A2F6E;
    if (esi != memory<u32>(edi + 4)) goto at4A2C24;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1F04);  // LIBCRT_unmatched_00bf6713
at4A2C24:
    if (memory<u32>(esi + 0x34) != 0) goto at4A2F5D;
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    edx = esp + 0x1B4;
    push(c, edx);
    ecx = esp + 0x274;
    memory<u32>(esp + 0x1B8) = x1.u[0];
    memory<u32>(esp + 0x1BC) = x0.u[0];
    memory<u32>(esp + 0x1C0) = x0.u[0];
    memory<u32>(esp + 0x1C4) = x0.u[0];
    memory<u32>(esp + 0x1C8) = x0.u[0];
    memory<u32>(esp + 0x1CC) = x1.u[0];
    memory<u32>(esp + 0x1D0) = x0.u[0];
    memory<u32>(esp + 0x1D4) = x0.u[0];
    memory<u32>(esp + 0x1D8) = x0.u[0];
    memory<u32>(esp + 0x1DC) = x0.u[0];
    memory<u32>(esp + 0x1E0) = x1.u[0];
    memory<u32>(esp + 0x1E4) = x0.u[0];
    memory<u32>(esp + 0x1E8) = x0.u[0];
    memory<u32>(esp + 0x1EC) = x0.u[0];
    memory<u32>(esp + 0x1F0) = x0.u[0];
    memory<u32>(esp + 0x1F4) = x1.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1FBD);  // Matrix_Copy4x4X87
    fpu.push(memory<float>(esp + 0x60));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 0;
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x1FD4);  // Random_UniformFloatRange
    memory<float>(esp + 0x20) = float(fpu.pop());
    ecx = memory<u32>(esp + 0x48);
    fpu.push(memory<float>(ecx + 0x1C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    eax = esp + 0x290;
    fpu.push(memory<s32>(esp + 0x14));
    push(c, eax);
    edx = esp + 0x2A4;
    push(c, edx);
    push(c, ecx);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x6C));
    fpu.push(memory<float>(esp + 0x2C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x1C));
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at4A2D3A;
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    goto at4A2D46;
at4A2D3A:
    fpu[2] = fpu[0]; fpu.drop();
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
at4A2D46:
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::camera::BSP_CameraPath_SampleWorldLinear, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x202E);  // CameraPath_SampleWorldLinear
    ecx = esp + 0x270;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x203A);  // Matrix_OrthonormalizeFromRowYThenZ
    fpu.push(memory<float>(esp + 0x60));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 0;
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x2051);  // Random_UniformFloatRange
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    eax = memory<u32>(esp + 0x30);
    { const double copy = fpu[0]; fpu.push(copy); }
    ecx = memory<u32>(ebx + 0x48);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x270));
    eax += eax;
    eax += eax;
    memory<float>(esp + 0x190) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x274));
    memory<float>(esp + 0x194) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x278));
    memory<float>(esp + 0x198) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x190));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x2A0));
    memory<float>(esp + 0x2A0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2A4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x194));
    memory<float>(esp + 0x2A4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2A8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x198));
    memory<float>(esp + 0x2A8) = float(fpu.pop());
    eax = memory<u32>(eax + ecx);
    if (memory<u8>(eax + 0x38) != 0) goto at4A2E6E;
    fpu.push(memory<float>(esp + 0x54));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A308));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1A8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x58));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x1AC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x5C));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x1B0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1A8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x2A0));
    memory<float>(esp + 0x2A0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2A4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1AC));
    memory<float>(esp + 0x2A4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2A8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1B0));
    memory<float>(esp + 0x2A8) = float(fpu.pop());
    goto at4A2E74;
at4A2E6E:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A308));
at4A2E74:
    { const u32 left = esi, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    fpu.push(memory<float>(esp + 0x54));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x1F4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x58));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x1F8) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x5C));
    memory<float>(esp + 0x1FC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1F4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x2A0));
    memory<float>(esp + 0x2B8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2A4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1F8));
    memory<float>(esp + 0x2BC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2A8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1FC));
    memory<float>(esp + 0x2C0) = float(fpu.pop());
    if (!zero) goto at4A2EE2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x21C2);  // LIBCRT_unmatched_00bf6713
at4A2EE2:
    ecx = memory<u32>(esi + 0x18);
    edx = esp + 0x2B8;
    push(c, edx);
    enter(c, esp, game::exe::fn::other::BSP_PathPoints_AddPointLocal, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x21D2);  // PathPoints_AddPointLocal
    if (esi != memory<u32>(edi + 4)) goto at4A2EFC;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x21DC);  // LIBCRT_unmatched_00bf6713
at4A2EFC:
    ecx = memory<u32>(esi + 0x18);
    eax = esp + 0x2A0;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_PathPoints_AddPointLocal, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x21EC);  // PathPoints_AddPointLocal
    if (esi != memory<u32>(edi + 4)) goto at4A2F16;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x21F6);  // LIBCRT_unmatched_00bf6713
at4A2F16:
    { const u32 bits = memory<u32>(esp + 0x290); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x294); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x298); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x30) = x0.u[0];
    if (esi != memory<u32>(edi + 4)) goto at4A2F4A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x222A);  // LIBCRT_unmatched_00bf6713
at4A2F4A:
    ecx = memory<u32>(esi + 0x18);
    if (memory<u8>(ecx + 0x18) != 0) goto at4A2F58;
    enter(c, esp, game::exe::fn::camera::BSP_CameraPath_DeriveKnots, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x2238);  // CameraPath_DeriveKnots
at4A2F58:
    memory<u32>(esp + 0x14) += 1;
at4A2F5D:
    if (esi != memory<u32>(edi + 4)) goto at4A2F67;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x2247);  // LIBCRT_unmatched_00bf6713
at4A2F67:
    esi = memory<u32>(esi);
    goto at4A2C06;
at4A2F6E:
    ecx = memory<u32>(esp + 0x1C);
    push(c, ecx);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x2258);  // _free_00bf6989
    edx = memory<u32>(esp + 0x44);
    push(c, edx);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers + 0x2262);  // _free_00bf6989
    ebp = memory<u32>(esp + 0x38);
    esp += 8;
at4A2F89:
    edx = 1;
    ebp += edx;
    { const u32 left = ebp, right = memory<u32>(ebx + 0x4C), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x30) = ebp;
    if (less) goto at4A1040;
at4A2F9D:
    ecx = memory<u32>(esp + 0x4DC);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers), "auto_ships", "LandingTroop_DisembarkSoldiers", enter_4A0D20},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004A0D20 = &::game::xships4a0d20c::enter_4A0D20; extern "C" void k3_004A0D20(x32::Cpu& c) { k3a_004A0D20(c); }   // K3 direct target (batch 6: adapter of this module)
