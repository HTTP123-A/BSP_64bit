// xscene9038f0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene9038f0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene9038f0b {
namespace {
// 9038F0
// to be polished: plain form, because: plain form asked for
void enter_9038F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A240); x0 = {}; x0.u[0] = bits; }
    word14 = ebx;
    ebx = arg1;
    word18 = ebp;
    word1C = esi;
    esi = memory<u32>(ecx + 0x34C);
    ebp = 0;
    { const u32 result = u32(esi); zero = result == 0; }
    word10 = x0.u[0];
    if (zero) goto at903969;
    word20 = edi;
    goto at903920;
at903920:
    eax = memory<u32>(esi + 8);
    fpu.push(memory<float>(ebx + 8));
    edi = memory<u32>(eax + 0x3D0);
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x28);
    part<float>(word24, 0) = float(fpu.pop());
    ecx = edi;
    fpu.push(memory<float>(ebx));
    part<float>(word28, 0) = float(fpu.pop());
    enter(c, entry - 0x28, eax, game::exe::fn::other::BSP_World_GroundNormalAt + 0x51);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at903961;
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    word10 = x0.u[0];
    ebp = edi;
at903961:
    esi = memory<u32>(esi + 4);
    if (esi != 0) goto at903920;
    edi = word20;
at903969:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE6658));
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
     fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at9039BA;
    fpu.push(memory<float>(ebx + 8));
    edx = memory<u32>(ebp);
    edx = memory<u32>(edx + 0x38);
    part<float>(word20, 0) = float(fpu.pop());
    eax = entry - 0xC;
    fpu.push(memory<float>(ebx));
    ecx = ebp;
    part<float>(word24, 0) = float(fpu.pop());
    word28 = eax;
    enter(c, entry - 0x28, edx, game::exe::fn::other::BSP_World_GroundNormalAt + 0xAB);
    fpu.push(memory<float>(eax));
    ecx = arg2;
    memory<float>(ecx) = float(fpu.pop());
    esi = word1C;
    fpu.push(memory<float>(eax + 4));
    ebp = word18;
    memory<float>(ecx + 4) = float(fpu.pop());
    ebx = word14;
    fpu.push(memory<float>(eax + 8));
    setLow(eax, 1);
    memory<float>(ecx + 8) = float(fpu.pop());
    c.esp = entry + 0xC; return;
at9039BA:
    esi = word1C;
    ebp = word18;
    setLow(eax, 0);
    ebx = word14;
    c.esp = entry + 0xC; return;
}

// 906800
// to be polished: plain form, because: plain form asked for
void enter_906800(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = esi;
    word8 = edi;
    edi = arg1;
    esi = ecx;
    wordC = 8;
    eax = esi + 0x10;
    edi += 4;
    word10 = eax;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, game::exe::fn::network::BSP_SessionMessage21_Read + 0x18);  // BitCursor_ReadUnsignedByte
    wordC = 6;
    ecx = esi + 0x1C;
    word10 = ecx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x25);  // BitCursor_ReadSignedDword
    wordC = 8;
    edx = entry + 4;
    word10 = edx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x33);  // BitCursor_ReadSignedDword
    eax = arg1;
    { const u32 left = eax, right = 0x17u, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esi + 0x18) = eax;
    if (!carry && !zero) goto at906AA7;
    eax = memory<u8>(eax + game::exe::fn::network::BSP_SessionMessage21_Read + 0x2D0);
    switch (eax) {
    case 0: goto at906851;
    case 1: goto at9069AB;
    case 2: goto at9069CB;
    case 3: goto at906A1E;
    case 4: goto at9069EB;
    case 5: goto at906A50;
    case 6: goto at906A75;
    case 7: goto at906A8A;
    case 8: goto at906A9C;
    default: x32::trap(c, game::exe::fn::network::BSP_SessionMessage21_Read + 0x4A); return;
    }
