// shader_cache_test.cpp (linux_native R2, 21.12.2026) - the shader cache of the DX11 host (host_dx11/shader_cache.inl) and its DXBC reader
// (dxbc_lite.h), on every game shader (shaders_sm5\*.hlsl, 1628) plus the host's own kinds of compile (entry points, defines, flags).
// It includes shader_cache.inl itself, so it tests the code the host runs.
//
// Windows:  shader_cache_test.exe <shaders_sm5 folder> <cache folder> [plant]
//   1. dump: bspCompile in BSP_SHADER_CACHE=dump mode for each shader -> <cache>\<key>.dxbc, index.tsv
//   2. read: bspCompile in read mode (what Linux does): each blob must be found and be byte-equal to D3DCompile's
//   3. reader: dxbc_lite (Linux) against D3DReflect / D3DDisassemble (Windows) for each blob: input signature, texture mask, discard,
//      per-sample. Writes <cache>\facts.tsv (key, name, D3DReflect's answers) for the Linux run.
//   Plants (each must give "PLANT CAUGHT"): miss (one entry removed before step 2), flip (one byte of one entry changed), reflect (the
//   reader's answer for one shader changed).
// Linux:    shader_cache_test <cache folder> [plant]   (built with DXVK-native's headers; no compiler)
//   every entry of facts.tsv is read through the cache (read mode, as the host does) and dxbc_lite must give the facts Windows wrote.
//   Plant miss: one key that is not in the cache must be reported as "SHADER CACHE MISS <name>".
// Last line: SHADER CACHE TEST PASS | FAIL, then PLANT CAUGHT | PLANT MISSED with a plant. Exit 0 = PASS (or plant caught).
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <d3d11shader.h>
#include <wrl/client.h>
#pragma comment(lib, "d3dcompiler.lib")
using Microsoft::WRL::ComPtr;
#else
#include <windows.h>   // DXVK-native's windows_base.h
#include <d3d11.h>
#include <d3dcompiler.h>
#include "../../clean/linux/native_player/com_ptr.h"
using bspcom::ComPtr;
#endif
#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
namespace fs = std::filesystem;

static int g_logMiss = 0;
static std::string g_lastLog;
static void Log(const char* f, ...) {
    char b[4096]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a);
    g_lastLog = b; if (strstr(b, "SHADER CACHE MISS")) g_logMiss++;
    printf("%s\n", b); fflush(stdout);
}
static uint64_t fnv(const void* p, size_t n) { uint64_t h = 1469598103934665603ull; auto* b = (const uint8_t*)p; for (size_t i = 0; i < n; i++) { h ^= b[i]; h *= 1099511628211ull; } return h; }
static fs::path g_analysis;
struct VSIn { std::string sem; int idx; };
static void setenv_(const char* k, const char* v) {
#ifdef _WIN32
    _putenv_s(k, v);
#else
    setenv(k, v, 1);
#endif
}
#include "../src/host_dx11/shader_cache.inl"

static std::string factsOf(const void* p, size_t n, const std::vector<VSIn>& in, uint32_t mask, bool perSample, bool discard) {
    (void)p; (void)n; std::string s;
    for (auto& x : in) { s += x.sem + ":" + std::to_string(x.idx) + ","; }
    char t[64]; snprintf(t, sizeof t, "\t%08x\t%d\t%d", mask, (int)perSample, (int)discard); return (s.empty() ? "-" : s) + t;
}
static std::string liteFacts(ID3DBlob* b) {
    std::vector<dxbcl::In> l; std::vector<VSIn> in; dxbcl::inputs(b->GetBufferPointer(), b->GetBufferSize(), l);
    for (auto& x : l) in.push_back({x.sem, x.idx});
    uint32_t m = 0xFFFFFFFFu; dxbcl::texMask(b->GetBufferPointer(), b->GetBufferSize(), m);
    const dxbcl::Scan s = dxbcl::scan(b->GetBufferPointer(), b->GetBufferSize());
    return factsOf(nullptr, 0, in, m, s.perSample, s.discard);
}

