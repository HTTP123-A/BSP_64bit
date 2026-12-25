// xoceanb95750_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanb95750_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xoceanb95750_lc5 {
namespace {
// B95750
// to be polished: plain form, because: plain form asked for
void enter_B95750(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word9C8 = memory<u32>(entry - 0x9C8), &word9CC = memory<u32>(entry - 0x9CC), &word9D0 = memory<u32>(entry - 0x9D0);
    u32 &word9D4 = memory<u32>(entry - 0x9D4), &word9D8 = memory<u32>(entry - 0x9D8), &word9DC = memory<u32>(entry - 0x9DC), &word9E0 = memory<u32>(entry - 0x9E0);
    u32 &word9E4 = memory<u32>(entry - 0x9E4), &word9E8 = memory<u32>(entry - 0x9E8), &word9EC = memory<u32>(entry - 0x9EC), &word9F0 = memory<u32>(entry - 0x9F0);
    u32 &word9F4 = memory<u32>(entry - 0x9F4);
    word9E4 = ebp;
    word9E8 = esi;
    esi = ecx;
    fpu.push(memory<float>(esi + 0x74));
    word9EC = edi;
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    word9F0 = 0x1105u;
    ecx = entry - 0x9C8;
    word9C8 = 0;
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF9058));
    part<u8>(word4, 0) = u8(1);
    part<u8>(word4, 1) = u8(0);
    part<float>(word9DC, 0) = float(fpu.pop());
    fpu.push(part<float>(word9DC, 0));
    memory<float>(esi + 0x78) = float(fpu[0]);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x8C));
    memory<float>(esi + 0x7C) = float(fpu.pop());
    enter(c, entry - 0x9F0, game::exe::fn::other::BSP_RandomState_Seed, game::exe::fn::ocean::buildSpectrum + 0x50);  // RandomState_Seed
    word9D8 = u32(-32);
    edi = 0;
    ebx = ebx;
atB957B0:
    fpu.push(part<s32>(word9D8, 0));
    ebp = u32(-32);
    word9DC = ebp;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D638E8));
    part<float>(word9D4, 0) = float(fpu.pop());
atB957C7:
    fpu.push(1.0);
    part<float>(word9F0, 0) = float(fpu.pop());
    ecx = entry - 0x9C8;
    fpu.push(0.0);
    part<float>(word9F4, 0) = float(fpu.pop());
    enter(c, entry - 0x9F4, game::exe::fn::other::BSP_RandomState_NormalFloat_00bf0df0, game::exe::fn::ocean::buildSpectrum + 0x8E);  // RandomState_NormalFloat_00bf0df0
    part<float>(word9E0, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word9F0, 0) = float(fpu.pop());
    ecx = entry - 0x9C8;
    fpu.push(0.0);
    part<float>(word9F4, 0) = float(fpu.pop());
    enter(c, entry - 0x9F4, game::exe::fn::other::BSP_RandomState_NormalFloat_00bf0df0, game::exe::fn::ocean::buildSpectrum + 0xA9);  // RandomState_NormalFloat_00bf0df0
    part<float>(word9D0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9D4, 0));
    part<float>(word9F0, 0) = float(fpu.pop());
    ecx = esi;
    fpu.push(part<s32>(word9DC, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D638E8));
    part<float>(word9DC, 0) = float(fpu.pop());
    fpu.push(part<float>(word9DC, 0));
    part<float>(word9F4, 0) = float(fpu.pop());
    enter(c, entry - 0x9F4, game::exe::fn::ocean::BSP_OceanSpectrum_PhillipsTerm, game::exe::fn::ocean::buildSpectrum + 0xD4);  // OceanSpectrum_PhillipsTerm
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word9DC, 0) = float(fpu.pop());
    fpu.push(part<float>(word9DC, 0));
    ecx = memory<u32>(esi + 0x10);
    { const u32 result = u32(ecx); zero = result == 0; }
    part<float>(word9DC, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::data::data_109048C));
    fpu[0] = fpu.mul(fpu[0], part<float>(word9DC, 0));
    part<float>(word9DC, 0) = float(fpu.pop());
    fpu.push(part<float>(word9D0, 0));
    fpu.push(part<float>(word9DC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word9D0, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word9E0, 0));
    part<float>(word9CC, 0) = float(fpu.pop());
    if (zero) goto atB95870;
    eax = memory<u32>(esi + 0x14);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto atB95875;
atB95870:
    enter(c, entry - 0x9EC, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::buildSpectrum + 0x125);  // LIBCRT_unmatched_00bf6713
