// vfsa_r4_sites.inc - round 4: includes vfsa_r4_<k>_<tag>_sites.inc (guard VFSA_R4_ONLY, see vfsa_r4.h).
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 1) && __has_include("vfsa_r4_1_sfent_sites.inc")
#include "vfsa_r4_1_sfent_sites.inc"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 2) && __has_include("vfsa_r4_2_sfread_sites.inc")
#include "vfsa_r4_2_sfread_sites.inc"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 3) && __has_include("vfsa_r4_3_resolve_sites.inc")
#include "vfsa_r4_3_resolve_sites.inc"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 4) && __has_include("vfsa_r4_4_sessmsg_sites.inc")
#include "vfsa_r4_4_sessmsg_sites.inc"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 5) && __has_include("vfsa_r4_5_arch_sites.inc")
#include "vfsa_r4_5_arch_sites.inc"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 6) && __has_include("vfsa_r4_6_sound_sites.inc")
#include "vfsa_r4_6_sound_sites.inc"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 7) && __has_include("vfsa_r4_7_res_sites.inc")
#include "vfsa_r4_7_res_sites.inc"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 8) && __has_include("vfsa_r4_8_vfs_sites.inc")
#include "vfsa_r4_8_vfs_sites.inc"
#endif
