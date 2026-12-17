// xscenebc9890_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebc9890_lc1g_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscenebc9890_lc1g {
namespace {
// BC9890
// to be polished: plain form, because: switch without a limit
void enter_BC9890(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54);
    { const u32 result = u32(ecx); zero = result == 0; }
    word38 = edi;
    word8 = edx;
    word2C = ecx;
    if (zero) goto atBCAC21;
    edi = memory<u32>(ecx + 0x1C);
    if (edi == 0) goto atBCAC21;
    if (memory<u32>(ecx + 0xC) == 0) goto atBCAC21;
    if (memory<u32>(ecx) != 0) goto atBC98C8;
    if (memory<u32>(ecx + 4) != 0) goto atBCAC21;
atBC98C8:
    if (memory<u32>(edi) != 0xBu) goto atBC98D3;
    memory<u32>(edi) = 0xCu;
atBC98D3:
    eax = ecx;
    ecx = memory<u32>(eax + 0xC);
    word3C = ebx;
    ebx = memory<u32>(edi + 0x30);
    word1C = ecx;
    ecx = memory<u32>(eax + 0x10);
    word40 = ebp;
    ebp = memory<u32>(eax);
    eax = memory<u32>(eax + 4);
    word24 = ecx;
    word18 = ecx;
    ecx = memory<u32>(edi);
    { const u32 left = ecx, right = 0x1Cu, result = u32(left - right); carry = left < right; zero = result == 0; }
    word44 = esi;
    esi = memory<u32>(edi + 0x34);
    word34 = eax;
    word28 = ebx;
    word4 = eax;
    word10 = 0;
    if (!carry && !zero) goto atBCAAD9;
atBC9914:
    switch (ecx) {
    case 0: goto atBC991B;
    case 1: goto atBC9A61;
    case 2: goto atBC9AF2;
    case 3: goto atBC9B62;
    case 4: goto atBC9BC2;
    case 5: goto atBC9C2E;
    case 6: goto atBC9C8B;
    case 7: goto atBC9CEF;
    case 8: goto atBC9D53;
    case 9: goto atBC9DCD;
    case 10: goto atBC9E2C;
    case 11: goto atBC9E55;
    case 12: goto atBC9E60;
    case 13: goto atBC9F44;
    case 14: goto atBC9FB2;
    case 15: goto atBCA012;
    case 16: goto atBCA092;
    case 17: goto atBCA187;
    case 18: goto atBCA49A;
    case 19: goto atBCA68E;
    case 20: goto atBCA6E0;
    case 21: goto atBCA84A;
    case 22: goto atBCA8B9;
    case 23: goto atBCA975;
    case 24: goto atBCA9A0;
    case 25: goto atBCAA70;
    case 26: goto atBCAB1E;
    case 27: goto atBCAB28;
    case 28: goto atBCAB78;
    case 29: goto atBC9EC9;
    case 30: goto atBC9EDE;
    case 31: goto atBC9F0F;
    case 32: goto atBC9F24;
    default: x32::trap(c, game::exe::fn::scene::fn_BC9890 + 0x84); return;
    }
atBC991B:
    if (memory<u32>(edi + 8) != 0) goto atBC992C;
    memory<u32>(edi) = 0xCu;
    goto atBCAACE;
atBC992C:
    if (esi >= 0x10u) goto atBC9959;
atBC9931:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = 0x10u, result = u32(left - right); carry = left < right; }
    word34 = eax;
    word28 = ebx;
    if (carry) goto atBC9931;
atBC9959:
    eax = memory<u32>(edi + 8);
    if ((u8(eax) & 2) == 0) goto atBC99A8;
    if (ebx != 0x8B1Fu) goto atBC99A8;
    word48 = 0;
    edx = 0;
    ecx = 0;
    enter(c, entry - 0x48, game::exe::fn::scene::fn_BCDDF0, game::exe::fn::scene::fn_BC9890 + 0xE3);
    memory<u32>(edi + 0x14) = eax;
    part<u8>(word20, 0) = u8(0x1Fu);
    part<u8>(word20, 1) = u8(0x8Bu);
    ecx = memory<u32>(edi + 0x14);
    word48 = 2;
    edx = entry - 0x20;
    enter(c, entry - 0x48, game::exe::fn::scene::fn_BCDDF0, game::exe::fn::scene::fn_BC9890 + 0xFE);
    ebx = 0;
    memory<u32>(edi + 0x14) = eax;
    eax = word34;
    word28 = ebx;
    esi = 0;
    memory<u32>(edi) = 1;
    goto atBCAACE;
atBC99A8:
    { const u8 result = u8(u8(eax) & 1); zero = result == 0; }
    memory<u32>(edi + 0x10) = 0;
    if (zero) goto atBC9A4D;
    eax = u8(ebx);
    eax = eax << 8;
    ecx = ebx;
    ecx = ecx >> 8;
    eax += ecx;
    edx = 0;
    ecx = 0x1Fu;
    { const u64 number = wide(eax, edx); const u32 by = ecx; eax = u32(number / by); edx = u32(number % by); }
    if (edx != 0) goto atBC9A4D;
    edx = ebx;
    setLow(edx, u8(edx) & 0xFu);
    if (u8(edx) == 8) goto atBC99EF;
    eax = word2C;
    memory<u32>(eax + 0x18) = game::exe::var::text::unknown_compression_method;  // "unknown compression method"
    eax = word34;
    goto atBCAAC8;
atBC99EF:
    ebx = ebx >> 4;
    ecx = ebx;
    ecx &= 0xFu;
    ecx += 8;
    esi -= 4;
    { const u32 left = ecx, right = memory<u32>(edi + 0x1C), result = u32(left - right); carry = left < right; zero = result == 0; }
    word28 = ebx;
    if (carry || zero) goto atBC9A1A;
    edx = word2C;
    eax = word34;
    memory<u32>(edx + 0x18) = game::exe::var::text::invalid_window_size;  // "invalid window size"
    goto atBCAAC8;
atBC9A1A:
    word48 = 0;
    edx = 0;
    ecx = 0;
    enter(c, entry - 0x48, game::exe::fn::scene::adler32, game::exe::fn::scene::fn_BC9890 + 0x195);  // adler32
    ecx = word2C;
    ebx = ebx >> 8;
    ebx = ~ebx;
    ebx &= 2;
    ebx |= 9;
    memory<u32>(edi + 0x14) = eax;
    memory<u32>(ecx + 0x30) = eax;
    eax = word34;
    memory<u32>(edi) = ebx;
    ebx = 0;
    word28 = ebx;
    esi = 0;
    goto atBCAACE;
atBC9A4D:
    edx = word2C;
    eax = word34;
    memory<u32>(edx + 0x18) = game::exe::var::text::incorrect_header_check;  // "incorrect header check"
    goto atBCAAC8;
atBC9A61:
    if (esi >= 0x10u) goto atBC9A8E;
atBC9A66:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = 0x10u, result = u32(left - right); carry = left < right; }
    word34 = eax;
    word28 = ebx;
    if (carry) goto atBC9A66;
