// hitch_host_pre.inl - claude2 / opt_hitches (09/12/2026). CHUA THU trong game. Chu: DX11.
// #include NGAY SAU loadShaderDB() trong bsp_r4host.cpp (can: dev, g_analysis, Log, Shader, g_shaderByHash, readText,
// compileCached, compileSrc). Xem HOOK_NOTES.md muc H1-H3.
//
// H1 prewarm: luong nen (khi host khoi dong, sau loadShaderDB) doc SAN moi blob .cso (cso\ cho VS, cso_v4\ cho PS) cua
//    1628 shader trong shader DB, tao san ID3D11VertexShader / ID3D11PixelShader (ID3D11Device thread-safe khi khong co
//    D3D11_CREATE_DEVICE_SINGLETHREADED - host tao device voi BGRA_SUPPORT thoi), reflect input cua VS, cmpMask (khong regex).
//    prepareShader lay tu day thay vi doc dia + tao tren luong render. Do offline (prep_cost_test): doc cso lan dau ~4.7 ms /
//    shader; tao shader tren driver chua do (can GPU) -> dong "hitch:" (H3) se cho so that.
// H2 cache dia cho vsVariant: blob bien the VS (UBYTE4/SHORT2/SHORT4 -> int) luu o shaders_sm5\cso_int\<ten>.<key cua van ban>.cso.
//    Do offline: D3DCompile /O3 tu nguon = 31.7 ms trung binh, 88 ms toi da MOI bien the, hien KHONG co cache -> moi lan
//    chay game, moi bien the moi lai bien dich tren luong render (khop co giat 50-250 ms o nap / segment moi).
// H3 do tao lan dau: g_createQ (QPC) cong don thoi gian prepareShader (lan dau) + layoutFor (truot cache) + vsVariant
//    (truot cache) trong khung hien tai; hitch_host_frame.inl in ra trong dong "hitch:".
#pragma once
#include "cmpmask.h"
#include <atomic>
#include <mutex>
#include <thread>

