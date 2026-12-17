// AI planner ports (modules/ai/planner/ports_ai*.h): the table names address, popped bytes, stack words, extra input registers, result kind.
#include "../../portmem.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "gen_src/modules/ai/planner/ports_ai.h"
namespace {
struct Mem : x32::PortMem { using PortMem::PortMem; using PortMem::call;
    uint32_t call(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> a = {}) { return fn == ::game::exe::fn::libcrt::sqrt ? 0 : PortMem::call(fn, ecx, a); }   // _CIsqrt: the ports compute it
};
struct Row { uint32_t va, pop, nstack, regs; int kind; uint32_t (*fn)(Mem&, uint32_t, const uint32_t*); const char* name; };
using namespace aip;
#define AIH(va, retn, nstack, regs, kind, f) {va, retn, nstack, regs, (int)kind, &f<Mem>, #f},
const Row kRows[] = {
#include "gen_src/modules/ai/planner/ai_hook_table.inc"
#include "../../exe/addresses.h"
};
template <int I> void entry(x32::Cpu& c) {
    const Row& h = kRows[I]; const x32::u32 sp = c.esp, ax = c.eax, cx = c.ecx, dx = c.edx; uint32_t a[24], k = 0, r;
    for (; k < h.nstack; ++k) a[k] = x32::m32(sp + 4 + 4 * k);
    for (uint32_t g = h.regs; g; g >>= 4) a[k++] = (g & 15) == 1 ? dx : (g & 15) == 2 ? ax : (g & 15) == 3 ? c.esi : (g & 15) == 4 ? c.edi : c.ebx;
    { Mem m(c); r = h.fn(m, cx, a); }
    c.ecx = cx; c.edx = dx; x32::port_return(c, sp, ax, h.kind, r, h.pop);
}
template <int... I> bool reg(std::integer_sequence<int, I...>) { (x32::reg_fn("aiplanner", kRows[I].va, &entry<I>, kRows[I].name), ...); return true; }
const bool done = reg(std::make_integer_sequence<int, (int)std::size(kRows)>{});
}
extern "C" int x64_keep_ai_planner() { return done; }
extern "C" const x32::Fn k3a_00417D60 = &::entry<77>; extern "C" void k3_00417D60(x32::Cpu& c) { k3a_00417D60(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0041E000 = &::entry<78>; extern "C" void k3_0041E000(x32::Cpu& c) { k3a_0041E000(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00535F50 = &::entry<85>; extern "C" void k3_00535F50(x32::Cpu& c) { k3a_00535F50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00538E30 = &::entry<89>; extern "C" void k3_00538E30(x32::Cpu& c) { k3a_00538E30(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_006FB6A0 = &::entry<52>; extern "C" void k3_006FB6A0(x32::Cpu& c) { k3a_006FB6A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0070EFD0 = &::entry<18>; extern "C" void k3_0070EFD0(x32::Cpu& c) { k3a_0070EFD0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00720FE0 = &::entry<58>; extern "C" void k3_00720FE0(x32::Cpu& c) { k3a_00720FE0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_007788B0 = &::entry<7>; extern "C" void k3_007788B0(x32::Cpu& c) { k3a_007788B0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_007788D0 = &::entry<6>; extern "C" void k3_007788D0(x32::Cpu& c) { k3a_007788D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00779D50 = &::entry<20>; extern "C" void k3_00779D50(x32::Cpu& c) { k3a_00779D50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0077C880 = &::entry<12>; extern "C" void k3_0077C880(x32::Cpu& c) { k3a_0077C880(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0077C8D0 = &::entry<21>; extern "C" void k3_0077C8D0(x32::Cpu& c) { k3a_0077C8D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00782F40 = &::entry<57>; extern "C" void k3_00782F40(x32::Cpu& c) { k3a_00782F40(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00783230 = &::entry<56>; extern "C" void k3_00783230(x32::Cpu& c) { k3a_00783230(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_007B5350 = &::entry<38>; extern "C" void k3_007B5350(x32::Cpu& c) { k3a_007B5350(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_007B80C0 = &::entry<47>; extern "C" void k3_007B80C0(x32::Cpu& c) { k3a_007B80C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_007EEC50 = &::entry<10>; extern "C" void k3_007EEC50(x32::Cpu& c) { k3a_007EEC50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00927880 = &::entry<31>; extern "C" void k3_00927880(x32::Cpu& c) { k3a_00927880(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_009BBFC0 = &::entry<64>; extern "C" void k3_009BBFC0(x32::Cpu& c) { k3a_009BBFC0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_009C3000 = &::entry<71>; extern "C" void k3_009C3000(x32::Cpu& c) { k3a_009C3000(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_009C3BE0 = &::entry<63>; extern "C" void k3_009C3BE0(x32::Cpu& c) { k3a_009C3BE0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_009F7590 = &::entry<67>; extern "C" void k3_009F7590(x32::Cpu& c) { k3a_009F7590(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_009FDF30 = &::entry<27>; extern "C" void k3_009FDF30(x32::Cpu& c) { k3a_009FDF30(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A01230 = &::entry<4>; extern "C" void k3_00A01230(x32::Cpu& c) { k3a_00A01230(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A08460 = &::entry<94>; extern "C" void k3_00A08460(x32::Cpu& c) { k3a_00A08460(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A1A6D0 = &::entry<11>; extern "C" void k3_00A1A6D0(x32::Cpu& c) { k3a_00A1A6D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A1E250 = &::entry<41>; extern "C" void k3_00A1E250(x32::Cpu& c) { k3a_00A1E250(c); }   // K3 direct target (batch 6: adapter of this module)