at906851:
    wordC = 3;
    ecx = esi + 0x2C;
    word10 = ecx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x5E);  // BitCursor_ReadSignedDword
    wordC = 4;
    edx = esi + 0x30;
    word10 = edx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x6B);  // BitCursor_ReadSignedDword
    wordC = 4;
    eax = esi + 0x34;
    word10 = eax;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x78);  // BitCursor_ReadSignedDword
    wordC = 5;
    ecx = esi + 0x78;
    word10 = ecx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x85);  // BitCursor_ReadSignedDword
    wordC = 3;
    edx = esi + 0x68;
    word10 = edx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x92);  // BitCursor_ReadSignedDword
    wordC = 3;
    eax = esi + 0x6C;
    word10 = eax;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x9F);  // BitCursor_ReadSignedDword
    wordC = 4;
    ecx = esi + 0x74;
    word10 = ecx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0xAC);  // BitCursor_ReadSignedDword
    wordC = 4;
    edx = esi + 0x70;
    word10 = edx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0xB9);  // BitCursor_ReadSignedDword
    wordC = 0x20u;
    eax = esi + 0x38;
    word10 = eax;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0xC6);  // BitCursor_ReadSignedDword
    wordC = 0x20u;
    ecx = esi + 0x3C;
    word10 = ecx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0xD3);  // BitCursor_ReadSignedDword
    wordC = 0x20u;
    edx = esi + 0x40;
    word10 = edx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0xE0);  // BitCursor_ReadSignedDword
    wordC = 0x20u;
    eax = esi + 0x44;
    word10 = eax;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0xED);  // BitCursor_ReadSignedDword
    wordC = 0x20u;
    ecx = esi + 0x48;
    word10 = ecx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0xFA);  // BitCursor_ReadSignedDword
    wordC = 0x20u;
    edx = esi + 0x4C;
    word10 = edx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x107);  // BitCursor_ReadSignedDword
    wordC = 0x20u;
    eax = esi + 0x50;
    word10 = eax;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x114);  // BitCursor_ReadSignedDword
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A248));
    wordC = 0x20u;
    word10 = ecx;
    part<float>(word10, 0) = float(fpu.pop());
    word14 = 1;
    word18 = 0;
    ecx = esi + 0x28;
    word1C = ecx;
    ecx = edi;
    enter(c, entry - 0x1C, game::exe::fn::reader::float32, game::exe::fn::network::BSP_SessionMessage21_Read + 0x12F);  // BitCursor_ReadNumericFloat
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A248));
    wordC = 0x20u;
    word10 = ecx;
    part<float>(word10, 0) = float(fpu.pop());
    word14 = 1;
    word18 = 0;
    edx = esi + 0x20;
    word1C = edx;
    ecx = edi;
    enter(c, entry - 0x1C, game::exe::fn::reader::float32, game::exe::fn::network::BSP_SessionMessage21_Read + 0x14A);  // BitCursor_ReadNumericFloat
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A248));
    wordC = 0x20u;
    word10 = ecx;
    part<float>(word10, 0) = float(fpu.pop());
    word14 = 1;
    word18 = 0;
    eax = esi + 0x24;
    word1C = eax;
    ecx = edi;
    enter(c, entry - 0x1C, game::exe::fn::reader::float32, game::exe::fn::network::BSP_SessionMessage21_Read + 0x165);  // BitCursor_ReadNumericFloat
    wordC = 6;
    ecx = esi + 0x54;
    word10 = ecx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x172);  // BitCursor_ReadSignedDword
    wordC = 6;
    edx = esi + 0x58;
    word10 = edx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x17F);  // BitCursor_ReadSignedDword
    wordC = 6;
    eax = esi + 0x5C;
    word10 = eax;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x18C);  // BitCursor_ReadSignedDword
    wordC = 6;
    ecx = esi + 0x60;
    word10 = ecx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x199);  // BitCursor_ReadSignedDword
    wordC = 0x20u;
    esi += 0x64u;
    word10 = esi;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x1A6);  // BitCursor_ReadSignedDword
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
at9069AB:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A248));
    wordC = 0x20u;
    word10 = ecx;
    part<float>(word10, 0) = float(fpu.pop());
    word14 = 1;
    word18 = 0;
    esi += 0x28u;
    word1C = esi;
    ecx = edi;
    enter(c, entry - 0x1C, game::exe::fn::reader::float32, game::exe::fn::network::BSP_SessionMessage21_Read + 0x1C6);  // BitCursor_ReadNumericFloat
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
at9069CB:
    edx = esi + 0x7C;
    wordC = edx;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_BitCursor_ReadByteLengthString, game::exe::fn::network::BSP_SessionMessage21_Read + 0x1D6);  // BitCursor_ReadByteLengthString
at9069D6:
    esi += 0x188u;
    wordC = 0x20u;
    word10 = esi;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x1E6);  // BitCursor_ReadSignedDword
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
at9069EB:
    wordC = 6;
    eax = esi + 0x180;
    word10 = eax;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x1FB);  // BitCursor_ReadSignedDword
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A248));
    wordC = 0x20u;
    word10 = ecx;
    part<float>(word10, 0) = float(fpu.pop());
    word14 = 1;
    word18 = 0;
    esi += 0x18Cu;
    word1C = esi;
    ecx = edi;
    enter(c, entry - 0x1C, game::exe::fn::reader::float32, game::exe::fn::network::BSP_SessionMessage21_Read + 0x219);  // BitCursor_ReadNumericFloat
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
at906A1E:
    wordC = 6;
    ecx = esi + 0x180;
    word10 = ecx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x22E);  // BitCursor_ReadSignedDword
    wordC = 3;
    edx = esi + 0x17C;
    word10 = edx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x23E);  // BitCursor_ReadSignedDword
    wordC = 6;
    eax = esi + 0x184;
    word10 = eax;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x24E);  // BitCursor_ReadSignedDword
    goto at9069D6;
at906A50:
    wordC = 6;
    ecx = esi + 0x180;
    word10 = ecx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x260);  // BitCursor_ReadSignedDword
    wordC = 3;
    edx = esi + 0x17C;
    word10 = edx;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x270);  // BitCursor_ReadSignedDword
    goto at9069D6;
at906A75:
    wordC = 6;
    eax = esi + 0x180;
    word10 = eax;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x285);  // BitCursor_ReadSignedDword
    goto at9069D6;
at906A8A:
    esi += 0x50u;
    wordC = 0x20u;
    word10 = esi;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::reader::word, game::exe::fn::network::BSP_SessionMessage21_Read + 0x297);  // BitCursor_ReadSignedDword
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
at906A9C:
    esi += 0x7Cu;
    wordC = esi;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_BitCursor_ReadByteLengthString, game::exe::fn::network::BSP_SessionMessage21_Read + 0x2A7);  // BitCursor_ReadByteLengthString
at906AA7:
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_World_GroundNormalAt), "auto_scene", "World_GroundNormalAt", enter_9038F0},
    {s32(game::exe::fn::network::BSP_SessionMessage21_Read), "auto_scene", "SessionMessage21_Read", enter_906800},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009038F0 = &::game::xscene9038f0b::enter_9038F0; extern "C" void k3_009038F0(x32::Cpu& c) { k3a_009038F0(c); }   // K3 direct target (batch 6: adapter of this module)
