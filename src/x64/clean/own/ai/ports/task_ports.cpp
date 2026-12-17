// pilot task ports (modules/ai/a3_tasks/ports_*.h) and the two coordinator passes (modules/ai/a4_s2)
#include "../../portmem.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "gen_src/modules/ai/a3_tasks/ports_divebomb.h"
#include "gen_src/modules/ai/a3_tasks/ports_torpedo.h"
#include "gen_src/modules/ai/a3_tasks/ports_dogfight.h"
#include "gen_src/modules/ai/a3_tasks/ports_takeoff.h"
#include "gen_src/modules/ai/a3_tasks/ports_moveto.h"
#include "gen_src/modules/ai/a3_tasks/ports_states.h"
#include "gen_src/modules/ai/a3_tasks/ports_attack.h"
#include "gen_src/modules/ai/a4_s2/hook/a4s2_core_pc.h"
namespace {
using x32::PortMem;
struct A3Ins { uint32_t va; uint8_t len, kind; uint16_t site; uint32_t target; };
struct A3Out { int8_t arg; uint8_t n; };
struct A3Site { uint32_t va; uint8_t fn, tail, pop, nargs, st0; A3Out out[2]; A3Out inb; };
struct A3Fn { uint32_t va; const char* name; uint8_t group; uint16_t ins0, nins; uint8_t retn, nargs, rk, plen; uint32_t crc; uint16_t size; };
#include "gen_src/modules/ai/a3_tasks/adapter32/a3sh_table.inc"
struct Port { uint32_t va; uint32_t (*fn)(PortMem&, uint32_t, const uint32_t*); };
#define A3P(fid, name, kind, f) {fid, &a3::f<PortMem>},
constexpr Port kPorts[] = {
#include "gen_src/modules/ai/a3_tasks/ports_list.inc"
#include "../../exe/addresses.h"
};
const A3Fn* row(uint32_t va) { for (const A3Fn& f : kA3Fn) if (f.va == va) return &f; return nullptr; }
template <int I> void entry(x32::Cpu& c) {
    static const A3Fn& d = *row(kPorts[I].va); const x32::u32 sp = c.esp, ax = c.eax, cx = c.ecx, dx = c.edx; uint32_t a[8] = {}, r;
    for (uint32_t k = 0; k < d.nargs && k < 8; ++k) a[k] = x32::m32(sp + 4 + 4 * k);
    { PortMem m(c); r = kPorts[I].fn(m, cx, a); }
    c.ecx = cx; c.edx = dx; x32::port_return(c, sp, ax, d.rk, r, d.retn);
}
void compose(x32::Cpu& c) { const x32::u32 sp = c.esp, ax = c.eax, cx = c.ecx, dx = c.edx; { PortMem m(c); a4s2pc::compose_a2e720(m); } c.ecx = cx; c.edx = dx; x32::port_return(c, sp, ax, 0, 0, 0); }
void party(x32::Cpu& c) { const x32::u32 sp = c.esp, ax = c.eax, cx = c.ecx, dx = c.edx; { PortMem m(c); a4s2pc::party_think_a181a0(m, cx); } c.ecx = cx; c.edx = dx; x32::port_return(c, sp, ax, 0, 0, 0); }
template <int... I> bool reg(std::integer_sequence<int, I...>) {
    ((row(kPorts[I].va) ? x32::reg_fn("a3tasks", kPorts[I].va, &entry<I>, row(kPorts[I].va)->name) : (void)0), ...);
    x32::reg_fn("a4s2", ::game::exe::fn::aiGroups::composePass, compose, "coordinator_compose"); x32::reg_fn("a4s2", ::game::exe::fn::aiPartyBrain::think, party, "party_think"); return true;
}
const bool done = reg(std::make_integer_sequence<int, (int)std::size(kPorts)>{});
}
extern "C" int x64_keep_ai_tasks() { return done; }
extern "C" const x32::Fn k3a_009C18C0 = &::entry<38>; extern "C" void k3_009C18C0(x32::Cpu& c) { k3a_009C18C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_009CDD10 = &::entry<33>; extern "C" void k3_009CDD10(x32::Cpu& c) { k3a_009CDD10(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A2E720 = &::compose; extern "C" void k3_00A2E720(x32::Cpu& c) { k3a_00A2E720(c); }   // K3 direct target (batch 6: adapter of this module)
