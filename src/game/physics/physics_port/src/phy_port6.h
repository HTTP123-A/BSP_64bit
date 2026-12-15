// phy_port6.h - luot 6 cua port_physics_1211 (11/12/2026): gom cac file phy_port6_<tag>.h (moi subagent 1 file).
// Moi file dinh nghia template dispatch6_<tag>(e, fn, self, a, n, eax, st0) -> 0 = da xu ly, 1 = khong co ham.
// Build rieng 1 tag: build.ps1 -Tag <tag>  (dinh nghia PHY6_SOLO + PHY6_SOLO_<tag>; cac tag khac bi bo qua).
#pragma once
#include "phy_port5.h"
#if !defined(PHY6_SOLO) || defined(PHY6_SOLO_a831840)
#include "phy_port6_a831840.h"
#define PHY6_HAS_a831840 1
#endif
#if !defined(PHY6_SOLO) || defined(PHY6_SOLO_b81f980)
#include "phy_port6_b81f980.h"
#define PHY6_HAS_b81f980 1
#endif
#if !defined(PHY6_SOLO) || defined(PHY6_SOLO_c7df4f0)
#include "phy_port6_c7df4f0.h"
#define PHY6_HAS_c7df4f0 1
#endif
#if !defined(PHY6_SOLO) || defined(PHY6_SOLO_d937c90)
#include "phy_port6_d937c90.h"
#define PHY6_HAS_d937c90 1
#endif
#if !defined(PHY6_SOLO) || defined(PHY6_SOLO_e9f1bc0)
#include "phy_port6_e9f1bc0.h"
#define PHY6_HAS_e9f1bc0 1
#endif
#if !defined(PHY6_SOLO) || defined(PHY6_SOLO_f4a9bd0)
#include "phy_port6_f4a9bd0.h"
#define PHY6_HAS_f4a9bd0 1
#endif
#if !defined(PHY6_SOLO) || defined(PHY6_SOLO_g84e010)
#include "phy_port6_g84e010.h"
#define PHY6_HAS_g84e010 1
#endif
#if !defined(PHY6_SOLO) || defined(PHY6_SOLO_hmovie)
#include "phy_port6_hmovie.h"
#define PHY6_HAS_hmovie 1
#endif
#if !defined(PHY6_SOLO) || defined(PHY6_SOLO_i9e6e80)
#include "phy_port6_i9e6e80.h"
#define PHY6_HAS_i9e6e80 1
#endif
namespace phy {
template <class E>
int dispatch6(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
#ifdef PHY6_HAS_a831840
    if (!dispatch6_a831840(e, fn, self, a, n, eax, st0)) return 0;
#endif
#ifdef PHY6_HAS_b81f980
    if (!dispatch6_b81f980(e, fn, self, a, n, eax, st0)) return 0;
#endif
#ifdef PHY6_HAS_c7df4f0
    if (!dispatch6_c7df4f0(e, fn, self, a, n, eax, st0)) return 0;
#endif
#ifdef PHY6_HAS_d937c90
    if (!dispatch6_d937c90(e, fn, self, a, n, eax, st0)) return 0;
#endif
#ifdef PHY6_HAS_e9f1bc0
    if (!dispatch6_e9f1bc0(e, fn, self, a, n, eax, st0)) return 0;
#endif
#ifdef PHY6_HAS_f4a9bd0
    if (!dispatch6_f4a9bd0(e, fn, self, a, n, eax, st0)) return 0;
#endif
#ifdef PHY6_HAS_g84e010
    if (!dispatch6_g84e010(e, fn, self, a, n, eax, st0)) return 0;
#endif
#ifdef PHY6_HAS_hmovie
    if (!dispatch6_hmovie(e, fn, self, a, n, eax, st0)) return 0;
#endif
#ifdef PHY6_HAS_i9e6e80
    if (!dispatch6_i9e6e80(e, fn, self, a, n, eax, st0)) return 0;
#endif
    return 1;
}
}  // namespace phy
