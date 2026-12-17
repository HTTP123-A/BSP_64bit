// xscripta6ddb0_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscripta6ddb0_lc1g_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscripta6ddb0_lc1g {
namespace {
// A6DDB0
// to be polished: plain form, because: x87: x87 join at A6DDE4
void enter_A6DDB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word2C = memory<u32>(entry - 0x2C), &word50 = memory<u32>(entry - 0x50), &word58 = memory<u32>(entry - 0x58);
    u32 &word60 = memory<u32>(entry - 0x60), &word68 = memory<u32>(entry - 0x68), &word70 = memory<u32>(entry - 0x70), &word7C = memory<u32>(entry - 0x7C);
    u32 &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C);
    word4 = ebp;
    ebp = (entry - 4);
    word7C = ebx;
    word80 = esi;
    word84 = edi;
    word20 = edx;
    ebx = ecx;
    edi = edi;
atA6DDC0:
    ecx = memory<u32>(ebx + 0x14);
    eax = memory<u32>(ebx + 0x18);
    edx = memory<u32>(ecx + 4);
    ecx = memory<u32>(ebx + 0xC);
    word8 = eax;
    eax = memory<u32>(edx);
    edx = memory<u32>(eax + 0x10);
    word14 = eax;
    eax = memory<u32>(edx + 8);
    wordC = ecx;
    word10 = eax;
    goto atA6DDE4;
atA6DDE2:
     fpu.drop();
atA6DDE4:
    edx = word8;
    edi = memory<u32>(edx);
    setLow(eax, memory<u8>(ebx + 0x36));
    edx += 4;
    { const u8 result = u8(u8(eax) & 0xCu); zero = result == 0; }
    word8 = edx;
    if (zero) goto atA6DE1E;
    { const u32 left = memory<u32>(ebx + 0x3C), right = 0xFFFFFFFFu, result = u32(left + right); memory<u32>(ebx + 0x3C) = result; zero = result == 0; }
    if (zero) goto atA6DE00;
    if ((u8(eax) & 4) == 0) goto atA6DE1E;
atA6DE00:
    ecx = word8;
    word88 = ecx;
    esi = ebx;
    enter(c, entry - 0x88, game::exe::fn::other::traceexec, game::exe::fn::script::fn_A6DDB0 + 0x5B);  // traceexec
    if (memory<u8>(ebx + 6) == 1) goto atA6ECE5;
    edx = memory<u32>(ebx + 0xC);
    wordC = edx;
    edx = word8;
atA6DE1E:
    ecx = wordC;
    eax = edi;
    eax = eax >> 6;
    eax &= 0xFFu;
    word1C = eax;
    eax = eax << 4;
    esi = eax + ecx;
    word24 = eax;
    eax = edi;
    eax &= 0x3Fu;
    { const u32 left = eax, right = 0x25u, result = u32(left - right); carry = left < right; zero = result == 0; }
    word18 = esi;
    if (!carry && !zero) goto atA6DDE4;
    switch (eax) {
    case 0: goto atA6DE4B;
    case 1: goto atA6DE68;
    case 2: goto atA6DE73;
    case 3: goto atA6DE98;
    case 4: goto atA6DEB1;
    case 5: goto atA6DED3;
    case 6: goto atA6DF09;
    case 7: goto atA6DF4E;
    case 8: goto atA6DF84;
    case 9: goto atA6DFD0;
    case 10: goto atA6E02A;
    case 11: goto atA6E07A;
    case 12: goto atA6E0E6;
    case 13: goto atA6E14E;
    case 14: goto atA6E1B6;
    case 15: goto atA6E21E;
    case 16: goto atA6E286;
    case 17: goto atA6E30B;
    case 18: goto atA6E395;
    case 19: goto atA6E473;
    case 20: goto atA6E4AC;
    case 21: goto atA6E55A;
    case 22: goto atA6E5B6;
    case 23: goto atA6E5C8;
    case 24: goto atA6E634;
    case 25: goto atA6E68E;
    case 26: goto atA6E700;
    case 27: goto atA6E743;
    case 28: goto atA6E79E;
    case 29: goto atA6E7F5;
    case 30: goto atA6EC9B;
    case 31: goto atA6E830;
    case 32: goto atA6E87B;
    case 33: goto atA6E91A;
    case 34: goto atA6E9BA;
    case 35: goto atA6EA87;
    case 36: goto atA6EA95;
    case 37: goto atA6EB41;
    default: x32::trap(c, game::exe::fn::script::fn_A6DDB0 + 0x94); return;
    }
atA6DE4B:
    edi = edi >> 23;
    edi = edi << 4;
    edi += ecx;
atA6DE53:
    eax = memory<u32>(edi);
    memory<u32>(esi) = eax;
    ecx = memory<u32>(edi + 4);
    memory<u32>(esi + 4) = ecx;
    edx = memory<u32>(edi + 8);
    memory<u32>(esi + 8) = edx;
    goto atA6DDE4;
atA6DE68:
    edi = edi >> 14;
    edi = edi << 4;
    edi += word10;
    goto atA6DE53;
atA6DE73:
    eax = edi;
    eax = eax >> 23;
    { const u32 result = u32(edi & 0x7FC000u); zero = result == 0; }
    memory<u32>(esi) = eax;
    memory<u32>(esi + 8) = 1;
    if (zero) goto atA6DDE4;
    edx += 4;
    word8 = edx;
    goto atA6DDE4;
atA6DE98:
    edi = edi >> 23;
    edi = edi << 4;
    edi += ecx;
    eax = 0;
atA6DEA2:
    memory<u32>(edi + 8) = eax;
    edi -= 0x10u;
    if (edi >= esi) goto atA6DEA2;
    goto atA6DDE4;
atA6DEB1:
    ecx = word14;
    edi = edi >> 23;
    edx = memory<u32>(ecx + edi * 4 + 0x14);
    eax = memory<u32>(edx + 8);
    ecx = memory<u32>(eax);
    memory<u32>(esi) = ecx;
    edx = memory<u32>(eax + 4);
    memory<u32>(esi + 4) = edx;
    eax = memory<u32>(eax + 8);
    memory<u32>(esi + 8) = eax;
    goto atA6DDE4;
atA6DED3:
    ecx = word14;
    edx = memory<u32>(ecx + 0xC);
    eax = word8;
    edi = edi >> 14;
    edi = edi << 4;
    edi += word10;
    word88 = esi;
    word58 = edx;
    word8C = edi;
    edx = entry - 0x58;
    ecx = ebx;
    word50 = 5;
    memory<u32>(ebx + 0x18) = eax;
    enter(c, entry - 0x8C, game::exe::fn::script::luaV_gettable, game::exe::fn::script::fn_A6DDB0 + 0x14E);  // luaV_gettable
    ecx = memory<u32>(ebx + 0xC);
    wordC = ecx;
    goto atA6DDE4;
