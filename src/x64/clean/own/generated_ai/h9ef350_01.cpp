// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h9ef350_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9ef350 {
namespace {
// 9EF350
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_9EF350(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    word34 = ebp;
    word38 = edi;
    edi = ecx;
    ebp = 0;
    if (memory<u32>(edi + 0x604) == ebp) goto at9EF907;
    word3C = esi;
    esi = 0;
at9EF368:
    if (s32(memory<u32>(edi + 0x3F0)) < s32(ebp)) goto at9EF3A7;
    ecx = memory<u32>(edi + 0x3FC);
    enter(c, entry - 0x3C, game::exe::fn::unitInstance::weaponDirectorDirect, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideWindow + 0x2B);  // UnitInstance_WeaponDirectorDirect
    if (memory<u8>(eax + 0x241) == 0) goto at9EF3A7;
    enter(c, entry - 0x3C, game::exe::fn::settings::get, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideWindow + 0x39);  // GameSettings_GetSingleton
    if (memory<u8>(eax + 4) == 0) goto at9EF3A7;
    if (esi == 3) goto at9EF3A3;
    eax = memory<u32>(edi + 0x3F0);
    if (eax == 3) goto at9EF3A3;
    if (esi != eax) goto at9EF3A7;
at9EF3A3:
    setLow(eax, 1);
    goto at9EF3A9;
at9EF3A7:
    setLow(eax, 0);
at9EF3A9:
    memory<u8>(entry + esi - 0x30) = u8(u8(eax));
    esi += 1;
    if (s32(esi) < 3) goto at9EF368;
    word40 = ebx;
    ebx |= 0xFFFFFFFFu;
    { const u32 left = memory<u32>(edi + 0x604), right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word1C = ebp;
    word28 = ebp;
    wordC = ebx;
    if (less || zero) goto at9EF905;
    esi = edi + 0x608;
    goto at9EF3E0;
at9EF3E0:
    eax = memory<u32>(esi);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0x75) = u8(0);
    ecx = memory<u32>(esi);
    memory<u8>(ecx + 0x74) = u8(0);
    edx = memory<u32>(esi);
    if (memory<u32>(edx + 0x88) == 0) goto at9EF508;
    ecx = edx;
    eax = memory<u32>(ecx + 0x14);
    if (eax == 0) goto at9EF508;
    edx = 0;
    setLow(edx, (memory<u8>(eax + 0x5E) == u8(edx)) ? 1 : 0);
    if (u8(edx) == 0) goto at9EF508;
    edx = memory<u32>(eax + 0x54);
    if (memory<u8>(entry + edx - 0x30) == 0) goto at9EF508;
    if (memory<u32>(edi + 0x35C) == 2) goto at9EF43F;
    eax = edi + 0x1AC;
    goto at9EF462;
at9EF43F:
    x1 = x0;
    x1.f[0] -= memory<float>(edi + 0x1AC);
    x0.f[0] -= memory<float>(edi + 0x1B0);
    word8 = x1.u[0];
    word4 = x0.u[0];
    eax = entry - 8;
at9EF462:
    word44 = eax;
    eax = edi + 0x184;
    word48 = eax;
    enter(c, entry - 0x48, game::exe::fn::ships::BSP_ShipAi_NeighbourPassBearing, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideWindow + 0x11F);  // ShipAi_NeighbourPassBearing
    eax = memory<u32>(esi);
    if (memory<u8>(eax + 0x75) == 0) goto at9EF508;
    if (memory<u8>(eax + 0x69) != 0) goto at9EF508;
    ecx = eax;
    memory<u8>(ecx + 0x74) = u8(1);
    edx = memory<u32>(esi);
    ecx = 1;
    if (memory<u32>(edx + 0x88) != ecx) goto at9EF4D4;
    if (word28 == 0) goto at9EF4B2;
    fpu.push(part<float>(word14, 0));
    eax = edx;
    fpu.push(memory<float>(eax + 0x6C));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EF4CE;
at9EF4B2:
    eax = edx;
    { const u32 bits = memory<u32>(eax + 0x6C); x0 = {}; x0.u[0] = bits; }
    word14 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0x70); x0 = {}; x0.u[0] = bits; }
    wordC = ebp;
    word20 = x0.u[0];
at9EF4CE:
    word28 += ecx;
    goto at9EF508;
at9EF4D4:
    if (word1C == 0) goto at9EF4EA;
    fpu.push(part<float>(word18, 0));
    fpu.push(memory<float>(edx + 0x6C));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EF504;
