// mg_install.cpp (L 11/12): installs the claude3 math_geom port (modules/math_geom, job port_math_geom_1211: 95 sites of
// 117 functions - Transform/pose tree, vectors, matrices, geometry, RNG; harness PC53 0 off, PC24 3 cases at 1 ULP in
// x87-overflow matrices, within the 11/12 tolerance rule). L re-checked all 95 rows with tools/hookcheck.py against
// out/game/bsp_hybrid.exe: prologue bytes, every reachable ret == pop, live-in registers, no SEH prologue. Left out:
//   - B6DBC0 / B6DBE0 / B6DAE0: virtual tail jump (jmp [reg+x]) - return not verifiable;
//   - the trivial leaves (abs, equals, copy, add, sub: the hook costs more than the work, job advice) unless leaves=1.
// Installs after camera_input and physics_port: their 12 shared addresses stay theirs (HookJmp refuses the second hook).
// [math_geom] replace=1 (default 0 = nothing), leaves=1 to add the trivial leaves, skip=<VAs> to leave
// chosen sites to the exe (o_port_entry_cost). CHUA THU in game.
#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

extern "C" {
struct Mg32Site { uint32_t addr; uint8_t pop; uint8_t n; uint8_t prolog[16]; void* entry; const char* name; };
extern const Mg32Site mg32_sites[];
extern const int mg32_nsites;
extern volatile long mg32_calls[128];
extern volatile long mg32_pc53[128];
extern int mg32_clean_matrices;
extern volatile int mg32_lift_checks;   // mg_game32.cpp (o_port_entry_cost step a): 1 = LOCK counters (today), 0 = plain
}

extern "C" void mg32_log_clean_setlocal() { ultra::Log("math_geom: clean_cpp camera_matrices first set-local call"); }

namespace ultra::mgport {
namespace {
const uint32_t kNoHook[] = {::game::exe::fn::other::BSP_Transform_InvalidateBoundsAndNotifyGroup, ::game::exe::fn::other::BSP_Transform_NotifyWorldChanged, ::game::exe::fn::scene::setNodeWorldPosition};   // virtual tail jump
const uint32_t kLeaf[] = {::game::exe::fn::other::BSP_Math_AbsFloat, ::game::exe::fn::physics::Float_Equals, ::game::exe::fn::other::BSP_Vector3_ExactEquals, ::game::exe::fn::other::BSP_Vector4_ExactEquals, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, ::game::exe::fn::other::BSP_Vector3f_AddInPlace, ::game::exe::fn::other::BSP_Vector3f_SubtractTo, ::game::exe::fn::menu::Vector3f_Sub, ::game::exe::fn::render::vector4_add,
                          ::game::exe::fn::other::BSP_matrix_add_00b6d630, ::game::exe::fn::other::BSP_Matrix44_NotEqual};   // abs, float/vec3/vec4 equals, m4 copy, vec3 add/sub/sub2, vec4/m4 add, m4 !=
bool In(const uint32_t* a, size_t n, uint32_t v) { for (size_t i = 0; i < n; i++) if (a[i] == v) return true; return false; }
// o_port_entry_cost step d: [math_geom] skip=<exe VAs, hex, comma or space separated> leaves those functions to the exe
// (no hook). Default empty = no change. For the functions that stay slower than the exe even after the cheap entry.
bool InList(const char* list, uint32_t v) {
    for (const char* p = list; *p;) {
        char* end = nullptr;
        const unsigned long x = strtoul(p, &end, 16);
        if (end == p) { ++p; continue; }
        if (x == v) return true;
        p = end;
    }
    return false;
}
volatile LONG g_ok;
void Comp(CompStats& s) {
    long long n = 0, p53 = 0; int used = 0;
    for (int k = 0; k < 128; k++) { n += mg32_calls[k]; p53 += mg32_pc53[k]; used += mg32_calls[k] > 0; }
    s.calls = n; s.mode = "replace";
    Log("BSPCHECK mathport_hooked=%ld mathport_calls=%lld mathport_used=%d mathport_pc53=%lld", g_ok, n, used, p53);
}
}  // namespace

void Install() {
    if (!IniInt("math_geom", "replace", 0)) return;
    // o_port_entry_cost step a: read ONCE, before the first HookJmp (no entry can run yet). Same key as job k.
    mg32_clean_matrices = IniInt("clean_cpp", "camera_matrices", 0);
    mg32_lift_checks = IniInt("hook", "lift_checks", 0) != 0 ? 1 : 0;
    const bool leaves = IniInt("math_geom", "leaves", 0) != 0;
    char skip[1024];
    IniString("math_geom", "skip", "", skip, sizeof skip);
    int ok = 0, bad = 0, out = 0, leafOff = 0, skipped = 0;
    for (int k = 0; k < mg32_nsites; k++) {
        const Mg32Site& s = mg32_sites[k];
        if (In(kNoHook, _countof(kNoHook), s.addr) && !::liftlab::Has(s.addr)) { ++out; continue; }
        if (!leaves && In(kLeaf, _countof(kLeaf), s.addr) && !::liftlab::Has(s.addr)) { ++leafOff; continue; }
        if (InList(skip, s.addr)) { ++skipped; continue; }
        char nm[96]; snprintf(nm, sizeof nm, "math_geom %s", s.name);
        if (HookJmpCounted(nm, s.addr, s.prolog, s.n, s.entry, &mg32_calls[k])) ++ok; else ++bad;
    }
    g_ok = ok;
    Log("math_geom port: %d of %d sites REPLACED by the C++ port (%d not hookable, %d trivial leaves off - leaves=1, %d refused/failed: shared with an earlier port, %d left to the exe by skip=) - claude3 port_math_geom_1211, lift_checks=%d, CHUA THU",
        ok, mg32_nsites, out, leafOff, bad, skipped, (int)mg32_lift_checks);
    if (ok) CompRegister("mathport", "replace", &Comp);
}
}  // namespace ultra::mgport