atA6DF09:
    eax = edi;
    eax = eax >> 14;
    { const u32 result = u32(eax & 0x100u); zero = result == 0; }
    memory<u32>(ebx + 0x18) = edx;
    if (zero) goto atA6DF25;
    eax &= 0xFFu;
    eax = eax << 4;
    eax += word10;
    goto atA6DF2F;
atA6DF25:
    eax &= 0x1FFu;
    eax = eax << 4;
    eax += ecx;
atA6DF2F:
    edx = edi;
    edx = edx >> 23;
    edx = edx << 4;
    edx += wordC;
    word88 = esi;
    word8C = eax;
    ecx = ebx;
    enter(c, entry - 0x8C, game::exe::fn::script::luaV_gettable, game::exe::fn::script::fn_A6DDB0 + 0x193);  // luaV_gettable
    edx = memory<u32>(ebx + 0xC);
    wordC = edx;
    goto atA6DDE4;
atA6DF4E:
    eax = word14;
    ecx = memory<u32>(eax + 0xC);
    edx = word8;
    edi = edi >> 14;
    edi = edi << 4;
    edi += word10;
    word88 = esi;
    word68 = ecx;
    memory<u32>(ebx + 0x18) = edx;
    word8C = edi;
    edx = entry - 0x68;
    ecx = ebx;
    word60 = 5;
    enter(c, entry - 0x8C, game::exe::fn::script::luaV_settable, game::exe::fn::script::fn_A6DDB0 + 0x1C9);  // luaV_settable
    eax = memory<u32>(ebx + 0xC);
    wordC = eax;
    goto atA6DDE4;
atA6DF84:
    ecx = word14;
    edx = memory<u32>(esi);
    edi = edi >> 23;
    edi = memory<u32>(ecx + edi * 4 + 0x14);
    eax = memory<u32>(edi + 8);
    memory<u32>(eax) = edx;
    ecx = memory<u32>(esi + 4);
    memory<u32>(eax + 4) = ecx;
    edx = memory<u32>(esi + 8);
    memory<u32>(eax + 8) = edx;
    if (s32(memory<u32>(esi + 8)) < 4) goto atA6DDE4;
    esi = memory<u32>(esi);
    if ((memory<u8>(esi + 5) & 3) == 0) goto atA6DDE4;
    if ((memory<u8>(edi + 5) & 4) == 0) goto atA6DDE4;
    word88 = esi;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::luaC_barrierf, game::exe::fn::script::fn_A6DDB0 + 0x21B);  // luaC_barrierf
    goto atA6DDE4;
atA6DFD0:
    eax = edi;
    eax = eax >> 14;
    { const u32 result = u32(eax & 0x100u); zero = result == 0; }
    memory<u32>(ebx + 0x18) = edx;
    if (zero) goto atA6DFEC;
    eax &= 0xFFu;
    eax = eax << 4;
    eax += word10;
    goto atA6DFF6;
atA6DFEC:
    eax &= 0x1FFu;
    eax = eax << 4;
    eax += ecx;
atA6DFF6:
    edi = edi >> 23;
    if ((edi & 0x100u) == 0) goto atA6E00F;
    edi &= 0xFFu;
    edi = edi << 4;
    edi += word10;
    goto atA6E014;
atA6E00F:
    edi = edi << 4;
    edi += ecx;
atA6E014:
    word88 = eax;
    word8C = edi;
    edx = esi;
    ecx = ebx;
    enter(c, entry - 0x8C, game::exe::fn::script::luaV_settable, game::exe::fn::script::fn_A6DDB0 + 0x26F);  // luaV_settable
    eax = memory<u32>(ebx + 0xC);
    wordC = eax;
    goto atA6DDE4;
atA6E02A:
    ecx = edi;
    ecx = ecx >> 14;
    ecx &= 0x1FFu;
    enter(c, entry - 0x84, game::exe::fn::script::fn_A6BA80, game::exe::fn::script::fn_A6DDB0 + 0x28A);
    ecx = edi;
    word88 = eax;
    ecx = ecx >> 23;
    enter(c, entry - 0x88, game::exe::fn::script::fn_A6BA80, game::exe::fn::script::fn_A6DDB0 + 0x295);
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::fn_A6F380, game::exe::fn::script::fn_A6DDB0 + 0x29E);
    ecx = word8;
    memory<u32>(esi) = eax;
    memory<u32>(esi + 8) = 5;
    eax = memory<u32>(ebx + 0x10);
    memory<u32>(ebx + 0x18) = ecx;
    edx = memory<u32>(eax + 0x44);
    if (edx < memory<u32>(eax + 0x40)) goto atA6E06F;
    ecx = ebx;
    enter(c, entry - 0x84, game::exe::fn::script::fn_A6CEE0, game::exe::fn::script::fn_A6DDB0 + 0x2BF);
atA6E06F:
    eax = memory<u32>(ebx + 0xC);
    wordC = eax;
    goto atA6DDE4;
atA6E07A:
    edx = edi;
    edx = edx >> 23;
    edx = edx << 4;
    eax = memory<u32>(edx + ecx);
    edx += ecx;
    memory<u32>(esi + 0x10) = eax;
    eax = memory<u32>(edx + 4);
    memory<u32>(esi + 0x14) = eax;
    eax = memory<u32>(edx + 8);
    memory<u32>(esi + 0x18) = eax;
    eax = word8;
    edi = edi >> 14;
    { const u32 result = u32(edi & 0x100u); zero = result == 0; }
    memory<u32>(ebx + 0x18) = eax;
    if (zero) goto atA6E0C7;
    edi &= 0xFFu;
    edi = edi << 4;
    edi += word10;
    word88 = esi;
    word8C = edi;
    ecx = ebx;
    enter(c, entry - 0x8C, game::exe::fn::script::luaV_gettable, game::exe::fn::script::fn_A6DDB0 + 0x30C);  // luaV_gettable
    ecx = memory<u32>(ebx + 0xC);
    wordC = ecx;
    goto atA6DDE4;
atA6E0C7:
    edi &= 0x1FFu;
    edi = edi << 4;
    edi += ecx;
    word88 = esi;
    word8C = edi;
    ecx = ebx;
    enter(c, entry - 0x8C, game::exe::fn::script::luaV_gettable, game::exe::fn::script::fn_A6DDB0 + 0x32B);  // luaV_gettable
    ecx = memory<u32>(ebx + 0xC);
    wordC = ecx;
    goto atA6DDE4;
atA6E0E6:
    eax = edi;
    eax = eax >> 23;
    if ((eax & 0x100u) == 0) goto atA6E0FF;
    eax &= 0xFFu;
    eax = eax << 4;
    eax += word10;
    goto atA6E104;
atA6E0FF:
    eax = eax << 4;
    eax += ecx;
