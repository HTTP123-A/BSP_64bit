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
// Cache folder: env BSP_SHADER_CACHE_DIR, else <analysis>\shader_cache. One file per key, <key>.dxbc, and index.tsv (key, name, entry,
// target, flags, bytes) for people.
//
// env BSP_SHADER_CACHE (Windows):
//   unset   D3DCompile as before, nothing read or written (the default; the output is the same as before this file).
//   dump    D3DCompile as before, and the blob is written to the cache (if not there yet).
//   verify  D3DCompile as before, and the cache entry must exist and be the same bytes ("BSPCHECK shader_cache FAIL <shader>" if
//           not); the DXBC reader of Linux (dxbc_lite.h) must give what D3DReflect / D3DDisassemble give ("BSPCHECK dxbc_lite FAIL").
//   read    what Linux does: the cache only, no compiler.
// Linux: always "read". A missing entry is an error that names the shader: "SHADER CACHE MISS <name> ...", the call fails (E_FAIL,
// the error blob holds the same text). No fallback.
// Plant (verify): BSP_SHADER_CACHE_PLANT=flip changes one byte of the first entry read; the check must say FAIL.
// Blobs the host reads from files (shaders_sm5\cso, cso_v4, cso_int, overlay .cso) are caches already (keyed by file name); they go
// through bspReadBlob / bspWriteBlob, the same calls on Windows, a file read on Linux.
#include "dxbc_lite.h"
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
        if (g_mode != M_OFF) Log("shader cache: mode %s, folder %s%s", kModeName[g_mode], g_dir.string().c_str(), g_plantFlip ? " (PLANT flip)" : "");
    });
}
static uint64_t key(const void* src, size_t n, const D3D_SHADER_MACRO* defs, const char* entry, const char* target, UINT flags) {
    std::string k = "bspsc1"; k += '\0'; k += target; k += '\0'; k += entry; k += '\0'; k += std::to_string(flags); k += '\0';
    for (const D3D_SHADER_MACRO* d = defs; d && d->Name; d++) { k += d->Name; k += '='; k += d->Definition ? d->Definition : ""; k += '\n'; }
    k += '\0'; k.append((const char*)src, n);
    return fnv(k.data(), k.size());
}
static std::string hex(uint64_t k) { char b[24]; snprintf(b, sizeof b, "%016llx", (unsigned long long)k); return b; }
static fs::path entryPath(uint64_t k) { return g_dir / (hex(k) + ".dxbc"); }
static void setErr(ID3DBlob** err, const std::string& t) {
    if (!err) return; *err = nullptr; ID3DBlob* b = nullptr;
    if (SUCCEEDED(bspCreateBlob(t.size() + 1, &b))) { memcpy(b->GetBufferPointer(), t.c_str(), t.size() + 1); *err = b; }
}
static HRESULT lookup(uint64_t k, const char* name, const char* entry, const char* target, ID3DBlob** out, ID3DBlob** err, bool quiet = false) {
    ID3DBlob* b = nullptr; uint32_t cn = 0;
    if (FAILED(bspReadBlob(entryPath(k), &b)) || !b || (!dxbcl::chunk(b->GetBufferPointer(), b->GetBufferSize(), "SHEX", &cn) && !dxbcl::chunk(b->GetBufferPointer(), b->GetBufferSize(), "SHDR", &cn))) {
        if (b) b->Release();
        const std::string t = std::string("SHADER CACHE MISS ") + (name ? name : "?") + " (entry " + entry + ", " + target + ", key " + hex(k) + "): no valid " +
                              entryPath(k).string() + "; make it on Windows with BSP_SHADER_CACHE=dump";
        { std::lock_guard<std::mutex> l(g_mu); g_misses++; }
        if (!quiet) Log("%s", t.c_str());
        setErr(err, t); return E_FAIL;
    }
    { std::lock_guard<std::mutex> l(g_mu); g_hits++; }
    *out = b; return S_OK;
}
static void report() {
    if (g_mode == M_OFF) return;
    Log("shader cache: mode %s: %u compiled, %u read, %u missing, %u written, %u differing, %u reader differences%s", kModeName[g_mode], g_compiled, g_hits, g_misses, g_dumped,
        g_fails, g_reflectFails, g_mode == M_VERIFY ? (g_fails || g_reflectFails || g_misses ? " -> BSPCHECK shader_cache FAIL" : " -> BSPCHECK shader_cache ok") : "");
}
}  // namespace sc
#ifndef _WIN32
unsigned bspShaderCacheMisses() { return sc::g_misses; }   // replay_linux's verdict
#endif

// D3DCompile through the cache (same arguments as D3DCompile; no include handler is used anywhere in the host)
static HRESULT bspCompile(const void* src, size_t n, const char* name, const D3D_SHADER_MACRO* defs, const char* entry, const char* target, UINT flags,
                          ID3DBlob** out, ID3DBlob** err) {
    sc::init(); *out = nullptr; if (err) *err = nullptr;
    const uint64_t k = sc::key(src, n, defs, entry, target, flags);
    if (sc::g_mode == sc::M_READ) return sc::lookup(k, name, entry, target, out, err);
#ifdef _WIN32
    const HRESULT hr = D3DCompile(src, n, name, defs, nullptr, entry, target, flags, 0, out, err);
    if (sc::g_mode == sc::M_OFF || FAILED(hr) || !*out) return hr;
    std::lock_guard<std::mutex> l(sc::g_mu); sc::g_compiled++;
    const fs::path p = sc::entryPath(k); std::error_code ec;
    if (sc::g_mode == sc::M_DUMP) {
        if (!fs::exists(p, ec)) {
            fs::create_directories(sc::g_dir, ec);
            fs::path tmp = p; tmp += L".tmp" + std::to_wstring(GetCurrentProcessId());
            // runtime-write-ok: BSP_SHADER_CACHE=dump, a Windows dev run that makes the Linux cache (the two writes below)
            if (SUCCEEDED(bspWriteBlob(*out, tmp))) { fs::rename(tmp, p, ec); if (ec) fs::remove(tmp, ec); else sc::g_dumped++; }
            std::ofstream ix(sc::g_dir / "index.tsv", std::ios::app);   // runtime-write-ok: dump mode, as above
            ix << sc::hex(k) << '\t' << (name ? name : "?") << '\t' << entry << '\t' << target << '\t' << flags << '\t' << (*out)->GetBufferSize() << '\n';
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
