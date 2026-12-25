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

// linux_native R2, lxcache 23.12: every shader the renderer can ask for, asked for without a device (shader_sweep.inl): with BSP_SHADER_CACHE=dump the
// Linux shader cache is made (Windows: r4test.exe --shader-dump <analysis> <log>), with read (always on Linux) it is checked. 0 = all answered.
#include "host_dx11/shader_sweep.inl"
#include "host_dx11/shader_prewarm_check.inl"   // ng2_hitch: BSP_SHADER_PREWARM_CHECK=1, the shaders made ahead of play are the ones the draws ask for
namespace bsp_r4 { int ShaderDump(const wchar_t* analysis, const wchar_t* log) {
    if (analysis && *analysis) g_analysis = analysis;
    if (!g_logf && log) logOpen(_wfsopen(log, L"ab", _SH_DENYNO));
    if (dev) return prewarmcheck::inPlay();
    return getenv("BSP_SHADER_PREWARM_CHECK") ? prewarmcheck::run() : sweep::run();
} }