atA6E104:
    edi = edi >> 14;
    { const u32 result = u32(edi & 0x100u); zero = result == 0; }
    edx = eax;
    eax = 3;
    if (zero) goto atA6E124;
    edi &= 0xFFu;
    edi = edi << 4;
    edi += word10;
    goto atA6E12F;
atA6E124:
    edi &= 0x1FFu;
    edi = edi << 4;
    edi += ecx;
atA6E12F:
    if (memory<u32>(edx + 8) != eax) goto atA6E147;
    if (memory<u32>(edi + 8) != eax) goto atA6E147;
    fpu.push(memory<double>(edi));
    fpu[0] = fpu.add(fpu[0], memory<double>(edx));
    memory<u32>(esi + 8) = eax;
    memory<double>(esi) = fpu.pop();
    goto atA6DDE4;
atA6E147:
    word88 = 5;
    goto atA6E377;
atA6E14E:
    eax = edi;
    eax = eax >> 23;
    if ((eax & 0x100u) == 0) goto atA6E167;
    eax &= 0xFFu;
    eax = eax << 4;
    eax += word10;
    goto atA6E16C;
atA6E167:
    eax = eax << 4;
    eax += ecx;
atA6E16C:
    edi = edi >> 14;
    { const u32 result = u32(edi & 0x100u); zero = result == 0; }
    edx = eax;
    eax = 3;
    if (zero) goto atA6E18C;
    edi &= 0xFFu;
    edi = edi << 4;
    edi += word10;
    goto atA6E197;
atA6E18C:
    edi &= 0x1FFu;
    edi = edi << 4;
    edi += ecx;
atA6E197:
    if (memory<u32>(edx + 8) != eax) goto atA6E1AF;
    if (memory<u32>(edi + 8) != eax) goto atA6E1AF;
    fpu.push(memory<double>(edx));
    fpu[0] = fpu.sub(fpu[0], memory<double>(edi));
    memory<u32>(esi + 8) = eax;
    memory<double>(esi) = fpu.pop();
    goto atA6DDE4;
atA6E1AF:
    word88 = 6;
    goto atA6E377;
atA6E1B6:
    eax = edi;
    eax = eax >> 23;
    if ((eax & 0x100u) == 0) goto atA6E1CF;
    eax &= 0xFFu;
    eax = eax << 4;
    eax += word10;
    goto atA6E1D4;
atA6E1CF:
    eax = eax << 4;
    eax += ecx;
atA6E1D4:
    edi = edi >> 14;
    { const u32 result = u32(edi & 0x100u); zero = result == 0; }
    edx = eax;
    eax = 3;
    if (zero) goto atA6E1F4;
    edi &= 0xFFu;
    edi = edi << 4;
    edi += word10;
    goto atA6E1FF;
atA6E1F4:
    edi &= 0x1FFu;
    edi = edi << 4;
    edi += ecx;
atA6E1FF:
    if (memory<u32>(edx + 8) != eax) goto atA6E217;
    if (memory<u32>(edi + 8) != eax) goto atA6E217;
    fpu.push(memory<double>(edi));
    fpu[0] = fpu.mul(fpu[0], memory<double>(edx));
    memory<u32>(esi + 8) = eax;
    memory<double>(esi) = fpu.pop();
    goto atA6DDE4;
atA6E217:
    word88 = 7;
    goto atA6E377;
atA6E21E:
    eax = edi;
    eax = eax >> 23;
    if ((eax & 0x100u) == 0) goto atA6E237;
    eax &= 0xFFu;
    eax = eax << 4;
    eax += word10;
    goto atA6E23C;
atA6E237:
    eax = eax << 4;
    eax += ecx;
atA6E23C:
    edi = edi >> 14;
    { const u32 result = u32(edi & 0x100u); zero = result == 0; }
    edx = eax;
    eax = 3;
    if (zero) goto atA6E25C;
    edi &= 0xFFu;
    edi = edi << 4;
    edi += word10;
    goto atA6E267;
atA6E25C:
    edi &= 0x1FFu;
    edi = edi << 4;
    edi += ecx;
atA6E267:
    if (memory<u32>(edx + 8) != eax) goto atA6E27F;
    if (memory<u32>(edi + 8) != eax) goto atA6E27F;
    fpu.push(memory<double>(edx));
    fpu[0] = fpu.div(fpu[0], memory<double>(edi));
    memory<u32>(esi + 8) = eax;
    memory<double>(esi) = fpu.pop();
    goto atA6DDE4;
atA6E27F:
    word88 = 8;
    goto atA6E377;
atA6E286:
    eax = edi;
    eax = eax >> 23;
    if ((eax & 0x100u) == 0) goto atA6E29F;
    eax &= 0xFFu;
    eax = eax << 4;
    eax += word10;
    goto atA6E2A4;
atA6E29F:
    eax = eax << 4;
    eax += ecx;
atA6E2A4:
    edi = edi >> 14;
    { const u32 result = u32(edi & 0x100u); zero = result == 0; }
    edx = eax;
    if (zero) goto atA6E2BF;
    edi &= 0xFFu;
    edi = edi << 4;
    edi += word10;
    goto atA6E2CA;
atA6E2BF:
    edi &= 0x1FFu;
    edi = edi << 4;
    edi += ecx;
atA6E2CA:
    eax = 3;
    if (memory<u32>(edx + 8) != eax) goto atA6E307;
    if (memory<u32>(edi + 8) != eax) goto atA6E307;
    fpu.push(memory<double>(edx));
    memory<double>(entry - 0x28) = fpu[0];
    fpu.push(memory<double>(edi));
    memory<double>(entry - 0x30) = fpu[0];
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<double>(entry - 0x8C) = fpu.pop();
    enter(c, entry - 0x8C, game::exe::fn::other::LIBCRT_unmatched_00bf85b0, game::exe::fn::script::fn_A6DDB0 + 0x540);  // LIBCRT_unmatched_00bf85b0
    fpu[0] = fpu.mul(fpu[0], memory<double>(entry - 0x30));
    memory<u32>(esi + 8) = 3;
    fpu[0] = fpu.sub(memory<double>(entry - 0x28), fpu[0]);
    memory<double>(esi) = fpu.pop();
    goto atA6DDE4;
atA6E307:
    word88 = 9;
    goto atA6E377;
atA6E30B:
    eax = edi;
    eax = eax >> 23;
    if ((eax & 0x100u) == 0) goto atA6E324;
    eax &= 0xFFu;
    eax = eax << 4;
    eax += word10;
    goto atA6E329;
atA6E324:
    eax = eax << 4;
    eax += ecx;
atA6E329:
    edi = edi >> 14;
    { const u32 result = u32(edi & 0x100u); zero = result == 0; }
    edx = eax;
    if (zero) goto atA6E344;
    edi &= 0xFFu;
    edi = edi << 4;
    edi += word10;
    goto atA6E34F;
atA6E344:
    edi &= 0x1FFu;
    edi = edi << 4;
    edi += ecx;
