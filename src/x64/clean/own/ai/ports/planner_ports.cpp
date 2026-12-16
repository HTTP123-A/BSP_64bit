// AI planner ports (modules/ai/planner/ports_ai*.h): the table names address, popped bytes, stack words, extra input registers, result kind.
#include "../../portmem.h"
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
