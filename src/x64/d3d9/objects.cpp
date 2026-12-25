// objects.cpp - the guest objects: reference counts, memory of levels and buffers, Lock / Unlock, uploads. Rules taken from r4null.cpp (32-bit null device).
#include "facade.h"
#include "ring.h"
#include "../runtime/frame_scope.h"
#include "formats.h"
#include <deque>
#include <algorithm>
namespace x32::gfx {
static const u32 MARK = 0x39443364, DEAD = 0x44414544;             // "d3D9" / "DEAD"
u32 g_frame; volatile LONG64 g_low, g_high;
// ---- lock: owner thread id, nested entries allowed, no kernel object
static volatile LONG g_owner; static int g_depth;
Lock::Lock() {
    const LONG me = (LONG)GetCurrentThreadId(); if (g_owner == me) { ++g_depth; return; }
    for (u32 i = 0; i < 200; ++i) { if (!g_owner && !_InterlockedCompareExchange(&g_owner, me, 0)) return; YieldProcessor(); }
    const whose::Scope in(whose::Locks);
    for (u32 i = 0; g_owner || _InterlockedCompareExchange(&g_owner, me, 0); ++i) { if (i < 200) SwitchToThread(); else Sleep(1); }
}
Lock::~Lock() { if (g_depth) { --g_depth; return; } _InterlockedExchange(&g_owner, 0); }
// ---- guest blocks. A released block is used again only after 4,096 others: a late call through an old pointer stops with a clear message
static std::deque<u32> g_old;
static std::vector<Obj*> g_live;                                   // every object, for recreate(); at = its place
Obj::Obj(Kind k, Dev* d) : kind(k), dev(d) { at = (u32)g_live.size(); g_live.push_back(this); }
volatile u32 g_generation = 1;                                    // see short.h
// Quiet resources wait here for their move above 4 GB (objects_frame), the one locked longest ago first. An object knows its place (waits = place + 1) and leaves the list
// when it is released (its place becomes null). Used only under Lock, as every object.
static std::vector<Obj*> g_wait; static size_t g_waitAt;
Obj::~Obj() { if (waits) g_wait[waits - 1] = nullptr; ++g_generation; g_live[at] = g_live.back(); g_live[at]->at = at; g_live.pop_back(); if (g) { m32(g + 12) = DEAD; g_old.push_back(g); } }
u32 handle(Obj* o) {
    if (!o) return 0; if (o->g) return o->g;
    if (g_old.size() > 4096) { o->g = g_old.front(); g_old.pop_front(); } else if (!(o->g = gmalloc(16))) gstop(cur(), "d3d9: no guest memory for an object");
    m32(o->g) = vtable(o->kind); const u64 p = (u64)(uintptr_t)o; m32(o->g + 4) = (u32)p; m32(o->g + 8) = (u32)(p >> 32); m32(o->g + 12) = MARK; return o->g;
}
Obj* object(u32 g, u32 kinds) {
    if (!g) return nullptr; if (g < 0x10000 || m32(g + 12) != MARK) gstop(cur(), "d3d9: %08X is %s", g, g >= 0x10000 && m32(g + 12) == DEAD ? "an object the game had released" : "no object of ours");
    Obj* o = (Obj*)(uintptr_t)(m32(g + 4) | (u64)m32(g + 8) << 32); if (!(1u << o->kind & kinds)) gstop(cur(), "d3d9: %08X is an object of kind %u, not %X", g, o->kind, kinds); return o;
}
// ---- reference counts. A level surface / volume counts on its texture, swap chain and implicit surfaces on the device; a resource the game holds keeps the device
static Obj* root(Obj* o) { while (o && o->owner) o = o->owner; return o; }
static void take_dev(Obj* o) { if (!o->devRef && o->dev) { o->devRef = true; ++o->dev->priv; } }
static void drop_dev(Dev* d) { if (d && --d->priv == 0 && d->pub == 0) delete d; }
void hold_dev(Obj* o) { take_dev(o); }
u32 add_ref(Obj* o) { o = root(o); const LONG n = ++o->pub; if (n == 1 && o->kind != K_DEV && o->kind != K_D3D) take_dev(o); return (u32)n; }
u32 release(Obj* o) {
    o = root(o); const LONG n = --o->pub; if (n > 0) return (u32)n; if (n < 0) { ++o->pub; return 0; }
    if (o->kind == K_DEV) { const LONG held = o->priv; if (!held) delete o; return (u32)std::max<LONG>(held, 0); }
    Dev* d = o->devRef ? o->dev : nullptr; o->devRef = false; if (!o->priv) delete o; drop_dev(d); return 0;
}
void bind(Obj* o) { o = root(o); if (o && o->kind != K_DEV) ++o->priv; }
void unbind(Obj* o) { o = root(o); if (o && o->kind != K_DEV && --o->priv == 0 && o->pub == 0) delete o; }
// ---- formats, levels
void format_size(D3DFORMAT f, u32& bytes, u32& block) { format_bytes(f, bytes, block); }
void Level::layout(D3DFORMAT f, u32 w_, u32 h_, u32 d_) {
    u32 n, b; format_size(f, n, b); w = w_; h = h_; d = d_; if (b == 4) { pitch = std::max(1u, (w + 3) / 4) * n; rows = std::max(1u, (h + 3) / 4); } else { pitch = (w * n + 3) & ~3u; rows = h; } slice = pitch * rows; bytes = slice * d;
}
u8* Level::hot() {
    if (!mem) { mem = gmalloc(bytes, !hi); if (!mem) gstop(cur(), "d3d9: no guest memory for a texture level of %u bytes", bytes); g_low += bytes; if (hi) { memcpy(gp(mem), hi, bytes); free(hi); hi = nullptr; g_high -= bytes; } }
    return gp<u8>(mem);
}
void Level::drop() { if (mem) { gfree(mem); mem = 0; g_low -= bytes; } if (hi) { free(hi); hi = nullptr; g_high -= bytes; } }
// ---- live textures: managed ones nobody locked for 120 frames move above 4 GB (their bytes are in the renderer; the copy only answers a later Lock)
static std::vector<Tex*> g_tex;
Tex::Tex(Dev* dv, Kind k, u32 w_, u32 h_, u32 d_, u32 n, DWORD us, D3DFORMAT f, D3DPOOL p) : Obj(k, dv), w(w_), h(h_), d(d_), faces(k == K_CUBE ? 6 : 1), usage(us), fmt(f), pool(p) {
    u32 full = 1; for (u32 m = std::max({w, h, d}); m > 1; m >>= 1) ++full; levels = us & D3DUSAGE_AUTOGENMIPMAP ? (n == 1 ? 1 : full) : n ? std::min(n, full) : full; lv.resize(faces * levels);
    for (u32 i = 0; i < faces; ++i) for (u32 l = 0; l < levels; ++l) at(i, l)->layout(f, std::max(1u, w >> l), std::max(1u, h >> l), std::max(1u, d >> l)); g_tex.push_back(this); lastLock = g_frame;
}
Tex::~Tex() { if (id) ring::destroyed(id); for (auto& l : lv) { l.drop(); delete l.surf; } for (auto& t : g_tex) if (t == this) { t = g_tex.back(); g_tex.pop_back(); break; } }
Surf::~Surf() { if (id >= r4::kFirstId && !owner) ring::destroyed(id); own.drop(); }
Tex* new_texture(Dev* d, Kind k, u32 w, u32 h, u32 dp, u32 levels, DWORD usage, D3DFORMAT f, D3DPOOL p) {
    auto* t = new Tex(d, k, w, h, dp, levels, usage, f, p); hold_dev(t); t->id = ring::new_id();
    ring::put(r4::OP_CREATE_TEX, {t->id, k == K_TEX ? (u32)r4::RT_TEX2D : k == K_CUBE ? (u32)r4::RT_CUBE : (u32)r4::RT_VOLUME, w, h, dp, t->levels, usage, (u32)f, (u32)p, 0}); return t;
}
u32 surf_id(Surf* s) {
    if (!s) return 0; if (!s->id && s->owner) { s->id = ring::new_id(); ring::put(r4::OP_SURFACE, {s->id, s->owner->id, s->face, s->level}); } return s->id;
}
// Released buffers keep their memory for 600 frames (at most 16 MB): the game writes through pointers of old Locks (seen 09-11/12 in the 32-bit game)
static std::deque<std::pair<u32, u32>> g_hold; static u32 g_holdBytes;
static void expire() { while (!g_hold.empty() && (g_frame - g_hold.front().second >= 600 || g_holdBytes > (16u << 20))) { const u32 p = g_hold.front().first; g_holdBytes -= gsize(p); g_hold.pop_front(); gfree(p); } }
static std::vector<Buf*> g_buf;                                    // static buffers of 64 KB and more: bytes above 4 GB, a guest window only from Lock until 600 quiet frames later. Smaller ones keep theirs (late writes were seen there)
Buf::Buf(Dev* d, Kind k, u32 n, DWORD u, D3DFORMAT f, D3DPOOL p) : Obj(k, d), bytes(n), usage(u), fmt(f), pool(p) { if (n >= 65536 && !(u & D3DUSAGE_DYNAMIC)) g_buf.push_back(this); }
Buf::~Buf() {
    if (id) ring::destroyed(id); if (hi) { free(hi); g_high -= bytes; } for (auto& b : g_buf) if (b == this) { b = g_buf.back(); g_buf.pop_back(); break; }
    if (!mem) return; g_low -= bytes; if (bytes < 65536) { g_hold.push_back({mem, g_frame}); g_holdBytes += bytes; expire(); } else gfree(mem);
}
static void buf_mem(Buf* b) {
    b->lastLock = g_frame; if (b->mem) return; b->mem = gmalloc(b->bytes, !b->hi); if (!b->mem) gstop(cur(), "d3d9: no guest memory for a buffer of %u bytes", b->bytes); g_low += b->bytes; if (b->hi) { memcpy(gp(b->mem), b->hi, b->bytes); free(b->hi); b->hi = nullptr; g_high -= b->bytes; }
}
// ---- quiet textures and buffers go above 4 GB. Every 60th frame the ones that are due join g_wait; every frame moves kMoveBytes of the list, because all at once took 100-230 ms after a mission start
// (24.12). Asked again at the move: a texture that was locked while it waited stays where it is, as one that is not due. When low memory is short nothing waits: the whole list goes in this frame.
static const u32 kMoveBytes = 2u << 20, kMoveCall = 16u << 10;       // bytes a frame; what one move costs besides its bytes (malloc, the pages given back), in bytes
static u32 quiet_frames(const Obj* o) { static const u32 age = (u32)cfg("cold_frames", 120), win = (u32)cfg("buffer_frames", 600); return o->kind == K_VB || o->kind == K_IB ? win : age; }   // 0 = never
static bool is_quiet(const Obj* o, u32 lastLock) { const u32 n = quiet_frames(o); return n && g_frame - lastLock >= n; }
static bool is_due(const Tex* t) {
    if (t->pool != D3DPOOL_MANAGED || t->usage & D3DUSAGE_DYNAMIC || !is_quiet(t, t->lastLock)) return false;
    for (auto& l : t->lv) if (l.mem && !l.locked) return true; return false;
}
static bool is_due(const Buf* b) { return b->mem && b->open.empty() && is_quiet(b, b->lastLock); }
// A large piece (a level, a buffer) is copied over several frames; mem and hi change places when the copy is whole. Lock and release leave the half copy alone: move_quiet drops it.
static u8* g_copy; static u32 g_copied;
static void drop_copy() { free(g_copy); g_copy = nullptr; g_copied = 0; }
static bool move_piece(u32& mem, u8*& hi, u32 bytes, u64 budget, u64& spent) {   // false = goes on in the next frame
    if (spent >= budget) return false;
    if (!g_copy && !(g_copy = (u8*)malloc(bytes))) return true;           // no memory: the piece stays
    const u32 n = (u32)std::min<u64>(bytes - g_copied, budget - spent); memcpy(g_copy + g_copied, gp<u8>(mem) + g_copied, n); g_copied += n; spent += n; if (g_copied < bytes) return false;
    hi = g_copy; g_copy = nullptr; g_copied = 0; gfree(mem); mem = 0; g_low -= bytes; g_high += bytes; spent += kMoveCall; return true;
}
static void find_quiet() {
    const size_t from = g_wait.size(); const auto age = [](const Obj* o) { return g_frame - (o->kind == K_VB || o->kind == K_IB ? ((const Buf*)o)->lastLock : ((const Tex*)o)->lastLock); };
    for (Tex* t : g_tex) if (!t->waits && is_due(t)) g_wait.push_back(t);
    for (Buf* b : g_buf) if (!b->waits && is_due(b)) g_wait.push_back(b);
    std::stable_sort(g_wait.begin() + from, g_wait.end(), [&](const Obj* a, const Obj* b) { return age(a) > age(b); });
    for (size_t i = from; i < g_wait.size(); ++i) g_wait[i]->waits = (u32)i + 1;
}
static void move_quiet(u64 budget) {
    for (u64 spent = 0; g_waitAt < g_wait.size(); ++g_waitAt) {
        Obj* o = g_wait[g_waitAt]; if (!o) { drop_copy(); continue; }
        if (o->kind == K_VB || o->kind == K_IB) { auto* b = (Buf*)o; if (is_due(b) && !move_piece(b->mem, b->hi, b->bytes, budget, spent)) return; }
        else if (auto* t = (Tex*)o; is_due(t)) for (auto& l : t->lv) if (l.mem && !l.locked && !move_piece(l.mem, l.hi, l.bytes, budget, spent)) return;
        drop_copy(); o->waits = 0;                                        // still a copy here: the object was locked in between
    }
    g_wait.clear(); g_waitAt = 0;
}
void objects_frame() {
    ++g_frame; if (g_frame % 60 == 0) { expire(); find_quiet(); }
    if (!g_wait.empty()) move_quiet(gpages_short() ? ~0ull : kMoveBytes);
}
// After a driver reset the new renderer knows nothing: everything that lives is made again under its old number, with the bytes of our copies. What only the graphics card had (render targets) is empty, the game fills it.
void recreate() {
    const auto sort = [](const Obj* o) { return o->kind == K_SURF && o->owner ? 1 : 0; }; u32 n = 0; u64 sum = 0;
    for (int round = 0; round < 2; ++round) for (Obj* o : g_live) {
        if (o->id < r4::kFirstId || sort(o) != round) continue; ++n;
        if (o->kind == K_TEX || o->kind == K_CUBE || o->kind == K_VOL3) {
            auto* t = (Tex*)o; ring::put(r4::OP_CREATE_TEX, {t->id, t->kind == K_TEX ? (u32)r4::RT_TEX2D : t->kind == K_CUBE ? (u32)r4::RT_CUBE : (u32)r4::RT_VOLUME, t->w, t->h, t->d, t->levels, t->usage, (u32)t->fmt, (u32)t->pool, 0}); if (t->usage & (D3DUSAGE_RENDERTARGET | D3DUSAGE_DEPTHSTENCIL)) continue;
            u32 b, k; format_size(t->fmt, b, k); for (u32 f = 0; f < t->faces; ++f) for (u32 i = 0; i < t->levels; ++i) { Level* l = t->at(f, i); const u8* p = l->hi ? l->hi : l->mem ? gp<u8>(l->mem) : nullptr; if (p) for (u32 z = 0; z < l->d; ++z) ring::upload_tex(t->id, f, i, z, 0, 0, l->w, l->h, k, b, p + (size_t)z * l->slice, l->pitch); if (p) sum += l->bytes; }
            if (t->usage & D3DUSAGE_AUTOGENMIPMAP) ring::put(r4::OP_GEN_MIPS, {t->id});
        } else if (o->kind == K_SURF) {
            auto* s = (Surf*)o; if (s->owner) { ring::put(r4::OP_SURFACE, {s->id, s->owner->id, s->face, s->level}); continue; } const auto& d = s->desc; const bool rt = d.Usage & D3DUSAGE_RENDERTARGET, ds = d.Usage & D3DUSAGE_DEPTHSTENCIL;
            ring::put(r4::OP_CREATE_TEX, {s->id, rt ? (u32)r4::RT_SURF_RT : ds ? (u32)r4::RT_SURF_DS : (u32)r4::RT_SURF_PLAIN, d.Width, d.Height, 1, 1, d.Usage, (u32)d.Format, (u32)d.Pool, (u32)d.MultiSampleType}); if (rt || ds) continue;
            u32 b, k; format_size(d.Format, b, k); Level* l = s->lv; if (const u8* p = l->hi ? l->hi : l->mem ? gp<u8>(l->mem) : nullptr) ring::upload_tex(s->id, 0, 0, 0, 0, 0, l->w, l->h, k, b, p, l->pitch);
        } else if (o->kind == K_VB || o->kind == K_IB) {
            auto* b = (Buf*)o; ring::put(r4::OP_CREATE_BUF, {b->id, b->kind == K_IB ? 1u : 0u, b->bytes, b->usage, b->kind == K_IB ? (u32)b->fmt : 0u, 0}); if (const u8* p = b->hi ? b->hi : b->mem ? gp<u8>(b->mem) : nullptr) { ring::upload_buf(b->id, 0, p, b->bytes); sum += b->bytes; b->sent = true; }
        } else if (o->kind == K_DECL) {
            auto* x = (Decl*)o; const u32 e = (u32)x->el.size() - 1; if (auto* r = ring::rec<r4::DeclRec>(r4::OP_CREATE_DECL, e * 8)) { *r = {x->id, e}; memcpy(r + 1, x->el.data(), e * 8); }
        } else if (o->kind == K_VS || o->kind == K_PS) {
            auto* s = (Shader*)o; const u32 c = (u32)s->code.size() * 4; if (auto* r = ring::rec<r4::ShaderRec>(r4::OP_CREATE_SHADER, c)) { *r = {s->id, s->kind == K_PS ? 1u : 0u, c, 0}; memcpy(r + 1, s->code.data(), c); }
        }
    }
    glog("d3d9: %u objects made again after the loss of the graphics device, %llu MB", n, sum >> 20);
}
// ---- Lock / Unlock
HRESULT lock_level(Level* l, D3DFORMAT f, const D3DBOX* b, DWORD flags, u32& bits) {
    l->hot(); u32 n, k; format_size(f, n, k); l->box = b ? *b : D3DBOX{0, 0, l->w, l->h, 0, l->d}; l->locked = true; l->readOnly = (flags & D3DLOCK_READONLY) != 0;
    bits = l->mem + l->box.Front * l->slice + l->box.Top / k * l->pitch + l->box.Left / k * n; return D3D_OK;
}
void fill_level(Tex* t, u32 face, u32 level, const u8* p) {
    Level* l = t->at(face, level); u32 n, k; format_size(t->fmt, n, k); const u32 row = (l->w + k - 1) / k * n; l->drop(); u8* o = l->hi = (u8*)calloc(1, l->bytes); if (!o) gstop(cur(), "d3d9: no memory for a texture level"); g_high += l->bytes;
    for (u32 z = 0; z < l->d; ++z) { for (u32 y = 0; y < l->rows; ++y) memcpy(o + z * l->slice + y * l->pitch, p + (size_t)(z * l->rows + y) * row, row); if (t->id >= r4::kFirstId) ring::upload_tex(t->id, face, level, z, 0, 0, l->w, l->h, k, n, o + z * l->slice, l->pitch); }
}
void unlock_level(Obj* o, u32 face, u32 level, Level* l) {         // texture level or stand-alone surface: the locked part goes to the renderer
    if (!l->locked) return; l->locked = false; D3DFORMAT f; if (o->kind == K_SURF) f = ((Surf*)o)->desc.Format; else { f = ((Tex*)o)->fmt; ((Tex*)o)->lastLock = g_frame; }
    if (l->readOnly || !ring::on || o->id < r4::kFirstId) return; u32 n, k; format_size(f, n, k); const D3DBOX& b = l->box;
    for (u32 z = b.Front; z < b.Back; ++z) ring::upload_tex(o->id, face, level, z, b.Left, b.Top, b.Right, b.Bottom, k, n, gp<u8>(l->mem) + z * l->slice + b.Top / k * l->pitch + b.Left / k * n, l->pitch);
}
static HRESULT buf_lock(Buf* b, u32 off, u32 n, u32* out, DWORD fl) {
    if (!out) return D3DERR_INVALIDCALL; buf_mem(b); if (off > b->bytes) off = b->bytes; *out = b->mem + off;
    const u32 me = GetCurrentThreadId(); Buf::Open* o = nullptr; for (auto& x : b->open) if (x.tid == me) o = &x; if (!o) { b->open.push_back({me, 0, {}}); o = &b->open.back(); o->r.swap(b->spareRanges); } ++o->depth;
    // A new managed buffer of Direct3D 9 is dirty as a whole: it goes to the card at its first use, whatever the flags of the lock said. The game counts on it: after
    // the loss of the device (Apply on the Video page) it writes its saved buffers back through a lock with D3DLOCK_READONLY (LogicalVertexBuffer_RestoreAfterDeviceReset).
    if (!b->sent && b->bytes && !(b->usage & D3DUSAGE_DYNAMIC)) { o->r.assign(1, {0, b->bytes}); return D3D_OK; }
    if (!(fl & D3DLOCK_READONLY) && off < b->bytes) o->r.push_back({off, n && n <= b->bytes - off ? n : b->bytes - off}); return D3D_OK;
}
static HRESULT buf_unlock(Buf* b) {
    const u32 me = GetCurrentThreadId(); for (size_t i = 0; i < b->open.size(); ++i) { auto& o = b->open[i]; if (o.tid != me) continue; if (--o.depth) return D3D_OK; if (ring::on) for (auto& r : o.r) { ring::upload_buf(b->id, r.first, gp<u8>(b->mem) + r.first, r.second); b->sent = true; } o.r.clear(); o.r.swap(b->spareRanges); b->open.erase(b->open.begin() + i); return D3D_OK; }
    return D3D_OK;
}
// ---- methods every object has
static u32 m_add(Obj* o) { return add_ref(o); }
static u32 m_rel(Obj* o) { return release(o); }
static HRESULT m_dev(Obj* o, u32* out) { if (!out) return D3DERR_INVALIDCALL; add_ref(o->dev); *out = handle(o->dev); return D3D_OK; }
static HRESULT m_qi(Obj* o, const u32* iid, u32* out) {            // the exe asks only for what the object is; the first word of each IID names it
    static const struct { u32 d; u32 kinds; } T[] = {{0, ~0u}, {0x85C31227, 1u << K_TEX}, {0x580CA87E, 0x1C << 1}, {0xFFF32F81, 1u << K_CUBE}, {0x2518526C, 1u << K_VOL3}, {0x0CFBAF3A, 1u << K_SURF}, {0x05EEC05D, 0x378}, {0x24F416E6, 1u << K_VOL}, {0xB64BB1B5, 1u << K_VB}, {0x7C9DD65E, 1u << K_IB}, {0xD0223B96, 1u << K_DEV}, {0x794950F2, 1u << K_SC}, {0x81BDCBCA, 1u << K_D3D}};
    if (!out) return E_POINTER; for (auto& t : T) if (t.d == iid[0] && (t.kinds >> o->kind & 1)) { add_ref(o); *out = handle(o); return D3D_OK; } *out = 0; glog("d3d9: QueryInterface %08X on an object of kind %u: no", iid[0], o->kind); return E_NOINTERFACE;
}
static u32 m_prio(Obj* o, u32 p) { const u32 old = o->priority; o->priority = p; return old; }
static u32 m_getprio(Obj* o) { return o->priority; }
static void m_preload(Obj*) {}
static u32 m_type(Obj* o) { switch (o->kind) { case K_SURF: return D3DRTYPE_SURFACE; case K_VOL: return D3DRTYPE_VOLUME; case K_TEX: return D3DRTYPE_TEXTURE; case K_VOL3: return D3DRTYPE_VOLUMETEXTURE; case K_CUBE: return D3DRTYPE_CUBETEXTURE; case K_VB: return D3DRTYPE_VERTEXBUFFER; default: return D3DRTYPE_INDEXBUFFER; } }
// ---- textures
static D3DBOX box_of(const RECT* r) { return {(UINT)r->left, (UINT)r->top, (UINT)r->right, (UINT)r->bottom, 0, 1}; }
static DWORD level_usage(Tex* t) { return t->usage & (D3DUSAGE_RENDERTARGET | D3DUSAGE_DEPTHSTENCIL | D3DUSAGE_DYNAMIC); }
static void fill(Tex* t, Level* l, D3DSURFACE_DESC* d) { *d = {t->fmt, D3DRTYPE_SURFACE, level_usage(t), t->pool, D3DMULTISAMPLE_NONE, 0, l->w, l->h}; }
static HRESULT t_desc(Tex* t, u32 lv, D3DSURFACE_DESC* d) { Level* l = t->at(0, lv); if (!l || !d) return D3DERR_INVALIDCALL; fill(t, l, d); return D3D_OK; }
static HRESULT surface(Tex* t, u32 face, u32 lv, u32* out) {
    Level* l = t->at(face, lv); if (!l || !out) return D3DERR_INVALIDCALL; if (!l->surf) { auto* s = new Surf(t->dev); s->owner = t; s->lv = l; s->level = lv; s->face = face; fill(t, l, &s->desc); l->surf = s; } add_ref(t); *out = handle(l->surf); return D3D_OK;
}
static HRESULT t_surf(Tex* t, u32 lv, u32* out) { return surface(t, 0, lv, out); }
static HRESULT c_surf(Tex* t, u32 f, u32 lv, u32* out) { return surface(t, f, lv, out); }
static HRESULT rect_lock(Level* l, D3DFORMAT f, GRect* o, const RECT* r, DWORD fl) { if (!l || !o) return D3DERR_INVALIDCALL; const D3DBOX b = r ? box_of(r) : D3DBOX{}; o->pitch = (s32)l->pitch; return lock_level(l, f, r ? &b : nullptr, fl, o->bits); }
static HRESULT t_lock(Tex* t, u32 lv, GRect* o, const RECT* r, DWORD fl) { return rect_lock(t->at(0, lv), t->fmt, o, r, fl); }
static HRESULT c_lock(Tex* t, u32 f, u32 lv, GRect* o, const RECT* r, DWORD fl) { return rect_lock(t->at(f, lv), t->fmt, o, r, fl); }
static HRESULT c_unlock(Tex* t, u32 f, u32 lv) { Level* l = t->at(f, lv); if (!l) return D3DERR_INVALIDCALL; unlock_level(t, f, lv, l); return D3D_OK; }
static HRESULT t_unlock(Tex* t, u32 lv) { return c_unlock(t, 0, lv); }
static HRESULT t_dirty(Tex*, const void*) { return D3D_OK; }
static HRESULT c_dirty(Tex*, u32, const void*) { return D3D_OK; }
static u32 t_levels(Tex* t) { return t->levels; }
static u32 t_setlod(Tex* t, u32 v) { const u32 old = t->lod; t->lod = std::min(v, t->levels - 1); return old; }
static u32 t_getlod(Tex* t) { return t->lod; }
static HRESULT t_filter(Tex*, u32) { return D3D_OK; }
static u32 t_getfilter(Tex*) { return D3DTEXF_LINEAR; }
static void t_mips(Tex* t) { ring::put(r4::OP_GEN_MIPS, {t->id}); }
static void vfill(Tex* t, Level* l, D3DVOLUME_DESC* d) { *d = {t->fmt, D3DRTYPE_VOLUME, level_usage(t), t->pool, l->w, l->h, l->d}; }
static HRESULT v_desc(Tex* t, u32 lv, D3DVOLUME_DESC* d) { Level* l = t->at(0, lv); if (!l || !d) return D3DERR_INVALIDCALL; vfill(t, l, d); return D3D_OK; }
static HRESULT v_level(Tex* t, u32 lv, u32* out) { Level* l = t->at(0, lv); if (!l || !out) return D3DERR_INVALIDCALL; if (!l->surf) { auto* s = new Vol(t->dev); s->owner = t; s->lv = l; s->level = lv; vfill(t, l, &s->desc); l->surf = s; } add_ref(t); *out = handle(l->surf); return D3D_OK; }
static HRESULT box_lock(Level* l, D3DFORMAT f, GBox* o, const D3DBOX* b, DWORD fl) { if (!l || !o) return D3DERR_INVALIDCALL; o->pitch = (s32)l->pitch; o->slice = (s32)l->slice; return lock_level(l, f, b, fl, o->bits); }
static HRESULT v_lock(Tex* t, u32 lv, GBox* o, const D3DBOX* b, DWORD fl) { return box_lock(t->at(0, lv), t->fmt, o, b, fl); }
static HRESULT l_desc(Vol* v, D3DVOLUME_DESC* d) { if (!d) return D3DERR_INVALIDCALL; *d = v->desc; return D3D_OK; }
static HRESULT l_lock(Vol* v, GBox* o, const D3DBOX* b, DWORD fl) { return box_lock(v->lv, v->desc.Format, o, b, fl); }
static HRESULT l_unlock(Vol* v) { unlock_level(v->owner, 0, v->level, v->lv); return D3D_OK; }
// ---- surfaces
static HRESULT s_desc(Surf* s, D3DSURFACE_DESC* d) { if (!d) return D3DERR_INVALIDCALL; *d = s->desc; return D3D_OK; }
static HRESULT s_lock(Surf* s, GRect* o, const RECT* r, DWORD fl) { return rect_lock(s->lv, s->desc.Format, o, r, fl); }
static HRESULT s_unlock(Surf* s) { if (s->owner && s->owner->kind != K_DEV) unlock_level(s->owner, s->face, s->level, s->lv); else unlock_level(s, 0, 0, s->lv); return D3D_OK; }
static HRESULT s_container(Surf* s, const u32* iid, u32* out) { Obj* c = s->owner ? s->owner : s->dev; if (s == s->dev->bb) c = s->dev->sc; return m_qi(c, iid, out); }
// ---- buffers, declarations, shaders, queries
static HRESULT vb_desc(Buf* b, D3DVERTEXBUFFER_DESC* d) { if (!d) return D3DERR_INVALIDCALL; *d = {D3DFMT_VERTEXDATA, D3DRTYPE_VERTEXBUFFER, b->usage, b->pool, b->bytes, b->fvf}; return D3D_OK; }
static HRESULT ib_desc(Buf* b, D3DINDEXBUFFER_DESC* d) { if (!d) return D3DERR_INVALIDCALL; *d = {b->fmt, D3DRTYPE_INDEXBUFFER, b->usage, b->pool, b->bytes}; return D3D_OK; }
static HRESULT d_get(Decl* d, D3DVERTEXELEMENT9* e, u32* n) { if (!n) return D3DERR_INVALIDCALL; if (e) memcpy(e, d->el.data(), d->el.size() * sizeof *e); *n = (u32)d->el.size(); return D3D_OK; }
static HRESULT sh_code(Shader* s, void* p, u32* n) { if (!n) return D3DERR_INVALIDCALL; const u32 b = (u32)s->code.size() * 4; if (!p) { *n = b; return D3D_OK; } if (*n < b) return D3DERR_INVALIDCALL; memcpy(p, s->code.data(), b); *n = b; return D3D_OK; }
static u32 q_type(Query* q) { return q->type; }
static u32 q_size(Query* q) { switch (q->type) { case D3DQUERYTYPE_TIMESTAMP: case D3DQUERYTYPE_TIMESTAMPFREQ: return 8; default: return 4; } }
static HRESULT q_issue(Query*, u32) { return D3D_OK; }
static HRESULT q_data(Query* q, void* p, u32 n, u32) {             // no GPU answers: "done", "visible"
    if (!p || !n) return D3D_OK; memset(p, 0, n); if (q->type == D3DQUERYTYPE_EVENT && n >= 4) *(u32*)p = 1; if (q->type == D3DQUERYTYPE_OCCLUSION && n >= 4) *(u32*)p = 1000;
    if (n >= 8 && q->type == D3DQUERYTYPE_TIMESTAMP) QueryPerformanceCounter((LARGE_INTEGER*)p); if (n >= 8 && q->type == D3DQUERYTYPE_TIMESTAMPFREQ) QueryPerformanceFrequency((LARGE_INTEGER*)p); return D3D_OK;
}
}
namespace x32::gfx {
// Obj* as an argument means "texture of any sort"; the methods below are common to all kinds, so they read the object without a kind check
template <auto F> struct Common; template <class R, class... A, R (*F)(Obj*, A...)> struct Common<F> {
    template <size_t... K> static R run(u32 sp, std::index_sequence<K...>) { return F(object(m32(sp + 4), ~0u), arg<A>(m32(sp + 8 + 4 * (u32)K))...); }
    static constexpr u32 words = 1 + sizeof...(A); static inline volatile LONG calls;
    static void fn(Cpu& c) { const u32 sp = c.esp; c.esp = sp + 4 + 4 * words; _InterlockedIncrement(&calls); Lock l; if constexpr (std::is_void_v<R>) run(sp, std::index_sequence_for<A...>{}); else { const R r = run(sp, std::index_sequence_for<A...>{}); memcpy(&c.eax, &r, 4); } }
};
#define COMMON(kind, method, f) set_slot(kind, #method, Common<f>::words, Common<f>::fn, &Common<f>::calls);
void resource_slots() {
    for (u32 k = K_D3D; k <= K_QUERY; ++k) { COMMON((Kind)k, QueryInterface, m_qi) COMMON((Kind)k, AddRef, m_add) COMMON((Kind)k, Release, m_rel) if (k > K_DEV) COMMON((Kind)k, GetDevice, m_dev) }
    for (Kind k : {K_TEX, K_CUBE, K_VOL3, K_SURF, K_VB, K_IB}) { COMMON(k, SetPriority, m_prio) COMMON(k, GetPriority, m_getprio) COMMON(k, PreLoad, m_preload) COMMON(k, GetType, m_type) }
    for (Kind k : {K_TEX, K_CUBE, K_VOL3}) { SLOT(k, GetLevelCount, t_levels) SLOT(k, SetLOD, t_setlod) SLOT(k, GetLOD, t_getlod) SLOT(k, SetAutoGenFilterType, t_filter) SLOT(k, GetAutoGenFilterType, t_getfilter) SLOT(k, GenerateMipSubLevels, t_mips) }
    SLOT(K_TEX, GetLevelDesc, t_desc) SLOT(K_TEX, GetSurfaceLevel, t_surf) SLOT(K_TEX, LockRect, t_lock) SLOT(K_TEX, UnlockRect, t_unlock) SLOT(K_TEX, AddDirtyRect, t_dirty)
    SLOT(K_CUBE, GetLevelDesc, t_desc) SLOT(K_CUBE, GetCubeMapSurface, c_surf) SLOT(K_CUBE, LockRect, c_lock) SLOT(K_CUBE, UnlockRect, c_unlock) SLOT(K_CUBE, AddDirtyRect, c_dirty)
    SLOT(K_VOL3, GetLevelDesc, v_desc) SLOT(K_VOL3, GetVolumeLevel, v_level) SLOT(K_VOL3, LockBox, v_lock) SLOT(K_VOL3, UnlockBox, t_unlock) SLOT(K_VOL3, AddDirtyBox, t_dirty)
    SLOT(K_VOL, GetDesc, l_desc) SLOT(K_VOL, LockBox, l_lock) SLOT(K_VOL, UnlockBox, l_unlock)
    SLOT(K_SURF, GetDesc, s_desc) SLOT(K_SURF, LockRect, s_lock) SLOT(K_SURF, UnlockRect, s_unlock) SLOT(K_SURF, GetContainer, s_container)
    SLOT(K_VB, Lock, buf_lock) SLOT(K_VB, Unlock, buf_unlock) SLOT(K_VB, GetDesc, vb_desc) SLOT(K_IB, Lock, buf_lock) SLOT(K_IB, Unlock, buf_unlock) SLOT(K_IB, GetDesc, ib_desc)
    SLOT(K_DECL, GetDeclaration, d_get) SLOT(K_VS, GetFunction, sh_code) SLOT(K_PS, GetFunction, sh_code)
    SLOT(K_QUERY, GetType, q_type) SLOT(K_QUERY, GetDataSize, q_size) SLOT(K_QUERY, Issue, q_issue) SLOT(K_QUERY, GetData, q_data)
}
}