at9EF4EA:
    eax = memory<u32>(esi);
    { const u32 bits = memory<u32>(eax + 0x6C); x0 = {}; x0.u[0] = bits; }
    word18 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0x70); x0 = {}; x0.u[0] = bits; }
    ebx = ebp;
    word10 = x0.u[0];
at9EF504:
    word1C += ecx;
at9EF508:
    ebp += 1;
    esi += 4;
    if (s32(ebp) < s32(memory<u32>(edi + 0x604))) goto at9EF3E0;
    if (s32(word1C) > 0) goto at9EF52C;
    if (s32(word28) <= 0) goto at9EF905;
at9EF52C:
    if (s32(ebx) < 0) goto at9EF53B;
    eax = memory<u32>(edi + ebx * 4 + 0x608);
    memory<u8>(eax + 0x74) = u8(0);
at9EF53B:
    eax = wordC;
    if (s32(eax) < 0) goto at9EF54E;
    ecx = memory<u32>(edi + eax * 4 + 0x608);
    memory<u8>(ecx + 0x74) = u8(0);
at9EF54E:
    ecx = memory<u32>(edi + 0x3FC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x50);
    enter(c, entry - 0x40, eax, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideWindow + 0x20B);
    part<float>(word30, 0) = float(fpu.pop());
    if (memory<u32>(edi + 0x35C) != 2) goto at9EF585;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideWindow + 0x231);  // Math_AddWrappedAngle
    part<float>(word30, 0) = float(fpu.pop());
at9EF585:
    ebx = word1C;
    fpu.push(part<float>(word30, 0));
    if (ebx != 0) goto at9EF5B0;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF0AA8));
    part<float>(word44, 0) = float(fpu.pop());
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideWindow + 0x256);  // Math_SubtractWrappedAngle
    esi = word28;
    part<float>(word10, 0) = float(fpu.pop());
    goto at9EF5D5;
at9EF5B0:
    esi = word28;
    if (esi != 0) goto at9EF5D3;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF0AA8));
    part<float>(word44, 0) = float(fpu.pop());
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideWindow + 0x27D);  // Math_AddWrappedAngle
    part<float>(word20, 0) = float(fpu.pop());
    goto at9EF5D5;
at9EF5D3:
     fpu.drop();
at9EF5D5:
    fpu.push(part<float>(word30, 0));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideWindow + 0x29C);  // Math_SubtractWrappedAngle
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideWindow + 0x2B7);  // Math_SubtractWrappedAngle
    { const u32 result = u32(ebx); zero = result == 0; }
    part<float>(word20, 0) = float(fpu.pop());
    if (zero) goto at9EF618;
    { const u32 result = u32(esi); zero = result == 0; }
    eax = 2;
    if (!zero) goto at9EF61D;
at9EF618:
    eax = 1;
at9EF61D:
    ecx = esi;
    ecx -= eax;
    ecx += ebx;
    { const u32 result = u32(ecx); zero = result == 0; less = s32(result) < 0; }
    word8 = ecx;
    if (less || zero) goto at9EF7D3;
