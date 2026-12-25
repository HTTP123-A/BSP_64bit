// facade.cpp - vtables of all interfaces, IDirect3D9 with fixed answers (caps_table.inc = what the 32-bit game gets from its runtime), settings, report
#include "facade.h"
#include "short.h"
#include "ring.h"
#include "player_root.h"
#include "monitor_read.h"
#include <string>
#pragma comment(lib, "user32.lib")
namespace x32 { const std::string& home(); }   // runtime/home.cpp: the exe's folder or G64_HOME
namespace x32::gfx {
#include "caps_table.inc"
static const std::string& ini() { static const std::string f = [] { char p[MAX_PATH]; if (GetEnvironmentVariableA("G64_D3D9_INI", p, MAX_PATH)) return std::string(p); return home_file("boot/d3d9.ini"); }(); return f; }
int cfg(const char* key, int def) { return (int)GetPrivateProfileIntA("d3d9", key, def, ini().c_str()); }
int cfg_in(const char* section, const char* key, int def) { return (int)GetPrivateProfileIntA(section, key, def, ini().c_str()); }   // [perf] threads
std::string cfg_text(const char* key) { char b[1024]; GetPrivateProfileStringA("d3d9", key, "", b, sizeof b, ini().c_str()); return b; }
// ---- vtables. d3d9_vtables.inc = interfaces and methods in the order of d3d9.h; the number of stack words comes from the method's C++ type
struct Slot { const char* name; u32 words; volatile LONG* calls; void (*fn)(Cpu&); volatile LONG missed; };
struct Table { u32 va = 0; std::vector<Slot> s; }; static Table g_t[K_COUNT];
template <class R, class I, class... P> constexpr u32 words_of(R (__stdcall I::*)(P...)) { return 1 + sizeof...(P); }
static void missing(Cpu& c, u32 kind, u32 k) {
    Slot& s = g_t[kind].s[k]; if (_InterlockedIncrement(&s.missed) == 1) glog("d3d9: %s is not written (called from %08X), answer D3DERR_INVALIDCALL", s.name, m32(c.esp));
    c.eax = (u32)D3DERR_INVALIDCALL; c.esp += 4 + 4 * s.words;
}
template <u32 KIND_, u32 N> static void miss(Cpu& c) { missing(c, KIND_, N); }
template <u32 KIND_, size_t... N> static void fill_missing(std::index_sequence<N...>) {
    static void (*const f[])(Cpu&) = {miss<KIND_, (u32)N>...}; for (size_t i = 0; i < g_t[KIND_].s.size(); ++i) g_t[KIND_].s[i].fn = f[i];
}
template <u32... K> static void fill_all(std::integer_sequence<u32, K...>) { (fill_missing<K>(std::make_index_sequence<119>{}), ...); }
static const char* const NAMES[K_COUNT] = {"IDirect3D9", "IDirect3DDevice9", "IDirect3DSwapChain9", "IDirect3DTexture9", "IDirect3DCubeTexture9", "IDirect3DVolumeTexture9", "IDirect3DSurface9", "IDirect3DVolume9",
                                           "IDirect3DVertexBuffer9", "IDirect3DIndexBuffer9", "IDirect3DVertexDeclaration9", "IDirect3DVertexShader9", "IDirect3DPixelShader9", "IDirect3DQuery9"};
void set_slot(Kind k, const char* method, u32 words, void (*fn)(Cpu&), volatile LONG* calls) {
    for (auto& s : g_t[k].s) if (!strcmp(strrchr(s.name, ':') + 1, method)) {
        if (s.words != words) gstop(nullptr, "d3d9: %s has %u stack words, ours %u", s.name, s.words, words);
        s.fn = fn; s.calls = calls; return;
    }
    gstop(nullptr, "d3d9: kind %u has no method %s", k, method);
}
static void d3d_slots();
static void build() {
    static bool done; if (done) return; done = true; Table* t = nullptr;
#define TABLE(I) t = nullptr; for (u32 k = 0; k < K_COUNT; ++k) if (NAMES[k] && !strcmp(NAMES[k], #I)) t = &g_t[k];
#define M(I, m) if (t) t->s.push_back({#I "::" #m, words_of(&I::m), nullptr, nullptr, 0});
#define END
#include "d3d9_vtables.inc"
#undef TABLE
#undef M
#undef END
    fill_all(std::make_integer_sequence<u32, K_CTAB>{}); d3d_slots(); device_slots(); resource_slots();
    for (u32 k = 0; k < K_CTAB; ++k) {
        if (g_t[k].s.empty()) gstop(nullptr, "d3d9: no table for %s", NAMES[k]); g_t[k].va = gmalloc(4 * (u32)g_t[k].s.size());
        for (size_t i = 0; i < g_t[k].s.size(); ++i) m32(g_t[k].va + 4 * (u32)i) = host_fn(g_t[k].s[i].name, g_t[k].s[i].fn);
    }
}
u32 vtable(Kind k) { build(); return g_t[k].va; }
void report() {
    packet_report(); less_report(); if (g_short) short_report();
    glog("d3d9: frame %u, resources below 4 GB %lld MB, above %lld MB", g_frame, g_low >> 20, g_high >> 20);
    std::vector<volatile LONG*> said;                               // AddRef, GetDesc ... have one counter for all kinds: shown once
    for (auto& t : g_t) for (auto& s : t.s) {
        if (s.missed) glog("d3d9 %9ld %s NOT WRITTEN", s.missed, s.name); if (!s.calls || !*s.calls) continue;
        bool seen = false; for (auto* p : said) seen |= p == s.calls; if (!seen) { said.push_back(s.calls); glog("d3d9 %9ld %s", *s.calls, s.name); }
    }
}
// ---- IDirect3D9
static const u32 RGB32 = D3DFMT_X8R8G8B8;
static const std::vector<D3DDISPLAYMODE>& modes() {                 // what Windows reports for 32 bits per pixel, each size and rate once, small to large
    static const std::vector<D3DDISPLAYMODE> v = [] {
        std::vector<D3DDISPLAYMODE> r; DEVMODEW m{}; m.dmSize = sizeof m;
#if !defined(_WIN32)
        // scaling 25.12: the window system is asked to start now: the game wants the sizes before it makes its window, so the list was always the built-in
        // one (12 sizes on every monitor). Off screen (test flights): every usual size, there is no monitor to fit.
        if (!cfg("offscreen", 0) && x32::screen_index) if (const int at = x32::screen_index(); at >= 0) { d3d9p_wanted() = at; d3d9p_fitMonitor() = true; }
#endif
        for (DWORD i = 0; EnumDisplaySettingsW(nullptr, i, &m); ++i) {
            if (m.dmBitsPerPel != 32 || (m.dmDisplayFlags & DM_INTERLACED)) continue; const D3DDISPLAYMODE d{m.dmPelsWidth, m.dmPelsHeight, m.dmDisplayFrequency, D3DFMT_X8R8G8B8};
            auto before = [](const D3DDISPLAYMODE& a, const D3DDISPLAYMODE& b) { return a.Width != b.Width ? a.Width < b.Width : a.Height != b.Height ? a.Height < b.Height : a.RefreshRate > b.RefreshRate; };
            size_t k = 0; while (k < r.size() && before(r[k], d)) ++k; if (k == r.size() || before(d, r[k])) r.insert(r.begin() + k, d);
        }
#if defined(_WIN32)
        x32::video::g_monitorRead = !r.empty();                    // Windows lists what the monitor can show (and what the driver scales down, if the player asked it to)
#else
        x32::video::g_monitorRead = d3d9p_monitorRead();
#endif
        if (r.empty()) for (auto s : {SIZE{800, 600}, SIZE{1024, 768}, SIZE{1280, 720}, SIZE{1920, 1080}}) r.push_back({(UINT)s.cx, (UINT)s.cy, 60, D3DFMT_X8R8G8B8});
        // harness 24.12 (train1 shimmer: -Res 1280x720 gave a 640x480 device on LG / Lenovo / win4060): Windows session 0 and a hidden desktop list 18 modes
        // without 1280x720, and the game takes 640x480 for an options.txt size that is no mode. d3d9.ini res=WxH (tools/win4060/hidden_run.ps1 -Res) adds that size.
        if (const std::string w = cfg_text("res"); !w.empty()) { UINT rw = 0, rh = 0; if (sscanf(w.c_str(), "%ux%u", &rw, &rh) == 2 && rw >= 320 && rh >= 200 && rw <= 7680 && rh <= 4320) {
            bool have = false; for (const auto& d : r) have |= d.Width == rw && d.Height == rh; if (!have) { size_t k = 0; while (k < r.size() && (r[k].Width < rw || (r[k].Width == rw && r[k].Height < rh))) ++k; r.insert(r.begin() + k, {rw, rh, 60, D3DFMT_X8R8G8B8}); }
            glog("d3d9: res=%ux%u (d3d9.ini): %s", rw, rh, have ? "already a mode" : "added to the modes"); } else glog("d3d9: res=%s (d3d9.ini) is no WxH size, ignored", w.c_str()); }
        glog("d3d9: %u display modes, up to %ux%u", (u32)r.size(), r.back().Width, r.back().Height); return r; }();
    return v;
}
static u32 d_count(Direct3D*) { return 1; }
static HRESULT d_ident(Direct3D*, u32 a, u32, u32 o) {              // 1,100 bytes in 32 bit (the x64 struct has 4 more). The exe looks for "NVIDIA", "ATI" and old card numbers: the name the 32-bit game was told
    if (a || !o) return D3DERR_INVALIDCALL; memset(gp(o), 0, 1100); strcpy_s(gp<char>(o), 512, "nvd3dum.dll"); strcpy_s(gp<char>(o + 512), 512, "NVIDIA GeForce GTX 1650"); strcpy_s(gp<char>(o + 1024), 32, "\\\\.\\DISPLAY1");
    m32(o + 1056) = 0x000E0000; m32(o + 1060) = 0x001E000E; m32(o + 1064) = 0x10DE; m32(o + 1068) = 0x1F82; m32(o + 1096) = 1; return D3D_OK;
}
static u32 d_modes(Direct3D*, u32 a, u32 f) { return !a && f == RGB32 ? (u32)modes().size() : 0; }
static HRESULT d_mode(Direct3D*, u32 a, u32 f, u32 i, D3DDISPLAYMODE* m) { if (a || f != RGB32 || !m || i >= modes().size()) return D3DERR_INVALIDCALL; *m = modes()[i]; return D3D_OK; }
static HRESULT d_now(Direct3D*, u32 a, D3DDISPLAYMODE* m) {
    if (a || !m) return D3DERR_INVALIDCALL; DEVMODEW d{}; d.dmSize = sizeof d;
    if (EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &d)) *m = {d.dmPelsWidth, d.dmPelsHeight, d.dmDisplayFrequency, D3DFMT_X8R8G8B8}; else *m = modes().back(); return D3D_OK;
}
static HRESULT d_type(Direct3D*, u32 a, u32, u32 disp, u32 bb, BOOL windowed) { return !a && disp == RGB32 && (bb == RGB32 || bb == D3DFMT_A8R8G8B8 || (bb == D3DFMT_UNKNOWN && windowed)) ? D3D_OK : D3DERR_NOTAVAILABLE; }
static HRESULT d_format(Direct3D*, u32 a, u32, u32 disp, u32 usage, u32 type, u32 f) {
    if (a || disp != RGB32) return D3DERR_NOTAVAILABLE; const u32 t = type == D3DRTYPE_SURFACE ? 0 : type == D3DRTYPE_TEXTURE ? 1 : type == D3DRTYPE_CUBETEXTURE ? 2 : type == D3DRTYPE_VOLUMETEXTURE ? 3 : 4;
    static const struct { u32 u, bit; } U[] = {{D3DUSAGE_RENDERTARGET, 1}, {D3DUSAGE_DEPTHSTENCIL, 2}, {D3DUSAGE_DYNAMIC, 3}, {D3DUSAGE_AUTOGENMIPMAP, 4}, {D3DUSAGE_QUERY_FILTER, 5}, {D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING, 6},
                                               {D3DUSAGE_QUERY_VERTEXTEXTURE, 7}, {D3DUSAGE_QUERY_SRGBREAD, 8}, {D3DUSAGE_QUERY_SRGBWRITE, 9}, {D3DUSAGE_QUERY_WRAPANDMIP, 10}};
    u32 need = 0, left = usage; for (auto& u : U) if (usage & u.u) { need |= 1u << u.bit; left &= ~u.u; }
    if (!need) need = 1; HRESULT r = D3DERR_NOTAVAILABLE; if (t < 4) for (auto& x : FORMATS) if (x.fmt == f && (x.ok[t] & need) == need) r = D3D_OK;
    static const int say = cfg("log_formats", 0); if (say && (r != D3D_OK || left)) glog("d3d9: format %08X usage %X type %u: %s", f, usage, type, r == D3D_OK ? "yes" : "no"); return r;
}
static HRESULT d_msaa(Direct3D*, u32 a, u32, u32 f, BOOL, u32 ms, u32* q) {
    if (q) *q = 1; if (a || ms > 16 || !(MSAA >> ms & 1)) return D3DERR_NOTAVAILABLE; for (auto& x : FORMATS) if (x.fmt == f && (x.ok[0] & 6)) return D3D_OK; return D3DERR_NOTAVAILABLE;
}
static HRESULT d_depth(Direct3D*, u32, u32, u32, u32, u32) { return D3D_OK; }
static HRESULT d_conv(Direct3D*, u32, u32, u32, u32) { return D3D_OK; }
HRESULT caps(u32* o) { if (!o) return D3DERR_INVALIDCALL; static_assert(sizeof CAPS == sizeof(D3DCAPS9)); memcpy(o, CAPS, sizeof CAPS); return D3D_OK; }
static HRESULT d_caps(Direct3D*, u32 a, u32 type, u32* o) { return a || type != D3DDEVTYPE_HAL ? D3DERR_INVALIDCALL : caps(o); }
static u32 d_monitor(Direct3D*, u32) { return h32(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY)); }
static void d_create(Cpu& c) {                                     // the creating thread gets 24-bit precision, round to nearest, as Direct3D 9 does without D3DCREATE_FPU_PRESERVE
    const u32 sp = c.esp; { Lock l; c.eax = (u32)create_device(arg<Direct3D*>(m32(sp + 4)), m32(sp + 8), m32(sp + 12), m32(sp + 16), m32(sp + 20), gp<GPresent>(m32(sp + 24)), gp<u32>(m32(sp + 28))); }
    if ((s32)c.eax >= 0 && !(m32(sp + 20) & D3DCREATE_FPU_PRESERVE)) c.cw = 0x007F; c.esp = sp + 32;
}
static void d3d_slots() {
    SLOT(K_D3D, GetAdapterCount, d_count) SLOT(K_D3D, GetAdapterIdentifier, d_ident) SLOT(K_D3D, GetAdapterModeCount, d_modes) SLOT(K_D3D, EnumAdapterModes, d_mode) SLOT(K_D3D, GetAdapterDisplayMode, d_now)
    SLOT(K_D3D, CheckDeviceType, d_type) SLOT(K_D3D, CheckDeviceFormat, d_format) SLOT(K_D3D, CheckDeviceMultiSampleType, d_msaa) SLOT(K_D3D, CheckDepthStencilMatch, d_depth) SLOT(K_D3D, CheckDeviceFormatConversion, d_conv)
    SLOT(K_D3D, GetDeviceCaps, d_caps) SLOT(K_D3D, GetAdapterMonitor, d_monitor) set_slot(K_D3D, "CreateDevice", 7, d_create, nullptr);
}
IMP(d3d9, Direct3DCreate9, 1) { Lock l; glog("Direct3DCreate9(%u): our own objects, no d3d9.dll", A(0)); RET32(handle(new Direct3D)); }
}
