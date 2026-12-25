// d3d9_replay.cpp (linux_p L4, 22.12.2026) - the d3d9 facade on Linux, checked against the Windows game. Input: a recorded r4 stream of the Windows game
// (trace.rec: the records the Windows facade/DLL wrote). Each record is turned back into the Direct3D 9 call that makes it (CreateTexture, LockRect +
// UnlockRect, SetRenderState, DrawIndexedPrimitive, Present ...), and that call goes through the facade's own guest vtables, as the exe calls them. The
// facade's records come out of ring.cpp (renderer=2, in this process) into r4_submit below; their ids (the facade numbers its objects itself) are put
// back to the trace's ids, so the output can be compared with the input:
//   - r4null on out.rec: draw-list hash = r4null on trace.rec (the Windows hash), CLEAN (no problem)   [checked by l4_check.py]
//   - per kind of record: count and FNV of the bytes, input vs output, listed (differences are named; dedup of unchanged sets is allowed)
// Modes:  d3d9_replay IN.rec OUT.rec [frames] [log]       null: records only
//         R4=1 ... (with the linked renderer: d3d9_replay_r4) the records also go into the DX11 renderer through DXVK-native, PNG shots of chosen frames
// L4_THREAD=1: render_thread=1, the records are taken by the renderer's own thread (render_thread.sh: the same bytes in the same order as without).
// Plants (faults put in on purpose, the check must catch them): L4_PLANT=draw:N leaves out the N-th draw (one packet), drop:N the N-th call, byte:N changes
// one byte of the N-th vertex/index buffer upload.
#include "../../../d3d9/facade.h"
#include "../../../d3d9/ring.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dlfcn.h>
namespace x32 { Fn host_target(u32 va); extern FILE* g_log; }
using namespace x32; using namespace r4;

// ---- vtable slots by name, from the facade's own list (d3d9_vtables.inc)
static std::map<std::string, u32> g_slot;
static void slots() {
    std::string t; u32 i = 0;
#define TABLE(I) t = #I; i = 0;
#define M(I, m) g_slot[std::string(#I) + "::" #m] = i++;
#define END
#include "../../../d3d9/d3d9_vtables.inc"
#undef TABLE
#undef M
#undef END
}
static u32 slot(const char* iface, const char* m) { auto f = g_slot.find(std::string(iface) + "::" + m); if (f == g_slot.end()) gstop(nullptr, "no slot %s::%s", iface, m); return f->second; }

// ---- calls into the facade as the exe makes them: stdcall, this first, return address on top
static u32 g_stack, g_scratch, g_scratchAt; static const u32 kScratch = 64u << 20;
static u32 scratch(u32 n) { if (g_scratchAt + n > kScratch) g_scratchAt = 0; const u32 a = g_scratch + g_scratchAt; g_scratchAt += (n + 15) & ~15u; return a; }
static u32 copy_in(const void* p, u32 n) { const u32 a = scratch(n); memcpy(gp(a), p, n); return a; }
static u32 call_va(u32 va, u32 self, std::initializer_list<u32> a, bool hasSelf = true) {
    Fn f = host_target(va); if (!f) gstop(nullptr, "no host function at %08X", va); Cpu& c = *cur(); c.esp = g_stack;
    for (auto it = a.end(); it != a.begin();) { --it; c.esp -= 4; m32(c.esp) = *it; } if (hasSelf) { c.esp -= 4; m32(c.esp) = self; } c.esp -= 4; m32(c.esp) = 0xC0DEC0DE; f(c); return c.eax;
}
static u32 call(u32 obj, const char* iface, const char* m, std::initializer_list<u32> a) { return call_va(m32(m32(obj) + 4 * slot(iface, m)), obj, a); }
static u32 f2u(float f) { u32 u; memcpy(&u, &f, 4); return u; }

