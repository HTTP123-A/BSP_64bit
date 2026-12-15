// test of run_on_stack: address below 4 GB, throw / catch, destructors, __try, vectored handler, guard page, nested use, second thread
#include <windows.h>
#include "../lowstack.h"
#include <cstdio>
#include <stdexcept>
static int bad, g_dtor, g_veh; static int g_global;
#define CHECK(x) do {  if (!(x)) { ++bad; printf("BAD line %d: %s\n", __LINE__, #x); } } while (0)
struct D { ~D() { ++g_dtor; } };
__declspec(noinline) static void thrower(int n) { D d; volatile char b[9000]; b[n] = 1; if (!n) throw std::runtime_error("x"); thrower(n - 1); }
static LONG CALLBACK veh(EXCEPTION_POINTERS* p) { if (p->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && p->ExceptionRecord->ExceptionInformation[1] == 0x1234) ++g_veh; return EXCEPTION_CONTINUE_SEARCH; }
__declspec(noinline) static int seh() { __try { *(volatile int*)0x1234 = 1; } __except (EXCEPTION_EXECUTE_HANDLER) { return 1; } return 0; }
__declspec(noinline) static int deep(int n) { volatile char b[4000]; b[0] = (char)n; return deep(n + 1) + b[0]; }
static DWORD g_code;
static int overflow() { __try { return deep(0); } __except ((g_code = GetExceptionCode()) == EXCEPTION_STACK_OVERFLOW || GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) { return -7; } }
static unsigned long long nest(void* p) { int x; CHECK((unsigned long long)&x < 1ull << 32); return (unsigned long long)p + 1; }
static void* stack(size_t n, size_t at) { char* p = (char*)VirtualAlloc((void*)at, n, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE); low_stack(p, n); return p; }
static unsigned long long body(void* a) {
    int local; CHECK((unsigned long long)&local < 1ull << 32); CHECK((unsigned long long)&g_global < 1ull << 32); CHECK((unsigned long long)a == 0xABCDEF0123456789ull);
    for (int k = 0; k < 100; ++k) { bool got = false; try { thrower(20); } catch (const std::runtime_error& e) { got = e.what()[0] == 'x'; } CHECK(got); }
    CHECK(g_dtor == 2100); CHECK(seh() == 1); CHECK(g_veh == 1);
    void* t[8]; CHECK(CaptureStackBackTrace(0, 8, t, nullptr) >= 1);
    static void* s2 = stack(1 << 20, 0x30000000); CHECK(run_on_stack(s2, 1 << 20, nest, (void*)41) == 42);
    float f[4] = {1, 2, 3, 4}; printf("printf on the low stack %g %p\n", f[2], &local); return 77;
}
static unsigned long long small_body(void*) { return (unsigned long long)overflow(); }
static DWORD WINAPI thr(void*) { void* s = stack(1 << 20, 0x31000000); DWORD r = 0; for (int i = 0; i < 1000; ++i) r += (DWORD)run_on_stack(s, 1 << 20, nest, (void*)1); return r; }
int main() { setvbuf(stdout, nullptr, _IONBF, 0);
    AddVectoredExceptionHandler(1, veh); void* s = stack(8 << 20, 0x20000000); CHECK(s);
    CHECK(run_on_stack(s, 8 << 20, body, (void*)0xABCDEF0123456789ull) == 77);
    g_dtor = 0; try { thrower(3); } catch (...) {} CHECK(g_dtor == 4);                       // old stack still fine
    HANDLE h = CreateThread(nullptr, 0, thr, nullptr, 0, nullptr); WaitForSingleObject(h, INFINITE); DWORD r; GetExitCodeThread(h, &r); CHECK(r == 2000);
    void* s3 = stack(1 << 18, 0x32000000); const long long o = (long long)run_on_stack(s3, 1 << 18, small_body, nullptr); printf("overflow result %lld, code %08lX\n", o, g_code); CHECK(o == -7 && g_code == EXCEPTION_STACK_OVERFLOW);
    printf("lowstack: %d bad\n", bad); return bad != 0;
}
