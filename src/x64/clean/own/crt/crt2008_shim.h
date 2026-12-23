// crt2008_shim.h (B17 CRT, claude2 09/12/2026): C++ replacements for the PURE part (group a) of the MSVC 2008 static
// CRT linked into battlestationspacific.exe. Same results as the exe's own functions (verified on the real CPU by
// tools\crt_check.cpp against the exe code mapped at 0x400000), for x86 and x64 (the 64-bit host / ported logic).
//
// Flag: every group has a bit in the run-time mask (crt2008::SetMask, default CRT2008_SHIM_DEFAULT_MASK = all on).
//   bit on : exe-exact port (this file)        bit off: the host's own CRT (faster, may differ in the last bit /
//                                                       in tie orders / in C-locale corner cases)
// Valid while the exe's CRT would be in the "C" locale (__locale_changed [0x109DE1C] == 0: the game never calls
// setlocale with a name; only Lua os.setlocale could, and no game script does).
// Math: x87 precision of the emulated thread is per thread (SetThreadPC(24|53); default 53 = worker threads, 24 = the
// device/main thread, memory bsp-x87-worker-threads). The 15 transcendental functions forward to the libm_crt2008
// port (..\..\lua\vm64\libm\crt2008_math.c, bit-exact vs real CPU 09/12).
#pragma once
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cwchar>

#ifndef CRT2008_SHIM_DEFAULT_MASK
#define CRT2008_SHIM_DEFAULT_MASK 0xFFFFFFFFu
#endif