atA6E34F:
    eax = 3;
    if (memory<u32>(edx + 8) != eax) goto atA6E375;
    if (memory<u32>(edi + 8) != eax) goto atA6E375;
    fpu.push(memory<double>(edx));
    fpu.push(memory<double>(edi));
    enter(c, entry - 0x84, game::exe::fn::other::BSP_CRT_PowDispatchCurrentControls, game::exe::fn::script::fn_A6DDB0 + 0x5B7);  // CRT_PowDispatchCurrentControls
    memory<double>(esi) = fpu.pop();
    memory<u32>(esi + 8) = 3;
    goto atA6DDE4;
atA6E375:
    word88 = 0xAu;
atA6E377:
    eax = word8;
    memory<u32>(ebx + 0x18) = eax;
    eax = edi;
    edi = word18;
    word8C = ebx;
    esi = edx;
    enter(c, entry - 0x8C, game::exe::fn::other::lvm_Arith, game::exe::fn::script::fn_A6DDB0 + 0x5DA);  // lvm_Arith
    ecx = memory<u32>(ebx + 0xC);
    wordC = ecx;
    goto atA6DDE4;
atA6E395:
    edi = edi >> 23;
    edi = edi << 4;
    edi += ecx;
    ecx = 3;
    if (memory<u32>(edi + 8) != ecx) goto atA6E3B5;
    fpu.push(memory<double>(edi));
    memory<u32>(esi + 8) = ecx;
    fpu[0] = -fpu[0];
    memory<double>(esi) = fpu.pop();
    goto atA6DDE4;
atA6E3B5:
    memory<u32>(ebx + 0x18) = edx;
    eax = memory<u32>(edi + 8);
    if (eax != ecx) goto atA6E3C4;
    word1C = edi;
    goto atA6E3ED;
atA6E3C4:
    if (eax != 4) goto atA6E426;
    ecx = memory<u32>(edi);
    ecx += 0x10u;
    edx = entry - 0x38;
    enter(c, entry - 0x84, game::exe::fn::script::luaO_str2d, game::exe::fn::script::fn_A6DDB0 + 0x626);  // luaO_str2d
    if (eax == 0) goto atA6E426;
    fpu.push(memory<double>(entry - 0x38));
    edx = entry - 0x78;
    memory<double>(entry - 0x78) = fpu.pop();
    word70 = 3;
    word1C = edx;
atA6E3ED:
    eax = memory<u32>(edi + 8);
    if (eax == 3) goto atA6E40B;
    if (eax != 4) goto atA6E426;
    ecx = memory<u32>(edi);
    ecx += 0x10u;
    edx = entry - 0x48;
    enter(c, entry - 0x84, game::exe::fn::script::luaO_str2d, game::exe::fn::script::fn_A6DDB0 + 0x657);  // luaO_str2d
    if (eax == 0) goto atA6E426;
atA6E40B:
    eax = word1C;
    fpu.push(memory<double>(eax));
    memory<u32>(esi + 8) = 3;
    fpu[0] = -fpu[0];
    memory<double>(esi) = fpu.pop();
    ecx = memory<u32>(ebx + 0xC);
    wordC = ecx;
    goto atA6DDE4;
atA6E426:
    word88 = 0xBu;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::luaT_gettmbyobj, game::exe::fn::script::fn_A6DDB0 + 0x681);  // luaT_gettmbyobj
    if (memory<u32>(eax + 8) != 0) goto atA6E442;
    word88 = 0xBu;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::luaT_gettmbyobj, game::exe::fn::script::fn_A6DDB0 + 0x692);  // luaT_gettmbyobj
atA6E442:
    { const u32 left = memory<u32>(eax + 8), right = 6, result = u32(left - right); zero = result == 0; }
    edx = edi;
    if (!zero) goto atA6E460;
    word88 = eax;
    word8C = ebx;
    ecx = edi;
    eax = esi;
    enter(c, entry - 0x8C, game::exe::fn::other::callTMres, game::exe::fn::script::fn_A6DDB0 + 0x6A5);  // callTMres
    ecx = memory<u32>(ebx + 0xC);
    wordC = ecx;
    goto atA6DDE4;
atA6E460:
    word88 = edi;
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::fn_A6B9B0, game::exe::fn::script::fn_A6DDB0 + 0x6B8);
    ecx = memory<u32>(ebx + 0xC);
    wordC = ecx;
    goto atA6DDE4;
atA6E473:
    edi = edi >> 23;
    edi = edi << 4;
    eax = memory<u32>(edi + ecx + 8);
    edi += ecx;
    if (eax == 0) goto atA6E49D;
    if (eax != 1) goto atA6E48D;
    if (memory<u32>(edi) == 0) goto atA6E49D;
atA6E48D:
    eax = 0;
    memory<u32>(esi) = eax;
    memory<u32>(esi + 8) = 1;
    goto atA6DDE4;
atA6E49D:
    eax = 1;
    memory<u32>(esi) = eax;
    memory<u32>(esi + 8) = eax;
    goto atA6DDE4;
atA6E4AC:
    edi = edi >> 23;
    edi = edi << 4;
    eax = memory<u32>(edi + ecx + 8);
    edi += ecx;
    eax -= 4;
    if (eax == 0) goto atA6E53A;
    eax -= 1;
    if (eax == 0) goto atA6E51F;
    edx = word8;
    memory<u32>(ebx + 0x18) = edx;
    word88 = 0xCu;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::luaT_gettmbyobj, game::exe::fn::script::fn_A6DDB0 + 0x723);  // luaT_gettmbyobj
    if (memory<u32>(eax + 8) != 0) goto atA6E4E7;
    word88 = 0xCu;
    edx = game::exe::var::rdata::rdata_D583A0;
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::luaT_gettmbyobj, game::exe::fn::script::fn_A6DDB0 + 0x737);  // luaT_gettmbyobj
atA6E4E7:
    { const u32 left = memory<u32>(eax + 8), right = 6, result = u32(left - right); zero = result == 0; }
    edx = edi;
    if (!zero) goto atA6E508;
    word88 = eax;
    word8C = ebx;
    ecx = game::exe::var::rdata::rdata_D583A0;
    eax = esi;
    enter(c, entry - 0x8C, game::exe::fn::other::callTMres, game::exe::fn::script::fn_A6DDB0 + 0x74D);  // callTMres
    eax = memory<u32>(ebx + 0xC);
    wordC = eax;
    goto atA6DDE4;
atA6E508:
    word88 = game::exe::var::text::get_length_of;  // "get length of"
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::fn_A6B900, game::exe::fn::script::fn_A6DDB0 + 0x764);
    eax = memory<u32>(ebx + 0xC);
    wordC = eax;
    goto atA6DDE4;
