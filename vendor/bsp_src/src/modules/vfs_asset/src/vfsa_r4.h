// vfsa_r4.h - round 4 aggregator (port_vfs_asset_1211 luot 4, 11/12/2026). CHUA THU trong game.
// One header per worker: vfsa_r4_<k>_<tag>.h. Build with /DVFSA_R4_ONLY=<k> to compile only worker k (parallel
// work); default (0) = all. Same guard in vfsa_r4_ref.inc / _game.inc / _sites.inc, tools/r4sel.py (python side).
#pragma once
#include "vfsa_r3.h"
#ifndef VFSA_R4_ONLY
#define VFSA_R4_ONLY 0
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 1) && __has_include("vfsa_r4_1_sfent.h")
#include "vfsa_r4_1_sfent.h"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 2) && __has_include("vfsa_r4_2_sfread.h")
#include "vfsa_r4_2_sfread.h"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 3) && __has_include("vfsa_r4_3_resolve.h")
#include "vfsa_r4_3_resolve.h"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 4) && __has_include("vfsa_r4_4_sessmsg.h")
#include "vfsa_r4_4_sessmsg.h"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 5) && __has_include("vfsa_r4_5_arch.h")
#include "vfsa_r4_5_arch.h"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 6) && __has_include("vfsa_r4_6_sound.h")
#include "vfsa_r4_6_sound.h"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 7) && __has_include("vfsa_r4_7_res.h")
#include "vfsa_r4_7_res.h"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 8) && __has_include("vfsa_r4_8_vfs.h")
#include "vfsa_r4_8_vfs.h"
#endif
