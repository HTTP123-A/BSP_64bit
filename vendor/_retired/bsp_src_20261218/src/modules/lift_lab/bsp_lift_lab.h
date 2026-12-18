// bsp_lift_lab.h (L 13/12): TEST COPIES ONLY. Lets the installers hook machine lifts that have no HOOKABLE flag because the
// offline harness could not decide ("INCONCLUSIVE", "behavior unverified", "no evidence"): the game itself is the test.
// The list comes from <exe folder>\lift_lab.txt (one hex address per line, '#' = comment), read by
// src/ultra/features/lift_lab.cpp before the installers run. No file = empty list = exactly the old behaviour.
// Every other gate stays: byte check, kept registers, live-in list, exclude=, seh=, groups=.
#pragma once
#include <cstdint>
namespace liftlab {
inline uint32_t g_va[4096];
inline int g_n = 0;
inline bool Has(uint32_t va) { for (int i = 0; i < g_n; ++i) if (g_va[i] == va) return true; return false; }
// ax 13/12: the rows of tiers 2 (undecided), 3 (memory, ax rows only), 4 (multiplayer), 5 (writers) that the ini switched on. Only these may pass
// a module's own no-hook / hold / seh list and ret_bad.inc: each of them was looked at one by one (agents/claude3/ax_undecided_1312/results.tsv).
inline uint32_t g_force[2048];
inline int g_nf = 0;
// b8 13/12 (agents/claude3/big8_rest_1312): functions of the [lift_lab] b8_* switches that are on. module = hooked by the module's own installer, else by
// b8_install.cpp; only that installer may hook the address. These rows pass ret_bad / livein_bad / inner_patch.inc: the fault named there was repaired.
// xlive = only with our own offline xlive stub. pop = ret N of the exe, keep = registers the hook gives back (2 edx, 4 ecx; with them xmm0-7), 0 = plain jump.
struct B8Row { uint32_t va; int tier; bool module, xlive; unsigned pop, keep; };
inline const B8Row* g_b8[256];
inline int g_nb8 = 0;
inline const B8Row* B8(uint32_t va) { for (int i = 0; i < g_nb8; ++i) if (g_b8[i]->va == va) return g_b8[i]; return nullptr; }
inline bool Force(uint32_t va) { for (int i = 0; i < g_nf; ++i) if (g_force[i] == va) return true; return false; }
}