// ---- objects of the trace: trace id -> guest handle
struct Res { u32 g = 0; u32 type = 0; u32 kind = 0; u32 fmt = 0; };   // type: RT_* for textures/surfaces; kind: 0 tex/surf, 1 vb, 2 ib, 3 vs, 4 ps, 5 decl
static std::unordered_map<u32, Res> g_res;                         // by trace id
static std::unordered_map<u32, u32> g_back;                        // facade id -> trace id
static std::map<std::tuple<u32, u32, u32>, u32> g_surfOf;          // (trace res, face, level) -> trace surface id (OP_SURFACE of the trace)
static void* g_window; static u32 g_guestWnd;                      // L4_WINDOW (R4 build): the SDL window and its guest HWND
static u32 g_d3d, g_dev; static u32 g_calls, g_dropAt, g_draws, g_dropDraw, g_bufs, g_flipBuf; static u64 g_unmapped, g_in[OP_COUNT], g_outN[OP_COUNT], g_inH[OP_COUNT], g_outH[OP_COUNT];
static u32 payload(const Rec* r) {                                 // bytes a record means; the rest up to 8-byte alignment is padding (the Windows writer leaves old bytes there, ours zeros)
    const u32* p = (const u32*)(r + 1); const u32 all = r->size - 8;
    switch (r->op) {
        case OP_DESTROY: case OP_SET_DS: case OP_SET_VS: case OP_SET_PS: case OP_SET_DECL: case OP_SET_FVF: case OP_SET_INDICES: case OP_GEN_MIPS: return 4;
        case OP_SET_SS: case OP_DRAW: return 12; case OP_CLIPPLANE: return 20; case OP_COLORFILL: return 28;
        case OP_UPLOAD_TEX: return sizeof(UploadTexRec) + p[8] * p[10]; case OP_UPLOAD_BUF: return sizeof(UploadBufRec) + p[2];
        case OP_CREATE_DECL: return 8 + p[1] * 8; case OP_CREATE_SHADER: return sizeof(ShaderRec) + p[2]; case OP_DRAW_UP: return 16 + p[3];
        case OP_DRAW_IDX_UP: return sizeof(DrawIdxUpRec) + AlignUp(p[6]) + p[7]; case OP_CLEAR: return sizeof(ClearRec) + p[0] * 16;
        default: return all;
    }
}
static void fnv(u64& h, const Rec* r) { if (!h) h = 1469598103934665603ull; const u8* b = (const u8*)(r + 1); const u32 n = std::min(payload(r), r->size - 8); h = (h ^ r->op) * 1099511628211ull; for (u32 i = 0; i < n; ++i) h = (h ^ b[i]) * 1099511628211ull; }   // op + meaning bytes
static u32 fid(u32 g) { return g ? gfx::object(g, ~0u)->id : 0; }
static std::mutex g_names;                                         // g_back, g_surfOf: with render_thread=1 the records arrive on the renderer's thread while the game goes on
static void learn(u32 trace, u32 g) { if (const u32 f = fid(g)) { std::lock_guard l(g_names); g_back[f] = trace; } }
static u32 handle_of(u32 id) {
    if (!id) return 0; auto f = g_res.find(id); if (f != g_res.end()) return f->second.g;
    static u32 said; if (said++ < 20) glog("replay: id %u of the trace is not known (made before the trace began?)", id); return 0;
}
static u32 surface_of(u32 id) {                                    // back buffer, auto depth, a level surface or a stand-alone one
    if (id == kIdBackBuffer || id == kIdAutoDepth) {
        u32& g = g_res[id].g; if (!g) { const u32 o = scratch(4); if (id == kIdBackBuffer) call(g_dev, "IDirect3DDevice9", "GetBackBuffer", {0, 0, 0, o}); else call(g_dev, "IDirect3DDevice9", "GetDepthStencilSurface", {o}); g = m32(o); if (g) call(g, "IDirect3DSurface9", "Release", {}); }
        return g;
    }
    return handle_of(id);
}

