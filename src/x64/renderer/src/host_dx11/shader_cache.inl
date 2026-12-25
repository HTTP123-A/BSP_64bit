// shader_cache.inl (linux_native R2, 21.12.2026) - every shader the DX11 host compiles at run time goes through bspCompile(), and every
// question it asks a compiled shader goes through shaderInputs / shaderTexMask / shaderScan. Included by bsp_r4host.cpp after Log, fnv,
// g_analysis and VSIn.
//
// Why: on Linux the host runs on DXVK-native, which has no HLSL compiler (d3dcompiler_47 is Windows only, and the a40 Wine runs showed
// that only Microsoft's compiler gives our shaders as they are, SV_ClipDistance included). So the blobs are made on Windows, by the
// same D3DCompile call with the same arguments, and the Linux build only looks them up.
//
// The key of a compile: FNV-1a 64 of "bspsc1", target, entry point, flags, the defines (name=value), and the source bytes. The file name
// given to D3DCompile is not in the key (it does not change the code); it is what the log names.
// Cache folder: env BSP_SHADER_CACHE_DIR, else <analysis>\shader_cache. One file per key, <key>.dxbc, and index.tsv, one row per key:
//   key, name, entry, target, flags, bytes, blob (FNV-1a 64 of the .dxbc), src (FNV-1a 64 of the source text), defs (name=value;...)
//   bytes 0 = the compiler refuses this source (known on Windows, not drawn there either): no .dxbc, not a miss.
// blob finds a damaged entry; name + entry + target + defs with another src finds a stale one (the source changed, the entry did not).
//
// lxcache 23.12 (Ultra task 4): with a mode set, this cache is the ONLY source of compiled shaders: the .cso files beside the .hlsl (until 24.12 chosen by
// file date) and the user's cache are not read. On Linux the package gives every file the same date, so an old .cso of a shader this tree
// changes (ship gloss, foliage sway) won over the new text; and in a dump run whatever they answered never reached the dump.
// Every key is asked for once; the log has one line for each: "SHADER CACHE HIT <key> <name> ..." or "SHADER CACHE MISS <name> ... <why>"
// (why: no entry / stale / corrupt), the shader and the effect that is lost. Repeats are answered from memory and not logged again.
// tools/shader_cache/shcache.py checks a flight's log, a cache folder and this source; shader_sweep.inl asks for every shader without a flight.
//
// env BSP_SHADER_CACHE (Windows):
//   unset   D3DCompile as before, nothing read or written (the default; the output is the same as before this file).
//   dump    D3DCompile, and the blob is written to the cache; an entry that is there and undamaged is taken instead of compiling again.
//   verify  D3DCompile as before, and the cache entry must exist and be the same bytes ("BSPCHECK shader_cache FAIL <shader>" if
//           not); the DXBC reader of Linux (dxbc_lite.h) must give what D3DReflect / D3DDisassemble give ("BSPCHECK dxbc_lite FAIL").
//   read    what Linux does: the cache only, no compiler.
// Linux: always "read". A missing entry is an error that names the shader: "SHADER CACHE MISS <name> ...", the call fails (E_FAIL,
// the error blob holds the same text). No fallback.
// env BSP_SHADER_NEED=<file>: the keys asked for in this run, as index rows + the answer (hit, miss, compiled, bad), written by report().
// Plant (verify): BSP_SHADER_CACHE_PLANT=flip changes one byte of the first entry read; the check must say FAIL.
// Blobs the host reads from files (shaders_sm5\cso, cso_v4, cso_int, overlay .cso) are caches already (keyed by file name); they go
// through bspReadBlob / bspWriteBlob, the same calls on Windows, a file read on Linux.
#include "dxbc_lite.h"
#include <map>
#include <mutex>

