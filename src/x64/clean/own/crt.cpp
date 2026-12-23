// crt.cpp - the pure functions of the exe's C library (VC++ 2005, "C" locale) as x64 code: memory, strings, characters, numbers <-> text, mathematics.
// Bodies: own\crt (copies of MOD\migrate\crt and MOD\migrate\lua\vm64\libm, proved against the exe's bytes on the chip). This file reads the guest's
// arguments and puts the result where the exe's function leaves it. Switches in clean\replace.ini: crt_memory, crt_text, crt_math; crt_slow = pow and rand.
// Arguments the exe's function would refuse (it reports and ends the program) and a changed locale go to the translation.
#include "x64/reg_common.inc"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "crt/crt2008_shim.h"
#include "shared/va_places.h"
#if defined(_WIN32)
#include <windows.h>                                                        // unused by the code; kept so the MSVC object stays byte-equal (its .drectve / .rdata order)
#endif
namespace {
using x32::Cpu; using x32::u32; using x32::u16; using x32::u8; using x32::u64; using x32::m32; using x32::gp; using s64 = int64_t; using s64 = int64_t;
namespace k = crt2008;
inline u32 a(const Cpu& c, int i) { return m32(c.esp + 4 + 4 * i); }
inline double ad(const Cpu& c, int i) { return *gp<double>(c.esp + 4 + 4 * i); }
inline char* as(const Cpu& c, int i) { return gp<char>(a(c, i)); }
inline k::wchar16* aw(const Cpu& c, int i) { return gp<k::wchar16>(a(c, i)); }   // 16-bit on every platform (Linux wchar_t is 32-bit)
inline u32 w32(const void* p) { return (u32)(uintptr_t)p; }
template <u32 VA> void old(Cpu& c) { static const x32::Fn f = x32::core_fn(VA); f(c); }
inline bool c_locale() { return m32(0x109DE1C) == 0; }
inline u32 per_thread(Cpu& c) { const u32 ax = c.eax, cx = c.ecx, dx = c.edx, r = x32::gcall(c, 0xC0522E); c.eax = ax; c.ecx = cx; c.edx = dx; return r; }   // _getptd: +8 errno, +0x14 rand
inline void set_errno(Cpu& c, int e) { m32(per_thread(c) + 8) = (u32)e; }
inline void ret64(Cpu& c, u64 v) { c.eax = (u32)v; c.edx = (u32)(v >> 32); }
inline s64 a64(const Cpu& c, int i) { return *gp<s64>(c.esp + 4 + 4 * i); }

// ---- void f(Cpu&) from a result; cdecl: the caller takes the arguments away
#define F_(name) template <u32 VA> void name(Cpu& c)
#define INT_(name, test, result) F_(name) { if (!(test)) return old<VA>(c); c.eax = (u32)(result); c.esp += 4; }
INT_(memcpy_, true, (memmove(as(c, 0), as(c, 1), a(c, 2)), a(c, 0)))      // the exe's memcpy takes overlapping blocks, too
INT_(memset_, true, (memset(as(c, 0), (int)a(c, 1), a(c, 2)), a(c, 0)))
INT_(memcmp_, true, k::memcmp(as(c, 0), as(c, 1), a(c, 2)))
INT_(memchr_, true, w32(k::memchr(as(c, 0), (int)a(c, 1), a(c, 2))))
INT_(memcpy_s_, a(c, 3) == 0 || (a(c, 0) && a(c, 2) && a(c, 1) >= a(c, 3)), k::memcpy_s(as(c, 0), a(c, 1), as(c, 2), a(c, 3)))
INT_(memmove_s_, a(c, 3) == 0 || (a(c, 0) && a(c, 2) && a(c, 1) >= a(c, 3)), k::memmove_s(as(c, 0), a(c, 1), as(c, 2), a(c, 3)))

INT_(strcmp_, true, k::strcmp(as(c, 0), as(c, 1)))
INT_(stricmp_, c_locale() && a(c, 0) && a(c, 1), k::stricmp(as(c, 0), as(c, 1)))
INT_(strnicmp_, c_locale() && a(c, 0) && a(c, 1) && a(c, 2) <= 0x7FFFFFFF, k::strnicmp(as(c, 0), as(c, 1), a(c, 2)))
INT_(strncmp_, true, k::strncmp(as(c, 0), as(c, 1), a(c, 2)))
INT_(strchr_, true, w32(k::strchr(as(c, 0), (int)a(c, 1))))
INT_(strrchr_, true, w32(k::strrchr(as(c, 0), (int)a(c, 1))))
INT_(strstr_, true, w32(k::strstr(as(c, 0), as(c, 1))))
INT_(strspn_, true, k::strspn(as(c, 0), as(c, 1)))
INT_(strcspn_, true, k::strcspn(as(c, 0), as(c, 1)))
INT_(strpbrk_, true, w32(k::strpbrk(as(c, 0), as(c, 1))))
INT_(strncpy_, true, w32(k::strncpy(as(c, 0), as(c, 1), a(c, 2))))
INT_(strncat_, true, w32(k::strncat(as(c, 0), as(c, 1), a(c, 2))))
// text that does not fit makes the exe end the program: first look, then write
INT_(strcpy_s_, a(c, 0) && a(c, 1) && a(c, 2) && strnlen(as(c, 2), a(c, 1)) < a(c, 1), k::strcpy_s(as(c, 0), a(c, 1), as(c, 2)))
inline bool cat_fits(const Cpu& c) { if (!a(c, 0) || !a(c, 1) || !a(c, 2)) return false; const size_t n = a(c, 1), h = strnlen(as(c, 0), n); return h < n && strnlen(as(c, 2), n - h) < n - h; }
INT_(strcat_s_, cat_fits(c), k::strcat_s(as(c, 0), a(c, 1), as(c, 2)))
INT_(wcsncmp_, true, k::wcsncmp(aw(c, 0), aw(c, 1), a(c, 2)))
INT_(wcschr_, true, w32(k::wcschr(aw(c, 0), (k::wchar16)a(c, 1))))
INT_(wcscspn_, true, k::wcscspn(aw(c, 0), aw(c, 1)))
INT_(wcsncpy_, true, w32(k::wcsncpy(aw(c, 0), aw(c, 1), a(c, 2))))
INT_(wcsicmp_, c_locale() && a(c, 0) && a(c, 1), k::wcsicmp(aw(c, 0), aw(c, 1)))
INT_(wcsstr_, true, w32(k::wcsstr(aw(c, 0), aw(c, 1))))
#define CH_(n) INT_(n##_, c_locale() && a(c, 0) + 1 <= 256, k::n((int)a(c, 0)))
CH_(isupper) CH_(islower) CH_(isdigit) CH_(isspace) CH_(ispunct) CH_(iscntrl) CH_(isxdigit) CH_(isalpha) CH_(isalnum) CH_(toupper) CH_(tolower)
// iswdigit 0xBFD51A: its only caller is dead code, the lifter did not translate it
INT_(iswspace_, c_locale(), k::iswspace((wchar_t)a(c, 0)))
F_(atol_) { if (!c_locale() || !a(c, 0)) return old<VA>(c); int er = 0; c.eax = (u32)k::strtol(as(c, 0), nullptr, 10, &er); if (er) set_errno(c, er); c.esp += 4; }
INT_(itoa_, a(c, 1) && a(c, 2) - 2 <= 34, w32(k::itoa((int)a(c, 0), as(c, 1), (int)a(c, 2))))
F_(strtol_) {
    const u32 base = a(c, 2); if (!c_locale() || !a(c, 0) || (base && base - 2 > 34)) return old<VA>(c);
    char* e = nullptr; int er = 0; const int32_t v = k::strtol(as(c, 0), &e, (int)base, &er); if (er) return old<VA>(c); if (a(c, 1)) m32(a(c, 1)) = w32(e); c.eax = (u32)v; c.esp += 4;
}
F_(strtod_) {
    if (!c_locale() || !a(c, 0)) return old<VA>(c);
    char* e = nullptr; int er = 0; const double v = k::strtod(as(c, 0), &e, &er); if (er) return old<VA>(c); if (a(c, 1)) m32(a(c, 1)) = w32(e); x64::push_st0(c, v); c.esp += 4;
}
F_(atof_) { if (!c_locale() || !a(c, 0)) return old<VA>(c); x64::push_st0(c, k::atof(as(c, 0))); c.esp += 4; }
F_(strerror_) {                                                            // the exe's buffer of this thread; its first use makes the buffer
    const u32 t = m32(per_thread(c) + 0x24); if (!t) return old<VA>(c);
    k::strcpy_s(gp<char>(t), 0x86, k::strerror((int)a(c, 0))); c.eax = t; c.esp += 4;
}
F_(srand_) { m32(per_thread(c) + 0x14) = a(c, 0); c.esp += 4; }
F_(rand_) { u32& s = m32(per_thread(c) + 0x14); s = s * 214013u + 2531011u; c.eax = (s >> 16) & 0x7FFF; c.esp += 4; }
struct GuestCmp { Cpu* c; u32 fn, ctx; };
int cmp2(void* p, const void* x, const void* y) { const GuestCmp& g = *(const GuestCmp*)p; return (int)x32::gcall(*g.c, g.fn, {w32(x), w32(y)}); }
int cmp3(void* p, const void* x, const void* y) { const GuestCmp& g = *(const GuestCmp*)p; return (int)x32::gcall(*g.c, g.fn, {g.ctx, w32(x), w32(y)}); }
F_(qsort_) { if (!a(c, 0) || !a(c, 2) || !a(c, 3)) return old<VA>(c); GuestCmp g{&c, a(c, 3), 0}; k::qsort_ctx(as(c, 0), a(c, 1), a(c, 2), &cmp2, &g); c.esp += 4; }
F_(qsort_s_) { if (!a(c, 0) || !a(c, 2) || !a(c, 3)) return old<VA>(c); GuestCmp g{&c, a(c, 3), a(c, 4)}; k::qsort_ctx(as(c, 0), a(c, 1), a(c, 2), &cmp3, &g); c.esp += 4; }

// ---- printf / scanf: the guest's argument list has 4-byte numbers and pointers and 8-byte doubles; x64 has one 8-byte place for each
#if defined(_MSC_VER)
struct Args { u64 v[128]; int n = 0; bool ok = true; void put(u64 x) { if (n < 128) v[n++] = x; else ok = false; } va_list list() { return (va_list)v; } };
#else
struct Args { u64 v[128]; int n = 0; bool ok = true; VaPlaces places; void put(u64 x) { if (n < 128) v[n++] = x; else ok = false; } std::decay_t<va_list> list() { return places.over(v); } };
#endif
void printf_args(Args& r, const char* f, u32 sp) {
    const auto word = [&] { const u32 v = m32(sp); sp += 4; r.put(v); };
    while (*f) {
        if (*f++ != '%') continue;
        while (*f && strchr("-+ #0", *f)) ++f;
        const auto number = [&] { if (*f == '*') { ++f; word(); } else while (*f >= '0' && *f <= '9') ++f; };
        number(); if (*f == '.') { ++f; number(); }
        bool is64 = false;
        for (;;) {
            if (*f == 'l' && f[1] == 'l') { is64 = true; f += 2; } else if (*f && strchr("hlwL", *f)) ++f;
            else if (*f == 'I' && f[1] == '6' && f[2] == '4') { is64 = true; f += 3; } else if (*f == 'I' && f[1] == '3' && f[2] == '2') { is64 = false; f += 3; }
            else if (*f == 'I' && f[1] && strchr("diouxX", f[1])) ++f; else break;
        }
        const char t = *f; if (!t) return; ++f;
        if (strchr("eEfgG", t)) { r.put(*gp<u64>(sp)); sp += 8; }
        else if (strchr("diouxX", t)) { if (is64) { r.put(*gp<u64>(sp)); sp += 8; } else word(); }
        else if (strchr("cCsSp", t)) word();
        else if (strchr("naA", t)) { r.ok = false; return; }                // %n ends the program in the exe, %a is not proved
    }
}
void scanf_args(Args& r, const char* f, u32 sp, bool secure) {
    const auto word = [&] { const u32 v = m32(sp); sp += 4; r.put(v); };
    while (*f) {
        if (*f++ != '%') continue;
        bool drop = false;
        for (;; ++f) {
            if (*f == '*') drop = true; else if (*f == 'I' && ((f[1] == '6' && f[2] == '4') || (f[1] == '3' && f[2] == '2'))) f += 2;
            else if (!((*f >= '0' && *f <= '9') || (*f && strchr("hlLFN", *f)))) break;
        }
        const char t = *f; if (!t) return; ++f;
        if (strchr("wCS", t) || (f[-2] == 'l' && strchr("cs[", t))) { r.ok = false; return; }   // wide text into a narrow list: not proved
        if (t == '[') { if (*f == '^') ++f; if (*f == ']') ++f; while (*f && *f != ']') ++f; if (!*f) { r.ok = false; return; } ++f; }
        if (drop || !strchr("cs[ixXpduonefgEG", t)) continue;
        word(); if (secure && strchr("cs[", t)) word();
    }
}
F_(sprintf_) { Args r; if (!c_locale() || !a(c, 0) || !a(c, 1) || (printf_args(r, as(c, 1), c.esp + 12), !r.ok)) return old<VA>(c); c.eax = (u32)k::vsprintf(as(c, 0), as(c, 1), r.list()); c.esp += 4; }
// too little room ends the program in the exe: written into a buffer of our own first, so that the translation finds its own untouched
template <u32 VA, bool LIST> void sprintf_s_(Cpu& c) {
    Args r; if (!c_locale() || !a(c, 0) || !a(c, 1) || !a(c, 2) || (printf_args(r, as(c, 2), LIST ? a(c, 3) : c.esp + 16), !r.ok)) return old<VA>(c);
    char b[4096]; const u32 room = a(c, 1); const int n = k::vsprintf_s(b, room < sizeof b ? room : sizeof b, as(c, 2), r.list()); if (n < 0) return old<VA>(c);
    memcpy(as(c, 0), b, (size_t)n + 1); c.eax = (u32)n; c.esp += 4;
}
template <u32 VA, bool SECURE> void sscanf_(Cpu& c) {
    Args r; if (!c_locale() || !a(c, 0) || !a(c, 1) || (scanf_args(r, as(c, 1), c.esp + 12, SECURE), !r.ok)) return old<VA>(c);
    c.eax = (u32)k::vsscanf(as(c, 0), as(c, 1), r.list(), SECURE); c.esp += 4;
}

// ---- mathematics: precision from the caller's control word (24 bits on the game thread, 53 on workers); other settings run the translation
inline bool pc(const Cpu& c) { const u32 w = c.cw & 0xF7F; if (w != 0x07F && w != 0x27F) return false; k::SetThreadPC(w == 0x07F ? 24 : 53); return true; }
inline double& st(Cpu& c, int i) { return c.st[(c.top + i) & 7]; }
// no number, infinity, next to nothing: the translation answers, it also sets errno and asks the error handler
inline bool plain(double r) { const double m = std::fabs(r); return (m >= 2.3e-308 || m == 0) && m <= 1.79e308; }
#define CI1_(n) F_(ci_##n) { if (!pc(c)) return old<VA>(c); const double r = k::n(st(c, 0)); if (!plain(r)) return old<VA>(c); st(c, 0) = r; c.esp += 4; }
#define CI2_(n) F_(ci_##n) { if (!pc(c)) return old<VA>(c); const double r = k::n(st(c, 1), st(c, 0)); if (!plain(r)) return old<VA>(c); c.top = (c.top + 1) & 7; st(c, 0) = r; c.esp += 4; }
CI1_(sqrt) CI1_(sin) CI1_(cos) CI1_(tan) CI1_(asin) CI1_(acos) CI1_(atan) CI1_(log) CI1_(log10) CI1_(sinh) CI1_(cosh) CI1_(tanh)
CI2_(atan2)
F_(ci_exp) { if (!pc(c)) return old<VA>(c); const double r = k::exp(st(c, 0)); if (!plain(r) || r == 0) return old<VA>(c); st(c, 0) = r; c.esp += 4; }
F_(ci_pow) { if (!pc(c)) return old<VA>(c); const double r = k::pow(st(c, 1), st(c, 0)); if (!plain(r) || r == 0) return old<VA>(c); c.top = (c.top + 1) & 7; st(c, 0) = r; c.esp += 4; }
F_(ci_fmod) {                                                              // the installed exe jumps from here to an fprem loop (EXE_SPEED patch)
    static const bool patched = (k::SetFmodFprem(x32::m8(0xBF857A) == 0xE9), true); (void)patched; if (!pc(c)) return old<VA>(c);
    const double r = k::fmod(st(c, 1), st(c, 0)); if (!plain(r)) return old<VA>(c); c.top = (c.top + 1) & 7; st(c, 0) = r; c.esp += 4;
}
F_(floor_) { x64::push_st0(c, k::floor(ad(c, 0))); c.esp += 4; }
F_(ceil_) { x64::push_st0(c, k::ceil(ad(c, 0))); c.esp += 4; }
F_(modf_) { double i; const double r = k::modf(ad(c, 0), &i); *gp<double>(a(c, 2)) = i; x64::push_st0(c, r); c.esp += 4; }
F_(frexp_) { int e = 0; const double v = ad(c, 0); if (!k::finite(v)) return old<VA>(c); const double r = k::frexp(v, &e); m32(a(c, 2)) = (u32)e; x64::push_st0(c, r); c.esp += 4; }
F_(finite_) { c.eax = (u32)k::finite(ad(c, 0)); c.esp += 4; }
F_(difftime_) { if (a64(c, 0) < 0 || a64(c, 2) < 0) return old<VA>(c); x64::push_st0(c, k::difftime64(a64(c, 0), a64(c, 2))); c.esp += 4; }
F_(ftol2_sse_) { c.eax = (u32)k::ftol2_sse(st(c, 0)); c.top = (c.top + 1) & 7; c.esp += 4; }
F_(ftol2_) { ret64(c, (u64)k::ftol2(st(c, 0))); c.top = (c.top + 1) & 7; c.esp += 4; }
// ---- 64-bit whole numbers: the callee takes the 16 bytes away. Division by zero stays with the translation (it faults there)
#define I64_(n, pop) F_(n##_) { if (VA != 0xBF7DF0 && !a64(c, 2)) return old<VA>(c); ret64(c, (u64)k::n(a64(c, 0), a64(c, 2))); c.esp += 4 + pop; }
I64_(allmul, 16) I64_(alldiv, 16) I64_(allrem, 16) I64_(aulldiv, 16)
F_(aulldvrm_) { if (!a64(c, 2)) return old<VA>(c); const u64 x = a64(c, 0), y = a64(c, 2), q = x / y, r = x % y; ret64(c, q); c.ecx = (u32)r; c.ebx = (u32)(r >> 32); c.esp += 20; }
F_(allshl_) { ret64(c, (u64)k::allshl((s64)((u64)c.edx << 32 | c.eax), c.ecx & 255)); c.esp += 4; }
F_(aullshr_) { ret64(c, k::aullshr((u64)c.edx << 32 | c.eax, c.ecx & 255)); c.esp += 4; }
F_(div_) { const int x = (int)a(c, 0), y = (int)a(c, 1); if (!y || (x == INT_MIN && y == -1)) return old<VA>(c); c.eax = (u32)(x / y); c.edx = (u32)(x % y); c.esp += 4; }
}
static const bool g_reg = [] {
#define M_(va, f) {va, "crt_memory", #f, &f<va>},
#define T_(va, f) {va, "crt_text", #f, &f<va>},
#define N_(va, f) {va, "crt_math", #f, &f<va>},
    static x32::Rep rows[] = {
        M_(0xBF7680, memcpy_) M_(0xBF87E0, memcpy_) M_(0xBF79F0, memset_) M_(0xC1EF55, memcmp_) M_(0xBFA700, memchr_) M_(0xBF672C, memcpy_s_) M_(0xBF67A7, memmove_s_)
        T_(0xC05920, strcmp_) T_(0xBF7FBF, stricmp_) T_(0xBFAE6B, strnicmp_) T_(0xBF75B3, strncmp_) T_(0xBF86F0, strchr_) T_(0xBF87B0, strrchr_) T_(0xBF9440, strstr_)
        T_(0xBF9840, strspn_) T_(0xBF9A50, strcspn_) T_(0xBFF1D0, strpbrk_) T_(0xBF9280, strncpy_) T_(0xBFB7B0, strncat_) T_(0xBF93A4, strcpy_s_) T_(0xBF97CB, strcat_s_)
        T_(0xBFDCB7, wcsncmp_) T_(0xBFD6C1, wcschr_) T_(0xC0382C, wcscspn_) T_(0xBFAEEF, wcsncpy_) T_(0xC03A39, wcsicmp_) T_(0xBFD341, wcsstr_)
        T_(0xBFD7B1, isupper_) T_(0xBFD829, islower_) T_(0xBFD8A1, isdigit_) T_(0xBFD998, isspace_) T_(0xBFDA10, ispunct_) T_(0xBFDC05, iscntrl_) T_(0xBFD91E, isxdigit_)
        T_(0xBFD737, isalpha_) T_(0xBFDA8D, isalnum_) T_(0xBF924E, toupper_) T_(0xBF9611, tolower_) T_(0xBFD562, iswspace_)
        T_(0xBF83F1, atol_) T_(0xBF8417, atol_) T_(0xBF9010, itoa_) T_(0xC03468, strtol_) T_(0xC0373C, strtod_) T_(0xBFA66C, atof_) T_(0xBFFA8A, strerror_)
        T_(0xBF98C2, srand_) T_(0xBFC350, qsort_) T_(0xBFBF10, qsort_s_) T_(0xBF7A6A, sprintf_)
        {0xBF98CF, "crt_slow", "rand", &rand_<0xBF98CF>}, {0xBFEB10, "crt_slow", "pow", &ci_pow<0xBFEB10>},   // right, but slower than the translation: own switch
        {0xBF7AFF, "crt_text", "sprintf_s", &sprintf_s_<0xBF7AFF, false>}, {0xBF7289, "crt_text", "vsprintf_s", &sprintf_s_<0xBF7289, true>},
        {0xBF7533, "crt_text", "sscanf", &sscanf_<0xBF7533, false>},   // sscanf_s 0xBF7573 (one caller) stays translated: it reports a list that is too small in errno
        N_(0xBF7030, ci_sqrt) N_(0xBFE5E0, ci_sin) N_(0xBFE740, ci_cos) N_(0xBFA020, ci_tan) N_(0xBFE870, ci_asin) N_(0xBF9940, ci_acos) N_(0xBF8490, ci_atan) N_(0xBF701A, ci_atan2)
        N_(0xBFEEEC, ci_exp) N_(0xBFA910, ci_log) N_(0xBFEDA0, ci_log10) N_(0xBF857A, ci_fmod) N_(0xBFE6E8, ci_sinh) N_(0xBFE6F2, ci_cosh) N_(0xBFE6F9, ci_tanh)
        N_(0xBF85B0, floor_) N_(0xBFA7B0, ceil_) N_(0xBFE980, modf_) N_(0xBFEF3B, frexp_) N_(0xBFA4EC, finite_) N_(0xBFF210, difftime_) N_(0xBF7420, ftol2_sse_) N_(0xBF7456, ftol2_)
        N_(0xBF7DF0, allmul_) N_(0xBF7D40, alldiv_) N_(0xC1AF90, allrem_) N_(0xC113A0, aulldiv_) N_(0xC0F730, aulldvrm_) N_(0xBF9640, allshl_) N_(0xBFAED0, aullshr_) N_(0xC03DBE, div_)
    };
    for (x32::Rep& r : rows) x32::rep_own(&r);
    return true;
}();
extern "C" int x64_keep_crt2008() { return g_reg; }

