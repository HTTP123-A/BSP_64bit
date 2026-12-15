// common.h - shared by the 32-bit test modules: system calls by table, text output, objects that report their life
#pragma once
#include <windows.h>
#include <setjmp.h>
#include <stdarg.h>
#pragma warning(disable : 4611 4702 4297 4717)
struct Api {
    void(WINAPI* put)(const char*); decltype(&::RaiseException) Raise; decltype(&::CreateThread) Create; decltype(&::ResumeThread) Resume; decltype(&::SuspendThread) Suspend; decltype(&::WaitForSingleObject) Wait; decltype(&::CloseHandle) Close;
    decltype(&::TlsAlloc) TAlloc; decltype(&::TlsFree) TFree; decltype(&::TlsGetValue) TGet; decltype(&::TlsSetValue) TSet; decltype(&::FlsAlloc) FAlloc; decltype(&::FlsFree) FFree; decltype(&::FlsGetValue) FGet; decltype(&::FlsSetValue) FSet;
    decltype(&::ExitThread) Exit; decltype(&::SetThreadPriority) SetPri; decltype(&::GetThreadPriority) GetPri; decltype(&::GetCurrentThreadId) Tid; decltype(&::GetExitCodeThread) Code; decltype(&::GetLastError) Err; decltype(&::SetLastError) SetErr;
    decltype(&::VirtualAlloc) VAlloc; decltype(&::VirtualProtect) VProtect; decltype(&::SetThreadAffinityMask) Aff; decltype(&::RtlUnwind) Unwind; decltype(&::Sleep) Nap;
};
static const Api* api;
#define NI __declspec(noinline)
static bool g_trace;              // rounds < 0: print every word at once
struct Out { char b[60000]; int n, sent, once, mute; };
static void ch(Out& o, char c) { if (o.n < (int)sizeof o.b - 1) o.b[o.n++] = c; o.b[o.n] = 0; }
static NI void say(Out& o, const char* f, ...) {
    va_list a; va_start(a, f);
    for (; *f; ++f) { if (*f != '%') { ch(o, *f); continue; } ++f;
        if (*f == 's') { for (const char* s = va_arg(a, const char*); *s; ++s) ch(o, *s); continue; }
        unsigned v = va_arg(a, unsigned); char t[12]; int k = 0; if (*f == 'd' && (int)v < 0) { ch(o, '-'); v = 0 - v; } const unsigned r = *f == 'x' ? 16 : 10; do t[k++] = "0123456789ABCDEF"[v % r]; while (v /= r); while (k) ch(o, t[--k]); }
    va_end(a);
    if (g_trace) { api->put(o.b + o.sent); o.sent = o.n; }
}
struct D { Out& o; int id; D(Out& o, int i) : o(o), id(i) { say(o, "+%d ", i); } ~D() { if (!o.mute) say(o, "-%d ", id); } };
struct Base { int v; Base(int v) : v(v) {} virtual int get() const { return v; } };
struct Der : Base { int w; Der(int v, int w) : Base(v), w(w) {} int get() const override { return v * 1000 + w; } };
struct Cnt { Out* o; int id, gen; Cnt(Out* o, int i) : o(o), id(i), gen(0) { say(*o, "c%d ", i); } Cnt(const Cnt& x) : o(x.o), id(x.id), gen(x.gen + 1) { say(*o, "cc%d.%d ", id, gen); } ~Cnt() { say(*o, "~c%d.%d ", id, gen); } };

