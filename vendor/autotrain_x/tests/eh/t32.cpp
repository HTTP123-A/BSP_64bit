// t32.cpp - 32-bit test of exceptions, longjmp and threads. Built twice: NATIVE = normal program with the compiler's CRT; else an image at 0x10B0000 that uses the
// game's CRT and is translated to x64. Both must print the same text.
#include "common.h"
// ---- C++
static NI void thrower(Out& o, int k, int depth) {
    D d(o, 100 + depth); if (depth) { thrower(o, k, depth - 1); say(o, "never "); return; }
    switch (k) { case 0: throw 7; case 1: throw Base(5); case 2: throw Der(3, 4); case 3: throw "text"; case 4: throw Cnt(&o, 9); case 5: throw 2.5; case 6: { static Der x(8, 9); throw (Base*)&x; } case 7: { static Der x(8, 9); throw &x; } }
}
static NI int catcher(Out& o, int k, int depth) {
    volatile int mark = 1; D a(o, 1);
    try { D b(o, 2); mark = 2; thrower(o, k, depth); say(o, "none "); }
    catch (int i) { say(o, "int%d ", i); mark += 10; }
    catch (const Der& d) { say(o, "der%d ", d.get()); mark += 20; }
    catch (Base b) { say(o, "base%d ", b.get()); mark += 30; }
    catch (const char* s) { say(o, "str:%s ", s); mark += 40; }
    catch (Cnt c) { say(o, "cnt%d.%d ", c.id, c.gen); mark += 50; }
    catch (Base* p) { say(o, "ptr%d ", p->get()); mark += 60; }
    catch (...) { say(o, "any "); mark += 70; }
    say(o, "mark%d ", mark); return mark;
}
static NI void rethrow(Out& o, int k) {
    D a(o, 20); try { D b(o, 21); try { thrower(o, k, 1); } catch (Cnt& c) { c.id += 100; say(o, "in%d ", c.id); throw; } catch (int& i) { i = 70; throw; } catch (...) { D q(o, 22); say(o, "re "); throw; } } catch (const Cnt& c) { say(o, "out%d.%d ", c.id, c.gen); throw; } catch (double) { say(o, "dbl "); throw 3; }
}
static NI void in_catch(Out& o, int how) {       // throw inside a catch; try inside a catch; loops with a try in them
    for (int r = 0; r < 3; ++r) {
        try { D a(o, 30 + r); if (r == 1) continue; throw r; }
        catch (int i) {
            D c(o, 40 + i); say(o, "c%d ", i);
            try { D e(o, 50); if (how & 1) throw Cnt(&o, i); say(o, "quiet "); if (how & 2) throw 'x'; }
            catch (Cnt x) { say(o, "inner%d ", x.gen); try { throw 1.0; } catch (double) { say(o, "third "); } if (how & 4) throw Base(i); }
            catch (char) { say(o, "char "); if (how & 8) return; }
            say(o, "after ");
        }
        say(o, "round%d ", r);
    }
}
static NI int nested_value(Out& o, int n) { try { if (!n) throw 1; return nested_value(o, n - 1) + 1; } catch (int i) { say(o, "n%d ", n); if (n < 4) throw i + n; return i * 100; } }
struct Mem { D a, b; Mem(Out& o, bool t) : a(o, 60), b(o, 61) { if (t) throw 61; } ~Mem() { say(b.o, "~mem "); } };
static NI void ctor_throw(Out& o) { try { Mem m(o, false); Mem n(o, true); say(o, "never "); } catch (int i) { say(o, "ctor%d ", i); } try { struct Arr { D d[3]; }; Arr x{{D(o, 70), D(o, 71), D(o, 72)}}; throw 5; } catch (...) { say(o, "arr "); } }
static NI int fn_try(Out& o) try { D d(o, 80); throw Der(1, 2); } catch (Base& b) { say(o, "fn%d ", b.get()); return b.v; }
static NI void bigframe(Out& o) { volatile char b[20000]; b[0] = 1; b[19999] = 2; try { D d(o, 85); thrower(o, 0, 2); } catch (int i) { say(o, "big%d ", i + b[0] + b[19999]); } }
// ---- SEH
#pragma optimize("t", on)        // the exe has no __SEH_prolog4_GS, which /O1 would call
static NI int filter(Out& o, EXCEPTION_POINTERS* p, int ret) { say(o, "flt[%x f%x n%d", p->ExceptionRecord->ExceptionCode, p->ExceptionRecord->ExceptionFlags, p->ExceptionRecord->NumberParameters); for (DWORD i = 0; i < p->ExceptionRecord->NumberParameters && p->ExceptionRecord->ExceptionCode != 0xE06D7363; ++i) say(o, " %x", p->ExceptionRecord->ExceptionInformation[i]); say(o, "] "); return ret; }
static NI int bad_read(int* p) { return *p + 1; }
static NI int bad_big(int* p) { volatile int a[700]; a[0] = 3; a[699] = 4; a[1] = *p; return a[0] + a[699] + a[1]; }      // fault with a large frame that no call has reported yet
static NI int divide(int a, int b) { return a / b; }
static NI int seh1(Out& o, int k) {
    volatile int r = 0;
    __try { __try { switch (k) { case 0: r = bad_read((int*)0x10); break; case 1: r = bad_read(0); *(volatile int*)0x24 = 5; break; case 2: r = divide(5, r); break; case 3: { ULONG_PTR a[3] = {1, 2, 3}; api->Raise(0xE0001234, 0, 3, a); say(o, "cont "); break; } case 4: r = bad_big((int*)0x44); break; case 5: *(volatile int*)0x24 = 5; break; } r += 100; }
        __finally { say(o, "fin%d ", AbnormalTermination() != 0); r += 1; } }
    __except (filter(o, GetExceptionInformation(), EXCEPTION_EXECUTE_HANDLER)) { say(o, "exc%x ", GetExceptionCode()); r += 1000; }
    return r;
}
static NI void seh_more(Out& o) {
    __try { api->Raise(0xE0000001, 0, 0, 0); say(o, "continued "); } __except (filter(o, GetExceptionInformation(), EXCEPTION_CONTINUE_EXECUTION)) { say(o, "never "); }
    __try { __try { api->Raise(0xE0000002, 1, 0, 0); } __except (filter(o, GetExceptionInformation(), EXCEPTION_CONTINUE_SEARCH)) { say(o, "never "); } } __except (filter(o, GetExceptionInformation(), 1)) { say(o, "outer "); }
    __try { api->Raise(0xE0000003, 1, 0, 0); } __except (filter(o, GetExceptionInformation(), 1)) { say(o, "nc "); }
    __try { __try { api->Raise(0xE0000004, 1, 0, 0); } __except (filter(o, GetExceptionInformation(), GetExceptionCode() == 0xE0000004 ? -1 : 0)) { say(o, "never "); } } __except (filter(o, GetExceptionInformation(), 1)) { say(o, "noncont "); }   // continue a non-continuable one -> C0000025
}
static NI int flt_fault(Out& o, int n) { say(o, "ff%d ", n); if (n == 1) { __try { say(o, "%d ", bad_read((int*)0x20)); } __except (say(o, "inflt "), 1) { say(o, "fixed "); } return 1; } if (n == 2 && !o.once++) return bad_read((int*)0x30); o.once = 0; return n != 2; }   // a fault inside a filter: handled there / not handled (nested exception)
static NI void seh_nested(Out& o, int n) { __try { __try { api->Raise(0xE0000010 + n, 0, 0, 0); } __except (flt_fault(o, n)) { say(o, "h%d ", n); } } __except (filter(o, GetExceptionInformation(), 1)) { say(o, "up%d ", n); } }
static NI void fin_fault(Out& o) { __try { __try { __try { api->Raise(0xE0000020, 0, 0, 0); } __finally { say(o, "f1 "); say(o, "never%d ", bad_read((int*)0x28)); } } __finally { say(o, "f2 "); } } __except (filter(o, GetExceptionInformation(), 1)) { say(o, "ff-end "); } }      // a new exception during unwinding (collided unwind)
static NI void fin_leave(Out& o) { for (int i = 0; i < 2; ++i) { __try { if (i) __leave; say(o, "body "); } __finally { say(o, "leave%d ", i); } } }
static NI int fin_return(Out& o) { __try { return 5; } __finally { say(o, "ret "); } }
// a C++ exception caught by __except: the destructors run with the 2022 __except_handler4 (it hands the record to RtlUnwind), not with the exe's own (C0DCE6 hands 0): not compared
static NI int cxx_in_seh(Out& o) { __try { thrower(o, 1, 1); } __except (o.mute = 1, filter(o, GetExceptionInformation(), 1)) { o.mute = 0; say(o, "cxxseh "); return 1; } return 0; }
static NI void seh_in_cxx(Out& o) { D d(o, 90); try { D e(o, 91); seh_nested(o, 0); api->Raise(0xE0000030, 0, 0, 0); } catch (...) { say(o, "EHsc catches? "); } }
static NI void seh_over_cxx(Out& o) { __try { seh_in_cxx(o); } __except (filter(o, GetExceptionInformation(), 1)) { say(o, "over "); } }
static char* g_page; static NI int page_filter(Out& o, EXCEPTION_POINTERS* p) { if (p->ExceptionRecord->ExceptionCode != 0xC0000005) return 0; say(o, "repair+%x ", p->ExceptionRecord->ExceptionInformation[1] - (DWORD)g_page); api->VAlloc((void*)p->ExceptionRecord->ExceptionInformation[1], 1, MEM_COMMIT, PAGE_READWRITE); return -1; }
static NI void repair(Out& o) { g_page = (char*)api->VAlloc(0, 0x10000, MEM_RESERVE, PAGE_READWRITE); __try { g_page[0x3010] = 5; g_page[0x5020] = 6; say(o, "sum%d ", g_page[0x3010] + g_page[0x5020]); } __except (page_filter(o, GetExceptionInformation())) { say(o, "never "); } }
static NI int deep(volatile int* n) { volatile char b[300]; b[0] = 1; ++*n; return deep(n) + b[0]; }
static NI void overflow(Out& o) { volatile int n = 0; __try { deep(&n); } __except (GetExceptionCode() == 0xC00000FD) { say(o, "overflow%d ", n > 1000); } }
#pragma optimize("", on)
// ---- setjmp / longjmp
struct J { jmp_buf b; int n; };
static NI void jump(Out& o, J* j, int depth, int v) { if (depth) { jump(o, j, depth - 1, v); say(o, "never "); } longjmp(j->b, v); }
#pragma optimize("g", off)
static NI int sj1(Out& o) { J j; volatile int seen = 0; const int r = setjmp(j.b); say(o, "sj%d ", r); if (seen < 4) { ++seen; jump(o, &j, 5, seen - 1); } return r + seen; }
static NI int sj2(Out& o) { J a, b; volatile int k = 0; if (!setjmp(a.b)) { if (!setjmp(b.b)) { k = 1; jump(o, &b, 2, 3); } say(o, "b%d ", k); k = 2; jump(o, &a, 2, 3); } say(o, "a%d ", k); return k; }
static NI void sj_cxx(Out& o) { J j; D d(o, 95); try { if (!setjmp(j.b)) { D e(o, 96); try { throw 1; } catch (int) { say(o, "jmp-from-catch "); jump(o, &j, 1, 1); } } else say(o, "landed "); throw 4; } catch (int i) { say(o, "then%d ", i); } }
static NI void sj_seh(Out& o) { J j; __try { if (!setjmp(j.b)) { __try { jump(o, &j, 1, 2); } __finally { say(o, "sjfin%d ", AbnormalTermination() != 0); } } else say(o, "sjseh "); } __except (1) { say(o, "never "); } }
// Lua's shape: protected call = setjmp, error = longjmp, errors inside handlers and recursion
struct L { J* top; int err; }; static NI void lua_throw(Out& o, L* l, int e) { l->err = e; jump(o, l->top, 3, 1); }
static NI int pcall(Out& o, L* l, int n) { J j; J* old = l->top; l->top = &j; l->err = 0; if (setjmp(j.b) == 0) { if (n > 0) { const int e = pcall(o, l, n - 1); say(o, "p%d=%d ", n, e); if (n % 2) lua_throw(o, l, n * 10); } else lua_throw(o, l, 1); } l->top = old; return l->err; }
#pragma optimize("", on)