#ifdef _WIN32
struct Job { std::string name, src, entry, target; std::vector<std::pair<std::string, std::string>> defs; UINT flags; };
static std::string readText(const fs::path& p) { std::ifstream f(p, std::ios::binary); std::stringstream s; s << f.rdbuf(); return s.str(); }
static std::string winFacts(ID3DBlob* b) {
    ComPtr<ID3D11ShaderReflection> rf; std::vector<VSIn> in; uint32_t mask = 0xFFFFFFFFu;
    if (SUCCEEDED(D3DReflect(b->GetBufferPointer(), b->GetBufferSize(), IID_PPV_ARGS(&rf)))) {
        D3D11_SHADER_DESC d{}; rf->GetDesc(&d); mask = 0;
        for (UINT i = 0; i < d.InputParameters; i++) { D3D11_SIGNATURE_PARAMETER_DESC p; rf->GetInputParameterDesc(i, &p); in.push_back({p.SemanticName, (int)p.SemanticIndex}); }
        for (UINT i = 0; i < d.BoundResources; i++) {
            D3D11_SHADER_INPUT_BIND_DESC bd{}; if (FAILED(rf->GetResourceBindingDesc(i, &bd)) || bd.Type != D3D_SIT_TEXTURE) continue;
            for (UINT k = 0; k < std::max(1u, bd.BindCount); k++) if (bd.BindPoint + k < 32) mask |= 1u << (bd.BindPoint + k);
        }
    }
    ComPtr<ID3DBlob> dis; bool ps = false, disc = false;
    if (SUCCEEDED(D3DDisassemble(b->GetBufferPointer(), b->GetBufferSize(), 0, nullptr, &dis)) && dis) {
        const std::string t((const char*)dis->GetBufferPointer(), dis->GetBufferSize());
        ps = t.find("SV_SampleIndex") != std::string::npos || t.find("linear sample") != std::string::npos || t.find("constant sample") != std::string::npos;
        disc = t.find("discard") != std::string::npos;
    }
    return factsOf(nullptr, 0, in, mask, ps, disc);
}
int main(int argc, char** argv) {
    if (argc < 3) { printf("usage: shader_cache_test <shaders_sm5> <cache> [miss|flip|reflect]\n"); return 2; }
    const fs::path dir = argv[1], cache = argv[2]; const std::string plant = argc > 3 ? argv[3] : "";
    SetPriorityClass(GetCurrentProcess(), IDLE_PRIORITY_CLASS);
    std::error_code ec; fs::remove_all(cache, ec); fs::create_directories(cache, ec);
    std::vector<Job> jobs;
    for (auto& e : fs::directory_iterator(dir)) {
        const std::string f = e.path().filename().string();
        if (f.size() < 9 || f.substr(f.size() - 5) != ".hlsl") continue;
        const bool ps = f.find(".pso.") != std::string::npos; if (!ps && f.find(".vso.") == std::string::npos) continue;
        jobs.push_back({f, readText(e.path()), "main", ps ? "ps_5_0" : "vs_5_0", {}, (UINT)(D3DCOMPILE_OPTIMIZATION_LEVEL3 | D3DCOMPILE_ENABLE_STRICTNESS)});
    }
    // the host's own kinds: several entry points in one text, flags 0, defines (as r7post), a compute shader (as the white-rect guard)
    const char* own = "Texture2D t : register(t3); SamplerState s : register(s0);\n"
                      "struct V { float4 p : SV_Position; float2 u : TEXCOORD0; };\n"
                      "V vs(float2 p : POSITION, float2 u : TEXCOORD0) { V o; o.p = float4(p, 0, 1); o.u = u; return o; }\n"
                      "float4 ps(V i) : SV_Target { float4 c = t.Sample(s, i.u);\n#ifdef K_A\n c.rgb *= 2;\n#endif\n if (c.a < 0.1) discard; return c; }\n"
                      "float4 ps_sample(V i, uint si : SV_SampleIndex) : SV_Target { return t.Load(int3(i.p.xy, 0)) * si; }\n"
                      "RWByteAddressBuffer o : register(u0); [numthreads(8, 8, 1)] void cs(uint3 id : SV_DispatchThreadID) { o.Store(id.x * 4, id.y); }\n";
    jobs.push_back({"own_vs", own, "vs", "vs_5_0", {}, 0});
    jobs.push_back({"own_ps", own, "ps", "ps_5_0", {}, 0});
    jobs.push_back({"own_ps_def", own, "ps", "ps_5_0", {{"K_A", "1"}, {"P_NONE", "1"}}, D3DCOMPILE_OPTIMIZATION_LEVEL3 | D3DCOMPILE_ENABLE_STRICTNESS});
    jobs.push_back({"own_ps_sample", own, "ps_sample", "ps_5_0", {}, D3DCOMPILE_OPTIMIZATION_LEVEL3});
    jobs.push_back({"own_cs", own, "cs", "cs_5_0", {}, 0});
    printf("shader_cache_test: %zu shaders from %s, cache %s%s%s\n", jobs.size(), dir.string().c_str(), cache.string().c_str(), plant.empty() ? "" : ", PLANT ", plant.c_str());
    setenv_("BSP_SHADER_CACHE_DIR", cache.string().c_str());
    std::vector<ComPtr<ID3DBlob>> ref(jobs.size()); std::vector<uint64_t> keys(jobs.size());
    auto macros = [](const Job& j) { std::vector<D3D_SHADER_MACRO> m; for (auto& d : j.defs) m.push_back({d.first.c_str(), d.second.c_str()}); m.push_back({nullptr, nullptr}); return m; };
    // 1. dump
    setenv_("BSP_SHADER_CACHE", "dump"); sc::init();
    int bad = 0, compileFail = 0;
    for (size_t i = 0; i < jobs.size(); i++) {
        const Job& j = jobs[i]; auto m = macros(j); ComPtr<ID3DBlob> b, e;
        if (FAILED(bspCompile(j.src.data(), j.src.size(), j.name.c_str(), j.defs.empty() ? nullptr : m.data(), j.entry.c_str(), j.target.c_str(), j.flags, &b, &e))) { compileFail++; continue; }
        // the dumped call returns what D3DCompile alone returns (the Windows output is unchanged)
        ComPtr<ID3DBlob> d, de;
        D3DCompile(j.src.data(), j.src.size(), j.name.c_str(), j.defs.empty() ? nullptr : m.data(), nullptr, j.entry.c_str(), j.target.c_str(), j.flags, 0, &d, &de);
        if (!d || d->GetBufferSize() != b->GetBufferSize() || memcmp(d->GetBufferPointer(), b->GetBufferPointer(), d->GetBufferSize())) { Log("FAIL %s: dump mode changed the blob", j.name.c_str()); bad++; }
        ref[i] = b; keys[i] = sc::key(j.src.data(), j.src.size(), j.defs.empty() ? nullptr : m.data(), j.entry.c_str(), j.target.c_str(), j.flags);
    }
    printf("dump: %zu compiled, %d failed to compile (as on the host: those shaders are not drawn), %u written\n", jobs.size() - compileFail, compileFail, sc::g_dumped);
    sc::report();   // writes index.tsv: the read half checks every entry against it
    // plants on the cache
    size_t plantAt = 0; while (plantAt < jobs.size() && !ref[plantAt]) plantAt++;
    if (plant == "miss") fs::remove(sc::entryPath(keys[plantAt]), ec);
    if (plant == "flip") { std::fstream f(sc::entryPath(keys[plantAt]), std::ios::in | std::ios::out | std::ios::binary); f.seekp(ref[plantAt]->GetBufferSize() / 2); char c; f.seekg(ref[plantAt]->GetBufferSize() / 2); f.get(c); f.seekp(ref[plantAt]->GetBufferSize() / 2); f.put(char(c ^ 0x40)); }
    if (!plant.empty()) printf("PLANT %s on %s\n", plant.c_str(), jobs[plantAt].name.c_str());
    // 2. read (the Linux path)
    sc::g_mode = sc::M_READ; sc::g_asked.clear(); int found = 0, differ = 0, missing = 0;
    std::ofstream facts(cache / "facts.tsv", std::ios::binary); int factFail = 0, nFacts = 0;
    for (size_t i = 0; i < jobs.size(); i++) {
        if (!ref[i]) continue;
        const Job& j = jobs[i]; auto m = macros(j); ComPtr<ID3DBlob> b, e;
        if (FAILED(bspCompile(j.src.data(), j.src.size(), j.name.c_str(), j.defs.empty() ? nullptr : m.data(), j.entry.c_str(), j.target.c_str(), j.flags, &b, &e))) {
            missing++; if (g_lastLog.find(j.name) == std::string::npos) { Log("FAIL: the miss message does not name %s", j.name.c_str()); bad++; } continue; }
        found++;
        if (b->GetBufferSize() != ref[i]->GetBufferSize() || memcmp(b->GetBufferPointer(), ref[i]->GetBufferPointer(), b->GetBufferSize())) { differ++; Log("FAIL %s: cached blob differs from D3DCompile's", j.name.c_str()); }
        // 3. reader
        const std::string w = winFacts(ref[i].Get()); std::string l = liteFacts(ref[i].Get());
        if (plant == "reflect" && i == plantAt) l += "x";
        nFacts++;
        if (w != l) { factFail++; Log("BSPCHECK dxbc_lite FAIL %s: D3DReflect/D3DDisassemble [%s], dxbc_lite [%s]", j.name.c_str(), w.c_str(), l.c_str()); }
        facts << sc::hex(keys[i]) << '\t' << j.name << '\t' << w << '\n';
    }
    // one key that was never compiled: the read must name it
    { ComPtr<ID3DBlob> b, e; const char* x = "float4 main() : SV_Target { return 7; }";
      if (SUCCEEDED(bspCompile(x, strlen(x), "never_dumped_probe", nullptr, "main", "ps_5_0", 0, &b, &e)) || g_lastLog.find("never_dumped_probe") == std::string::npos) { Log("FAIL: a key not in the cache was not reported by name"); bad++; } }
    facts.close();
    printf("read: %d found, %d byte-different, %d missing; reader: %d shaders, %d differ from D3DReflect/D3DDisassemble\n", found, differ, missing, nFacts, factFail);
    const bool fail = bad || differ || missing || factFail || compileFail > 64;
    printf("SHADER CACHE TEST %s\n", fail ? "FAIL" : "PASS");
    if (!plant.empty()) { printf("%s\n", fail ? "PLANT CAUGHT" : "PLANT MISSED"); return fail ? 0 : 1; }
    return fail ? 1 : 0;
}
#else
int main(int argc, char** argv) {
    if (argc < 2) { printf("usage: shader_cache_test <cache> [miss]\n"); return 2; }
    const fs::path cache = argv[1]; const std::string plant = argc > 2 ? argv[2] : "";
    setenv_("BSP_SHADER_CACHE_DIR", cache.string().c_str());
    sc::init();
    std::ifstream f(cache / "facts.tsv"); std::string line; int n = 0, miss = 0, differ = 0, bad = 0;
    bool planted = false;
    while (std::getline(f, line)) {
        std::vector<std::string> c; std::stringstream ss(line); std::string x; while (std::getline(ss, x, '\t')) c.push_back(x);
        if (c.size() < 6) continue;
        uint64_t k = strtoull(c[0].c_str(), nullptr, 16);
        if (plant == "miss" && !planted) { k ^= 1; planted = true; }
        ComPtr<ID3DBlob> b, e; n++; sc::Row row; row.name = c[1]; row.entry = row.target = "?";
        // the host's own call on Linux is bspCompile -> sc::lookup; here the key comes from the Windows run
        if (FAILED(sc::lookup(k, row, &b, &e))) { miss++; if (g_lastLog.find(c[1]) == std::string::npos) bad++; continue; }
        const std::string want = c[2] + "\t" + c[3] + "\t" + c[4] + "\t" + c[5], got = liteFacts(b.Get());
        if (want != got) { differ++; Log("BSPCHECK dxbc_lite FAIL %s: Windows [%s], Linux [%s]", c[1].c_str(), want.c_str(), got.c_str()); }
    }
    printf("linux read: %d entries, %d missing (named %d), %d reader differences\n", n, miss, miss - bad, differ);
    const bool fail = n == 0 || miss || differ || bad;
    printf("SHADER CACHE TEST %s\n", fail ? "FAIL" : "PASS");
    if (!plant.empty()) { printf("%s\n", fail && !bad ? "PLANT CAUGHT" : "PLANT MISSED"); return fail && !bad ? 0 : 1; }
    return fail ? 1 : 0;
}
#endif
