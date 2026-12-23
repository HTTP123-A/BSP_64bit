// glibc_compat.cpp - lets a binary linked on big (Ubuntu 24.04, glibc 2.39) run on a40 (Ubuntu 22.04, glibc 2.35): bsp_native_a40 (native.mk).
// Objects compiled against glibc >= 2.38 headers call the C23 forms __isoc23_strto* / __isoc23_*sscanf and the new fmod@GLIBC_2.38.
// Here they go to the old symbols, which every glibc since 2.2.5 has (same behaviour for the game's inputs: the C23 forms differ only
// for "0b" binary prefixes, which the game never parses). libstdc++ and libgcc are linked statically (-static-libstdc++ -static-libgcc).
// Check: objdump -T bsp_native_a40 | grep -E 'GLIBC_2\.(3[6-9])' must print nothing (native_run_a40.sh does it).
// No <cstdlib>/<cstdio>: with glibc 2.38 headers they turn strtol into __isoc23_strtol (this file would call itself). The old functions
// are declared here under their plain symbol names (asm labels), which bind to the only version they have.
#include <cstdarg>

extern "C" {
struct _IO_FILE;
long o_strtol(const char*, char**, int) __asm__("strtol");
unsigned long o_strtoul(const char*, char**, int) __asm__("strtoul");
long long o_strtoll(const char*, char**, int) __asm__("strtoll");
unsigned long long o_strtoull(const char*, char**, int) __asm__("strtoull");
int o_vsscanf(const char*, const char*, va_list) __asm__("vsscanf");
int o_vfscanf(_IO_FILE*, const char*, va_list) __asm__("vfscanf");
int o_vscanf(const char*, va_list) __asm__("vscanf");
double fmod_old(double, double);
__asm__(".symver fmod_old, fmod@GLIBC_2.2.5");
double fmod(double a, double b) { return fmod_old(a, b); }
long __isoc23_strtol(const char* s, char** e, int b) { return o_strtol(s, e, b); }
unsigned long __isoc23_strtoul(const char* s, char** e, int b) { return o_strtoul(s, e, b); }
long long __isoc23_strtoll(const char* s, char** e, int b) { return o_strtoll(s, e, b); }
unsigned long long __isoc23_strtoull(const char* s, char** e, int b) { return o_strtoull(s, e, b); }
int __isoc23_vsscanf(const char* s, const char* f, va_list a) { return o_vsscanf(s, f, a); }
int __isoc23_sscanf(const char* s, const char* f, ...) { va_list a; va_start(a, f); const int n = o_vsscanf(s, f, a); va_end(a); return n; }
int __isoc23_vfscanf(_IO_FILE* s, const char* f, va_list a) { return o_vfscanf(s, f, a); }
int __isoc23_fscanf(_IO_FILE* s, const char* f, ...) { va_list a; va_start(a, f); const int n = o_vfscanf(s, f, a); va_end(a); return n; }
long o_getrandom(void*, unsigned long, unsigned) __asm__("getrandom");
unsigned arc4random(void) { unsigned v = 0; while (o_getrandom(&v, sizeof v, 0) != sizeof v) {} return v; }   // static libstdc++ (std::random_device), glibc 2.36
void arc4random_buf(void* p, unsigned long n) { for (unsigned long d = 0; d < n;) { const long r = o_getrandom(static_cast<char*>(p) + d, n - d, 0); if (r > 0) d += r; } }
int __isoc23_scanf(const char* f, ...) { va_list a; va_start(a, f); const int n = o_vscanf(f, a); va_end(a); return n; }
}
