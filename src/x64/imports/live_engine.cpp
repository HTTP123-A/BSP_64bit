// live_engine.cpp - the 64-bit mixer of BSP.exe, unchanged: audio/au_engine.cpp = BSP_Source src/audio64/fmod/host/au_engine.cpp after its build step patch_engine.py
// (FMOD's measured pan law, deferred 3D setters). audio/ holds copies only; to update, copy again and run that script.
// One local change (linux_p P3, 21.12): the late-callback meter reads std::chrono::steady_clock instead of QueryPerformanceCounter (no windows.h), so the
// same file builds on Linux (clean/linux/media). Also extras/nodes/ma_reverb_node/verblib.h sizes its buffers in double, not long double (gcc: 80 bits,
// one allpass a frame longer than on Windows). Keep both when copying again.
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable : 4244 4267 4305 4996)
#include "audio/au_engine.cpp"
