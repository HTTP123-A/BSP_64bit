// eh.cpp - RaiseException and RtlUnwind for guest code: the x86 algorithm of ntdll on the real guest chain. C++ try/catch on top of it is the exe's own CRT.
#include "eh.h"
#include <windows.h>
#if defined(_WIN32)
#include <processthreadsapi.h>
#endif
namespace x32 {
static const u32 END = 0xFFFFFFFFu;
void ctx_fill(Cpu& c, G_Ctx* x, u32 eip, u32 esp) {
    memset(x, 0, sizeof *x); x->flags = 0x10007; x->fc[0] = 0xFFFF0000u | c.cw; x->fc[1] = 0xFFFF0000u | c.sw | (c.top & 7) << 11; x->fc[2] = 0xFFFFFFFFu;
    x->gs = 0x2B; x->fs = 0x53; x->es = x->ds = x->ss = 0x2B; x->cs = 0x23; x->efl = 0x202;
    x->edi = c.edi; x->esi = c.esi; x->ebx = c.ebx; x->edx = c.edx; x->ecx = c.ecx; x->eax = c.eax; x->ebp = c.ebp; x->eip = eip; x->esp = esp;
}
// registrations the dispatcher puts around every handler call: they report an exception inside a handler (nested) and an unwind that meets an older one (collided)
static void h_nested(Cpu& c) { if (m32(A(0) + 4) & (XF_UNWINDING | XF_EXIT)) c.eax = 1; else { m32(A(3)) = m32(A(1) + 8); c.eax = 2; } c.esp += 4; }
static void h_collided(Cpu& c) { if (!(m32(A(0) + 4) & (XF_UNWINDING | XF_EXIT))) c.eax = 1; else { m32(A(3)) = m32(A(1) + 8); c.eax = 3; } c.esp += 4; }
static u32 guard(bool unwind) { static const u32 n = host_fn("ntdll!ExceptionHandler", h_nested), u = host_fn("ntdll!UnwindHandler", h_collided); return unwind ? u : n; }
// Stack of the handler like in ntdll!ExecuteHandler: return address, 4 arguments, then at once the dispatcher's own registration. The CRT's _unwind_handler
// (C16784h, C0DC54h) reads the word after the arguments: the link to the registration that was first before.
static u32 run_handler(Cpu& c, u32 frame, u32 rec, u32 ctx, u32& disp, bool unwind) {
    const Cpu old = c; const u32 d = (c.esp - 32) & ~15u, g = d - 16, sp = g - 20; m32(d) = 0; m32(g) = m32(g_fs); m32(g + 4) = guard(unwind); m32(g + 8) = frame; m32(g_fs) = g;
    m32(sp) = 0xC0DEu; m32(sp + 4) = rec; m32(sp + 8) = frame; m32(sp + 12) = ctx; m32(sp + 16) = d; c.esp = sp; c.ebx = c.esi = c.edi = 0; c.ebp = g + 12; call(c, m32(frame + 4));
    if (c.esp != sp + 4) gstop(&c, "exception handler %08X left esp %08X, expected %08X", m32(frame + 4), c.esp, sp + 4);
    const u32 r = c.eax; const u16 cw = c.cw; disp = m32(d); m32(g_fs) = m32(g); c = old; c.cw = cw; return r;
}
static bool in_stack(u32 f) { return !(f & 3) && f >= m32(g_fs + 8) && f <= m32(g_fs + 4) - 8; }
void raise_status(Cpu& c, u32 code, u32 rec) {
    const u32 sp = c.esp, r = (sp - sizeof(G_Rec) - sizeof(G_Ctx)) & ~15u, x = r + sizeof(G_Rec); auto* q = gp<G_Rec>(r); memset(q, 0, sizeof *q);
    q->code = code; q->flags = XF_NONCONT; q->rec = rec; q->addr = m32(sp); ctx_fill(c, gp<G_Ctx>(x), m32(sp), sp); c.esp = r;
    if (!dispatch(c, r, x)) unhandled(c, r, x); gstop(&c, "status %08X continued", code);
}
bool dispatch(Cpu& c, u32 rec, u32 ctx) {
    u32 nested = 0; auto* r = gp<G_Rec>(rec);
    for (u32 f = m32(g_fs); f != END; f = m32(f)) {
        if (!in_stack(f)) { r->flags |= XF_STACK; return false; }
        u32 d; const u32 k = run_handler(c, f, rec, ctx, d, false);
        if (f == nested) { r->flags &= ~XF_NESTED; nested = 0; }
        if (k == 0) { if (r->flags & XF_NONCONT) raise_status(c, 0xC0000025u, rec); return true; }
        if (k == 1) { if (r->flags & XF_STACK) return false; continue; }
        if (k == 2) { r->flags |= XF_NESTED; if (d > nested) nested = d; continue; }
        raise_status(c, 0xC0000026u, rec);
    }
    return false;
}
static const char* cxx_name(const G_Rec* r) {                                    // first catchable type of a thrown C++ object
    if (r->code != 0xE06D7363u || r->n < 3 || !r->info[2]) return r->code == 0xE06D7363u ? "(rethrow)" : "";
    return gp<char>(m32(m32(m32(r->info[2] + 12) + 4) + 4) + 8);
}
void unhandled(Cpu& c, u32 rec, u32 ctx) {
    const auto* r = gp<G_Rec>(rec); glog("unhandled guest exception %08X %s at %08X, flags %X, %u values: %08X %08X %08X", r->code, cxx_name(r), r->addr, r->flags, r->n, r->info[0], r->info[1], r->info[2]);
    if (const u32 f = import_address("kernel32", "UnhandledExceptionFilter")) { const u32 sp = c.esp; c.esp -= 16; m32(c.esp) = rec; m32(c.esp + 4) = ctx; const u32 k = gcall(c, f, {c.esp}); c.esp = sp; if (k == END && !(r->flags & XF_NONCONT)) return; }
    c.esp = gp<G_Ctx>(ctx)->esp; gstop(&c, "unhandled guest exception %08X %s", r->code, cxx_name(r));
}
IMP(kernel32, RaiseException, 4) {
    const u32 sp = c.esp, code = A(0), fl = A(1), n = A(2), v = A(3), ret = m32(sp), r = (sp - sizeof(G_Rec) - sizeof(G_Ctx)) & ~15u, x = r + sizeof(G_Rec); auto* q = gp<G_Rec>(r); memset(q, 0, sizeof *q);
    q->code = code; q->flags = fl & XF_NONCONT; q->addr = ret; if (v) { q->n = n > 15 ? 15 : n; for (u32 i = 0; i < q->n; ++i) q->info[i] = m32(v + 4 * i); }
    if (code == 0x406D1388u && q->n >= 3 && q->info[0] == 0x1000 && q->info[1]) {                   // thread name for a debugger: pass it on to the host thread
#if defined(_WIN32)
        wchar_t w[64]; const DWORD id = q->info[2]; if (MultiByteToWideChar(CP_ACP, 0, gp<char>(q->info[1]), -1, w, 64)) if (HANDLE h = id == 0xFFFFFFFFu ? GetCurrentThread() : OpenThread(THREAD_SET_LIMITED_INFORMATION, 0, id)) { SetThreadDescription(h, w); if (id != 0xFFFFFFFFu) CloseHandle(h); }
#else   // Linux boot: the name of this thread only (15 characters), other threads keep theirs
        if (q->info[2] == 0xFFFFFFFFu || q->info[2] == GetCurrentThreadId()) { char n[16]; snprintf(n, sizeof n, "%s", gp<char>(q->info[1])); pthread_setname_np(pthread_self(), n); }
#endif
    } else { static LONG shown; if (shown < 40 && InterlockedIncrement(&shown) <= 40) glog("guest exception %08X %s raised at %08X", code, cxx_name(q), ret); }
    ctx_fill(c, gp<G_Ctx>(x), ret, sp + 20); c.esp = r;
    if (!dispatch(c, r, x)) unhandled(c, r, x);
    c.esp = sp;
}
// RtlUnwind(target, ip, record, value): the context it continues with is the caller's own, so `ip` is not used (x86). Returns like a normal call
IMP(kernel32, RtlUnwind, 4) {
    const Cpu old = c; const u32 sp = c.esp, target = A(0), val = A(3); u32 rec = A(2), low = sp;
    if (!rec) { rec = low = (low - sizeof(G_Rec)) & ~15u; auto* q = gp<G_Rec>(rec); memset(q, 0, sizeof *q); q->code = 0xC0000027u; q->addr = m32(sp); }
    gp<G_Rec>(rec)->flags |= target ? XF_UNWINDING : XF_UNWINDING | XF_EXIT;
    const u32 ctx = low = (low - sizeof(G_Ctx)) & ~15u; ctx_fill(c, gp<G_Ctx>(ctx), m32(sp), sp + 20); gp<G_Ctx>(ctx)->eax = val; c.esp = low;
    for (u32 f = m32(g_fs); f != target; ) {
        if (f == END) { if (!target) break; raise_status(c, 0xC0000029u, rec); }                     // target not in the chain
        if (target && f > target) raise_status(c, 0xC0000029u, rec);
        if (!in_stack(f)) raise_status(c, 0xC0000028u, rec);
        u32 d; const u32 k = run_handler(c, f, rec, ctx, d, true);
        if (k == 3) f = d; else if (k != 1) raise_status(c, 0xC0000026u, rec);
        f = m32(f); m32(g_fs) = f;
    }
    const u16 cw = c.cw; c = old; c.cw = cw; c.eax = val;
}
}
