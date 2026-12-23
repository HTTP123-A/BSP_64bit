// test_compat.h - linux_m5: the few MSVC CRT words test/autostart.cpp uses that compat_gcc.h has not (forced in by boot.mk's o/test_% rule only)
#pragma once
#include <cstring>
#include <cerrno>
inline int strcpy_s(char* d, size_t n, const char* s) { if (!d || !s || !n) return EINVAL; const size_t k = strlen(s); if (k >= n) { *d = 0; return ERANGE; } memcpy(d, s, k + 1); return 0; }