atBC9A8E:
    { const u8 left = u8(ebx), right = 8, result = u8(left - right); zero = result == 0; }
    memory<u32>(edi + 0x10) = ebx;
    if (zero) goto atBC9AA6;
    ecx = word2C;
    memory<u32>(ecx + 0x18) = game::exe::var::text::unknown_compression_method;  // "unknown compression method"
    goto atBCAAC8;
atBC9AA6:
    if ((ebx & 0xE000u) == 0) goto atBC9ABE;
    edx = word2C;
    memory<u32>(edx + 0x18) = game::exe::var::text::unknown_header_flags_set;  // "unknown header flags set"
    goto atBCAAC8;
atBC9ABE:
    if ((ebx & 0x200u) == 0) goto atBC9AE6;
    part<u8>(word20, 0) = u8(u8(ebx));
    ebx = ebx >> 8;
    part<u8>(word20, 1) = u8(u8(ebx));
    ecx = memory<u32>(edi + 0x14);
    word48 = 2;
    edx = entry - 0x20;
    enter(c, entry - 0x48, game::exe::fn::scene::fn_BCDDF0, game::exe::fn::scene::fn_BC9890 + 0x24F);
    memory<u32>(edi + 0x14) = eax;
    eax = word34;
atBC9AE6:
    ebx = 0;
    esi = 0;
    memory<u32>(edi) = 2;
    goto atBC9AF7;
atBC9AF2:
    if (esi >= 0x20u) goto atBC9B1B;
atBC9AF7:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = 0x20u, result = u32(left - right); carry = left < right; }
    word34 = eax;
    if (carry) goto atBC9AF7;
atBC9B1B:
    if ((memory<u32>(edi + 0x10) & 0x200u) == 0) goto atBC9B56;
    part<u8>(word20, 0) = u8(u8(ebx));
    eax = ebx;
    ecx = ebx;
    ecx = ecx >> 16;
    eax = eax >> 8;
    ebx = ebx >> 24;
    part<u8>(word20, 1) = u8(u8(eax));
    part<u8>(word20, 2) = u8(u8(ecx));
    part<u8>(word20, 3) = u8(u8(ebx));
    ecx = memory<u32>(edi + 0x14);
    word48 = 4;
    edx = entry - 0x20;
    enter(c, entry - 0x48, game::exe::fn::scene::fn_BCDDF0, game::exe::fn::scene::fn_BC9890 + 0x2BF);
    memory<u32>(edi + 0x14) = eax;
    eax = word34;
atBC9B56:
    ebx = 0;
    esi = 0;
    memory<u32>(edi) = 3;
    goto atBC9B67;
atBC9B62:
    if (esi >= 0x10u) goto atBC9B8B;
atBC9B67:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = 0x10u, result = u32(left - right); carry = left < right; }
    word34 = eax;
    if (carry) goto atBC9B67;
atBC9B8B:
    if ((memory<u32>(edi + 0x10) & 0x200u) == 0) goto atBC9BB4;
    part<u8>(word20, 0) = u8(u8(ebx));
    ebx = ebx >> 8;
    part<u8>(word20, 1) = u8(u8(ebx));
    ecx = memory<u32>(edi + 0x14);
    word48 = 2;
    edx = entry - 0x20;
    enter(c, entry - 0x48, game::exe::fn::scene::fn_BCDDF0, game::exe::fn::scene::fn_BC9890 + 0x31D);
    memory<u32>(edi + 0x14) = eax;
    eax = word34;
atBC9BB4:
    ebx = 0;
    word28 = ebx;
    esi = 0;
    memory<u32>(edi) = 4;
atBC9BC2:
    if ((memory<u32>(edi + 0x10) & 0x400u) == 0) goto atBC9C28;
    if (esi >= 0x10u) goto atBC9BF4;
atBC9BD0:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = 0x10u, result = u32(left - right); carry = left < right; }
    word34 = eax;
    if (carry) goto atBC9BD0;
atBC9BF4:
    { const u32 result = u32(memory<u32>(edi + 0x10) & 0x200u); zero = result == 0; }
    memory<u32>(edi + 0x38) = ebx;
    if (zero) goto atBC9C20;
    part<u8>(word20, 0) = u8(u8(ebx));
    ebx = ebx >> 8;
    part<u8>(word20, 1) = u8(u8(ebx));
    ecx = memory<u32>(edi + 0x14);
    word48 = 2;
    edx = entry - 0x20;
    enter(c, entry - 0x48, game::exe::fn::scene::fn_BCDDF0, game::exe::fn::scene::fn_BC9890 + 0x389);
    memory<u32>(edi + 0x14) = eax;
    eax = word34;
atBC9C20:
    ebx = 0;
    word28 = ebx;
    esi = 0;
atBC9C28:
    memory<u32>(edi) = 5;
atBC9C2E:
    edx = memory<u32>(edi + 0x10);
    if ((edx & 0x400u) == 0) goto atBC9C85;
    ecx = memory<u32>(edi + 0x38);
    { const u32 left = ecx, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    word30 = ecx;
    if (carry || zero) goto atBC9C4A;
    ecx = eax;
    word30 = eax;
atBC9C4A:
    if (ecx == 0) goto atBC9C7B;
    if ((edx & 0x200u) == 0) goto atBC9C70;
    eax = word30;
    ecx = memory<u32>(edi + 0x14);
    word48 = eax;
    edx = ebp;
    enter(c, entry - 0x48, game::exe::fn::scene::fn_BCDDF0, game::exe::fn::scene::fn_BC9890 + 0x3D5);
    ecx = word30;
    memory<u32>(edi + 0x14) = eax;
    eax = word34;
atBC9C70:
    eax -= ecx;
    ebp += ecx;
    memory<u32>(edi + 0x38) -= ecx;
    word34 = eax;
atBC9C7B:
    if (memory<u32>(edi + 0x38) != 0) goto atBCAB30;
atBC9C85:
    memory<u32>(edi) = 6;
atBC9C8B:
    if ((memory<u32>(edi + 0x10) & 0x800u) == 0) goto atBC9CE9;
    if (eax == 0) goto atBCAB30;
    ecx = 0;
    edi = edi;
atBC9CA0:
    edx = memory<u8>(ecx + ebp);
    ecx += 1;
    { const u32 result = u32(edx); zero = result == 0; }
    word14 = edx;
    if (zero) goto atBC9CB3;
    if (ecx < eax) goto atBC9CA0;
atBC9CB3:
    { const u32 result = u32(memory<u32>(edi + 0x10) & 0x2000u); zero = result == 0; }
    word30 = ecx;
    if (zero) goto atBC9CD6;
    word48 = ecx;
    ecx = memory<u32>(edi + 0x14);
    edx = ebp;
    enter(c, entry - 0x48, game::exe::fn::scene::fn_BCDDF0, game::exe::fn::scene::fn_BC9890 + 0x43B);
    ecx = word30;
    memory<u32>(edi + 0x14) = eax;
    eax = word34;
atBC9CD6:
    eax -= ecx;
    ebp += ecx;
    { const u32 left = word14, right = 0, result = u32(left - right); zero = result == 0; }
    word34 = eax;
    if (!zero) goto atBCAB30;
atBC9CE9:
    memory<u32>(edi) = 7;
atBC9CEF:
    if ((memory<u32>(edi + 0x10) & 0x1000u) == 0) goto atBC9D4D;
    if (eax == 0) goto atBCAB30;
    ecx = 0;
atBC9D02:
    edx = memory<u8>(ecx + ebp);
    ecx += 1;
    { const u32 result = u32(edx); zero = result == 0; }
    word14 = edx;
    if (zero) goto atBC9D15;
    if (ecx < eax) goto atBC9D02;
atBC9D15:
    { const u32 result = u32(memory<u32>(edi + 0x10) & 0x2000u); zero = result == 0; }
    word30 = ecx;
    if (zero) goto atBC9D3A;
    edx = ecx;
    ecx = memory<u32>(edi + 0x14);
    word48 = edx;
    edx = ebp;
    enter(c, entry - 0x48, game::exe::fn::scene::fn_BCDDF0, game::exe::fn::scene::fn_BC9890 + 0x49F);
    ecx = word30;
    memory<u32>(edi + 0x14) = eax;
    eax = word34;
atBC9D3A:
    eax -= ecx;
    ebp += ecx;
    { const u32 left = word14, right = 0, result = u32(left - right); zero = result == 0; }
    word34 = eax;
    if (!zero) goto atBCAB30;
atBC9D4D:
    memory<u32>(edi) = 8;
atBC9D53:
    if ((memory<u32>(edi + 0x10) & 0x200u) == 0) goto atBC9DA9;
    if (esi >= 0x10u) goto atBC9D89;
atBC9D61:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = 0x10u, result = u32(left - right); carry = left < right; }
    word34 = eax;
    word28 = ebx;
    if (carry) goto atBC9D61;