// ---- the trace stream turned into calls
static void create_device(const ResetRec& r) {
#ifdef L4_WITH_R4
    const u32 wnd = g_guestWnd;
#else
    const u32 wnd = 0;
#endif
    gfx::GPresent pp{r.bbWidth, r.bbHeight, r.bbFormat, r.bbCount, r.msaa, 0, 1 /*discard*/, wnd, r.windowed, r.autoDepth, r.autoDepthFormat, 0, 0, 0};
    const u32 p = copy_in(&pp, sizeof pp), o = scratch(4);
    if (!g_dev) { const u32 hr = call(g_d3d, "IDirect3D9", "CreateDevice", {0, D3DDEVTYPE_HAL, 0, 0x40 /*hardware vp*/, p, o}); if (hr) gstop(nullptr, "CreateDevice: %08X", hr); g_dev = m32(o); g_res[kIdBackBuffer] = {}; g_res[kIdAutoDepth] = {}; return; }
    g_res[kIdBackBuffer].g = g_res[kIdAutoDepth].g = 0; const u32 hr = call(g_dev, "IDirect3DDevice9", "Reset", {p}); if (hr) glog("replay: Reset %08X", hr);
}
struct Pending { std::vector<u8> rows; u32 got = 0; };
static std::map<std::tuple<u32, u32, u32, u32, u32, u32, u32, u32>, Pending> g_up;   // uploads in pieces: the whole locked part is put together, then locked once
static void upload_tex(const UploadTexRec& u, const u8* rows) {
    auto r = g_res.find(u.res); if (r == g_res.end() || !r->second.g) { static u32 n; if (n++ < 20) glog("replay: upload into unknown %u", u.res); return; }
    u32 bpp, block; gfx::format_size((D3DFORMAT)r->second.fmt, bpp, block); const u32 total = (u.bottom - u.top + block - 1) / block;
    Pending& p = g_up[{u.res, u.face, u.level, u.slice, u.left, u.top, u.right, u.bottom}]; if (p.rows.empty()) p.rows.resize((size_t)total * u.rowBytes);
    memcpy(p.rows.data() + (size_t)u.firstRow * u.rowBytes, rows, (size_t)u.rowCount * u.rowBytes); p.got += u.rowCount; if (p.got < total) return;
    const Res& x = r->second; const u32 o = scratch(16); u32 pitch = 0, bits = 0;
    if (x.type == RT_VOLUME) { const u32 bx[6] = {u.left, u.top, u.right, u.bottom, u.slice, u.slice + 1}; const u32 box = copy_in(bx, 24); call(x.g, "IDirect3DVolumeTexture9", "LockBox", {u.level, o, box, 0}); pitch = m32(o); bits = m32(o + 8); }
    else {
        const s32 rc[4] = {(s32)u.left, (s32)u.top, (s32)u.right, (s32)u.bottom}; const u32 rect = copy_in(rc, 16);
        if (x.type == RT_TEX2D) call(x.g, "IDirect3DTexture9", "LockRect", {u.level, o, rect, 0}); else if (x.type == RT_CUBE) call(x.g, "IDirect3DCubeTexture9", "LockRect", {u.face, u.level, o, rect, 0}); else call(x.g, "IDirect3DSurface9", "LockRect", {o, rect, 0});
        pitch = m32(o); bits = m32(o + 4);
    }
    if (bits) for (u32 i = 0; i < total; ++i) memcpy(gp<u8>(bits + i * pitch), p.rows.data() + (size_t)i * u.rowBytes, u.rowBytes);
    if (x.type == RT_VOLUME) call(x.g, "IDirect3DVolumeTexture9", "UnlockBox", {u.level}); else if (x.type == RT_TEX2D) call(x.g, "IDirect3DTexture9", "UnlockRect", {u.level});
    else if (x.type == RT_CUBE) call(x.g, "IDirect3DCubeTexture9", "UnlockRect", {u.face, u.level}); else call(x.g, "IDirect3DSurface9", "UnlockRect", {});
    g_up.erase({u.res, u.face, u.level, u.slice, u.left, u.top, u.right, u.bottom});
}
static const char* tex_iface(u32 type) { return type == RT_CUBE ? "IDirect3DCubeTexture9" : type == RT_VOLUME ? "IDirect3DVolumeTexture9" : type == RT_TEX2D ? "IDirect3DTexture9" : "IDirect3DSurface9"; }
static void play(const Rec* r) {
    const u32* p = (const u32*)(r + 1); const u8* b = (const u8*)(r + 1); const char* D = "IDirect3DDevice9";
    if (r->op >= 0x100) { gfx::Lock l; if (u8* q = ring::begin(r->op, r->size - 8, r->flags)) memcpy(q, b, r->size - 8); return; }   // engine records: written by the game's own code
    if (r->op < OP_COUNT) { ++g_in[r->op]; if (r->op != OP_FRAME_END) fnv(g_inH[r->op], r); } if (r->op == OP_WRAP || r->op == OP_NOTE || r->op == OP_READBACK) return;
    if (r->op == OP_RESET) { create_device(*(const ResetRec*)p); return; }
    if (!g_dev) return;                                            // nothing before the device
    ++g_calls; if (g_calls == g_dropAt) { glog("replay: PLANT: call %u (op %u) left out", g_calls, r->op); return; }
    if (r->op == OP_DRAW || r->op == OP_DRAW_IDX || r->op == OP_DRAW_UP || r->op == OP_DRAW_IDX_UP) if (++g_draws == g_dropDraw) { glog("replay: PLANT: draw %u (call %u) left out", g_draws, g_calls); return; }
    const u32 o = scratch(4);
    switch (r->op) {
        case OP_FRAME_END: call(g_dev, D, "Present", {0, 0, 0, 0}); break;
        case OP_CREATE_TEX: {
            const TexRec& t = *(const TexRec*)p; Res x{0, t.type, 0, t.format}; u32 hr = 0;
            switch (t.type) {
                case RT_TEX2D: hr = call(g_dev, D, "CreateTexture", {t.width, t.height, t.levels, t.usage, t.format, t.pool, o, 0}); break;
                case RT_CUBE: hr = call(g_dev, D, "CreateCubeTexture", {t.width, t.levels, t.usage, t.format, t.pool, o, 0}); break;
                case RT_VOLUME: hr = call(g_dev, D, "CreateVolumeTexture", {t.width, t.height, t.depth, t.levels, t.usage, t.format, t.pool, o, 0}); break;
                case RT_SURF_RT: hr = call(g_dev, D, "CreateRenderTarget", {t.width, t.height, t.format, t.samples, 0, 0, o, 0}); break;
                case RT_SURF_DS: hr = call(g_dev, D, "CreateDepthStencilSurface", {t.width, t.height, t.format, t.samples, 0, 0, o, 0}); break;
                default: hr = call(g_dev, D, "CreateOffscreenPlainSurface", {t.width, t.height, t.format, t.pool, o, 0}); break;
            }
            if (hr) { glog("replay: create %u type %u: %08X", t.id, t.type, hr); break; } x.g = m32(o); g_res[t.id] = x; learn(t.id, x.g); break;
        }
        case OP_SURFACE: {
            const SurfRec& s = *(const SurfRec*)p; auto t = g_res.find(s.res); if (t == g_res.end() || !t->second.g) break; const Res& x = t->second;
            if (x.type == RT_CUBE) call(x.g, "IDirect3DCubeTexture9", "GetCubeMapSurface", {s.face, s.level, o}); else call(x.g, "IDirect3DTexture9", "GetSurfaceLevel", {s.level, o});
            const u32 g = m32(o); if (!g) break; call(g, "IDirect3DSurface9", "Release", {}); g_res[s.surf] = {g, RT_SURF_PLAIN, 0, x.fmt}; { std::lock_guard l(g_names); g_surfOf[{s.res, s.face, s.level}] = s.surf; } break;
        }
        case OP_DESTROY: {
            auto f = g_res.find(p[0]); if (f == g_res.end()) break; const Res x = f->second; g_res.erase(f);
            if (!x.g) break; gfx::Obj* ob = gfx::object(x.g, ~0u); if (ob->owner) break;   // a level surface goes with its texture
            const char* i = x.kind == 1 ? "IDirect3DVertexBuffer9" : x.kind == 2 ? "IDirect3DIndexBuffer9" : x.kind == 3 ? "IDirect3DVertexShader9" : x.kind == 4 ? "IDirect3DPixelShader9" : x.kind == 5 ? "IDirect3DVertexDeclaration9" : tex_iface(x.type);
            call(x.g, i, "Release", {}); break;
        }
        case OP_UPLOAD_TEX: upload_tex(*(const UploadTexRec*)p, b + sizeof(UploadTexRec)); break;
        case OP_CREATE_BUF: {
            const BufRec& x = *(const BufRec*)p; const u32 pool = x.usage & D3DUSAGE_DYNAMIC ? D3DPOOL_DEFAULT : D3DPOOL_MANAGED;
            const u32 hr = x.kind ? call(g_dev, D, "CreateIndexBuffer", {x.bytes, x.usage, x.format, pool, o, 0}) : call(g_dev, D, "CreateVertexBuffer", {x.bytes, x.usage, 0, pool, o, 0});
            if (hr) { glog("replay: buffer %u: %08X", x.id, hr); break; } g_res[x.id] = {m32(o), 0, x.kind ? 2u : 1u, 0}; learn(x.id, m32(o)); break;
        }
        case OP_UPLOAD_BUF: {
            const UploadBufRec& u = *(const UploadBufRec*)p; const u32 g = handle_of(u.id); if (!g || !u.bytes) break; const char* i = g_res[u.id].kind == 2 ? "IDirect3DIndexBuffer9" : "IDirect3DVertexBuffer9";
            call(g, i, "Lock", {u.offset, u.bytes, o, 0}); if (m32(o)) memcpy(gp(m32(o)), b + sizeof u, u.bytes); if (++g_bufs == g_flipBuf && m32(o)) { gp<u8>(m32(o))[u.bytes / 2] ^= 0x40; glog("replay: PLANT: one byte of buffer upload %u changed", g_bufs); } call(g, i, "Unlock", {}); break;
        }
        case OP_CREATE_SHADER: {
            const ShaderRec& s = *(const ShaderRec*)p; const u32 code = copy_in(b + sizeof s, s.bytes); const u32 hr = call(g_dev, D, s.stage ? "CreatePixelShader" : "CreateVertexShader", {code, o});
            if (hr) { glog("replay: shader %u: %08X", s.id, hr); break; } g_res[s.id] = {m32(o), 0, s.stage ? 4u : 3u, 0}; learn(s.id, m32(o)); break;
        }
        case OP_CREATE_DECL: {
            const DeclRec& d = *(const DeclRec*)p; std::vector<u8> e(b + sizeof d, b + sizeof d + d.count * 8); const D3DVERTEXELEMENT9 end = D3DDECL_END(); e.insert(e.end(), (const u8*)&end, (const u8*)&end + 8);
            const u32 hr = call(g_dev, D, "CreateVertexDeclaration", {copy_in(e.data(), (u32)e.size()), o}); if (hr) { glog("replay: declaration %u: %08X", d.id, hr); break; }
            g_res[d.id] = {m32(o), 0, 5, 0}; learn(d.id, m32(o)); break;
        }
        case OP_SET_RS: call(g_dev, D, "SetRenderState", {p[0], p[1]}); break;
        case OP_SET_SS: call(g_dev, D, "SetSamplerState", {p[0], p[1], p[2]}); break;
        case OP_SET_TEX: call(g_dev, D, "SetTexture", {p[0], handle_of(p[1])}); break;
        case OP_SET_RT: call(g_dev, D, "SetRenderTarget", {p[0], surface_of(p[1])}); break;
        case OP_SET_DS: call(g_dev, D, "SetDepthStencilSurface", {surface_of(p[0])}); break;
        case OP_VIEWPORT: call(g_dev, D, "SetViewport", {copy_in(p, 24)}); break;
        case OP_SCISSOR: call(g_dev, D, "SetScissorRect", {copy_in(p, 16)}); break;
        case OP_CLEAR: { const ClearRec& c = *(const ClearRec*)p; call(g_dev, D, "Clear", {c.count, c.count ? copy_in(b + sizeof c, c.count * 16) : 0, c.flags, c.color, f2u(c.z), c.stencil}); break; }
        case OP_SET_VSC: call(g_dev, D, "SetVertexShaderConstantF", {p[0], copy_in(p + 2, p[1] * 16), p[1]}); break;
        case OP_SET_PSC: call(g_dev, D, "SetPixelShaderConstantF", {p[0], copy_in(p + 2, p[1] * 16), p[1]}); break;
        case OP_SET_VS: call(g_dev, D, "SetVertexShader", {handle_of(p[0])}); break;
        case OP_SET_PS: call(g_dev, D, "SetPixelShader", {handle_of(p[0])}); break;
        case OP_SET_DECL: call(g_dev, D, "SetVertexDeclaration", {handle_of(p[0])}); break;
        case OP_SET_FVF: call(g_dev, D, "SetFVF", {p[0]}); break;
        case OP_SET_STREAM: call(g_dev, D, "SetStreamSource", {p[0], handle_of(p[1]), p[2], p[3]}); break;
        case OP_SET_FREQ: call(g_dev, D, "SetStreamSourceFreq", {p[0], p[1]}); break;
        case OP_SET_INDICES: call(g_dev, D, "SetIndices", {handle_of(p[0])}); break;
        case OP_DRAW: call(g_dev, D, "DrawPrimitive", {p[0], p[1], p[2]}); break;
        case OP_DRAW_IDX: call(g_dev, D, "DrawIndexedPrimitive", {p[0], p[1], p[2], p[3], p[4], p[5]}); break;
        case OP_DRAW_UP: call(g_dev, D, "DrawPrimitiveUP", {p[0], p[1], copy_in(b + 16, p[3]), p[2]}); break;
        case OP_DRAW_IDX_UP: {
            const DrawIdxUpRec& d = *(const DrawIdxUpRec*)p; const u8* q = b + sizeof d;
            call(g_dev, D, "DrawIndexedPrimitiveUP", {d.type, d.minIndex, d.numVertices, d.primCount, copy_in(q, d.ibytes), d.indexFormat, copy_in(q + AlignUp(d.ibytes), d.vbytes), d.stride}); break;
        }
        case OP_STRETCH: { const StretchRec& s = *(const StretchRec*)p; call(g_dev, D, "StretchRect", {surface_of(s.src), s.hasSrc ? copy_in(s.srcRect, 16) : 0, surface_of(s.dst), s.hasDst ? copy_in(s.dstRect, 16) : 0, s.filter}); break; }
        case OP_UPDATE_SURF: { const UpdateSurfRec& s = *(const UpdateSurfRec*)p; call(g_dev, D, "UpdateSurface", {surface_of(s.src), s.hasRect ? copy_in(s.rect, 16) : 0, surface_of(s.dst), s.hasPoint ? copy_in(s.point, 8) : 0}); break; }
        case OP_UPDATE_TEX: call(g_dev, D, "UpdateTexture", {handle_of(p[0]), handle_of(p[1])}); break;
        case OP_COLORFILL: call(g_dev, D, "ColorFill", {surface_of(p[0]), p[1] ? copy_in(p + 2, 16) : 0, p[6]}); break;
        case OP_GEN_MIPS: { auto f = g_res.find(p[0]); if (f != g_res.end() && f->second.g) call(f->second.g, tex_iface(f->second.type), "GenerateMipSubLevels", {}); break; }
        case OP_CLIPPLANE: call(g_dev, D, "SetClipPlane", {p[0], copy_in(p + 1, 16)}); break;
        default: { static u32 n; if (n++ < 20) glog("replay: op %u not played", r->op); }
    }
}

