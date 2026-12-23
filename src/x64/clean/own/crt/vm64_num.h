/* S3/B4 lua_vm_x64 (09/12): number semantics of the Lua 5.1.1 VM inside battlestationspacific.exe, for a 64-bit build.
**
** The exe's Lua is compiled for x87 (/Gr __fastcall). Every luai_num* op is one x87 instruction whose result is rounded
** by the precision control of the CALLING THREAD (device thread: CW 0x007F = PC24; worker threads: 0x027F = PC53, memory
** bsp-x87-worker-threads), with the x87's extended exponent, then stored as a double (fstp qword). Evidence: luaV_execute
** 0xA6DCAD faddp/fsubp/fmulp/fdivp, OP_MOD 0xA6E2E6 fdivp -> floor 0xBF85B0 -> fmul -> fsubr, hashnum 0xA6ED99 fadd 1.0
** (Lua 5.1.1 hash, not the 5.1.5 one), lua_number2int = fld/fistp (round to nearest even, out of range -> 0x80000000),
** math.sqrt 0xBF7030 fsqrt (CRT keeps the PC bits, 0xC083A5), math.deg/rad 0xA61A8D fdiv / 0xA61ABD fmul [0xD57318].
** NOT affected by PC: pow and the other libm functions (CRT SSE2 branch, 0xBFEB10: MXCSR default and CW&0x7F == 0x7F,
** __use_sse2_mathfcns), floor/ceil/fmod (exact), comparisons, unary minus.
**
** vm64_pc is THREAD LOCAL, like the x87 control word: 24 (PC24), 53 (PC53) or 0 (plain IEEE double: control only).
** Number <-> string follows the exe's CRT (MSVC 2008 static): printf with 17 significant digits then '0' padding and
** half-up rounding of the digit string, 3-digit exponents, "1.#INF" / "-1.#IND" / "1.#QNAN"; strtod accepting d/D
** exponents and refusing hex floats, "inf", "nan" (probed in the exe under Unicorn, tools\probe.py).
*/
#ifndef vm64_num_h
#define vm64_num_h

#include <stddef.h>
#include <stdint.h>

#if defined(_MSC_VER)
#define VM64_TLS __declspec(thread)
#elif defined(__cplusplus)
#define VM64_TLS thread_local   /* g++ including the header (sys_diff -DSYS_VM64 on Linux, 09/12) */
#else
#define VM64_TLS _Thread_local
#endif

extern VM64_TLS int vm64_pc;     /* 24 | 53 | 0 */
extern int vm64_mut;             /* harness self-test (mutation id), 0 = none; see vm64_num.c */

double vm64_add(double a, double b);
double vm64_sub(double a, double b);
double vm64_mul(double a, double b);
double vm64_div(double a, double b);
double vm64_mod(double a, double b);
double vm64_pow(double a, double b);
double vm64_sqrt(double a);
int vm64_d2i(double d);                       /* x87 fistp dword, RC nearest */
double vm64_u2d(uint32_t u);             /* (double)unsigned: fild dword + (if < 0) fadd 2^32 under the PC */
uint32_t vm64_strtoul(const char *s, char **endptr, int base);   /* MSVC 2008 strtoul */
double vm64_frexp(double x, int *e);          /* MSVC 2008 frexp: +0 for -0, (NaN, -1) for inf / nan */

/* MSVC 2008 printf of ONE double conversion: form = "%[flags][width][.prec](e|E|f|g|G)". Returns length. */
int vm64_fmtnum(char *buf, size_t size, const char *form, double x);
/* lua_number2str: "%.14g" */
int vm64_num2str(char *buf, double x);
/* MSVC 2008 strtod (C locale) */
double vm64_strtod(const char *s, char **endptr);

#endif