static void one_round(Out& o) {
    for (int k = 0; k < 8; ++k) { say(o, "\nthrow%d: ", k); catcher(o, k, k % 4); }
    static const int K[] = {0, 1, 4, 5}; for (int k : K) { say(o, "\nrethrow%d: ", k); try { rethrow(o, k); } catch (int i) { say(o, "I%d ", i); } catch (Cnt& c) { say(o, "C%d.%d ", c.id, c.gen); } catch (Base& b) { say(o, "B%d ", b.get()); } }
    for (int h = 0; h < 16; ++h) { say(o, "\nincatch%d: ", h); try { in_catch(o, h); } catch (Base& b) { say(o, "left%d ", b.get()); } }
    say(o, "\nvalue: "); say(o, "%d ", nested_value(o, 6)); say(o, "\nctor: "); ctor_throw(o); say(o, "\nfn: %d ", fn_try(o)); say(o, "\nframe: "); bigframe(o);
    for (int k = 0; k < 6; ++k) { say(o, "\nseh%d: ", k); say(o, "r%d ", seh1(o, k)); }
    say(o, "\nmore: "); seh_more(o); for (int n = 0; n < 3; ++n) { say(o, "\nnest%d: ", n); seh_nested(o, n); } say(o, "\nfin: "); fin_fault(o); fin_leave(o); say(o, "%d ", fin_return(o));
    say(o, "\nmix: "); cxx_in_seh(o); seh_over_cxx(o); say(o, "\nsj: %d ", sj1(o)); say(o, "%d ", sj2(o)); sj_cxx(o); sj_seh(o); L l{}; say(o, "\nlua: "); say(o, "%d ", pcall(o, &l, 7)); say(o, "\n");
}
// ---- threads
static DWORD g_tls, g_fls; static volatile LONG g_fcalls, g_fsum, g_go; static HANDLE g_start;
static void WINAPI fls_gone(void* v) { volatile LONG a = InterlockedExchangeAdd(&g_fcalls, 1), b = InterlockedExchangeAdd(&g_fsum, (LONG)v); (void)a; (void)b; }
__declspec(thread) int t_val = 41; __declspec(thread) int t_zero;
struct Job { Out o; int id, rounds; volatile DWORD tid; };
static Job g_job[9];
static void tail(Out& o, int from) { int w = from; for (int i = from; i < o.n; ++i) o.b[w++] = o.b[i]; o.n = w; }
static DWORD WINAPI worker(void* p) {
    Job& j = *(Job*)p; Out& o = j.o; j.tid = api->Tid(); while (!g_go) api->Nap(1);
    say(o, "tls%d,%d ", (int)api->TGet(g_tls), (int)api->FGet(g_fls)); api->TSet(g_tls, (void*)(1000 + j.id)); api->FSet(g_fls, (void*)(1 << j.id));
    say(o, "st%d,%d ", t_val, t_zero); t_val += j.id; t_zero = j.id;
    one_round(o); const int n = o.n; unsigned h0 = 0, bad = 0;
    for (int r = 0; r < j.rounds; ++r) { const int m = o.n; one_round(o); unsigned h = 5381; for (int i = m; i < o.n; ++i) h = h * 33 + o.b[i]; if (!r) h0 = h; bad += h != h0; o.n = n; o.b[n] = 0; }
    say(o, "rounds bad %d tls%d err%d ", bad, (int)api->TGet(g_tls), api->Err());
    say(o, "st%d,%d ", t_val, t_zero);
    if (j.id % 3 == 1) { D d(o, 99); try { api->Exit(500 + j.id); } catch (...) { say(o, "never "); } }        // ends inside frames: no destructor runs, the chain is dropped
    return 300 + j.id;
}
static DWORD WINAPI over(void* p) { overflow(*(Out*)p); say(*(Out*)p, "ebase%d ", 1); return 1; }
#define ERR(name, call) { a->SetErr(77); const int r = (int)(call); const DWORD e = a->Err(); say(o, name "%d err%d ", r, e); }
static Out g_out;
static void __cdecl run_all(const Api* a, int rounds) {
    api = a; g_trace = rounds < 0; if (g_trace) { rounds = 0; one_round(g_out); return; } Out& o = g_out; one_round(o); say(o, "\nrepair: "); repair(o); a->put(o.b); o.n = 0;
    g_tls = a->TAlloc(); g_fls = a->FAlloc(fls_gone); say(o, "\nalloc %d %d ", g_tls != 0xFFFFFFFF, g_fls != 0xFFFFFFFF); ERR("get", a->TGet(g_tls)) ERR("set", a->TSet(g_tls, 0)) ERR("fget", a->FGet(g_fls)) ERR("bad", a->TGet(5000)) ERR("badset", a->TSet(5000, 0)) ERR("badfls", a->FGet(200000)) ERR("fls0", a->FGet(0)) ERR("badfset", a->FSet(200000, 0)) ERR("free", a->TFree(5000))
    static DWORD many[1200]; int n = 0; while (n < 1200 && (many[n] = a->TAlloc()) != 0xFFFFFFFF) { a->TSet(many[n], (void*)(n + 1)); ++n; } int good = 0; for (int i = 0; i < n; ++i) good += (int)a->TGet(many[i]) == i + 1; say(o, "many>1000:%d ok%d err%d ", n > 1000, good == n, 0); for (int i = 0; i < n; ++i) a->TFree(many[i]);
    { const DWORD i = a->TAlloc(); say(o, "again%d ", (int)a->TGet(i)); ERR("ok", a->TFree(i)) ERR("twice", a->TFree(i)) ERR("freed", a->TGet(i)) ERR("pri", a->SetPri((HANDLE)0x7FFFFFF0, 0)) ERR("getpri", a->GetPri((HANDLE)0x7FFFFFF0)) ERR("res", a->Resume((HANDLE)0x7FFFFFF0)) }
    HANDLE h[9]; for (int i = 1; i <= 8; ++i) { Job& j = g_job[i]; j.id = i; j.rounds = rounds; DWORD id = 0; h[i] = a->Create(0, i & 1 ? 0 : 0x20000, worker, &j, CREATE_SUSPENDED, &id); j.tid = 0; say(o, "\ncreated%d id%d ", h[i] != 0, id != 0); say(o, "pri%d ", a->GetPri(h[i])); say(o, "set%d ", a->SetPri(h[i], i % 5 - 2)); say(o, "now%d ", a->GetPri(h[i])); say(o, "sus%d ", a->Suspend(h[i])); say(o, "res%d ", a->Resume(h[i])); g_job[0].tid = id; say(o, "res%d ", a->Resume(h[i])); while (!j.tid) a->Nap(1); say(o, "same%d res%d", j.tid == id, a->Resume(h[i])); }
    g_go = 1; for (int i = 1; i <= 8; ++i) { a->Wait(h[i], INFINITE); DWORD c = 0; a->Code(h[i], &c); say(o, "\nexit%d=%d", i, c); a->Close(h[i]); } a->put(o.b); o.n = 0;
    for (int i = 1; i <= 8; ++i) { if (i == 1 || i == 8) a->put(g_job[i].o.b); else { unsigned x = 5381; for (int k = 0; k < g_job[i].o.n; ++k) x = x * 33 + g_job[i].o.b[k]; say(o, "\nthread %d: %d chars hash %x", i, g_job[i].o.n, x); } }
    say(o, "\nfls callbacks %d sum %x ", g_fcalls, g_fsum); a->FSet(g_fls, (void*)0x10000); { const int r = a->FFree(g_fls); say(o, "ffree%d calls %d sum %x ", r, g_fcalls, g_fsum); } a->FSet(g_fls, 0); say(o, "main tls%d ", (int)a->TGet(g_tls));
    for (int k = 0; k < 2; ++k) { HANDLE t = a->Create(0, 0, over, &o, 0, 0); a->Wait(t, INFINITE); a->Close(t); } say(o, "\nend\n"); a->put(o.b);
}
#ifdef NATIVE
#include <stdio.h>
static void WINAPI put(const char* s) { fputs(s, stdout); fflush(stdout); }
int main(int, char** v) {
    static const Api a = {put, RaiseException, CreateThread, ResumeThread, SuspendThread, WaitForSingleObject, CloseHandle, TlsAlloc, TlsFree, TlsGetValue, TlsSetValue, FlsAlloc, FlsFree, FlsGetValue, FlsSetValue, ExitThread, SetThreadPriority, GetThreadPriority, GetCurrentThreadId, GetExitCodeThread, GetLastError, SetLastError, VirtualAlloc, VirtualProtect, SetThreadAffinityMask, RtlUnwind, Sleep};
    run_all(&a, v[1] ? atoi(v[1]) : 20); return 0;
}
#else
extern "C" void __cdecl entry(const Api* a, int rounds) { run_all(a, rounds); }
#include "nocrt.h"
#endif