// ---- the facade's records: ids back to the trace's, then to the file (and the renderer)
static FILE* g_out; static u64 g_outBytes;
static u32 back(u32 f) { if (f < kFirstId) return f; auto x = g_back.find(f); if (x != g_back.end()) return x->second; ++g_unmapped; return f | 0x80000000u; }
static void remap(Rec* r) {
    u32* p = (u32*)(r + 1);
    switch (r->op) {
        case OP_CREATE_TEX: case OP_DESTROY: case OP_UPLOAD_TEX: case OP_CREATE_BUF: case OP_UPLOAD_BUF: case OP_CREATE_SHADER: case OP_CREATE_DECL: case OP_SET_DS: case OP_SET_VS: case OP_SET_PS:
        case OP_SET_DECL: case OP_SET_INDICES: case OP_GEN_MIPS: case OP_COLORFILL: p[0] = back(p[0]); break;
        case OP_SURFACE: {                                         // a level surface the facade named itself: the trace's name for (texture, face, level)
            const u32 res = back(p[1]); auto s = g_surfOf.find({res, p[2], p[3]}); if (s != g_surfOf.end()) g_back[p[0]] = s->second; p[0] = back(p[0]); p[1] = res; break;
        }
        case OP_SET_TEX: case OP_SET_RT: case OP_SET_STREAM: p[1] = back(p[1]); break;
        case OP_STRETCH: case OP_UPDATE_SURF: case OP_UPDATE_TEX: p[0] = back(p[0]); p[1] = back(p[1]); break;
    }
}
#ifdef L4_WITH_R4
extern "C" { int r4x_init(void*, const wchar_t*, const wchar_t*, const char*, int, unsigned); size_t r4x_submit(const void*, size_t); void r4x_pump(); int r4x_close(); unsigned r4x_lost(); void r4x_sync(unsigned); int r4x_savepng(const char*); volatile unsigned* r4x_hostcaps(); }
static bool g_r4;
unsigned bspShaderCacheMisses();   // shader_cache.inl
// L4_WINDOW=WxH: the renderer presents into an SDL2 window (as the game's window will be, L5): guest HWND 0x10 -> this SDL_Window*
static void* window_of(u32 h) { return h == g_guestWnd ? g_window : nullptr; }
static void make_window(const char* spec) {
    int w = 1280, h = 720; sscanf(spec, "%dx%d", &w, &h); setenv("DXVK_WSI_DRIVER", "SDL2", 0); void* sdl = dlopen("libSDL2-2.0.so.0", RTLD_NOW | RTLD_GLOBAL); if (!sdl) gstop(nullptr, "no libSDL2-2.0.so.0");
    auto init = (int (*)(uint32_t))dlsym(sdl, "SDL_Init"); auto make = (void* (*)(const char*, int, int, int, int, uint32_t))dlsym(sdl, "SDL_CreateWindow"); auto err = (const char* (*)())dlsym(sdl, "SDL_GetError");
    if (init(0x20) != 0) gstop(nullptr, "SDL_Init(video): %s", err()); g_window = make("d3d9_replay (L4)", 0x2FFF0000, 0x2FFF0000, w, h, 0x10000000u | 0x4u);   // centered, VULKAN | SHOWN
    if (!g_window) gstop(nullptr, "SDL_CreateWindow: %s", err()); g_guestWnd = 0x10; ring::window_of = window_of; printf("d3d9_replay: SDL window %dx%d\n", w, h);
}
#endif
extern "C" {
int r4_init(void* w, const wchar_t* an, const wchar_t* log, const char* opt, int sync, unsigned msaa) {
#ifdef L4_WITH_R4
    if (g_r4) return r4x_init(w, an, log, opt, sync, msaa);
#endif
    return 1;
}
size_t r4_submit(const void* d, size_t n) {
    // L4_THREAD=1: this renderer is slow at first, so that records do wait in the queue: a wrong order shows only then (a fast machine missed that plant, 24.12)
    static const bool slow = getenv("L4_THREAD") && atoi(getenv("L4_THREAD")); static int times = 0; if (slow && ++times <= 6) usleep(400000);
    std::lock_guard l(g_names);
    std::vector<u8> v((const u8*)d, (const u8*)d + n); for (size_t at = 0; at + 8 <= n;) { Rec* r = (Rec*)(v.data() + at); if (r->size < 8) break; remap(r); if (r->op < OP_COUNT) { ++g_outN[r->op]; if (r->op != OP_FRAME_END) fnv(g_outH[r->op], r); } at += r->size; }
    if (g_out) fwrite(v.data(), 1, n, g_out); g_outBytes += n;
#ifdef L4_WITH_R4
    if (g_r4) return r4x_submit(v.data(), n);
#endif
    return n;
}
void r4_pump() {
#ifdef L4_WITH_R4
    if (g_r4) r4x_pump();
#endif
}
int r4_close() {
#ifdef L4_WITH_R4
    if (g_r4) return r4x_close();
#endif
    return 1;
}
unsigned r4_lost() { return 0; }
void r4_sync(unsigned s) {
#ifdef L4_WITH_R4
    if (g_r4) r4x_sync(s);
#endif
}
int r4_savepng(const char* f) {
#ifdef L4_WITH_R4
    if (g_r4) return r4x_savepng(f);
#endif
    return 0;
}
volatile unsigned* r4_hostcaps() {
#ifdef L4_WITH_R4
    if (g_r4) return r4x_hostcaps();
#endif
    static volatile unsigned none[64]; return none + 37;              // a renderer without extras; ring.cpp host_word reads from 37 words before it
}
int r4_reset() { return 1; }
void r4_ui(const void*, size_t) {}
}

