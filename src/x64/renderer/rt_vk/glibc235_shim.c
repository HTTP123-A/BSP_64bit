/* glibc235_shim.c - plan M7: the package must start on Ubuntu 22.04 (glibc 2.35, pctest) though it is built on big (24.04, glibc 2.39, g++ 13).
 * What big's headers and static libstdc++ ask for that 2.35 lacks (objdump -T of bsp_boot_rows and DXVK-native, 22.12):
 *   GLIBC_2.38 __isoc23_strtol/strtoul/strtoll/strtoull/sscanf/vsscanf  (C++ with _GNU_SOURCE on 2.38 headers: the C23 forms, "0b" prefixes)
 *   GLIBC_2.38 fmod, fmodf                                              (libm's new symbol version)
 *   GLIBC_2.36 arc4random                                               (static libstdc++'s std::random_device)
 * This file is compiled as plain C11 (no _GNU_SOURCE: the old strtol/sscanf names) with -fvisibility=hidden and linked into each package ELF file:
 * the link takes these definitions and the file asks glibc for nothing newer than 2.35. fmod/fmodf: -Wl,--wrap=fmod,--wrap=fmodf, the old version
 * by .symver. Differences: binary "0b" literals in strtol and %b in scanf are not read (the game and DXVK do not use them).
 * Check: bsppkg.py verify (GLIBC limit 2.35) on the package; the 22.04 container run of m7_run.sh. */
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/random.h>

long __isoc23_strtol(const char* s, char** e, int b) { return strtol(s, e, b); }   // lp64-ok: glibc 2.38 ABI shim, long is its type
unsigned long __isoc23_strtoul(const char* s, char** e, int b) { return strtoul(s, e, b); }   // lp64-ok: glibc 2.38 ABI shim
long long __isoc23_strtoll(const char* s, char** e, int b) { return strtoll(s, e, b); }
unsigned long long __isoc23_strtoull(const char* s, char** e, int b) { return strtoull(s, e, b); }
int __isoc23_vsscanf(const char* s, const char* f, va_list a) { return vsscanf(s, f, a); }
int __isoc23_sscanf(const char* s, const char* f, ...) { va_list a; va_start(a, f); const int r = vsscanf(s, f, a); va_end(a); return r; }

uint32_t arc4random(void) { uint32_t v = 0; while (getrandom(&v, sizeof v, 0) != (ssize_t)sizeof v) {} return v; }

double fmod_235(double, double);
float fmodf_235(float, float);
__asm__(".symver fmod_235, fmod@GLIBC_2.2.5");
__asm__(".symver fmodf_235, fmodf@GLIBC_2.2.5");
double __wrap_fmod(double a, double b) { return fmod_235(a, b); }
float __wrap_fmodf(float a, float b) { return fmodf_235(a, b); }
