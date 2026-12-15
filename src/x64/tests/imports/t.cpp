#include "t.h"
W g_pop;
#if defined(_WIN64)
using namespace x32;
namespace x32 { extern const Entry exe_table[]; extern const u32 exe_table_n; const Entry exe_table[] = {{0, nullptr}}; const u32 exe_table_n = 0; extern const Entry more_table[]; extern const u32 more_table_n; const Entry more_table[] = {{0, nullptr}}; const u32 more_table_n = 0; extern const Landing landing_table[]; extern const u32 landing_table_n; const Landing landing_table[1] = {}; const u32 landing_table_n = 0; }
#pragma comment(lib, "dbghelp.lib")
W raw(W fn, std::initializer_list<W> a) {
    Cpu& c = *cur(); const u32 sp0 = c.esp, n = (u32)a.size(); u32 k = sp0 - 4 * n; u32 p = k; for (W v : a) { m32(p) = v; p += 4; }
    m32(k - 4) = 0xC0DE; c.esp = k - 4; const u32 ebx = c.ebx, esi = c.esi, edi = c.edi, ebp = c.ebp; x32::call(c, fn); g_pop = (c.esp - k) / 4; c.esp = sp0;
    if (c.ebx != ebx || c.esi != esi || c.edi != edi || c.ebp != ebp) OUT("callee-saved register changed"); return c.eax;
}
W addr(const char* d, const char* n) { return import_address(d, n); }
W mem(W n) { return gmalloc(n, true); }
static W (*g_cb[8])(W*); static int g_cbn, g_cbw[8];
template <int I> static void cbt(Cpu& c) { c.eax = g_cb[I](gp<W>(c.esp + 4)); c.esp += 4 + 4 * g_cbw[I]; }
W callback(W (*f)(W*), int n) { static Fn const t[] = {cbt<0>, cbt<1>, cbt<2>, cbt<3>, cbt<4>, cbt<5>, cbt<6>, cbt<7>}; g_cb[g_cbn] = f; g_cbw[g_cbn] = n; return host_fn("cb", t[g_cbn++]); }
W lasterr() { return get_err(); } void seterr(W e) { set_err(e); }
int main(int, char** v) { load_image(v[1]); attach("test"); bind_imports(); OUT("=====BEGIN"); cases(); OUT("=====END"); return 0; }
#else
W raw(W fn, std::initializer_list<W> a) {
    const W* p = a.begin(); W n = (W)a.size(), before, after, r;
    __asm { push esi
            push edi
            mov edi, esp
            mov ecx, n
            mov edx, p
        l1: test ecx, ecx
            jz l2
            dec ecx
            push dword ptr [edx + ecx * 4]
            jmp l1
        l2: mov before, esp
            mov esi, edi
            call fn
            mov after, esp
            mov esp, esi
            mov r, eax
            pop edi
            pop esi }
    g_pop = (after - before) / 4; return r;
}
W addr(const char* d, const char* n) { HMODULE m = LoadLibraryA(d); return (W)GetProcAddress(m, n[0] == '#' ? (char*)atoi(n + 1) : n); }
W mem(W n) { return (W)calloc(1, n + 16); }
static W (*g_cb[8])(W*); static int g_cbn;
W callback(W (*f)(W*), int n) {   // small thunk: lea eax,[esp+4]; push eax; mov eax,f; call eax; add esp,4; ret 4*n
    static unsigned char* page = (unsigned char*)VirtualAlloc(nullptr, 4096, MEM_COMMIT, PAGE_EXECUTE_READWRITE); unsigned char* q = page + 32 * g_cbn++;
    const unsigned char t[] = {0x8D, 0x44, 0x24, 4, 0x50, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0, 0x83, 0xC4, 4, 0xC2, (unsigned char)(4 * n), 0}; memcpy(q, t, sizeof t); memcpy(q + 6, &f, 4); return (W)q;
}
W lasterr() { return GetLastError(); } void seterr(W e) { SetLastError(e); }
int main() { OUT("=====BEGIN"); cases(); OUT("=====END"); return 0; }
#endif
W str(const char* s) { const W p = mem((W)strlen(s) + 1); memcpy(P(p), s, strlen(s) + 1); return p; }
W wstr(const wchar_t* s) { const W n = 2 * (W)wcslen(s) + 2, p = mem(n); memcpy(P(p), s, n); return p; }
W call(const char* d, const char* n, std::initializer_list<W> a) {
    const W f = addr(d, n); if (!f) { OUT("%s!%s: no address", d, n); return 0; }
    const W e = lasterr(); seterr(e); return raw(f, a);
}
