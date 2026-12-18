// vfsa_r4_game.inc - round 4: includes vfsa_r4_<k>_<tag>_game.inc (guard VFSA_R4_ONLY, see vfsa_r4.h).
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 1) && __has_include("vfsa_r4_1_sfent_game.inc")
#include "vfsa_r4_1_sfent_game.inc"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 2) && __has_include("vfsa_r4_2_sfread_game.inc")
#include "vfsa_r4_2_sfread_game.inc"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 3) && __has_include("vfsa_r4_3_resolve_game.inc")
#include "vfsa_r4_3_resolve_game.inc"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 4) && __has_include("vfsa_r4_4_sessmsg_game.inc")
#include "vfsa_r4_4_sessmsg_game.inc"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 5) && __has_include("vfsa_r4_5_arch_game.inc")
#include "vfsa_r4_5_arch_game.inc"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 6) && __has_include("vfsa_r4_6_sound_game.inc")
#include "vfsa_r4_6_sound_game.inc"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 7) && __has_include("vfsa_r4_7_res_game.inc")
#include "vfsa_r4_7_res_game.inc"
#endif
#if (VFSA_R4_ONLY == 0 || VFSA_R4_ONLY == 8) && __has_include("vfsa_r4_8_vfs_game.inc")
#include "vfsa_r4_8_vfs_game.inc"
#endif
