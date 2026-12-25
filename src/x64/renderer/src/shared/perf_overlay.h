// perf_overlay.h - on-screen performance panel for the DX11 renderers of the mod (claude3 perf_overlay, 10/12/2026).
// CHƯA THỬ trong game. One header, two halves (stb style): the API below everywhere, the code once with
//   #define PERFOV_IMPL
//   #include "perf_overlay.h"
// Users: hybrid r4host (bsp_r4host_perf.inl, 64-bit, draws into the game window), native64 module PERF (main.cpp), tests.
//
// What it shows (top-right by default, small text on a dark translucent panel):
//   FPS + frame time (average of the last second) and 1% low (mean of the slowest 1% frames of the last 10 s)
//   CPU % of up to two processes (Task Manager scale: 100% = all logical CPUs) + % of one core for a chosen thread
//   GPU %: PDH "GPU Engine" utilisation of the renderer process (busiest engine, background thread); frame GPU time from
//          D3D11 timestamp queries (fallback for the %: gpu ms / frame ms, shown with "~")
//   VRAM: IDXGIAdapter3::QueryVideoMemoryInfo (local usage / budget of the renderer process; + shared when > 64 MB)
//   RAM: private bytes per process (+ 32-bit address space when the integration passes it)
//   phases: per-frame ms the integration feeds (sim/render/present/...), averaged over the refresh interval
// Cost: when hidden only the key poll runs. When shown, per frame: one QPC, 3 query calls, the state save/restore and one
// Draw (text vertices are rebuilt only when the text changes, at most every interval_ms). PDH, DXGI and process counters are
// read on a background thread at most every interval_ms (>= 500 ms, i.e. at most 2 per second).
#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <d3d11.h>
#include <cstdint>
#include <string>
#include <vector>

namespace perfov {

struct Config {
    int overlay = 0;        // [perf] overlay=0/1: shown from the start
    int key = VK_SCROLL;    // [perf] key = virtual-key code of the toggle, 0 = none. Default Scroll Lock (145): F11 is taken
                            //   (hybrid [r4] capture_key, game IC_CHEAT_F11), F7/F8 speed, F9 trace, F10 r4 toggle, F12 cheat/shot
    int corner = 1;         // [perf] corner: 0 top-left, 1 top-right, 2 bottom-left, 3 bottom-right
    int scalePct = 100;     // [perf] scale: text size in % (100 = 14 px at 1080 lines, scaled with the height)
    int intervalMs = 500;   // [perf] interval_ms: refresh of text + PDH/DXGI/process sampling (clamped to >= 500)
    int pdh = 1;            // [perf] pdh: GPU % from the PDH "GPU Engine" counters
    int gpuTs = 1;          // [perf] gpu_ts: GPU frame time from D3D11 timestamp queries
    int bgAlphaPct = 70;    // [perf] bg_alpha: panel opacity in % (text also gets a 1 px dark shadow)
    int keepState = 1;      // 0: nothing is drawn after the panel that relies on the old pipeline state
    int compact = 0;        // [perf] compact=1 (DX11 11/12): one line "FPS 60.0 16.7 ms  CPU 23% (host 8%)  GPU 41%" (Moonlight watch)
};
// Reads [section] of an ini file (GetPrivateProfileInt). Missing keys keep the defaults above. path may be null.
Config LoadConfig(const char* iniPath, const char* section = "perf");
Config LoadConfigW(const wchar_t* iniPath, const wchar_t* section = L"perf");   // same, Unicode path (Documents / OneDrive)

struct ProcStat { double cpuPct = -1, thrPct = -1, privMB = -1; };
struct Snapshot {                       // background sampler output (values < 0 = not available)
    ProcStat proc[2];
    double pcPct = -1;                  // processor, the whole PC
    double gpuPct = -1;                 // renderer process, busiest engine type (PDH)
    double gpu3dPct = -1;               // renderer process, 3D engines (PDH)
    double gpuAllPct = -1;              // every process, 3D engines (PDH)
    double vramMB = -1, vramBudgetMB = -1, sharedMB = -1;
    double sampleMs = 0, pdhMs = 0;     // cost of the last sample on the background thread (not on the frame)
    double pdhOpenMs = 0;               // one-time cost of opening the PDH query (first sample after the panel is shown)
    uint32_t seq = 0;
    bool pdhOk = false;
};
struct FrameStats { double avgMs = 0, fps = 0, low1Ms = 0, low1Fps = 0, maxMs = 0, worst1 = 0; int frames = 0; };

class Overlay {
public:
    Overlay();
    ~Overlay();
    Overlay(const Overlay&) = delete; Overlay& operator=(const Overlay&) = delete;

    // dev: the device the panel is drawn with (its adapter is the one asked for VRAM). Starts the sampler thread.
    bool Init(ID3D11Device* dev, const Config& c);
    void Shutdown();

    // Processes shown on the CPU/RAM lines. Slot 0 defaults to this process, no thread, no name. tid 0 = no thread %.
    void SetProcess(int slot, DWORD pid, DWORD tid, const char* name);
    void SetProcessVA(int slot, double usedMB, double totalMB);   // 32-bit address space (hybrid game), < 0 = hide
    void SetGpuPid(DWORD pid);                                    // process whose GPU engines PDH reads (default: this one)
    void SetPhaseNames(const char* const* names, int n);          // up to 8, shown in this order on the last line
    void AddPhases(const float* ms, int n);                       // once per frame; values < 0 are skipped
    void AddDraws(uint32_t draws);                                // once per frame (averaged)
    void SetTitle(const char* t);                                 // first word of the FPS line ("" = none)

    // Toggle key: edge on GetAsyncKeyState(cfg.key) while the foreground window belongs to focusPid (0 = this process).
    // Returns true when the visibility changed. Call once per frame (cheap: 1-2 user32 calls).
    bool PollKey(DWORD focusPid = 0);
    void SetVisible(bool v);
    bool Visible() const;

    // Once per frame, just before Present, with the target that will be presented (W x H pixels). Records the frame time,
    // closes/opens the GPU timestamp pair and draws the panel. Saves and restores every pipeline state it touches.
    void OnPresent(ID3D11DeviceContext* ctx, ID3D11RenderTargetView* rtv, int W, int H);

    // Diagnostics / tests
    Snapshot Sample() const;                    // latest background sample
    FrameStats Frames() const;                  // stats of the last refresh
    std::vector<std::string> Lines() const;     // text shown now (colour codes removed)
    double LastCpuMs() const;                   // CPU ms of the last OnPresent (whole call)
    double LastGpuMs() const;                   // GPU ms of the last measured frame (timestamps), < 0 = none yet
    void TestFrameMs(float ms);                 // tests: push a frame time without timing (no draw)
    FrameStats TestComputeFrames();             // tests: run the frame statistics now
    void TestRefreshNow();                      // tests: wait for one background sample and rebuild the text now
    struct Impl;
private:
    Impl* m_;
};

}  // namespace perfov

