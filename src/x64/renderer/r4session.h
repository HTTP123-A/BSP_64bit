// r4session.h - forced include (/FI) of every unit of the renderer (renderer/build.py). G6.3: the renderer keeps its whole state in globals; to start a
// new renderer after a lost device without loading a copy of a DLL (the old way, ring.cpp restart), its globals must go back to the state of a fresh load:
//   - initialised data   -> section .r4d  (copied at the first start, copied back at a reset)
//   - zero data          -> section .r4b  (zeroed at a reset; thread-safe static guards live here too, so function statics start again)
//   - dynamic initialisers -> .r4i$m, run by r4session.cpp (not by the CRT), destructors registered with r4_atexit instead of atexit
// Same code in bsp_r4.dll and in the static renderer of boot.exe. r4session.cpp itself is compiled without this file.
#pragma once
extern "C" int __cdecl r4_atexit(void(__cdecl* f)(void));
#pragma section(".r4i$m", read)
#pragma init_seg(".r4i$m", r4_atexit)
#pragma data_seg(".r4d")
#pragma bss_seg(".r4b")
