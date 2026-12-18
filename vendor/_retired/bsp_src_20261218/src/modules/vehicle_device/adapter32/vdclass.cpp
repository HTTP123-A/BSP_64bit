// vdclass.cpp - B10 [vdclass]: capture-at-load of DeviceClass ResolveFromLua 0x443090 and its readers
// (claude2 shadow_ai_load_new, 09/12/2026). CHUA THU trong game.
//
// Why capture and not a live shadow: the C++ port (vd_classes.h) reads the row through a Lua stack API. Running it
// live means calling the game's Lua (lua_getfield / lua_next / lua_tolstring) a second time: lua_tolstring converts
// numbers to strings in place, getfield can run __index metamethods and allocate (GC step), and the port's
// row.Got = true is a write into the game's table. None of that is passive. So the DLL only READS the Lua heap
// directly (TValue/Table/Node/TString layout of the exe's Lua 5.1, no Lua call, no stack or refcount change),
// records the row, the host calls the exe makes (effect / mesh / bullet class / soldier) and the finished descriptor,
// and vd_capcmp.py (+ vd_replay.exe, x64 port with an ordered snapshot Lua) compares offline.
//
// Hooks (capture_hook.h: entry jmp + trampoline, exit by return-address swap; callers see the exe's own
// EAX/ECX/EDX/EFLAGS/x87/XMM):
//   0x443090 ResolveFromLua (ECX = id, DL = retain; ret)      plen 8  6A FF 64 A1 00 00 00 00
//     entry, id not cached in the registry [0xE17BF4]: 'VROW' = id, dl, cw, DeviceClass[id] serialized (next() order)
//     exit: 'VDSC' = EAX + descriptor memory (size by vtable) + vectors / strings / Emberkek tree
//     cached id: 'VHIT' = id, dl, EAX at exit (offline: the same pointer as the first resolution)
//   host functions, logged only inside a live 0x443090 on the same thread ('VHST' = kind, input, flag, handle):
//     0x870CD0 Effect(ECX = out, EDX = id, [esp+4] flag; ret 4)       plen 5  51 56 57 8B FA
//     0x871BA0 EffectByName(ECX = out, EDX = NativeString*, flag; ret 4) plen 5 51 56 57 8B FA
//     0x7188A0 Mesh(ECX = NativeString*) -> EAX                       plen 9  56 57 8B F1 E8 rel32 (relocated)
//     0x6EA910 BulletClass(ECX = out, EDX = id)                       plen 6  55 8B EC 83 E4 F8
//     0x4B1400 Soldier(ECX = NativeString*) -> EAX                    plen 6  64 A1 00 00 00 00
// callsite_regs.py (09/12): 443090 callers 443491 / 9614F9 / 961591 read EAX only; host results are passed through.
//
// Lua 5.1 layout in the exe (disassembly of index2adr 0xA67230, lua_tolstring 0xA67810, luaH_next 0xA6EF60):
//   L = [[[0xE188A8]+1A0Ch]+4]; globals TValue at L+48h; TValue 16 bytes (value +0, tt +8);
//   Table: metatable +8, array +0Ch, node +10h, lsizenode +7, sizearray +1Ch; Node 32 bytes (val +0, key +10h,
//   key tt +18h); TString len +0Ch, chars +10h. next() order: array 1..sizearray, then nodes 0..2^lsizenode-1.
//
// ini [vdclass]: enabled=0, mode=capture (shadow = capture, see above), report_s=60, file=vdclass_cap.bin,
// max_mb=64, hosts=1 (0: no host hooks, handles compared as null / non-null only).
// Log every report_s while something happened:
//   "vdclass: N calls, 0 differences, S skipped, pc53 K, other cw O (capture: R rows, H cached, X host calls, M MB -> file)"
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "ultra.h"
#include "../../mission/adapter32/capture_hook.h"
#include <cstdio>
#include <cstring>
#include <vector>

