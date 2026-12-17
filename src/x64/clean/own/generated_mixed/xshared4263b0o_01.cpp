// xshared4263b0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared4263b0o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared4263b0o {
namespace {
// 4263B0
// to be polished: plain form, because: plain form asked for
void enter_4263B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_NativeString_ConcatInt;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C = ebx;
    word20 = ebp;
    ebp = 0;
    word24 = esi;
    word18 = ebp;
    esi = arg1;
    word28 = edi;
    edi = ecx;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    memory<u32>(esi) = ebp;
    memory<u32>(esi + 4) = ebp;
    if (zero) goto at426408;
    eax = memory<u32>(edi);
    word2C = 1;
    word30 = eax;
    ecx = esi;
    enter(c, entry - 0x30, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NativeString_ConcatInt + 0x41);  // NativeString_Resize
    if (memory<u32>(edi) == ebp) goto at426408;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    word2C = eax;
    eax = memory<u32>(edi + 4);
    word30 = eax;
    word34 = ecx;
    enter(c, entry - 0x34, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_NativeString_ConcatInt + 0x55);  // _memcpy
at426408:
    edx = arg2;
    word2C = edx;
    ecx = entry - 0x14;
    word4 = ebp;
    word18 = 1;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::other::BSP_NativeString_ConcatInt + 0x72);  // NativeString_FromInt
    ebx = eax;
    edi = memory<u32>(ebx);
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 1;
    if (zero) goto at426456;
    ebp = memory<u32>(esi);
    word2C = 1;
    eax = edi + ebp;
    word30 = eax;
    ecx = esi;
    enter(c, entry - 0x30, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NativeString_ConcatInt + 0x91);  // NativeString_Resize
    ecx = memory<u32>(ebx + 4);
    edx = memory<u32>(esi + 4);
    word2C = edi;
    word30 = ecx;
    edx += ebp;
    word34 = edx;
    enter(c, entry - 0x34, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_NativeString_ConcatInt + 0xA1);  // _memcpy
    ebp = 0;
at426456:
    ecx = word10;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at42647A;
    eax = word14;
    word2C = 1;
    eax += 1;
    word30 = eax;
    word34 = ecx;
    enter(c, entry - 0x34, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_NativeString_ConcatInt + 0xC3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_NativeString_ConcatInt + 0xCA);  // SizedStoragePool_ReturnBlock
at42647A:
    ecx = wordC;
    edi = word28;
    eax = esi;
    esi = word24;
    ebp = word20;
    ebx = word1C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

// 42B260
// to be polished: plain form, because: plain form asked for
void enter_42B260(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &esi = c.esi;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word14 = esi;
    esi = ecx;
    fpu.push(memory<float>(esi + 4));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    fpu.push(memory<float>(esi));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu.push(memory<float>(esi + 8));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(word4, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at42B2B9;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    goto at42B2C1;
at42B2B9:
     fpu.drop();
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3C70));
at42B2C1:
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esi) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(esi + 4) = float(fpu.pop());
    fpu[0] = fpu.div(part<float>(word8, 0), fpu[0]);
    memory<float>(esi + 8) = float(fpu.pop());
    esi = word14;
    c.esp = entry + 4; return;
}

// 436630
// to be polished: plain form, because: plain form asked for
void enter_436630(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    word4 = esi;
    esi = arg1;
    word8 = edi;
    edi = ecx;
    eax = esi;
    memory<u32>(edi) = 0;
    memory<u32>(edi + 4) = 0;
    edx = eax + 2;
    ebx = ebx;
at436650:
    setWord(ecx, memory<u16>(eax));
    eax += 2;
    if (u16(ecx) != 0) goto at436650;
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    wordC = 1;
    word10 = eax;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes + 0x39);  // NativeString_Resize
    ecx = memory<u32>(edi + 4);
    if (ecx == 0) goto at43667E;
at436670:
    setLow(eax, memory<u8>(esi));
    memory<u8>(ecx) = u8(u8(eax));
    ecx += 1;
    esi += 2;
    if (u8(eax) != 0) goto at436670;
at43667E:
    eax = edi;
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_NativeString_ConcatInt), "auto_mixed", "NativeString_ConcatInt", enter_4263B0},
    {s32(game::exe::fn::math::normalize), "auto_mixed", "Geometry_NormalizeVectorWithFloor", enter_42B260},
    {s32(game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes), "auto_mixed", "NativeString_ConstructFromWideLowBytes", enter_436630},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004263B0 = &::game::xshared4263b0o::enter_4263B0; extern "C" void k3_004263B0(x32::Cpu& c) { k3a_004263B0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0042B260 = &::game::xshared4263b0o::enter_42B260; extern "C" void k3_0042B260(x32::Cpu& c) { k3a_0042B260(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00436630 = &::game::xshared4263b0o::enter_436630; extern "C" void k3_00436630(x32::Cpu& c) { k3a_00436630(c); }   // K3 direct target (batch 6: adapter of this module)