atBC9D89:
    ecx = memory<u16>(edi + 0x14);
    if (ebx == ecx) goto atBC9DA1;
    edx = word2C;
    memory<u32>(edx + 0x18) = game::exe::var::text::header_crc_mismatch;  // "header crc mismatch"
    goto atBCAAC8;
atBC9DA1:
    ebx = 0;
    word28 = ebx;
    esi = 0;
atBC9DA9:
    word48 = 0;
    edx = 0;
    ecx = 0;
    enter(c, entry - 0x48, game::exe::fn::scene::fn_BCDDF0, game::exe::fn::scene::fn_BC9890 + 0x524);
    ecx = word2C;
    memory<u32>(edi + 0x14) = eax;
    memory<u32>(ecx + 0x30) = eax;
    eax = word34;
    memory<u32>(edi) = 0xBu;
    goto atBCAACE;
atBC9DCD:
    if (esi >= 0x20u) goto atBC9DFA;
atBC9DD2:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = 0x20u, result = u32(left - right); carry = left < right; }
    word34 = eax;
    word28 = ebx;
    if (carry) goto atBC9DD2;
atBC9DFA:
    edx = 0;
    setHigh(edx, part<u8>(word28, 2));
    eax = ebx;
    eax &= 0xFF00u;
    ecx = ebx;
    ecx = ecx << 16;
    eax += ecx;
    ecx = word2C;
    eax = eax << 8;
    ebx = ebx >> 24;
    eax += edx;
    eax += ebx;
    memory<u32>(edi + 0x14) = eax;
    memory<u32>(ecx + 0x30) = eax;
    ebx = 0;
    esi = 0;
    memory<u32>(edi) = 0xAu;
atBC9E2C:
    if (memory<u32>(edi + 0xC) == 0) goto atBCAAE6;
    word48 = 0;
    edx = 0;
    ecx = 0;
    enter(c, entry - 0x48, game::exe::fn::scene::adler32, game::exe::fn::scene::fn_BC9890 + 0x5B1);  // adler32
    edx = word2C;
    memory<u32>(edi + 0x14) = eax;
    memory<u32>(edx + 0x30) = eax;
    eax = word34;
    memory<u32>(edi) = 0xBu;
atBC9E55:
    if (word8 == 5) goto atBCAB30;
atBC9E60:
    if (memory<u32>(edi + 4) == 0) goto atBC9E7E;
    ecx = esi;
    ecx &= 7;
    ebx = ebx >> (ecx & 31);
    esi -= ecx;
    memory<u32>(edi) = 0x18u;
    word28 = ebx;
    goto atBCAACE;
atBC9E7E:
    if (esi >= 3) goto atBC9EA7;
atBC9E83:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = 3, result = u32(left - right); carry = left < right; }
    word34 = eax;
    if (carry) goto atBC9E83;
atBC9EA7:
    ecx = ebx;
    ecx &= 1;
    ebx = ebx >> 1;
    memory<u32>(edi + 4) = ecx;
    ecx = ebx;
    ecx &= 3;
    esi -= 1;
    if (ecx > 3) goto atBC9F35;
    switch (ecx) {
    case 0: goto atBC9EC9;
    case 1: goto atBC9EDE;
    case 2: goto atBC9F0F;
    case 3: goto atBC9F24;
    default: x32::trap(c, game::exe::fn::scene::fn_BC9890 + 0x632); return;
    }
atBC9EC9:
    ebx = ebx >> 2;
    memory<u32>(edi) = 0xDu;
    word28 = ebx;
    esi -= 2;
    goto atBCAACE;
atBC9EDE:
    ebx = ebx >> 2;
    memory<u32>(edi + 0x44) = game::exe::var::rdata::rdata_D64AC8;
    memory<u32>(edi + 0x4C) = 9;
    memory<u32>(edi + 0x48) = game::exe::var::rdata::rdata_D652C8;
    memory<u32>(edi + 0x50) = 5;
    memory<u32>(edi) = 0x12u;
    word28 = ebx;
    esi -= 2;
    goto atBCAACE;
atBC9F0F:
    ebx = ebx >> 2;
    memory<u32>(edi) = 0xFu;
    word28 = ebx;
    esi -= 2;
    goto atBCAACE;
atBC9F24:
    edx = word2C;
    memory<u32>(edx + 0x18) = game::exe::var::text::invalid_block_type;  // "invalid block type"
    memory<u32>(edi) = 0x1Bu;
atBC9F35:
    ebx = ebx >> 2;
    word28 = ebx;
    esi -= 2;
    goto atBCAACE;
atBC9F44:
    ecx = esi;
    ecx &= 7;
    ebx = ebx >> (ecx & 31);
    esi -= ecx;
    { const u32 left = esi, right = 0x20u, result = u32(left - right); carry = left < right; }
    word28 = ebx;
    if (!carry) goto atBC9F7E;
atBC9F56:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = 0x20u, result = u32(left - right); carry = left < right; }
    word34 = eax;
    word28 = ebx;
    if (carry) goto atBC9F56;
atBC9F7E:
    edx = ebx;
    ecx = ebx;
    edx = ~edx;
    ecx &= 0xFFFFu;
    edx = edx >> 16;
    if (ecx == edx) goto atBC9FA1;
    ecx = word2C;
    memory<u32>(ecx + 0x18) = game::exe::var::text::invalid_stored_block_lengths;  // "invalid stored block lengths"
    goto atBCAAC8;