#ifndef _WIN32
// ---- Linux: the few d3dcompiler calls the host makes, without d3dcompiler
struct BspMemBlob final : ID3DBlob {
    std::atomic<ULONG> rc{1}; std::vector<uint8_t> d;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** p) override {
        if (!p) return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == __uuidof(ID3D10Blob)) { *p = this; AddRef(); return S_OK; }
        *p = nullptr; return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++rc; }
    ULONG STDMETHODCALLTYPE Release() override { const ULONG n = --rc; if (!n) delete this; return n; }
    LPVOID STDMETHODCALLTYPE GetBufferPointer() override { return d.data(); }
    SIZE_T STDMETHODCALLTYPE GetBufferSize() override { return d.size(); }
};
static HRESULT bspCreateBlob(size_t n, ID3DBlob** out) { auto* b = new BspMemBlob; b->d.resize(n); *out = b; return S_OK; }
static HRESULT bspReadBlob(const fs::path& p, ID3DBlob** out) {
    *out = nullptr; std::ifstream f(p, std::ios::binary); if (!f) return E_FAIL;
    std::vector<uint8_t> v((std::istreambuf_iterator<char>(f)), {}); if (!f.eof() && f.fail()) return E_FAIL;
    auto* b = new BspMemBlob; b->d = std::move(v); *out = b; return S_OK;
}
#else
static HRESULT bspCreateBlob(size_t n, ID3DBlob** out) { return D3DCreateBlob(n, out); }
static HRESULT bspReadBlob(const fs::path& p, ID3DBlob** out) { return D3DReadFileToBlob(p.c_str(), out); }
#endif
static HRESULT bspWriteBlob(ID3DBlob* b, const fs::path& p) {   // runtime-write-ok: the write call itself; callers pass the path (tools/checks/runtime_writes.py)
#ifdef _WIN32
    return D3DWriteBlobToFile(b, p.c_str(), TRUE);   // runtime-write-ok: body of bspWriteBlob
#else
    std::ofstream f(p, std::ios::binary | std::ios::trunc); if (!f) return E_FAIL;   // runtime-write-ok: body of bspWriteBlob
    f.write((const char*)b->GetBufferPointer(), (std::streamsize)b->GetBufferSize()); return f.good() ? S_OK : E_FAIL;
#endif
}

