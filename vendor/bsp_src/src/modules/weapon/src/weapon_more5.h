// weapon_more5.h - luot 5 (11/12): gom cac nhom weapon_more5_<g>.h (g = a..h), moi nhom trong namespace weapon::w5<g>.
// Build 1 nhom rieng: build.ps1 -OutDir build_5<g> -Defs "-DW5_ONLY -DW5_<G>". Mac dinh (khong W5_ONLY) = gom tat ca nhom co file.
// CHUA THU TRONG GAME.
#pragma once
#include "weapon_more4.h"

#if (!defined(W5_ONLY) || defined(W5_A)) && __has_include("weapon_more5_a.h")
#include "weapon_more5_a.h"
#define W5_HAS_A 1
#endif
#if (!defined(W5_ONLY) || defined(W5_B)) && __has_include("weapon_more5_b.h")
#include "weapon_more5_b.h"
#define W5_HAS_B 1
#endif
#if (!defined(W5_ONLY) || defined(W5_C)) && __has_include("weapon_more5_c.h")
#include "weapon_more5_c.h"
#define W5_HAS_C 1
#endif
#if (!defined(W5_ONLY) || defined(W5_D)) && __has_include("weapon_more5_d.h")
#include "weapon_more5_d.h"
#define W5_HAS_D 1
#endif
#if (!defined(W5_ONLY) || defined(W5_E)) && __has_include("weapon_more5_e.h")
#include "weapon_more5_e.h"
#define W5_HAS_E 1
#endif
#if (!defined(W5_ONLY) || defined(W5_F)) && __has_include("weapon_more5_f.h")
#include "weapon_more5_f.h"
#define W5_HAS_F 1
#endif
#if (!defined(W5_ONLY) || defined(W5_G)) && __has_include("weapon_more5_g.h")
#include "weapon_more5_g.h"
#define W5_HAS_G 1
#endif
#if (!defined(W5_ONLY) || defined(W5_H)) && __has_include("weapon_more5_h.h")
#include "weapon_more5_h.h"
#define W5_HAS_H 1
#endif

namespace weapon {
template <class E>
inline int weapon_call_more5(int fn, E& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
#ifdef W5_HAS_A
    if (w5a::weapon_call_more5(fn, e, self, a, n, eax, st0) == 0) return 0;
#endif
#ifdef W5_HAS_B
    if (w5b::weapon_call_more5(fn, e, self, a, n, eax, st0) == 0) return 0;
#endif
#ifdef W5_HAS_C
    if (w5c::weapon_call_more5(fn, e, self, a, n, eax, st0) == 0) return 0;
#endif
#ifdef W5_HAS_D
    if (w5d::weapon_call_more5(fn, e, self, a, n, eax, st0) == 0) return 0;
#endif
#ifdef W5_HAS_E
    if (w5e::weapon_call_more5(fn, e, self, a, n, eax, st0) == 0) return 0;
#endif
#ifdef W5_HAS_F
    if (w5f::weapon_call_more5(fn, e, self, a, n, eax, st0) == 0) return 0;
#endif
#ifdef W5_HAS_G
    if (w5g::weapon_call_more5(fn, e, self, a, n, eax, st0) == 0) return 0;
#endif
#ifdef W5_HAS_H
    if (w5h::weapon_call_more5(fn, e, self, a, n, eax, st0) == 0) return 0;
#endif
    (void)fn; (void)e; (void)self; (void)a; (void)n; (void)eax; (void)st0;
    return 1;
}
}  // namespace weapon