atB95875:
    eax = memory<u32>(esi + 0x10);
    { const u32 bits = word9D0; x0 = {}; x0.u[0] = bits; }
    eax = eax + edi * 8;
    ebp += 1;
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = word9CC; x0 = {}; x0.u[0] = bits; }
    edi += 1;
    { const u32 left = ebp, right = 0x20u, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(eax + 4) = x0.u[0];
    word9DC = ebp;
    if (less || zero) goto atB957C7;
    word9D8 += 1;
    if (s32(edi) <= 4160) goto atB957B0;
    word9DC = u32(-32);
    edi = 0;
    edi = edi;
atB958C0:
    fpu.push(part<s32>(word9DC, 0));
    ebp = u32(-32);
    word9D8 = ebp;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D638E8));
    part<float>(word9E0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9E0, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word9D4, 0) = float(fpu.pop());
atB958E1:
    fpu.push(part<s32>(word9D8, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D638E8));
    part<float>(word9E0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9E0, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word9E0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9E0, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word9D4, 0));
    part<float>(word9E0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9E0, 0));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word9E0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9E0, 0));
    part<float>(word9D8, 0) = float(fpu.pop());
    fpu.push(part<float>(word9D8, 0));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF7FE8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atB95938;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF7FE8); x0 = {}; x0.u[0] = bits; }
    word9D8 = x0.u[0];
atB95938:
    ecx = memory<u32>(esi + 0x60);
    if (ecx == 0) goto atB9594B;
    eax = memory<u32>(esi + 0x64);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto atB95950;
atB9594B:
    enter(c, entry - 0x9EC, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::buildSpectrum + 0x200);  // LIBCRT_unmatched_00bf6713
atB95950:
    fpu.push(part<float>(word9D8, 0));
    ecx = memory<u32>(esi + 0x60);
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word9E0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9E0, 0));
    memory<float>(ecx + edi * 4) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x60);
    if (ecx == 0) goto atB95979;
    eax = memory<u32>(esi + 0x64);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto atB9597E;
atB95979:
    enter(c, entry - 0x9EC, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::buildSpectrum + 0x22E);  // LIBCRT_unmatched_00bf6713
atB9597E:
    ebp += 1;
    edi += 1;
    { const u32 left = ebp, right = 0x20u, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word9D8 = ebp;
    if (less) goto atB958E1;
    word9DC += 1;
    if (s32(edi) < 4096) goto atB958C0;
    word9DC = u32(-32);
    edi = 0;
atB959B0:
    fpu.push(part<s32>(word9DC, 0));
    ebp = u32(-32);
    word9D8 = ebp;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D638E8));
    part<float>(word9E0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9E0, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word9D4, 0) = float(fpu.pop());
atB959D1:
    fpu.push(part<s32>(word9D8, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D638E8));
    part<float>(word9E0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9E0, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word9E0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9E0, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word9D4, 0));
    part<float>(word9E0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9E0, 0));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word9E0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9E0, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF9058));
    part<float>(word9E0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9E0, 0));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word9E0, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x50);
    fpu.push(part<float>(word9E0, 0));
    { const u32 result = u32(ecx); zero = result == 0; }
    part<float>(word9E0, 0) = float(fpu.pop());
    if (zero) goto atB95A38;
    eax = memory<u32>(esi + 0x54);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto atB95A3D;
atB95A38:
    enter(c, entry - 0x9EC, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::buildSpectrum + 0x2ED);  // LIBCRT_unmatched_00bf6713
atB95A3D:
    edx = memory<u32>(esi + 0x50);
    { const u32 bits = word9E0; x0 = {}; x0.u[0] = bits; }
    memory<u32>(edx + edi * 4) = x0.u[0];
    ecx = memory<u32>(esi + 0x50);
    if (ecx == 0) goto atB95A5E;
    eax = memory<u32>(esi + 0x54);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto atB95A63;
atB95A5E:
    enter(c, entry - 0x9EC, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::buildSpectrum + 0x313);  // LIBCRT_unmatched_00bf6713
atB95A63:
    ebp += 1;
    edi += 1;
    { const u32 left = ebp, right = 0x20u, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word9D8 = ebp;
    if (less) goto atB959D1;
    word9DC += 1;
    if (s32(edi) < 4096) goto atB959B0;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    enter(c, entry - 0x9EC, edx, game::exe::fn::ocean::buildSpectrum + 0x340);
    edi = word9EC;
    esi = word9E8;
    ebp = word9E4;
    c.esp = entry + 4; return;
}