namespace sc {
enum Mode { M_OFF, M_DUMP, M_VERIFY, M_READ };
static std::once_flag g_once; static int g_mode = M_OFF; static bool g_plantFlip; static fs::path g_dir;
static std::mutex g_mu; static unsigned g_compiled, g_hits, g_misses, g_dumped, g_fails, g_reflectFails;
static const char* kModeName[] = {"off", "dump", "verify", "read"};
struct Row { std::string name, entry, target, defs; unsigned flags = 0; size_t bytes = 0; uint64_t blob = 0, src = 0; bool hashed = false; };
struct Asked { Row r; const char* answer = ""; };
// ng2_hitch 25/12: texts of the host itself, compiled ahead on the shader threads (t_keep) and taken by the pass that asks for the same key (M_OFF only: Windows)
static std::map<uint64_t, ComPtr<ID3DBlob>> g_ahead; static thread_local bool t_keep; static std::atomic<unsigned> g_compiles; static std::atomic<long long> g_compileQ;   // g_ahead under g_mu
static std::map<uint64_t, Row> g_index; static std::map<uint64_t, Asked> g_asked; static bool g_oldIndex;   // both under g_mu
static std::string hex(uint64_t k) { char b[24]; snprintf(b, sizeof b, "%016llx", (unsigned long long)k); return b; }
static std::string rowText(uint64_t k, const Row& r) {
    return hex(k) + '\t' + r.name + '\t' + r.entry + '\t' + r.target + '\t' + std::to_string(r.flags) + '\t' + std::to_string(r.bytes) + '\t' + hex(r.blob) + '\t' + hex(r.src) + '\t' + r.defs;
}
static const char* kHead = "# shader cache index 2: key, name, entry, target, flags, bytes, blob, src, defs (shader_cache.inl)\n";
static void loadIndex() {
    std::ifstream f(g_dir / "index.tsv", std::ios::binary); std::string l;
    while (std::getline(f, l)) {
        if (!l.empty() && l.back() == '\r') l.pop_back();
        if (l.empty() || l[0] == '#') continue;
        std::vector<std::string> c; for (size_t a = 0;;) { const size_t e = l.find('\t', a); c.push_back(l.substr(a, e == std::string::npos ? e : e - a)); if (e == std::string::npos) break; a = e + 1; }
        if (c.size() < 6) continue;
        Row r; r.name = c[1]; r.entry = c[2]; r.target = c[3]; r.flags = (unsigned)strtoul(c[4].c_str(), nullptr, 10); r.bytes = (size_t)strtoull(c[5].c_str(), nullptr, 10);
        if (c.size() >= 8) { r.blob = strtoull(c[6].c_str(), nullptr, 16); r.src = strtoull(c[7].c_str(), nullptr, 16); r.hashed = true; if (c.size() > 8) r.defs = c[8]; } else g_oldIndex = true;
        g_index[strtoull(c[0].c_str(), nullptr, 16)] = std::move(r);
    }
}
// what the player loses without the shader (log and checks)
static const char* effectOf(const std::string& n) {
    auto has = [&](const char* t) { return n.find(t) != std::string::npos; };
    if (n == "flags") return "GPU flags"; if (n == "sun") return "sun glare and light shafts"; if (n == "thin_gs" || has("|thin")) return "thin wires, railings and masts";
    if (has("|wake")) return "ship wake height on the sea"; if (has(".vso|")) return "foliage (integer vertex inputs)"; if (n == "ui_layer") return "2D layer (profile screen)";
    if (n.rfind("r7post_", 0) == 0) return "native post chain"; if (n == "fxaa") return "FXAA"; if (n == "upscale") return "render scale (FSR 1 / sharpen)";
    if (n == "blit") return "the final picture"; if (n.rfind("white_rect_guard", 0) == 0) return "white-rectangle guard"; if (has(".pso") || has(".vso")) return "every draw of this game shader";
    return "a host effect";
}
static void init() {
    std::call_once(g_once, [] {
        const char* m = getenv("BSP_SHADER_CACHE"); const std::string s = m ? m : "";
#ifdef _WIN32
        g_mode = s == "dump" ? M_DUMP : s == "verify" ? M_VERIFY : s == "read" ? M_READ : M_OFF;
#else
        g_mode = M_READ;   // no compiler here
        if (!s.empty() && s != "read") Log("shader cache: BSP_SHADER_CACHE=%s ignored: Linux has no shader compiler, the cache is read only", s.c_str());
#endif
        const char* d = getenv("BSP_SHADER_CACHE_DIR");
        g_dir = d && *d ? fs::path(d) : g_analysis / "shader_cache";
        const char* pl = getenv("BSP_SHADER_CACHE_PLANT"); g_plantFlip = pl && !strcmp(pl, "flip");
        if (g_mode != M_OFF) loadIndex();
        if (g_mode != M_OFF) Log("shader cache: mode %s, folder %s%s", kModeName[g_mode], g_dir.string().c_str(), g_plantFlip ? " (PLANT flip)" : "");
        if (g_mode != M_OFF) Log("shader cache: %zu rows in index.tsv%s", g_index.size(), g_oldIndex ? " (OLD index without hashes: damaged and stale entries cannot be told)" : "");
    });
}
static uint64_t key(const void* src, size_t n, const D3D_SHADER_MACRO* defs, const char* entry, const char* target, UINT flags) {
    std::string k = "bspsc1"; k += '\0'; k += target; k += '\0'; k += entry; k += '\0'; k += std::to_string(flags); k += '\0';
    for (const D3D_SHADER_MACRO* d = defs; d && d->Name; d++) { k += d->Name; k += '='; k += d->Definition ? d->Definition : ""; k += '\n'; }
    k += '\0'; k.append((const char*)src, n);
    return fnv(k.data(), k.size());
}
static std::string defsText(const D3D_SHADER_MACRO* defs) { std::string t; for (; defs && defs->Name; defs++) { if (!t.empty()) t += ';'; t += defs->Name; t += '='; t += defs->Definition ? defs->Definition : ""; } return t; }
static fs::path entryPath(uint64_t k) { return g_dir / (hex(k) + ".dxbc"); }
static void setErr(ID3DBlob** err, const std::string& t) {
    if (!err) return; *err = nullptr; ID3DBlob* b = nullptr;
    if (SUCCEEDED(bspCreateBlob(t.size() + 1, &b))) { memcpy(b->GetBufferPointer(), t.c_str(), t.size() + 1); *err = b; }
}
// an undamaged blob of this key, or null and why not
static ID3DBlob* entryBlob(uint64_t k, std::string& why) {
    ID3DBlob* b = nullptr; uint32_t cn = 0;
    if (FAILED(bspReadBlob(entryPath(k), &b)) || !b) { why = "no entry"; return nullptr; }
    const void* p = b->GetBufferPointer(); const size_t n = b->GetBufferSize();
    std::lock_guard<std::mutex> l(g_mu); auto it = g_index.find(k);
    if (!dxbcl::chunk(p, n, "SHEX", &cn) && !dxbcl::chunk(p, n, "SHDR", &cn)) why = "corrupt: not a whole DXBC file";
    else if (it == g_index.end()) why = "corrupt: a file without a row in index.tsv";
    else if (it->second.bytes != n || (it->second.hashed && it->second.blob != fnv(p, n))) why = "corrupt: not the bytes index.tsv names";
    else return b;
    b->Release(); return nullptr;
}
static HRESULT lookup(uint64_t k, const Row& r, ID3DBlob** out, ID3DBlob** err) {
    bool first; const char* before = "";
    { std::lock_guard<std::mutex> l(g_mu); auto in = g_asked.emplace(k, Asked{r, ""}); first = in.second; before = in.first->second.answer;
      auto it = g_index.find(k); if (it != g_index.end() && !it->second.bytes) { in.first->second.answer = "bad"; setErr(err, "the compiler refuses " + r.name + " (known on Windows)"); if (first) Log("SHADER CACHE BAD  %s %s (entry %s, %s): does not compile on Windows either", hex(k).c_str(), r.name.c_str(), r.entry.c_str(), r.target.c_str()); return E_FAIL; } }
    std::string why;
    if (!strcmp(before, "miss")) { setErr(err, "SHADER CACHE MISS " + r.name + " (again)"); return E_FAIL; }   // loud once, not once a frame
    if (ID3DBlob* b = entryBlob(k, why)) {
        { std::lock_guard<std::mutex> l(g_mu); Asked& a = g_asked[k]; a.answer = "hit"; a.r.bytes = b->GetBufferSize(); a.r.blob = g_index[k].blob; if (first) g_hits++; }
        if (first) Log("SHADER CACHE HIT %s %s (entry %s, %s)", hex(k).c_str(), r.name.c_str(), r.entry.c_str(), r.target.c_str());
        *out = b; return S_OK;
    }
    { std::lock_guard<std::mutex> l(g_mu); g_asked[k].answer = "miss"; g_misses++;
      if (why == "no entry") for (auto& x : g_index) if (x.second.hashed && x.second.src != r.src && x.second.name == r.name && x.second.entry == r.entry && x.second.target == r.target && x.second.defs == r.defs) {
          why = "stale: the cache has this shader from another source (key " + hex(x.first) + ")"; break; } }
    const std::string t = "SHADER CACHE MISS " + r.name + " (entry " + r.entry + ", " + r.target + ", key " + hex(k) + "): " + why + "; LOST: " + effectOf(r.name) + "; " + entryPath(k).string() + "; make it on Windows (tools/shader_cache/README.md)";
    Log("%s", t.c_str());
#ifndef _WIN32
    fprintf(stderr, "%s\n", t.c_str());   // the player's terminal and the boot log too
#endif
    setErr(err, t); return E_FAIL;
}
static void writeNeed() {
    const char* p = getenv("BSP_SHADER_NEED"); if (!p || !*p) return;
    std::ofstream f(fs::path(p), std::ios::binary | std::ios::trunc);   // runtime-write-ok: BSP_SHADER_NEED, a check run (shader_sweep.inl, shcache.py)
    f << "# shaders asked for: key, name, entry, target, flags, bytes, blob, src, defs, answer\n";
    std::lock_guard<std::mutex> l(g_mu); for (auto& a : g_asked) f << rowText(a.first, a.second.r) << '\t' << a.second.answer << '\n';
}
static void report() {
    if (g_mode == M_OFF) return;
    writeNeed();
    Log("shader cache: %zu different shaders asked for", g_asked.size());
    Log("shader cache: mode %s: %u compiled, %u read, %u missing, %u written, %u differing, %u reader differences%s", kModeName[g_mode], g_compiled, g_hits, g_misses, g_dumped,
        g_fails, g_reflectFails, g_mode == M_READ ? (g_misses || !g_hits ? " -> BSPCHECK shader_cache FAIL" : " -> BSPCHECK shader_cache ok") : g_mode == M_VERIFY ? (g_fails || g_reflectFails || g_misses ? " -> BSPCHECK shader_cache FAIL" : " -> BSPCHECK shader_cache ok") : "");
}
}  // namespace sc
#ifndef _WIN32
unsigned bspShaderCacheMisses() { return sc::g_misses; }   // replay_linux's verdict
#endif
static bool scOnly() { sc::init(); return sc::g_mode != sc::M_OFF; }   // the cache is the only source: no .cso by date, no user cache

