// device.cpp - IDirect3DDevice9: keeps what must be answered later (bound objects, targets), everything else goes straight into the record ring
#include "../runtime/quit.h"
#include "direct.h"
#include "short.h"
#include "clean/gen_src/modules/render_core/short_path_ops.h"
#include "ring.h"
#include "../imports/live.h"
#include <algorithm>
namespace x32 { extern bool (*g_ui_layer)(const void* frame, size_t bytes); }   // imports/imp_xlive.cpp: the profile screen draws through the renderer
namespace x32::gfx {
void forget_told();
HRESULT caps(u32* o); using namespace r4;
static u32 g_draws;
static int sampler(u32 s) { return s < 16 ? (int)s : s == D3DDMAPSAMPLER ? 16 : s >= D3DVERTEXTEXTURESAMPLER0 && s <= D3DVERTEXTEXTURESAMPLER3 ? 17 + (int)(s - D3DVERTEXTEXTURESAMPLER0) : -1; }
using ring::bound;
static u32 idof(Obj* o) { return o ? o->id : 0; }
// ---- creation, Reset, Present
static Surf* plain(Dev* d, u32 w, u32 h, u32 f, DWORD usage, D3DPOOL pool, u32 ms, u32 q) {
    auto* s = new Surf(d); s->own.layout((D3DFORMAT)f, w, h, 1); s->desc = {(D3DFORMAT)f, D3DRTYPE_SURFACE, usage, pool, (D3DMULTISAMPLE_TYPE)ms, q, w, h}; return s;
}
static void implicit(Dev* d, Surf*& s, u32 f, DWORD usage, u32 id) {  // back buffer and automatic depth buffer keep their object over a Reset
    if (!s) { s = plain(d, 1, 1, f, usage, D3DPOOL_DEFAULT, 0, 0); s->owner = d; s->id = id; }
    s->own.drop(); s->own.layout((D3DFORMAT)f, d->pp.w, d->pp.h, 1); s->desc = {(D3DFORMAT)f, D3DRTYPE_SURFACE, usage, D3DPOOL_DEFAULT, (D3DMULTISAMPLE_TYPE)d->pp.ms, d->pp.msq, d->pp.w, d->pp.h};
}
static void unbind_all(Dev* d) {
    for (auto& t : d->tex) set_bound(t, (Obj*)nullptr);
    for (auto& b : d->vb) set_bound(b, (Buf*)nullptr);
    for (auto& r : d->rt) set_bound(r, (Surf*)nullptr);
    set_bound(d->ds, (Surf*)nullptr); set_bound(d->ib, (Buf*)nullptr); set_bound(d->decl, (Decl*)nullptr); set_bound(d->vs, (Shader*)nullptr); set_bound(d->ps, (Shader*)nullptr);
}
static void apply(Dev* d, GPresent* p) {
    if (!p->w || !p->h) {
        RECT r{};
#ifdef _WIN32
        GetClientRect(h64<HWND>(p->wnd ? p->wnd : d->focus), &r);
#else
        if (void* h = ring::window_of ? ring::window_of(p->wnd ? p->wnd : d->focus) : nullptr) GetClientRect((HWND)h, &r);   // off screen: 1 x 1 unless the game names a size
#endif
        if (!p->w) p->w = (u32)std::max<LONG>(1, r.right); if (!p->h) p->h = (u32)std::max<LONG>(1, r.bottom); }
    if (!p->fmt) p->fmt = D3DFMT_X8R8G8B8; if (!p->count) p->count = 1;
    d->pp = *p; unbind_all(d); implicit(d, d->bb, p->fmt, D3DUSAGE_RENDERTARGET, kIdBackBuffer); if (p->autods) implicit(d, d->autoDS, p->dsfmt, D3DUSAGE_DEPTHSTENCIL, kIdAutoDepth);
    forget_told(); memset(d->rsKnown, 0, sizeof d->rsKnown); memset(d->ssKnown, 0, sizeof d->ssKnown); set_bound(d->rt[0], d->bb); if (p->autods) set_bound(d->ds, d->autoDS);
    if (!p->windowed) window_cover(p->wnd ? p->wnd : d->focus);   // real Direct3D 9 makes the window cover the screen
    bound = {{}, {}, {}, {1, 1}}; if (ring::hooks.reset) ring::hooks.reset(); if (g_short) short_reset();
    ring::reset_info(p->wnd ? p->wnd : d->focus, p->interval == D3DPRESENT_INTERVAL_IMMEDIATE ? 0 : p->interval == D3DPRESENT_INTERVAL_TWO ? 2 : 1);
    if (auto* r = ring::rec<ResetRec>(OP_RESET)) *r = {p->w, p->h, p->fmt, p->count, p->autods, p->dsfmt, p->ms, p->windowed};
    glog("d3d9: device %ux%u format %u depth %u/%u msaa %u windowed %u interval %08X", p->w, p->h, p->fmt, p->autods, p->dsfmt, p->ms, p->windowed, p->interval);
}
HRESULT create_device(Direct3D* d3d, u32 adapter, u32 type, u32 wnd, u32 flags, GPresent* pp, u32* out) {
    if (!d3d || !pp || !out) return D3DERR_INVALIDCALL; if (adapter || type != D3DDEVTYPE_HAL) return D3DERR_NOTAVAILABLE;
    static bool once; if (!once) { once = true; char e[8]; if (const int m = GetEnvironmentVariableA("G64_RENDERER", e, sizeof e) ? atoi(e) : cfg("renderer", 2)) { ring::start(pp->wnd ? pp->wnd : wnd, m); if (m == 2 && ring::on) { packet_start(); less_start(); x32::g_ui_layer = &ring::ui; } g_short = short_start(); } }
    auto* d = new Dev(d3d); add_ref(d3d); d->focus = wnd; d->flags = flags; d->sc = new Chain(d); d->sc->owner = d; apply(d, pp); *out = handle(d);
    glog("d3d9: device %08X, flags %X, renderer %s", *out, flags, ring::on ? "on" : "off (no picture)"); return D3D_OK;
}
Dev::~Dev() { unbind_all(this); delete bb; delete autoDS; delete sc; release(d3d); glog("d3d9: device %08X released", g); report(); }
static HRESULT reset(Dev* d, GPresent* pp) {
    if (!pp) return D3DERR_INVALIDCALL; const bool gone = ring::gone(); if (gone && !ring::restart(pp->wnd ? pp->wnd : d->focus)) return D3DERR_DEVICELOST; apply(d, pp); if (gone) recreate(); return D3D_OK;
}
// a driver reset: Present says "lost", this one "may be reset", and the game calls Reset (0x00B2AC77, 0x00B2DB7D)
static HRESULT coop(Dev*) { return ring::gone() ? D3DERR_DEVICENOTRESET : D3D_OK; }
static HRESULT present(Dev*, const void*, const void*, u32, const void*) {          // no lock while waiting
    quit_point(); { Lock l; less_frame(g_draws); ring::frame_end(g_draws); g_draws = 0; objects_frame(); if (g_short) short_frame(); if (g_frame == 1 || g_frame == 600 || g_frame % 7200 == 0) report(); }
    if (ring::on) { ring::pace(); return ring::gone() ? D3DERR_DEVICELOST : D3D_OK; } if (ring::gone()) { Sleep(10); return D3DERR_DEVICELOST; }
    static const int hz = cfg("frames_per_second", 60); if (hz <= 0) return D3D_OK;    // nobody paces us: 60 frames a second
    static LARGE_INTEGER f, next; LARGE_INTEGER n; if (!f.QuadPart) QueryPerformanceFrequency(&f); QueryPerformanceCounter(&n);
    if (n.QuadPart < next.QuadPart) Sleep((DWORD)((next.QuadPart - n.QuadPart) * 1000 / f.QuadPart)); next.QuadPart = std::max(n.QuadPart, next.QuadPart) + f.QuadPart / hz; return D3D_OK;
}
static HRESULT sc_present(Chain* s, const void* a, const void* b, u32 w, const void* r, u32) { return present(s->dev, a, b, w, r); }
static HRESULT mode(Dev* d, D3DDISPLAYMODE* m) { if (!m) return D3DERR_INVALIDCALL; *m = {d->pp.w, d->pp.h, d->pp.hz ? d->pp.hz : 60, D3DFMT_X8R8G8B8}; return D3D_OK; }
static HRESULT get_mode(Dev* d, u32, D3DDISPLAYMODE* m) { return mode(d, m); }
static HRESULT sc_mode(Chain* s, D3DDISPLAYMODE* m) { return mode(s->dev, m); }
static HRESULT ok(Dev*) { return D3D_OK; }
static u32 tex_mem(Dev*) { return 0x7FF00000u; }
static HRESULT get_d3d(Dev* d, u32* o) { if (!o) return D3DERR_INVALIDCALL; add_ref(d->d3d); *o = handle(d->d3d); return D3D_OK; }
static HRESULT get_caps(Dev*, u32* o) { return caps(o); }
static HRESULT get_params(Dev* d, u32* o) { if (!o) return D3DERR_INVALIDCALL; o[0] = d->adapter; o[1] = D3DDEVTYPE_HAL; o[2] = d->focus; o[3] = d->flags; return D3D_OK; }
static BOOL show_cursor(Dev* d, BOOL on) { const BOOL old = d->cursor; d->cursor = on != 0; return old; }
static HRESULT cursor_props(Dev*, u32, u32, Surf*) { return D3D_OK; }
static void cursor_pos(Dev*, s32, s32, u32) {}
static HRESULT get_chain(Dev* d, u32 i, u32* o) { if (i || !o) return D3DERR_INVALIDCALL; add_ref(d); *o = handle(d->sc); return D3D_OK; }
static u32 chains(Dev*) { return 1; }
static HRESULT back(Dev* d, u32 sc, u32, u32, u32* o) { if (sc || !o) return D3DERR_INVALIDCALL; add_ref(d); *o = handle(d->bb); return D3D_OK; }
static HRESULT sc_back(Chain* s, u32 i, u32 t, u32* o) { return back(s->dev, 0, i, t, o); }
static HRESULT sc_params(Chain* s, GPresent* p) { if (!p) return D3DERR_INVALIDCALL; *p = s->dev->pp; return D3D_OK; }
static HRESULT raster(Dev*, u32, u32* o) { if (!o) return D3DERR_INVALIDCALL; o[0] = o[1] = 0; return D3D_OK; }
static void set_gamma(Dev* d, u32, u32, const D3DGAMMARAMP* r) { if (r) d->gamma = *r; }
static void get_gamma(Dev* d, u32, D3DGAMMARAMP* r) { if (r) *r = d->gamma; }
static HRESULT tex2d(Dev* d, u32 w, u32 h, u32 n, u32 us, u32 f, u32 p, u32* o, u32) { if (!o || !w || !h) return D3DERR_INVALIDCALL; *o = handle(new_texture(d, K_TEX, w, h, 1, n, us, (D3DFORMAT)f, (D3DPOOL)p)); return D3D_OK; }
static HRESULT tex3d(Dev* d, u32 w, u32 h, u32 z, u32 n, u32 us, u32 f, u32 p, u32* o, u32) { if (!o || !w || !h || !z) return D3DERR_INVALIDCALL; *o = handle(new_texture(d, K_VOL3, w, h, z, n, us, (D3DFORMAT)f, (D3DPOOL)p)); return D3D_OK; }
static HRESULT cube(Dev* d, u32 e, u32 n, u32 us, u32 f, u32 p, u32* o, u32) { if (!o || !e) return D3DERR_INVALIDCALL; *o = handle(new_texture(d, K_CUBE, e, e, 1, n, us, (D3DFORMAT)f, (D3DPOOL)p)); return D3D_OK; }
static HRESULT buffer(Dev* d, Kind k, u32 n, u32 us, u32 f, u32 p, u32* o, u32 fvf) {
    if (!o || !n) return D3DERR_INVALIDCALL; auto* b = new Buf(d, k, n, us, (D3DFORMAT)f, (D3DPOOL)p); b->fvf = fvf; hold_dev(b); b->id = ring::new_id();
    if ((us & D3DUSAGE_DYNAMIC) && ring::hooks.dynamic) ring::hooks.dynamic(b->id); ring::put(OP_CREATE_BUF, {b->id, k == K_IB ? 1u : 0u, n, us, k == K_IB ? f : 0u, 0}); *o = handle(b); return D3D_OK;
}
static HRESULT vbuf(Dev* d, u32 n, u32 us, u32 fvf, u32 p, u32* o, u32) { return buffer(d, K_VB, n, us, D3DFMT_VERTEXDATA, p, o, fvf); }
static HRESULT ibuf(Dev* d, u32 n, u32 us, u32 f, u32 p, u32* o, u32) { return buffer(d, K_IB, n, us, f, p, o, 0); }
static HRESULT surface(Dev* d, ResType t, u32 w, u32 h, u32 f, DWORD us, D3DPOOL p, u32 ms, u32 q, u32* o) {
    if (!o || !w || !h) return D3DERR_INVALIDCALL; Surf* s = plain(d, w, h, f, us, p, ms, q); hold_dev(s); s->id = ring::new_id(); ring::put(OP_CREATE_TEX, {s->id, (u32)t, w, h, 1, 1, us, f, (u32)p, ms}); *o = handle(s); return D3D_OK;
}
static HRESULT rt_new(Dev* d, u32 w, u32 h, u32 f, u32 ms, u32 q, BOOL, u32* o, u32) { return surface(d, RT_SURF_RT, w, h, f, D3DUSAGE_RENDERTARGET, D3DPOOL_DEFAULT, ms, q, o); }
static HRESULT ds_new(Dev* d, u32 w, u32 h, u32 f, u32 ms, u32 q, BOOL, u32* o, u32) { return surface(d, RT_SURF_DS, w, h, f, D3DUSAGE_DEPTHSTENCIL, D3DPOOL_DEFAULT, ms, q, o); }
static HRESULT off_new(Dev* d, u32 w, u32 h, u32 f, u32 p, u32* o, u32) { return surface(d, RT_SURF_PLAIN, w, h, f, 0, (D3DPOOL)p, 0, 0, o); }
static HRESULT decl_new(Dev* d, const D3DVERTEXELEMENT9* e, u32* o) {
    if (!e || !o) return D3DERR_INVALIDCALL; auto* x = new Decl(d); hold_dev(x); for (u32 i = 0; i < 65; ++i) { x->el.push_back(e[i]); if (e[i].Stream == 0xFF) break; }
    x->id = ring::new_id(); const u32 n = (u32)x->el.size() - 1; if (auto* r = ring::rec<DeclRec>(OP_CREATE_DECL, n * 8)) { *r = {x->id, n}; memcpy(r + 1, e, n * 8); } *o = handle(x); return D3D_OK;
}
static u32 code_words(const u32* f) {                              // instruction lengths of shader model 2 and 3, comments skipped
    const u32* p = f + 1; for (u32 i = 0; i < 262144; ++i) { const u32 t = *p; if (t == 0xFFFF) return (u32)(p - f) + 1; p += (t & 0xFFFF) == 0xFFFE ? 1 + (t >> 16 & 0x7FFF) : 1 + (t >> 24 & 15); } return 0;
}
static HRESULT shader_new(Dev* d, Kind k, const u32* f, u32* o) {
    if (!f || !o) return D3DERR_INVALIDCALL; const u32 n = code_words(f); if (!n) return D3DERR_INVALIDCALL; auto* s = new Shader(d, k); hold_dev(s); s->code.assign(f, f + n); s->id = ring::new_id();
    if (auto* r = ring::rec<ShaderRec>(OP_CREATE_SHADER, n * 4)) { *r = {s->id, k == K_PS ? 1u : 0u, n * 4, 0}; memcpy(r + 1, f, n * 4); } *o = handle(s); return D3D_OK;
}
static HRESULT vs_new(Dev* d, const u32* f, u32* o) { return shader_new(d, K_VS, f, o); }
static HRESULT ps_new(Dev* d, const u32* f, u32* o) { return shader_new(d, K_PS, f, o); }
static HRESULT query_new(Dev* d, u32 t, u32* o) {
    if (t != D3DQUERYTYPE_EVENT && t != D3DQUERYTYPE_OCCLUSION && (t < D3DQUERYTYPE_TIMESTAMP || t > D3DQUERYTYPE_TIMESTAMPFREQ)) return D3DERR_NOTAVAILABLE; if (!o) return D3D_OK;
    auto* q = new Query(d, (D3DQUERYTYPE)t); hold_dev(q); *o = handle(q); return D3D_OK;
}
// ---- copies. Our own bytes follow where both sides have them
static void rect4(s32* o, const RECT* r) { o[0] = r->left; o[1] = r->top; o[2] = r->right; o[3] = r->bottom; }
static bool has(Level* l) { return l->mem || l->hi; }
void copy(Surf* a, const RECT* r, Surf* b, s32 x, s32 y) {
    if (!has(a->lv) || a->desc.Format != b->desc.Format) return; u32 n, k; format_size(a->desc.Format, n, k); RECT q = r ? *r : RECT{0, 0, (LONG)a->desc.Width, (LONG)a->desc.Height};
    q.right = std::min(q.right, q.left + (LONG)b->desc.Width - x); q.bottom = std::min(q.bottom, q.top + (LONG)b->desc.Height - y); if (q.right <= q.left || q.bottom <= q.top) return;
    const u8* s = a->lv->hot(); u8* t = b->lv->hot(); const u32 rows = (u32)(q.bottom - q.top + k - 1) / k, bytes = (u32)(q.right - q.left + k - 1) / k * n;
    for (u32 i = 0; i < rows; ++i) memcpy(t + (size_t)(y / k + i) * b->lv->pitch + (size_t)(x / k) * n, s + (size_t)(q.top / k + i) * a->lv->pitch + (size_t)(q.left / k) * n, bytes);
}
static HRESULT update_surface(Dev*, Surf* a, const RECT* r, Surf* b, const POINT* p) {
    if (!a || !b) return D3DERR_INVALIDCALL; const u32 sa = surf_id(a), sb = surf_id(b);
    if (auto* u = ring::rec<UpdateSurfRec>(OP_UPDATE_SURF)) { *u = {sa, sb, r ? 1u : 0u, p ? 1u : 0u, {}, {}}; if (r) rect4(u->rect, r); if (p) { u->point[0] = p->x; u->point[1] = p->y; } }
    copy(a, r, b, p ? p->x : r ? r->left : 0, p ? p->y : r ? r->top : 0); return D3D_OK;
}
static HRESULT update_texture(Dev*, Obj* oa, Obj* ob) {            // levels are matched by size
    auto *a = (Tex*)oa, *b = (Tex*)ob; if (!a || !b || a->kind != b->kind) return D3DERR_INVALIDCALL; ring::put(OP_UPDATE_TEX, {a->id, b->id}); if (a->kind == K_VOL3) return D3D_OK;
    for (u32 f = 0; f < a->faces; ++f) for (u32 i = 0; i < b->levels; ++i) for (u32 j = 0; j < a->levels; ++j) {
        Level *x = a->at(f, j), *y = b->at(f, i); if (x->w != y->w || x->h != y->h) continue; if (has(x) && x->bytes == y->bytes) memcpy(y->hot(), x->hot(), x->bytes); break;
    }
    return D3D_OK;
}
static HRESULT stretch(Dev*, Surf* a, const RECT* ra, Surf* b, const RECT* rb, u32 filter) {
    if (!a || !b) return D3DERR_INVALIDCALL; const u32 sa = surf_id(a), sb = surf_id(b);
    if (!ring::drop) if (auto* s = ring::rec<StretchRec>(OP_STRETCH)) { *s = {sa, sb, filter, ra ? 1u : 0u, rb ? 1u : 0u, 0, {}, {}}; if (ra) rect4(s->srcRect, ra); if (rb) rect4(s->dstRect, rb); }
    const RECT x = ra ? *ra : RECT{0, 0, (LONG)a->desc.Width, (LONG)a->desc.Height}, y = rb ? *rb : RECT{0, 0, (LONG)b->desc.Width, (LONG)b->desc.Height};
    if (x.right - x.left == y.right - y.left && x.bottom - x.top == y.bottom - y.top) copy(a, ra, b, y.left, y.top); return D3D_OK;
}
static HRESULT color_fill(Dev*, Surf* s, const RECT* r, u32 c) {
    if (!s) return D3DERR_INVALIDCALL; const u32 id = surf_id(s); s32 q[4]{}; if (r) rect4(q, r); if (!ring::drop) ring::put(OP_COLORFILL, {id, r ? 1u : 0u, (u32)q[0], (u32)q[1], (u32)q[2], (u32)q[3], c}); return D3D_OK;
}
static HRESULT rt_data(Dev*, Surf* a, Surf* b) {
    static int n; if (n++ < 10) glog("d3d9: GetRenderTargetData %ux%u: the picture is in the renderer, the target keeps its old bytes", a ? a->desc.Width : 0, a ? a->desc.Height : 0); return a && b ? D3D_OK : D3DERR_INVALIDCALL;
}
static HRESULT front_data(Dev*, u32, Surf*) { return D3D_OK; }
// ---- state
static HRESULT set_rt(Dev* d, u32 i, Surf* s) { if (i >= 4 || (!i && !s)) return D3DERR_INVALIDCALL; set_bound(d->rt[i], s); const u32 id = surf_id(s); if (!i) bound.rt0 = id; ring::put(OP_SET_RT, {i, id}); return D3D_OK; }
static HRESULT get_rt(Dev* d, u32 i, u32* o) { if (!o || i >= 4) return D3DERR_INVALIDCALL; *o = 0; if (!d->rt[i]) return D3DERR_NOTFOUND; add_ref(d->rt[i]); *o = handle(d->rt[i]); return D3D_OK; }
static HRESULT set_ds(Dev* d, Surf* s) { set_bound(d->ds, s); const u32 id = surf_id(s); bound.ds = id; ring::put(OP_SET_DS, {id}); return D3D_OK; }
static HRESULT get_ds(Dev* d, u32* o) { if (!o) return D3DERR_INVALIDCALL; *o = 0; if (!d->ds) return D3DERR_NOTFOUND; add_ref(d->ds); *o = handle(d->ds); return D3D_OK; }
static HRESULT clear(Dev*, u32 n, const s32* r, u32 fl, u32 c, float z, u32 st) {
    const u32 k = r ? n : 0; if (!ring::drop) if (auto* p = ring::rec<ClearRec>(OP_CLEAR, k * 16)) { *p = {k, fl, c, z, st, 0}; if (k) memcpy(p + 1, r, k * 16); } return D3D_OK;
}
static HRESULT set_transform(Dev*, u32, const void* m) { return m ? D3D_OK : D3DERR_INVALIDCALL; }   // fixed function: the renderer has none (debug lines only)
static HRESULT viewport(Dev*, const u32* v) { if (!v) return D3DERR_INVALIDCALL; memcpy(bound.vp, v, 16); ring::put(OP_VIEWPORT, {v[0], v[1], v[2], v[3], v[4], v[5]}); return D3D_OK; }
static HRESULT scissor(Dev*, const u32* r) { if (!r) return D3DERR_INVALIDCALL; ring::put(OP_SCISSOR, {r[0], r[1], r[2], r[3]}); return D3D_OK; }
HRESULT clip(Dev*, u32 i, const u32* p) { if (g_capture) capture(sp::OK_CLIP, i, 0, 0, 0, 0, 0, p, 4); if (i >= 6 || !p) return D3DERR_INVALIDCALL; ring::put(OP_CLIPPLANE, {i, p[0], p[1], p[2], p[3]}); return D3D_OK; }
HRESULT set_rs(Dev* d, u32 s, u32 v) {
    if (g_capture) capture(sp::OK_RS, s, v, 0, 0, 0, 0, nullptr, 0); if (s >= 256) return D3D_OK; const u32 b = 1u << (s & 31); if ((d->rsKnown[s >> 5] & b) && d->rs[s] == v) return D3D_OK; d->rsKnown[s >> 5] |= b; d->rs[s] = v; ring::put(OP_SET_RS, {s, v}); return D3D_OK;
}
HRESULT set_ss(Dev* d, u32 s, u32 t, u32 v) {
    if (g_capture) capture(sp::OK_SS, s, t, v, 0, 0, 0, nullptr, 0); const int i = sampler(s); if (i < 0 || t >= 14) return D3DERR_INVALIDCALL; if ((d->ssKnown[i] >> t & 1) && d->ss[i][t] == v) return D3D_OK; d->ssKnown[i] |= (u16)(1u << t); d->ss[i][t] = v; ring::put(OP_SET_SS, {s, t, v}); return D3D_OK;
}
static HRESULT set_tss(Dev*, u32, u32, u32) { return D3D_OK; }       // fixed function
// what the renderer has been told since the last Reset: a set that changes nothing writes no record (14/12: about a third of the records of a battle)
static struct Told { u32 tex; u16 stream, freq; bool decl, vs, ps, ib; u32 off[16], stride[16], every[16]; } told;
void forget_told() { told = {}; }
static bool told_on() { static const bool v = cfg("same_sets", 0) == 0; return v; }   // [d3d9] same_sets=1: write them all, as before
HRESULT set_tex(Dev* d, u32 s, Obj* t) { if (g_capture) capture(sp::OK_TEX, s, 0, 0, 0, 0, 0, (const void*)(uintptr_t)handle(t), 0); const int i = sampler(s); if (i < 0) return D3DERR_INVALIDCALL; if (d->tex[i] == t && told.tex >> i & 1) return D3D_OK; told.tex |= u32(told_on()) << i; set_bound(d->tex[i], t); if (i < 8) bound.tex[i] = idof(t); ring::put(OP_SET_TEX, {s, idof(t)}); return D3D_OK; }
static HRESULT get_tex(Dev* d, u32 s, u32* o) { const int i = sampler(s); if (i < 0 || !o) return D3DERR_INVALIDCALL; if (d->tex[i]) add_ref(d->tex[i]); *o = handle(d->tex[i]); return D3D_OK; }
HRESULT set_decl(Dev* d, Decl* x) { if (g_capture) capture(sp::OK_DECL, 0, 0, 0, 0, 0, 0, (const void*)(uintptr_t)handle(x), 0); if (d->decl == x && told.decl) return D3D_OK; told.decl = told_on(); set_bound(d->decl, x); bound.decl = idof(x); ring::put(OP_SET_DECL, {idof(x)}); return D3D_OK; }
static HRESULT set_fvf(Dev* d, u32 f) { told.decl = false; if (f) set_bound(d->decl, (Decl*)nullptr); bound.decl = ~0u; ring::put(OP_SET_FVF, {f}); return D3D_OK; }
HRESULT set_vs(Dev* d, Shader* s) { if (g_capture) capture(sp::OK_VS, 0, 0, 0, 0, 0, 0, (const void*)(uintptr_t)handle(s), 0); if (d->vs == s && told.vs) return D3D_OK; told.vs = told_on(); set_bound(d->vs, s); bound.vs = idof(s); ring::put(OP_SET_VS, {idof(s)}); return D3D_OK; }
HRESULT set_ps(Dev* d, Shader* s) { if (g_capture) capture(sp::OK_PS, 0, 0, 0, 0, 0, 0, (const void*)(uintptr_t)handle(s), 0); if (d->ps == s && told.ps) return D3D_OK; told.ps = told_on(); set_bound(d->ps, s); bound.ps = idof(s); ring::put(OP_SET_PS, {idof(s)}); return D3D_OK; }
static HRESULT consts(u16 op, u32 s, const void* c, u32 n) {
    if (!c || s > 256 || n > 256 - s) return D3DERR_INVALIDCALL; if (!n) return D3D_OK; if (u8* p = ring::begin(op, 8 + n * 16)) { const u32 h[2] = {s, n}; memcpy(p, h, 8); memcpy(p + 8, c, n * 16); } return D3D_OK;
}
HRESULT vsc(Dev*, u32 s, const void* c, u32 n) { if (g_capture) capture(sp::OK_VSC, s, n, 0, 0, 0, 0, c, n * 4); return consts(OP_SET_VSC, s, c, n); }
HRESULT psc(Dev*, u32 s, const void* c, u32 n) { if (g_capture) capture(sp::OK_PSC, s, n, 0, 0, 0, 0, c, n * 4); return consts(OP_SET_PSC, s, c, n); }
HRESULT stream(Dev* d, u32 i, Buf* b, u32 off, u32 stride) { if (g_capture) capture(sp::OK_STREAM, i, off, stride, 0, 0, 0, (const void*)(uintptr_t)handle(b), 0); if (i >= 16) return D3DERR_INVALIDCALL; if (d->vb[i] == b && told.stream >> i & 1 && told.off[i] == off && told.stride[i] == stride) return D3D_OK; told.stream |= (u16)(told_on() << i); told.off[i] = off; told.stride[i] = stride; set_bound(d->vb[i], b); if (i < 2) { bound.vb[i] = idof(b); bound.vbOff[i] = off; bound.vbStride[i] = stride; } ring::put(OP_SET_STREAM, {i, idof(b), off, stride}); return D3D_OK; }
HRESULT freq(Dev*, u32 i, u32 v) { if (g_capture) capture(sp::OK_FREQ, i, v, 0, 0, 0, 0, nullptr, 0); if (i >= 16) return D3DERR_INVALIDCALL; if (told.freq >> i & 1 && told.every[i] == v) return D3D_OK; told.freq |= (u16)(told_on() << i); told.every[i] = v; if (i < 2) bound.freq[i] = v; ring::put(OP_SET_FREQ, {i, v}); return D3D_OK; }
HRESULT indices(Dev* d, Buf* b) { if (g_capture) capture(sp::OK_INDICES, 0, 0, 0, 0, 0, 0, (const void*)(uintptr_t)handle(b), 0); if (d->ib == b && told.ib) return D3D_OK; told.ib = told_on(); set_bound(d->ib, b); bound.ib = idof(b); ring::put(OP_SET_INDICES, {idof(b)}); return D3D_OK; }
// ---- draws
static u32 verts(u32 t, u32 n) { switch (t) { case D3DPT_POINTLIST: return n; case D3DPT_LINELIST: return n * 2; case D3DPT_LINESTRIP: return n + 1; case D3DPT_TRIANGLELIST: return n * 3; default: return n + 2; } }
HRESULT draw(Dev*, u32 t, u32 start, u32 n) { if (g_capture) capture(sp::OK_DRAW, t, 0, start, 0, 0, n, nullptr, 0); if (!ring::drop) { ring::put(OP_DRAW, {t, start, n}); ++g_draws; } return D3D_OK; }
HRESULT draw_idx(Dev*, u32 t, s32 base, u32 mi, u32 nv, u32 si, u32 n) { if (g_capture) capture(sp::OK_DRAW_IDX, t, (u32)base, mi, nv, si, n, nullptr, 0); if (!ring::drop) { ring::put(OP_DRAW_IDX, {t, (u32)base, mi, nv, si, n}); ++g_draws; } return D3D_OK; }
static HRESULT draw_up(Dev* d, u32 t, u32 n, const void* v, u32 stride) {
    const u32 b = verts(t, n) * stride; if (!ring::drop && v) if (u8* p = ring::begin(OP_DRAW_UP, 16 + b)) { const u32 h[4] = {t, n, stride, b}; memcpy(p, h, 16); memcpy(p + 16, v, b); ++g_draws; }
    told.stream &= ~1; bound.vb[0] = bound.vbOff[0] = bound.vbStride[0] = 0; set_bound(d->vb[0], (Buf*)nullptr); return D3D_OK;              // Direct3D 9: stream 0 is unset afterwards
}
static HRESULT draw_idx_up(Dev* d, u32 t, u32 mi, u32 nv, u32 n, const void* idx, u32 f, const void* v, u32 stride) {
    const u32 ib = verts(t, n) * (f == D3DFMT_INDEX32 ? 4 : 2), vb = (mi + nv) * stride;
    if (!ring::drop && idx && v) if (auto* p = ring::rec<DrawIdxUpRec>(OP_DRAW_IDX_UP, AlignUp(ib) + vb)) { *p = {t, mi, nv, n, f, stride, ib, vb}; u8* q = (u8*)(p + 1); memcpy(q, idx, ib); memcpy(q + AlignUp(ib), v, vb); ++g_draws; }
    told.stream &= ~1; told.ib = false; bound.vb[0] = bound.vbOff[0] = bound.vbStride[0] = bound.ib = 0; set_bound(d->vb[0], (Buf*)nullptr); set_bound(d->ib, (Buf*)nullptr); return D3D_OK;
}
#define DEV(method, ...) SLOT(K_DEV, method, __VA_ARGS__)
void device_slots() {
    DEV(TestCooperativeLevel, coop) DEV(GetAvailableTextureMem, tex_mem) DEV(EvictManagedResources, ok) DEV(GetDirect3D, get_d3d) DEV(GetDeviceCaps, get_caps) DEV(GetDisplayMode, get_mode) DEV(GetCreationParameters, get_params)
    DEV(SetCursorProperties, cursor_props) DEV(SetCursorPosition, cursor_pos) DEV(ShowCursor, show_cursor) DEV(GetSwapChain, get_chain) DEV(GetNumberOfSwapChains, chains) DEV(Reset, reset) DEV(Present, present, false)
    DEV(GetBackBuffer, back) DEV(GetRasterStatus, raster) DEV(SetGammaRamp, set_gamma) DEV(GetGammaRamp, get_gamma) DEV(CreateTexture, tex2d) DEV(CreateVolumeTexture, tex3d) DEV(CreateCubeTexture, cube)
    DEV(CreateVertexBuffer, vbuf) DEV(CreateIndexBuffer, ibuf) DEV(CreateRenderTarget, rt_new) DEV(CreateDepthStencilSurface, ds_new) DEV(CreateOffscreenPlainSurface, off_new) DEV(UpdateSurface, update_surface)
    DEV(UpdateTexture, update_texture) DEV(GetRenderTargetData, rt_data) DEV(GetFrontBufferData, front_data) DEV(StretchRect, stretch) DEV(ColorFill, color_fill) DEV(SetRenderTarget, set_rt) DEV(GetRenderTarget, get_rt)
    DEV(SetDepthStencilSurface, set_ds) DEV(GetDepthStencilSurface, get_ds) DEV(BeginScene, ok) DEV(EndScene, ok) DEV(Clear, clear) DEV(SetTransform, set_transform) DEV(SetViewport, viewport) DEV(SetScissorRect, scissor)
    DEV(SetClipPlane, clip) DEV(SetRenderState, set_rs) DEV(SetSamplerState, set_ss) DEV(SetTextureStageState, set_tss) DEV(SetTexture, set_tex) DEV(GetTexture, get_tex) DEV(CreateVertexDeclaration, decl_new)
    DEV(SetVertexDeclaration, set_decl) DEV(SetFVF, set_fvf) DEV(CreateVertexShader, vs_new) DEV(SetVertexShader, set_vs) DEV(CreatePixelShader, ps_new) DEV(SetPixelShader, set_ps) DEV(SetVertexShaderConstantF, vsc)
    DEV(SetPixelShaderConstantF, psc) DEV(SetStreamSource, stream) DEV(SetStreamSourceFreq, freq) DEV(SetIndices, indices) DEV(DrawPrimitive, draw) DEV(DrawIndexedPrimitive, draw_idx) DEV(DrawPrimitiveUP, draw_up)
    DEV(DrawIndexedPrimitiveUP, draw_idx_up) DEV(CreateQuery, query_new)
    SLOT(K_SC, Present, sc_present, false) SLOT(K_SC, GetBackBuffer, sc_back) SLOT(K_SC, GetDisplayMode, sc_mode) SLOT(K_SC, GetPresentParameters, sc_params)
}
}
// B10.7: recompiled for the English log lines of the included gen_src text (the object cache did not see that include change)