atA6E51F:
    ecx = memory<u32>(edi);
    enter(c, entry - 0x84, game::exe::fn::script::luaH_getn, game::exe::fn::script::fn_A6DDB0 + 0x776);  // luaH_getn
    word2C = eax;
    fpu.push(part<s32>(word2C, 0));
    memory<u32>(esi + 8) = 3;
    memory<double>(esi) = fpu.pop();
    goto atA6DDE4;
atA6E53A:
    ecx = memory<u32>(edi);
    edx = memory<u32>(ecx + 0xC);
    fpu.push(memory<s32>(ecx + 0xC));
    if (s32(edx) >= 0) goto atA6E54C;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D57DA0));
atA6E54C:
    memory<double>(esi) = fpu.pop();
    memory<u32>(esi + 8) = 3;
    goto atA6DDE4;
atA6E55A:
    eax = word8;
    esi = edi;
    edi = edi >> 14;
    edi &= 0x1FFu;
    esi = esi >> 23;
    edx = edi;
    edx -= esi;
    word88 = edi;
    edx += 1;
    ecx = ebx;
    memory<u32>(ebx + 0x18) = eax;
    enter(c, entry - 0x88, game::exe::fn::script::luaV_concat, game::exe::fn::script::fn_A6DDB0 + 0x7CD);  // luaV_concat
    eax = memory<u32>(ebx + 0x10);
    ecx = memory<u32>(eax + 0x44);
    if (ecx < memory<u32>(eax + 0x40)) goto atA6E58F;
    ecx = ebx;
    enter(c, entry - 0x84, game::exe::fn::script::fn_A6CEE0, game::exe::fn::script::fn_A6DDB0 + 0x7DF);
atA6E58F:
    eax = memory<u32>(ebx + 0xC);
    ecx = word24;
    esi = esi << 4;
    edx = memory<u32>(esi + eax);
    esi += eax;
    memory<u32>(ecx + eax) = edx;
    edx = memory<u32>(esi + 4);
    memory<u32>(ecx + eax + 4) = edx;
    edx = memory<u32>(esi + 8);
    wordC = eax;
    memory<u32>(ecx + eax + 8) = edx;
    goto atA6DDE4;
atA6E5B6:
    edi = edi >> 14;
    eax = edx + edi * 4 - 0x7FFFC;
    word8 = eax;
    goto atA6DDE4;
atA6E5C8:
    eax = edi;
    eax = eax >> 23;
    if ((eax & 0x100u) == 0) goto atA6E5E1;
    eax &= 0xFFu;
    eax = eax << 4;
    eax += word10;
    goto atA6E5E6;
atA6E5E1:
    eax = eax << 4;
    eax += ecx;
atA6E5E6:
    edi = edi >> 14;
    if ((edi & 0x100u) == 0) goto atA6E5FF;
    edi &= 0xFFu;
    edi = edi << 4;
    edi += word10;
    goto atA6E60A;
atA6E5FF:
    edi &= 0x1FFu;
    edi = edi << 4;
    edi += ecx;
atA6E60A:
    memory<u32>(ebx + 0x18) = edx;
    ecx = memory<u32>(eax + 8);
    if (ecx != memory<u32>(edi + 8)) goto atA6E62D;
    word88 = edi;
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::luaV_equalval, game::exe::fn::script::fn_A6DDB0 + 0x86F);  // luaV_equalval
    if (eax == 0) goto atA6E62D;
    eax = 1;
    goto atA6E6DA;
atA6E62D:
    eax = 0;
    goto atA6E6DA;
atA6E634:
    eax = edi;
    eax = eax >> 14;
    { const u32 result = u32(eax & 0x100u); zero = result == 0; }
    memory<u32>(ebx + 0x18) = edx;
    if (zero) goto atA6E650;
    eax &= 0xFFu;
    eax = eax << 4;
    eax += word10;
    goto atA6E65A;
atA6E650:
    eax &= 0x1FFu;
    eax = eax << 4;
    eax += ecx;
atA6E65A:
    edi = edi >> 23;
    if ((edi & 0x100u) == 0) goto atA6E67D;
    edi &= 0xFFu;
    edi = edi << 4;
    edi += word10;
    word88 = eax;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::luaV_lessthan, game::exe::fn::script::fn_A6DDB0 + 0x8CB);  // luaV_lessthan
    goto atA6E6DA;
atA6E67D:
    edi = edi << 4;
    edi += ecx;
    word88 = eax;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::luaV_lessthan, game::exe::fn::script::fn_A6DDB0 + 0x8DC);  // luaV_lessthan
    goto atA6E6DA;
atA6E68E:
    eax = edi;
    eax = eax >> 14;
    { const u32 result = u32(eax & 0x100u); zero = result == 0; }
    memory<u32>(ebx + 0x18) = edx;
    if (zero) goto atA6E6AA;
    eax &= 0xFFu;
    eax = eax << 4;
    eax += word10;
    goto atA6E6B4;
atA6E6AA:
    eax &= 0x1FFu;
    eax = eax << 4;
    eax += ecx;
atA6E6B4:
    edi = edi >> 23;
    if ((edi & 0x100u) == 0) goto atA6E6CD;
    edi &= 0xFFu;
    edi = edi << 4;
    edi += word10;
    goto atA6E6D2;
atA6E6CD:
    edi = edi << 4;
    edi += ecx;
atA6E6D2:
    word88 = ebx;
    esi = eax;
    enter(c, entry - 0x88, game::exe::fn::other::lessequal, game::exe::fn::script::fn_A6DDB0 + 0x92A);  // lessequal
atA6E6DA:
    if (eax != word1C) goto atA6E6F1;
    eax = word8;
    edx = memory<u32>(eax);
    edx = edx >> 14;
    eax = eax + edx * 4 - 0x7FFFC;
    word8 = eax;
atA6E6F1:
    ecx = memory<u32>(ebx + 0xC);
    word8 += 4;
    wordC = ecx;
    goto atA6DDE4;
atA6E700:
    eax = memory<u32>(esi + 8);
    if (eax == 0) goto atA6E715;
    if (eax != 1) goto atA6E711;
    if (memory<u32>(esi) == 0) goto atA6E715;
atA6E711:
    eax = 0;
    goto atA6E71A;
atA6E715:
    eax = 1;
atA6E71A:
    edi = edi >> 14;
    edi &= 0x1FFu;
    if (eax == edi) goto atA6E738;
    eax = memory<u32>(edx);
    eax = eax >> 14;
    ecx = edx + eax * 4 - 0x7FFFC;
    word8 = ecx;
    edx = ecx;
atA6E738:
    edx += 4;
    word8 = edx;
    goto atA6DDE4;
atA6E743:
    eax = edi;
    eax = eax >> 23;
    eax = eax << 4;
    eax += ecx;
    ecx = memory<u32>(eax + 8);
    if (ecx == 0) goto atA6E762;
    if (ecx != 1) goto atA6E75E;
    if (memory<u32>(eax) == 0) goto atA6E762;
atA6E75E:
    ecx = 0;
    goto atA6E767;