// D3DCompile through the cache (same arguments as D3DCompile; no include handler is used anywhere in the host)
static HRESULT bspCompile(const void* src, size_t n, const char* name, const D3D_SHADER_MACRO* defs, const char* entry, const char* target, UINT flags,
                          ID3DBlob** out, ID3DBlob** err) {
    sc::init(); *out = nullptr; if (err) *err = nullptr;
    if (sc::g_mode == sc::M_OFF) {
#ifdef _WIN32
        const uint64_t ka = sc::key(src, n, defs, entry, target, flags);
        { std::lock_guard<std::mutex> l(sc::g_mu); auto it = sc::g_ahead.find(ka); if (it != sc::g_ahead.end()) { *out = it->second.Get(); (*out)->AddRef(); return S_OK; } }
        LARGE_INTEGER q0, q1; QueryPerformanceCounter(&q0); const HRESULT hr = D3DCompile(src, n, name, defs, nullptr, entry, target, flags, 0, out, err); QueryPerformanceCounter(&q1);
        sc::g_compileQ += q1.QuadPart - q0.QuadPart; sc::g_compiles++;
        if (sc::t_keep && SUCCEEDED(hr) && *out) { std::lock_guard<std::mutex> l(sc::g_mu); sc::g_ahead[ka] = *out; }
        return hr;
#endif
    }
    const uint64_t k = sc::key(src, n, defs, entry, target, flags);
    sc::Row row; row.name = name ? name : "?"; row.entry = entry; row.target = target; row.flags = flags; row.defs = sc::defsText(defs); row.src = fnv(src, n); row.hashed = true;
    if (sc::g_mode == sc::M_READ) return sc::lookup(k, row, out, err);
#ifdef _WIN32
    if (sc::g_mode == sc::M_DUMP) {   // an undamaged entry of this very text: the same bytes the compiler would give
        std::string why; bool bad = false; { std::lock_guard<std::mutex> l(sc::g_mu); auto it = sc::g_index.find(k); bad = it != sc::g_index.end() && !it->second.bytes; }
        if (bad) { { std::lock_guard<std::mutex> l(sc::g_mu); sc::g_asked.emplace(k, sc::Asked{row, "bad"}); } sc::setErr(err, "the compiler refuses " + row.name + " (index.tsv)"); return E_FAIL; }
        if (ID3DBlob* b = sc::entryBlob(k, why)) { std::lock_guard<std::mutex> l(sc::g_mu); sc::g_hits++; row.bytes = b->GetBufferSize(); row.blob = sc::g_index[k].blob; sc::g_asked.emplace(k, sc::Asked{row, "hit"}); *out = b; return S_OK; }
    }
    const HRESULT hr = D3DCompile(src, n, name, defs, nullptr, entry, target, flags, 0, out, err);
    std::lock_guard<std::mutex> l(sc::g_mu); const bool good = SUCCEEDED(hr) && *out; if (good) sc::g_compiled++;
    if (good) { row.bytes = (*out)->GetBufferSize(); row.blob = fnv((*out)->GetBufferPointer(), row.bytes); }
    sc::g_asked.emplace(k, sc::Asked{row, good ? "compiled" : "bad"});
    if (!good && sc::g_mode != sc::M_DUMP) return hr;
    const fs::path p = sc::entryPath(k); std::error_code ec;
    if (sc::g_mode == sc::M_DUMP) {
        fs::create_directories(sc::g_dir, ec);
        fs::path tmp = p; tmp += L".tmp" + std::to_wstring(GetCurrentProcessId());
        // runtime-write-ok: BSP_SHADER_CACHE=dump, a Windows dev run that makes the Linux cache (the two writes below)
        if (good && SUCCEEDED(bspWriteBlob(*out, tmp))) { fs::rename(tmp, p, ec); if (ec) fs::remove(tmp, ec); else sc::g_dumped++; }
        auto it = sc::g_index.find(k);
        if (it == sc::g_index.end() || sc::rowText(k, it->second) != sc::rowText(k, row)) {   // a later row of a key replaces an earlier one
            const bool empty = !fs::exists(sc::g_dir / "index.tsv", ec);
            std::ofstream ix(sc::g_dir / "index.tsv", std::ios::app | std::ios::binary);   // runtime-write-ok: dump mode, as above
            if (empty) ix << sc::kHead;
            ix << sc::rowText(k, row) << '\n'; sc::g_index[k] = row;
        }
    } else if (sc::g_mode == sc::M_VERIFY) {
        ComPtr<ID3DBlob> c;
        if (FAILED(bspReadBlob(p, &c)) || !c) { sc::g_misses++; Log("BSPCHECK shader_cache FAIL %s (entry %s, %s): no entry %s", name ? name : "?", entry, target, p.string().c_str()); }
        else {
            if (sc::g_plantFlip && c->GetBufferSize() > 64) { ((uint8_t*)c->GetBufferPointer())[c->GetBufferSize() / 2] ^= 0x40; sc::g_plantFlip = false; }
            if (c->GetBufferSize() != (*out)->GetBufferSize() || memcmp(c->GetBufferPointer(), (*out)->GetBufferPointer(), c->GetBufferSize())) {
                sc::g_fails++; Log("BSPCHECK shader_cache FAIL %s (entry %s, %s): the cached blob (%zu bytes) is not what D3DCompile gives (%zu bytes)", name ? name : "?", entry, target,
                                   (size_t)c->GetBufferSize(), (size_t)(*out)->GetBufferSize());
            } else sc::g_hits++;
        }
    }
    return hr;
#else
    return E_FAIL;
#endif
}

