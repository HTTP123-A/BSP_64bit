#pragma once
#include <windows.h>

static double now() { LARGE_INTEGER f, t; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&t); return double(t.QuadPart) * 1e6 / double(f.QuadPart); }
