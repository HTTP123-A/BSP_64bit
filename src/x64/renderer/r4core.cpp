// r4core.cpp - the renderer of BSP_Source (unchanged) plus the orderly end and where it writes (whiterect, r4_dump, r5trace, r4_unknown_shaders). Its library start leaves this folder empty, so everything would land in the
// current folder, and the game sets that to the owner's Steam folder.
#include "host_dx11/bsp_r4host.cpp"
namespace bsp_r4 { void SetOutDir(const wchar_t* dir) { g_out = dir; g_outFrom = "caller"; }
volatile unsigned* HostCaps() { return &H->reserved[r7s::kHostCapsIndex]; }   // after Init
// reason the device is gone, 0 = it works
unsigned Lost() { return dev ? (unsigned)dev->GetDeviceRemovedReason() : 0; }
// frames Windows may keep waiting in front of the screen: 3 as it comes, each of them is delay between hand and eye
void Latency(unsigned n) { ComPtr<IDXGIDevice1> d; if (n && dev && SUCCEEDED(dev.As(&d))) d->SetMaximumFrameLatency(n); }
// (as a library the renderer reads this one, not the header). fpscap 22/12: the word of d3d9/video_pace.cpp: low byte = sync interval 0..4, 0x100 = adaptive;
// 0x80000000 (D3DPRESENT_INTERVAL_IMMEDIATE passed through) = no wait
void Sync(unsigned interval) { if (interval & 0x80000000u) interval = 0; g_syncWord = interval & 0x1FFu; g_benchVsync = (interval & 0xFFu) != 0; }
// the way out, on the thread that draws: the GPU finishes, then swap chain, window and bindings go. The device itself stays until the process ends: hundreds of objects of this DLL hold it,
// and letting the last one go inside ExitProcess, when the driver's threads are gone already, can hang.
bool Close() {
    bool idle = false;
    if (ctx) {
        ctx->ClearState(); g_scRTV.Reset(); g_sc.Reset(); ctx->Flush(); D3D11_QUERY_DESC d{D3D11_QUERY_EVENT, 0}; ComPtr<ID3D11Query> q;
        if (SUCCEEDED(dev->CreateQuery(&d, &q))) { ctx->End(q.Get()); BOOL done = FALSE; for (int i = 0; i < 1000 && !idle; ++i) { const HRESULT r = ctx->GetData(q.Get(), &done, sizeof done, 0); if (r == S_OK || FAILED(r)) idle = true; else Sleep(1); } }
        dev->AddRef();
    }
    Log("closed: the graphics card is %s", idle ? "idle" : "still working after 1 s"); Shutdown(); UnregisterClassW(L"bsp_r4host", GetModuleHandleW(nullptr)); return idle;   // (the class belongs to the program: a second copy of this DLL needs its own)
} }

// linux_native R2: the shader cache that the Linux build reads (shader_cache.inl), made on Windows without a device (D3DCompile only).
// Run with BSP_SHADER_CACHE=dump (r4test.exe --shader-dump <analysis> <log>). Every game shader goes through compileCached (a stale .cso
// is compiled again and lands in the cache; a fresh .cso is what Linux reads too), then the host's own fixed shaders with the arguments
// of their call sites (blit, fxaa, upscale, r7post kinds, white-rect guard). Not here: ui_layer (function-local text; a replay has no 2D
// layer), the wake VS patch and the integer VS variants (made from records; a Windows replay with dump makes them). Returns misses + fails.
namespace bsp_r4 { int ShaderDump(const wchar_t* analysis, const wchar_t* log) {
    if (analysis && *analysis) g_analysis = analysis;
    if (!g_logf && log) g_logf = _wfsopen(log, L"ab", _SH_DENYNO);
    sc::init(); if (sc::g_mode != sc::M_DUMP) { Log("shader dump: set BSP_SHADER_CACHE=dump"); return -1; }
    loadShaderDB(); int ok = 0, bad = 0;
    std::error_code ec;   // every translated shader of shaders_sm5 (the trace may use ones the DX9 hash DB does not list)
    for (auto& e : fs::directory_iterator(g_analysis / "shaders_sm5", ec)) {
        const std::string f = e.path().filename().string(); if (f.size() < 9 || f.compare(f.size() - 5, 5, ".hlsl")) continue;
        const bool ps = f.find(".pso.") != std::string::npos; if (!ps && f.find(".vso.") == std::string::npos) continue;
        if (compileCached(f, ps ? "ps_5_0" : "vs_5_0")) ok++; else { bad++; Log("shader dump: %s failed", f.c_str()); }
    }
    auto one = [&](const char* src, const char* name, const D3D_SHADER_MACRO* m, const char* entry, const char* target, UINT flags) {
        ComPtr<ID3DBlob> b, e; if (SUCCEEDED(bspCompile(src, strlen(src), name, m, entry, target, flags, &b, &e))) ok++; else { bad++; Log("shader dump: %s %s failed", name, entry); } };
    const std::string blit = kBlit, fxaa = kFxaa, up = kUpscale;
    one(blit.c_str(), "blit", nullptr, "vs", "vs_5_0", 0); one(blit.c_str(), "blit", nullptr, "ps", "ps_5_0", 0); one(blit.c_str(), "blit", nullptr, "fill", "ps_5_0", 0);
    one(fxaa.c_str(), "fxaa", nullptr, "fxaa", "ps_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3);
    one(up.c_str(), "upscale", nullptr, "up", "ps_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3); one(up.c_str(), "upscale", nullptr, "sharpen", "ps_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3);
    for (int k = 1; k < r7post::K_COUNT; k++) { const D3D_SHADER_MACRO m[] = {{r7post::kKindDef[k], "1"}, {"P_NONE", "1"}, {nullptr, nullptr}};
        one(r7post::kSrc, (std::string("r7post_") + r7post::kKindName[k]).c_str(), m, "main", "ps_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3 | D3DCOMPILE_ENABLE_STRICTNESS); }
    one(wrg::kCs, "white_rect_guard", nullptr, "main", "cs_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3 | D3DCOMPILE_ENABLE_STRICTNESS);
    one(wrg::kCsBits, "white_rect_guard_bits", nullptr, "main", "cs_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3 | D3DCOMPILE_ENABLE_STRICTNESS);
    sc::report(); Log("shader dump: %d shaders, %d failed, folder %s", ok, bad, sc::g_dir.string().c_str());
    return bad;
} }
