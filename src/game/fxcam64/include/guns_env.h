// Shim (claude2 b15b16_bit64): ..\..\..\..\migrate\b15_particles\src\particles_core.h and ..\b16_camera\src\camera_core.h do
// #include "guns_env.h". MSVC searches the header's own directory (src, no copy), then the directories of the files that
// included it (this one: lg_fxcam64.h), then /I. bsp_ultra and bsp_logic64 have MOD\migrate\guns\include (another
// guns_env.h) on /I: this shim wins inside lg_fxcam64.h only. Put this folder LAST on /I (else guns .cpp files take it). The real header is Codex's copy, unchanged (b15 and b16 copies are identical, MD5 B9D26BC8).
#pragma once
#if __has_include("../../camera/include/guns_env.h")
#include "../../camera/include/guns_env.h"
#else   // folder MOD\migrate\<x>\include (review_b15b16_bit64)
#include "../../camera/include/guns_env.h"
#endif