namespace hh {
// ---- H3: thoi gian tao trong khung
static long long g_createQ, g_presentQ; static uint32_t g_createShaders, g_createLayouts, g_createVariants, g_prewarmHits;
static std::string g_createNames;                            // DX11 13/12: what was created on the render thread in this frame (capped)
static void noteCreate(const std::string& n) { if (g_createNames.size() < 400) { g_createNames += ' '; g_createNames += n; } }
struct CreateTimer {   // QPC, chi luong render
    LARGE_INTEGER a; long long* acc;
    explicit CreateTimer(long long* p) : acc(p) { QueryPerformanceCounter(&a); }
    ~CreateTimer() { LARGE_INTEGER b; QueryPerformanceCounter(&b); *acc += b.QuadPart - a.QuadPart; }
};

// ---- H1: prewarm
struct Pre {
    ComPtr<ID3DBlob> blob; ComPtr<ID3D11VertexShader> vs; ComPtr<ID3D11PixelShader> ps;
    std::vector<VSIn> inputs; uint32_t cmpMask = 0; bool ok = false;
};
static std::mutex g_preMu;                                   // chi giu khi them / lay mot muc (khong giu khi tao)
static std::unordered_map<std::string, Pre> g_pre;           // key: ten shader (vd "ocean0F3.pso")
static std::atomic<bool> g_preDone{false}, g_preStop{false};
static std::thread g_preThread;
static int g_prewarmOn = 0;                                  // [hitch] host_prewarm=1 bat (DX11 09/12: mac dinh tat toi khi thu trong game)

static bool buildPre(const std::string& name, Pre& p) {
    const bool ps = name.find(".pso") != std::string::npos;
    const std::string file = name + ".hlsl";
    p.blob = compileCached(file, ps ? "ps_5_0" : "vs_5_0");  // cso co san: chi doc dia (precompile da lam het 1628)
    if (!p.blob) return false;
    if (!ps) {
        if (FAILED(dev->CreateVertexShader(p.blob->GetBufferPointer(), p.blob->GetBufferSize(), nullptr, &p.vs))) return false;
        if (!shaderInputs(p.blob.Get(), p.inputs, name)) return false;
    } else if (FAILED(dev->CreatePixelShader(p.blob->GetBufferPointer(), p.blob->GetBufferSize(), nullptr, &p.ps))) return false;
    p.cmpMask = cmpMaskFast(readText(g_analysis / "shaders_sm5" / file));
    p.ok = true;
    return true;
}
static int variantPrewarm();
static void prewarmStart() {
    if (!g_prewarmOn || g_preThread.joinable()) return;
    std::vector<std::string> names;
    for (auto& kv : g_shaderByHash) names.push_back(kv.second);
    g_preThread = std::thread([names]() {
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);   // khong tranh luong render
        LARGE_INTEGER f, a, b; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&a);
        int ok = 0, bad = 0; const int var = variantPrewarm();
        for (const std::string& n : names) {
            if (g_preStop) break;
            { std::lock_guard<std::mutex> l(g_preMu); if (g_pre.count(n)) continue; }   // luong render da tu lam
            Pre p; const bool good = buildPre(n, p);
            (good ? ok : bad)++;
            std::lock_guard<std::mutex> l(g_preMu); g_pre.emplace(n, std::move(p));
        }
        QueryPerformanceCounter(&b);
        Log("hitch prewarm: %d shaders ready, %d failed, %d variants, %.0f ms on a background thread", ok, bad, var, 1000.0 * (b.QuadPart - a.QuadPart) / f.QuadPart);
        g_preDone = true;
    });
}
static void prewarmStop() { g_preStop = true; if (g_preThread.joinable()) g_preThread.join(); }
// prepareShader: true = da dien s tu prewarm (blob, vs/ps, inputs, cmpMask, ok)
static bool prewarmTake(Shader& s) {
    if (!g_prewarmOn) return false;
    std::lock_guard<std::mutex> l(g_preMu);
    auto it = g_pre.find(s.name);
    if (it == g_pre.end() || !it->second.ok) return false;
    Pre& p = it->second;
    s.blob = p.blob; s.vs = p.vs; s.ps = p.ps; s.inputs = p.inputs; s.cmpMask = p.cmpMask; s.ok = true;
    ++g_prewarmHits;
    return true;
}
// ---- H2: VS variants (integer vertex inputs). Their blobs are kept by text like all others (compileByText, folder cso_int); blobkeys 24.12.
// DX11 13/12: the variants of the package and of earlier sessions (cso_int) are created on the prewarm thread too, first (a handful of files).
struct PreVar { ComPtr<ID3DBlob> blob; ComPtr<ID3D11VertexShader> vs; };
static std::unordered_map<std::string, PreVar> g_preVar;     // key: cache file name; guarded by g_preMu
static int variantPrewarm() {
    if (scOnly()) return 0;   // lxcache
    int n = 0; std::error_code ec;
    const fs::path dir = g_analysis / "shaders_sm5";
    for (const fs::path& from : {dir / "cso_int", userCache(dir / "cso_int")})   // shipped, then this user's (B20.9)
    for (fs::directory_iterator it(from, ec), end; !ec && it != end; it.increment(ec)) {
        if (g_preStop) break;
        const std::string f = it->path().filename().string();
        if (f.find("__") != std::string::npos || it->path().extension() != ".cso") continue;   // "__": names of before 24.12, not by text
        PreVar v; if (FAILED(bspReadBlob(it->path(), &v.blob)) || !blobWhole(v.blob.Get())) continue;   // one of another text is never asked for by its name
        if (FAILED(dev->CreateVertexShader(v.blob->GetBufferPointer(), v.blob->GetBufferSize(), nullptr, &v.vs))) continue;
        std::lock_guard<std::mutex> l(g_preMu); g_preVar.emplace(f, std::move(v)); ++n;
    }
    ec.clear();
    return n;
}
static bool variantTake(const std::string& file, ComPtr<ID3DBlob>& b, ComPtr<ID3D11VertexShader>& v) {   // file: blobFile of the variant's text
    if (!g_prewarmOn) return false;
    std::lock_guard<std::mutex> l(g_preMu);
    auto it = g_preVar.find(file); if (it == g_preVar.end()) return false;
    b = it->second.blob; v = it->second.vs; ++g_prewarmHits;
    return true;
}
}  // namespace hh
