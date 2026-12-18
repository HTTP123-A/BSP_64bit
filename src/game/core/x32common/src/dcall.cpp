// dcall.cpp - table + runner of dcall.h (claude2 direct_calls_1312, 13/12/2026). CHUA THU trong game. x86 only.
// No dependency on bsp_ultra (tests link this file alone); dcall_install.cpp feeds it the module rows and the ini.
#if defined(_M_IX86)
#include "dcall.h"
#include "dcall_body.h"
#include "stk_registry.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <intrin.h>
#include <cstring>
#include <utility>

using namespace dcall;

extern "C" {
volatile long dcall_on = 0;
volatile unsigned long dcall_callers = 0;
volatile long dcall_hits[M_COUNT];
volatile long dcall_refused = 0;
volatile long dcall_esp_bad = 0, dcall_body_calls = 0;
volatile long dcall_use_body = 1;
__declspec(thread) unsigned char* dcall_t_stk = nullptr;
__declspec(thread) u32 dcall_t_top = 0;
__declspec(thread) BodyRec* dcall_t_rec = nullptr;
}
// DC_BODY private stack: 256 KB per thread between two 64 KB no-access guards (a body deeper than its frame + 256 faults
// on the guard instead of writing into other memory), allocated at the first direct body call of the thread.
extern "C" int __cdecl dcall_stack_init() {
    if (dcall_t_stk) return 1;
    unsigned char* b = static_cast<unsigned char*>(VirtualAlloc(nullptr, kBodyStack + 0x20000u, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    if (!b) return 0;
    DWORD old;
    VirtualProtect(b, 0x10000u, PAGE_NOACCESS, &old);
    VirtualProtect(b + 0x10000u + kBodyStack, 0x10000u, PAGE_NOACCESS, &old);
    dcall_t_stk = b + 0x10000u;
    dcall_t_top = 0;
    dcall_t_rec = nullptr;
    stkreg::Add(dcall_t_stk, kBodyStack, &dcall_t_rec, &dcall_t_top, 12);   // offsetof(BodyRec, sbase)
    return 1;
}
// a record whose real ESP is <= the ESP of a new entry on the same stack belongs to a frame that was left without returning
// (longjmp of a Lua error, C++ throw through the body): drop it and take back its private stack.
extern "C" void __cdecl dcall_drop_dead(u32 esp) {
    const u32 sb = __readfsdword(4), lo = __readfsdword(0xE0C);
    if (!(esp >= lo && esp < sb)) return;
    while (dcall_t_rec && dcall_t_rec->sbase == sb && dcall_t_rec->esp <= esp) {
        dcall_t_top = dcall_t_rec->top;
        dcall_t_rec = dcall_t_rec->prev;
    }
}

namespace {
constexpr u32 kTab = 8192;                 // >= 3x the hooked VAs (2,128 in the harbour battle)
constexpr u32 kMaxRows = 6144;
constexpr u32 kMaxArgs = 32;               // dwords copied into a lift frame / typed call (more -> old way)
constexpr u32 kMinStack = 96u * 1024u;     // real stack left below the caller: less -> old way (deep Node_RenderChildren)
Ent g_tab[kTab];
u32 g_keys[kTab];                          // = g_tab[i].va, dense (32 KB): Find probes this, touches g_tab (229 KB) only on a hit (simcost_1412 DRAFT_2)
u32 g_probe = 0;                           // longest probe chain in g_tab
struct Pending { int mod; unsigned char type; const void* row; const void* run; };
Pending g_rows[kMaxRows];
u32 g_nrows = 0;

inline u32 Hash(u32 va) { return ((va >> 4) ^ (va >> 17)) & (kTab - 1u); }
inline const Ent* Find(u32 va) {
    u32 h = Hash(va);
    for (u32 k = 0;; ++k) {
        const u32 key = g_keys[h];
        if (key == va) return &g_tab[h];
        if (!key || k >= g_probe) return nullptr;
        h = (h + 1u) & (kTab - 1u);
    }
}

// ---- typed calls of a DC_ENTRY (exe convention C function)
template <size_t... I>
inline unsigned long long CallFast(const void* f, u32 ecx, u32 edx, const u32* a, std::index_sequence<I...>) {
    return reinterpret_cast<unsigned long long(__fastcall*)(u32, u32, decltype((void)I, u32())...)>(const_cast<void*>(f))(ecx, edx, a[I]...);
}
template <size_t... I>
inline double CallFastF(const void* f, u32 ecx, u32 edx, const u32* a, std::index_sequence<I...>) {
    return reinterpret_cast<double(__fastcall*)(u32, u32, decltype((void)I, u32())...)>(const_cast<void*>(f))(ecx, edx, a[I]...);
}
template <size_t... I>
inline unsigned long long CallCdecl(const void* f, const u32* a, std::index_sequence<I...>) {
    return reinterpret_cast<unsigned long long(__cdecl*)(decltype((void)I, u32())...)>(const_cast<void*>(f))(a[I]...);
}
template <size_t... I>
inline double CallCdeclF(const void* f, const u32* a, std::index_sequence<I...>) {
    return reinterpret_cast<double(__cdecl*)(decltype((void)I, u32())...)>(const_cast<void*>(f))(a[I]...);
}
template <size_t N>
__declspec(noinline) void Entry(const Ent& e, const Call& c, Res& r) {
    const bool st0 = (e.flags & F_ST0) != 0;
    if (e.flags & F_CDECL) {
        if (st0) { r.st0 = CallCdeclF(e.fn, c.args, std::make_index_sequence<N>()); r.eax = 0; r.edx = 0; }
        else { const unsigned long long v = CallCdecl(e.fn, c.args, std::make_index_sequence<N>()); r.eax = (u32)v; r.edx = (u32)(v >> 32); r.st0 = 0.0; }
    } else {
        if (st0) { r.st0 = CallFastF(e.fn, c.ecx, c.edx, c.args, std::make_index_sequence<N>()); r.eax = 0; r.edx = 0; }
        else { const unsigned long long v = CallFast(e.fn, c.ecx, c.edx, c.args, std::make_index_sequence<N>()); r.eax = (u32)v; r.edx = (u32)(v >> 32); r.st0 = 0.0; }
    }
}
typedef void (*EntryFn)(const Ent&, const Call&, Res&);
const EntryFn kEntry[13] = {&Entry<0>, &Entry<1>, &Entry<2>, &Entry<3>, &Entry<4>, &Entry<5>, &Entry<6>,
                            &Entry<7>, &Entry<8>, &Entry<9>, &Entry<10>, &Entry<11>, &Entry<12>};

__declspec(noinline) int Lift(const Ent& e, const Call& c, Res& r) {
    // [register block][return address][arguments] = what the stub hands its helper (r, and entry = r + 28)
    struct alignas(16) Frame { LhRegs g; u32 ret; u32 a[kMaxArgs]; } f;
    f.g.eax = c.eax; f.g.ecx = c.ecx; f.g.edx = c.edx; f.g.ebx = c.ebx; f.g.esi = c.esi; f.g.edi = c.edi; f.g.ebp = 0;
    f.ret = c.ret_va;
    const u32 n = (u32)c.n < kMaxArgs ? (u32)c.n : kMaxArgs;
    if (n) std::memcpy(f.a, c.args, 4u * n);
    for (u32 k = n; k < e.nargw && k < kMaxArgs; ++k) f.a[k] = 0;   // beyond the pushed arguments: the bridge had stale stack
    LhOut o;
    o.st0 = 0.0; o.fallback = 0; o.edx = 0;
    const u32 eax = reinterpret_cast<LhFn>(const_cast<void*>(e.fn))(&f.g, &o);
    if (o.fallback) return 0;                 // body did not run: the old way runs it (or its trampoline)
    r.eax = (e.flags & F_EAX_KEEP) ? c.eax : eax;
    r.edx = (e.flags & F_EDX_OUT) ? o.edx : (e.flags & F_EDX_KEEP) ? c.edx : o.edx;
    r.st0 = (e.flags & F_ST0) ? o.st0 : 0.0;
    return 1;
}
}  // namespace

extern "C" int __cdecl dcall_try(int caller, const Call* c, Res* r) {
    if (!((dcall_callers >> caller) & 1u)) return 0;
    const u32 va = c->target;
    if (va - 0x401000u >= 0x8E1000u) return 0;              // not in the exe .text (0x401000..0xCE1136): DLL vtable, IAT, ...
    const Ent* e = Find(va);
    if (!e) return 0;
    const unsigned char* p = reinterpret_cast<const unsigned char*>(va);
    u32 rel;
    std::memcpy(&rel, p + 1, 4);
    if (p[0] != 0xE9u || rel != e->rel) { dcall_refused = dcall_refused + 1; return 0; }   // unhooked / re-hooked since
    // lift: run_lift copies nargw dwords whatever the caller pushed (cdecl rows copy a fixed 4: the bridge hands them what
    // lies above the real arguments); refuse only when the callee would pop more than was pushed. entry: typed call needs all.
    const int need = e->type != DC_ENTRY ? (int)(e->pop / 4u) : (int)e->nargw;
    if (((c->kind == RK_ST0) != ((e->flags & F_ST0) != 0)) || c->n < need || c->n < 0) {
        dcall_refused = dcall_refused + 1;
        return 0;
    }
    const u32 sp = reinterpret_cast<u32>(_AddressOfReturnAddress());
    const u32 lo = __readfsdword(0xE0C);                      // TEB DeallocationStack: the reserved bottom
    if (sp - lo < kMinStack) { dcall_refused = dcall_refused + 1; return 0; }
    if (e->type == DC_BODY) {
        if ((e->flags & F_LIVEIN) && !c->x) { dcall_refused = dcall_refused + 1; return 0; }
        if (!reinterpret_cast<dcall_body_fn>(const_cast<void*>(e->aux))(e->fn, c, r)) { dcall_refused = dcall_refused + 1; return 0; }
    } else if (e->type == DC_LIFT) {
        if ((e->flags & F_LIVEIN) && !c->x) { dcall_refused = dcall_refused + 1; return 0; }
        if (!Lift(*e, *c, *r)) { dcall_refused = dcall_refused + 1; return 0; }
    } else {
        if (e->nargw > 12u) return 0;
        kEntry[e->nargw](*e, *c, *r);
    }
    r->pop = e->pop;
    dcall_hits[caller] = dcall_hits[caller] + 1;
    return 1;
}

extern "C" void __cdecl dcall_add_lift(int mod, const LiftRow* rows, int n) {
    for (int i = 0; i < n && g_nrows < kMaxRows; ++i) g_rows[g_nrows++] = Pending{mod, DC_LIFT, &rows[i], nullptr};
}
extern "C" void __cdecl dcall_add_entry(int mod, const EntryRow* rows, int n) {
    for (int i = 0; i < n && g_nrows < kMaxRows; ++i) g_rows[g_nrows++] = Pending{mod, DC_ENTRY, &rows[i], nullptr};
}
extern "C" void __cdecl dcall_add_body(int mod, const BodyRow* rows, int n, dcall_body_fn run) {
    for (int i = 0; i < n && g_nrows < kMaxRows; ++i) g_rows[g_nrows++] = Pending{mod, DC_BODY, &rows[i], reinterpret_cast<const void*>(run)};
}
extern "C" void __cdecl dcall_reset() {
    dcall_on = 0;
    std::memset(g_tab, 0, sizeof(g_tab)); std::memset(g_keys, 0, sizeof(g_keys));
    g_probe = 0;
    g_nrows = 0;
}

// Registers each row whose VA starts with OUR E9 to that row's stub / entry. A VA claimed by two rows (two modules list
// it, only one won the hook) takes the row whose target the E9 really reaches. Returns the rows registered.
extern "C" int __cdecl dcall_build(unsigned long module_mask, unsigned long caller_mask) {
    dcall_on = 0;
    std::memset(g_tab, 0, sizeof(g_tab)); std::memset(g_keys, 0, sizeof(g_keys));
    g_probe = 0;
    int n = 0;
    for (u32 i = 0; i < g_nrows; ++i) {
        const Pending& pr = g_rows[i];
        if (!((module_mask >> pr.mod) & 1u)) continue;
        Ent e{};
        if (pr.type == DC_LIFT) {
            const LiftRow& l = *static_cast<const LiftRow*>(pr.row);
            e.va = l.va; e.fn = reinterpret_cast<const void*>(l.lh); e.nargw = l.nargw; e.pop = l.pop; e.flags = l.flags;
            if (!l.lh || !l.stub || l.nargw > kMaxArgs) continue;
            const unsigned char* p = reinterpret_cast<const unsigned char*>(l.va);
            u32 rel; std::memcpy(&rel, p + 1, 4);
            if (p[0] != 0xE9u || l.va + 5u + rel != reinterpret_cast<u32>(l.stub)) continue;
            e.rel = rel;
        } else if (pr.type == DC_BODY) {
            if (!dcall_use_body) continue;
            // the E9 must reach the module's stub for this VA: the BodyRow carries no stub, so the module registers its
            // body rows only for VAs it also lists as DC_LIFT rows; dcall_build pairs them (same VA, same module).
            const BodyRow& b = *static_cast<const BodyRow*>(pr.row);
            e.va = b.va; e.fn = &b; e.aux = pr.run; e.nargw = b.nargw; e.pop = b.pop; e.flags = b.flags;
            if (!b.f24 || !b.f53 || !pr.run || b.nargw > kMaxArgs) continue;
            const LiftRow* l = nullptr;
            for (u32 k = 0; k < g_nrows && !l; ++k)
                if (g_rows[k].type == DC_LIFT && g_rows[k].mod == pr.mod && static_cast<const LiftRow*>(g_rows[k].row)->va == b.va)
                    l = static_cast<const LiftRow*>(g_rows[k].row);
            if (!l || l->pop != b.pop) continue;
            const unsigned char* p = reinterpret_cast<const unsigned char*>(b.va);
            u32 rel; std::memcpy(&rel, p + 1, 4);
            if (p[0] != 0xE9u || b.va + 5u + rel != reinterpret_cast<u32>(l->stub)) continue;
            e.rel = rel;
        } else {
            const EntryRow& x = *static_cast<const EntryRow*>(pr.row);
            e.va = x.va; e.fn = x.fn; e.nargw = x.nstack; e.pop = x.pop; e.flags = x.flags;
            if (!x.fn || x.nstack > 12u) continue;
            if (!(x.flags & F_CDECL) && x.pop != 4u * x.nstack) continue;   // callee-pop entry must pop its stack args
            if ((x.flags & F_CDECL) && x.pop != 0u) continue;
            const unsigned char* p = reinterpret_cast<const unsigned char*>(x.va);
            u32 rel; std::memcpy(&rel, p + 1, 4);
            if (p[0] != 0xE9u || x.va + 5u + rel != reinterpret_cast<u32>(x.fn)) continue;
            e.rel = rel;
        }
        e.type = pr.type;
        e.mod = static_cast<unsigned char>(pr.mod);
        if (const Ent* have = Find(e.va)) {                         // a DC_BODY row replaces the DC_LIFT row of its VA
            if (e.type == DC_BODY && have->type == DC_LIFT && have->mod == e.mod) { *const_cast<Ent*>(have) = e; }
            continue;
        }
        u32 h = Hash(e.va), k = 0;
        while (g_keys[h]) { h = (h + 1u) & (kTab - 1u); ++k; }
        if (k > g_probe) g_probe = k;
        g_tab[h] = e; g_keys[h] = e.va;
        ++n;
    }
    dcall_callers = caller_mask;
    _ReadWriteBarrier();
    dcall_on = n > 0 ? 1 : 0;
    return n;
}
// per module count (dcall_install.cpp log)
extern "C" int __cdecl dcall_count(int mod) {
    int n = 0;
    for (u32 i = 0; i < kTab; ++i) if (g_tab[i].va && g_tab[i].mod == mod) ++n;
    return n;
}
extern "C" int __cdecl dcall_count_body() {
    int n = 0;
    for (u32 i = 0; i < kTab; ++i) if (g_tab[i].va && g_tab[i].type == DC_BODY) ++n;
    return n;
}
#endif