namespace ultra::vdclass {
namespace {
static_assert(sizeof(void*) == 4, "vdclass hooks exe code: 32-bit DLL only");

constexpr uintptr_t kResolve = 0x443090, kEffect = 0x870CD0, kEffectName = 0x871BA0, kMesh = 0x7188A0,
                    kBullet = 0x6EA910, kSoldier = 0x4B1400;
const uint8_t kOrigResolve[8] = {0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00};
const uint8_t kOrigEffect[5] = {0x51, 0x56, 0x57, 0x8B, 0xFA};
const uint8_t kOrigMesh[9] = {0x56, 0x57, 0x8B, 0xF1, 0xE8, 0, 0, 0, 0};   // rel32 filled from the live bytes
const uint8_t kOrigBullet[6] = {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8};
const uint8_t kOrigSoldier[6] = {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00};
constexpr uint32_t kWorld = 0xE188A8, kRegistry = 0xE17BF4;
enum { SLOT_RESOLVE, SLOT_EFFECT, SLOT_EFFECTNAME, SLOT_MESH, SLOT_BULLET, SLOT_SOLDIER };
enum { K_EFX = 1, K_EFXNAME, K_MESH, K_BULLET, K_SOLDIER };

constexpr uint32_t kMagic = 0x43445642u;   // 'BVDC'
constexpr uint32_t kVersion = 1;
constexpr uint32_t FourCC(char a, char b, char c, char d) { return uint32_t(uint8_t(a)) | uint32_t(uint8_t(b)) << 8 | uint32_t(uint8_t(c)) << 16 | uint32_t(uint8_t(d)) << 24; }

CRITICAL_SECTION g_cs;
FILE* g_file;
uint64_t g_bytes, g_maxBytes;
volatile long g_calls, g_skipped, g_pc53, g_other, g_rows, g_hits, g_hosts, g_seq, g_noRow;

// live 0x443090 frames of this thread: entry slot address (stack) and sequence number; host calls belong to the top
struct Live { uint32_t slotAddr; long seq; };
struct TLive { int n; Live f[16]; };
TLive& Lives() { thread_local TLive t; return t; }
thread_local uint32_t t_hostSp;   // entry slot address of the host call being logged (a host called by a host: not logged)
void PurgeLive(uint32_t here) {   // frames at or below `here` are dead (returned or unwound)
    TLive& T = Lives();
    while (T.n > 0 && T.f[T.n - 1].slotAddr <= here) --T.n;
}

// ------------------------------------------------------------------ record buffer (fixed, no heap in the hooks)
struct Out {
    uint8_t* b;
    uint32_t n, cap;
    bool ok = true, full = false;
    void Raw(const void* p, uint32_t k) {
        if (n + k > cap) { full = true; return; }
        memcpy(b + n, p, k);
        n += k;
    }
    void U32(uint32_t v) { Raw(&v, 4); }
    void U16(uint16_t v) { Raw(&v, 2); }
    void U8(uint8_t v) { Raw(&v, 1); }
    void F64(double v) { Raw(&v, 8); }
    void Mem(uint32_t a, uint32_t k) {
        if (n + k > cap) { full = true; return; }
        if (!caphook::SafeCopy(b + n, a, k)) { ok = false; memset(b + n, 0, k); }
        n += k;
    }
};
constexpr uint32_t kBuf = 1u << 20;   // per thread, allocated once (VirtualAlloc) on first use
uint8_t* TBuf(int which) {
    thread_local uint8_t* p[2];
    if (!p[which]) p[which] = static_cast<uint8_t*>(VirtualAlloc(nullptr, kBuf, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    return p[which];
}
void Write(uint32_t tag, long seq, const Out& o) {
    EnterCriticalSection(&g_cs);
    if (g_file && !o.full && g_bytes + o.n + 12 <= g_maxBytes) {
        const uint32_t h[3] = {tag, uint32_t(seq), o.n};
        fwrite(h, 4, 3, g_file);
        fwrite(o.b, 1, o.n, g_file);
        fflush(g_file);
        g_bytes += o.n + 12;
    } else {
        _InterlockedIncrement(&g_skipped);
    }
    LeaveCriticalSection(&g_cs);
}
uint32_t RU(uint32_t a, bool* ok) { return caphook::RU(a, ok); }

// ------------------------------------------------------------------ Lua heap walker (read only)
// value encoding: u8 tt; 0 nil; 1 u8 bool; 3 f64; 4 u32 len + bytes; 5 u8 hasMetatable, u32 count, count x (key, value);
// 0xFE table too deep / too big / cycle (offline: skipped); other tt (function, userdata, thread): the tt only.
struct Walk {
    Out& o;
    int budget = 200000;
    uint32_t path[24];
    int depth = 0;
    bool bad = false;   // unreadable memory or limits hit
    bool mt = false;    // a table with a metatable (port reads raw values: compared but flagged)
    void Str(uint32_t ts) {
        bool ok = true;
        const uint32_t len = RU(ts + 0xC, &ok);
        if (!ok || len > (1u << 20)) { bad = true; o.U32(0); return; }
        o.U32(len);
        o.Mem(ts + 0x10, len);
        if (!o.ok) bad = true;
    }
    void Value(uint32_t tv) {   // TValue address
        bool ok = true;
        const uint32_t tt = RU(tv + 8, &ok);
        if (!ok) { bad = true; o.U8(0); return; }
        switch (tt) {
        case 0: o.U8(0); break;
        case 1: o.U8(1); o.U8(RU(tv, &ok) ? 1 : 0); break;
        case 3: { double d = 0; if (!caphook::SafeCopy(&d, tv, 8)) bad = true; o.U8(3); o.F64(d); break; }
        case 4: o.U8(4); Str(RU(tv, &ok)); break;
        case 5: Table(RU(tv, &ok)); break;
        default: o.U8(uint8_t(tt)); break;
        }
        if (!ok) bad = true;
    }
    void Table(uint32_t t) {
        for (int i = 0; i < depth; ++i)
            if (path[i] == t) { o.U8(0xFE); bad = true; return; }
        if (depth >= 24) { o.U8(0xFE); bad = true; return; }
        bool ok = true;
        const uint32_t meta = RU(t + 8, &ok), arr = RU(t + 0xC, &ok), node = RU(t + 0x10, &ok),
                       sizearray = RU(t + 0x1C, &ok);
        uint8_t lsz = 0;
        if (!caphook::SafeCopy(&lsz, t + 7, 1)) ok = false;
        if (!ok || sizearray > (1u << 20) || lsz > 20) { o.U8(0xFE); bad = true; return; }
        if (meta) mt = true;
        o.U8(5);
        o.U8(meta ? 1 : 0);
        const uint32_t countAt = o.n;
        o.U32(0);
        uint32_t count = 0;
        path[depth++] = t;
        for (uint32_t i = 0; i < sizearray && !bad; ++i) {   // array part: keys 1..sizearray
            const uint32_t tv = arr + 16 * i;
            if (RU(tv + 8, &ok) == 0) continue;
            if (--budget < 0) { bad = true; break; }
            o.U8(3); o.F64(double(i) + 1.0);
            Value(tv);
            ++count;
        }
        const uint32_t nn = 1u << lsz;
        for (uint32_t i = 0; i < nn && !bad; ++i) {          // hash part in node order (luaH_next)
            const uint32_t nd = node + 32 * i;
            if (RU(nd + 8, &ok) == 0) continue;               // nil value: next() skips it
            if (--budget < 0) { bad = true; break; }
            KeyValue(nd + 0x10);
            Value(nd);
            ++count;
        }
        --depth;
        if (!ok) bad = true;
        if (o.n >= countAt + 4) memcpy(o.b + countAt, &count, 4);
    }
    void KeyValue(uint32_t k) { Value(k); }   // TKey: value +0, tt +8 (same as a TValue)
};

// globals["DeviceClass"][id] -> TValue address (0: not found)
uint32_t FindStrKey(uint32_t t, const char* key, bool* ok) {
    const uint32_t klen = uint32_t(strlen(key)), node = RU(t + 0x10, ok);
    uint8_t lsz = 0;
    if (!caphook::SafeCopy(&lsz, t + 7, 1) || lsz > 24) { *ok = false; return 0; }
    for (uint32_t i = 0, nn = 1u << lsz; i < nn && *ok; ++i) {
        const uint32_t nd = node + 32 * i;
        if (RU(nd + 0x18, ok) != 4) continue;
        const uint32_t ts = RU(nd + 0x10, ok);
        if (RU(ts + 0xC, ok) != klen) continue;
        char tmp[64];
        if (klen < sizeof tmp && caphook::SafeCopy(tmp, ts + 0x10, klen) && !memcmp(tmp, key, klen)) return nd;
    }
    return 0;
}
uint32_t FindNumKey(uint32_t t, double key, bool* ok) {
    const uint32_t arr = RU(t + 0xC, ok), sizearray = RU(t + 0x1C, ok), node = RU(t + 0x10, ok);
    if (key >= 1.0 && key <= double(sizearray) && key == double(int64_t(key))) return arr + 16 * (uint32_t(key) - 1);
    uint8_t lsz = 0;
    if (!caphook::SafeCopy(&lsz, t + 7, 1) || lsz > 24) { *ok = false; return 0; }
    for (uint32_t i = 0, nn = 1u << lsz; i < nn && *ok; ++i) {
        const uint32_t nd = node + 32 * i;
        if (RU(nd + 0x18, ok) != 3) continue;
        double d = 0;
        if (caphook::SafeCopy(&d, nd + 0x10, 8) && d == key) return nd;
    }
    return 0;
}

// row status: 0 ok, 1 no lua_State, 2 globals not a table, 3 no DeviceClass table, 4 walker limits / unreadable
uint8_t SerializeRowL(uint32_t L, int32_t id, Out& o, bool* meta) {   // L = lua_State* (selftest: a real Lua 5.1.5 x86)
    bool ok = true;
    if (!L) { o.U8(0); return 1; }
    if (RU(L + 0x50, &ok) != 5 || !ok) { o.U8(0); return 2; }
    const uint32_t G = RU(L + 0x48, &ok);
    const uint32_t dcNode = FindStrKey(G, "DeviceClass", &ok);
    if (!ok || !dcNode || RU(dcNode + 8, &ok) != 5) { o.U8(0); return 3; }
    const uint32_t dc = RU(dcNode, &ok);
    const uint32_t tv = FindNumKey(dc, double(id), &ok);
    if (!ok) { o.U8(0); return 4; }
    if (!tv) { o.U8(0); return 0; }   // DeviceClass[id] is nil
    Walk w{o};
    w.Value(tv);
    *meta = w.mt;
    return (w.bad || !o.ok || o.full) ? 4 : 0;
}
// 0x443090: mov ecx, [0xE188A8]; add ecx, 1A0Ch (an object INSIDE the world, no load); the Lua calls take [ecx+4].
// So L = [world+1A10h]. (review 09/12: the first version loaded [world+1A0Ch] as a pointer and no row was ever read.)
uint8_t SerializeRowW(uint32_t worldVar, int32_t id, Out& o, bool* meta) {   // worldVar = kWorld (selftest: a fake one)
    bool ok = true;
    const uint32_t world = RU(worldVar, &ok), L = ok && world ? RU(world + 0x1A10, &ok) : 0;
    if (!ok) { o.U8(0); return 1; }
    return SerializeRowL(L, id, o, meta);
}
uint8_t SerializeRow(int32_t id, Out& o, bool* meta) { return SerializeRowW(kWorld, id, o, meta); }

// ------------------------------------------------------------------ descriptor memory blocks
struct Blocks {
    Out& o;
    uint32_t count = 0, countAt;
    bool bad = false;
    explicit Blocks(Out& out) : o(out) { countAt = o.n; o.U32(0); }
    void Add(uint32_t a, uint32_t n) {
        if (!a || !n) return;
        if (n > (1u << 20) || !caphook::Readable(a, n)) { bad = true; return; }
        o.U32(a); o.U32(n); o.Mem(a, n);
        ++count;
    }
    void CStr(uint32_t p) {
        if (!p) return;
        uint32_t n = 0;
        char c = 1;
        while (n < 4096 && caphook::SafeCopy(&c, p + n, 1) && c) ++n;
        Add(p, n + 1);
    }
    void Done() { if (o.n >= countAt + 4) memcpy(o.b + countAt, &count, 4); }
};
uint32_t DescSize(uint32_t vt) {
    switch (vt) {
    case 0xCE45E0: case 0xCE4614: case 0xCE4648: case 0xCE467C: return 0xDC;
    case 0xCE4560: return 0xE8;
    case 0xCE459C: return 0x18C;
    case 0xCE46C0: return 0xEC;
    default: return 0x18C;
    }
}
void EmberWalk(Blocks& B, uint32_t n, int depth, int& budget) {
    if (depth > 64 || --budget < 0) { B.bad = true; return; }
    B.Add(n, 0x58);
    uint8_t isnil = 1;
    if (!caphook::SafeCopy(&isnil, n + 0x55, 1)) { B.bad = true; return; }
    if (isnil) return;
    bool ok = true;
    const uint32_t l = RU(n, &ok), r = RU(n + 8, &ok);
    if (!ok) { B.bad = true; return; }
    EmberWalk(B, l, depth + 1, budget);
    EmberWalk(B, r, depth + 1, budget);
}
bool DumpDesc(uint32_t c, Out& o) {
    Blocks B(o);
    bool ok = true;
    const uint32_t vt = RU(c, &ok);
    B.Add(c, DescSize(vt));
    B.CStr(RU(c + 0x54, &ok));                                         // Name
    for (uint32_t off : {0x38u, 0x58u}) {                              // Mesh / Comment NativeString {len, char*}
        const uint32_t len = RU(c + off, &ok), p = RU(c + off + 4, &ok);
        if (p && len < 4096) B.Add(p, len + 1);
    }
    const auto vec = [&](uint32_t bOff, uint32_t eOff, uint32_t step) {
        const uint32_t b = RU(c + bOff, &ok), e = RU(c + eOff, &ok);
        if (b && e >= b && (e - b) / step <= 4096) B.Add(b, e - b);
        else if (b) B.bad = true;
    };
    vec(0x1C, 0x20, 0x30);   // sections
    vec(0x0C, 0x10, 0x10);   // fake explosion effects
    const uint32_t bp = RU(c + 0x74, &ok), bn = RU(c + 0x78, &ok);
    if (bp && int32_t(bn) > 0 && bn <= 4096) B.Add(bp, 0x48 * bn);
    const uint32_t head = RU(c + 0x64, &ok);
    if (head) {
        B.Add(head, 0x58);
        int budget = 4096;
        const uint32_t root = RU(head + 4, &ok);
        if (root && root != head) EmberWalk(B, root, 0, budget);
    }
    B.Done();
    return ok && !B.bad && o.ok && !o.full;
}

// ------------------------------------------------------------------ hooks
bool OnEntry(int slot, caphook::Regs* r) {
    uint32_t* st = caphook::EntryStack(r);
    const uint32_t here = uint32_t(uintptr_t(st));
    if (slot != SLOT_RESOLVE) {   // host: only inside a live 0x443090 of this thread
        PurgeLive(here);
        if (Lives().n == 0) return false;
        if (t_hostSp > here) return false;   // inside a logged host call (t_hostSp <= here: that call is gone)
        t_hostSp = here;
        if (slot == SLOT_EFFECT || slot == SLOT_EFFECTNAME) caphook::SetUser(r->ecx, r->edx, st[1]);
        else if (slot == SLOT_BULLET) caphook::SetUser(r->ecx, r->edx, 0);
        else caphook::SetUser(0, r->ecx, 0);   // mesh / soldier: result in EAX, ECX = NativeString*
        return true;
    }
    _InterlockedIncrement(&g_calls);
    const unsigned pc = (caphook::SavedCw(r) >> 8) & 3;
    if (pc == 2) _InterlockedIncrement(&g_pc53);
    else if (pc != 0) _InterlockedIncrement(&g_other);
    const int32_t id = int32_t(r->ecx);
    const uint8_t dl = uint8_t(r->edx);
    bool ok = true, cached = false;
    const uint32_t reg = RU(kRegistry, &ok);   // 0x441780 singleton: +4 data, +8 count (signed compare in the exe)
    if (ok && reg && id >= 0) {
        const uint32_t data = RU(reg + 4, &ok), count = RU(reg + 8, &ok);
        if (ok && uint32_t(id) < count && data) cached = RU(data + 4 * uint32_t(id), &ok) != 0 && ok;
    }
    const long seq = _InterlockedIncrement(&g_seq);
    PurgeLive(here);
    TLive& T = Lives();
    if (T.n < 16) T.f[T.n++] = Live{here, seq};
    caphook::SetUser(uint32_t(seq), (cached ? 1u : 0u) | uint32_t(caphook::SavedCw(r)) << 16, uint32_t(id));
    if (cached) return true;
    Out o{TBuf(0), 0, kBuf};
    if (!o.b) { _InterlockedIncrement(&g_skipped); return true; }
    o.U32(uint32_t(id)); o.U8(dl); o.U16(caphook::SavedCw(r));
    const uint32_t statusAt = o.n;
    o.U8(0); o.U8(0);
    bool meta = false;
    const uint8_t status = SerializeRow(id, o, &meta);
    if (o.n >= statusAt + 2) { o.b[statusAt] = status; o.b[statusAt + 1] = meta ? 1 : 0; }
    if (status) {
        _InterlockedIncrement(&g_skipped);
        if (_InterlockedIncrement(&g_noRow) <= 3) Log("vdclass: row not read: status %u, id %d (nothing to compare offline)", status, id);
    }
    Write(FourCC('V', 'R', 'O', 'W'), seq, o);
    _InterlockedIncrement(&g_rows);
    return true;
}

void OnExit(int slot, caphook::Regs* r) {
    if (slot == SLOT_RESOLVE) {
        const long seq = long(caphook::User(0));
        const bool cached = (caphook::User(1) & 1) != 0;
        const uint16_t cw = uint16_t(caphook::User(1) >> 16);
        const int32_t id = int32_t(caphook::User(2));
        TLive& T = Lives();
        while (T.n > 0 && T.f[T.n - 1].seq != seq) --T.n;   // frames above it are dead
        if (T.n > 0) --T.n;
        Out o{TBuf(1), 0, kBuf};
        if (!o.b) { _InterlockedIncrement(&g_skipped); return; }
        o.U32(uint32_t(id)); o.U32(r->eax);
        if (cached) {
            o.U16(cw);
            Write(FourCC('V', 'H', 'I', 'T'), seq, o);
            _InterlockedIncrement(&g_hits);
            return;
        }
        const bool good = r->eax ? DumpDesc(r->eax, o) : (o.U32(0), true);
        if (!good) _InterlockedIncrement(&g_skipped);
        Write(FourCC('V', 'D', 'S', 'C'), seq, o);
        return;
    }
    t_hostSp = 0;
    TLive& T = Lives();
    const long seq = T.n > 0 ? T.f[T.n - 1].seq : 0;
    uint8_t tmp[4200];
    Out o{tmp, 0, sizeof tmp};
    bool ok = true;
    uint8_t kind = 0;
    uint32_t handle = 0;
    switch (slot) {
    case SLOT_EFFECT: kind = K_EFX; handle = RU(caphook::User(0), &ok); break;
    case SLOT_EFFECTNAME: kind = K_EFXNAME; handle = RU(caphook::User(0), &ok); break;
    case SLOT_BULLET: kind = K_BULLET; handle = RU(caphook::User(0), &ok); break;
    case SLOT_MESH: kind = K_MESH; handle = r->eax; break;
    default: kind = K_SOLDIER; handle = r->eax; break;
    }
    o.U8(kind); o.U32(handle); o.U32(caphook::User(2));
    if (kind == K_EFX || kind == K_BULLET) {
        o.U32(caphook::User(1));   // id
    } else {                       // NativeString {len, char*}
        const uint32_t ns = caphook::User(1), len = RU(ns, &ok), p = RU(ns + 4, &ok);
        const uint32_t n = (ok && p && len < 4096) ? len : 0;
        o.U32(n);
        o.Mem(p, n);
    }
    if (!ok || !o.ok) _InterlockedIncrement(&g_skipped);
    Write(FourCC('V', 'H', 'S', 'T'), seq, o);
    _InterlockedIncrement(&g_hosts);
}

long g_reportS = 60;
DWORD WINAPI ReportThread(void*) {
    long last = -1;
    for (;;) {
        Sleep(DWORD(g_reportS) * 1000);
        const long c = g_calls;
        if (c == last) continue;
        last = c;
        EnterCriticalSection(&g_cs);
        const double mb = double(g_bytes) / 1048576.0;
        LeaveCriticalSection(&g_cs);
        Log("vdclass: %ld calls, 0 differences, %ld skipped, pc53 %ld, other cw %ld (capture: %ld rows, %ld cached, %ld host calls, "
            "%.1f MB -> file, rows not read %ld, lost exits %ld; differences: vd_capcmp.py offline)", g_calls, g_skipped, g_pc53, g_other, g_rows,
            g_hits, g_hosts, mb, g_noRow, caphook::Lost());
    }
}

}  // namespace

void Install() {
    if (!IniInt("vdclass", "enabled", 0)) return;
    char mode[32], name[MAX_PATH];
    IniString("vdclass", "mode", "capture", mode, sizeof mode);
    if (_stricmp(mode, "capture") != 0 && _stricmp(mode, "shadow") != 0) { Log("vdclass: mode=%s unknown (capture|shadow) - NOT installed", mode); return; }
    g_reportS = IniInt("vdclass", "report_s", 60);
    if (g_reportS < 5) g_reportS = 5;
    g_maxBytes = uint64_t(IniInt("vdclass", "max_mb", 64)) << 20;
    const bool hosts = IniInt("vdclass", "hosts", 1) != 0;
    IniString("vdclass", "file", "vdclass_cap.bin", name, sizeof name);
    InitializeCriticalSection(&g_cs);
    caphook::KeepPrevious(name);   // a test with two game starts keeps both captures (name and name.prev)
    g_file = fopen(name, "wb");
    if (!g_file) { Log("vdclass: cannot open %s - NOT installed", name); return; }
    const uint32_t hdr[2] = {kMagic, kVersion};
    fwrite(hdr, 4, 2, g_file);
    g_bytes = 8;
    char why[128];
    int n = 0, want = 1;
    // hosts first: they stay passive until 0x443090 is live
    if (hosts) {
        uint8_t mesh[9];
        memcpy(mesh, kOrigMesh, 9);
        memcpy(mesh + 5, reinterpret_cast<const void*>(kMesh + 5), 4);   // rel32 of the call (checked: E8 at +4 below)
        struct H { int slot; uintptr_t at; const uint8_t* orig; uint32_t plen, pop; int rel; const char* nm; };
        const H hs[5] = {{SLOT_EFFECT, kEffect, kOrigEffect, 5, 4, -1, "870CD0"},
                         {SLOT_EFFECTNAME, kEffectName, kOrigEffect, 5, 4, -1, "871BA0"},
                         {SLOT_MESH, kMesh, mesh, 9, 0, 4, "7188A0"},
                         {SLOT_BULLET, kBullet, kOrigBullet, 6, 0, -1, "6EA910"},
                         {SLOT_SOLDIER, kSoldier, kOrigSoldier, 6, 0, -1, "4B1400"}};
        want += 5;
        for (const H& h : hs) {
            if (caphook::Install(h.slot, h.at, h.orig, h.plen, h.pop, &OnEntry, &OnExit, why, sizeof why, h.rel)) ++n;
            else Log("vdclass: %s: %s", h.nm, why);
        }
    }
    if (caphook::Install(SLOT_RESOLVE, kResolve, kOrigResolve, sizeof kOrigResolve, 0, &OnEntry, &OnExit, why, sizeof why)) ++n;
    else Log("vdclass: 443090: %s", why);
    if (n < want) { Log("vdclass: %d of %d hooks - NOT installed (partial hooks stay passive)", n, want); return; }
    CloseHandle(CreateThread(nullptr, 0, &ReportThread, nullptr, 0, nullptr));
    Log("vdclass: capture on (mode %s), hooks 443090%s -> %s, max %u MB (CHUA THU)", mode,
        hosts ? " 870CD0 871BA0 7188A0 6EA910 4B1400" : "", name, unsigned(g_maxBytes >> 20));
}

}  // namespace ultra::vdclass