// ======================================================================================================================
#ifdef PERFOV_IMPL
#pragma push_macro("min")   // the including TU may have <windows.h> without NOMINMAX
#pragma push_macro("max")
#undef min
#undef max
#include <d3d11.h>
#include <dxgi1_4.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <psapi.h>
#include <intrin.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <thread>
#include "perf_overlay_sh.h"   // g_perfovVS / g_perfovPS (fxc output of perf_overlay.hlsl)
#ifndef _WIN32
#include "overlay_font.h"   // renderer/linux
#endif
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "pdh.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

namespace perfov {

template <class Get> static Config loadConfigWith(Get get) {
    Config c;
    c.overlay = get("overlay", c.overlay) != 0;
    c.key = std::clamp(get("key", c.key), 0, 255);
    c.corner = std::clamp(get("corner", c.corner), 0, 3);
    c.scalePct = std::clamp(get("scale", c.scalePct), 50, 300);
    c.intervalMs = std::clamp(get("interval_ms", c.intervalMs), 500, 5000);
    c.pdh = get("pdh", c.pdh) != 0;
    c.gpuTs = get("gpu_ts", c.gpuTs) != 0;
    c.bgAlphaPct = std::clamp(get("bg_alpha", c.bgAlphaPct), 0, 100);
    c.compact = get("compact", c.compact) != 0;
    return c;
}
Config LoadConfig(const char* ini, const char* sec) {
    if (!ini || !*ini) return Config();
    return loadConfigWith([&](const char* k, int d) { return (int)GetPrivateProfileIntA(sec, k, d, ini); });
}
Config LoadConfigW(const wchar_t* ini, const wchar_t* sec) {
    if (!ini || !*ini) return Config();
    return loadConfigWith([&](const char* k, int d) { wchar_t w[32]; MultiByteToWideChar(CP_ACP, 0, k, -1, w, 32); return (int)GetPrivateProfileIntW(sec, w, d, ini); });
}

namespace {
inline long long qpcNow() { LARGE_INTEGER q; QueryPerformanceCounter(&q); return q.QuadPart; }
inline double qpcFreq() { static double f = [] { LARGE_INTEGER q; QueryPerformanceFrequency(&q); return (double)q.QuadPart; }(); return f; }
template <class T> void rel(T*& p) { if (p) { p->Release(); p = nullptr; } }

// colour codes inside text lines
enum : char { C_LABEL = 1, C_VALUE = 2, C_GOOD = 3, C_WARN = 4, C_BAD = 5, C_DIM = 6 };
const uint32_t kColor[7] = {0xFFEBEBEB, 0xFFB4B4B4, 0xFFEBEBEB,   // DX11 11/12: never pure white (nightly white detector)
                             0xFF6CE07A, 0xFF4CD6F0, 0xFF5A5AFF, 0xFF8C8C8C};   // ABGR (R8G8B8A8 in memory)

struct ProcWatch {
    DWORD pid = 0, tid = 0; char name[16] = {};
    HANDLE hp = nullptr, ht = nullptr; bool own = false, tried = false;
    unsigned long long lastCyc = 0, lastThr = 0; bool have = false;
    double vaUsed = -1, vaTotal = -1;
    void close() { if (hp && !own) CloseHandle(hp); if (ht) CloseHandle(ht); hp = ht = nullptr; tried = false; have = false; }
};

struct Pdh {
    PDH_HQUERY q = nullptr; PDH_HCOUNTER c = nullptr; bool ok = false;
    std::vector<uint8_t> buf;
    bool open() {
        if (PdhOpenQueryW(nullptr, 0, &q) != ERROR_SUCCESS) return false;
        if (PdhAddEnglishCounterW(q, L"\\GPU Engine(*)\\Utilization Percentage", 0, &c) != ERROR_SUCCESS) { PdhCloseQuery(q); q = nullptr; return false; }
        ok = PdhCollectQueryData(q) == ERROR_SUCCESS;   // first sample: rates need two
        return ok;
    }
    void close() { if (q) PdhCloseQuery(q); q = nullptr; ok = false; }
    // pid process: busiest engine type and the 3D engines; all processes: 3D engines
    bool read(DWORD pid, double& procMax, double& proc3d, double& all3d) {
        if (!ok || PdhCollectQueryData(q) != ERROR_SUCCESS) return false;   // open() took the first sample
        DWORD bytes = 0, n = 0;
        PDH_STATUS s = PdhGetFormattedCounterArrayW(c, PDH_FMT_DOUBLE | PDH_FMT_NOCAP100, &bytes, &n, nullptr);
        if (s != PDH_MORE_DATA) return false;
        buf.resize(bytes + 64);
        auto* it = (PDH_FMT_COUNTERVALUE_ITEM_W*)buf.data();
        if (PdhGetFormattedCounterArrayW(c, PDH_FMT_DOUBLE | PDH_FMT_NOCAP100, &bytes, &n, it) != ERROR_SUCCESS) return false;
        wchar_t pre[32]; swprintf_s(pre, L"pid_%u_", (unsigned)pid); const size_t pl = wcslen(pre);
        struct E { wchar_t type[24]; double v; }; E eng[16]; int ne = 0;
        procMax = 0; proc3d = 0; all3d = 0;
        for (DWORD i = 0; i < n; i++) {
            const wchar_t* nm = it[i].szName; if (it[i].FmtValue.CStatus != PDH_CSTATUS_VALID_DATA && it[i].FmtValue.CStatus != PDH_CSTATUS_NEW_DATA) continue;
            const double v = it[i].FmtValue.doubleValue; const wchar_t* et = wcsstr(nm, L"engtype_");
            const bool is3d = et && !wcscmp(et + 8, L"3D");
            if (is3d) all3d += v;
            if (wcsncmp(nm, pre, pl)) continue;
            if (is3d) proc3d += v;
            if (!et) continue;
            int k = 0; while (k < ne && wcscmp(eng[k].type, et + 8)) k++;
            if (k == ne) { if (ne == 16) continue; wcsncpy_s(eng[ne].type, et + 8, _TRUNCATE); eng[ne].v = 0; ne++; }
            eng[k].v += v;
        }
        for (int k = 0; k < ne; k++) procMax = std::max(procMax, eng[k].v);
        procMax = std::min(procMax, 100.0); proc3d = std::min(proc3d, 100.0); all3d = std::min(all3d, 100.0);
        return true;
    }
};

struct GpuSlot { ID3D11Query* disj = nullptr; ID3D11Query* t0 = nullptr; ID3D11Query* t1 = nullptr; int state = 0; /*0 free 1 open 2 pending*/ };
constexpr int kGpuSlots = 5;
constexpr int kRing = 4096;         // frame times kept (10 s window is cut by time)
constexpr int kMaxVerts = 6 * 1400;   // panel + 2 quads per glyph (shadow + text): 6 lines x ~110 glyphs fit
struct Vtx { float x, y, u, v; uint32_t c; };

struct SavedState {
    ID3D11InputLayout* il = nullptr; D3D11_PRIMITIVE_TOPOLOGY topo = D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED;
    ID3D11Buffer* vb = nullptr; UINT vbStride = 0, vbOff = 0;
    ID3D11VertexShader* vs = nullptr; ID3D11PixelShader* ps = nullptr; ID3D11GeometryShader* gs = nullptr; ID3D11HullShader* hs = nullptr; ID3D11DomainShader* ds = nullptr;
    ID3D11ShaderResourceView* srv = nullptr; ID3D11SamplerState* smp = nullptr;
    ID3D11BlendState* bs = nullptr; FLOAT bf[4] = {}; UINT mask = 0; ID3D11DepthStencilState* dss = nullptr; UINT sref = 0; ID3D11RasterizerState* rs = nullptr;
    D3D11_VIEWPORT vp[D3D11_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE]; UINT nvp = 0;
    D3D11_RECT sc[D3D11_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE]; UINT nsc = 0;
    ID3D11RenderTargetView* rtv[D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT] = {}; ID3D11DepthStencilView* dsv = nullptr;
    void save(ID3D11DeviceContext* c) {
        c->IAGetInputLayout(&il); c->IAGetPrimitiveTopology(&topo); c->IAGetVertexBuffers(0, 1, &vb, &vbStride, &vbOff);
        c->VSGetShader(&vs, nullptr, nullptr); c->PSGetShader(&ps, nullptr, nullptr); c->GSGetShader(&gs, nullptr, nullptr); c->HSGetShader(&hs, nullptr, nullptr); c->DSGetShader(&ds, nullptr, nullptr);
        c->PSGetShaderResources(0, 1, &srv); c->PSGetSamplers(0, 1, &smp);
        c->OMGetBlendState(&bs, bf, &mask); c->OMGetDepthStencilState(&dss, &sref); c->RSGetState(&rs);
        nvp = D3D11_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE; c->RSGetViewports(&nvp, vp);
        nsc = D3D11_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE; c->RSGetScissorRects(&nsc, sc);
        c->OMGetRenderTargets(D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT, rtv, &dsv);
    }
    void restore(ID3D11DeviceContext* c) {
        c->IASetInputLayout(il); c->IASetPrimitiveTopology(topo); c->IASetVertexBuffers(0, 1, &vb, &vbStride, &vbOff);
        c->VSSetShader(vs, nullptr, 0); c->PSSetShader(ps, nullptr, 0); c->GSSetShader(gs, nullptr, 0); c->HSSetShader(hs, nullptr, 0); c->DSSetShader(ds, nullptr, 0);
        c->PSSetShaderResources(0, 1, &srv); c->PSSetSamplers(0, 1, &smp);
        c->OMSetBlendState(bs, bf, mask); c->OMSetDepthStencilState(dss, sref); c->RSSetState(rs);
        c->RSSetViewports(nvp, vp); c->RSSetScissorRects(nsc, sc);
        c->OMSetRenderTargets(D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT, rtv, dsv);
        rel(il); rel(vb); rel(vs); rel(ps); rel(gs); rel(hs); rel(ds); rel(srv); rel(smp); rel(bs); rel(dss); rel(rs);
        for (auto*& r : rtv) rel(r); rel(dsv);
    }
};
}  // namespace

// the panel's two shaders, made before play by the renderer (hh::beforePlay) and not when the player first shows the line
static struct Ready { ID3D11VertexShader* vs = nullptr; ID3D11PixelShader* ps = nullptr; ~Ready() { rel(vs); rel(ps); } } g_ready;
static bool MakeShaders(ID3D11Device* dev) {
    return (g_ready.vs || SUCCEEDED(dev->CreateVertexShader(g_perfovVS, sizeof g_perfovVS, nullptr, &g_ready.vs))) && (g_ready.ps || SUCCEEDED(dev->CreatePixelShader(g_perfovPS, sizeof g_perfovPS, nullptr, &g_ready.ps)));
}

struct Overlay::Impl {
    Config cfg;
    ID3D11Device* dev = nullptr;
    IDXGIAdapter3* ad3 = nullptr;
    // GPU objects
    ID3D11VertexShader* vs = nullptr; ID3D11PixelShader* ps = nullptr; ID3D11InputLayout* il = nullptr; ID3D11Buffer* vb = nullptr;
    ID3D11BlendState* bs = nullptr; ID3D11DepthStencilState* dss = nullptr; ID3D11RasterizerState* rs = nullptr; ID3D11SamplerState* smp = nullptr;
    ID3D11Texture2D* atlas = nullptr; ID3D11ShaderResourceView* atlasSrv = nullptr;
    int fontPx = 0, cw = 0, ch = 0, cellW = 0, cellH = 0, atlasW = 0, atlasH = 0;
    bool gpuReady = false, gpuFailed = false;
    GpuSlot slots[kGpuSlots]; int openSlot = -1;
    // frame data (render thread)
    std::atomic<bool> visible{false};
    float ft[kRing] = {}; long long ftAt[kRing] = {}; int ftN = 0, ftPos = 0;
    long long lastPresent = 0, lastRefresh = 0;
    double gpuSum = 0; int gpuN = 0; double lastGpu = -1, gpuAvg = -1;
    static constexpr int kPh = 8; std::string phName[kPh]; int phN = 0; double phSum[kPh] = {}; int phCnt[kPh] = {};
    double drawSum = 0; int drawN = 0; bool drawsOn = false;
    double cpuSum = 0; int cpuN = 0; double lastCpu = 0, cpuAvg = 0;
    std::string title;
    FrameStats fs;
    std::vector<std::string> lines; std::vector<std::string> plain;
    int vtxN = 0; int builtW = 0, builtH = 0; bool dirty = true;
    std::vector<Vtx> verts;
    bool keyWas = false;
    // sampler thread
    std::mutex mu; Snapshot snap; uint32_t seenSeq = 0;
    ProcWatch proc[2]; std::atomic<DWORD> gpuPid{0};
    HANDLE hideEv = nullptr;   // DX11 11/12: Local\BSP_PERF_HIDE (manual reset), set by screen_grab.ps1: no panel on screen grabs
    std::thread th; HANDLE wake = nullptr; std::atomic<bool> quit{false};
    Pdh pdh; bool pdhTried = false; double pdhOpenMs = 0;
    unsigned long long lastTsc = 0, lastIdle = 0, lastAll = 0; int ncpu = 1;