atA6E762:
    ecx = 1;
atA6E767:
    edi = edi >> 14;
    edi &= 0x1FFu;
    if (ecx == edi) goto atA6E793;
    ecx = memory<u32>(eax);
    memory<u32>(esi) = ecx;
    ecx = memory<u32>(eax + 4);
    memory<u32>(esi + 4) = ecx;
    eax = memory<u32>(eax + 8);
    memory<u32>(esi + 8) = eax;
    ecx = memory<u32>(edx);
    ecx = ecx >> 14;
    edx = edx + ecx * 4 - 0x7FFFC;
    word8 = edx;
atA6E793:
    edx += 4;
    word8 = edx;
    goto atA6DDE4;
atA6E79E:
    eax = edi;
    edi = edi >> 14;
    edi &= 0x1FFu;
    eax = eax >> 23;
    edi -= 1;
    if (eax == 0) goto atA6E7BB;
    eax = eax << 4;
    eax += esi;
    memory<u32>(ebx + 8) = eax;
atA6E7BB:
    eax = word8;
    word88 = edi;
    edx = esi;
    ecx = ebx;
    memory<u32>(ebx + 0x18) = eax;
    enter(c, entry - 0x88, game::exe::fn::script::fn_A693B0, game::exe::fn::script::fn_A6DDB0 + 0xA1B);
    eax -= 0;
    if (eax == 0) goto atA6EC06;
    eax -= 1;
    if (eax != 0) goto atA6ECEE;
    if (s32(edi) < 0) goto atA6E7EA;
    ecx = memory<u32>(ebx + 0x14);
    edx = memory<u32>(ecx + 8);
    memory<u32>(ebx + 8) = edx;
atA6E7EA:
    eax = memory<u32>(ebx + 0xC);
    wordC = eax;
    goto atA6DDE4;
atA6E7F5:
    { const u32 old = edi; const u32 result = u32(edi >> 23); edi = result; zero = result == 0; }
    if (zero) goto atA6E802;
    edi = edi << 4;
    edi += esi;
    memory<u32>(ebx + 8) = edi;
atA6E802:
    ecx = word8;
    memory<u32>(ebx + 0x18) = ecx;
    word88 = 0xFFFFFFFFu;
    edx = esi;
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::fn_A693B0, game::exe::fn::script::fn_A6DDB0 + 0xA63);
    eax -= 0;
    if (eax == 0) goto atA6EC0F;
    eax -= 1;
    if (eax != 0) goto atA6ECEE;
    edx = memory<u32>(ebx + 0xC);
    wordC = edx;
    goto atA6DDE4;
atA6E830:
    fpu.push(memory<double>(esi + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], memory<double>(esi));
    fpu.push(memory<double>(esi + 0x10));
    fpu.push(0.0);
    std::swap(fpu[0], fpu[3]);
    { const double left = fpu[0], right = fpu[3]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu[2] = fpu[0]; fpu.drop();
    if (carry || zero) goto atA6E84F;
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
    if (!carry) goto atA6E859;
    goto atA6DDE2;
atA6E84F:
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry) goto atA6DDE2;
atA6E859:
    edi = edi >> 14;
    memory<double>(esi) = fpu[0];
    eax = edx + edi * 4 - 0x7FFFC;
    word8 = eax;
    eax = 3;
    memory<u32>(esi + 8) = eax;
    memory<double>(esi + 0x30) = fpu.pop();
    memory<u32>(esi + 0x38) = eax;
    goto atA6DDE4;
atA6E87B:
    memory<u32>(ebx + 0x18) = edx;
    eax = memory<u32>(esi + 8);
    { const u32 left = eax, right = 3, result = u32(left - right); zero = result == 0; }
    ecx = esi + 0x20;
    word18 = ecx;
    if (zero) goto atA6E8AE;
    if (eax != 4) goto atA6E8C9;
    ecx = memory<u32>(esi);
    ecx += 0x10u;
    edx = entry - 0x40;
    enter(c, entry - 0x84, game::exe::fn::script::luaO_str2d, game::exe::fn::script::fn_A6DDB0 + 0xAEE);  // luaO_str2d
    if (eax == 0) goto atA6E8C9;
    fpu.push(memory<double>(entry - 0x40));
    memory<u32>(esi + 8) = 3;
    memory<double>(esi) = fpu.pop();
atA6E8AE:
    if (memory<u32>(esi + 0x18) == 3) goto atA6E8D0;
    ecx = esi + 0x10;
    edx = ecx;
    enter(c, entry - 0x84, game::exe::fn::script::fn_A6D190, game::exe::fn::script::fn_A6DDB0 + 0xB0E);
    if (eax != 0) goto atA6E8D0;
    word88 = game::exe::var::text::for_limit_must_be_a_number;  // "'for' limit must be a number"
    goto atA6E8EC;
atA6E8C9:
    word88 = game::exe::var::text::for_initial_value_must_be_a_number;  // "'for' initial value must be a number"
    goto atA6E8EC;
atA6E8D0:
    edx = word18;
    if (memory<u32>(edx + 8) == 3) goto atA6E8F5;
    ecx = edx;
    enter(c, entry - 0x84, game::exe::fn::script::fn_A6D190, game::exe::fn::script::fn_A6DDB0 + 0xB30);
    { const u32 result = u32(eax); zero = result == 0; }
    word18 = eax;
    if (!zero) goto atA6E8F5;
    word88 = game::exe::var::text::for_step_must_be_a_number;  // "'for' step must be a number"
atA6E8EC:
    word8C = ebx;
    enter(c, entry - 0x8C, game::exe::fn::script::fn_A6B6D0, game::exe::fn::script::fn_A6DDB0 + 0xB42);
atA6E8F5:
    fpu.push(memory<double>(esi));
    eax = word18;
    fpu[0] = fpu.sub(fpu[0], memory<double>(eax));
    ecx = word8;
    edi = edi >> 14;
    edx = ecx + edi * 4 - 0x7FFFC;
    memory<double>(esi) = fpu.pop();
    memory<u32>(esi + 8) = 3;
    word8 = edx;
    goto atA6DDE4;
