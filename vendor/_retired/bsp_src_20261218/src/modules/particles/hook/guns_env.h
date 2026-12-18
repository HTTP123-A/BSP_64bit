// Shim (B15/B16 shadow 08/12): src\particles_core.h does #include "guns_env.h". MSVC searches the directory of that header
// (src, no copy there), then the directories of the files that included it (src, then hook = this file), then /I.
// So this shim wins over MOD\migrate\guns\include\guns_env.h, which bsp_ultra has on its include path.
// The real header is Codex's copy, unchanged: ..\include\guns_env.h.
#pragma once
#include "../include/guns_env.h"
