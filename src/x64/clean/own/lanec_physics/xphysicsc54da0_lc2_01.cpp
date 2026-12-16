// xphysicsc54da0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc54da0_lc2_calls.h"
#include "../auto/plain_support.h"

namespace game::xphysicsc54da0_lc2 {
namespace {
// C54DA0
// to be polished: plain form, because: instruction rdtsc
void enter_C54DA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word1048 = memory<u32>(entry - 0x1048), &word104C = memory<u32>(entry - 0x104C), &word1050 = memory<u32>(entry - 0x1050), &word1054 = memory<u32>(entry - 0x1054);
    u32 &word1058 = memory<u32>(entry - 0x1058), &word105C = memory<u32>(entry - 0x105C);
    word4 = ebp;
    ebp = (entry - 4);
    eax = 0x1040u;
    word1048 = ebx;
    word104C = esi;
    word1050 = edi;
    edi = ecx;
    word28 = edi;
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    eax = memory<u32>(edi + 0xF4);
    ecx = memory<u32>(edi + 0x190);
    ebx = ecx + eax;
    x0.f[0] = float(s32(ebx));
    word14 = x0.u[0];
    x0 = {};
    word40 = edx;
    eax = ebx * 8;
    word10 = ebx;
    word34 = x0.u[0];
    word30 = x0.u[0];
    word2C = x0.u[0];
    word40 = x0.u[0];
    word3C = x0.u[0];
    word38 = x0.u[0];
    enter(c, entry - 0x1050, game::exe::fn::other::fn_C0F700, game::exe::fn::other::BSP_DynSap_RebuildRadixPairs_00C54DA0 + 0x62);
    fpu.push(part<float>(word14, 0));
    eax = memory<u32>(edi + 0xAC);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    edx = edi + 0xB0;
    ecx = 0;
    { const u32 left = eax, right = edx, result = u32(left - right); zero = result == 0; }
    esi = (entry - 0x1050);
    if (zero) goto atC54ED5;
    ebx = esi + 4;
atC54E26:
    memory<u32>(eax + 0x34) = 0;
    memory<u32>(ebx) = eax;
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x10));
    ecx += 1;
    ebx += 8;
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 8));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0xC));
    eax = memory<u32>(eax + 0x40);
    { const u32 left = eax, right = edx, result = u32(left - right); zero = result == 0; }
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.div(fpu[0], fpu[3]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.div(fpu[0], fpu[4]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.div(fpu[0], fpu[5]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word34, 0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word30, 0));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word2C, 0));
    part<float>(word2C, 0) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    { const double copy = fpu[4]; fpu.push(copy); }
    fpu[3] = fpu.div(fpu[3], fpu[0]); fpu.drop();
    fpu.push(part<float>(word40, 0));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word40, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[0] = fpu.div(fpu[0], fpu[3]);
    fpu[0] = fpu.add(fpu[0], part<float>(word3C, 0));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[0] = fpu.div(fpu[0], fpu[2]);
    fpu[0] = fpu.add(fpu[0], part<float>(word38, 0));
    part<float>(word38, 0) = float(fpu.pop());
    if (!zero) goto atC54E26;
    ebx = word10;
atC54ED5:
    eax = memory<u32>(edi + 0x148);
    edi += 0x14Cu;
    if (eax == edi) goto atC54F99;
    edx = esi + ecx * 8 + 4;
atC54EED:
    memory<u32>(eax + 0x34) = 0;
    memory<u32>(edx) = eax;
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x10));
    ecx += 1;
    edx += 8;
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 8));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0xC));
    eax = memory<u32>(eax + 0x40);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.div(fpu[0], fpu[3]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.div(fpu[0], fpu[4]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.div(fpu[0], fpu[5]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word34, 0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word30, 0));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word2C, 0));
    part<float>(word2C, 0) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    { const double copy = fpu[4]; fpu.push(copy); }
    fpu[3] = fpu.div(fpu[3], fpu[0]); fpu.drop();
    fpu.push(part<float>(word40, 0));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word40, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[0] = fpu.div(fpu[0], fpu[3]);
    fpu[0] = fpu.add(fpu[0], part<float>(word3C, 0));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[0] = fpu.div(fpu[0], fpu[2]);
    fpu[0] = fpu.add(fpu[0], part<float>(word38, 0));
    part<float>(word38, 0) = float(fpu.pop());
    if (!zero) goto atC54EED;