// BCD290
// to be polished: plain form, because: plain form asked for
void enter_BCD290(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C);
    u32 &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C);
    u32 &word90 = memory<u32>(entry - 0x90);
    eax = 0;
    word84 = ebp;
    ebp = arg1;
    { const u32 result = u32(ebp); carry = false; zero = result == 0; }
    word88 = edi;
    edi = ecx;
    word48 = edx;
    word54 = edi;
    word40 = eax;
    word3C = eax;
    word38 = eax;
    word34 = eax;
    word30 = eax;
    word2C = eax;
    word28 = eax;
    word24 = eax;
    if (carry || zero) goto atBCD2E5;
atBCD2D0:
    ecx = memory<u16>(edx + eax * 2);
    memory<u16>(entry + ecx * 2 - 0x40) = u16(memory<u16>(entry + ecx * 2 - 0x40) + 1);
    ecx = entry + ecx * 2 - 0x40;
    eax += 1;
    if (eax < ebp) goto atBCD2D0;
atBCD2E5:
    eax = arg3;
    ecx = memory<u32>(eax);
    word7C = ecx;
    eax = 0xFu;
atBCD2F7:
    if (memory<u16>(entry + eax * 2 - 0x40) != 0) goto atBCD307;
    eax -= 1;
    if (eax >= 1) goto atBCD2F7;
atBCD307:
    { const u32 left = ecx, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    word78 = eax;
    if (carry || zero) goto atBCD315;
    word7C = eax;
    ecx = eax;
atBCD315:
    if (eax != 0) goto atBCD327;
    edi = word88;
    eax |= 0xFFFFFFFFu;
    ebp = word84;
    c.esp = entry + 0x14; return;
atBCD327:
    word8C = ebx;
    ebx = 1;
    ecx = ecx;
atBCD330:
    if (memory<u16>(entry + ebx * 2 - 0x40) != 0) goto atBCD374;
    if (memory<u16>(entry + ebx * 2 - 0x3E) != 0) goto atBCD362;
    if (memory<u16>(entry + ebx * 2 - 0x3C) != 0) goto atBCD367;
    if (memory<u16>(entry + ebx * 2 - 0x3A) != 0) goto atBCD36C;
    if (memory<u16>(entry + ebx * 2 - 0x38) != 0) goto atBCD371;
    ebx += 5;
    if (ebx <= 0xFu) goto atBCD330;
    goto atBCD374;
atBCD362:
    ebx += 1;
    goto atBCD374;
atBCD367:
    ebx += 2;
    goto atBCD374;
atBCD36C:
    ebx += 3;
    goto atBCD374;
atBCD371:
    ebx += 4;
atBCD374:
    if (ecx >= ebx) goto atBCD37C;
    word7C = ebx;
atBCD37C:
    word90 = esi;
    esi = 1;
    eax = esi;
atBCD384:
    ecx = memory<u16>(entry + eax * 2 - 0x40);
    esi += esi;
    esi -= ecx;
    if (s32(esi) < 0) goto atBCD3AD;
    eax += 1;
    if (eax <= 0xFu) goto atBCD384;
    if (s32(esi) <= 0) goto atBCD3BD;
    if (edi == 0) goto atBCD3AD;
    // memreview: zlib 1.2.1 let a set of one code pass whatever its length, and a length over the root bits then asks for a table far behind the block
    // (CVE-2005-2096). As zlib since 1.2.3: only one code of one bit may stand alone
    if (word78 == 1) goto atBCD3BD;
atBCD3AD:
    esi = word90;
    ebx = word8C;
    edi = word88;
    eax |= 0xFFFFFFFFu;
    ebp = word84;
    c.esp = entry + 0x14; return;
atBCD3BD:
    part<u16>(word20, 2) = u16(0);
    eax = 2;
atBCD3D0:
    setWord(ecx, memory<u16>(entry + eax - 0x20));
    setWord(ecx, u16(ecx) + memory<u16>(entry + eax - 0x40));
    eax += 2;
    { const u32 left = eax, right = 0x1Eu, result = u32(left - right); carry = left < right; }
    memory<u16>(entry + eax - 0x20) = u16(u16(ecx));
    if (carry) goto atBCD3D0;
    edi = arg4;
    eax = 0;
    { const u32 result = u32(ebp); carry = false; zero = result == 0; }
    if (carry || zero) goto atBCD41D;
atBCD3F4:
    if (memory<u16>(edx + eax * 2) == 0) goto atBCD416;
    ecx = memory<u16>(edx + eax * 2);
    ecx = memory<u16>(entry + ecx * 2 - 0x20);
    memory<u16>(edi + ecx * 2) = u16(u16(eax));
    esi = memory<u16>(edx + eax * 2);
    memory<u16>(entry + esi * 2 - 0x20) = u16(memory<u16>(entry + esi * 2 - 0x20) + 1);
    esi = entry + esi * 2 - 0x20;
atBCD416:
    eax += 1;
    if (eax < ebp) goto atBCD3F4;
atBCD41D:
    eax = word54;
    { const u32 left = eax, right = 0, result = u32(left - right); eax = result; zero = result == 0; }
    esi = 0xFFFFFFFFu;
    if (zero) goto atBCD46C;
    eax -= 1;
    if (eax == 0) goto atBCD446;
    word5C = game::exe::var::rdata::rdata_D65740;
    word60 = game::exe::var::rdata::rdata_D65780;
    word64 = esi;
    goto atBCD47C;
atBCD446:
    eax = game::exe::var::rdata::rdata_D656C0;
    eax -= 0x202u;
    word5C = eax;
    eax = game::exe::var::rdata::rdata_D65700;
    eax -= 0x202u;
    word60 = eax;
    word64 = 0x100u;
    goto atBCD47C;
atBCD46C:
    word60 = edi;
    word5C = edi;
    word64 = 0x13u;
atBCD47C:
    eax = arg2;
    ecx = memory<u32>(eax);
    word74 = ecx;
    ecx = word7C;
    eax = 1;
    eax = eax << (ecx & 31);
    ebp = 0;
    edx = ebx;
    ebx = 0;
    { const u32 left = word54, right = 1, result = u32(left - right); zero = result == 0; }
    ecx = eax - 1;
    word6C = ebp;
    word50 = esi;
    word58 = eax;
    word68 = eax;
    word4C = ecx;
    if (!zero) goto atBCD4CF;
    if (eax < 0x506u) goto atBCD4CF;
    esi = word90;
    ebx = word8C;
    edi = word88;
    eax = ebp + 1;
    ebp = word84;
    c.esp = entry + 0x14; return;
atBCD4CF:
    word70 = edi;
atBCD4D3:
    esi = word70;
    edi = word64;
    setLow(eax, u8(edx));
    setLow(eax, u8(eax) - u8(ebx));
    part<u8>(word80, 1) = u8(u8(eax));
    eax = memory<u16>(esi);
    ecx = u16(eax);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less) goto atBCD4F9;
    part<u8>(word80, 0) = u8(0);
    part<u16>(word80, 2) = u16(u16(eax));
    goto atBCD526;