    ~Impl() { shutdown(); }
    void shutdown() {
        if (th.joinable()) { quit = true; SetEvent(wake); th.join(); }
        if (wake) { CloseHandle(wake); wake = nullptr; }
        for (auto& p : proc) p.close();
        pdh.close();
        for (auto& s : slots) { rel(s.disj); rel(s.t0); rel(s.t1); s.state = 0; } openSlot = -1;
        rel(vs); rel(ps); rel(il); rel(vb); rel(bs); rel(dss); rel(rs); rel(smp); rel(atlas); rel(atlasSrv); rel(ad3);
        if (dev) { dev->Release(); dev = nullptr; }
        gpuReady = false;
    }

    // ---------------- background sampling
    void sampleProc(ProcWatch& p, ProcStat& out, unsigned long long dTsc) {
        if (!p.pid) return;
        if (!p.tried) {
            p.tried = true; p.own = p.pid == GetCurrentProcessId();
            p.hp = p.own ? GetCurrentProcess() : OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ, FALSE, p.pid);
            if (!p.hp && !p.own) p.hp = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, p.pid);
            if (p.tid) p.ht = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, p.tid);
        }
        if (!p.hp) return;
        ULONG64 cyc = 0, thr = 0; const bool okP = QueryProcessCycleTime(p.hp, &cyc) != 0; const bool okT = p.ht && QueryThreadCycleTime(p.ht, &thr);
        if (p.have && dTsc) {
            if (okP && cyc >= p.lastCyc) out.cpuPct = std::min(100.0, 100.0 * double(cyc - p.lastCyc) / (double(dTsc) * ncpu));
            if (okT && thr >= p.lastThr) out.thrPct = std::min(100.0, 100.0 * double(thr - p.lastThr) / double(dTsc));
        }
        p.lastCyc = cyc; p.lastThr = thr; p.have = okP;
        PROCESS_MEMORY_COUNTERS_EX pm{}; pm.cb = sizeof pm;
        if (GetProcessMemoryInfo(p.hp, (PROCESS_MEMORY_COUNTERS*)&pm, sizeof pm)) out.privMB = pm.PrivateUsage / 1048576.0;
        if (WaitForSingleObject(p.hp, 0) == WAIT_OBJECT_0 && !p.own) p.close();   // process gone: reopen if a new pid is set
    }
    void sampleOnce() {
        const long long t0 = qpcNow();
        Snapshot s;
        const unsigned long long tsc = __rdtsc(); const unsigned long long dTsc = lastTsc ? tsc - lastTsc : 0; lastTsc = tsc;
        {
            std::lock_guard<std::mutex> l(mu);   // proc[] is changed by SetProcess under the same lock
            for (int i = 0; i < 2; i++) sampleProc(proc[i], s.proc[i], dTsc);
        }
        if (ad3) {
            DXGI_QUERY_VIDEO_MEMORY_INFO li{}, nl{};
            if (SUCCEEDED(ad3->QueryVideoMemoryInfo(0, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &li))) { s.vramMB = li.CurrentUsage / 1048576.0; s.vramBudgetMB = li.Budget / 1048576.0; }
            if (SUCCEEDED(ad3->QueryVideoMemoryInfo(0, DXGI_MEMORY_SEGMENT_GROUP_NON_LOCAL, &nl))) s.sharedMB = nl.CurrentUsage / 1048576.0;
        }
        if (FILETIME i, k, u; GetSystemTimes(&i, &k, &u)) {   // k contains the idle time
            const auto v = [](const FILETIME& f) { return (unsigned long long)f.dwHighDateTime << 32 | f.dwLowDateTime; }; const unsigned long long idle = v(i), all = v(k) + v(u);
            if (lastAll && all > lastAll) s.pcPct = std::clamp(100.0 * (1.0 - double(idle - lastIdle) / double(all - lastAll)), 0.0, 100.0); lastIdle = idle; lastAll = all;
        }
        const long long tD = qpcNow(); long long t1 = tD;
        if (cfg.pdh) {
            if (!pdhTried) { pdhTried = true; pdh.open(); const long long to = qpcNow(); pdhOpenMs = 1000.0 * (to - t1) / qpcFreq(); t1 = to; }   // PdhAddCounter: ~0.8 s once
            double a = -1, b = -1, c = -1;
            const DWORD pid = gpuPid.load();
            if (pdh.read(pid ? pid : GetCurrentProcessId(), a, b, c)) { s.gpuPct = a; s.gpu3dPct = b; s.gpuAllPct = c; }
            s.pdhOk = pdh.ok;
        }
#ifndef _WIN32   // no PDH. Not from timestamps: the first one runs right after the last Present, so they count the card's idle time as work
        if (DXGI_ADAPTER_DESC d; cfg.pdh && ad3 && SUCCEEDED(ad3->GetDesc(&d))) s.gpuPct = winshim::gpuBusy(d.Description, d.DeviceId);
#endif
        const long long t2 = qpcNow();
        s.sampleMs = 1000.0 * (tD - t0) / qpcFreq(); s.pdhMs = 1000.0 * (t2 - t1) / qpcFreq(); s.pdhOpenMs = pdhOpenMs;
        std::lock_guard<std::mutex> l(mu);
        s.seq = snap.seq + 1; snap = s;
    }
    void threadMain() {
        // normal priority: on a full PC a thread below normal gets no turn to end, and the whole program stays (14/12)
        while (!quit) {
            if (visible) sampleOnce(); else { lastTsc = 0; std::lock_guard<std::mutex> l(mu); for (auto& p : proc) p.have = false; }
            WaitForSingleObject(wake, (DWORD)cfg.intervalMs);
        }
    }

    // ---------------- GPU objects (lazy: first time the panel is shown)
    bool makeAtlas(std::vector<uint8_t>& a) {
        for (int y = 0; y < cellH; y++) for (int x = 0; x < cellW; x++) a[(size_t)(5 * cellH + y) * atlasW + 15 * cellW + x] = 255;   // cell 127 = solid (panel)
        D3D11_TEXTURE2D_DESC td{}; td.Width = atlasW; td.Height = atlasH; td.MipLevels = 1; td.ArraySize = 1; td.Format = DXGI_FORMAT_R8_UNORM; td.SampleDesc.Count = 1;
        td.Usage = D3D11_USAGE_IMMUTABLE; td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA sd{a.data(), (UINT)atlasW, 0};
        return SUCCEEDED(dev->CreateTexture2D(&td, &sd, &atlas)) && SUCCEEDED(dev->CreateShaderResourceView(atlas, nullptr, &atlasSrv));
    }
    bool buildFont(int px) {
        rel(atlasSrv); rel(atlas);
#ifndef _WIN32   // no GDI: built-in letters (overlay_font.h). 14 px of Consolas make a line of 16 to 17 px
        perfovfont::Atlas l = perfovfont::make((int)std::lround(px * 1.17)); cw = l.cw; ch = l.ch; cellW = l.cellW; cellH = l.cellH; atlasW = l.w; atlasH = l.h;
        const bool made = makeAtlas(l.px); fontPx = made ? px : 0; dirty = true; return made;
#else
        HDC dc = CreateCompatibleDC(nullptr); if (!dc) return false;
        HFONT f = nullptr;
        for (const wchar_t* face : {L"Consolas", L"Lucida Console", L"Courier New"}) {
            f = CreateFontW(-px, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, FIXED_PITCH | FF_MODERN, face);
            if (f) break;
        }
        if (!f) { DeleteDC(dc); return false; }
        HGDIOBJ old = SelectObject(dc, f);
        TEXTMETRICW tm{}; GetTextMetricsW(dc, &tm);
        SIZE sz{}; GetTextExtentPoint32W(dc, L"M", 1, &sz);
        cw = std::max<int>(1, sz.cx); ch = std::max<int>(1, tm.tmHeight); cellW = cw + 2; cellH = ch + 2;
        atlasW = 16 * cellW; atlasH = 6 * cellH;
        BITMAPINFO bi{}; bi.bmiHeader.biSize = sizeof bi.bmiHeader; bi.bmiHeader.biWidth = atlasW; bi.bmiHeader.biHeight = -atlasH; bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32;
        void* bits = nullptr; HBITMAP bm = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        bool ok = false;
        if (bm && bits) {
            HGDIOBJ oldBm = SelectObject(dc, bm);
            memset(bits, 0, (size_t)atlasW * atlasH * 4);
            SetTextColor(dc, RGB(255, 255, 255)); SetBkColor(dc, RGB(0, 0, 0)); SetBkMode(dc, OPAQUE);
            for (int c = 32; c < 127; c++) { wchar_t w = (wchar_t)c; TextOutW(dc, ((c - 32) % 16) * cellW + 1, ((c - 32) / 16) * cellH + 1, &w, 1); }
            GdiFlush();
            std::vector<uint8_t> a((size_t)atlasW * atlasH);
            for (int i = 0; i < atlasW * atlasH; i++) { const uint8_t* p = (const uint8_t*)bits + (size_t)i * 4; a[i] = std::max(p[0], std::max(p[1], p[2])); }
            ok = makeAtlas(a);
            SelectObject(dc, oldBm); DeleteObject(bm);
        }
        SelectObject(dc, old); DeleteObject(f); DeleteDC(dc);
        fontPx = ok ? px : 0; dirty = true;
        return ok;
#endif
    }
    bool initGpu() {
        if (gpuReady) return true;
        if (gpuFailed || !dev) return false;
        bool ok = MakeShaders(dev); if (ok && !vs) { (vs = g_ready.vs)->AddRef(); (ps = g_ready.ps)->AddRef(); }
        const D3D11_INPUT_ELEMENT_DESC ie[3] = {{"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
                                                {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0},
                                                {"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0}};
        ok = ok && SUCCEEDED(dev->CreateInputLayout(ie, 3, g_perfovVS, sizeof g_perfovVS, &il));
        D3D11_BUFFER_DESC bd{sizeof(Vtx) * kMaxVerts, D3D11_USAGE_DYNAMIC, D3D11_BIND_VERTEX_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0};
        ok = ok && SUCCEEDED(dev->CreateBuffer(&bd, nullptr, &vb));
        D3D11_BLEND_DESC b{}; auto& r = b.RenderTarget[0];
        r.BlendEnable = TRUE; r.SrcBlend = D3D11_BLEND_SRC_ALPHA; r.DestBlend = D3D11_BLEND_INV_SRC_ALPHA; r.BlendOp = D3D11_BLEND_OP_ADD;
        r.SrcBlendAlpha = D3D11_BLEND_ZERO; r.DestBlendAlpha = D3D11_BLEND_ONE; r.BlendOpAlpha = D3D11_BLEND_OP_ADD; r.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
        ok = ok && SUCCEEDED(dev->CreateBlendState(&b, &bs));
        D3D11_DEPTH_STENCIL_DESC d{}; d.DepthEnable = FALSE; d.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO; d.DepthFunc = D3D11_COMPARISON_ALWAYS;
        ok = ok && SUCCEEDED(dev->CreateDepthStencilState(&d, &dss));
        D3D11_RASTERIZER_DESC rd{}; rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.DepthClipEnable = TRUE;
        ok = ok && SUCCEEDED(dev->CreateRasterizerState(&rd, &rs));
        D3D11_SAMPLER_DESC sd{}; sd.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT; sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP; sd.MaxLOD = D3D11_FLOAT32_MAX;
        ok = ok && SUCCEEDED(dev->CreateSamplerState(&sd, &smp));
        if (!ok) { gpuFailed = true; return false; }
        gpuReady = true; return true;
    }

    // ---------------- GPU timestamps
    void gpuCollect(ID3D11DeviceContext* c) {
        for (auto& s : slots) {
            if (s.state != 2) continue;
            D3D11_QUERY_DATA_TIMESTAMP_DISJOINT dj{};
            if (c->GetData(s.disj, &dj, sizeof dj, D3D11_ASYNC_GETDATA_DONOTFLUSH) != S_OK) continue;
            UINT64 a = 0, b = 0;
            if (c->GetData(s.t0, &a, 8, D3D11_ASYNC_GETDATA_DONOTFLUSH) != S_OK || c->GetData(s.t1, &b, 8, D3D11_ASYNC_GETDATA_DONOTFLUSH) != S_OK) continue;
            s.state = 0;
            if (dj.Disjoint || !dj.Frequency || b < a) continue;
            lastGpu = double(b - a) * 1000.0 / double(dj.Frequency); gpuSum += lastGpu; gpuN++;
        }
    }
    void gpuStep(ID3D11DeviceContext* c) {
        if (!cfg.gpuTs) return;
        gpuCollect(c);
        if (openSlot >= 0) { GpuSlot& s = slots[openSlot]; c->End(s.t1); c->End(s.disj); s.state = 2; openSlot = -1; }
        for (int i = 0; i < kGpuSlots; i++) {
            GpuSlot& s = slots[i]; if (s.state) continue;
            if (!s.disj) {
                D3D11_QUERY_DESC qd{D3D11_QUERY_TIMESTAMP_DISJOINT, 0}, qt{D3D11_QUERY_TIMESTAMP, 0};
                if (FAILED(dev->CreateQuery(&qd, &s.disj)) || FAILED(dev->CreateQuery(&qt, &s.t0)) || FAILED(dev->CreateQuery(&qt, &s.t1))) { cfg.gpuTs = 0; return; }
            }
            c->Begin(s.disj); c->End(s.t0); s.state = 1; openSlot = i; break;
        }
    }
    void gpuAbandon(ID3D11DeviceContext* c) {   // hidden: close the open pair so the queries stay balanced
        if (openSlot >= 0) { GpuSlot& s = slots[openSlot]; c->End(s.t1); c->End(s.disj); s.state = 2; openSlot = -1; }
    }

    // ---------------- statistics + text
    void pushFrame(float ms, long long at) { ft[ftPos] = ms; ftAt[ftPos] = at; ftPos = (ftPos + 1) % kRing; ftN = std::min(ftN + 1, kRing); }
    FrameStats computeFrames(long long now) {
        FrameStats r; if (!ftN) return r;
        const double f = qpcFreq();
        static thread_local std::vector<float> tmp; tmp.clear();
        double sum1 = 0; int n1 = 0;
        for (int k = 0; k < ftN; k++) {
            const int i = (ftPos - 1 - k + kRing) % kRing;
            const double age = (now - ftAt[i]) / f;
            if (age > 10.0 && k > 0) break;
            tmp.push_back(ft[i]);
            if (sum1 < 1000.0) { sum1 += ft[i]; n1++; r.worst1 = std::max(r.worst1, (double)ft[i]); }   // average: the newest frames up to 1 s
        }
        r.frames = (int)tmp.size(); r.avgMs = n1 ? sum1 / n1 : 0; r.fps = r.avgMs > 0 ? 1000.0 / r.avgMs : 0;
        const size_t k = std::max<size_t>(1, tmp.size() / 100);
        std::nth_element(tmp.begin(), tmp.begin() + (k - 1), tmp.end(), [](float a, float b) { return a > b; });
        double s = 0; for (size_t i = 0; i < k; i++) s += tmp[i];
        r.low1Ms = s / k; r.low1Fps = r.low1Ms > 0 ? 1000.0 / r.low1Ms : 0;
        r.maxMs = *std::max_element(tmp.begin(), tmp.end());
        return r;
    }
    static void add(std::string& s, char col, const char* fmt, ...) {
        char b[160]; va_list a; va_start(a, fmt); vsnprintf(b, sizeof b, fmt, a); va_end(a);
        s += col; s += b;
    }
    static char fpsCol(double fps) { return fps >= 55 ? C_GOOD : fps >= 30 ? C_WARN : C_BAD; }
    static char pctCol(double p) { return p < 80 ? C_VALUE : p < 95 ? C_WARN : C_BAD; }
    void buildLines(const Snapshot& s) {
        std::vector<std::string> L;
        if (cfg.compact) {   // DX11 11/12: one short line; CPU = game process over all cores (+ host), GPU = PDH or timestamps
            std::string l; if (!title.empty()) add(l, C_DIM, "%s  ", title.c_str()); add(l, C_LABEL, "FPS "); add(l, fpsCol(fs.fps), "%.1f", fs.fps); add(l, C_VALUE, "  %.1f ms", fs.avgMs); add(l, C_DIM, " (max %.1f)", fs.worst1);
            add(l, C_LABEL, "  CPU "); if (s.pcPct >= 0) add(l, pctCol(s.pcPct), "%.0f%%", s.pcPct); else add(l, C_DIM, "n/a"); if (proc[0].pid && s.proc[0].cpuPct >= 0) add(l, C_DIM, " (game %.0f%%)", s.proc[0].cpuPct);
            if (proc[1].pid && s.proc[1].cpuPct >= 0) add(l, C_DIM, " (host %.0f%%)", s.proc[1].cpuPct);
            add(l, C_LABEL, "  GPU ");
            if (s.gpuPct >= 0) { add(l, pctCol(s.gpuPct), "%.0f%%", s.gpuPct); if (s.gpuAllPct > s.gpuPct + 10) add(l, C_DIM, " (all %.0f%%)", s.gpuAllPct); }
            else if (gpuAvg >= 0 && fs.avgMs > 0) { const double p = std::min(100.0, 100.0 * gpuAvg / fs.avgMs); add(l, pctCol(p), "~%.0f%%", p); }
            else add(l, C_DIM, "n/a");
            L.push_back(l);
            lines = L; plain.clear();
            for (auto& x : lines) { std::string p; for (char c : x) if ((unsigned char)c >= 32) p += c; plain.push_back(p); }
            dirty = true;
            return;
        }
        {   // FPS line
            std::string l; if (!title.empty()) add(l, C_DIM, "%s  ", title.c_str());
            add(l, C_LABEL, "FPS "); add(l, fpsCol(fs.fps), "%5.1f", fs.fps); add(l, C_VALUE, "  %5.2f ms", fs.avgMs);
            add(l, C_LABEL, "   1%% low "); add(l, fpsCol(fs.low1Fps), "%5.1f", fs.low1Fps); add(l, C_DIM, " (%.1f ms)", fs.low1Ms);
            L.push_back(l);
        }
        {   // CPU line
            std::string l; add(l, C_LABEL, "CPU");
            for (int i = 0; i < 2; i++) {
                if (!proc[i].pid) continue;
                const ProcStat& p = s.proc[i];
                if (proc[i].name[0]) add(l, C_LABEL, " %s", proc[i].name);
                if (p.cpuPct >= 0) add(l, C_VALUE, " %3.0f%%", p.cpuPct); else add(l, C_DIM, "  n/a");
                if (proc[i].tid) { if (p.thrPct >= 0) { add(l, C_DIM, " (thread "); add(l, pctCol(p.thrPct), "%.0f%%", p.thrPct); add(l, C_DIM, ")"); } else add(l, C_DIM, " (thread n/a)"); }
                add(l, C_LABEL, " ");
            }
            L.push_back(l);
        }
        {   // GPU line
            std::string l; add(l, C_LABEL, "GPU ");
            if (s.gpuPct >= 0) { add(l, pctCol(s.gpuPct), "%3.0f%%", s.gpuPct); if (s.gpu3dPct >= 0 && std::fabs(s.gpu3dPct - s.gpuPct) >= 1) add(l, C_DIM, " (3D %.0f%%)", s.gpu3dPct); }
            else if (gpuAvg >= 0 && fs.avgMs > 0) { const double p = std::min(100.0, 100.0 * gpuAvg / fs.avgMs); add(l, pctCol(p), "~%2.0f%%", p); }
            else add(l, C_DIM, " n/a");
            if (gpuAvg >= 0) { add(l, C_LABEL, "  frame "); add(l, C_VALUE, "%.2f ms", gpuAvg); }
            if (s.gpuAllPct >= 0) { add(l, C_LABEL, "  all "); add(l, C_DIM, "%.0f%%", s.gpuAllPct); }
            if (drawsOn && drawN) { add(l, C_LABEL, "  draws "); add(l, C_DIM, "%.0f", drawSum / drawN); }
            L.push_back(l);
        }
        {   // VRAM line
            std::string l; add(l, C_LABEL, "VRAM ");
            if (s.vramMB >= 0) {
                const double pct = s.vramBudgetMB > 0 ? 100.0 * s.vramMB / s.vramBudgetMB : 0;
                add(l, pct < 85 ? C_VALUE : pct < 100 ? C_WARN : C_BAD, "%.2f", s.vramMB / 1024.0); add(l, C_DIM, " / %.2f GB", s.vramBudgetMB / 1024.0);
                if (s.sharedMB > 64) { add(l, C_LABEL, "  shared "); add(l, C_DIM, "%.2f GB", s.sharedMB / 1024.0); }
            } else add(l, C_DIM, "n/a");
            L.push_back(l);
        }
        {   // RAM line
            std::string l; add(l, C_LABEL, "RAM");
            for (int i = 0; i < 2; i++) {
                if (!proc[i].pid) continue;
                if (proc[i].name[0]) add(l, C_LABEL, " %s", proc[i].name);
                if (s.proc[i].privMB >= 0) add(l, C_VALUE, " %.2f GB", s.proc[i].privMB / 1024.0); else add(l, C_DIM, " n/a");
                if (proc[i].vaUsed >= 0 && proc[i].vaTotal > 0) {
                    const double p = 100.0 * proc[i].vaUsed / proc[i].vaTotal;
                    add(l, C_DIM, " (VA "); add(l, p < 80 ? C_DIM : p < 92 ? C_WARN : C_BAD, "%.2f", proc[i].vaUsed / 1024.0); add(l, C_DIM, "/%.1f)", proc[i].vaTotal / 1024.0);
                }
                add(l, C_LABEL, " ");
            }
            L.push_back(l);
        }
        {   // phases line
            std::string l; bool any = false;
            for (int i = 0; i < phN; i++) if (phCnt[i]) { add(l, C_LABEL, "%s%s ", any ? "  " : "", phName[i].c_str()); add(l, C_VALUE, "%.2f", phSum[i] / phCnt[i]); any = true; }
            if (any) add(l, C_DIM, " ms");
            add(l, C_LABEL, "%sovl ", any ? "  " : ""); add(l, C_DIM, "%.3f ms", cpuAvg);
            L.push_back(l);
        }
        lines = L; plain.clear();
        for (auto& x : lines) { std::string p; for (char c : x) if ((unsigned char)c >= 32) p += c; plain.push_back(p); }
        dirty = true;
    }
    void refresh(long long now) {
        fs = computeFrames(now);
        gpuAvg = gpuN ? gpuSum / gpuN : (lastGpu >= 0 ? lastGpu : -1); gpuSum = 0; gpuN = 0;
        cpuAvg = cpuN ? cpuSum / cpuN : lastCpu; cpuSum = 0; cpuN = 0;
        Snapshot s; { std::lock_guard<std::mutex> l(mu); s = snap; }
        buildLines(s);
        for (int i = 0; i < kPh; i++) { phSum[i] = 0; phCnt[i] = 0; } drawSum = 0; drawN = 0;
        lastRefresh = now;
    }
    void quad(float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1, uint32_t c, int W, int H) {
        if ((int)verts.size() + 6 > kMaxVerts) return;
        const float X0 = x0 / W * 2 - 1, X1 = x1 / W * 2 - 1, Y0 = 1 - y0 / H * 2, Y1 = 1 - y1 / H * 2;
        const Vtx a{X0, Y0, u0, v0, c}, b{X1, Y0, u1, v0, c}, d{X0, Y1, u0, v1, c}, e{X1, Y1, u1, v1, c};
        verts.push_back(a); verts.push_back(b); verts.push_back(d); verts.push_back(d); verts.push_back(b); verts.push_back(e);
    }
    void buildVerts(ID3D11DeviceContext* c, int W, int H) {
        verts.clear();
        int cols = 0; for (auto& p : plain) cols = std::max(cols, (int)p.size());
        const int pad = std::max(4, ch / 3), lineH = ch + std::max(1, ch / 8), margin = std::max(6, ch / 2);
        const int pw = cols * cw + 2 * pad, ph = (int)lines.size() * lineH + 2 * pad - (lineH - ch);
        const int x0 = (cfg.corner & 1) ? W - margin - pw : margin, y0 = (cfg.corner & 2) ? H - margin - ph : margin;
        const float wu = (15 * cellW + cellW * 0.5f) / atlasW, wv = (5 * cellH + cellH * 0.5f) / atlasH;
        const uint32_t bg = (uint32_t)(std::clamp(cfg.bgAlphaPct, 0, 100) * 255 / 100) << 24 | 0x00140F0A;
        quad((float)x0, (float)y0, (float)(x0 + pw), (float)(y0 + ph), wu, wv, wu, wv, bg, W, H);
        for (int pass = 0; pass < 2; pass++)   // 0: 1 px shadow (legible over bright sky / white UI), 1: the text
        for (size_t li = 0; li < lines.size(); li++) {
            int x = x0 + pad; const int y = y0 + pad + (int)li * lineH; uint32_t col = kColor[C_VALUE];
            const float sh = pass == 0 ? 1.f : 0.f;
            for (char chr : lines[li]) {
                const unsigned char u = (unsigned char)chr;
                if (u < 7) { col = kColor[u]; continue; }
                if (u > 32 && u < 127) {
                    const int g = u - 32, gx = (g % 16) * cellW, gy = (g / 16) * cellH;
                    quad((float)x - 1 + sh, (float)y - 1 + sh, (float)(x - 1 + cellW) + sh, (float)(y - 1 + cellH) + sh,
                         (float)gx / atlasW, (float)gy / atlasH, (float)(gx + cellW) / atlasW, (float)(gy + cellH) / atlasH, pass == 0 ? 0xC0000000u : col, W, H);
                }
                x += cw;
            }
        }
        D3D11_MAPPED_SUBRESOURCE ms;
        if (SUCCEEDED(c->Map(vb, 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) { memcpy(ms.pData, verts.data(), verts.size() * sizeof(Vtx)); c->Unmap(vb, 0); vtxN = (int)verts.size(); }
        else vtxN = 0;
        builtW = W; builtH = H; dirty = false;
    }
    void draw(ID3D11DeviceContext* c, ID3D11RenderTargetView* rtv, int W, int H) {
        if (!initGpu()) return;
        const int px = std::clamp((int)std::lround(14.0 * H / 1080.0 * cfg.scalePct / 100.0), 9, 48);
        if (px != fontPx && !buildFont(px)) return;
        if (dirty || W != builtW || H != builtH) buildVerts(c, W, H);
        if (!vtxN) return;
        SavedState st; if (cfg.keepState) st.save(c);
        const UINT stride = sizeof(Vtx), off = 0;
        c->IASetInputLayout(il); c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST); c->IASetVertexBuffers(0, 1, &vb, &stride, &off);
        c->VSSetShader(vs, nullptr, 0); c->PSSetShader(ps, nullptr, 0); c->GSSetShader(nullptr, nullptr, 0); c->HSSetShader(nullptr, nullptr, 0); c->DSSetShader(nullptr, nullptr, 0);
        c->PSSetShaderResources(0, 1, &atlasSrv); c->PSSetSamplers(0, 1, &smp);
        const float bf[4] = {}; c->OMSetBlendState(bs, bf, 0xFFFFFFFF); c->OMSetDepthStencilState(dss, 0); c->RSSetState(rs);
        D3D11_VIEWPORT vp{0, 0, (float)W, (float)H, 0, 1}; c->RSSetViewports(1, &vp);
        c->OMSetRenderTargets(1, &rtv, nullptr);
        c->Draw((UINT)vtxN, 0);
        if (cfg.keepState) st.restore(c);
    }
};

Overlay::Overlay() : m_(new Impl) {}
Overlay::~Overlay() { if (m_->hideEv) CloseHandle(m_->hideEv); delete m_; }
bool Overlay::Init(ID3D11Device* dev, const Config& c) {
    m_->shutdown();
    m_->cfg = c; m_->cfg.intervalMs = std::max(500, c.intervalMs);
    m_->dev = dev; if (dev) dev->AddRef();
    if (dev) {
        IDXGIDevice* dd = nullptr; IDXGIAdapter* ad = nullptr;
        if (SUCCEEDED(dev->QueryInterface(__uuidof(IDXGIDevice), (void**)&dd)) && SUCCEEDED(dd->GetAdapter(&ad))) ad->QueryInterface(__uuidof(IDXGIAdapter3), (void**)&m_->ad3);
        rel(ad); rel(dd);
    }
    SYSTEM_INFO si; GetSystemInfo(&si); m_->ncpu = std::max<int>(1, (int)si.dwNumberOfProcessors);
    { std::lock_guard<std::mutex> l(m_->mu); if (!m_->proc[0].pid) { m_->proc[0].pid = GetCurrentProcessId(); } }
    m_->visible = c.overlay != 0;
    if (!m_->hideEv) m_->hideEv = CreateEventW(nullptr, TRUE, FALSE, L"Local\\BSP_PERF_HIDE");   // DX11 11/12 (see OnPresent)
    m_->quit = false; m_->wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    m_->th = std::thread([this] { m_->threadMain(); });
    return true;
}
void Overlay::Shutdown() { m_->shutdown(); }
void Overlay::SetProcess(int slot, DWORD pid, DWORD tid, const char* name) {
    if (slot < 0 || slot > 1) return;
    std::lock_guard<std::mutex> l(m_->mu);
    ProcWatch& p = m_->proc[slot];
    if (p.pid != pid || p.tid != tid) { p.close(); p.pid = pid; p.tid = tid; }
    strncpy_s(p.name, name ? name : "", _TRUNCATE);
}
void Overlay::SetProcessVA(int slot, double usedMB, double totalMB) { if (slot >= 0 && slot < 2) { m_->proc[slot].vaUsed = usedMB; m_->proc[slot].vaTotal = totalMB; } }
void Overlay::SetGpuPid(DWORD pid) { m_->gpuPid = pid; }
void Overlay::SetPhaseNames(const char* const* names, int n) { m_->phN = std::clamp(n, 0, (int)Impl::kPh); for (int i = 0; i < m_->phN; i++) m_->phName[i] = names[i]; }
void Overlay::AddPhases(const float* ms, int n) {
    if (!m_->visible) return;
    for (int i = 0; i < n && i < m_->phN; i++) if (ms[i] >= 0) { m_->phSum[i] += ms[i]; m_->phCnt[i]++; }
}
void Overlay::AddDraws(uint32_t d) { if (m_->visible) { m_->drawsOn = true; m_->drawSum += d; m_->drawN++; } }
void Overlay::SetTitle(const char* t) { m_->title = t ? t : ""; }
bool Overlay::PollKey(DWORD focusPid) {
    if (!m_->cfg.key) return false;
    const bool down = (GetAsyncKeyState(m_->cfg.key) & 0x8000) != 0;
    const bool edge = down && !m_->keyWas; m_->keyWas = down;
    if (!edge) return false;
    DWORD fp = 0; if (HWND fw = GetForegroundWindow()) GetWindowThreadProcessId(fw, &fp);
    if (fp != (focusPid ? focusPid : GetCurrentProcessId()) && fp != GetCurrentProcessId()) return false;
    SetVisible(!m_->visible);
    return true;
}
void Overlay::SetVisible(bool v) {
    if (v == m_->visible) return;
    m_->visible = v;
    if (v) { m_->ftN = 0; m_->ftPos = 0; m_->lastPresent = 0; m_->lastRefresh = 0; m_->lines.clear(); m_->plain.clear(); m_->vtxN = 0; if (m_->wake) SetEvent(m_->wake); }
}
bool Overlay::Visible() const { return m_->visible; }
void Overlay::OnPresent(ID3D11DeviceContext* c, ID3D11RenderTargetView* rtv, int W, int H) {
    Impl& m = *m_;
    if (!m.visible) { if (m.openSlot >= 0 && c) m.gpuAbandon(c); m.lastPresent = 0; return; }
    const long long t0 = qpcNow();
    if (m.lastPresent) m.pushFrame(float(1000.0 * (t0 - m.lastPresent) / qpcFreq()), t0);
    m.lastPresent = t0;
    if (!m.lastRefresh || (t0 - m.lastRefresh) * 1000.0 / qpcFreq() >= m.cfg.intervalMs) m.refresh(t0);
    // DX11 11/12: screen grabs (screen_grab.ps1 sets Local\BSP_PERF_HIDE for ~250 ms) see the game without the panel
    const bool hidden = m.hideEv && WaitForSingleObject(m.hideEv, 0) == WAIT_OBJECT_0;
    if (!hidden && c && rtv && W > 0 && H > 0 && !m.lines.empty()) m.draw(c, rtv, W, H);
    if (c && m.dev) m.gpuStep(c);
    m.lastCpu = 1000.0 * (qpcNow() - t0) / qpcFreq(); m.cpuSum += m.lastCpu; m.cpuN++;
}
Snapshot Overlay::Sample() const { std::lock_guard<std::mutex> l(m_->mu); return m_->snap; }
FrameStats Overlay::Frames() const { return m_->fs; }
std::vector<std::string> Overlay::Lines() const { return m_->plain; }
double Overlay::LastCpuMs() const { return m_->lastCpu; }
double Overlay::LastGpuMs() const { return m_->lastGpu; }
void Overlay::TestFrameMs(float ms) { m_->pushFrame(ms, qpcNow()); }
FrameStats Overlay::TestComputeFrames() { m_->fs = m_->computeFrames(qpcNow()); return m_->fs; }
void Overlay::TestRefreshNow() {
    uint32_t s0; { std::lock_guard<std::mutex> l(m_->mu); s0 = m_->snap.seq; }
    if (m_->wake) SetEvent(m_->wake);
    for (int i = 0; i < 400; i++) { { std::lock_guard<std::mutex> l(m_->mu); if (m_->snap.seq != s0) break; } Sleep(10); }
    m_->refresh(qpcNow());
}

}  // namespace perfov
#pragma pop_macro("max")
#pragma pop_macro("min")
#endif  // PERFOV_IMPL
