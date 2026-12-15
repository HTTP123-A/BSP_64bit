// gui_reg.cpp : for gui_pops.py: registers what is linked in, with a runtime that can do nothing, and reports addresses registered twice
#include "../clean.h"
#include "../entry.h"
#include <cstdarg>
#include <cstdio>
namespace x32 {
__declspec(thread) u32 g_fs; static Cpu g_c; Cpu* cur() { return &g_c; } void call(Cpu&, u32) { exit(2); }
void glog(const char* f, ...) { va_list a; va_start(a, f); vprintf(f, a); va_end(a); puts(""); } [[noreturn]] void gstop(Cpu*, const char* f, ...) { puts(f); exit(3); }
static int g_n; bool set_fn(u32, Fn, const char*) { ++g_n; return true; } void hooks_to_table() {} Fn core_fn(u32) { return nullptr; } u32 gmalloc(u32, bool) { return 0; }
double slow_add(double a, double b) { return a + b; } double slow_mul(double a, double b) { return a * b; } double slow_div(double a, double b) { return a / b; } double slow_sqrt(double a) { return a; }
}
extern "C" { void x87_sin(double*) {} void x87_cos(double*) {} void x87_tan(double*) {} void x87_2xm1(double*) {} void x87_patan(double*, const double*) {} void x87_yl2x(double*, const double*) {} }
int main() { x32::clean_report(); x32::replace_install(); }