atBCD4F9:
    if (less || zero) goto atBCD51A;
    esi = memory<u16>(esi);
    ecx = word60;
    esi += esi;
    setLow(eax, memory<u8>(esi + ecx));
    ecx = word5C;
    part<u8>(word80, 0) = u8(u8(eax));
    setWord(eax, memory<u16>(esi + ecx));
    part<u16>(word80, 2) = u16(u16(eax));
    goto atBCD526;
atBCD51A:
    part<u8>(word80, 0) = u8(0x60u);
    part<u16>(word80, 2) = u16(0);
atBCD526:
    esi = word58;
    ecx = edx;
    ecx -= ebx;
    eax = 1;
    eax = eax << (ecx & 31);
    ecx = ebx;
    ebp = ebp >> (ecx & 31);
    ecx = word74;
    edi = eax * 4;
    ebp += esi;
    ecx = ecx + ebp * 4;
    ebp = word80;
    ecx = ecx;
atBCD550:
    esi -= eax;
    ecx -= edi;
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(ecx) = ebp;
    if (!zero) goto atBCD550;
    ecx = edx - 1;
    eax = 1;
    eax = eax << (ecx & 31);
    ecx = word6C;
    if ((ecx & eax) == 0) goto atBCD576;
atBCD570:
    eax = eax >> 1;
    if ((ecx & eax) != 0) goto atBCD570;
atBCD576:
    if (eax == 0) goto atBCD583;
    ebp = eax - 1;
    ebp &= ecx;
    ebp += eax;
    goto atBCD585;
atBCD583:
    ebp = 0;
atBCD585:
    memory<u16>(entry + edx * 2 - 0x40) = u16(memory<u16>(entry + edx * 2 - 0x40) + 0xFFFFu);
    eax = memory<u16>(entry + edx * 2 - 0x40);
    word70 += 2;
    { const u16 result = u16(u16(eax)); zero = result == 0; }
    word6C = ebp;
    if (!zero) goto atBCD5B8;
    if (edx == word78) goto atBCD67D;
    edx = word70;
    eax = memory<u16>(edx);
    ecx = word48;
    edx = memory<u16>(ecx + eax * 2);