atBC9FA1:
    ebx = 0;
    memory<u32>(edi + 0x38) = ecx;
    word28 = ebx;
    esi = 0;
    memory<u32>(edi) = 0xEu;
atBC9FB2:
    ecx = memory<u32>(edi + 0x38);
    { const u32 result = u32(ecx); zero = result == 0; }
    word30 = ecx;
    if (zero) goto atBCA662;
    if (ecx <= eax) goto atBC9FCB;
    ecx = eax;
    word30 = eax;
atBC9FCB:
    edx = word24;
    if (ecx <= edx) goto atBC9FD9;
    ecx = edx;
    word30 = ecx;
atBC9FD9:
    if (ecx == 0) goto atBCAB30;
    edx = word30;
    eax = word1C;
    word48 = edx;
    word4C = ebp;
    word50 = eax;
    enter(c, entry - 0x50, game::exe::fn::other::memcpy, game::exe::fn::scene::fn_BC9890 + 0x761);  // _memcpy
    eax = word30;
    word34 -= eax;
    word24 -= eax;
    word1C += eax;
    ebp += eax;
    memory<u32>(edi + 0x38) -= eax;
    eax = word34;
    goto atBCAACE;
atBCA012:
    if (esi >= 0xEu) goto atBCA03B;
atBCA017:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = 0xEu, result = u32(left - right); carry = left < right; }
    word34 = eax;
    if (carry) goto atBCA017;
atBCA03B:
    ecx = ebx;
    ecx &= 0x1Fu;
    ebx = ebx >> 5;
    ecx += 0x101u;
    edx = ebx;
    memory<u32>(edi + 0x58) = ecx;
    ebx = ebx >> 5;
    ecx = ebx;
    edx &= 0x1Fu;
    ecx &= 0xFu;
    edx += 1;
    ecx += 4;
    ebx = ebx >> 4;
    esi -= 0xEu;
    { const u32 left = memory<u32>(edi + 0x58), right = 0x11Eu, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(edi + 0x5C) = edx;
    memory<u32>(edi + 0x54) = ecx;
    word28 = ebx;
    if (!carry && !zero) goto atBCA166;
    if (edx > 0x1Eu) goto atBCA166;
    memory<u32>(edi + 0x60) = 0;
    memory<u32>(edi) = 0x10u;
atBCA092:
    ecx = memory<u32>(edi + 0x60);
    if (ecx >= memory<u32>(edi + 0x54)) goto atBCA0F5;
    ebx = ebx;
atBCA0A0:
    if (esi >= 3) goto atBCA0C9;
atBCA0A5:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = 3, result = u32(left - right); carry = left < right; }
    word34 = eax;
    if (carry) goto atBCA0A5;
atBCA0C9:
    edx = memory<u32>(edi + 0x60);
    edx = memory<u16>(edx * 2 + game::exe::var::rdata::rdata_D65348);
    ecx = u8(ebx);
    ecx &= 7;
    memory<u16>(edi + edx * 2 + 0x68) = u16(u16(ecx));
    memory<u32>(edi + 0x60) += 1;
    ecx = memory<u32>(edi + 0x60);
    ebx = ebx >> 3;
    esi -= 3;
    { const u32 left = ecx, right = memory<u32>(edi + 0x54), result = u32(left - right); carry = left < right; }
    word28 = ebx;
    if (carry) goto atBCA0A0;
atBCA0F5:
    eax = 0x13u;
    if (memory<u32>(edi + 0x60) >= eax) goto atBCA11E;
    ecx = 1;
atBCA104:
    edx = memory<u32>(edi + 0x60);
    edx = memory<u16>(edx * 2 + game::exe::var::rdata::rdata_D65348);
    memory<u16>(edi + edx * 2 + 0x68) = u16(0);
    memory<u32>(edi + 0x60) += ecx;
    if (memory<u32>(edi + 0x60) < eax) goto atBCA104;
atBCA11E:
    eax = edi + 0x528;
    ecx = edi + 0x64;
    memory<u32>(ecx) = eax;
    edx = edi + 0x2E8;
    word48 = edx;
    memory<u32>(edi + 0x44) = eax;
    eax = edi + 0x4C;
    word4C = eax;
    word50 = ecx;
    word54 = 0x13u;
    edx = edi + 0x68;
    ecx = 0;
    memory<u32>(eax) = 7;
    enter(c, entry - 0x54, game::exe::fn::scene::fn_BCD290, game::exe::fn::scene::fn_BC9890 + 0x8BA);
    { const u32 result = u32(eax); zero = result == 0; }
    word10 = eax;
    if (zero) goto atBCA176;
    eax = word2C;
    memory<u32>(eax + 0x18) = game::exe::var::text::invalid_code_lengths_set;  // "invalid code lengths set"
    eax = word34;
    goto atBCAAC8;
atBCA166:
    edx = word2C;
    memory<u32>(edx + 0x18) = game::exe::var::text::too_many_length_or_distance_symbols;  // "too many length or distance symbols"
    goto atBCAAC8;
atBCA176:
    eax = word34;
    memory<u32>(edi + 0x60) = 0;
    memory<u32>(edi) = 0x11u;
atBCA187:
    ecx = memory<u32>(edi + 0x5C);
    ecx += memory<u32>(edi + 0x58);
    if (memory<u32>(edi + 0x60) >= ecx) goto atBCA3F7;