atC54F99:
    fpu[1] = fpu[0]; fpu.drop();
    edx = 0;
     fpu.drop();
    word20 = edx;
    fpu.push(part<float>(word34, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(part<float>(word40, 0), fpu[0]);
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(part<float>(word3C, 0), fpu[0]);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(part<float>(word38, 0), fpu[0]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    fpu.push(part<float>(word18, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC54FDD;
    edx = 1;
    word20 = edx;
atC54FDD:
    fpu.push(memory<float>(entry + edx * 4 - 0x1C));
    fpu.push(part<float>(word14, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC54FF2;
    edx = 2;
    word20 = edx;
atC54FF2:
    eax = 0;
    if (s32(ecx) <= 0) goto atC55030;
    goto atC55003;
atC55000:
    edx = word20;
atC55003:
    edi = memory<u32>(esi + eax * 8 + 4);
    fpu.push(memory<float>(edi + edx * 4 + 4));
    eax += 1;
    memory<float>(esi + eax * 8 - 8) = float(fpu.pop());
    edx = memory<u32>(esi + eax * 8 - 8);
    edi = edx;
    edi = edi >> 31;
    edi = ~edi;
    edi += 1;
    edi |= 0x80000000u;
    edi ^= edx;
    { const u32 left = eax, right = ecx, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esi + eax * 8 - 8) = edi;
    if (less) goto atC55000;
atC55030:
    eax = ebx * 8;
    enter(c, entry - 0x1050, game::exe::fn::other::fn_C0F700, game::exe::fn::other::BSP_DynSap_RebuildRadixPairs_00C54DA0 + 0x29C);
    word8 = (entry - 0x1050);
    word1054 = 0x1000u;
    eax = entry - 0x1044;
    word1058 = 0;
    word105C = eax;
    enter(c, entry - 0x105C, game::exe::fn::other::memset, game::exe::fn::other::BSP_DynSap_RebuildRadixPairs_00C54DA0 + 0x2B2);  // _memset
    ecx = 0;
    if (s32(ebx) <= 0) goto atC550CB;
    goto atC55060;
atC55060:
    eax = memory<u32>(esi + ecx * 8);
    edx = eax;
    edx &= 0xFFu;
    edx = edx << 4;
    memory<u32>(entry + edx - 0x1044) += 1;
    edx = entry + edx - 0x1044;
    edx = high(eax);
    edx = edx << 4;
    memory<u32>(entry + edx - 0x1040) += 1;
    edx = entry + edx - 0x1040;
    edx = eax;
    edx = edx >> 16;
    edx &= 0xFFu;
    eax = eax >> 24;
    edx = edx << 4;
    memory<u32>(entry + edx - 0x103C) += 1;
    eax = eax << 4;
    memory<u32>(entry + eax - 0x1038) += 1;
    edx = entry + edx - 0x103C;
    eax = entry + eax - 0x1038;
    ecx += 1;
    if (s32(ecx) < s32(ebx)) goto atC55060;
atC550CB:
    ecx = 0;
    edx = 0;
    edi = 0;
    wordC = edi;
    eax = entry - 0x1040;
    word24 = 0x100u;
    goto atC550E6;
atC550E3:
    edi = word14;
atC550E6:
    ebx = memory<u32>(eax - 4);
    memory<u32>(eax - 4) = ecx;
    ecx += ebx;
    ebx = memory<u32>(eax);
    memory<u32>(eax) = edx;
    edx += ebx;
    ebx = memory<u32>(eax + 4);
    memory<u32>(eax + 4) = edi;
    edi += ebx;
    ebx = wordC;
    word14 = edi;
    edi = memory<u32>(eax + 8);
    memory<u32>(eax + 8) = ebx;
    ebx += edi;
    eax += 0x10u;
    { const u32 left = word24, right = 1, result = u32(left - right); word24 = result; zero = result == 0; }
    wordC = ebx;
    if (!zero) goto atC550E3;
    ecx = word10;
    { const u32 result = u32(ecx); zero = result == 0; less = s32(result) < 0; }
    edi = word8;
    if (less || zero) goto atC5519A;
    eax = esi;
    wordC = ecx;
    goto atC55130;
atC55130:
    ecx = memory<u8>(eax);
    ecx = ecx << 4;
    edx = entry + ecx - 0x1044;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(eax);
    memory<u32>(edi + ecx * 8) = edx;
    edx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = wordC, right = 1, result = u32(left - right); wordC = result; zero = result == 0; }
    memory<u32>(edi + ecx * 8 + 4) = edx;
    if (!zero) goto atC55130;
    ecx = word10;
    if (s32(ecx) <= 0) goto atC5519A;
    eax = edi;
    word8 = ecx;
    goto atC55170;
atC55170:
    ecx = memory<u8>(eax + 1);
    ecx = ecx << 4;
    edx = entry + ecx - 0x1040;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(eax);
    memory<u32>(esi + ecx * 8) = edx;
    edx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = word8, right = 1, result = u32(left - right); word8 = result; zero = result == 0; }
    memory<u32>(esi + ecx * 8 + 4) = edx;
    if (!zero) goto atC55170;
atC5519A:
    if (s32(word10) <= 0) goto atC5521A;
    eax = word10;
    ecx = esi;
    word8 = eax;
    goto atC551B0;
atC551B0:
    eax = memory<u32>(ecx);
    eax = eax >> 16;
    eax &= 0xFFu;
    eax = eax << 4;
    edx = entry + eax - 0x103C;
    eax = memory<u32>(edx);
    ebx = eax + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(ecx);
    memory<u32>(edi + eax * 8) = edx;
    edx = memory<u32>(ecx + 4);
    ecx += 8;
    { const u32 left = word8, right = 1, result = u32(left - right); word8 = result; zero = result == 0; }
    memory<u32>(edi + eax * 8 + 4) = edx;
    if (!zero) goto atC551B0;
    if (s32(word10) <= 0) goto atC5521A;
    eax = edi;
    edi = word10;
    goto atC551F0;
atC551F0:
    ecx = memory<u32>(eax);
    ecx = ecx >> 24;
    ecx = ecx << 4;
    edx = entry + ecx - 0x1038;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(eax);
    memory<u32>(esi + ecx * 8) = edx;
    edx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = edi, right = 1, result = u32(left - right); edi = result; zero = result == 0; }
    memory<u32>(esi + ecx * 8 + 4) = edx;
    if (!zero) goto atC551F0;
atC5521A:
    edi = word28;
    if (memory<u32>(edi + 0x58) == 0) goto atC55254;
    eax = memory<u32>(edi + 0x44);
    ecx = edi + 0x48;
    if (memory<u32>(eax + 0xC) == ecx) goto atC55238;
    edi = edi;
atC55230:
    eax = memory<u32>(eax + 0xC);
    if (memory<u32>(eax + 0xC) != ecx) goto atC55230;
atC55238:
    edx = memory<u32>(edi + 0x34);
    memory<u32>(eax + 0xC) = edx;
    eax = memory<u32>(edi + 0x44);
    memory<u32>(edi + 0x44) = ecx;
    ecx = edi + 0x38;
    memory<u32>(edi + 0x34) = eax;
    memory<u32>(edi + 0x50) = ecx;
    memory<u32>(edi + 0x58) = 0;
atC55254:
    if (s32(word10) <= 0) goto atC5532A;
    edx = word10;
    esi += 4;
    wordC = 1;
    word24 = esi;
    word14 = edx;
atC55271:
    eax = word24;
    esi = memory<u32>(eax);
    eax = wordC;
    esi += 4;
    { const u32 left = eax, right = word10, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word8 = eax;
    if (!less) goto atC55315;
    ebx = word24;
    ebx += 8;
atC5528E:
    eax = word20;
    ecx = memory<u32>(ebx);
    fpu.push(memory<float>(esi + eax * 4 + 0xC));
    fpu.push(memory<float>(ecx + eax * 4 + 4));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC55315;
    edx = word24;
    edx = memory<u32>(edx);
    if (memory<u8>(edx + 0x1C) == 0) goto atC552B2;
    if (memory<u8>(ecx + 0x1C) != 0) goto atC55300;
atC552B2:
    fpu.push(memory<float>(esi + 0xC));
    fpu.push(memory<float>(ecx + 4));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC55300;
    fpu.push(memory<float>(esi + 0x10));
    fpu.push(memory<float>(ecx + 8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC55300;
    fpu.push(memory<float>(esi + 0x14));
    fpu.push(memory<float>(ecx + 0xC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC55300;
    fpu.push(memory<float>(ecx + 0x10));
    fpu.push(memory<float>(esi));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC55300;
    fpu.push(memory<float>(ecx + 0x14));
    fpu.push(memory<float>(esi + 4));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC55300;
    fpu.push(memory<float>(ecx + 0x18));
    fpu.push(memory<float>(esi + 8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC55300;
    word1054 = ecx;
    word1058 = edx;
    enter(c, entry - 0x1058, game::exe::fn::other::BSP_DynPairStorage_AddPair_00C40A30, game::exe::fn::other::BSP_DynSap_RebuildRadixPairs_00C54DA0 + 0x560);  // DynPairStorage_AddPair_00C40A30
atC55300:
    eax = word8;
    eax += 1;
    ebx += 8;
    { const u32 left = eax, right = word10, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word8 = eax;
    if (less) goto atC5528E;
atC55315:
    word24 += 8;
    eax = 1;
    wordC += eax;
    { const u32 left = word14, right = eax, result = u32(left - right); word14 = result; zero = result == 0; }
    if (!zero) goto atC55271;
atC5532A:
    ebx = 0;
    if (memory<u32>(edi + 0x198) <= ebx) goto atC5536A;
atC55334:
    eax = memory<u32>(edi + 0x194);
    esi = memory<u32>(eax + ebx * 4);
    word1054 = 0;
    word1058 = esi;
    ecx = edi;
    enter(c, entry - 0x1058, game::exe::fn::other::BSP_DynSap_AppendAxisEndpoints_00C40900, game::exe::fn::other::BSP_DynSap_RebuildRadixPairs_00C54DA0 + 0x5A7);  // DynSap_AppendAxisEndpoints_00C40900
    word1054 = 1;
    word1058 = esi;
    ecx = edi;
    enter(c, entry - 0x1058, game::exe::fn::other::BSP_DynSap_AppendAxisEndpoints_00C40900, game::exe::fn::other::BSP_DynSap_RebuildRadixPairs_00C54DA0 + 0x5B1);  // DynSap_AppendAxisEndpoints_00C40900
    word1054 = 2;
    word1058 = esi;
    ecx = edi;
    enter(c, entry - 0x1058, game::exe::fn::other::BSP_DynSap_AppendAxisEndpoints_00C40900, game::exe::fn::other::BSP_DynSap_RebuildRadixPairs_00C54DA0 + 0x5BB);  // DynSap_AppendAxisEndpoints_00C40900
    ebx += 1;
    memory<u8>(esi + 0x2C) = u8(1);
    if (ebx < memory<u32>(edi + 0x198)) goto atC55334;
atC5536A:
    esi = 0;
    edx = edi;
    memory<u32>(edx + 0x198) = esi;
    ebx = memory<u32>(edx + 8);
    { const u32 left = ebx, right = esi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word10 = ebx;
    if (less || zero) goto atC5543B;
atC55382:
    eax = memory<u32>(edx + 4);
    ecx = memory<u32>(eax + esi * 8 + 4);
    ecx &= 0xFFFFFFFEu;
    if ((memory<u8>(eax + esi * 8 + 4) & 1) == 0) goto atC5539A;
    { const u32 bits = memory<u32>(ecx + 4); x0 = {}; x0.u[0] = bits; }
    goto atC5539F;
atC5539A:
    { const u32 bits = memory<u32>(ecx + 0x10); x0 = {}; x0.u[0] = bits; }
atC5539F:
    memory<u32>(eax + esi * 8) = x0.u[0];
    ecx = memory<u32>(eax + esi * 8);
    edi = ecx;
    edi = edi >> 31;
    edi = ~edi;
    edi += 1;
    edi |= 0x80000000u;
    edi ^= ecx;
    memory<u32>(eax + esi * 8) = edi;
    eax = memory<u32>(edx + 0x10);
    ecx = memory<u32>(eax + esi * 8 + 4);
    ecx &= 0xFFFFFFFEu;
    if ((memory<u8>(eax + esi * 8 + 4) & 1) == 0) goto atC553D4;
    { const u32 bits = memory<u32>(ecx + 8); x0 = {}; x0.u[0] = bits; }
    goto atC553D9;
atC553D4:
    { const u32 bits = memory<u32>(ecx + 0x14); x0 = {}; x0.u[0] = bits; }
atC553D9:
    memory<u32>(eax + esi * 8) = x0.u[0];
    ecx = memory<u32>(eax + esi * 8);
    edi = ecx;
    edi = edi >> 31;
    edi = ~edi;
    edi += 1;
    edi |= 0x80000000u;
    edi ^= ecx;
    memory<u32>(eax + esi * 8) = edi;
    eax = memory<u32>(edx + 0x1C);
    ecx = memory<u32>(eax + esi * 8 + 4);
    ecx &= 0xFFFFFFFEu;
    if ((memory<u8>(eax + esi * 8 + 4) & 1) == 0) goto atC5540E;
    { const u32 bits = memory<u32>(ecx + 0xC); x0 = {}; x0.u[0] = bits; }
    goto atC55413;
atC5540E:
    { const u32 bits = memory<u32>(ecx + 0x18); x0 = {}; x0.u[0] = bits; }
atC55413:
    memory<u32>(eax + esi * 8) = x0.u[0];
    ecx = memory<u32>(eax + esi * 8);
    edi = ecx;
    edi = edi >> 31;
    edi = ~edi;
    edi += 1;
    edi |= 0x80000000u;
    edi ^= ecx;
    memory<u32>(eax + esi * 8) = edi;
    esi += 1;
    if (s32(esi) < s32(ebx)) goto atC55382;
atC5543B:
    eax = ebx * 8;
    enter(c, entry - 0x1050, game::exe::fn::other::fn_C0F700, game::exe::fn::other::BSP_DynSap_RebuildRadixPairs_00C54DA0 + 0x6A7);
    edx = word28;
    edi = memory<u32>(edx + 4);
    esi = (entry - 0x1050);
    word1054 = 0x1000u;
    eax = entry - 0x1044;
    word1058 = 0;
    word105C = eax;
    enter(c, entry - 0x105C, game::exe::fn::other::memset, game::exe::fn::other::BSP_DynSap_RebuildRadixPairs_00C54DA0 + 0x6C2);  // _memset
    ecx = 0;
    if (s32(ebx) <= 0) goto atC554DB;
    goto atC55470;
atC55470:
    eax = memory<u32>(edi + ecx * 8);
    edx = eax;
    edx &= 0xFFu;
    edx = edx << 4;
    memory<u32>(entry + edx - 0x1044) += 1;
    edx = entry + edx - 0x1044;
    edx = high(eax);
    edx = edx << 4;
    memory<u32>(entry + edx - 0x1040) += 1;
    edx = entry + edx - 0x1040;
    edx = eax;
    edx = edx >> 16;
    edx &= 0xFFu;
    eax = eax >> 24;
    edx = edx << 4;
    memory<u32>(entry + edx - 0x103C) += 1;
    eax = eax << 4;
    memory<u32>(entry + eax - 0x1038) += 1;
    edx = entry + edx - 0x103C;
    eax = entry + eax - 0x1038;
    ecx += 1;
    if (s32(ecx) < s32(ebx)) goto atC55470;
atC554DB:
    edx = 0;
    word14 = edx;
    word8 = edx;
    wordC = edx;
    eax = entry - 0x1040;
    word20 = 0x100u;
    goto atC554F8;
atC554F5:
    edx = word24;
atC554F8:
    ecx = memory<u32>(eax - 4);
    memory<u32>(eax - 4) = edx;
    edx += ecx;
    ecx = memory<u32>(eax);
    word24 = edx;
    edx = word14;
    memory<u32>(eax) = edx;
    edx += ecx;
    ecx = memory<u32>(eax + 4);
    word14 = edx;
    edx = word8;
    memory<u32>(eax + 4) = edx;
    edx += ecx;
    ecx = memory<u32>(eax + 8);
    word8 = edx;
    edx = wordC;
    memory<u32>(eax + 8) = edx;
    edx += ecx;
    eax += 0x10u;
    { const u32 left = word20, right = 1, result = u32(left - right); word20 = result; zero = result == 0; }
    wordC = edx;
    if (!zero) goto atC554F5;
    if (s32(ebx) <= 0) goto atC55620;
    eax = edi;
    word14 = ebx;
atC55541:
    ecx = memory<u8>(eax);
    ecx = ecx << 4;
    edx = entry + ecx - 0x1044;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(eax);
    memory<u32>(esi + ecx * 8) = edx;
    edx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = word14, right = 1, result = u32(left - right); word14 = result; zero = result == 0; }
    memory<u32>(esi + ecx * 8 + 4) = edx;
    if (!zero) goto atC55541;
    ebx = word10;
    if (s32(ebx) <= 0) goto atC55620;
    eax = esi;
    word14 = ebx;
    ebx = ebx;
atC55580:
    ecx = memory<u8>(eax + 1);
    ecx = ecx << 4;
    edx = entry + ecx - 0x1040;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(eax);
    memory<u32>(edi + ecx * 8) = edx;
    edx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = word14, right = 1, result = u32(left - right); word14 = result; zero = result == 0; }
    memory<u32>(edi + ecx * 8 + 4) = edx;
    if (!zero) goto atC55580;
    ebx = word10;
    if (s32(ebx) <= 0) goto atC55620;
    ecx = edi;
    word14 = ebx;
atC555B6:
    eax = memory<u32>(ecx);
    eax = eax >> 16;
    eax &= 0xFFu;
    eax = eax << 4;
    edx = entry + eax - 0x103C;
    eax = memory<u32>(edx);
    ebx = eax + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(ecx);
    memory<u32>(esi + eax * 8) = edx;
    edx = memory<u32>(ecx + 4);
    ecx += 8;
    { const u32 left = word14, right = 1, result = u32(left - right); word14 = result; zero = result == 0; }
    memory<u32>(esi + eax * 8 + 4) = edx;
    if (!zero) goto atC555B6;
    ebx = word10;
    if (s32(ebx) <= 0) goto atC55620;
    eax = esi;
    word14 = ebx;
atC555F2:
    ecx = memory<u32>(eax);
    ecx = ecx >> 24;
    ecx = ecx << 4;
    edx = entry + ecx - 0x1038;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(eax);
    memory<u32>(edi + ecx * 8) = edx;
    edx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = word14, right = 1, result = u32(left - right); word14 = result; zero = result == 0; }
    memory<u32>(edi + ecx * 8 + 4) = edx;
    if (!zero) goto atC555F2;
    ebx = word10;
atC55620:
    eax = word28;
    edi = memory<u32>(eax + 0x10);
    word1054 = 0x1000u;
    ecx = entry - 0x1044;
    word1058 = 0;
    word105C = ecx;
    enter(c, entry - 0x105C, game::exe::fn::other::memset, game::exe::fn::other::BSP_DynSap_RebuildRadixPairs_00C54DA0 + 0x899);  // _memset
    ecx = 0;
    if (s32(ebx) <= 0) goto atC556AD;
atC55642:
    eax = memory<u32>(edi + ecx * 8);
    edx = eax;
    edx &= 0xFFu;
    edx = edx << 4;
    memory<u32>(entry + edx - 0x1044) += 1;
    edx = entry + edx - 0x1044;
    edx = high(eax);
    edx = edx << 4;
    memory<u32>(entry + edx - 0x1040) += 1;
    edx = entry + edx - 0x1040;
    edx = eax;
    edx = edx >> 16;
    edx &= 0xFFu;
    eax = eax >> 24;
    edx = edx << 4;
    memory<u32>(entry + edx - 0x103C) += 1;
    eax = eax << 4;
    memory<u32>(entry + eax - 0x1038) += 1;
    edx = entry + edx - 0x103C;
    eax = entry + eax - 0x1038;
    ecx += 1;
    if (s32(ecx) < s32(ebx)) goto atC55642;
atC556AD:
    edx = 0;
    word14 = edx;
    word8 = edx;
    wordC = edx;
    eax = entry - 0x1040;
    word20 = 0x100u;
    goto atC556CA;
atC556C7:
    edx = word24;
atC556CA:
    ecx = memory<u32>(eax - 4);
    memory<u32>(eax - 4) = edx;
    edx += ecx;
    ecx = memory<u32>(eax);
    word24 = edx;
    edx = word14;
    memory<u32>(eax) = edx;
    edx += ecx;
    ecx = memory<u32>(eax + 4);
    word14 = edx;
    edx = word8;
    memory<u32>(eax + 4) = edx;
    edx += ecx;
    ecx = memory<u32>(eax + 8);
    word8 = edx;
    edx = wordC;
    memory<u32>(eax + 8) = edx;
    edx += ecx;
    eax += 0x10u;
    { const u32 left = word20, right = 1, result = u32(left - right); word20 = result; zero = result == 0; }
    wordC = edx;
    if (!zero) goto atC556C7;
    if (s32(ebx) <= 0) goto atC557F4;
    eax = edi;
    word14 = ebx;
atC55713:
    ecx = memory<u8>(eax);
    ecx = ecx << 4;
    edx = entry + ecx - 0x1044;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(eax);
    memory<u32>(esi + ecx * 8) = edx;
    edx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = word14, right = 1, result = u32(left - right); word14 = result; zero = result == 0; }
    memory<u32>(esi + ecx * 8 + 4) = edx;
    if (!zero) goto atC55713;
    ebx = word10;
    if (s32(ebx) <= 0) goto atC557F4;
    eax = esi;
    word14 = ebx;
atC55750:
    ecx = memory<u8>(eax + 1);
    ecx = ecx << 4;
    edx = entry + ecx - 0x1040;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(eax);
    memory<u32>(edi + ecx * 8) = edx;
    edx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = word14, right = 1, result = u32(left - right); word14 = result; zero = result == 0; }
    memory<u32>(edi + ecx * 8 + 4) = edx;
    if (!zero) goto atC55750;
    ebx = word10;
    if (s32(ebx) <= 0) goto atC557F4;
    ecx = edi;
    word14 = ebx;
atC5578A:
    eax = memory<u32>(ecx);
    eax = eax >> 16;
    eax &= 0xFFu;
    eax = eax << 4;
    edx = entry + eax - 0x103C;
    eax = memory<u32>(edx);
    ebx = eax + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(ecx);
    memory<u32>(esi + eax * 8) = edx;
    edx = memory<u32>(ecx + 4);
    ecx += 8;
    { const u32 left = word14, right = 1, result = u32(left - right); word14 = result; zero = result == 0; }
    memory<u32>(esi + eax * 8 + 4) = edx;
    if (!zero) goto atC5578A;
    ebx = word10;
    if (s32(ebx) <= 0) goto atC557F4;
    eax = esi;
    word14 = ebx;
atC557C6:
    ecx = memory<u32>(eax);
    ecx = ecx >> 24;
    ecx = ecx << 4;
    edx = entry + ecx - 0x1038;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(eax);
    memory<u32>(edi + ecx * 8) = edx;
    edx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = word14, right = 1, result = u32(left - right); word14 = result; zero = result == 0; }
    memory<u32>(edi + ecx * 8 + 4) = edx;
    if (!zero) goto atC557C6;
    ebx = word10;
atC557F4:
    eax = word28;
    edi = memory<u32>(eax + 0x1C);
    word1054 = 0x1000u;
    ecx = entry - 0x1044;
    word1058 = 0;
    word105C = ecx;
    enter(c, entry - 0x105C, game::exe::fn::other::memset, game::exe::fn::other::BSP_DynSap_RebuildRadixPairs_00C54DA0 + 0xA6D);  // _memset
    ecx = 0;
    if (s32(ebx) <= 0) goto atC5588B;
    ebx = ebx;
atC55820:
    eax = memory<u32>(edi + ecx * 8);
    edx = eax;
    edx &= 0xFFu;
    edx = edx << 4;
    memory<u32>(entry + edx - 0x1044) += 1;
    edx = entry + edx - 0x1044;
    edx = high(eax);
    edx = edx << 4;
    memory<u32>(entry + edx - 0x1040) += 1;
    edx = entry + edx - 0x1040;
    edx = eax;
    edx = edx >> 16;
    edx &= 0xFFu;
    eax = eax >> 24;
    edx = edx << 4;
    memory<u32>(entry + edx - 0x103C) += 1;
    eax = eax << 4;
    memory<u32>(entry + eax - 0x1038) += 1;
    edx = entry + edx - 0x103C;
    eax = entry + eax - 0x1038;
    ecx += 1;
    if (s32(ecx) < s32(ebx)) goto atC55820;
atC5588B:
    ecx = 0;
    edx = 0;
    word14 = ecx;
    word8 = ecx;
    eax = entry - 0x1040;
    wordC = 0x100u;
    goto atC558A7;
atC558A4:
    edx = word20;
atC558A7:
    ebx = memory<u32>(eax - 4);
    memory<u32>(eax - 4) = ecx;
    ecx += ebx;
    ebx = memory<u32>(eax);
    memory<u32>(eax) = edx;
    edx += ebx;
    ebx = word14;
    word20 = edx;
    edx = memory<u32>(eax + 4);
    memory<u32>(eax + 4) = ebx;
    ebx += edx;
    edx = memory<u32>(eax + 8);
    word14 = ebx;
    ebx = word8;
    memory<u32>(eax + 8) = ebx;
    ebx += edx;
    eax += 0x10u;
    { const u32 left = wordC, right = 1, result = u32(left - right); wordC = result; zero = result == 0; }
    word8 = ebx;
    if (!zero) goto atC558A4;
    ebx = word10;
    if (s32(ebx) <= 0) goto atC559D0;
    eax = edi;
    word14 = ebx;
    ecx = ecx;
atC558F0:
    ecx = memory<u8>(eax);
    ecx = ecx << 4;
    edx = entry + ecx - 0x1044;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(eax);
    memory<u32>(esi + ecx * 8) = edx;
    edx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = word14, right = 1, result = u32(left - right); word14 = result; zero = result == 0; }
    memory<u32>(esi + ecx * 8 + 4) = edx;
    if (!zero) goto atC558F0;
    ebx = word10;
    if (s32(ebx) <= 0) goto atC559D0;
    eax = esi;
    word14 = ebx;
atC55930:
    ecx = memory<u8>(eax + 1);
    ecx = ecx << 4;
    edx = entry + ecx - 0x1040;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(eax);
    memory<u32>(edi + ecx * 8) = edx;
    edx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = word14, right = 1, result = u32(left - right); word14 = result; zero = result == 0; }
    memory<u32>(edi + ecx * 8 + 4) = edx;
    if (!zero) goto atC55930;
    ebx = word10;
    if (s32(ebx) <= 0) goto atC559D0;
    ecx = edi;
    word14 = ebx;
atC5596A:
    eax = memory<u32>(ecx);
    eax = eax >> 16;
    eax &= 0xFFu;
    eax = eax << 4;
    edx = entry + eax - 0x103C;
    eax = memory<u32>(edx);
    ebx = eax + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(ecx);
    memory<u32>(esi + eax * 8) = edx;
    edx = memory<u32>(ecx + 4);
    ecx += 8;
    { const u32 left = word14, right = 1, result = u32(left - right); word14 = result; zero = result == 0; }
    memory<u32>(esi + eax * 8 + 4) = edx;
    if (!zero) goto atC5596A;
    ebx = word10;
    if (s32(ebx) <= 0) goto atC559D0;
    edx = ebx;
atC559A3:
    eax = memory<u32>(esi);
    eax = eax >> 24;
    eax = eax << 4;
    ecx = entry + eax - 0x1038;
    eax = memory<u32>(ecx);
    ebx = eax + 1;
    memory<u32>(ecx) = ebx;
    ecx = memory<u32>(esi);
    memory<u32>(edi + eax * 8) = ecx;
    ecx = memory<u32>(esi + 4);
    esi += 8;
    { const u32 left = edx, right = 1, result = u32(left - right); edx = result; zero = result == 0; }
    memory<u32>(edi + eax * 8 + 4) = ecx;
    if (!zero) goto atC559A3;
    ebx = word10;
atC559D0:
    esi = word28;
    eax = 0;
    if (s32(ebx) <= 0) goto atC55A44;
    ecx = ecx;
atC559E0:
    edx = memory<u32>(esi + 4);
    { const u8 result = u8(memory<u8>(edx + eax * 8 + 4) & 1); zero = result == 0; }
    edx = memory<u32>(edx + eax * 8 + 4);
    ecx = u16(eax);
    if (zero) goto atC559FA;
    edx &= 0xFFFFFFFEu;
    memory<u16>(edx + 0x20) = u16(u16(ecx));
    goto atC55A01;
atC559FA:
    edx &= 0xFFFFFFFEu;
    memory<u16>(edx + 0x26) = u16(u16(ecx));
atC55A01:
    edx = memory<u32>(esi + 0x10);
    { const u8 result = u8(memory<u8>(edx + eax * 8 + 4) & 1); zero = result == 0; }
    edx = memory<u32>(edx + eax * 8 + 4);
    if (zero) goto atC55A18;
    edx &= 0xFFFFFFFEu;
    memory<u16>(edx + 0x22) = u16(u16(ecx));
    goto atC55A1F;
atC55A18:
    edx &= 0xFFFFFFFEu;
    memory<u16>(edx + 0x28) = u16(u16(ecx));
atC55A1F:
    edx = memory<u32>(esi + 0x1C);
    { const u8 result = u8(memory<u8>(edx + eax * 8 + 4) & 1); zero = result == 0; }
    edx = memory<u32>(edx + eax * 8 + 4);
    if (zero) goto atC55A36;
    edx &= 0xFFFFFFFEu;
    memory<u16>(edx + 0x24) = u16(u16(ecx));
    goto atC55A3D;
atC55A36:
    edx &= 0xFFFFFFFEu;
    memory<u16>(edx + 0x2A) = u16(u16(ecx));
atC55A3D:
    eax += 1;
    if (s32(eax) < s32(ebx)) goto atC559E0;
atC55A44:
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    word14 = edx;
    edi = word1050;
    esi = word104C;
    ebx = word1048;
    ebp = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DynSap_RebuildRadixPairs_00C54DA0), "lanec_physics", "DynSap_RebuildRadixPairs", enter_C54DA0},
};
const bool installed = install(rows);
}  // namespace
}