namespace crt2008 {

// The game's wide strings are 16-bit (MSVC wchar_t). On Linux wchar_t is 32-bit, so the judge/Linux host would read and write twice the bytes
// (heap overrun of every wcsncpy into a pool block, fault-sim heap rows 18.12). wchar16 is 16-bit on every platform; on Windows it stays wchar_t.
#ifdef _WIN32
using wchar16 = wchar_t;
#else
using wchar16 = char16_t;
#endif

enum Group : uint32_t {
    kMath = 1u << 0,    // sqrt floor ceil _ftol2(_sse) _finite _isnan + sin..fmod (libm_crt2008)
    kInt64 = 1u << 1,   // _allmul _alldiv _allrem _aulldiv _aullrem _allshl _allshr _aullshr div
    kMem = 1u << 2,     // memcpy memmove memset memcmp memchr memcpy_s memmove_s
    kStr = 1u << 3,     // strcmp strchr strrchr strstr strspn strcspn strpbrk strncpy _stricmp wcs*
    kCtype = 1u << 4,   // isxxx toupper tolower ("C" locale table copied from the exe)
    kConv = 1u << 5,    // atoi atol strtol _itoa
    kRand = 1u << 6,    // rand srand (per-thread state, LCG 214013 / 2531011)
    kSort = 1u << 7,    // qsort (MSVC 2008 algorithm: equal elements end in the same order as in the exe)
    kFmt = 1u << 8,     // sprintf sprintf_s vsprintf_s sscanf sscanf_s (crt2008_fmt.cpp + crt2008_num.c)
};
uint32_t Mask();
void SetMask(uint32_t m);
inline bool On(Group g) { return (Mask() & g) != 0; }

// ---- x87 precision of the emulated caller (math group)
void SetThreadPC(int bits);   // 24 or 53
int ThreadPC();
// fmod flavour: false (default) = the exe's MSVC 2008 _CIfmod (vanilla); true = the EXE_SPEED patch of the INSTALLED
// exe (25/11: BF857A jumps to an fprem loop at AF1C40). They differ only in edge cases: fmod(x, +-inf) = NaN (2008) vs x
// (fprem), and an exact zero result: +0 (2008) vs signed like x (fprem).
void SetFmodFprem(bool on);
bool FmodFprem();

// ---- math (doubles in, double out: what the exe stores with fstp qword)
double sqrt(double x);
double floor(double x);
double ceil(double x);
int32_t ftol2_sse(double x);   // (int) cast with SSE2 present: cvttsd2si, out of range -> 0x80000000
int64_t ftol2(double x);       // (__int64) cast / x87 path: truncate, out of range -> 0x8000000000000000
int finite(double x);          // _finite
int isnan(double x);           // _isnan
double sin(double x); double cos(double x); double tan(double x);
double asin(double x); double acos(double x); double atan(double x); double atan2(double y, double x);
double exp(double x); double log(double x); double log10(double x); double pow(double x, double y);
double sinh(double x); double cosh(double x); double tanh(double x); double fmod(double x, double y);

// ---- 64-bit integer helpers (what the exe's compiler helpers return)
int64_t allmul(int64_t a, int64_t b);
int64_t alldiv(int64_t a, int64_t b);
int64_t allrem(int64_t a, int64_t b);
uint64_t aulldiv(uint64_t a, uint64_t b);
uint64_t aullrem(uint64_t a, uint64_t b);
int64_t allshl(int64_t a, unsigned n);    // n & 0xFF as in CL; >= 64 -> 0
int64_t allshr(int64_t a, unsigned n);    // >= 64 -> sign
uint64_t aullshr(uint64_t a, unsigned n); // >= 64 -> 0
struct div_t { int quot, rem; };
div_t div(int a, int b);

// ---- memory
void* memcpy(void* d, const void* s, size_t n);   // the exe's memcpy is overlap-safe (same code as memmove)
void* memmove(void* d, const void* s, size_t n);
void* memset(void* d, int c, size_t n);
int memcmp(const void* a, const void* b, size_t n);
const void* memchr(const void* s, int c, size_t n);
int memcpy_s(void* d, size_t dn, const void* s, size_t n);    // errno codes like the exe (0, 22 EINVAL, 34 ERANGE)
int memmove_s(void* d, size_t dn, const void* s, size_t n);

// ---- strings ("C" locale)
int strcmp(const char* a, const char* b);
int stricmp(const char* a, const char* b);
int strncmp(const char* a, const char* b, size_t n);
const char* strchr(const char* s, int c);
const char* strrchr(const char* s, int c);
const char* strstr(const char* s, const char* k);
size_t strspn(const char* s, const char* set);
size_t strcspn(const char* s, const char* set);
const char* strpbrk(const char* s, const char* set);
char* strncpy(char* d, const char* s, size_t n);
int wcsncmp(const wchar16* a, const wchar16* b, size_t n);
const wchar16* wcschr(const wchar16* s, wchar16 c);
size_t wcscspn(const wchar16* s, const wchar16* set);
wchar16* wcsncpy(wchar16* d, const wchar16* s, size_t n);
int wcsicmp(const wchar16* a, const wchar16* b);

// ---- ctype ("C" locale): the exe returns the MASK bits (e.g. isspace(' ') == 8), not 1
int isupper(int c); int islower(int c); int isdigit(int c); int isspace(int c); int ispunct(int c);
int iscntrl(int c); int isxdigit(int c); int isalpha(int c); int isalnum(int c);
int toupper(int c); int tolower(int c);

// ---- conversions ("C" locale)
int32_t strtol(const char* s, char** end, int base, int* errnoOut = nullptr);   // long of the 2008 CRT = 32 bits
int32_t atol(const char* s);
int atoi(const char* s);
char* itoa(int v, char* buf, int radix);

// ---- rand (state per thread, seed 1 like a new thread of the exe)
void srand(unsigned seed);
int rand();

// ---- qsort
void qsort(void* base, size_t num, size_t width, int (*cmp)(const void*, const void*));
void qsort_ctx(void* base, size_t num, size_t width, int (*cmp)(void* ctx, const void*, const void*), void* ctx);

// ---- formatted text, number parsing (crt2008_fmt.cpp; atof is in the conv group)
double atof(const char* s);
double strtod(const char* s, char** end, int* errnoOut = nullptr);   // 0xC0373C
double frexp(double x, int* e);                                      // 0xBFEF3B
int sprintf(char* buf, const char* fmt, ...);
int vsprintf(char* buf, const char* fmt, va_list ap);
int sprintf_s(char* buf, size_t size, const char* fmt, ...);                 // 0xBF7AFF
int vsprintf_s(char* buf, size_t size, const char* fmt, va_list ap);         // 0xBF7289
int sscanf(const char* input, const char* fmt, ...);
int sscanf_s(const char* input, const char* fmt, ...);
int vsscanf(const char* input, const char* fmt, va_list ap, bool secure);

// ---- further pure helpers (crt2008_fmt.cpp). These have no host fall-back: always the exe behaviour.
int strcpy_s(char* d, size_t n, const char* s);                  // errno codes 0 / 22 / 34
int strcat_s(char* d, size_t n, const char* s);
char* strncat(char* d, const char* s, size_t n);
int strnicmp(const char* a, const char* b, size_t n);
const wchar16* wcsstr(const wchar16* s, const wchar16* k);
const char* strerror(int e);
int iswdigit(wchar_t c);                                          // mask bit like the exe; >= 256 asks the OS
int iswspace(wchar_t c);
double modf(double x, double* ip);
double difftime64(int64_t a, int64_t b);

// self-test mutations (crt_check only)
extern int g_mut;

}  // namespace crt2008