at9EF630:
    fpu.push(part<float>(word24, 0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D21A90); x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(word20, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EF7D3;
    ebx |= 0xFFFFFFFFu;
    ecx = 0;
    ebp |= ebx;
    { const u32 left = memory<u32>(edi + 0x604), right = ecx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    wordC = x0.u[0];
    word10 = x0.u[0];
    if (less || zero) goto at9EF6F0;
    esi = edi + 0x608;
at9EF670:
    eax = memory<u32>(esi);
    if (memory<u8>(eax + 0x74) == 0) goto at9EF6E2;
    if (memory<u8>(eax + 0x75) == 0) goto at9EF6E2;
    edx = memory<u32>(eax + 0x88);
    if (edx != 1) goto at9EF6B4;
    if (memory<u8>(eax + 0x69) != 0) goto at9EF6E2;
    fpu.push(memory<float>(eax + 0x6C));
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    fpu.push(part<float>(wordC, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EF6E2;
    { const u32 bits = word2C; x0 = {}; x0.u[0] = bits; }
    ebx = ecx;
    wordC = x0.u[0];
    goto at9EF6E2;
at9EF6B4:
    if (edx != 2) goto at9EF6E2;
    if (memory<u8>(eax + 0x69) != 0) goto at9EF6E2;
    fpu.push(memory<float>(eax + 0x6C));
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EF6E2;
    { const u32 bits = word2C; x0 = {}; x0.u[0] = bits; }
    ebp = ecx;
    word10 = x0.u[0];
at9EF6E2:
    ecx += 1;
    esi += 4;
    if (s32(ecx) < s32(memory<u32>(edi + 0x604))) goto at9EF670;
at9EF6F0:
    fpu.push(part<float>(word10, 0));
    fpu.push(part<float>(wordC, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EF764;
    if (s32(ebp) < 0) goto at9EF7C0;
    ecx = memory<u32>(edi + ebp * 4 + 0x608);
    fpu.push(part<float>(word30, 0));
    memory<u8>(ecx + 0x74) = u8(0);
    edx = memory<u32>(edi + ebp * 4 + 0x608);
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x70));
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideWindow + 0x3DE);  // Math_SubtractWrappedAngle
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu.push(part<float>(word2C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EF7C0;
    { const u32 bits = word2C; x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(edi + ebp * 4 + 0x608);
    word24 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0x6C); x0 = {}; x0.u[0] = bits; }
    word18 = x0.u[0];
    goto at9EF7C0;
at9EF764:
    if (s32(ebx) < 0) goto at9EF7C0;
    ecx = memory<u32>(edi + ebx * 4 + 0x608);
    fpu.push(part<float>(word30, 0));
    memory<u8>(ecx + 0x74) = u8(0);
    edx = memory<u32>(edi + ebx * 4 + 0x608);
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x70));
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideWindow + 0x440);  // Math_SubtractWrappedAngle
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    fpu.push(part<float>(word20, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EF7C0;
    { const u32 bits = word2C; x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(edi + ebx * 4 + 0x608);
    word20 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0x6C); x0 = {}; x0.u[0] = bits; }
    word14 = x0.u[0];
at9EF7C0:
    eax = word8;
    eax -= 1;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    word8 = eax;
    if (!less && !zero) goto at9EF630;
at9EF7D3:
    fpu.push(part<float>(word20, 0));
    fpu.push(part<float>(word24, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at9EF823;
    fpu.push(part<float>(word14, 0));
    fpu.push(part<float>(word18, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); }
    if (carry) goto at9EF7FB;
    fpu[2] = fpu[0]; fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A358));
    part<float>(word24, 0) = float(fpu.pop());
    goto at9EF80B;
at9EF7FB:
    fpu[3] = fpu[0]; fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A358));
    part<float>(word20, 0) = float(fpu.pop());
    std::swap(fpu[0], fpu[1]);
at9EF80B:
    if (word1C != 0) goto at9EF831;
     fpu.drop();
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    goto at9EF876;
at9EF823:
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    fpu.push(part<float>(word14, 0));
    fpu.push(part<float>(word18, 0));
    goto at9EF80B;
at9EF831:
    if (word28 != 0) goto at9EF849;
    fpu[1] = fpu[0]; fpu.drop();
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    goto at9EF876;
at9EF849:
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EF859;
    { const u32 bits = word18; x0 = {}; x0.u[0] = bits; }
    goto at9EF85F;
at9EF859:
    { const u32 bits = word14; x0 = {}; x0.u[0] = bits; }
at9EF85F:
    word8 = x0.u[0];
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
at9EF876:
    memory<float>(edi + 0x33C) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x324));
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideWindow + 0x545);  // Math_SubtractWrappedAngle
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    fpu.push(part<float>(word24, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9EF8AF;
    { const u32 bits = word24; x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    goto at9EF8C9;
at9EF8AF:
    fpu.push(part<float>(word20, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9EF8C3;
    { const u32 bits = word20; x0 = {}; x0.u[0] = bits; }
    goto at9EF8C9;
at9EF8C3:
    { const u32 bits = word2C; x0 = {}; x0.u[0] = bits; }
at9EF8C9:
    wordC = x0.u[0];
    fpu.push(part<float>(wordC, 0));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    part<float>(word48, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideWindow + 0x596);  // Math_AddWrappedAngle
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3854); x0 = {}; x0.u[0] = bits; }
    memory<float>(edi + 0x324) = float(fpu.pop());
    if (!(x0.f[0] > memory<float>(edi + 0x354))) goto at9EF905;
    memory<u32>(edi + 0x354) = x0.u[0];
at9EF905:
    ebx = word40;
    esi = word3C;
at9EF907:
    edi = word38;
    ebp = word34;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_NeighbourPassSideWindow), "auto_ai", "ShipAi_NeighbourPassSideWindow", enter_9EF350},
};
extern "C" const x32::Fn k3a_009EF350 = enter_9EF350; extern "C" void k3_009EF350(x32::Cpu& c) { k3a_009EF350(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