#include "crt/crt2008_shim.cpp"
#include "crt/crt2008_fmt.cpp"
#undef FPUSH
#undef small                                                               // words of windows.h
#undef hyper
#undef FPOP
extern "C" {
#include "crt/crt2008_num.c"
#undef FPUSH
#undef small                                                               // words of windows.h
#undef hyper
#undef FPOP
#undef M
#undef A
#include "crt/crt2008_math.c"
}
extern "C" const x32::Fn k3a_00BF672C = &::memcpy_s_<12543788>; extern "C" void k3_00BF672C(x32::Cpu& c) { k3a_00BF672C(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF67A7 = &::memmove_s_<12543911>; extern "C" void k3_00BF67A7(x32::Cpu& c) { k3a_00BF67A7(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF7289 = &::sprintf_s_<12546697,1>; extern "C" void k3_00BF7289(x32::Cpu& c) { k3a_00BF7289(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF7533 = &::sscanf_<12547379,0>; extern "C" void k3_00BF7533(x32::Cpu& c) { k3a_00BF7533(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF75B3 = &::strncmp_<12547507>; extern "C" void k3_00BF75B3(x32::Cpu& c) { k3a_00BF75B3(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF7A6A = &::sprintf_<12548714>; extern "C" void k3_00BF7A6A(x32::Cpu& c) { k3a_00BF7A6A(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF7AFF = &::sprintf_s_<12548863,0>; extern "C" void k3_00BF7AFF(x32::Cpu& c) { k3a_00BF7AFF(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF7FBF = &::stricmp_<12550079>; extern "C" void k3_00BF7FBF(x32::Cpu& c) { k3a_00BF7FBF(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF83F1 = &::atol_<12551153>; extern "C" void k3_00BF83F1(x32::Cpu& c) { k3a_00BF83F1(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF8417 = &::atol_<12551191>; extern "C" void k3_00BF8417(x32::Cpu& c) { k3a_00BF8417(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF86F0 = &::strchr_<12551920>; extern "C" void k3_00BF86F0(x32::Cpu& c) { k3a_00BF86F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF87B0 = &::strrchr_<12552112>; extern "C" void k3_00BF87B0(x32::Cpu& c) { k3a_00BF87B0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF87E0 = &::memcpy_<12552160>; extern "C" void k3_00BF87E0(x32::Cpu& c) { k3a_00BF87E0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF9010 = &::itoa_<12554256>; extern "C" void k3_00BF9010(x32::Cpu& c) { k3a_00BF9010(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF924E = &::toupper_<12554830>; extern "C" void k3_00BF924E(x32::Cpu& c) { k3a_00BF924E(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF9280 = &::strncpy_<12554880>; extern "C" void k3_00BF9280(x32::Cpu& c) { k3a_00BF9280(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF93A4 = &::strcpy_s_<12555172>; extern "C" void k3_00BF93A4(x32::Cpu& c) { k3a_00BF93A4(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF9440 = &::strstr_<12555328>; extern "C" void k3_00BF9440(x32::Cpu& c) { k3a_00BF9440(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF9611 = &::tolower_<12555793>; extern "C" void k3_00BF9611(x32::Cpu& c) { k3a_00BF9611(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF97CB = &::strcat_s_<12556235>; extern "C" void k3_00BF97CB(x32::Cpu& c) { k3a_00BF97CB(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF9840 = &::strspn_<12556352>; extern "C" void k3_00BF9840(x32::Cpu& c) { k3a_00BF9840(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF98C2 = &::srand_<12556482>; extern "C" void k3_00BF98C2(x32::Cpu& c) { k3a_00BF98C2(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF98CF = &::rand_<12556495>; extern "C" void k3_00BF98CF(x32::Cpu& c) { k3a_00BF98CF(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF9A50 = &::strcspn_<12556880>; extern "C" void k3_00BF9A50(x32::Cpu& c) { k3a_00BF9A50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFA4EC = &::finite_<12559596>; extern "C" void k3_00BFA4EC(x32::Cpu& c) { k3a_00BFA4EC(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFA66C = &::atof_<12559980>; extern "C" void k3_00BFA66C(x32::Cpu& c) { k3a_00BFA66C(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFA700 = &::memchr_<12560128>; extern "C" void k3_00BFA700(x32::Cpu& c) { k3a_00BFA700(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFAE6B = &::strnicmp_<12562027>; extern "C" void k3_00BFAE6B(x32::Cpu& c) { k3a_00BFAE6B(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFAEEF = &::wcsncpy_<12562159>; extern "C" void k3_00BFAEEF(x32::Cpu& c) { k3a_00BFAEEF(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFB7B0 = &::strncat_<12564400>; extern "C" void k3_00BFB7B0(x32::Cpu& c) { k3a_00BFB7B0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFBF10 = &::qsort_s_<12566288>; extern "C" void k3_00BFBF10(x32::Cpu& c) { k3a_00BFBF10(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFD737 = &::isalpha_<12572471>; extern "C" void k3_00BFD737(x32::Cpu& c) { k3a_00BFD737(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFD7B1 = &::isupper_<12572593>; extern "C" void k3_00BFD7B1(x32::Cpu& c) { k3a_00BFD7B1(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFD829 = &::islower_<12572713>; extern "C" void k3_00BFD829(x32::Cpu& c) { k3a_00BFD829(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFD8A1 = &::isdigit_<12572833>; extern "C" void k3_00BFD8A1(x32::Cpu& c) { k3a_00BFD8A1(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFD91E = &::isxdigit_<12572958>; extern "C" void k3_00BFD91E(x32::Cpu& c) { k3a_00BFD91E(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFD998 = &::isspace_<12573080>; extern "C" void k3_00BFD998(x32::Cpu& c) { k3a_00BFD998(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFDA10 = &::ispunct_<12573200>; extern "C" void k3_00BFDA10(x32::Cpu& c) { k3a_00BFDA10(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFDA8D = &::isalnum_<12573325>; extern "C" void k3_00BFDA8D(x32::Cpu& c) { k3a_00BFDA8D(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFDC05 = &::iscntrl_<12573701>; extern "C" void k3_00BFDC05(x32::Cpu& c) { k3a_00BFDC05(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFEB10 = &::ci_pow<12577552>; extern "C" void k3_00BFEB10(x32::Cpu& c) { k3a_00BFEB10(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFF1D0 = &::strpbrk_<12579280>; extern "C" void k3_00BFF1D0(x32::Cpu& c) { k3a_00BFF1D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFF210 = &::difftime_<12579344>; extern "C" void k3_00BFF210(x32::Cpu& c) { k3a_00BFF210(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BFFA8A = &::strerror_<12581514>; extern "C" void k3_00BFFA8A(x32::Cpu& c) { k3a_00BFFA8A(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00C0373C = &::strtod_<12597052>; extern "C" void k3_00C0373C(x32::Cpu& c) { k3a_00C0373C(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00C0382C = &::wcscspn_<12597292>; extern "C" void k3_00C0382C(x32::Cpu& c) { k3a_00C0382C(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00C03A39 = &::wcsicmp_<12597817>; extern "C" void k3_00C03A39(x32::Cpu& c) { k3a_00C03A39(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00C05920 = &::strcmp_<12605728>; extern "C" void k3_00C05920(x32::Cpu& c) { k3a_00C05920(c); }   // K3 direct target (batch 6: adapter of this module)