atBCD5B8:
    if (edx <= word7C) goto atBCD4D3;
    edi = word4C;
    edi &= ebp;
    { const u32 left = edi, right = word50, result = u32(left - right); zero = result == 0; }
    word44 = edi;
    if (zero) goto atBCD4D3;
    eax = word74;
    ecx = word58;
    eax = eax + ecx * 4;
    if (ebx == 0) ebx = word7C;
    ecx = edx;
    ecx -= ebx;
    word74 = eax;
    eax = 1;
    esi = ebx + ecx;
    eax = eax << (ecx & 31);
    if (esi >= word78) goto atBCD626;
    edi = entry + esi * 2 - 0x40;
atBCD604:
    ebp = memory<u16>(edi);
    eax -= ebp;
    if (s32(eax) <= 0) goto atBCD61E;
    esi += 1;
    ecx += 1;
    edi += 2;
    eax += eax;
    if (esi < word78) goto atBCD604;
atBCD61E:
    ebp = word6C;
    edi = word44;
atBCD626:
    eax = 1;
    eax = eax << (ecx & 31);
    word68 += eax;
    word58 = eax;
    eax = 1;
    if (word54 == 2u && (memory<u32>(arg2) - (arg2 + 0x4C4u)) / 4 + word68 > 1440u) goto atBCD708;   // memreview: the table of the distances stands behind the other one in a block of 1440 places, 4C4h behind the word that says where (BC9890); the exe asked for the first one only
    if (word54 != eax) goto atBCD64E;
    if (word68 >= 0x506u) goto atBCD708;
atBCD64E:
    esi = arg2;
    eax = memory<u32>(esi);
    memory<u8>(eax + edi * 4) = u8(u8(ecx));
    ecx = memory<u32>(esi);
    setLow(eax, part<u8>(word7C, 0));
    memory<u8>(ecx + edi * 4 + 1) = u8(u8(eax));
    eax = memory<u32>(esi);
    ecx = word74;
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    word50 = edi;
    memory<u16>(eax + edi * 4 + 2) = u16(u16(ecx));
    goto atBCD4D3;
atBCD67D:
    edi = arg2;
    setLow(eax, u8(edx));
    setLow(eax, u8(eax) - u8(ebx));
    { const u32 result = u32(ebp); zero = result == 0; }
    part<u8>(word80, 0) = u8(0x40u);
    part<u8>(word80, 1) = u8(u8(eax));
    part<u16>(word80, 2) = u16(0);
    if (zero) goto atBCD6EC;
    esi = word74;
atBCD6A0:
    if (ebx == 0) goto atBCD6BC;
    ecx = word4C;
    ecx &= ebp;
    if (ecx == word50) goto atBCD6BC;
    edx = word7C;
    esi = memory<u32>(edi);
    ebx = 0;
    part<u8>(word80, 1) = u8(u8(edx));
atBCD6BC:
    ecx = ebx;
    eax = ebp;
    eax = eax >> (ecx & 31);
    ecx = word80;
    memory<u32>(esi + eax * 4) = ecx;
    ecx = edx - 1;
    eax = 1;
    eax = eax << (ecx & 31);
    if ((ebp & eax) == 0) goto atBCD6DD;
atBCD6D7:
    eax = eax >> 1;
    if ((ebp & eax) != 0) goto atBCD6D7;
atBCD6DD:
    if (eax == 0) goto atBCD6EC;
    ecx = eax - 1;
    ecx &= ebp;
    { const u32 left = ecx, right = eax, result = u32(left + right); ecx = result; zero = result == 0; }
    ebp = ecx;
    if (!zero) goto atBCD6A0;
atBCD6EC:
    edx = word68;
    ecx = word7C;
    eax = edx * 4;
    memory<u32>(edi) += eax;
    edx = arg3;
    memory<u32>(edx) = ecx;
    eax = 0;
atBCD708:
    esi = word90;
    ebx = word8C;
    edi = word88;
    ebp = word84;
    c.esp = entry + 0x14; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ocean::buildSpectrum), "lanec_ocean", "OceanSpectrum_BuildInitial", enter_B95750},
    {s32(game::exe::fn::scene::fn_BCD290), "lanec_ocean", "sub_BCD290", enter_BCD290},
};
const bool installed = install(rows);
}  // namespace
}