int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "d3d9_replay IN.rec OUT.rec [frames] [log]\n"); return 2; }
    const u32 frames = argc > 3 ? (u32)strtoul(argv[3], nullptr, 0) : 0xFFFFFFFFu; g_log = fopen(argc > 4 ? argv[4] : "d3d9_replay.log", "w");
    if (const char* pl = getenv("L4_PLANT")) { if (!strncmp(pl, "drop:", 5)) g_dropAt = (u32)atoi(pl + 5); if (!strncmp(pl, "draw:", 5)) g_dropDraw = (u32)atoi(pl + 5); if (!strncmp(pl, "byte:", 5)) g_flipBuf = (u32)atoi(pl + 5); }
#ifdef L4_WITH_R4
    g_r4 = getenv("R4") && atoi(getenv("R4")); if (g_r4 && getenv("L4_WINDOW")) make_window(getenv("L4_WINDOW"));
#endif
    // d3d9.ini of this run: the in-process renderer (2), no frame packet / short path (they need the exe), every set written as the trace has it
    if (!getenv("G64_D3D9_INI")) {
        FILE* f = fopen("d3d9_replay.ini", "w"); fprintf(f, "[d3d9]\nrenderer=2\npacket=0\nshort_path=0\nshort_many=0\nsync=0\ntime_frames=0\nrender_thread=%d\n", getenv("L4_THREAD") ? atoi(getenv("L4_THREAD")) : 0);
        if (const char* s = getenv("L4_SHOTS")) fprintf(f, "shots=%s\nshot_dir=%s\n", s, getenv("L4_SHOT_DIR") ? getenv("L4_SHOT_DIR") : ".");
        if (const char* a = getenv("L4_ANALYSIS")) fprintf(f, "analysis=%s\n", a); if (const char* o = getenv("L4_OPTIONS")) fprintf(f, "options=%s\n", o); if (const char* m = getenv("L4_MSAA")) fprintf(f, "msaa=%s\n", m);
        fclose(f); setenv("G64_D3D9_INI", "d3d9_replay.ini", 1);
    }
    g_stack = gmalloc(1 << 20, true) + (1 << 20) - 64; g_scratch = gmalloc(kScratch, true); slots();
    const u32 create = import_address("d3d9", "Direct3DCreate9"); if (!create) gstop(nullptr, "no Direct3DCreate9 shim");
    g_d3d = call_va(create, 0, {32}, false); if (!g_d3d) gstop(nullptr, "Direct3DCreate9 failed");
    const int fd = open(argv[1], O_RDONLY); struct stat st{}; if (fd < 0 || fstat(fd, &st)) { fprintf(stderr, "cannot open %s\n", argv[1]); return 2; }
    const u8* in = (const u8*)mmap(nullptr, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0); if (in == MAP_FAILED) return 2;
    g_out = fopen(argv[2], "wb"); u32 seen = 0; size_t at = 0, recs = 0;
    while (at + 8 <= (size_t)st.st_size && seen < frames) { const Rec* r = (const Rec*)(in + at); if (r->size < 8 || at + r->size > (size_t)st.st_size) { fprintf(stderr, "bad record at %zu\n", at); break; } play(r); if (r->op == OP_FRAME_END) ++seen; at += r->size; ++recs; }
    ring::close(4000); fclose(g_out);
    printf("d3d9_replay: %zu records, %u frames played, %u calls, %llu bytes out, %llu ids not mapped back\n", recs, seen, g_calls, (unsigned long long)g_outBytes, (unsigned long long)g_unmapped);
    static const char* const N[OP_COUNT] = {"", "wrap", "frame_end", "reset", "create_tex", "destroy", "surface", "upload_tex", "create_buf", "upload_buf", "create_shader", "create_decl", "set_rs", "set_ss", "set_tex", "set_rt", "set_ds",
        "viewport", "scissor", "clear", "set_vsc", "set_psc", "set_vs", "set_ps", "set_decl", "set_fvf", "set_stream", "set_freq", "set_indices", "draw", "draw_idx", "draw_up", "draw_idx_up", "stretch", "update_surf", "update_tex", "colorfill", "gen_mips", "clipplane", "note", "readback"};
    for (u32 k = 1; k < OP_COUNT; ++k) if (g_in[k] || g_outN[k]) printf("  op %-13s in %9llu out %9llu  bytes %s\n", N[k], (unsigned long long)g_in[k], (unsigned long long)g_outN[k], k == OP_FRAME_END ? "(frame numbers are the producer's)" : g_inH[k] == g_outH[k] ? "same" : "DIFFER");