atBCA196:
    ecx = memory<u32>(edi + 0x4C);
    edx = 1;
    edx = edx << (ecx & 31);
    ecx = memory<u32>(edi + 0x44);
    edx -= 1;
    edx &= ebx;
    ecx = memory<u32>(ecx + edx * 4);
    edx = ecx;
    edx = edx >> 8;
    edx = u8(edx);
    { const u32 left = edx, right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    word30 = ecx;
    if (carry || zero) goto atBCA204;
    goto atBCA1C0;
atBCA1C0:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    ecx = memory<u32>(edi + 0x4C);
    eax -= 1;
    esi += 8;
    ebx += edx;
    edx = 1;
    edx = edx << (ecx & 31);
    ecx = memory<u32>(edi + 0x44);
    ebp += 1;
    word34 = eax;
    edx -= 1;
    edx &= ebx;
    ecx = memory<u32>(ecx + edx * 4);
    edx = ecx;
    edx = edx >> 8;
    edx = u8(edx);
    { const u32 left = edx, right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    word30 = ecx;
    if (!carry && !zero) goto atBCA1C0;
atBCA204:
    edx = ecx;
    edx = edx >> 16;
    if (edx >= 0x10u) goto atBCA26B;
    edx = ecx;
    edx = edx >> 8;
    edx = u8(edx);
    if (esi >= edx) goto atBCA24A;
    ebx = ebx;
atBCA220:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    ecx = word30;
    eax -= 1;
    esi += 8;
    ebx += edx;
    edx = high(ecx);
    ebp += 1;
    { const u32 left = esi, right = edx, result = u32(left - right); carry = left < right; }
    word34 = eax;
    if (carry) goto atBCA220;
atBCA24A:
    setWord(edx, part<u16>(word30, 2));
    ecx = high(ecx);
    ebx = ebx >> (ecx & 31);
    esi -= ecx;
    ecx = memory<u32>(edi + 0x60);
    memory<u16>(edi + ecx * 2 + 0x68) = u16(u16(edx));
    memory<u32>(edi + 0x60) += 1;
    word28 = ebx;
    goto atBCA3C8;
atBCA26B:
    setWord(edx, part<u16>(word30, 2));
    { const u16 left = u16(edx), right = 0x10u, result = u16(left - right); zero = result == 0; }
    ecx = high(ecx);
    word14 = ecx;
    if (!zero) goto atBCA2E5;
    edx = ecx + 2;
    if (esi >= edx) goto atBCA2B2;
atBCA288:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    ecx = word14;
    eax -= 1;
    esi += 8;
    ebx += edx;
    edx = ecx + 2;
    ebp += 1;
    { const u32 left = esi, right = edx, result = u32(left - right); carry = left < right; }
    word34 = eax;
    if (carry) goto atBCA288;
atBCA2B2:
    ebx = ebx >> (ecx & 31);
    esi -= ecx;
    ecx = memory<u32>(edi + 0x60);
    { const u32 result = u32(ecx); zero = result == 0; }
    word28 = ebx;
    if (zero) goto atBCA3D9;
    ecx = memory<u16>(edi + ecx * 2 + 0x66);
    word14 = ecx;
    ecx = ebx;
    ecx &= 3;
    ecx += 3;
    ebx = ebx >> 2;
    word30 = ecx;
    esi -= 2;
    goto atBCA390;
atBCA2E5:
    if (u16(edx) != 0x11u) goto atBCA334;
    edx = ecx + 3;
    if (esi >= edx) goto atBCA31C;
atBCA2F2:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    ecx = word14;
    eax -= 1;
    esi += 8;
    ebx += edx;
    edx = ecx + 3;
    ebp += 1;
    { const u32 left = esi, right = edx, result = u32(left - right); carry = left < right; }
    word34 = eax;
    if (carry) goto atBCA2F2;
atBCA31C:
    ebx = ebx >> (ecx & 31);
    edx = ebx;
    edx &= 7;
    edx += 3;
    word30 = edx;
    ebx = ebx >> 3;
    edx = u32(-3);
    goto atBCA380;
atBCA334:
    edx = ecx + 7;
    if (esi >= edx) goto atBCA36A;
    goto atBCA340;
atBCA340:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    ecx = word14;
    eax -= 1;
    esi += 8;
    ebx += edx;
    edx = ecx + 7;
    ebp += 1;
    { const u32 left = esi, right = edx, result = u32(left - right); carry = left < right; }
    word34 = eax;
    if (carry) goto atBCA340;
atBCA36A:
    ebx = ebx >> (ecx & 31);
    edx = ebx;
    edx &= 0x7Fu;
    edx += 0xBu;
    word30 = edx;
    ebx = ebx >> 7;
    edx = u32(-7);
atBCA380:
    edx -= ecx;
    ecx = word30;
    esi += edx;
    word14 = 0;
atBCA390:
    edx = memory<u32>(edi + 0x60);
    edx += ecx;
    ecx = memory<u32>(edi + 0x5C);
    ecx += memory<u32>(edi + 0x58);
    word28 = ebx;
    if (edx > ecx) goto atBCA3E6;
    if (word30 == 0) goto atBCA3C8;
    ecx = word14;
    edi = edi;
atBCA3B0:
    edx = memory<u32>(edi + 0x60);
    word30 -= 1;
    memory<u16>(edi + edx * 2 + 0x68) = u16(u16(ecx));
    memory<u32>(edi + 0x60) += 1;
    if (word30 != 0) goto atBCA3B0;
atBCA3C8:
    ecx = memory<u32>(edi + 0x5C);
    ecx += memory<u32>(edi + 0x58);
    if (memory<u32>(edi + 0x60) < ecx) goto atBCA196;
    goto atBCA3F7;
atBCA3D9:
    edx = word2C;
    memory<u32>(edx + 0x18) = game::exe::var::text::invalid_bit_length_repeat;  // "invalid bit length repeat"
    goto atBCA3F1;
atBCA3E6:
    eax = word2C;
    memory<u32>(eax + 0x18) = game::exe::var::text::invalid_bit_length_repeat;  // "invalid bit length repeat"
atBCA3F1:
    memory<u32>(edi) = 0x1Bu;
atBCA3F7:
    eax = edi + 0x528;
    ecx = edi + 0x64;
    memory<u32>(ecx) = eax;
    edx = edi + 0x2E8;
    word48 = edx;
    memory<u32>(edi + 0x44) = eax;
    eax = edi + 0x4C;
    word4C = eax;
    word50 = ecx;
    ecx = memory<u32>(edi + 0x58);
    word54 = ecx;
    edx = edi + 0x68;
    ecx = 1;
    memory<u32>(eax) = 9;
    enter(c, entry - 0x54, game::exe::fn::scene::fn_BCD290, game::exe::fn::scene::fn_BC9890 + 0xB98);
    { const u32 result = u32(eax); zero = result == 0; }
    word10 = eax;
    if (zero) goto atBCA444;
    edx = word2C;
    eax = word34;
    memory<u32>(edx + 0x18) = game::exe::var::text::invalid_literal_lengths_set;  // "invalid literal/lengths set"
    goto atBCAAC8;
atBCA444:
    eax = memory<u32>(edi + 0x64);
    ecx = edi + 0x64;
    edx = edi + 0x2E8;
    word48 = edx;
    edx = memory<u32>(edi + 0x58);
    memory<u32>(edi + 0x48) = eax;
    eax = edi + 0x50;
    word4C = eax;
    word50 = ecx;
    ecx = memory<u32>(edi + 0x5C);
    word54 = ecx;
    edx = edi + edx * 2 + 0x68;
    ecx = 2;
    memory<u32>(eax) = 6;
    enter(c, entry - 0x54, game::exe::fn::scene::fn_BCD290, game::exe::fn::scene::fn_BC9890 + 0xBE4);
    { const u32 result = u32(eax); zero = result == 0; }
    word10 = eax;
    if (zero) goto atBCA490;
    eax = word2C;
    memory<u32>(eax + 0x18) = game::exe::var::text::invalid_distances_set;  // "invalid distances set"
    eax = word34;
    goto atBCAAC8;
atBCA490:
    eax = word34;
    memory<u32>(edi) = 0x12u;
atBCA49A:
    if (eax < 6) goto atBCA4FD;
    if (word24 < 0x102u) goto atBCA4FD;
    ecx = word2C;
    edx = word1C;
    eax = word24;
    memory<u32>(ecx + 0xC) = edx;
    edx = word34;
    memory<u32>(ecx + 4) = edx;
    edx = word18;
    memory<u32>(ecx + 0x10) = eax;
    memory<u32>(ecx) = ebp;
    memory<u32>(edi + 0x30) = ebx;
    memory<u32>(edi + 0x34) = esi;
    enter(c, entry - 0x44, game::exe::fn::scene::fn_BCCDD0, game::exe::fn::scene::fn_BC9890 + 0xC43);
    eax = word2C;
    ecx = memory<u32>(eax + 0xC);
    edx = memory<u32>(eax + 0x10);
    ebp = memory<u32>(eax);
    eax = memory<u32>(eax + 4);
    ebx = memory<u32>(edi + 0x30);
    esi = memory<u32>(edi + 0x34);
    word1C = ecx;
    word24 = edx;
    word34 = eax;
    word28 = ebx;
    goto atBCAACE;
atBCA4FD:
    ecx = memory<u32>(edi + 0x4C);
    edx = 1;
    edx = edx << (ecx & 31);
    ecx = memory<u32>(edi + 0x44);
    edx -= 1;
    edx &= ebx;
    edx = memory<u32>(ecx + edx * 4);
    ecx = edx;
    ecx = ecx >> 8;
    ecx = u8(ecx);
    { const u32 left = ecx, right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    word30 = edx;
    if (carry || zero) goto atBCA566;
atBCA522:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    ecx = memory<u32>(edi + 0x4C);
    eax -= 1;
    esi += 8;
    ebx += edx;
    edx = 1;
    edx = edx << (ecx & 31);
    ecx = memory<u32>(edi + 0x44);
    ebp += 1;
    word34 = eax;
    edx -= 1;
    edx &= ebx;
    edx = memory<u32>(ecx + edx * 4);
    ecx = edx;
    ecx = ecx >> 8;
    ecx = u8(ecx);
    { const u32 left = ecx, right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    word30 = edx;
    if (!carry && !zero) goto atBCA522;
atBCA566:
    if (u8(edx) == 0) goto atBCA632;
    if ((u8(edx) & 0xF0u) != 0) goto atBCA632;
    ecx = edx;
    ecx = ecx >> 8;
    wordC = ecx;
    ecx = u8(ecx);
    word14 = ecx;
    ecx = u8(edx);
    ecx += word14;
    word28 = edx;
    edx = 1;
    edx = edx << (ecx & 31);
    ecx = word14;
    edx -= 1;
    edx &= ebx;
    edx = edx >> (ecx & 31);
    ecx = word30;
    ecx = ecx >> 16;
    edx += ecx;
    ecx = memory<u32>(edi + 0x44);
    ecx = memory<u32>(ecx + edx * 4);
    word30 = ecx;
    ecx = ecx >> 8;
    edx = u8(ecx);
    ecx = part<u8>(wordC, 0);
    edx += ecx;
    if (edx <= esi) goto atBCA625;
atBCA5C8:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    ecx = word28;
    eax -= 1;
    esi += 8;
    ebx += edx;
    edx = high(ecx);
    ecx += edx;
    word14 = edx;
    edx = 1;
    edx = edx << (ecx & 31);
    ecx = word14;
    ebp += 1;
    word34 = eax;
    edx -= 1;
    edx &= ebx;
    edx = edx >> (ecx & 31);
    ecx = part<u16>(word28, 2);
    edx += ecx;
    ecx = memory<u32>(edi + 0x44);
    ecx = memory<u32>(ecx + edx * 4);
    word30 = ecx;
    ecx = ecx >> 8;
    edx = u8(ecx);
    edx += word14;
    if (edx > esi) goto atBCA5C8;
atBCA625:
    ecx = part<u8>(word28, 1);
    edx = word30;
    ebx = ebx >> (ecx & 31);
    esi -= ecx;
atBCA632:
    ecx = edx;
    ecx = ecx >> 8;
    ecx = u8(ecx);
    ebx = ebx >> (ecx & 31);
    esi -= ecx;
    word14 = ecx;
    ecx = edx;
    ecx = ecx >> 16;
    { const u8 result = u8(u8(edx)); zero = result == 0; }
    word28 = ebx;
    memory<u32>(edi + 0x38) = ecx;
    if (!zero) goto atBCA65D;
    memory<u32>(edi) = 0x17u;
    goto atBCAACE;
atBCA65D:
    if ((u8(edx) & 0x20u) == 0) goto atBCA66D;
atBCA662:
    memory<u32>(edi) = 0xBu;
    goto atBCAACE;
atBCA66D:
    if ((u8(edx) & 0x40u) == 0) goto atBCA682;
    edx = word2C;
    memory<u32>(edx + 0x18) = game::exe::var::text::invalid_literal_length_code;  // "invalid literal/length code"
    goto atBCAAC8;
atBCA682:
    edx &= 0xFu;
    memory<u32>(edi + 0x40) = edx;
    memory<u32>(edi) = 0x13u;
atBCA68E:
    ecx = memory<u32>(edi + 0x40);
    if (ecx == 0) goto atBCA6DA;
    if (esi >= ecx) goto atBCA6C4;
atBCA6A0:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = memory<u32>(edi + 0x40), result = u32(left - right); carry = left < right; }
    word34 = eax;
    if (carry) goto atBCA6A0;
atBCA6C4:
    ecx = memory<u32>(edi + 0x40);
    edx = 1;
    edx = edx << (ecx & 31);
    edx -= 1;
    edx &= ebx;
    memory<u32>(edi + 0x38) += edx;
    ebx = ebx >> (ecx & 31);
    esi -= ecx;
atBCA6DA:
    memory<u32>(edi) = 0x14u;
atBCA6E0:
    ecx = memory<u32>(edi + 0x50);
    edx = 1;
    edx = edx << (ecx & 31);
    ecx = memory<u32>(edi + 0x48);
    edx -= 1;
    edx &= ebx;
    edx = memory<u32>(ecx + edx * 4);
    ecx = edx;
    ecx = ecx >> 8;
    ecx = u8(ecx);
    { const u32 left = ecx, right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    word30 = edx;
    if (carry || zero) goto atBCA749;
atBCA705:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    ecx = memory<u32>(edi + 0x50);
    eax -= 1;
    esi += 8;
    ebx += edx;
    edx = 1;
    edx = edx << (ecx & 31);
    ecx = memory<u32>(edi + 0x48);
    ebp += 1;
    word34 = eax;
    edx -= 1;
    edx &= ebx;
    edx = memory<u32>(ecx + edx * 4);
    ecx = edx;
    ecx = ecx >> 8;
    ecx = u8(ecx);
    { const u32 left = ecx, right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    word30 = edx;
    if (!carry && !zero) goto atBCA705;
atBCA749:
    if ((u8(edx) & 0xF0u) != 0) goto atBCA80D;
    ecx = edx;
    ecx = ecx >> 8;
    wordC = ecx;
    ecx = u8(ecx);
    word14 = ecx;
    ecx = u8(edx);
    ecx += word14;
    word28 = edx;
    edx = 1;
    edx = edx << (ecx & 31);
    ecx = word14;
    edx -= 1;
    edx &= ebx;
    edx = edx >> (ecx & 31);
    ecx = word30;
    ecx = ecx >> 16;
    edx += ecx;
    ecx = memory<u32>(edi + 0x48);
    ecx = memory<u32>(ecx + edx * 4);
    word30 = ecx;
    ecx = ecx >> 8;
    edx = u8(ecx);
    ecx = part<u8>(wordC, 0);
    edx += ecx;
    if (edx <= esi) goto atBCA800;
atBCA7A3:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    ecx = word28;
    eax -= 1;
    esi += 8;
    ebx += edx;
    edx = high(ecx);
    ecx += edx;
    word14 = edx;
    edx = 1;
    edx = edx << (ecx & 31);
    ecx = word14;
    ebp += 1;
    word34 = eax;
    edx -= 1;
    edx &= ebx;
    edx = edx >> (ecx & 31);
    ecx = part<u16>(word28, 2);
    edx += ecx;
    ecx = memory<u32>(edi + 0x48);
    ecx = memory<u32>(ecx + edx * 4);
    word30 = ecx;
    ecx = ecx >> 8;
    edx = u8(ecx);
    edx += word14;
    if (edx > esi) goto atBCA7A3;
atBCA800:
    ecx = part<u8>(word28, 1);
    edx = word30;
    ebx = ebx >> (ecx & 31);
    esi -= ecx;
atBCA80D:
    ecx = edx;
    ecx = ecx >> 8;
    ecx = u8(ecx);
    ebx = ebx >> (ecx & 31);
    esi -= ecx;
    { const u8 result = u8(u8(edx) & 0x40u); zero = result == 0; }
    word14 = ecx;
    word28 = ebx;
    if (zero) goto atBCA836;
    edx = word2C;
    memory<u32>(edx + 0x18) = game::exe::var::text::invalid_distance_code;  // "invalid distance code"
    goto atBCAAC8;
atBCA836:
    ecx = edx;
    ecx = ecx >> 16;
    edx &= 0xFu;
    memory<u32>(edi + 0x3C) = ecx;
    memory<u32>(edi + 0x40) = edx;
    memory<u32>(edi) = 0x15u;
atBCA84A:
    ecx = memory<u32>(edi + 0x40);
    if (ecx == 0) goto atBCA893;
    if (esi >= ecx) goto atBCA879;
atBCA855:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = memory<u32>(edi + 0x40), result = u32(left - right); carry = left < right; }
    word34 = eax;
    if (carry) goto atBCA855;
atBCA879:
    ecx = memory<u32>(edi + 0x40);
    edx = 1;
    edx = edx << (ecx & 31);
    edx -= 1;
    edx &= ebx;
    memory<u32>(edi + 0x3C) += edx;
    ebx = ebx >> (ecx & 31);
    esi -= ecx;
    word28 = ebx;
atBCA893:
    ecx = memory<u32>(edi + 0x24);
    ecx -= word24;
    ecx += word18;
    if (memory<u32>(edi + 0x3C) <= ecx) goto atBCA8B3;
    edx = word2C;
    memory<u32>(edx + 0x18) = game::exe::var::text::invalid_distance_too_far_back;  // "invalid distance too far back"
    goto atBCAAC8;
atBCA8B3:
    memory<u32>(edi) = 0x16u;
atBCA8B9:
    if (word24 == 0) goto atBCAB30;
    edx = word18;
    edx -= word24;
    ecx = memory<u32>(edi + 0x3C);
    if (ecx <= edx) goto atBCA90F;
    ecx -= edx;
    edx = memory<u32>(edi + 0x28);
    { const u32 left = ecx, right = edx, result = u32(left - right); carry = left < right; zero = result == 0; }
    word30 = ecx;
    if (carry || zero) goto atBCA8F0;
    ecx -= edx;
    edx = memory<u32>(edi + 0x2C);
    edx += memory<u32>(edi + 0x20);
    word30 = ecx;
    edx -= ecx;
    goto atBCA8FC;
atBCA8F0:
    edx = memory<u32>(edi + 0x2C);
    edx -= ecx;
    edx += memory<u32>(edi + 0x28);
    ecx = word30;
atBCA8FC:
    word14 = edx;
    edx = memory<u32>(edi + 0x38);
    { const u32 left = ecx, right = edx, result = u32(left - right); carry = left < right; zero = result == 0; }
    wordC = edx;
    if (carry || zero) goto atBCA924;
    ecx = edx;
    goto atBCA920;
atBCA90F:
    edx = word1C;
    edx -= ecx;
    ecx = memory<u32>(edi + 0x38);
    word14 = edx;
    wordC = ecx;
atBCA920:
    word30 = ecx;
atBCA924:
    edx = word24;
    if (ecx <= edx) goto atBCA932;
    ecx = edx;
    word30 = ecx;
atBCA932:
    edx -= ecx;
    word24 = edx;
    edx = wordC;
    edx -= ecx;
    ecx = word1C;
    memory<u32>(edi + 0x38) = edx;
atBCA945:
    edx = word14;
    setLow(edx, memory<u8>(edx));
    word14 += 1;
    memory<u8>(ecx) = u8(u8(edx));
    ecx += 1;
    { const u32 left = word30, right = 1, result = u32(left - right); word30 = result; zero = result == 0; }
    if (!zero) goto atBCA945;
    { const u32 left = memory<u32>(edi + 0x38), right = 0, result = u32(left - right); zero = result == 0; }
    word1C = ecx;
    if (!zero) goto atBCAACE;
    memory<u32>(edi) = 0x12u;
    goto atBCAACE;
atBCA975:
    if (word24 == 0) goto atBCAB30;
    ecx = word1C;
    setLow(edx, memory<u8>(edi + 0x38));
    memory<u8>(ecx) = u8(u8(edx));
    ecx += 1;
    word24 -= 1;
    word1C = ecx;
    memory<u32>(edi) = 0x12u;
    goto atBCAACE;
atBCA9A0:
    if (memory<u32>(edi + 8) == 0) goto atBCAA6A;
    if (esi >= 0x20u) goto atBCA9D8;
atBCA9B0:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = 0x20u, result = u32(left - right); carry = left < right; }
    word34 = eax;
    word28 = ebx;
    if (carry) goto atBCA9B0;
atBCA9D8:
    ecx = word18;
    ecx -= word24;
    edx = word2C;
    memory<u32>(edx + 0x14) += ecx;
    memory<u32>(edi + 0x18) += ecx;
    { const u32 result = u32(ecx); zero = result == 0; }
    word18 = ecx;
    if (zero) goto atBCAA1E;
    edx = word1C;
    eax = ecx;
    ecx = memory<u32>(edi + 0x14);
    edx -= eax;
    { const u32 left = memory<u32>(edi + 0x10), right = 0, result = u32(left - right); zero = result == 0; }
    word48 = eax;
    if (zero) goto atBCAA0B;
    enter(c, entry - 0x48, game::exe::fn::scene::fn_BCDDF0, game::exe::fn::scene::fn_BC9890 + 0x1179);
    goto atBCAA10;
atBCAA0B:
    enter(c, entry - 0x48, game::exe::fn::scene::adler32, game::exe::fn::scene::fn_BC9890 + 0x1180);  // adler32
atBCAA10:
    ecx = word2C;
    memory<u32>(edi + 0x14) = eax;
    memory<u32>(ecx + 0x30) = eax;
    eax = word34;
atBCAA1E:
    { const u32 left = memory<u32>(edi + 0x10), right = 0, result = u32(left - right); zero = result == 0; }
    edx = word24;
    word18 = edx;
    ecx = ebx;
    if (!zero) goto atBCAA4D;
    ecx &= 0xFF00u;
    edx = ebx;
    edx = edx << 16;
    ecx += edx;
    edx = 0;
    setHigh(edx, part<u8>(word28, 2));
    ecx = ecx << 8;
    ecx += edx;
    edx = ebx;
    edx = edx >> 24;
    ecx += edx;
atBCAA4D:
    if (ecx == memory<u32>(edi + 0x14)) goto atBCAA62;
    ecx = word2C;
    memory<u32>(ecx + 0x18) = game::exe::var::text::incorrect_data_check;  // "incorrect data check"
    goto atBCAAC8;
atBCAA62:
    ebx = 0;
    word28 = ebx;
    esi = 0;
atBCAA6A:
    memory<u32>(edi) = 0x19u;
atBCAA70:
    if (memory<u32>(edi + 8) == 0) goto atBCAB18;
    if (memory<u32>(edi + 0x10) == 0) goto atBCAB18;
    if (esi >= 0x20u) goto atBCAAB8;
atBCAA90:
    if (eax == 0) goto atBCAB30;
    edx = memory<u8>(ebp);
    ecx = esi;
    edx = edx << (ecx & 31);
    eax -= 1;
    esi += 8;
    ebp += 1;
    ebx += edx;
    { const u32 left = esi, right = 0x20u, result = u32(left - right); carry = left < right; }
    word34 = eax;
    word28 = ebx;
    if (carry) goto atBCAA90;
atBCAAB8:
    if (ebx == memory<u32>(edi + 0x18)) goto atBCAB14;
    ecx = word2C;
    memory<u32>(ecx + 0x18) = game::exe::var::text::incorrect_length_check;  // "incorrect length check"
atBCAAC8:
    memory<u32>(edi) = 0x1Bu;
atBCAACE:
    ecx = memory<u32>(edi);
    if (ecx <= 0x1Cu) goto atBC9914;
atBCAAD9:
    eax = u32(-2);
atBCAADE:
    esi = word44;
    ebp = word40;
    ebx = word3C;
    edi = word38;
    c.esp = entry + 4; return;
atBCAAE6:
    eax = word2C;
    edx = word1C;
    ecx = word24;
    memory<u32>(eax + 0xC) = edx;
    edx = word34;
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 0x10) = ecx;
    memory<u32>(eax + 4) = edx;
    memory<u32>(edi + 0x34) = esi;
    esi = word44;
    ebp = word40;
    memory<u32>(edi + 0x30) = ebx;
    ebx = word3C;
    eax = 2;
    edi = word38;
    c.esp = entry + 4; return;
atBCAB14:
    ebx = 0;
    esi = 0;
atBCAB18:
    memory<u32>(edi) = 0x1Au;
atBCAB1E:
    word10 = 1;
    goto atBCAB30;
atBCAB28:
    word10 = u32(-3);
atBCAB30:
    ecx = word2C;
    edx = word1C;
    memory<u32>(ecx + 0xC) = edx;
    edx = word24;
    memory<u32>(ecx + 0x10) = edx;
    memory<u32>(ecx) = ebp;
    memory<u32>(ecx + 4) = eax;
    { const u32 left = memory<u32>(edi + 0x20), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(edi + 0x30) = ebx;
    memory<u32>(edi + 0x34) = esi;
    if (!zero) goto atBCAB61;
    if (s32(memory<u32>(edi)) >= 24) goto atBCAB85;
    eax = word18;
    if (eax == memory<u32>(ecx + 0x10)) goto atBCAB85;
atBCAB61:
    eax = word18;
    ebx = word2C;
    enter(c, entry - 0x44, game::exe::fn::scene::fn_BC97B0, game::exe::fn::scene::fn_BC9890 + 0x12DE);
    if (eax == 0) goto atBCAB85;
    memory<u32>(edi) = 0x1Cu;
atBCAB78:
    esi = word44;
    ebp = word40;
    ebx = word3C;
    eax = u32(-4);
    edi = word38;
    c.esp = entry + 4; return;
atBCAB85:
    esi = word2C;
    ebp = word4;
    ebp -= memory<u32>(esi + 4);
    ebx = word18;
    ebx -= memory<u32>(esi + 0x10);
    memory<u32>(esi + 8) += ebp;
    memory<u32>(esi + 0x14) += ebx;
    memory<u32>(edi + 0x18) += ebx;
    if (memory<u32>(edi + 8) == 0) goto atBCABCB;
    if (ebx == 0) goto atBCABCB;
    edx = memory<u32>(esi + 0xC);
    ecx = memory<u32>(edi + 0x14);
    edx -= ebx;
    { const u32 left = memory<u32>(edi + 0x10), right = 0, result = u32(left - right); zero = result == 0; }
    word48 = ebx;
    if (zero) goto atBCABC0;
    enter(c, entry - 0x48, game::exe::fn::scene::fn_BCDDF0, game::exe::fn::scene::fn_BC9890 + 0x132E);
    goto atBCABC5;
atBCABC0:
    enter(c, entry - 0x48, game::exe::fn::scene::adler32, game::exe::fn::scene::fn_BC9890 + 0x1335);  // adler32
atBCABC5:
    memory<u32>(edi + 0x14) = eax;
    memory<u32>(esi + 0x30) = eax;
atBCABCB:
    edx = memory<u32>(edi + 4);
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    edx &= 0x40u;
    eax = 0;
    setLow(eax, (memory<u32>(edi) != 0xBu) ? 1 : 0);
    eax -= 1;
    eax &= 0x80u;
    edx += eax;
    edx += memory<u32>(edi + 0x34);
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u32>(esi + 0x2C) = edx;
    if (!zero) goto atBCABF5;
    if (ebx == 0) goto atBCABFC;
atBCABF5:
    if (word8 != 4) goto atBCAC15;
atBCABFC:
    eax = word10;
    if (eax != 0) goto atBCAADE;
    esi = word44;
    ebp = word40;
    ebx = word3C;
    eax = u32(-5);
    edi = word38;
    c.esp = entry + 4; return;
atBCAC15:
    eax = word10;
    esi = word44;
    ebp = word40;
    ebx = word3C;
    edi = word38;
    c.esp = entry + 4; return;
atBCAC21:
    eax = u32(-2);
    edi = word38;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::scene::fn_BC9890), "lanec_scene", "sub_BC9890", enter_BC9890},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BC9890 = &::game::xscenebc9890_lc1g::enter_BC9890; extern "C" void k3_00BC9890(x32::Cpu& c) { k3a_00BC9890(c); }   // K3 direct target (batch 6: adapter of this module)