// ---- what the host asks a compiled shader
// input signature of a vertex shader (inputs layout); false = the shader cannot be read
static bool shaderInputs(ID3DBlob* b, std::vector<VSIn>& out, const std::string& name) {
    sc::init();
#ifdef _WIN32
    ComPtr<ID3D11ShaderReflection> rf;
    if (FAILED(D3DReflect(b->GetBufferPointer(), b->GetBufferSize(), IID_PPV_ARGS(&rf)))) return false;
    D3D11_SHADER_DESC sd; rf->GetDesc(&sd);
    const size_t first = out.size();
    for (UINT i = 0; i < sd.InputParameters; i++) { D3D11_SIGNATURE_PARAMETER_DESC p; rf->GetInputParameterDesc(i, &p); out.push_back({p.SemanticName, (int)p.SemanticIndex}); }
    if (sc::g_mode == sc::M_VERIFY) {
        std::vector<dxbcl::In> l; bool same = dxbcl::inputs(b->GetBufferPointer(), b->GetBufferSize(), l) && l.size() == out.size() - first;
        for (size_t i = 0; same && i < l.size(); i++) same = l[i].sem == out[first + i].sem && l[i].idx == out[first + i].idx;
        if (!same) { std::lock_guard<std::mutex> g(sc::g_mu); sc::g_reflectFails++; Log("BSPCHECK dxbc_lite FAIL %s: input signature differs from D3DReflect", name.c_str()); }
    }
    return true;
#else
    std::vector<dxbcl::In> l;
    if (!dxbcl::inputs(b->GetBufferPointer(), b->GetBufferSize(), l)) { Log("dxbc_lite: %s has no readable input signature", name.c_str()); return false; }
    for (auto& x : l) out.push_back({x.sem, x.idx});
    return true;
#endif
}
// texture registers a shader samples (bit n = t<n>); 0xFFFFFFFF = unknown
static uint32_t shaderTexMask(ID3DBlob* b, const std::string& name) {
    sc::init(); uint32_t mask = 0xFFFFFFFFu;
#ifdef _WIN32
    ComPtr<ID3D11ShaderReflection> rf;
    if (SUCCEEDED(D3DReflect(b->GetBufferPointer(), b->GetBufferSize(), IID_PPV_ARGS(&rf)))) {
        D3D11_SHADER_DESC d{}; rf->GetDesc(&d); mask = 0;
        for (UINT i = 0; i < d.BoundResources; i++) {
            D3D11_SHADER_INPUT_BIND_DESC bd{}; if (FAILED(rf->GetResourceBindingDesc(i, &bd)) || bd.Type != D3D_SIT_TEXTURE) continue;
            for (UINT k = 0; k < std::max(1u, bd.BindCount); k++) if (bd.BindPoint + k < 32) mask |= 1u << (bd.BindPoint + k);
        }
        uint32_t l = 0;
        if (sc::g_mode == sc::M_VERIFY && (!dxbcl::texMask(b->GetBufferPointer(), b->GetBufferSize(), l) || l != mask)) {
            std::lock_guard<std::mutex> g(sc::g_mu); sc::g_reflectFails++; Log("BSPCHECK dxbc_lite FAIL %s: texture mask %08x, D3DReflect %08x", name.c_str(), l, mask);
        }
    }
#else
    uint32_t l = 0; if (dxbcl::texMask(b->GetBufferPointer(), b->GetBufferSize(), l)) mask = l;
#endif
    return mask;
}
// per-sample shading and discard in a pixel shader; false = cannot tell
static bool shaderScan(const void* bc, size_t n, bool& perSample, bool& discard, const char* name) {
    sc::init();
#ifdef _WIN32
    ComPtr<ID3DBlob> dis; if (FAILED(D3DDisassemble(bc, n, 0, nullptr, &dis)) || !dis) return false;
    const std::string t((const char*)dis->GetBufferPointer(), dis->GetBufferSize());
    perSample = t.find("SV_SampleIndex") != std::string::npos || t.find("linear sample") != std::string::npos || t.find("constant sample") != std::string::npos;
    discard = t.find("discard") != std::string::npos;
    if (sc::g_mode == sc::M_VERIFY) {
        const dxbcl::Scan s = dxbcl::scan(bc, n);
        if (!s.ok || s.perSample != perSample || s.discard != discard) {
            std::lock_guard<std::mutex> g(sc::g_mu); sc::g_reflectFails++;
            Log("BSPCHECK dxbc_lite FAIL %s: per-sample %d discard %d, D3DDisassemble %d %d", name, (int)s.perSample, (int)s.discard, (int)perSample, (int)discard);
        }
    }
    return true;
#else
    const dxbcl::Scan s = dxbcl::scan(bc, n); if (!s.ok) return false;
    perSample = s.perSample; discard = s.discard; return true;
#endif
}