#ifdef L4_WITH_R4
    if (g_r4) {                                                    // the lines r3_check.py reads: SHOT per asked frame, SUMMARY with the shader cache misses
        int asked = 0, written = 0; const std::string list = getenv("L4_SHOTS") ? getenv("L4_SHOTS") : "", dir = getenv("L4_SHOT_DIR") ? getenv("L4_SHOT_DIR") : ".";
        for (size_t a = 0; a < list.size();) { size_t e = list.find(',', a); if (e == std::string::npos) e = list.size(); if (e > a) { ++asked; const std::string f = dir + "/frame_" + list.substr(a, e - a) + ".png"; struct stat q{};
            if (!stat(f.c_str(), &q) && q.st_size) { ++written; printf("SHOT %s frame %s\n", f.c_str(), list.substr(a, e - a).c_str()); } else printf("SHOT %s frame %s NOT WRITTEN\n", f.c_str(), list.substr(a, e - a).c_str()); } a = e + 1; }
        printf("SUMMARY frames=%u shots=%d/%d shader_cache_misses=%u\n", seen, written, asked, bspShaderCacheMisses());
    }
#endif
    glog("d3d9_replay: %zu records, %u frames, %u calls, %llu bytes out, %llu unmapped", recs, seen, g_calls, (unsigned long long)g_outBytes, (unsigned long long)g_unmapped); fclose(g_log); g_log = nullptr;
    return 0;
}