atA6E91A:
    eax = memory<u32>(esi + 0x20);
    memory<u32>(esi + 0x50) = eax;
    ecx = memory<u32>(esi + 0x24);
    memory<u32>(esi + 0x54) = ecx;
    eax = memory<u32>(esi + 0x28);
    edx = esi + 0x30;
    memory<u32>(edx + 0x28) = eax;
    ecx = memory<u32>(esi + 0x10);
    memory<u32>(edx + 0x10) = ecx;
    eax = memory<u32>(esi + 0x14);
    memory<u32>(edx + 0x14) = eax;
    ecx = memory<u32>(esi + 0x18);
    memory<u32>(edx + 0x18) = ecx;
    eax = memory<u32>(esi);
    memory<u32>(edx) = eax;
    ecx = memory<u32>(esi + 4);
    memory<u32>(edx + 4) = ecx;
    eax = memory<u32>(esi + 8);
    memory<u32>(edx + 8) = eax;
    eax = word8;
    ecx = edx + 0x30;
    edi = edi >> 14;
    memory<u32>(ebx + 8) = ecx;
    edi &= 0x1FFu;
    word88 = edi;
    ecx = ebx;
    memory<u32>(ebx + 0x18) = eax;
    enter(c, entry - 0x88, game::exe::fn::script::fn_A69580, game::exe::fn::script::fn_A6DDB0 + 0xBBE);
    edx = memory<u32>(ebx + 0x14);
    eax = memory<u32>(edx + 8);
    ecx = memory<u32>(ebx + 0xC);
    memory<u32>(ebx + 8) = eax;
    eax = word1C;
    eax += 3;
    eax = eax << 4;
    eax += ecx;
    { const u32 left = memory<u32>(eax + 8), right = 0, result = u32(left - right); zero = result == 0; }
    wordC = ecx;
    if (zero) goto atA6E9B1;
    ecx = memory<u32>(eax);
    memory<u32>(eax - 0x10) = ecx;
    edx = memory<u32>(eax + 4);
    memory<u32>(eax - 0xC) = edx;
    ecx = memory<u32>(eax + 8);
    memory<u32>(eax - 8) = ecx;
    eax = word8;
    edx = memory<u32>(eax);
    edx = edx >> 14;
    eax = eax + edx * 4 - 0x7FFFC;
    word8 = eax;
atA6E9B1:
    word8 += 4;
    goto atA6DDE4;
atA6E9BA:
    eax = edi;
    edi = edi >> 14;
    eax = eax >> 23;
    edi &= 0x1FFu;
    { const u32 result = u32(eax); zero = result == 0; }
    word1C = eax;
    if (!zero) goto atA6E9E6;
    eax = memory<u32>(ebx + 8);
    ecx = memory<u32>(ebx + 0x14);
    ecx = memory<u32>(ecx + 8);
    eax -= esi;
    eax = u32(s32(eax) >> 4);
    eax -= 1;
    word1C = eax;
    memory<u32>(ebx + 8) = ecx;
atA6E9E6:
    if (edi != 0) goto atA6E9F2;
    edi = memory<u32>(edx);
    edx += 4;
    word8 = edx;
atA6E9F2:
    if (memory<u32>(esi + 8) != 5) goto atA6DDE4;
    edx = memory<u32>(esi);
    edi = edi * 0x32u;
    ecx = edi + eax - 0x32;
    { const u32 left = ecx, right = memory<u32>(edx + 0x1C), result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word24 = edx;
    word18 = ecx;
    if (less || zero) goto atA6EA1B;
    word88 = ecx;
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::luaH_resizearray, game::exe::fn::script::fn_A6DDB0 + 0xC68);  // luaH_resizearray
    eax = word1C;
atA6EA1B:
    if (s32(eax) <= 0) goto atA6DDE4;
    edi = eax;
    edi = edi << 4;
    edi += esi;
    ebx = ebx;
atA6EA30:
    esi = word18;
    edx = word24;
    word88 = esi;
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::luaH_setnum, game::exe::fn::script::fn_A6DDB0 + 0xC8E);  // luaH_setnum
    edx = memory<u32>(edi);
    memory<u32>(eax) = edx;
    ecx = memory<u32>(edi + 4);
    memory<u32>(eax + 4) = ecx;
    edx = memory<u32>(edi + 8);
    esi -= 1;
    memory<u32>(eax + 8) = edx;
    { const u32 left = memory<u32>(edi + 8), right = 4, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word18 = esi;
    if (less) goto atA6EA72;
    eax = memory<u32>(edi);
    if ((memory<u8>(eax + 5) & 3) == 0) goto atA6EA72;
    edx = word24;
    if ((memory<u8>(edx + 5) & 4) == 0) goto atA6EA72;
    ecx = ebx;
    enter(c, entry - 0x84, game::exe::fn::script::luaC_barrierback, game::exe::fn::script::fn_A6DDB0 + 0xCC2);  // luaC_barrierback
atA6EA72:
    eax = word1C;
    eax -= 1;
    edi -= 0x10u;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    word1C = eax;
    if (!less && !zero) goto atA6EA30;
    goto atA6DDE4;
atA6EA87:
    edx = esi;
    ecx = ebx;
    enter(c, entry - 0x84, game::exe::fn::script::luaF_close, game::exe::fn::script::fn_A6DDB0 + 0xCE0);  // luaF_close
    goto atA6DDE4;
atA6EA95:
    eax = word14;
    ecx = memory<u32>(eax + 0x10);
    edx = memory<u32>(ecx + 0x10);
    eax = memory<u32>(eax + 0xC);
    edi = edi >> 14;
    edi = memory<u32>(edx + edi * 4);
    word2C = edi;
    edi = memory<u8>(edi + 0x48);
    word88 = eax;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x88, game::exe::fn::script::luaF_newLclosure, game::exe::fn::script::fn_A6DDB0 + 0xD08);  // luaF_newLclosure
    { const u32 result = u32(edi); zero = result == 0; less = s32(result) < 0; }
    ecx = word2C;
    word18 = eax;
    memory<u32>(eax + 0x10) = ecx;
    if (less || zero) goto atA6EB12;
    edx = eax;
    edx += 0x14u;
    word24 = edi;
    edi = word8;
    word1C = edx;
atA6EAD3:
    edx = memory<u32>(edi);
    eax = edx;
    setLow(eax, u8(eax) & 0x3Fu);
    edx = edx >> 23;
    if (u8(eax) != 4) goto atA6EAEE;
    ecx = word14;
    edx = memory<u32>(ecx + edx * 4 + 0x14);
    eax = word1C;
    memory<u32>(eax) = edx;
    goto atA6EB00;
atA6EAEE:
    edx = edx << 4;
    edx += wordC;
    ecx = ebx;
    enter(c, entry - 0x84, game::exe::fn::script::luaF_findupval, game::exe::fn::script::fn_A6DDB0 + 0xD4B);  // luaF_findupval
    ecx = word1C;
    memory<u32>(ecx) = eax;
atA6EB00:
    word1C += 4;
    edi += 4;
    { const u32 left = word24, right = 1, result = u32(left - right); word24 = result; zero = result == 0; }
    if (!zero) goto atA6EAD3;
    word8 = edi;
    goto atA6EB15;
atA6EB12:
    edi = word8;
atA6EB15:
    edx = word18;
    memory<u32>(esi) = edx;
    memory<u32>(esi + 8) = 6;
    eax = memory<u32>(ebx + 0x10);
    memory<u32>(ebx + 0x18) = edi;
    ecx = memory<u32>(eax + 0x44);
    if (ecx < memory<u32>(eax + 0x40)) goto atA6EB36;
    ecx = ebx;
    enter(c, entry - 0x84, game::exe::fn::script::fn_A6CEE0, game::exe::fn::script::fn_A6DDB0 + 0xD86);
atA6EB36:
    edx = memory<u32>(ebx + 0xC);
    wordC = edx;
    goto atA6DDE4;
atA6EB41:
    ecx = memory<u32>(ebx + 0x14);
    edx = word14;
    edx = memory<u32>(edx + 0x10);
    edx = memory<u8>(edx + 0x49);
    edi = edi >> 23;
    edi -= 1;
    eax = edi;
    edi = memory<u32>(ecx);
    edi -= memory<u32>(ecx + 4);
    word2C = eax;
    edi = u32(s32(edi) >> 4);
    edi -= edx;
    edi -= 1;
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    word18 = ecx;
    if (!zero) goto atA6EBAB;
    eax = word8;
    edx = memory<u32>(ebx + 0x1C);
    edx -= memory<u32>(ebx + 8);
    memory<u32>(ebx + 0x18) = eax;
    eax = edi;
    eax = eax << 4;
    { const u32 left = edx, right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word1C = eax;
    if (!less && !zero) goto atA6EB92;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x84, game::exe::fn::script::luaD_growstack, game::exe::fn::script::fn_A6DDB0 + 0xDDF);  // luaD_growstack
    ecx = word18;
atA6EB92:
    eax = memory<u32>(ebx + 0xC);
    edx = word24;
    esi = edx + eax;
    edx = word1C;
    edx += esi;
    wordC = eax;
    eax = edi;
    word2C = edi;
    memory<u32>(ebx + 8) = edx;
atA6EBAB:
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    word1C = 0;
    if (less || zero) goto atA6DDE4;
    edx = edi;
    edx = 0 - edx;
    edx = edx << 4;
    esi += 8;
    goto atA6EBC9;
atA6EBC6:
    ecx = word18;
atA6EBC9:
    if (s32(word1C) >= s32(edi)) goto atA6EBE8;
    eax = memory<u32>(ecx);
    ecx = memory<u32>(eax + edx);
    eax += edx;
    memory<u32>(esi - 8) = ecx;
    ecx = memory<u32>(eax + 4);
    memory<u32>(esi - 4) = ecx;
    eax = memory<u32>(eax + 8);
    memory<u32>(esi) = eax;
    eax = word2C;
    goto atA6EBEE;
atA6EBE8:
    memory<u32>(esi) = 0;
atA6EBEE:
    ecx = word1C;
    ecx += 1;
    edx += 0x10u;
    esi += 0x10u;
    { const u32 left = ecx, right = eax, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word1C = ecx;
    if (less) goto atA6EBC6;
    goto atA6DDE4;
atA6EC06:
    word20 += 1;
    goto atA6DDC0;
atA6EC0F:
    esi = memory<u32>(ebx + 0x14);
    ecx = memory<u32>(esi + 4);
    edi = memory<u32>(esi - 0x14);
    esi -= 0x18u;
    { const u32 left = memory<u32>(ebx + 0x68), right = 0, result = u32(left - right); zero = result == 0; }
    word24 = ecx;
    if (zero) goto atA6EC30;
    edx = memory<u32>(esi);
    ecx = ebx;
    enter(c, entry - 0x84, game::exe::fn::script::luaF_close, game::exe::fn::script::fn_A6DDB0 + 0xE7D);  // luaF_close
    ecx = word24;
atA6EC30:
    edx = memory<u32>(esi + 0x18);
    eax = memory<u32>(esi + 4);
    edx -= ecx;
    edx = u32(s32(edx) >> 4);
    edx = edx << 4;
    eax += edx;
    memory<u32>(esi) = eax;
    edx = 0;
    { const u32 left = ecx, right = memory<u32>(ebx + 8), result = u32(left - right); carry = left < right; }
    memory<u32>(ebx + 0xC) = eax;
    word2C = edx;
    if (!carry) goto atA6EC7C;
    eax = 0;
atA6EC51:
    edx = memory<u32>(ecx);
    memory<u32>(eax + edi) = edx;
    edx = memory<u32>(ecx + 4);
    memory<u32>(eax + edi + 4) = edx;
    ecx = memory<u32>(ecx + 8);
    edx = word2C;
    memory<u32>(eax + edi + 8) = ecx;
    ecx = word24;
    edx += 1;
    eax = edx;
    eax = eax << 4;
    ecx += eax;
    { const u32 left = ecx, right = memory<u32>(ebx + 8), result = u32(left - right); carry = left < right; }
    word2C = edx;
    if (carry) goto atA6EC51;
atA6EC7C:
    edx = edx << 4;
    eax = edx + edi;
    memory<u32>(ebx + 8) = eax;
    memory<u32>(esi + 8) = eax;
    edx = memory<u32>(ebx + 0x18);
    memory<u32>(esi + 0x14) += 1;
    memory<u32>(esi + 0xC) = edx;
    memory<u32>(ebx + 0x14) += u32(-24);
    goto atA6DDC0;
atA6EC9B:
    { const u32 old = edi; const u32 result = u32(edi >> 23); edi = result; zero = result == 0; }
    if (zero) goto atA6ECAA;
    edi = edi << 4;
    eax = edi + esi - 0x10;
    memory<u32>(ebx + 8) = eax;
atA6ECAA:
    if (memory<u32>(ebx + 0x68) == 0) goto atA6ECBA;
    edx = wordC;
    ecx = ebx;
    enter(c, entry - 0x84, game::exe::fn::script::luaF_close, game::exe::fn::script::fn_A6DDB0 + 0xF0A);  // luaF_close
atA6ECBA:
    ecx = word8;
    memory<u32>(ebx + 0x18) = ecx;
    edx = esi;
    ecx = ebx;
    enter(c, entry - 0x84, game::exe::fn::script::luaD_poscall, game::exe::fn::script::fn_A6DDB0 + 0xF19);  // luaD_poscall
    { const u32 left = word20, right = 1, result = u32(left - right); word20 = result; zero = result == 0; }
    if (zero) goto atA6ECEE;
    if (eax == 0) goto atA6DDC0;
    edx = memory<u32>(ebx + 0x14);
    eax = memory<u32>(edx + 8);
    memory<u32>(ebx + 8) = eax;
    goto atA6DDC0;
atA6ECE5:
    ecx = word8;
    ecx += u32(-4);
    memory<u32>(ebx + 0x18) = ecx;
atA6ECEE:
    edi = word84;
    esi = word80;
    ebx = word7C;
    ebp = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::fn_A6DDB0), "lanec_script", "sub_A6DDB0", enter_A6DDB0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A6DDB0 = &::game::xscripta6ddb0_lc1g::enter_A6DDB0; extern "C" void k3_00A6DDB0(x32::Cpu& c) { k3a_00A6DDB0(c); }   // K3 direct target (batch 6: adapter of this module)
