// bsp_r4host.cpp (2026-12-07, MIGRATE_MAP 6.7 R4) - 64-bit Direct3D 11 "shadow" renderer for Battlestations Pacific.
// Started by bsp_ultra.dll ([r4] enabled=1) with --pid <game pid>. Reads the D3D9 call stream that the DLL records in
// shared memory (MOD\native\src\shared\r4_ipc.h) and replays it with the SM5 translations of the game's own shaders
// (MOD\analysis\shaders_sm5, R3). All GPU objects live here; the game process holds none of them.
//   bsp_r4host.exe --pid N [--analysis DIR]     normal use (window "BSP R4 shadow"; S = save PNG, F = stats)
//   bsp_r4host.exe --precompile [--analysis DIR] fill shaders_sm5\cso\ for all 1628 shaders (avoids hitches later)
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../../../d3d9/frame_counts.h"
#include "../../../runtime/async_log.h"   // the log goes through a ring in memory; its own thread writes
#include "../../../d3d9/upload_box.h"
#include <d3d11_4.h>   // ID3D11Fence (foamTileRead)
#include <d3d11_1.h>
#include <dxgi1_6.h>   // IDXGIFactory6::EnumAdapterByGpuPreference (hostPickAdapter)
#include <d3d9types.h>
#include <d3dcompiler.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cstdarg>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <deque>
#include <unordered_map>
#include <set>
#include <memory>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <atomic>
#include <algorithm>
#include <array>
#include <regex>
#include <share.h>
#include <compressapi.h>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <system_error>
#include <thread>
#include "shot_file.h"    // the screenshot key (branch shotkey 23.12): folder, name, write
#include "shot_toast.h"   // its "Screenshot saved" note
#include "shared/r4_ipc.h"
#include "shared/ocean_snap_ipc.h"   // ocean64_1412 B3 stage 9 (CHUA THU): ocean height snapshots for the 32-bit DLL
#include "shared/r7_ipc.h"   // R7.2 engine-level draw records (sprint B1)
#include "shared/r7g_ipc.h"  // B2 render passes (09/12): engine group ops terrain / weather / GUI / post
#include "shared/r7s_dec.h"   // R7.3 compact engine draws (B1, 09/12): SOP_* -> D3D9 records
#include "bsp_ocean_host.h"   // R9/V5 ocean (ocean-64): spectrum + pack of the height texture, x64 /MT
#ifndef BSP_R4_LIB   // the in-process lib (N3): the exe that links it also links bspocean_s.lib (native64 does)
#pragma comment(lib, "bspocean_s.lib")
#endif
#include "ocean_v5/v5_ocean_ps.h"   // V5 ocean pass: PS_OceanV5 + CS_SurfaceV5 bytecode (fxc in build.ps1, ocean_v5\ocean_v5_game.hlsl)
#include "ocean_v5/v5_ocean_cs.h"
#include "ocean_v5/v5_hash_cs.h"   // oceanopt 19/12: CS_HashLattice (hash lattice table of the sea PS, t11)
#include "ocean_v5/v5_ocean_noat_ps.h"        // oceanopt 19/12: PS_OceanV5 / wake variant without the alpha-test discard (V5_ATEST=0): early Z
#include "ocean_v5/v5_ocean_wake_noat_ps.h"
#include "ocean_v5/v5_ocean_wake_ps.h"   // ship wake S1: PS_OceanV5 with V5_WAKE=1 (g_psOceanV5Wake), bound only with ocean_v5_wake=1 and ships
#include "bsp_r4host_look_sea.inl"   // lookrender 23/12: ocean_v5_look 0 / 1 / 2 -> the PS_OceanV5 blobs (Off = the four above)
#include "ship_wake_packet.h"   // ship wake S0: OP_SHIP_WAKE from clean\own\fx\ship_wake.cpp
#include "sea_scene_packet.h"   // J3: OP_SEA_SCENE (the mission's scene for the sea colours) from clean\own\fx\ship_wake.cpp
#include "ocean_v5/sea_presets_src.h"   // J3: g_seaPresetsSrc = ocean_v5/sea_presets.tsv as text (renderer/build.py)
#include "splash_foam_packet.h"   // V6 22/12: OP_SPLASH_FOAM from clean\own\fx\splash_foam.cpp (splash foam seeds of the wake foam history)
#include "hull_decal_packet.h"   // hull damage decals: OP_HULL_DECALS from clean\own\fx\hull_decals.cpp
#include "night_light_packet.h"   // night lights 22/12: OP_NIGHT_LIGHT from clean\own\fx\night_light.cpp (star shells, searchlights)
#include "shared/r4_vini.h"   // L 10/12: [v] host keys + [r7] modes, shared with native64 (DX11 item 11)
#include "shared/particle_packet.h"   // particles64_1412
#include "fp_host_core.h"
#include "msaa_use.h"   // lxmsaa 23/12: samples really used + the reason when the menu asked something else (Video menu word 34)
#include "temporal/temporal_core.h"   // taa 22/12: upscaler words, availability, jitter, matrices, object tracker (header only)   // parallel_frame_1312: frame packet core (Shader::fpRead below; the rest in bsp_r4host_fp.inl)
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "cabinet.lib")
// L 10/12 (DX11 OK, option A): next to bsp_hybrid.exe the folder holds the community DXVK dxgi.dll; d3d11.dll would load it
// (the exe folder is searched first). d3d11 + d3dcompiler are delay-loaded and main() first limits DLL loading to System32
// (no LOAD_LIBRARY_SEARCH_APPLICATION_DIR: that flag brings the exe-folder dxgi.dll back). Checked after the device: dxgi=<path>.
#ifndef BSP_R4_LIB
#pragma comment(lib, "delayimp.lib")   // /DELAYLOAD:d3d11.dll /DELAYLOAD:D3DCOMPILER_47.dll are on the link line (tools\steps.ps1)
#endif

using Microsoft::WRL::ComPtr;
namespace fs = std::filesystem;
using namespace r4;

// ------------------------------------------------------------------ log
static FILE* g_logf; static uint32_t g_logTo;                              // the open file; its bit in async_log.h
static void logOpen(FILE* f) { g_logf = f; g_logTo = x32::alog::add_file(f, "renderer log", x32::alog::CrLf); }
static void Log(const char* f, ...) {
    char b[2048]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a);
    SYSTEMTIME t; GetLocalTime(&t); static const uint32_t out = x32::alog::console();
    x32::alog::print(g_logTo | out, "[%02d:%02d:%02d.%03d] %s", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, b);
}
static std::map<std::string, int> g_once; static std::mutex g_onceMu;   // also from the threads that make the shaders (shader_prewarm.inl)
static int onceCount(const std::string& key) { std::lock_guard<std::mutex> l(g_onceMu); return g_once[key]++; }
#define WARN_ONCE(key, ...) do { if (onceCount(key) == 0) Log(__VA_ARGS__); } while (0)
static thread_local fs::path t_textOf; static thread_local std::string t_text; static thread_local bool t_keepText;   // makeAll: one shader asks for its text up to 5 times, and on Windows each open costs milliseconds
static std::string readText(const fs::path& p) { if (t_keepText) { if (t_textOf != p) { t_keepText = false; t_text = readText(p); t_textOf = p; t_keepText = true; } return t_text; } std::ifstream f(p, std::ios::binary); std::stringstream s; s << f.rdbuf(); return s.str(); }
static std::vector<uint8_t> readBin(const fs::path& p) { std::ifstream f(p, std::ios::binary); return std::vector<uint8_t>((std::istreambuf_iterator<char>(f)), {}); }
static uint64_t fnv(const void* p, size_t n) { uint64_t h = 1469598103934665603ull; auto* b = (const uint8_t*)p; for (size_t i = 0; i < n; i++) { h ^= b[i]; h *= 1099511628211ull; } return h; }

#ifndef BSP_DEV_ANALYSIS
#define BSP_DEV_ANALYSIS L""   // developer folder (config/paths.json dev_analysis); empty = only <game>\analysis is used
#endif
static fs::path g_analysis = BSP_DEV_ANALYSIS;
static const char* g_analysisFrom = "default (dev path)";
// L 10/12 (DX11 OK, same order as native64 n3::AnalysisDir): --analysis DIR > env BSP_ANALYSIS > <exe dir>\analysis or
// <exe dir>\..\analysis (must hold shaders_bin\index.csv) > the dev path above. A frozen releases\<stamp>\ or migrate\r4host
// build has neither folder, so it keeps the dev path as before. out\game gets <game>\analysis from a hybrid data layer.
static void pickAnalysisDir(const fs::path& exeFolder, bool fromArg) {
    if (fromArg) { g_analysisFrom = "--analysis"; return; }
    std::error_code ec;
    if (const wchar_t* a = _wgetenv(L"BSP_ANALYSIS"); a && *a) { g_analysis = a; g_analysisFrom = "env BSP_ANALYSIS"; return; }
    for (const fs::path& c : {exeFolder / L"analysis", exeFolder.parent_path() / L"analysis"})
        if (fs::exists(c / L"shaders_bin" / L"index.csv", ec)) { g_analysis = c.lexically_normal(); g_analysisFrom = "exe folder"; return; }
}
// Where the host WRITES (DX11 review 10/12): r4_dump, r5trace, whiterect, r4_unknown_shaders, and r4_probe.txt (tools write it).
// env BSP_ANALYSIS_OUT > the dev MOD\analysis if that folder exists (trace_bench, n3_ref_trace, claude3 look there) > g_analysis.
// Every other read (shaders, overlays, textures_hd) stays on g_analysis.
// B20.9: shader blobs the host compiles while the game runs (cso_v4 / cso misses, cso_int variants, cso_thin) are written to the USER's
// cache, never under g_analysis: in an installed package that folder is the package's own (Linux: the next start's self-test refused
// "in the folder but not in the manifest"; Windows: Program Files may be read-only). Reads look in the package first, then here.
// env BSP_RUNTIME_CACHE > %LOCALAPPDATA%\BSP\shader_cache (Linux: $XDG_CACHE_HOME/bsp/shader_cache or ~/.cache/bsp/shader_cache).
// Check: tools/checks/runtime_writes.py (every blob write of the host takes its path from userCache; plant: a write under g_analysis).
static const fs::path& userCacheDir() {
    static const fs::path d = [] {
        if (const char* e = getenv("BSP_RUNTIME_CACHE"); e && *e) return fs::path(e);
#ifdef _WIN32
        if (const wchar_t* a = _wgetenv(L"LOCALAPPDATA"); a && *a) return fs::path(a) / L"BSP" / L"shader_cache";
#else
        if (const char* x = getenv("XDG_CACHE_HOME"); x && *x) return fs::path(x) / "bsp" / "shader_cache";
        if (const char* h = getenv("HOME"); h && *h) return fs::path(h) / ".cache" / "bsp" / "shader_cache";
#endif
        std::error_code ec; return fs::temp_directory_path(ec) / "bsp_shader_cache";
    }();
    return d;
}
// fix2010 (23.12, review_b2010 item 11): the user's blobs were keyed by file name and the .hlsl's date only, so after an update that changed the
// host's own patches (patchAlphaTest, the airfield coverage line, thin AA, variants) the old blobs were used on. Now they live in a folder of this
// program: t_<size>_<date> of the running binary (any new build = a new folder). blobkeys 24.12: every blob is named by the text it was made from
// (compileByText), so the folder of the build before is taken over: after an update only changed shaders are compiled. b_ = blobs by name and date: removed.
static const fs::path& userCacheBuildDir() {
    static const fs::path d = [] {
        std::error_code ec;
#ifdef _WIN32
        wchar_t self[32768]; const DWORD n = GetModuleFileNameW(nullptr, self, 32768); const fs::path exe = n ? fs::path(std::wstring(self, n)) : fs::path();
#else
        const fs::path exe = fs::read_symlink("/proc/self/exe", ec);
#endif
        const auto size = exe.empty() ? 0ull : static_cast<unsigned long long>(fs::file_size(exe, ec));
        const auto when = exe.empty() ? 0ll : static_cast<long long>(fs::last_write_time(exe, ec).time_since_epoch().count());
        char id[64]; std::snprintf(id, sizeof id, "t_%llx_%llx", size, static_cast<unsigned long long>(when));
        const fs::path mine = userCacheDir() / id;
        std::vector<fs::path> others;
        for (fs::directory_iterator it(userCacheDir(), ec), end; !ec && it != end; it.increment(ec)) {
            const std::string f = it->path().filename().string(); std::error_code e2;
            if ((f.rfind("b_", 0) == 0 || f.rfind("t_", 0) == 0) && f != id && it->is_directory(e2)) others.push_back(it->path());
        }
        for (const fs::path& o : others) { std::error_code e2; if (o.filename().string()[0] == 't' && !fs::exists(mine, e2)) fs::rename(o, mine, e2); else fs::remove_all(o, e2); }
        ec.clear();
        return mine;
    }();
    return d;
}
static fs::path userCache(const fs::path& shipped) {   // <analysis>/shaders_sm5/cso_thin/x.cso -> <user cache>/b_<build>/shaders_sm5/cso_thin/x.cso
    fs::path rel = shipped.lexically_relative(g_analysis);
    if (rel.empty() || *rel.begin() == "..") rel = shipped.filename();
    return userCacheBuildDir() / rel;
}
static fs::path g_out;
static const char* g_outFrom = "analysis dir";
static void pickOutDir() {
    std::error_code ec;
    if (const wchar_t* a = _wgetenv(L"BSP_ANALYSIS_OUT"); a && *a) { g_out = a; g_outFrom = "env BSP_ANALYSIS_OUT"; return; }
    const fs::path dev = BSP_DEV_ANALYSIS;
    if (fs::is_directory(dev, ec)) { g_out = dev; g_outFrom = "dev path"; return; }
    g_out = userCacheDir().parent_path() / "out"; g_outFrom = "user folder (B20.9: never the package's analysis dir)";
}
static ComPtr<ID3D11Device> dev;
static ComPtr<ID3D11DeviceContext> ctx;

// ------------------------------------------------------------------ shaders
struct VSIn { std::string sem; int idx; };
struct Shader {
    uint32_t stage = 0; std::string name; bool tried = false, ok = false; uint8_t pass = 0; uint32_t top = 256;   // pass: GPU profile bucket (passes.tsv); top: constants 0 .. top-1 are all it reads (multiple of 16)
    uint8_t prof = 254;   // gpuprof group of a pixel shader (gpu_detail.inl profGroup), 254 = not decided yet
    uint8_t flagRole = 255;   // vflag: bsp_r4host_flags.inl flagsh::roleOf (255 = not decided yet)
    uint8_t smoke = 255;   // look_smoke: 1 = a patched smoke PS (gets cbuffer b6, bsp_r4host_look_smoke.inl), 0 = not, 255 = not decided yet
    uint8_t v5 = 0;   // V5 ocean pass (ocean_v5=1): 1 = ocean PS replaced by PS_OceanV5, 2 = oceanheightmapgen PS (wave tile + scales)
    ComPtr<ID3D11VertexShader> vs; ComPtr<ID3D11PixelShader> ps; ComPtr<ID3DBlob> blob;
    std::vector<VSIn> inputs; uint32_t cmpMask = 0;   // PS/VS registers declared SamplerComparisonState
    fph::ShaderRead fpRead;   // frame packet: constant registers / samplers the DX9 bytecode reads (fph::ScanShaderReads)
    std::map<std::string, std::pair<ComPtr<ID3D11VertexShader>, ComPtr<ID3DBlob>>> intVariants;
    bool thinCov = false, thinAny = false; uint8_t thinVsOk = 0; std::map<std::string, ComPtr<ID3D11VertexShader>> thinVs; std::vector<ID3D11VertexShader*> thinPlace;   // thinaa: PS reads the wire coverage (t7); VS of a thin family (1 yes, 2 no) + its world-position variants by integer-input key
};
static std::unordered_map<uint64_t, std::string> g_shaderByHash;
static std::vector<fs::path> g_overlayDirs;   // <name>.cso here replaces the R3 translation (later dirs win); see parseV / --overlay
static std::unordered_map<uint32_t, Shader> g_shaders;
static int g_rtProbe = 0;   // RT phase 2 (rt_vk): rt_probe=N logs the draws of frame N (targets, depth, textures, shaders) -> bsp_r4host_rt.inl
static struct RtOpt { int mode = 0, q = 0, mix = 1, foliage = 1, sunSign = 1, check = 0, budget = 24, trisM = 8, dbg = 0, biasCm = 15, biasPerKmCm = 60, plant = 0, temporal = 1, alphaPct = 6, farM = 2000, objMotion = 1, worker = 1, eflush = 1, dyn = 0 /* High: 1 */, dynMax = 64, dynTrisK = 200; } g_rtOpt; static bool g_rtSkipAtlas = false; static bool g_rtPalDirty = true;   // RT phase 5: rt_worker=1|0 (geometry on a worker thread); palette rows (c77+) set since the last RT snapshot   // rt=1 rt_mix=0 with RT really on: no cascade atlas draws   // rt=, rt_q=, rt_mix=, rt_foliage=, rt_sunsign=, rt_check=, rt_budget=, rt_tris= (bsp_r4host_rt.inl)
namespace rtg { static void onDraw(const DrawIdxRec& d); static void publish(); }
static void rtgProbeDraw(const Shader* vs, const Shader* ps, uint32_t prim);
static uint32_t g_shaderGen;               // bumped when shaders / objects are created or destroyed (draw memos)

#include "shader_cache.inl"   // linux_native R2: bspCompile (D3DCompile through the shader cache), bspReadBlob, shaderInputs / shaderTexMask / shaderScan
static const UINT kSrcFlags = D3DCOMPILE_OPTIMIZATION_LEVEL3 | D3DCOMPILE_ENABLE_STRICTNESS;
#include "bsp_r4host_look_terrain.inl"   // lookrender 23/12: look_terrain 0 / 1 / 2 (namespace lookt): text patch of the main-view terrain PS, g_look
static ComPtr<ID3DBlob> compileSrc(const std::string& src, const char* target, const std::string& name) {
    ComPtr<ID3DBlob> b, err;
    HRESULT hr = bspCompile(src.data(), src.size(), name.c_str(), nullptr, "main", target, kSrcFlags, &b, &err);
    if (FAILED(hr)) { Log("compile failed %s: %s", name.c_str(), err ? (const char*)err->GetBufferPointer() : "?"); return nullptr; }
    return b;
}
// blobkeys 24.12 (palms stood still: 14 patched .hlsl of a copied package were older than the .cso of the texts before them, and the file date chose).
// Which finished blob belongs to a shader is decided by its text alone: the file is <file>.<key>.cso, key = sc::key of the text as the compiler gets it
// (every patch of the host included), target, entry point and flags. No file of that name = compiled, and kept in the user's cache under it. A blob of
// another text is never even opened. The package brings the blobs of all its texts (tools/shader_cache/package_blobs.py, which makes the same keys).
static std::string blobFile(const std::string& file, const std::string& text, const char* target) {
    return file + "." + sc::hex(sc::key(text.data(), text.size(), nullptr, "main", target, kSrcFlags)) + ".cso";
}
static bool blobWhole(ID3DBlob* b) {   // a file cut off by a crash or a full disk: its own size field tells
    if (!b || b->GetBufferSize() < 32) return false;
    uint32_t total; memcpy(&total, (const uint8_t*)b->GetBufferPointer() + 24, 4);
    return !memcmp(b->GetBufferPointer(), "DXBC", 4) && total == (uint32_t)b->GetBufferSize();
}
static ComPtr<ID3DBlob> compileByText(const char* folder, const std::string& file, const std::string& text, const char* target, const std::string& name) {
    if (scOnly()) return compileSrc(text, target, name);   // lxcache: bspCompile asks the shader cache, which has the same keys
    const fs::path shipped = g_analysis / "shaders_sm5" / folder / blobFile(file, text, target), mine = userCache(shipped);
    std::error_code ec; ComPtr<ID3DBlob> b;
    for (const fs::path* p : {&shipped, &mine}) if (fs::exists(*p, ec) && SUCCEEDED(bspReadBlob(*p, &b)) && blobWhole(b.Get())) return b;
    b = compileSrc(text, target, name);
    if (!b) return b;
    static std::atomic<int> told{0}; if (told++ < 40) Log("shader %s: no blob of this text in the package or the user's cache: compiled (%s)", name.c_str(), mine.filename().string().c_str());
    fs::create_directories(mine.parent_path(), ec);
    static std::atomic<unsigned> serial{0}; fs::path tmp = mine; tmp += ".tmp" + std::to_string(GetCurrentProcessId()) + "_" + std::to_string(serial++);   // two programs, or the prewarm and the draws
    if (SUCCEEDED(bspWriteBlob(b.Get(), tmp))) fs::rename(tmp, mine, ec); else ec = std::make_error_code(std::errc::io_error);
    if (ec) fs::remove(tmp, ec);
    return b;
}
// V4 (07/12): every translated PS ends with the DX9 alpha-test emulation "if (!p_) discard;". With g_fix.z = 1 (host: sharpened
// alpha-to-coverage for this draw) the shader writes alpha = coverage around the reference instead. g_fix.z is 0 otherwise, so
// the patched shaders behave as before. The host's own cache is cso_v4 (the viewer keeps using cso\ with the unpatched text).
static std::string patchAlphaTest(std::string s) {
    static const std::string from = "if (!p_) discard;", to = "if (g_fix.z > 0.5) oC0.w = saturate((a_ - r_) / max(fwidth(a_), 1e-4) + 0.5); else if (!p_) discard;";
    const size_t at = s.find(from); if (at != std::string::npos && s.find("oC0.w") != std::string::npos) s.replace(at, from.size(), to);
    return s;
}
// skyband 23.12 (owner, B20.11: a flat blue-grey band across the sky at 1282 m; a dark teal sheet under the horizon at 7 km).
// The sky dome model carries a fog skirt (shaderfx/common/fogsurface.shfx, skybox.mmod "skyboxfog") that hangs under the eye and
// fills what lies past the sea's far edge: the sea grid stops at the camera's far plane ([scale_fire] display_far), so below the
// horizon the skirt is all that is drawn there. Above water its PS paints every part lower than CutHeight (200 m under the eye at
// sea level, 1000 m from 2 km up) with the UNDERWATER fog colour cFogUWColor (c74): past the sea that dark teal shows, as a thin
// band along the horizon from ~0.5 km of altitude and a sheet over a third of the view at 7 km. Fix: in the normal pass
// (fogsurface0F3 / 0T3; the underwater pass 3F3 / 3T3 keeps it) the skirt takes the fog colour above water, the colour of the
// fully fogged sea it stands in for. [v] fog_skirt=0 = the old look (the plant of tools/win4060/flights/skirt_check.py).
static bool g_fogSkirt = true;   // [v] fog_skirt (parseV)
static const char* const kSkirtAnchor = "r0.z = (def0.zzzz + v1.wwww).z;";   // CutHeight + 200 (v1.w): < 0 = underwater colour
static bool fogSkirtFile(const std::string& file) { return file == "fogsurface0F3.pso.hlsl" || file == "fogsurface0T3.pso.hlsl"; }
static bool fogSkirtPatch(std::string& s) {
    const size_t at = s.find(kSkirtAnchor); if (at == std::string::npos) return false;
    s.replace(at, strlen(kSkirtAnchor), "r0.z = 1.0;   // skyband fog_skirt: above water never the underwater colour");
    return true;
}
static void fogSkirtCheck() {   // once at start: both shaders still have the line the patch replaces (a regenerated text would lose it)
    if (!g_fogSkirt) { Log("fog skirt: OFF (fog_skirt=0) - the skirt under the horizon keeps the underwater colour (old look)"); return; }
    int ok = 0; std::string miss;
    for (const char* f : {"fogsurface0F3.pso.hlsl", "fogsurface0T3.pso.hlsl"}) { std::string s = readText(g_analysis / "shaders_sm5" / f); if (fogSkirtPatch(s)) ok++; else miss += std::string(" ") + f; }
    if (ok == 2) Log("fog skirt: on (2/2 skirt shaders patched: fog colour above water)");
    else Log("fog skirt: PATCH MISSING (%d/2, anchor not found in%s) - the underwater-colour sheet under the horizon can show", ok, miss.c_str());
}
#include "look_smoke_patch.h"   // look_smoke: text patch of the 10 stock smoke PS (namespace looksmoke); Off = the stock text
static int g_lookSmoke = 0;   // [v] look_smoke 0 / 1 / 2 = Off / Low / High (parseV); here because compileCached is above VCfg
#include "sky_patch.h"   // sky_clouds: text patch of the sky box shaders + its data (namespace sky); Off = the stock text
static std::atomic<int> g_skyClouds{2};   // [v] sky_clouds 0 / 1 / 2 = Off / Low / High (parseV); only our overcast skies change (bsp_r4host_sky.inl)
static std::mutex g_lookFailMu; static std::set<std::string> g_lookFailed;   // lookrender: patched texts that were refused or did not compile (or, on Linux, are not in the shader cache): stock from then on
// horizonline 24.12 (owner: a thin white line at the horizon across the smoke). The depth pass (the 92 "...6F3 / 6T3" PS) stores the view depth as
// d = z / 20000 in four bytes, frac(d * (2^24, 65536, 256, 1)). From 20 km on d is clamped to 1.0 and frac(1.0) is 0 in every byte: the farthest sea,
// islands and ships were stored as distance 0, at the lens. The game's own far plane was 20 km, so it never came to that; [scale_fire] display_far
// is 40 km. Every soft reader (smoke, spray, clouds, the sea's depth, the focus blur) then saw something touching the camera: smoke was cut out in a strip
// under the horizon and the bright fog behind it showed. Fix: 20 km and more is stored as the target's cleared value (all bytes 1), the same as
// the sky behind it. Found by the shape of the text, not by names; tools/checks/depth_pack.py checks all texts and these strings.
static const char* const kDepthConst = " = float4(16777216.0, 65536.0, 256.0, 1.0);";
static std::atomic<int> g_depthPacked{0}, g_depthOdd{0};
static bool depthPackText(const std::string& s) { return s.find(kDepthConst) != std::string::npos; }
// true = patched. The four lines, always one after the other: q.x = saturate(vK.cccc); r = q.x * the constant; r = frac(r); X = r.xxyz * (-1/256 ...) + r
static bool depthPackPatch(std::string& s) {
    static const std::string frac = ".xyzw = frac(", sat = "(saturate(";
    const size_t f = s.find(frac), nl = std::string::npos; if (f == nl || s.find(frac, f + 1) != nl) return false;
    size_t l0 = s.rfind('\n', f); if (l0 == nl || !l0) return false;                 // the frac line starts after l0
    const std::string r = s.substr(l0 + 5, f - l0 - 5);                                // "    r0"
    const size_t l1 = s.rfind('\n', l0 - 1); if (l1 == nl || !l1) return false;       // the multiply line
    const size_t l2 = s.rfind('\n', l1 - 1); if (l2 == nl) return false;              // the saturate line
    const std::string satLine = s.substr(l2 + 1, l1 - l2 - 1), mulLine = s.substr(l1 + 1, l0 - l1 - 1);
    const size_t c = s.rfind(kDepthConst), cn = c == nl ? nl : s.rfind(' ', c - 1); if (cn == nl) return false;
    const std::string mul = "    " + r + ".xyzw = "; const size_t qe = mulLine.find(".xxxx * " + s.substr(cn + 1, c - cn - 1) + ".xyzw;");
    if (mulLine.compare(0, mul.size(), mul) != 0 || qe == nl || qe < mul.size()) return false;
    if (satLine.find("    " + mulLine.substr(mul.size(), qe - mul.size()) + ".x = " + sat + "v") != 0) return false;
    const size_t v = satLine.find(sat) + sat.size(), dot = satLine.find('.', v);       // "v5.xxxx"
    if (dot == nl || satLine.size() < dot + 5 || satLine.compare(dot + 1, 4, std::string(4, satLine[dot + 1])) != 0) return false;
    const std::string from = satLine.substr(v, dot - v) + "." + satLine[dot + 1];
    const size_t l3 = s.find('\n', f); if (l3 == nl) return false;                    // end of the frac line
    const size_t l4 = s.find('\n', l3 + 1); if (l4 == nl) return false;               // end of the subtract line
    const std::string subLine = s.substr(l3 + 1, l4 - l3 - 1); const size_t eq = subLine.find(".xyzw = " + r + ".xxyz * (-def");
    if (eq == nl || eq < 5 || subLine.find(") + " + r + ".xyzw;") == nl) return false;
    s.insert(l4 + 1, "    if (" + from + " >= 1.0) " + subLine.substr(4, eq - 4) + ".xyzw = 1.0;   // horizonline: 20 km and more = the cleared depth, not 0\n");
    return true;
}
static bool depthPackApply(std::string& s, const std::string& file) {
    if (!depthPackText(s)) return false;
    if (depthPackPatch(s)) { g_depthPacked++; return true; }
    g_depthOdd++; Log("BSPCHECK depth_pack FAIL %s packs the depth in a shape the patch does not know: 20 km and more is stored as 0 (holes in smoke and clouds)", file.c_str());
    return false;
}
static void depthPackCheck() {   // once at start: the sea, the land and the ships (all 92 texts: tools/checks/depth_pack.py and the shader sweep)
    int ok = 0; std::string miss;
    for (const char* f : {"ocean_vel_and_depth6F3.pso.hlsl", "ocean_vel_and_depth6T3.pso.hlsl", "bterrain6F3.pso.hlsl", "bterrain6T3.pso.hlsl", "ship6F3.pso.hlsl", "ship6T3.pso.hlsl"}) {
        std::string s = readText(g_analysis / "shaders_sm5" / f); if (depthPackText(s) && depthPackPatch(s)) ok++; else miss += std::string(" ") + f; }
    if (ok == 6) Log("BSPCHECK depth_pack ok: 6/6 depth shaders of the sea, the land and the ships store 20 km and more as far");
    else Log("BSPCHECK depth_pack FAIL (%d/6, not patched:%s): 20 km and more is stored as distance 0 (holes in smoke and clouds)", ok, miss.c_str());
}
// ship shimmer 25.12 (owner: hulls flicker). Every vertex shader of the game makes z and w as two sums over world coordinates of some km; each sum is rounded
// on its own (about 0.5 mm at 4 km), and z / w - 1 is only near / w: the depth of a vertex was wrong by about 0.2 mm x its distance (2 cm at 130 m, 25 cm
// at 1.5 km), another amount for every vertex and every frame. Plates 1 .. 15 cm apart fought although 24 bits could tell them apart (the black lining behind
// the I-boats' hull slots). Fix: z = a w + b, with a, b from the matrix: the same rounding in both, so it cancels. A matrix whose z row is not that (shadow
// maps, oblique planes) keeps the game's sum. EVERY reader of a vertex shader's text goes through vsText: two draws of one surface must not differ
// (tools/checks/depth_from_w.py).
static bool depthFromW(std::string& s) {
    static const std::regex re(R"(( +)(\w+)\.z = dot\((\w+)\.xyzw, C\[(17|25)\]\.xyzw\);\r?\n(?:[^\n]*\n){0,3}? +\2\.w = dot\(\3\.xyzw, C\[(18|26)\]\.xyzw\);\r?\n)");
    std::smatch m; if (!std::regex_search(s, m, re)) return false;
    const std::string in = m[1], r = m[2], z = "C[" + m[4].str() + "]", w = "C[" + m[5].str() + "]";
    s.insert(m.position(0) + m.length(0), in + "{ const float3 zf = " + w + ".xyz; const float zl = dot(zf, zf), za = zl > 0 ? dot(" + z + ".xyz, zf) / zl : 0; const float3 ze = " + z + ".xyz - za * zf;\n" +
        in + "  if (zl > 0 && dot(ze, ze) < 1e-8 * zl) " + r + ".z = za * " + r + ".w + (" + z + ".w - za * " + w + ".w); }   // host patch: depth from w, one rounding\n");
    return true;
}
static std::string vsText(const std::string& file) { std::string s = readText(g_analysis / "shaders_sm5" / file); depthFromW(s); return s; }
// shadow stripes 25.12 (diagonal stripes on the hull side at a low sun, crawling when the ship turns). The game compares ONE depth, that of the pixel, with four texels
// of the sun's shadow picture. A texel is up to some metres long on a side the sun only grazes, and from one texel to the next the side's own depth changes by
// more than the fixed bias (shadow_zbias): the side shadows itself in stripes. Fix: every texel is compared with the depth the surface's own plane has in the middle
// of THAT texel (slope from the neighbour pixels; a triangle is flat, so it is exact). Same texels, same weights, same bias: what other things throw stays.
// Every text of the collect pass with this lookup, not only ship*: equal D3D9 shaders share one name, a hull comes as texturedvc6T3. Not the land, its bushes, railings (cut-out pictures).
// The four slopes are taken before the choice of the picture: neighbour pixels may read different ones. The F3 texts (no compare in hardware) are left alone.
static bool shadowPlaneFile(const std::string& f) {
    const size_t n = f.find("6T3.pso"); if (n == std::string::npos || f.find_first_of("0123456789") != n) return false;
    for (const char* k : {"bterrain", "bush", "ocean", "particle", "noshadow", "texturedvcalphatest"}) if (f.rfind(k, 0) == 0) return false;
    return true;
}
static bool shadowPlane(std::string& s) {
    const size_t none = std::string::npos, cmp = s.find(".SampleCmpLevelZero(S"); if (cmp == none || !cmp) return false;
    const std::string slot = s.substr(cmp - 1, 1), line = "    r2.xyzw = T" + slot + ".SampleCmpLevelZero(S" + slot + ", (r2.xyzw).xy / (r2.xyzw).w, (r2.xyzw).z / (r2.xyzw).w).xxxx;";
    const size_t at = s.find(line), len = line.size(), clip = s.find("    clip("), fn = s.find("PSOUT main("); if (at == none || clip == none || fn == none || fn > clip) return false;
    size_t end[4], n = 0; std::string p[4];   // where the text takes the coordinates of a picture, "r1.yz = (v3.xxyw).yz; r2.z = (v3.zzzz).z; r1.w = (v3.wwww).w;", the farthest first
    for (size_t a = s.find(" r1.yz = (v", clip); a < at; a = s.find(" r1.yz = (v", a + 1), n++) {
        const size_t b = s.find(" r2.z = (v", a), c = s.find(" r1.w = (v", a); if (n == 4 || b == none || c == none || b > c || c > a + 160) return false;
        p[n] = "float3(" + s.substr(a + 9, 12) + " / " + s.substr(c + 8, 11) + ", " + s.substr(b + 8, 11) + ")";   // the game divides x and y by w, not the depth
        end[n] = c + 20;
        if (s.compare(a + 21, 1, ";") || s.compare(b + 19, 1, ";") || s.compare(c + 19, 1, ";")) return false;
    }
    if (n != 4) return false;
    s.replace(at, len, "    r2.xyzw = shadowOnPlane(r2.xyz, shx_[shc_], shy_[shc_]);   // host patch");
    for (int i = 3; i >= 0; i--) s.insert(end[i], " shc_ = " + std::to_string(i) + ";");
    std::string top = "    int shc_ = 0;"; for (int i = 0; i < 4; i++) top += " const float3 sh" + std::to_string(i) + "_ = " + p[i] + ";";
    s.insert(clip, top + "\n    const float3 shx_[4] = {ddx(sh0_), ddx(sh1_), ddx(sh2_), ddx(sh3_)}, shy_[4] = {ddy(sh0_), ddy(sh1_), ddy(sh2_), ddy(sh3_)};\n");
    s.insert(fn, "float shadowOnPlane(float3 p, float3 a, float3 b) {\n"
        "    float w, h; T" + slot + ".GetDimensions(w, h); const float2 size = float2(w, h); const float det = a.x * b.y - a.y * b.x;\n"
        "    const float2 slope = det != 0 ? float2(b.y * a.z - a.y * b.z, a.x * b.z - b.x * a.z) / det : 0;   // depth of the surface's plane per unit of the shadow picture\n"
        "    const float2 t = p.xy * size - 0.5, f = frac(t); const int2 i = int2(floor(t)); float4 lit;\n"
        "    [unroll] for (int k = 0; k < 4; k++) { const int2 o = int2(k & 1, k >> 1); const float d = clamp(dot(slope, (o - f) / size), -0.05, 0.05);\n"
        "        lit[k] = saturate(p.z + d) <= T" + slot + ".Load(int3(clamp(i + o, 0, int2(size) - 1), 0)) ? 1.0 : 0.0; }\n"
        "    return lerp(lerp(lit.x, lit.y, f.x), lerp(lit.z, lit.w, f.x), f.y);\n}\n");
    return true;
}
static ComPtr<ID3DBlob> compileCached(const std::string& file, const char* target) {
    const bool ps = target[0] == 'p';
    const bool airfield = file == "airfield0F3.pso.hlsl" || file == "airfield0T3.pso.hlsl" ||
                          file == "airfield7F3.pso.hlsl" || file == "airfield7T3.pso.hlsl";
    const bool skirt = ps && g_fogSkirt && fogSkirtFile(file);
    // the patches change the text, and a blob is named by its text (compileByText): no patch needs a cache name of its own
    const int look = lookt::levelFor(file);   // look_terrain 1 / 2: the patched main-view terrain PS (and the VS of what stands on the land)
    const bool lookFailed = [&] { std::lock_guard<std::mutex> l(g_lookFailMu); return g_lookFailed.count(file) != 0; }();
    const int smoke = lookFailed ? 0 : looksmoke::levelFor(file, ps, g_lookSmoke);   // 0 = stock text (Off, every other shader)
    const int clouds = lookFailed ? 0 : sky::levelFor(file, g_skyClouds);   // sky_clouds: the sky box PS and VS, 0 = stock text
    std::string source = ps ? readText(g_analysis / "shaders_sm5" / file) : vsText(file);
    if (ps) depthPackApply(source, file);
    if (ps) source = patchAlphaTest(std::move(source));
    if (ps && shadowPlaneFile(file) && source.find(".SampleCmpLevelZero(") != std::string::npos && !shadowPlane(source))
        Log("BSPCHECK shadow_plane FAIL %s: the shadow lookup has a shape the patch does not know (stripes on hulls at a low sun)", file.c_str());
    if (skirt && !fogSkirtPatch(source)) Log("fog skirt: anchor not found in %s - shader left as the game made it", file.c_str());
    if (smoke) { std::string why; if (looksmoke::apply(file, source, smoke, &why)) Log("look_smoke: %s patched (%s)", file.c_str(), looksmoke::levelName(smoke));
                 else { Log("look_smoke: %s left stock: %s", file.c_str(), why.c_str()); { std::lock_guard<std::mutex> l(g_lookFailMu); g_lookFailed.insert(file); } return compileCached(file, target); } }   // counted by the shader sweep; stock text under the stock name
    if (clouds) { std::string why; if (sky::apply(file, source, clouds, &why)) Log("sky_clouds: %s patched (%s)", file.c_str(), ps ? sky::levelName(clouds) : "direction");
                  else { Log("sky_clouds: %s left stock: %s", file.c_str(), why.c_str()); { std::lock_guard<std::mutex> l(g_lookFailMu); g_lookFailed.insert(file); } return compileCached(file, target); } }
    if (airfield) {
        // The material's 1.2 gain also scales coverage. Keep its RGB gain.
        const auto at = source.find("OUT.oC0 = oC0;");
        if (at == std::string::npos) { Log("Missing airfield output in %s", file.c_str()); return {}; }
        source.insert(at, "oC0.w = saturate(oC0.w); ");
    }
    if (look) {   // look_terrain: a text that is not the expected stock one stays stock (logged, never half patched)
        std::string err;
        if (!(ps ? lookt::patch(source, file, look, err) : lookt::patchVs(source, err))) { Log("look_terrain: %s not patched (%s): stock shader", file.c_str(), err.c_str()); lookt::failed(file); return compileCached(file, target); }
        Log("look_terrain: %s patched (level %d)", file.c_str(), look);
    }
    ComPtr<ID3DBlob> b = compileByText(ps ? "cso_v4" : "cso", file, source, target, file);
    if (!b && (look || smoke || clouds)) {   // lookrender fallback: the stock shader, never a missing one (logged: a fault to fix, not hidden)
        Log("lookrender: %s level %d did not compile: stock shader", file.c_str(), look ? look : smoke ? smoke : clouds);
        if (look) lookt::failed(file);
        { std::lock_guard<std::mutex> l(g_lookFailMu); g_lookFailed.insert(file); }
        return compileCached(file, target);
    }
    return b;
}
static void loadShaderDB() {
    fs::path bin = g_analysis / "shaders_bin" / "bin";
    std::error_code ec; int n = 0;
    // linux_native 21.12: in name order on every system (NTFS lists by name, ext4 does not). Identical DX9 shaders (bush6T3 / bush6F3) share a
    // hash and the last name wins: Linux took other names than Windows, so other HLSL texts (first line names the file) and other cache keys.
    std::vector<fs::path> files; for (auto& e : fs::directory_iterator(bin, ec)) files.push_back(e.path());
    auto up = [](const fs::path& p) { std::string s = p.filename().string(); for (char& c : s) c = (char)toupper((unsigned char)c); return s; };   // NTFS order: case-blind
    std::sort(files.begin(), files.end(), [&](const fs::path& a, const fs::path& b) { return up(a) < up(b); });
    for (auto& p : files) { auto b = readBin(p); g_shaderByHash[fnv(b.data(), b.size())] = p.filename().string(); n++; }
    Log("shader DB: %d DX9 shaders from %s", n, bin.string().c_str());
}

// ------------------------------------------------------------------ GPU time per pass (luong V step 0)
// --gpuprof <csv> (or the note "gpuprof <csv>" from bsp_r4replay): a timestamp query wherever the pass changes; a draw
// belongs to the pass of its pixel shader (MOD\analysis\shaders_bin\passes.tsv, make_pass_map.ps1). Clears are
// "clear", copies "misc", the resolve + blit + Present of the frame "present". One CSV row per frame, read 6 frames later.
enum : uint8_t { P_WORLD, P_OCEAN, P_SKY, P_PARTICLE, P_SHADOW, P_REFLECT, P_UNDERWATER, P_POST, P_HUD, P_CLEAR, P_MISC, P_PRESENT, P_COUNT, P_END = 255 };
static const char* kPassName[P_COUNT] = {"world", "ocean", "sky", "particle", "shadow", "reflect", "underwater", "post", "hud", "clear", "misc", "present"};
// gpuprof 18/12: the profile groups. The pass above stays what the renderer itself decides with (aniso, culls); the profile splits it finer:
// the ocean's wave-tile work and the wake / water trails apart from the sea surface, the world pass into terrain, ships, planes, the rest,
// and every alpha-blended world draw into "transparent". Host-made GPU work (sea CS, wake CS) is charged to its group by GpuSection.
enum : uint8_t { PG_SHADOW, PG_OCEAN, PG_OCEAN_SIM, PG_TRAILS, PG_SKY, PG_TERRAIN, PG_SHIPS, PG_PLANES, PG_WORLD, PG_TRANSPARENT, PG_PARTICLE, PG_REFLECT, PG_UNDERWATER,
                 PG_POST, PG_HUD, PG_CLEAR, PG_MISC, PG_PRESENT, PG_COUNT, PG_UNSET = 254 };
static const char* kGroupName[PG_COUNT] = {"shadow", "ocean", "ocean_sim", "trails", "sky", "terrain", "ships", "planes", "world_other", "transparent", "particles",
                                          "reflect", "underwater", "post", "hud", "clear", "misc", "present"};
static std::unordered_map<std::string, uint8_t> g_passByName;
static void loadPassMap() {
    std::ifstream f(g_analysis / "shaders_bin" / "passes.tsv"); std::string line; int n = 0;
    while (std::getline(f, line)) {
        const size_t t = line.find('\t'); if (t == std::string::npos) continue;
        std::string p = line.substr(t + 1); while (!p.empty() && (p.back() == '\r' || p.back() == ' ')) p.pop_back();
        for (uint8_t i = 0; i < P_COUNT; i++) if (p == kPassName[i]) { g_passByName[line.substr(0, t)] = i; n++; break; }
    }
    Log("gpuprof: pass map %d shaders%s", n, n ? "" : " (passes.tsv missing: run make_pass_map.ps1; every draw counts as world)");
}
// ------------------------------------------------------------------ luong V: visual options, all off unless asked for
// --v "preset=3,aniso=16,..." (bsp_ultra.dll builds it from the ini section [v]; bsp_r4replay passes its own --v through).
// Presets: 0 off, 1 Low, 2 Med, 3 High, 4 Laptop. Named keys take precedence.
struct VCfg {
    bool postSun = false;
    int sunGlare = 100, sunRays = 100, sunSea = 100;
    bool magenta = true; int preset = 0; uint32_t aniso = 0; bool soft = false; int tonemap = 0; bool a2c = false; uint32_t msaa = 0; int aa = 0; bool skipHidden = true; int ocean = 0; bool shadowCull = false; float shadowMinPx = 2.f;
                    bool dbgShadowOff = false; int dbgShadowBias = 0; float dbgShadowSlope = 0.f; float dbgShadowZBias = 0.f;
                    int upscaler = 0; int cas = 0; int oceanB2 = 0; int dof = 1; int lodbias = 0; int texhd = 0;
                    int thin = 0, thinWire = 0, thinMode = 0, thinAlpha = 0, thinSpec = 0, thinWorld = 40, thinDebug = 0, thinWeight = 150;   // thinaa 22/12: thin details (thin_aa.inl)
                    int oceanV5 = 0, oceanV5Preset = 1, oceanV5Mix = 100, oceanV5Dbg = 0, oceanV5Foam = -1, oceanV5Sun = 100, oceanV5Haze = 1, oceanV5Macro = 45, oceanV5FoamCov = -1, oceanV5SunVis = 0, oceanV5Foam2 = 0;
                    int oceanV5Wake = 0, oceanV5WakeOld = 100, oceanV5WakeGain = 100, oceanV5WakeShips = 8, oceanV5WakeFoam = 100, oceanV5WakeVs = 1, oceanV5WakeRate = 0, oceanV5WakeLog = 0;   // ship wake S2/S3 (bsp_r4host_wake.inl)
                    int oceanV5Region = 0, oceanV5RegionForce = 0, oceanV5Shore = 0, oceanV5Look = 0;   // J3 22/12: sea colour by scene (ocean_v5/sea_presets.tsv), shallow tint + shore foam; lookrender 23/12: ocean_v5_look
                    int oceanV5WakeBufN = 3, oceanV5WakeBufTex = 768, oceanV5WakeBufNear = 50, oceanV5WakeBufAa = 100;   int oceanV5WakeTex = 768, oceanV5WakeTexel = 200, oceanV5WakeSmooth = 1;   // J1 22/12: foam history size, texel (cm), smooth read   // wakebuf 19/12: world-space wake buffer (bsp_r4host_wake.inl wakeh::buf*)   // V5.1: foam cover, sun visibility
                    int rainRings = 2, rainSea = 1, lightningFx = 2, lightningKick = 80, rainForce = -1, flashForce = 0, flashForceDir = 0;   // V4 rain / lightning (bsp_r4host_rainfx.inl, weather_fx_logic.h)
                    int farMarks = 1;   // far_marks: bursts and far planes stay visible (bsp_r4host_farmarks.inl)
                    int islandWind = 1, islandBirds = 1;   // island life (bsp_r4host_birds.inl): foliage sway from the packet's wind, the birds' draw
                    int oceanV5SplashFoam = 0;   // V6 22/12: ocean_v5_splash_foam, splash foam seeds in the wake foam history (bsp_r4host_wake.inl wakeh::onSplash)
                    int hullDecals = 1, hullDecalsDbg = 0, hullDecalsProbe = 0, hullDecalsPlant = 0;   // hull damage decals (bsp_r4host_hulldecal.inl, hull_decal_packet.h)
                    int nightLights = 8, nightBeam = 100, nightSteps = 12, nightProbe = 0;   // night lights 22/12 (bsp_r4host_night.inl)
                    int lookTerrain = 0;   // lookrender 23/12: look_terrain 0 / 1 / 2 (bsp_r4host_look_terrain.inl; = lookt::g_level)
                    int sceneCull = 0; bool cullAll = false, cullStat = false; float sceneCullPx = 0.f, sceneCullShadowPx = 1.f, sceneCullDist = 0.f; } g_v;   // B1 R7.3/R7.4 scene cull (scull below)   // V7 08/12: upscaler 1 = AMD FSR1 (EASU + RCAS); cas N = AMD CAS sharpen at native size   // debug 08/12 (acne test): off by default
static int g_lean;                  // see resC()
static uint64_t g_hiddenSkipped;   // GPU ops skipped on frames not shown (present_every > 1)
static int g_nanWatch = 0;        // [v] nan_watch=N lines (see nanWatchDraw)
static bool g_upBatch = true;      // P-b batched buffer uploads (see upBatch)
// V7 render scale: screen-sized render targets (back buffer size, or 1/2, 1/4, 1/8 of it) are created at scale * size; the
// game keeps working in its own (D3D9) pixel units and the host scales viewports, scissors and copy rectangles where they
// reach D3D11. Present upscales (edge-adaptive) and sharpens to the window. 1 = off.
static temporal::Size2 g_window;                 // scaling 25.12: pixels the finished picture is shown with (temporal::shownSize; 0 = no window)
static temporal::Size2 g_windowTest, g_panelTest; // tests without a screen: window=WxH (it fills the desktop), panel=WxH
static bool g_repeat;                            // the picture has the panel's pixels and the desktop is bigger: the last step repeats pixels
static uint32_t g_upscaledFrame = ~0u;           // last frame whose scene went through an upscaler at the screen pass
static bool g_plantTwoSteps;                     // plant of BSPCHECK picture_size: the upscaler stops at the game's size, as before 25.12
static float g_rscale = 1.f, g_vSharp = 0.5f; static uint32_t g_scaleRefW, g_scaleRefH;
static bool scaleDims(uint32_t w, uint32_t h, uint32_t& w11, uint32_t& h11) {
    if (g_rscale >= 0.999f || !g_scaleRefW) return false;
    for (uint32_t k : {1u, 2u, 4u, 8u}) {
        const int dw = (int)w - (int)(g_scaleRefW / k), dh = (int)h - (int)(g_scaleRefH / k);
        if (dw >= -1 && dw <= 1 && dh >= -8 && dh <= 8) {
            w11 = std::max(1u, (uint32_t)lroundf(w * g_rscale)); h11 = std::max(1u, (uint32_t)lroundf(h * g_rscale)); return true;
        }
    }
    return false;
}
static bool g_flagsPending;   // vflag: the main view's sea was just drawn: the GPU flags follow (bsp_r4host_flags.inl flagsh::after)
static bool g_aaPending;   // V4: the draw just issued was the game's hdrfinalpass -> run the post AA on its target
static bool g_directResolve = true;   // StretchRect MSAA -> same-size texture: ResolveSubresource into it (--v direct_resolve=0)
static bool g_resolveCache = false; static uint32_t g_resolves, g_resolvesSaved;   // MSAA resolve cache (see resolve())
static int g_dumpAt = -1;   // oceanopt 19/12: [v] dump_at=N = log every command of host frame N (replay: the order of passes, targets and textures of one frame)
namespace r7post { extern int g_mode; void onFrameEnd(); void summary(); }
struct Res;
namespace wrg { extern int g_every, g_heal, g_test, g_minSide, g_minPx, g_fillPct, g_frameDump, g_dumpSmall, g_attr; extern bool g_recTex, g_attrOn, g_attrPending; void noteDraw(const char* psName); void attrNote(const char* psName); void attrAfterDraw(); void onPresent(Res* bb, ID3D11ShaderResourceView* srv); void summary(); }   // white-rect guard: bsp_r4host_wrg.inl   // R7.4b post (OCEAN-64): bsp_r4host_post.inl
static int g_scLevel; static uint32_t g_scFrame0;   // [v] r7_synth_check (2 = second trace), r7_synth_check_frame0
namespace r7gh { extern uint32_t g_synthTailGroups; extern void (*g_scOut)(const void*, uint32_t); extern uint8_t g_mode[r7g::G_COUNT]; extern bool g_synth, g_synthCheck, g_on; extern uint32_t g_every; extern int g_mutate, g_strict, g_useTail; void load(); }   // B2: bsp_r4host_r7g.inl
// taa 22/12: temporal foundation (bsp_r4host_temporal.inl): jitter, motion vectors, reactive mask, TAA, upscaler backends with availability probes
namespace tmp { extern float g_mipShare; extern int g_plantDepth; extern int g_run, g_quality; bool sceneShown(); int configure(int want, int quality, int probeFail, int alphaPct, int reactivePct, int objects); void publishCaps(int running, int probeFail); }
static float g_mipBias = 0.f;   // look_dlss 24/12: LOD bias of mipmapped scene samplers, not 0 only while a temporal backend runs (temporal::mipBias)
static inline bool tmpOn() { return tmp::g_run >= temporal::U_TAA; }   // a temporal backend runs (never with upscaler=off: the picture as before)
static void parseV(const std::string& s) {
    std::map<std::string, int> kv; std::map<std::string, std::string> raw;   // raw: the words of upscaler= / upscaler_quality= (taa 22/12) / dlss= (dlss_linux 23/12)
    for (size_t i = 0; i < s.size();) {
        size_t e = s.find(',', i); if (e == std::string::npos) e = s.size();
        const std::string t = s.substr(i, e - i); const size_t q = t.find('=');
        if (q != std::string::npos) { kv[t.substr(0, q)] = atoi(t.c_str() + q + 1); raw[t.substr(0, q)] = t.substr(q + 1); }
        i = e + 1;
    }
    auto get = [&](const char* k, int def) { auto it = kv.find(k); return it == kv.end() || it->second < 0 ? def : it->second; };
    g_v.preset = std::clamp(get("preset", 0), 0, 4);
    static const uint32_t kAniso[5] = {0, 4, 8, 16, 8};
    g_v.aniso = (uint32_t)std::clamp(get("aniso", (int)kAniso[g_v.preset]), 0, 16); if (g_v.aniso < 2) g_v.aniso = 0;
    g_v.soft = get("soft", g_v.preset >= 2 ? 1 : 0) != 0;   // V2 soft particles: .shfx overlay MOD\shaderfx_mod\v2_soft (built by shfx_build.py)
    if (g_v.soft) g_overlayDirs.push_back(g_analysis / "shader_overlays" / "v2_soft");
    g_lookSmoke = std::clamp(get("look_smoke", 0), 0, 2);   // lookrender: lit, soft smoke (look_smoke_patch.h); 0 = the stock shaders
    g_skyClouds = std::clamp(get("sky_clouds", 2), 0, 2);   // ng2_sky: drift and detail of our overcast skies (sky_patch.h); 0 = the stock shaders
    // V3 tonemap in hdrfinalpass (overlays built from MOD\shaderfx_mod\v3_*). Numbers = the cells of the grid the user graded
    // (vgrid\tonemap, 07/12): 0/1 game curve, 2 ACES fit, 3 ACES +0.4 EV (user's pick), 4 AgX, 5 Hable/Uncharted2, 6 ACES 50% + game
    //   7 = AgX -0.2 EV, 8 = AgX -0.4 EV (08/12: grey ships looked near-white under AgX in bright scenes)
    static const char* kTone[] = {"", "", "v3_aces", "v3_aces04", "v3_agx", "v3_hable", "v3_acesmix", "v3_agx_m02", "v3_agx_m04"};
    g_v.tonemap = std::clamp(get("tonemap", g_v.preset >= 2 ? 3 : 0), 0, 8);
    if (kTone[g_v.tonemap][0]) g_overlayDirs.push_back(g_analysis / "shader_overlays" / kTone[g_v.tonemap]);
    g_v.a2c = get("a2c", g_v.preset >= 1 ? 1 : 0) != 0;                       // V4: sharpened alpha-to-coverage for alpha-tested draws
    if (g_v.a2c) g_overlayDirs.push_back(g_analysis / "shader_overlays" / "v4_a2c");   // + SV_Coverage for clip() materials (a2c_overlay.py)
    g_v.msaa = (uint32_t)std::clamp(get("msaa", 0), 0, 8);                     // V4: MSAA cap (0 = as [r4] msaa / the game asks)
    g_v.aa = std::clamp(get("aa", g_v.preset >= 1 ? 1 : 0), 0, 1);             // V4: post AA, 1 = own FXAA-style pass (2 = SMAA reserved)
    // V5 ocean shader (bit mask): 1 = sun glint + specular AA (overlay v5_ocean), 2 = view-dependent Fresnel (v5b_fresnel), 3 = both (v5ab_ocean)
    g_v.ocean = std::clamp(get("ocean", g_v.preset >= 2 ? 3 : 0), 0, 3);
    static const char* kOcean[] = {"", "v5_ocean", "v5b_fresnel", "v5ab_ocean"};
    // V5 ocean pass (09/12, ban patch ocean_v5_patch): ocean_v5=1 replaces the PS of ocean0F3/0T3 + ocean_vertexsampler0F3/0T3
    //   with PS_OceanV5 (r4host\ocean_v5\ocean_v5_game.hlsl, bytecode built into the exe by build.ps1) + a CS for
    //   slope / Jacobian / foam of the game's 64x64 wave tile. ocean_v5_preset 1 = deep Pacific, 2 = tropical coast, 3 = overcast;
    //   ocean_v5_mix 0..100 (0 = the game's own colour through the V5 shader: translation check), ocean_v5_debug 1 J / 2 foam / 3 rough / 4 sun / 5 body / 6 refl*F / 7 F / 8 sun visibility / 9 env BRDF (V5.1),
    //   ocean_v5_foam N = Jacobian foam threshold N/100 (default per preset), ocean_v5_sun N = sun glitter x N/100 (default 100),
    //   ocean_v5_haze 0/1 = extra horizon haze (default 1). Off (ocean_v5=0) = nothing changes.
    g_v.oceanV5 = std::clamp(get("ocean_v5", 0), 0, 1); g_v.oceanV5Preset = std::clamp(get("ocean_v5_preset", 3), 1, 3);   // DX11 09/12: user chose preset 3 (overcast colours) as default
    g_v.oceanV5Mix = std::clamp(get("ocean_v5_mix", 100), 0, 100); g_v.oceanV5Dbg = std::clamp(get("ocean_v5_debug", 0), 0, 18);   // 15 - 18: wake terms (ocean_v5_game.hlsl)   // ocean-64 10/12: T1 debug 12 / 13
    g_v.oceanV5Foam = get("ocean_v5_foam", -1) >= 0 ? std::clamp(get("ocean_v5_foam", -1), 0, 150) : -1;
    g_v.oceanV5Sun = std::clamp(get("ocean_v5_sun", 100), 0, 1000); g_v.oceanV5Haze = get("ocean_v5_haze", 1) != 0;
    g_v.oceanV5Macro = std::clamp(get("ocean_v5_macro", 45), 0, 100);   // DX11 09/12: macro variation amplitude in % (100 = claude2 original; 45 = less blotchy)
    // V5.1 (09/12, ocean_look): ocean_v5_foamcov N = share of the wave tile covered by foam > 0.25, N/1000 (default per preset 40/25/70, of a full storm; 0 = no
    //   Jacobian foam): the J threshold follows the tile's own J distribution (GPU readback every 30 frames), ocean_v5_foam N overrides it;
    //   ocean_v5_sunvis 0/1 = sun glitter + crest SSS scaled by how much brighter the sky cube is toward the sun (overcast -> none), default 0: replay 09/12 showed the cube ratio does not separate overcast from sunset
    g_v.oceanV5Foam2 = std::clamp(get("ocean_v5_foam2", 0), 0, 1);   // DX11 10/12: 1 = foam without tile rows + soft textured edges (native64 GameFrame)
    g_v.oceanV5FoamCov = get("ocean_v5_foamcov", -1) >= 0 ? std::clamp(get("ocean_v5_foamcov", -1), 0, 300) : -1;
    g_v.oceanV5SunVis = get("ocean_v5_sunvis", 0) != 0;
    // J3 (22/12, visual_realism_1222.md): ocean_v5_region=1 = the colours of the sea come from the scene of the mission (ocean_v5/sea_presets.tsv, built
    //   in; the game sends the scene at mission start, OP_SEA_SCENE) instead of ocean_v5_preset; ocean_v5_region_force=N = the N-th preset row of the
    //   table for every scene (replay / judging). ocean_v5_shore=1 = shallow tint over a bed 0 .. 20 m down (lagoon, reef, beach) + shore foam
    //   (was #define V5_SHORE 0), colours from the scene's preset (fixed tropical colours without ocean_v5_region). Debug 12 / 13 = tint / shore foam.
    g_v.oceanV5Region = g_v.oceanV5 && get("ocean_v5_region", 0) != 0; g_v.oceanV5RegionForce = std::clamp(get("ocean_v5_region_force", 0), 0, 16);
    g_v.oceanV5Shore = g_v.oceanV5 && get("ocean_v5_shore", 0) != 0;
    // lookrender 23/12: ocean_v5_look 0 = Off (the stock sea PS, byte for byte), 1 = Low (body colour by view angle from the region colour, Fresnel sky
    //   mirror, troughs / crests, far sea in the haze hue), 2 = High (+ soft sun glint path, blurrier far sky: 1 more cube tap). ocean_v5_game.hlsl V5_LOOK
    g_v.oceanV5Look = g_v.oceanV5 ? std::clamp(get("ocean_v5_look", 0), 0, 2) : 0;
    // ship wake S1 (BSP_Source docs/proposals/ship_wake_design.md): ocean_v5_wake=1 = bow foam, side foam, stern wash and Kelvin lines from the
    //   ship list of the module ship_wake (needs ocean_v5=1); ocean_v5_wake_oldtrail N = share of the game's 2D trail in % (50), ocean_v5_wake_gain N = slope x N/100 (200),
    //   S1b: ocean_v5_wake_ships N = nearest ships that get a wake (8), ocean_v5_wake_foam N = foam % (100)
    //   S2/S3 (16/12): ocean_v5_wake_vs=0|1 = the water is lifted by the wake height in the ocean VS (1); the game's ship trails are stopped at their source by the
    //   module ship_wake, so oldtrail now defaults to 100 (it only scales what is left: torpedo and periscope trails); gain is the normal gain of the exact gradient (100)
    // V4 rain / lightning (22/12, visual_realism_1222.md brief 4; weather_fx_logic.h): rain_rings 0-3 (off / low / medium / high: ring layers and reach),
    //   rain_sea 0|1 (rougher, choppier sea in rain), lightning_fx 0-2 (off / sea + exposure kick / + sky and clouds), lightning_kick N (% exposure at a full flash)
    g_v.rainRings = std::clamp(get("rain_rings", 2), 0, 3); g_v.rainSea = std::clamp(get("rain_sea", 1), 0, 1); g_v.lightningFx = std::clamp(get("lightning_fx", 2), 0, 2); g_v.lightningKick = std::clamp(get("lightning_kick", 80), 0, 400); g_v.rainForce = std::clamp(get("rain_force", -1), -1, 100); g_v.flashForce = std::max(get("flash_force", 0), 0); g_v.flashForceDir = get("flash_force_dir", 0);   // test keys (replay): bsp_r4host_rainfx.inl forced()
    // island life (J8, 22/12; bsp_r4host_birds.inl): island_wind=0 = no foliage sway even when the module sends the wind; island_birds=0 = the birds are never drawn
    g_v.islandWind = get("island_wind", 1) != 0; g_v.islandBirds = get("island_birds", 1) != 0;
    g_v.farMarks = get("far_marks", 1) != 0;   // max_altitude2: 0 = no discs for flak bursts and far planes, whatever the game sends
    // lookrender 23/12 (bsp_r4host_look_terrain.inl): look_terrain 0 = Off (the stock terrain PS, byte for byte), 1 = Low (distance haze toward the fog /
    //   horizon colour at the V5 sea's haze distance, thinner with height; muted green vegetation; wet sand 0 - 1.5 m above the sea), 2 = High (+ swash
    //   foam band at the waterline, bluer far ridges). Main-view terrain PS only (bterrain0 / 2b0 / 2c0, T3 + F3); a shader text, so it applies to shaders made after it
    g_v.lookTerrain = lookt::g_level = std::clamp(get("look_terrain", 0), 0, 2);
    // hull damage decals (ideas_other_games_1222.md idea 4; bsp_r4host_hulldecal.inl): hull_decals 0|1 (1: this renderer draws them, the game sends
    //   them only then and only with [damage_fx] hull_decals=1), hull_decals_plant 0-2 (planted faults for the shake check: 1 the ship pose of the picture before, 2 the motion of turrets and other parts ignored), hull_decals_dbg 0-2 (1: tint the draws matched to a damaged ship, 2: magenta rims of the decal boxes)
    g_v.hullDecals = std::clamp(get("hull_decals", 1), 0, 1); g_v.hullDecalsDbg = std::clamp(get("hull_decals_dbg", 0), 0, 2); g_v.hullDecalsPlant = std::clamp(get("hull_decals_plant", 0), 0, 2); g_v.hullDecalsProbe = std::clamp(get("hull_decals_probe", 0), 0, 1000000);   // probe: measure how far marks slide on their plates (hull_decal_shake.h), that many lines
    g_v.oceanV5Wake = g_v.oceanV5 && get("ocean_v5_wake", 0) != 0; g_v.oceanV5WakeOld = std::clamp(get("ocean_v5_wake_oldtrail", 100), 0, 100);
    g_v.oceanV5WakeGain = std::clamp(get("ocean_v5_wake_gain", 100), 0, 2000); g_v.oceanV5WakeVs = get("ocean_v5_wake_vs", 1) != 0; g_v.oceanV5WakeShips = std::clamp(get("ocean_v5_wake_ships", 8), 1, 16);
    //   ocean_v5_wake_rate N (replay, tools/render_replay): the wake clock = game ocean time / (N / 1000) instead of the real clock (0); N = the
    //   "game ocean dt / real dt" the game's own log printed x 1000, so a replay that runs faster or slower than the game ages foam and paths alike
    g_v.oceanV5WakeRate = std::clamp(get("ocean_v5_wake_rate", 0), 0, 100000);
    g_v.oceanV5WakeLog = std::max(get("ocean_v5_wake_log", 0), 0);   // N: log the nearest ship's wake constants every N frames (replay diagnosis)
    g_v.oceanV5WakeFoam = std::clamp(get("ocean_v5_wake_foam", 100), 0, 300);
    // V6 (22/12, visual_realism_1222.md J6): ocean_v5_splash_foam=0|1 (1) = shell splashes of the module splash_foam (OP_SPLASH_FOAM) leave a white
    //   disc in the wake foam history (CS_WakeFoam, cbSplash at b5), which ages like the wake foam. Needs ocean_v5_wake=1; does nothing unless the game sends seeds
    g_v.oceanV5SplashFoam = g_v.oceanV5Wake && get("ocean_v5_splash_foam", 1) != 0;
    // wakebuf 19/12 (ocean step 3, MOD\docs\perf\OCEAN_OPT_1219.md), the only wake path: CS_WakeBuf (ocean_v5/wake_buf_cs.hlsl) evaluates the
    //   per-ship wake terms (height, arms, near foam, flow, far wash) once per texel of N camera-centred cascades, only in the 8 x 8 tiles
    //   the sea PS can read this frame, and the sea PS (V5_WAKE=1) samples them (no loop over the ships per pixel, no ini switch).
    //   Tuning: ocean_v5_wakebuf_n N = cascades (3, 1..3), ocean_v5_wakebuf_tex S = texels per side (768, 256..2048, multiple of 8),
    //   ocean_v5_wakebuf_near N = texel of cascade 0 in cm (50; cascade c = 4^c x), ocean_v5_wakebuf_aa N = bake anti-alias length in % of 0.6 x texel (100)
    g_v.oceanV5WakeBufN = std::clamp(get("ocean_v5_wakebuf_n", 3), 1, 3);
    g_v.oceanV5WakeBufTex = std::clamp(get("ocean_v5_wakebuf_tex", 768), 256, 2048) / 8 * 8; g_v.oceanV5WakeBufNear = std::clamp(get("ocean_v5_wakebuf_near", 50), 5, 1000);
    g_v.oceanV5WakeBufAa = std::clamp(get("ocean_v5_wakebuf_aa", 100), 0, 1000);
    // J1 (22/12, owner: blocky / pixelated battleship foam; MOD\docs\proposals\visual_realism_1222.md section 2): the foam history (CS_WakeFoam,
    //   ocean_v5/wake_foam_cs.hlsl) was a constexpr 768 texels x 2 m. ocean_v5_wake_tex S = texels per side (768, 256..2048, multiple of 8),
    //   ocean_v5_wake_texel N = texel in cm (200, 50..400); memory 2 x S^2 x 4 bytes (768: 4.7 MB, 1024: 8.4 MB, 2048: 33.6 MB), CS cost ~ S^2.
    //   Keep S x texel >= ~1500 m (the far wash takes over past the history's edge). Tiers: 768/200 (GTX 1650, default), 1024/150, 2048/75 (3080).
    //   ocean_v5_wake_smooth 0|1 = cubic B-spline read + world-fixed warp of the history in the sea PS (1); the course axis is always blended.
    g_v.oceanV5WakeTex = std::clamp(get("ocean_v5_wake_tex", 768), 256, 2048) / 8 * 8; g_v.oceanV5WakeTexel = std::clamp(get("ocean_v5_wake_texel", 200), 50, 400);
    g_v.oceanV5WakeSmooth = get("ocean_v5_wake_smooth", 1) != 0;
    if (g_v.oceanV5Wake) Log("ship wake buffer: %d cascades of %d x %d, texel %.2f m x 4^c, bake aa %d%%", g_v.oceanV5WakeBufN, g_v.oceanV5WakeBufTex, g_v.oceanV5WakeBufTex,
                             g_v.oceanV5WakeBufNear / 100.0, g_v.oceanV5WakeBufAa);
    if (g_v.oceanV5Wake) Log("ship wake (S2/S3): on, %d ships, old trail %d%%, normal gain %d%%, foam %d%%, vertex height %d, splash foam %d", g_v.oceanV5WakeShips, g_v.oceanV5WakeOld, g_v.oceanV5WakeGain, g_v.oceanV5WakeFoam, g_v.oceanV5WakeVs, g_v.oceanV5SplashFoam);
    if (g_v.oceanV5) { if (g_v.ocean) Log("V5 ocean pass on: overlay %s not used (same shaders)", kOcean[g_v.ocean]); g_v.ocean = 0;
                       Log("V5 ocean pass (V5.1): preset %d, mix %d%%, debug %d, foam bias %d, foam cover %d, sun %d%%, sunvis %d, haze %d, macro %d%%", g_v.oceanV5Preset, g_v.oceanV5Mix, g_v.oceanV5Dbg, g_v.oceanV5Foam, g_v.oceanV5FoamCov, g_v.oceanV5Sun, g_v.oceanV5SunVis, g_v.oceanV5Haze, g_v.oceanV5Macro); }
    if (g_v.ocean) g_overlayDirs.push_back(g_analysis / "shader_overlays" / kOcean[g_v.ocean]);
    {   // V7: render scale in percent (50..100; preset Low 67 / Med 77, High 100) + sharpening 0..100
        static const int kScale[5] = {100, 67, 77, 100, 77};   // 4 = Laptop
        const int pct = std::clamp(get("scale", kScale[g_v.preset]), 50, 100);
        g_rscale = pct / 100.f; g_vSharp = std::clamp(get("sharp", 50), 0, 100) / 100.f;
        //   upscaler=1: FidelityFX FSR 1 (EASU upscale + RCAS sharpen, sharp 0..100 -> 2..0 stops) instead of the own Catmull-Rom + sharpen
        //   cas=N (1..100): FidelityFX CAS sharpening of the frame when there is no render scale (N = CAS sharpness 0.01..1)
        //   taa 22/12: upscaler=off|fsr1|taa|fsr2|dlss (word or 0..4), upscaler_quality=native|quality|balanced|performance|ultra; a temporal
        //   backend is probed first (tmp::configure) and falls back dlss -> fsr2 -> taa -> fsr1 -> off; g_v.upscaler = the one that runs
        //   dlss_linux 23/12: dlss=off|quality|balanced|performance (word or 0..3, the menu's DLSS row): not off = DLSS at that quality, wins over
        //   upscaler= / upscaler_quality= (temporal::applyDlss); the fallback keeps that quality (render size)
        const int upWant = raw.count("upscaler") ? temporal::parseUpscaler(raw["upscaler"].c_str()) : -1;
        g_v.upscaler = upWant >= 0 ? upWant : g_v.preset == 4 ? 1 : 0; g_v.cas = std::clamp(get("cas", 0), 0, 100);
        int q = raw.count("upscaler_quality") ? temporal::parseQuality(raw["upscaler_quality"].c_str()) : -1;
        temporal::applyDlss(raw.count("dlss") ? temporal::parseDlss(raw["dlss"].c_str()) : -1, g_v.upscaler, q);
        if (g_v.upscaler >= temporal::U_TAA) {
            g_v.upscaler = tmp::configure(g_v.upscaler, q >= 0 ? q : temporal::Q_QUALITY, get("upscaler_probe_fail", 0), get("taa_alpha", 10), get("taa_reactive", 200), get("taa_object_px", temporal::kObjectPx1000));   // taa_object_px N: object vectors from N/1000 px of own motion, 0 = none; taa_mip N: percent of the mip bias (tests)
            tmp::g_mipShare = std::clamp(get("taa_mip", 100), 0, 100) / 100.f; tmp::g_plantDepth = get("taa_plant_depth", 0);   // plants, each as before 25.12: 1 = the depth the game has emptied, 2 = the full-size depth nothing was drawn into (both: BSPCHECK temporal_depth FAIL), 3 = no vectors of *indexed* meshes and widened wires
            if (tmpOn()) g_rscale = 1.f / temporal::qualityRatio(tmp::g_quality);
        } else tmp::publishCaps(g_v.upscaler, get("upscaler_probe_fail", 0));   // dlss_linux 23/12: the menu's caps word (TAA / FSR 2 / DLSS offered) without running any
        if (tmpOn()) Log("V7: render scale %.0f%% (upscaler %s, quality %s), sharpen %.2f", g_rscale * 100.f, temporal::upscalerName(g_v.upscaler), temporal::qualityName(tmp::g_quality), g_vSharp);
        else if (pct < 100) Log("V7: render scale %d%%, sharpen %.2f, upscaler %s", pct, g_vSharp, g_v.upscaler ? "FSR1 EASU+RCAS" : "own Catmull-Rom");
        else if (g_v.cas) Log("V7: CAS sharpen %d at native size", g_v.cas);
        g_windowTest = g_panelTest = {}; if (raw.count("panel")) { unsigned a = 0, b = 0; if (sscanf(raw["panel"].c_str(), "%ux%u", &a, &b) == 2 && a >= 320 && b >= 200) g_panelTest = {a, b}; }
        if (raw.count("window")) { unsigned a = 0, b = 0; if (sscanf(raw["window"].c_str(), "%ux%u", &a, &b) == 2 && a >= 320 && b >= 200 && a <= 16384 && b <= 16384) { g_windowTest = {a, b}; g_window = temporal::shownSize(g_windowTest, g_windowTest, g_panelTest); } }   // tests without a screen
        g_plantTwoSteps = get("window_plant", 0) != 0;
    }
    if (get("shipmetal", 0) > 0) g_overlayDirs.push_back(g_analysis / "shader_overlays" / "v_shipmetal");   // ships/guns: GGX + sky/sea reflection (per_pixel_shadow_metal)
    g_v.shadowCull = get("shadow_cull", 0) > 0;                      // R7.1: cull shadow casters outside the cascade / under N texels
    g_v.shadowMinPx = (float)std::clamp(get("shadow_cull", 0), 0, 16); // the value is N (texels); 1 = only outside-the-cascade + < 1 texel
    // B1 R7.3/R7.4 (09/12, CHUA THU trong game): cull of ENGINE draws (paired with an EOP_DRAW / SOP_DRAW) in the host, every
    // target (main view, reflection, shadow cascades): box of the mesh through cWorldMat and cViewProjMat, homogeneous clip test
    //   scene_cull=1   shadow: everything is drawn, the would-be-culled draws get an occlusion query -> "false culls" (pixels)
    //   scene_cull=2   replace: culled draws are not drawn
    //   scene_cull_px=N         also cull draws smaller than N pixels in a normal target (0 = off, lossy)
    //   scene_cull_shadow_px=N  same in the shadow atlas, N texels (default 1: only sub-texel casters, as R7.1 shadow_cull=1)
    //   scene_cull_dist=M       also cull draws whose nearest corner is farther than M (view depth w, perspective only; 0 = off)
    g_v.sceneCull = std::clamp(get("scene_cull", 0), 0, 2);
    g_v.cullAll = get("scene_cull_all", 0) != 0; g_v.cullStat = get("cull_stat", 0) != 0;   // guest64: draws without an engine record too
    g_v.sceneCullPx = (float)std::clamp(get("scene_cull_px", 0), 0, 64);
    g_v.sceneCullShadowPx = (float)std::clamp(get("scene_cull_shadow_px", 1), 0, 64);
    g_v.sceneCullDist = (float)std::max(0, get("scene_cull_dist", 0));
    // debug (08/12, model-fix: diagonal "carbon weave" on the Burke = shadow acne?): the game's shadow pass has no HW bias (D16 atlas)
    //   shadow_off=1      skip every draw into the shadow atlas (atlas stays cleared = fully lit)
    //   shadow_bias=N     add N D16 units of depth bias to shadow-atlas draws;  shadow_slope=S  add S/10 slope-scaled bias
    g_v.dbgShadowOff = get("shadow_off", 0) != 0; g_v.dbgShadowBias = get("shadow_bias", 0); g_v.dbgShadowSlope = get("shadow_slope", 0) / 10.f;
    //   shadow_zbias=N    (the bias that matters: the caster PS writes oDepth, so HW bias does nothing) subtract N/10000 from the
    //                     receivers' shadow z (cShadowMapMat rows c55/c59/c63/c67 .w), depth is 0..1 over the light range (c71)
    g_v.dbgShadowZBias = get("shadow_zbias", 0) / 10000.f;
    // R9 B2 test (08/12): ocean_b2=1 = the host fills the ocean texture from its own pack and ignores the game's uploads of it
    // (replay/offline check of the B2 path before the DLL skips them; in the game the DLL sets OCEAN_DLL_SKIPPED_UPLOAD instead)
    g_v.oceanB2 = get("ocean_b2", 0) != 0;
    g_v.texhd = get("texhd", 0) != 0;   // texhd 09/12: BC7 replacements for DXT1 textures listed in <dir>\manifest.tsv (by fnv1a64 of mip 0)
    // deck blur (08/12): dof=0 = sharp hdrfinalpass_dof (blur weight c81.z / c82.x forced to 0 for that draw only);
    //   lodbias=N = mip LOD bias -N/10 on the samplers the host upgrades to anisotropic (aniso>0, world/ocean/sky passes)
    wrg::g_every = std::max(0, get("white_guard", 30)); wrg::g_heal = get("white_heal", 0); wrg::g_test = get("white_test", 0); wrg::g_minSide = std::clamp(get("white_min_side", 4), 1, 64); wrg::g_minPx = std::max(1, get("white_min_px", 16)); wrg::g_fillPct = std::clamp(get("white_fill", 95), 1, 100); wrg::g_frameDump = get("white_dump", 1); wrg::g_dumpSmall = std::max(0, get("white_dump_small", 0)); wrg::g_attr = get("white_attr", 0); g_nanWatch = std::max(0, get("nan_watch", 0));   // DX11 09/12: white-rect guard (bsp_r4host_wrg.inl)
    // night lights 22/12 (bsp_r4host_night.inl): night_lights=0..8 most lights drawn (0 = off: the game sends none), night_beam=0..300 % glow / beams
    //   in the air, night_steps=4..32 steps per beam, night_probe=1 log lines of the first records / passes
    g_v.nightLights = std::clamp(get("night_lights", 8), 0, 8); g_v.nightBeam = std::clamp(get("night_beam", 100), 0, 300);
    g_v.nightSteps = std::clamp(get("night_steps", 12), 4, 32); g_v.nightProbe = get("night_probe", 0);
    if (g_v.nightLights != 8 || g_v.nightBeam != 100 || g_v.nightSteps != 12) Log("night lights: %d lights, beam %d%%, %d steps", g_v.nightLights, g_v.nightBeam, g_v.nightSteps);
    g_fogSkirt = get("fog_skirt", 1) != 0; fogSkirtCheck();   // skyband 23.12: fog skirt above water in the fog colour (fogSkirtPatch)
    g_v.magenta = get("magenta", 1) != 0;   // DX11 09/12: missing textures drawn magenta + logged (missingTexSrv)
    g_v.postSun = get("post_sun", 0) != 0;
    g_v.sunGlare = std::clamp(get("sun_glare", 100), 0, 300);
    g_v.sunRays = std::clamp(get("sun_rays", 100), 0, 300);
    g_v.sunSea = std::clamp(get("sun_sea", 100), 0, 300);
    g_rtProbe = std::max(0, get("rt_probe", 0));   // RT phase 2: draw log of one frame
    g_rtOpt.mode = get("rt", 0) ? 1 : 0; g_rtOpt.q = get("rt_q", 0); g_rtOpt.mix = get("rt_mix", 1) ? 1 : 0; g_rtOpt.foliage = get("rt_foliage", 1); g_rtOpt.check = get("rt_check", 0);
    g_rtOpt.budget = get("rt_budget", 24); g_rtOpt.trisM = get("rt_tris", 8); g_rtOpt.dbg = get("rt_dbg", 0); g_rtOpt.biasCm = get("rt_bias", 15); g_rtOpt.biasPerKmCm = get("rt_biasd", 60); g_rtOpt.plant = get("rt_plant", 0); g_rtOpt.temporal = get("rt_temporal", 1); g_rtOpt.alphaPct = get("rt_alpha", 6); g_rtOpt.farM = get("rt_far", 2000); g_rtOpt.objMotion = get("rt_motion", 1); g_rtOpt.worker = get("rt_worker", 1); g_rtOpt.eflush = get("rt_eflush", 1); g_rtOpt.dyn = get("rt_dyn", g_rtOpt.q >= 2);   // flags: on at High
    g_rtOpt.dynMax = get("rt_dyn_max", 64); g_rtOpt.dynTrisK = get("rt_dyn_tris", 200); { auto it = kv.find("rt_sunsign"); g_rtOpt.sunSign = it != kv.end() && it->second == 0 ? -1 : 1; }   // rt_sunsign=0 flips (get() maps negatives to the default)
    rtg::publish();   // RT availability for the Video menu (R4Header::reserved[35]), probed once, also with rt=0
    r7post::g_mode = std::clamp(get("post_native", 0), 0, 9);   // R7.4b: native post chain (bsp_r4host_post.inl), 0 off
    g_v.dof = get("dof", 1) != 0 ? 1 : 0; g_v.lodbias = std::clamp(get("lodbias", 0), 0, 20);
    if (!g_v.dof || g_v.lodbias) Log("V: dof %d, aniso-pass LOD bias -%.1f", g_v.dof, g_v.lodbias / 10.f);
    {   // thinaa 22/12 (thin_aa.inl): wires, railings, antennas, mast edges that vanish or crawl at distance / grazing angles.
        //   thin = 0 off, 1 Low (alpha-tested mips keep their coverage + specular AA of the ship gloss), 2 Medium (+ thin parts of ships, guns,
        //   planes and ropes at least 1 px wide, their true coverage through MSAA / TAA), 3 High (min width 1.5 px). Presets: Low 1, Med/High 2, Laptop 1.
        //   thin_wire=N min width N/10 px (0 = off), thin_alpha=N alpha x (1 + mip level x N%), thin_spec=0|1, thin_mode=0 auto|1 MSAA mask|2 stochastic
        //   (for a temporal upscaler)|3 opaque, thin_weight=N coverage x N% (150), thin_world=N thickest part taken as thin in cm, thin_debug=1 paints the widened triangles magenta
        static const int kThin[5] = {0, 1, 2, 2, 1};
        g_v.thin = std::clamp(get("thin", kThin[g_v.preset]), 0, 3);
        g_v.thinWire = std::clamp(get("thin_wire", g_v.thin >= 3 ? 15 : g_v.thin >= 2 ? 10 : 0), 0, 30);
        g_v.thinAlpha = std::clamp(get("thin_alpha", g_v.thin >= 1 ? 25 : 0), 0, 100);
        g_v.thinSpec = get("thin_spec", g_v.thin >= 1 ? 1 : 0) != 0;
        g_v.thinMode = std::clamp(get("thin_mode", 0), 0, 3); g_v.thinWorld = std::clamp(get("thin_world", 40), 1, 200); g_v.thinDebug = get("thin_debug", 0) != 0;
        g_v.thinWeight = std::clamp(get("thin_weight", 150), 50, 400);   // wire coverage x N% (MSAA / stochastic modes)
    }
    if (g_v.dbgShadowOff || g_v.dbgShadowBias || g_v.dbgShadowSlope > 0 || g_v.dbgShadowZBias > 0) Log("V debug: shadow_off %d, shadow bias +%d, slope +%.1f, zbias %.4f", (int)g_v.dbgShadowOff, g_v.dbgShadowBias, g_v.dbgShadowSlope, g_v.dbgShadowZBias);
    {   // B2 render passes (09/12): r7_terrain / r7_weather / r7_gui / r7_post = 0 off, 1 shadow, 2 replace; r7_synth=1 offline
        static const char* kR7[r7g::G_COUNT] = {nullptr, "r7_terrain", "r7_weather", "r7_gui", "r7_post"};
        r7gh::g_on = false;
        for (int g = 1; g < r7g::G_COUNT; g++) { r7gh::g_mode[g] = (uint8_t)std::clamp(get(kR7[g], 0), 0, 2); if (r7gh::g_mode[g]) r7gh::g_on = true; }
        r7gh::g_synth = get("r7_synth", 0) != 0; r7gh::g_synthCheck = get("r7_synth_check", 0) != 0; g_scLevel = get("r7_synth_check", 0); g_scFrame0 = (uint32_t)std::max(0, get("r7_synth_check_frame0", 0)); r7gh::g_synthTailGroups = (uint32_t)std::max(0, get("r7_synth_tail_groups", 8));   // DX11 10/12: synth vs DLL op, offline (bsp_r4replay)
         r7gh::g_mutate = get("r7_mutate", 0); r7gh::g_strict = get("r7_strict", 0); r7gh::g_useTail = get("r7_tail", 1); r7gh::g_every = (uint32_t)std::max(0, get("r7_every", 30));
        if (r7gh::g_on) r7gh::load();
    }
    g_lean = std::clamp(get("lean", 0), 0, 2); Log("V: lean %d", g_lean);
    g_v.skipHidden = get("skip_hidden", 1) != 0;
    g_upBatch = get("up_batch", 1) != 0;              // P-b: batched buffer uploads (pure optimisation, same data)   // present_every > 1: no GPU work for frames that are not shown
    g_directResolve = get("direct_resolve", 1) != 0;
    g_resolveCache = get("resolve_cache", 0) != 0;   // measured 07/12: the game draws into the scene between its StretchRects, ~0.3% hits -> off
    g_dumpAt = get("dump_at", -1);
    Log("V: a2c %d, msaa cap %u, post aa %d", (int)g_v.a2c, g_v.msaa, g_v.aa);
    Log("V: preset %d, aniso %u, soft particles %d, tonemap %d, direct resolve %d, resolve cache %d (from \"%s\")", g_v.preset, g_v.aniso, (int)g_v.soft, g_v.tonemap, (int)g_directResolve, (int)g_resolveCache, s.c_str());
}
static inline bool vAnisoPass(uint8_t pass) { return pass == P_WORLD || pass == P_OCEAN || pass == P_SKY || pass == P_REFLECT || pass == P_UNDERWATER; }

// One slot per frame in flight: the timestamp queries of a frame are read kGpuSlots frames later, when the GPU has long finished them (no stall).
struct GpuFrame { ComPtr<ID3D11Query> disj; std::vector<ComPtr<ID3D11Query>> ts; std::vector<uint8_t> group; std::vector<uint16_t> lab; uint32_t n = 0, frame = 0, draws = 0;
                  uint32_t groupDraws[PG_COUNT] = {}; double frameMs = 0, presentMs = 0; bool open = false, pending = false; };
static constexpr int kGpuSlots = 6; static constexpr uint32_t kGpuMaxStamps = 8192;
namespace audit { static FILE* frames; static uint32_t framesTo; static frameaudit::Row rows[frameaudit::Views]; static unsigned view=frameaudit::Other; }
static GpuFrame g_gf[kGpuSlots]; static int g_gfCur; static bool g_gpuProf; static uint8_t g_gpuPass = P_END;
static FILE* g_gpuCsv; static uint32_t g_gpuTo; static std::string g_gpuCsvPath;   // g_gpuTo: its bit in async_log.h
static double g_gpuWin[PG_COUNT + 1]; static uint32_t g_gpuWinN, g_gpuDisjoint, g_gpuOverflow;   // window for the 10 s log line ([PG_COUNT] = total)
static long long g_gpuLastEnd; static double g_gpuPresentMs;   // CPU side: time of the last frame end (QPC), ms the last Present blocked
static std::vector<float> g_gpuRunMs[PG_COUNT + 1]; static std::vector<float> g_gpuRunFrameMs;   // whole run, for the summary at "gpuprof end"
// guest64 (render_gpu): beside the group also a label = group + target + viewport (renderer/src/host_dx11/gpu_detail.inl), mean over the whole run at "gpuprof end"
static std::vector<std::string> g_labName{"-"}; static std::vector<double> g_labMs{0}; static std::vector<uint64_t> g_labDraws{0}; static uint32_t g_labFrames; static uint16_t g_gpuLab; static uint16_t gpuLabel(uint8_t group, const std::string& ps); static void gpuLabelReport();
static uint16_t gpuLabelId(const std::string& n) { for (size_t i = 1; i < g_labName.size(); i++) if (g_labName[i] == n) return (uint16_t)i; g_labName.push_back(n); g_labMs.push_back(0); g_labDraws.push_back(0); return (uint16_t)(g_labName.size() - 1); }
static double gpuQpcMs(long long a, long long b) { static const double f = [] { LARGE_INTEGER q; QueryPerformanceFrequency(&q); return (double)q.QuadPart; }(); return (b - a) * 1000.0 / f; }
static long long gpuQpc() { LARGE_INTEGER q; QueryPerformanceCounter(&q); return q.QuadPart; }
static void gpuStamp(GpuFrame& f, uint8_t group, uint16_t lab = 0) {
    if (f.n >= kGpuMaxStamps - (group == P_END ? 0 : 1)) { g_gpuOverflow++; return; }   // keep charging the last group (the end stamp always fits)
    if (f.n == f.ts.size()) { D3D11_QUERY_DESC d{D3D11_QUERY_TIMESTAMP, 0}; ComPtr<ID3D11Query> q; if (FAILED(dev->CreateQuery(&d, &q))) return; f.ts.push_back(q); f.group.push_back(0); f.lab.push_back(0); }
    ctx->End(f.ts[f.n].Get()); f.group[f.n] = group; f.lab[f.n] = lab ? lab : group < PG_COUNT ? gpuLabelId(kGroupName[group]) : 0; f.n++; g_gpuPass = group; g_gpuLab = lab;
}
// CSV, one row per frame and group that had GPU time or draws, plus a "total" row:
//   frame, pass, gpu_ms, draws, frame_ms (CPU: time between two frame ends on the renderer thread), present_ms (CPU: time Present blocked)
static void gpuCollect(GpuFrame& f) {   // blocking only in theory: the slot is kGpuSlots frames old
    f.pending = false;
    D3D11_QUERY_DATA_TIMESTAMP_DISJOINT dj{};
    const ULONGLONG t0 = GetTickCount64();
    while (ctx->GetData(f.disj.Get(), &dj, sizeof dj, audit::frames ? D3D11_ASYNC_GETDATA_DONOTFLUSH : 0) != S_OK) { if (audit::frames || GetTickCount64() - t0 > 500) { g_gpuDisjoint++; return; } Sleep(0); }
    if (dj.Disjoint || !dj.Frequency || f.n < 2) { g_gpuDisjoint++; return; }
    std::vector<uint64_t> t(f.n);
    for (uint32_t i = 0; i < f.n; i++) while (ctx->GetData(f.ts[i].Get(), &t[i], 8, audit::frames ? D3D11_ASYNC_GETDATA_DONOTFLUSH : 0) != S_OK) { if (audit::frames || GetTickCount64() - t0 > 500) { g_gpuDisjoint++; return; } Sleep(0); }
    double ms[PG_COUNT] = {}; const double toMs = 1000.0 / (double)dj.Frequency;
    for (uint32_t i = 0; i + 1 < f.n; i++) if (f.group[i] < PG_COUNT && t[i + 1] >= t[i]) { ms[f.group[i]] += (t[i + 1] - t[i]) * toMs; g_labMs[f.lab[i]] += (t[i + 1] - t[i]) * toMs; }
    const double total = t[f.n - 1] >= t[0] ? (t[f.n - 1] - t[0]) * toMs : 0;
    if (g_labFrames == 120) {   // oceanopt 19/12: the order of the GPU work in one frame (stamp by stamp), once per run
        Log("gpuseq frame %u: %u stamps, %.3f ms", f.frame, f.n, total);
        for (uint32_t i = 0; i + 1 < f.n; i++) Log("gpuseq %4u %8.3f ms  %s", i, t[i + 1] >= t[i] ? (t[i + 1] - t[i]) * toMs : 0.0, f.lab[i] < g_labName.size() ? g_labName[f.lab[i]].c_str() : "?");
    }
    for (int i = 0; i < PG_COUNT; i++) { g_gpuWin[i] += ms[i]; g_gpuRunMs[i].push_back((float)ms[i]); }
    g_gpuWin[PG_COUNT] += total; g_gpuRunMs[PG_COUNT].push_back((float)total); g_gpuRunFrameMs.push_back((float)f.frameMs); g_gpuWinN++; g_labFrames++;
    if (!g_gpuCsv) return;
    for (int i = 0; i < PG_COUNT; i++)
        if (ms[i] > 0 || f.groupDraws[i]) x32::alog::print(g_gpuTo, "%u,%s,%.4f,%u,%.3f,%.3f", f.frame, kGroupName[i], ms[i], f.groupDraws[i], f.frameMs, f.presentMs);
    x32::alog::print(g_gpuTo, "%u,total,%.4f,%u,%.3f,%.3f", f.frame, total, f.draws, f.frameMs, f.presentMs);
}
static void gpuRunSummary() {   // log: mean and p95 GPU ms per group over the whole run, against the CPU frame time
    const size_t n = g_gpuRunFrameMs.size(); if (!n) return;
    auto stat = [](std::vector<float> v, double& mean, double& p95) { double s = 0; for (float x : v) s += x; mean = s / v.size(); std::sort(v.begin(), v.end()); p95 = v[std::min(v.size() - 1, v.size() * 95 / 100)]; };
    double fm, fp, tm, tp; stat(g_gpuRunFrameMs, fm, fp); stat(g_gpuRunMs[PG_COUNT], tm, tp);
    Log("gpuprof summary over %zu frames: CPU frame %.2f ms (p95 %.2f), GPU total %.2f ms (p95 %.2f) = %.0f%% of the frame", n, fm, fp, tm, tp, fm > 0 ? 100 * tm / fm : 0);
    for (int i = 0; i < PG_COUNT; i++) { double m, p; stat(g_gpuRunMs[i], m, p); if (m >= 0.005) Log("gpuprof   %-12s %7.3f ms  p95 %7.3f  %5.1f%% of the frame", kGroupName[i], m, p, fm > 0 ? 100 * m / fm : 0); }
    for (auto& v : g_gpuRunMs) v.clear(); g_gpuRunFrameMs.clear();
}
static void gpuOpen(const std::string& path) {
    if (g_gpuCsv) { x32::alog::close_file(g_gpuTo); fclose(g_gpuCsv); }
    g_gpuCsvPath = path; g_gpuCsv = nullptr; fopen_s(&g_gpuCsv, path.c_str(), "wb");
    if (g_gpuCsv) fputs("frame,pass,gpu_ms,draws,frame_ms,present_ms\r\n", g_gpuCsv);
    g_gpuTo = x32::alog::add_file(g_gpuCsv, "gpuprof", x32::alog::CrLf);
    if (!audit::frames && g_passByName.empty()) loadPassMap();
    g_gpuProf = true; g_gpuLastEnd = 0;
    if (!audit::frames) for (auto& s : g_shaders) if (s.second.stage == 1) { auto it = g_passByName.find(s.second.name); s.second.pass = it == g_passByName.end() ? P_WORLD : it->second; s.second.prof = PG_UNSET; }
    Log("gpuprof: on -> %s", g_gpuCsv ? path.c_str() : "(log only: cannot write the CSV)");
}
static void gpuFlush(bool close) {
    for (int k = 1; k <= kGpuSlots; k++) { GpuFrame& f = g_gf[(g_gfCur + k) % kGpuSlots]; if (f.pending) gpuCollect(f); }
    if (g_gpuCsv && close) { x32::alog::put(g_gpuTo, "#end", 4); x32::alog::close_file(g_gpuTo); fclose(g_gpuCsv); g_gpuCsv = nullptr; g_gpuTo = 0; }
    if (close) { gpuLabelReport(); gpuRunSummary(); }
}
static inline void gpuMark(uint8_t group, uint16_t lab = 0) {
    if (!g_gpuProf) return;
    GpuFrame& f = g_gf[g_gfCur];
    if (!f.open) {
        if (f.pending) gpuCollect(f);
        if (!f.disj) { D3D11_QUERY_DESC d{D3D11_QUERY_TIMESTAMP_DISJOINT, 0}; if (FAILED(dev->CreateQuery(&d, &f.disj))) { g_gpuProf = false; return; } }
        ctx->Begin(f.disj.Get()); f.n = 0; f.draws = 0; std::fill(std::begin(f.groupDraws), std::end(f.groupDraws), 0u); f.open = true; g_gpuPass = P_END;
    }
    if (group != g_gpuPass || lab != g_gpuLab) gpuStamp(f, group, lab);
}
// GPU work the host adds itself (sea wave tile CS, wake CS): charged to its own group, then back to the group of the draw around it
struct GpuSection {
    uint8_t group; uint16_t lab;
    explicit GpuSection(uint8_t g) : group(g_gpuPass), lab(g_gpuLab) { gpuMark(g); }
    ~GpuSection() { if (group < PG_COUNT) gpuMark(group, lab); }
};
static void gpuFrameEnd(uint32_t frame) {
    if (!g_gpuProf) return;
    const long long now = gpuQpc(); const double frameMs = g_gpuLastEnd ? gpuQpcMs(g_gpuLastEnd, now) : 0; g_gpuLastEnd = now;
    GpuFrame& f = g_gf[g_gfCur];
    if (!f.open) return;
    gpuStamp(f, P_END); ctx->End(f.disj.Get()); f.frame = frame; f.frameMs = frameMs; f.presentMs = g_gpuPresentMs; f.open = false; f.pending = true; g_gpuPresentMs = 0;
    g_gfCur = (g_gfCur + 1) % kGpuSlots;
}
#include "hitch_host_pre.inl"
namespace wakeh { static bool patchVs(Shader& s); }   // ship wake S2 (bsp_r4host_wake.inl)
namespace thin { static bool patchPs(Shader& s); }   // thinaa: thin details (thin_aa.inl)
// blob, object, inputs of the shader s.name with the options of this session. Runs on the threads of the pool and, before they are through, on the renderer's: no immediate context here
static bool makeShader(Shader& s) {
    std::string file = s.name + ".hlsl";
    for (auto it = g_overlayDirs.rbegin(); it != g_overlayDirs.rend() && !s.blob; ++it) {   // T4/V: SM5 built from edited .shfx (R8), same contract
        const fs::path p = *it / (s.name + ".cso"); std::error_code ec;
        if (!fs::exists(p, ec)) continue;
        if (s.stage == 1 && depthPackText(readText(g_analysis / "shaders_sm5" / file))) { Log("shader %s: overlay %s not taken (finished code, stores 20 km as depth 0)", s.name.c_str(), it->string().c_str()); break; }
        if (SUCCEEDED(bspReadBlob(p, &s.blob))) { s.top = 256; Log("shader %s from overlay %s", s.name.c_str(), it->string().c_str()); }
    }
    if (g_v.oceanV5 && s.stage == 1) {   // V5 ocean pass: the four ocean PS have the same code (same contract: DX9V, b0, b1, t0..t6)
        if (s.name == "ocean0F3.pso" || s.name == "ocean0T3.pso" || s.name == "ocean_vertexsampler0F3.pso" || s.name == "ocean_vertexsampler0T3.pso") {
            s.blob.Reset(); s.v5 = 1; s.top = 256;
            const sealook::Blob& lb = sealook::ps(sealook::kBase, g_v.oceanV5Look);   // lookrender: Off = g_psOceanV5
            if (SUCCEEDED(bspCreateBlob(lb.n, &s.blob))) memcpy(s.blob->GetBufferPointer(), lb.p, lb.n);
            Log("V5 ocean pass: %s -> PS_OceanV5 (%zu bytes)%s%s", s.name.c_str(), lb.n, g_v.oceanV5Look ? ", ocean_v5_look " : "", g_v.oceanV5Look ? sealook::name(g_v.oceanV5Look) : "");
        } else if (s.name.rfind("oceanheightmapgen", 0) == 0) s.v5 = 2;
    }
    if (g_v.oceanV5Wake && g_v.oceanV5WakeVs && s.stage == 0 && (s.name == "ocean_vertexsampler0F3.vso" || s.name == "ocean_vertexsampler0T3.vso"))
        if (wakeh::patchVs(s)) s.v5 = 3;   // ship wake S2: the sea VS lifts the water by the wake height
    if (!s.blob && !s.v5 && s.stage == 1) thin::patchPs(s);   // thinaa: wire coverage / alpha mip scale / specular AA (own cache cso_thin)
    if (!s.blob) s.blob = compileCached(file, s.stage ? "ps_5_0" : "vs_5_0");
    if (!s.blob) return false;
    if (dev) {   // no device: a check that only wants the request (shader_sweep.inl, shader_prewarm_check.inl)
        hh::DriverTimer _dt; const void* code = s.blob->GetBufferPointer(); const size_t n = s.blob->GetBufferSize();
        if (FAILED(s.stage ? dev->CreatePixelShader(code, n, nullptr, &s.ps) : dev->CreateVertexShader(code, n, nullptr, &s.vs))) return false;
    }
    if (s.stage == 0 && !shaderInputs(s.blob.Get(), s.inputs, s.name)) return false;
    std::string src = readText(g_analysis / "shaders_sm5" / file);
    s.cmpMask |= hh::cmpMaskFast(src);
    s.ok = true;
    return true;
}
static bool prepareShader(Shader& s) {   // a draw: from the pool (hitch_host_pre.inl)
    if (s.tried) return s.ok;
    s.tried = true;
    if (s.name.empty()) return false;
    hh::CreateTimer _ct(&hh::g_createQ); ++hh::g_createShaders;
    return hh::fetch(s);
}
// VS with integer vertex inputs (UBYTE4 / SHORT2 / SHORT4 have no float conversion in the D3D11 input assembler):
// recompile with those VSIN members declared int4/uint4 (the body's "float4 vN = IN.vN" converts like DX9 did).
static ID3D11VertexShader* vsVariant(Shader& s, const std::string& key, const std::map<std::string, const char*>& types, ID3DBlob** blobOut) {
    auto it = s.intVariants.find(key);
    if (it == s.intVariants.end()) {
        hh::CreateTimer _ct(&hh::g_createQ); if (!hh::t_pre) ++hh::g_createVariants;
        hh::Making _mk("var:" + s.name);
        ComPtr<ID3DBlob> b; ComPtr<ID3D11VertexShader> v;
        // look_terrain: the variant has the haze of its plain shader (the bushes have integer normals: without it they stood dark in the hazed land)
        const std::string file = s.name + ".hlsl";
        for (bool look = lookt::levelFor(file) > 0;; look = false) {
        std::string src = vsText(file), err;
        if (look && !lookt::patchVs(src, err)) { Log("look_terrain: %s (integer inputs) not patched (%s): stock shader", file.c_str(), err.c_str()); lookt::failed(file); continue; }
        for (auto& t : types) {
            std::regex re("float4 (v\\d+) : " + t.first + ";");
            src = std::regex_replace(src, re, std::string(t.second) + " $1 : " + t.first + ";");
        }
        b = compileByText("cso_int", s.name, src, "vs_5_0", s.name + "|" + key);
        if (b && look) Log("look_terrain: %s patched (integer inputs)", file.c_str());
        if (b || !look) break;
        Log("lookrender: %s (integer inputs) did not compile: stock shader", file.c_str()); lookt::failed(file);
        }
        if (b && dev) { hh::DriverTimer _dt; dev->CreateVertexShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &v); }   // no device: shader_sweep.inl
        it = s.intVariants.emplace(key, std::make_pair(v, b)).first;
    }
    *blobOut = it->second.second.Get();
    return it->second.first.Get();
}

// ------------------------------------------------------------------ formats
enum Conv { CV_NONE, CV_L8, CV_A8L8, CV_L16, CV_RGB24, CV_X8B8G8R8, CV_A4R4G4B4, CV_X4R4G4B4, CV_X1R5G5B5, CV_A2R10G10B10, CV_V8U8, CV_G16R16 };
struct FmtMap { DXGI_FORMAT res = DXGI_FORMAT_UNKNOWN, lin = DXGI_FORMAT_UNKNOWN, srgb = DXGI_FORMAT_UNKNOWN, dsv = DXGI_FORMAT_UNKNOWN; Conv conv = CV_NONE; uint32_t srcBpb = 0, dstBpb = 0, bw = 1; bool depth = false, null = false; };
static FmtMap mapFormat(uint32_t f) {
    FmtMap m;
    auto set = [&](DXGI_FORMAT r, DXGI_FORMAT l, DXGI_FORMAT s, uint32_t sb, uint32_t db, Conv c = CV_NONE, uint32_t bw = 1) { m.res = r; m.lin = l; m.srgb = s; m.srcBpb = sb; m.dstBpb = db; m.conv = c; m.bw = bw; };
    switch (f) {
    case D3DFMT_A8R8G8B8: set(DXGI_FORMAT_B8G8R8A8_TYPELESS, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_FORMAT_B8G8R8A8_UNORM_SRGB, 4, 4); break;
    case D3DFMT_X8R8G8B8: set(DXGI_FORMAT_B8G8R8X8_TYPELESS, DXGI_FORMAT_B8G8R8X8_UNORM, DXGI_FORMAT_B8G8R8X8_UNORM_SRGB, 4, 4); break;
    case D3DFMT_A8B8G8R8: set(DXGI_FORMAT_R8G8B8A8_TYPELESS, DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_FORMAT_R8G8B8A8_UNORM_SRGB, 4, 4); break;
    case D3DFMT_X8B8G8R8: set(DXGI_FORMAT_R8G8B8A8_TYPELESS, DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_FORMAT_R8G8B8A8_UNORM_SRGB, 4, 4, CV_X8B8G8R8); break;
    case D3DFMT_R8G8B8: set(DXGI_FORMAT_B8G8R8A8_TYPELESS, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_FORMAT_B8G8R8A8_UNORM_SRGB, 3, 4, CV_RGB24); break;
    case D3DFMT_R5G6B5: set(DXGI_FORMAT_B5G6R5_UNORM, DXGI_FORMAT_B5G6R5_UNORM, DXGI_FORMAT_UNKNOWN, 2, 2); break;
    case D3DFMT_A1R5G5B5: set(DXGI_FORMAT_B5G5R5A1_UNORM, DXGI_FORMAT_B5G5R5A1_UNORM, DXGI_FORMAT_UNKNOWN, 2, 2); break;
    case D3DFMT_X1R5G5B5: set(DXGI_FORMAT_B8G8R8A8_TYPELESS, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_FORMAT_B8G8R8A8_UNORM_SRGB, 2, 4, CV_X1R5G5B5); break;
    case D3DFMT_A4R4G4B4: set(DXGI_FORMAT_B8G8R8A8_TYPELESS, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_FORMAT_B8G8R8A8_UNORM_SRGB, 2, 4, CV_A4R4G4B4); break;
    case D3DFMT_X4R4G4B4: set(DXGI_FORMAT_B8G8R8A8_TYPELESS, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_FORMAT_B8G8R8A8_UNORM_SRGB, 2, 4, CV_X4R4G4B4); break;
    case D3DFMT_A2B10G10R10: set(DXGI_FORMAT_R10G10B10A2_UNORM, DXGI_FORMAT_R10G10B10A2_UNORM, DXGI_FORMAT_UNKNOWN, 4, 4); break;
    case D3DFMT_A2R10G10B10: set(DXGI_FORMAT_R10G10B10A2_UNORM, DXGI_FORMAT_R10G10B10A2_UNORM, DXGI_FORMAT_UNKNOWN, 4, 4, CV_A2R10G10B10); break;
    case D3DFMT_A8: set(DXGI_FORMAT_A8_UNORM, DXGI_FORMAT_A8_UNORM, DXGI_FORMAT_UNKNOWN, 1, 1); break;
    case D3DFMT_L8: set(DXGI_FORMAT_R8G8B8A8_TYPELESS, DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_FORMAT_R8G8B8A8_UNORM_SRGB, 1, 4, CV_L8); break;
    case D3DFMT_A8L8: set(DXGI_FORMAT_R8G8B8A8_TYPELESS, DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_FORMAT_R8G8B8A8_UNORM_SRGB, 2, 4, CV_A8L8); break;
    case D3DFMT_L16: set(DXGI_FORMAT_R16G16B16A16_UNORM, DXGI_FORMAT_R16G16B16A16_UNORM, DXGI_FORMAT_UNKNOWN, 2, 8, CV_L16); break;
    case D3DFMT_V8U8: set(DXGI_FORMAT_R8G8B8A8_SNORM, DXGI_FORMAT_R8G8B8A8_SNORM, DXGI_FORMAT_UNKNOWN, 2, 4, CV_V8U8); break;
    case D3DFMT_Q8W8V8U8: set(DXGI_FORMAT_R8G8B8A8_SNORM, DXGI_FORMAT_R8G8B8A8_SNORM, DXGI_FORMAT_UNKNOWN, 4, 4); break;
    case D3DFMT_G16R16: set(DXGI_FORMAT_R16G16B16A16_UNORM, DXGI_FORMAT_R16G16B16A16_UNORM, DXGI_FORMAT_UNKNOWN, 4, 8, CV_G16R16); break;
    case D3DFMT_A16B16G16R16: set(DXGI_FORMAT_R16G16B16A16_UNORM, DXGI_FORMAT_R16G16B16A16_UNORM, DXGI_FORMAT_UNKNOWN, 8, 8); break;
    case D3DFMT_R16F: set(DXGI_FORMAT_R16_FLOAT, DXGI_FORMAT_R16_FLOAT, DXGI_FORMAT_UNKNOWN, 2, 2); break;
    case D3DFMT_G16R16F: set(DXGI_FORMAT_R16G16_FLOAT, DXGI_FORMAT_R16G16_FLOAT, DXGI_FORMAT_UNKNOWN, 4, 4); break;
    case D3DFMT_A16B16G16R16F: set(DXGI_FORMAT_R16G16B16A16_FLOAT, DXGI_FORMAT_R16G16B16A16_FLOAT, DXGI_FORMAT_UNKNOWN, 8, 8); break;
    case D3DFMT_R32F: set(DXGI_FORMAT_R32_FLOAT, DXGI_FORMAT_R32_FLOAT, DXGI_FORMAT_UNKNOWN, 4, 4); break;
    case D3DFMT_G32R32F: set(DXGI_FORMAT_R32G32_FLOAT, DXGI_FORMAT_R32G32_FLOAT, DXGI_FORMAT_UNKNOWN, 8, 8); break;
    case D3DFMT_A32B32G32R32F: set(DXGI_FORMAT_R32G32B32A32_FLOAT, DXGI_FORMAT_R32G32B32A32_FLOAT, DXGI_FORMAT_UNKNOWN, 16, 16); break;
    case D3DFMT_DXT1: set(DXGI_FORMAT_BC1_TYPELESS, DXGI_FORMAT_BC1_UNORM, DXGI_FORMAT_BC1_UNORM_SRGB, 8, 8, CV_NONE, 4); break;
    case D3DFMT_DXT2: case D3DFMT_DXT3: set(DXGI_FORMAT_BC2_TYPELESS, DXGI_FORMAT_BC2_UNORM, DXGI_FORMAT_BC2_UNORM_SRGB, 16, 16, CV_NONE, 4); break;
    case D3DFMT_DXT4: case D3DFMT_DXT5: set(DXGI_FORMAT_BC3_TYPELESS, DXGI_FORMAT_BC3_UNORM, DXGI_FORMAT_BC3_UNORM_SRGB, 16, 16, CV_NONE, 4); break;
    case MAKEFOURCC('A', 'T', 'I', '1'): set(DXGI_FORMAT_BC4_UNORM, DXGI_FORMAT_BC4_UNORM, DXGI_FORMAT_UNKNOWN, 8, 8, CV_NONE, 4); break;
    case MAKEFOURCC('A', 'T', 'I', '2'): set(DXGI_FORMAT_BC5_UNORM, DXGI_FORMAT_BC5_UNORM, DXGI_FORMAT_UNKNOWN, 16, 16, CV_NONE, 4); break;
    case D3DFMT_D16: case MAKEFOURCC('D', 'F', '1', '6'):
        set(DXGI_FORMAT_R16_TYPELESS, DXGI_FORMAT_R16_UNORM, DXGI_FORMAT_UNKNOWN, 2, 2); m.dsv = DXGI_FORMAT_D16_UNORM; m.depth = true; break;
    case D3DFMT_D24S8: case D3DFMT_D24X8: case D3DFMT_D24X4S4: case MAKEFOURCC('I', 'N', 'T', 'Z'): case MAKEFOURCC('D', 'F', '2', '4'):
        set(DXGI_FORMAT_R24G8_TYPELESS, DXGI_FORMAT_R24_UNORM_X8_TYPELESS, DXGI_FORMAT_UNKNOWN, 4, 4); m.dsv = DXGI_FORMAT_D24_UNORM_S8_UINT; m.depth = true; break;
    case D3DFMT_D32: case D3DFMT_D32F_LOCKABLE:
        set(DXGI_FORMAT_R32_TYPELESS, DXGI_FORMAT_R32_FLOAT, DXGI_FORMAT_UNKNOWN, 4, 4); m.dsv = DXGI_FORMAT_D32_FLOAT; m.depth = true; break;
    case MAKEFOURCC('N', 'U', 'L', 'L'): m.null = true; break;
    default: break;
    }
    return m;
}
static void convertRow(Conv c, const uint8_t* s, uint8_t* d, uint32_t px) {
    for (uint32_t i = 0; i < px; i++) {
        switch (c) {
        case CV_L8: d[4 * i] = d[4 * i + 1] = d[4 * i + 2] = s[i]; d[4 * i + 3] = 255; break;
        case CV_A8L8: d[4 * i] = d[4 * i + 1] = d[4 * i + 2] = s[2 * i]; d[4 * i + 3] = s[2 * i + 1]; break;
        case CV_L16: { uint16_t v; memcpy(&v, s + 2 * i, 2); uint16_t o[4] = {v, v, v, 65535}; memcpy(d + 8 * i, o, 8); } break;
        case CV_RGB24: d[4 * i] = s[3 * i]; d[4 * i + 1] = s[3 * i + 1]; d[4 * i + 2] = s[3 * i + 2]; d[4 * i + 3] = 255; break;
        case CV_X8B8G8R8: memcpy(d + 4 * i, s + 4 * i, 3); d[4 * i + 3] = 255; break;
        case CV_A4R4G4B4: case CV_X4R4G4B4: { uint16_t v; memcpy(&v, s + 2 * i, 2);
            d[4 * i] = (uint8_t)((v & 15) * 17); d[4 * i + 1] = (uint8_t)(((v >> 4) & 15) * 17); d[4 * i + 2] = (uint8_t)(((v >> 8) & 15) * 17);
            d[4 * i + 3] = c == CV_A4R4G4B4 ? (uint8_t)((v >> 12) * 17) : 255; } break;
        case CV_X1R5G5B5: { uint16_t v; memcpy(&v, s + 2 * i, 2);
            d[4 * i] = (uint8_t)((v & 31) * 255 / 31); d[4 * i + 1] = (uint8_t)(((v >> 5) & 31) * 255 / 31); d[4 * i + 2] = (uint8_t)(((v >> 10) & 31) * 255 / 31); d[4 * i + 3] = 255; } break;
        case CV_A2R10G10B10: { uint32_t v; memcpy(&v, s + 4 * i, 4); uint32_t r = (v >> 20) & 1023, g = (v >> 10) & 1023, b = v & 1023, a = v >> 30;
            uint32_t o = r | (g << 10) | (b << 20) | (a << 30); memcpy(d + 4 * i, &o, 4); } break;
        case CV_V8U8: d[4 * i] = s[2 * i]; d[4 * i + 1] = s[2 * i + 1]; d[4 * i + 2] = 127; d[4 * i + 3] = 127; break;
        case CV_G16R16: { uint16_t o[4]; memcpy(o, s + 4 * i, 4); o[2] = o[3] = 65535; memcpy(d + 8 * i, o, 8); } break;
        default: break;
        }
    }
}

static std::string texDesc(uint32_t id);
// ------------------------------------------------------------------ resources
struct Res {
    uint32_t type = 0, w = 0, h = 0, d = 1, levels = 1, usage = 0, fmt = 0, pool = 0, w11 = 0, h11 = 0;
    FmtMap fm; bool isBuf = false; uint32_t bytes = 0, ibFmt = 0, uploads = 0, copiesIn = 0;
    std::vector<uint8_t> cpu;               // R6: CPU copy of a static buffer (null device), served by OP_READBACK
    uint64_t upMask = 0;                    // levels that received an upload (diagnostic: sampled but never filled)
    uint32_t rtCpuFrame = 0;                // RT phase 5: frame from which a DYNAMIC buffer's uploads are mirrored in cpu (RT asked for it: instance rows)
    std::vector<uint64_t> rtCov;            // RT 23.12: 256-byte blocks of a mirrored DYNAMIC buffer written since its mirror started (a dynamic vertex range is traced only when covered)
    bool warnedNoUp = false; uint32_t objPend = 0;   // objPend: a waiting vector draw uses this buffer (tmp::g_objSerial)
    uint32_t samples = 1;                   // MSAA surfaces (render targets / depth): no SRV, read through resolve()
    ComPtr<ID3D11Texture2D> resolved; ComPtr<ID3D11ShaderResourceView> resolvedSrv;
    bool rsvDirty = true;                   // written since the last resolve (draw / clear / fill / copy into it)
    ComPtr<ID3D11Resource> tex; ComPtr<ID3D11Buffer> buf;
    ComPtr<ID3D11ShaderResourceView> srv, srvSrgb;
    ComPtr<ID3D11ShaderResourceView> hdSrv, hdSrvSrgb;   // texhd: BC7 replacement bound instead of srv/srvSrgb
    uint64_t hdHash = 0; uint32_t hdNextRow = ~0u;       // texhd: running fnv1a64 over the mip 0 rows (uploads may come in pieces)
    std::map<uint32_t, ComPtr<ID3D11RenderTargetView>> rtv, rtvSrgb;
    std::map<uint32_t, ComPtr<ID3D11DepthStencilView>> dsv;
    uint32_t sub(uint32_t face, uint32_t level) const { return level + face * levels; }
};
struct SurfRef { uint32_t res, face, level; };
// by id: the ids count up from a small number (d3d9/ring.cpp new_id), a plain table instead of a hash map (9 % of the time in heavy battles)
struct ResTable {
    std::vector<std::unique_ptr<Res>> v;
    std::unique_ptr<Res>& operator[](uint32_t id) { if (id >= v.size()) v.resize(std::max<size_t>(id + 1, v.size() * 2)); return v[id]; }
    Res* get(uint32_t id) const { return id < v.size() ? v[id].get() : nullptr; }
    void erase(uint32_t id) { if (id < v.size()) v[id].reset(); }
};
static ResTable g_res;
static std::unordered_map<uint32_t, SurfRef> g_surf;
static std::unordered_map<uint32_t, std::vector<D3DVERTEXELEMENT9>> g_decls;

// guest64, [v] lean=1: less processor time per draw (14/12). 1 = no clock reads per record, sets that change nothing are dropped, object look-ups kept per slot, only the constants a shader reads are copied.
// 2 = also no mirror for the r7s decoder (the x64 program sends none of its records; recordings of the 32-bit DLL need it). 0 = as before. Records go through fastRec() near routeRec.
static uint32_t g_staticUps;   // writes into static buffers so far (RT: a caster drawn again after one is a new caster)
static uint32_t g_resGen = 1, g_rsGen = 1, g_texSlots; static bool g_vscPart, g_pscPart; static uint32_t g_vscLow = 256, g_pscLow = 256;
static inline Res* res(uint32_t id) { return g_res.get(id); }
struct ResSlot { uint32_t id = ~0u, gen = 0; Res* r = nullptr; };
static inline Res* resC(uint32_t id, ResSlot& c) { if (c.id != id || c.gen != g_resGen) { c.r = res(id); c.id = id; c.gen = g_resGen; } return c.r; }
static Res* surfRes(uint32_t sid, SurfRef* out = nullptr) {
    auto it = g_surf.find(sid); if (it == g_surf.end()) return nullptr;
    if (out) *out = it->second;
    return res(it->second.res);
}

// MSAA: the game asks D3D9 for 8 samples on its back buffer, auto depth and the HDR scene surface. Count actually used:
// min(asked, [r4] msaa via the header), lowered until D3D11 supports it for the format.
static uint32_t g_msaaMax = 8, g_msaaCap = 8;   // g_msaaCap: the launcher's (R4Header::msaaMax); g_msaaMax: the smaller of it and the menu's
static bool msaaOk(DXGI_FORMAT f, uint32_t n) { UINT q = 0; return SUCCEEDED(dev->CheckMultisampleQualityLevels(f, n, &q)) && q; }
static bool msaaCard(uint32_t n) {   // the scene's surfaces must all have the same count, else nothing can be drawn into them
    static int8_t known[9]; if (n > 8) return false;
    if (!known[n]) known[n] = msaaOk(DXGI_FORMAT_B8G8R8X8_UNORM, n) && msaaOk(DXGI_FORMAT_R16G16B16A16_FLOAT, n) && msaaOk(DXGI_FORMAT_D24_UNORM_S8_UINT, n) ? 1 : -1;
    return known[n] > 0;
}
static bsp::msaa::Ask msaaAsk(uint32_t gameType) { return {gameType, (uint32_t)std::max(0, (int)g_v.msaa), g_msaaCap, tmpOn()}; }
static uint32_t msaaCount(uint32_t d3d9Type, DXGI_FORMAT f) {
    return bsp::msaa::samples(msaaAsk(d3d9Type), [f](uint32_t n) { return msaaCard(n) && msaaOk(f, n); });   // taa 22/12: 1 while a temporal backend runs
}
// New render targets and depth buffers are cleared to 0: D3D11 leaves their memory undefined (old GPU data), DXVK and
// the D3D9 drivers give zeros. The game samples parts of some targets it never drew (07/12: colour specks on ship decks).
static void clearNew(Res* r) {
    if (!r->tex || r->type == RT_VOLUME) return;
    D3D11_TEXTURE2D_DESC d; ((ID3D11Texture2D*)r->tex.Get())->GetDesc(&d);
    const float zero[4] = {};
    for (UINT mip = 0; mip < d.MipLevels; mip++) {
        if (d.BindFlags & D3D11_BIND_RENDER_TARGET) {
            D3D11_RENDER_TARGET_VIEW_DESC v{}; v.Format = r->fm.lin;
            if (d.SampleDesc.Count > 1) v.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DMSARRAY, v.Texture2DMSArray.ArraySize = d.ArraySize;
            else { v.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DARRAY; v.Texture2DArray.MipSlice = mip; v.Texture2DArray.ArraySize = d.ArraySize; }
            ComPtr<ID3D11RenderTargetView> x; if (SUCCEEDED(dev->CreateRenderTargetView(r->tex.Get(), &v, &x))) ctx->ClearRenderTargetView(x.Get(), zero);
        }
        if (d.BindFlags & D3D11_BIND_DEPTH_STENCIL) {
            D3D11_DEPTH_STENCIL_VIEW_DESC v{}; v.Format = r->fm.dsv;
            if (d.SampleDesc.Count > 1) v.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DMSARRAY, v.Texture2DMSArray.ArraySize = d.ArraySize;
            else { v.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY; v.Texture2DArray.MipSlice = mip; v.Texture2DArray.ArraySize = d.ArraySize; }
            ComPtr<ID3D11DepthStencilView> x; if (SUCCEEDED(dev->CreateDepthStencilView(r->tex.Get(), &v, &x))) ctx->ClearDepthStencilView(x.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 0.0f, 0);
        }
        if (d.SampleDesc.Count > 1) break;
    }
}
static bool nativeScreen() { return (g_v.upscaler == 1 && g_rscale < 1.f) || tmpOn(); }   // taa 22/12: a temporal upscaler always resolves at the screen pass
static uint32_t g_bbW = 1280, g_bbH = 720; static temporal::Size2 screenSize();
static temporal::Size2 pictureSize() { return temporal::outputSize({g_bbW, g_bbH}, temporal::renderSize2({g_bbW, g_bbH}, g_rscale), g_plantTwoSteps ? temporal::Size2{} : g_window, g_v.upscaler); }
static bool createTexture(uint32_t id, const TexRec& t) {
    g_resGen++;
    auto r = std::make_unique<Res>();
    r->type = t.type; r->w = t.width; r->h = t.height; r->d = std::max(1u, t.depth); r->levels = std::max(1u, t.levels); r->usage = t.usage; r->fmt = t.format; r->pool = t.pool;
    r->fm = mapFormat(t.format);
    if (r->fm.null) { g_res[id] = std::move(r); return true; }
    if (r->fm.res == DXGI_FORMAT_UNKNOWN) { WARN_ONCE("fmt" + std::to_string(t.format), "texture format %u (0x%08X) not supported - not mirrored", t.format, t.format); g_res[id] = std::move(r); return false; }
    const bool rtUse = (t.usage & D3DUSAGE_RENDERTARGET) || t.type == RT_SURF_RT, dsUse = (t.usage & D3DUSAGE_DEPTHSTENCIL) || t.type == RT_SURF_DS || r->fm.depth;
    UINT bind = D3D11_BIND_SHADER_RESOURCE;
    if (rtUse && !r->fm.depth) { UINT sup = 0; dev->CheckFormatSupport(r->fm.lin, &sup); if (sup & D3D11_FORMAT_SUPPORT_RENDER_TARGET) bind |= D3D11_BIND_RENDER_TARGET; else WARN_ONCE("rtfmt" + std::to_string(t.format), "format %u cannot be a D3D11 render target", t.format); }
    if (dsUse && r->fm.depth) bind |= D3D11_BIND_DEPTH_STENCIL;
    const bool autogen = (t.usage & D3DUSAGE_AUTOGENMIPMAP) && (bind & D3D11_BIND_RENDER_TARGET);
    r->w11 = t.width; r->h11 = t.height;
    if (r->fm.bw == 4) { r->w11 = (r->w11 + 3) & ~3u; r->h11 = (r->h11 + 3) & ~3u; }
    else if (nativeScreen() && (id == kIdBackBuffer || id == kIdAutoDepth)) { const temporal::Size2 p = pictureSize(); r->w11 = p.w; r->h11 = p.h; }   // scaling 25.12: HUD and text are drawn at the window's pixels too
    else if ( (rtUse || dsUse) && t.type != RT_CUBE && t.type != RT_VOLUME && r->levels == 1 && scaleDims(t.width, t.height, r->w11, r->h11))
        WARN_ONCE("rscale" + std::to_string(t.width) + "x" + std::to_string(t.height), "V7: render target %ux%u rendered at %ux%u", t.width, t.height, r->w11, r->h11);
    HRESULT hr;
    if ((t.type == RT_SURF_RT || t.type == RT_SURF_DS) && t.samples > 1 && (bind & (D3D11_BIND_RENDER_TARGET | D3D11_BIND_DEPTH_STENCIL)))
        r->samples = msaaCount(t.samples, r->fm.depth ? r->fm.dsv : r->fm.lin);
    if (r->samples > 1) {   // multisampled surface: render target / depth only, never sampled by the game (D3D9 rule)
        D3D11_TEXTURE2D_DESC d{}; d.Width = r->w11; d.Height = r->h11; d.MipLevels = 1; d.ArraySize = 1; d.Format = r->fm.res;
        d.SampleDesc.Count = r->samples; d.Usage = D3D11_USAGE_DEFAULT; d.BindFlags = bind & (D3D11_BIND_RENDER_TARGET | D3D11_BIND_DEPTH_STENCIL);
        ComPtr<ID3D11Texture2D> x; hr = dev->CreateTexture2D(&d, nullptr, &x); r->tex = x;
        if (FAILED(hr)) { Log("CreateTexture MSAA x%u %ux%u fmt %u failed 0x%08X", r->samples, t.width, t.height, t.format, (unsigned)hr); g_res[id] = std::move(r); return false; }
        WARN_ONCE("msaa" + std::to_string(t.format), "MSAA x%u for %s surfaces of format %u (%ux%u, game asked %u)", r->samples, r->fm.depth ? "depth" : "render target", t.format, t.width, t.height, t.samples);
        clearNew(r.get());
        g_res[id] = std::move(r);
        g_surf[id] = {id, 0, 0};
        return true;
    }
    if (t.type == RT_VOLUME) {
        D3D11_TEXTURE3D_DESC d{r->w11, r->h11, r->d, r->levels, r->fm.res, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE, 0, 0};
        ComPtr<ID3D11Texture3D> x; hr = dev->CreateTexture3D(&d, nullptr, &x); r->tex = x;
    } else {
        D3D11_TEXTURE2D_DESC d{}; d.Width = r->w11; d.Height = r->h11; d.MipLevels = autogen ? 0 : r->levels; d.ArraySize = t.type == RT_CUBE ? 6 : 1;
        d.Format = r->fm.res; d.SampleDesc.Count = 1; d.Usage = D3D11_USAGE_DEFAULT; d.BindFlags = bind;
        d.MiscFlags = (t.type == RT_CUBE ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0) | (autogen ? D3D11_RESOURCE_MISC_GENERATE_MIPS : 0);
        ComPtr<ID3D11Texture2D> x; hr = dev->CreateTexture2D(&d, nullptr, &x); r->tex = x;
        if (SUCCEEDED(hr) && autogen) { x->GetDesc(&d); r->levels = d.MipLevels; }
    }
    if (FAILED(hr)) { Log("CreateTexture %ux%u fmt %u type %u failed 0x%08X", t.width, t.height, t.format, t.type, (unsigned)hr); g_res[id] = std::move(r); return false; }
    auto mkSrv = [&](DXGI_FORMAT f, ComPtr<ID3D11ShaderResourceView>& out) {
        if (f == DXGI_FORMAT_UNKNOWN) return;
        D3D11_SHADER_RESOURCE_VIEW_DESC v{}; v.Format = f;
        if (t.type == RT_VOLUME) { v.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE3D; v.Texture3D.MipLevels = (UINT)-1; }
        else if (t.type == RT_CUBE) { v.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBE; v.TextureCube.MipLevels = (UINT)-1; }
        else { v.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; v.Texture2D.MipLevels = (UINT)-1; }
        dev->CreateShaderResourceView(r->tex.Get(), &v, &out);
    };
    mkSrv(r->fm.lin, r->srv);
    if (r->fm.srgb != DXGI_FORMAT_UNKNOWN) mkSrv(r->fm.srgb, r->srvSrgb);
    if (bind & (D3D11_BIND_RENDER_TARGET | D3D11_BIND_DEPTH_STENCIL)) clearNew(r.get());
    g_res[id] = std::move(r);
    if (t.type >= RT_SURF_RT) g_surf[id] = {id, 0, 0};
    return true;
}
static ID3D11RenderTargetView* rtvOf(uint32_t sid, bool srgb, Res** rOut = nullptr, uint32_t* lvOut = nullptr) {
    SurfRef s; Res* r = surfRes(sid, &s);
    if (rOut) *rOut = r;
    if (lvOut) *lvOut = s.level;
    if (!r || !r->tex || r->fm.depth || r->fm.null) return nullptr;
    if (srgb && r->fm.srgb == DXGI_FORMAT_UNKNOWN) srgb = false;
    auto& m = srgb ? r->rtvSrgb : r->rtv; uint32_t k = (s.face << 16) | s.level;
    auto it = m.find(k); if (it != m.end()) return it->second.Get();
    D3D11_RENDER_TARGET_VIEW_DESC v{}; v.Format = srgb ? r->fm.srgb : r->fm.lin;
    if (r->samples > 1) v.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DMS;
    else if (r->type == RT_CUBE) { v.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DARRAY; v.Texture2DArray.MipSlice = s.level; v.Texture2DArray.FirstArraySlice = s.face; v.Texture2DArray.ArraySize = 1; }
    else { v.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D; v.Texture2D.MipSlice = s.level; }
    ComPtr<ID3D11RenderTargetView> x; if (FAILED(dev->CreateRenderTargetView(r->tex.Get(), &v, &x))) { WARN_ONCE("rtv" + std::to_string(r->fmt), "cannot create RTV for format %u", r->fmt); }
    m[k] = x; return x.Get();
}
static ID3D11DepthStencilView* dsvOf(uint32_t sid, Res** rOut = nullptr) {
    SurfRef s; Res* r = surfRes(sid, &s);
    if (rOut) *rOut = r;
    if (!r || !r->tex || !r->fm.depth) return nullptr;
    uint32_t k = (s.face << 16) | s.level; auto it = r->dsv.find(k); if (it != r->dsv.end()) return it->second.Get();
    D3D11_DEPTH_STENCIL_VIEW_DESC v{}; v.Format = r->fm.dsv;
    if (r->samples > 1) v.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DMS;
    else if (r->type == RT_CUBE) { v.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY; v.Texture2DArray.MipSlice = s.level; v.Texture2DArray.FirstArraySlice = s.face; v.Texture2DArray.ArraySize = 1; }
    else { v.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D; v.Texture2D.MipSlice = s.level; }
    ComPtr<ID3D11DepthStencilView> x; dev->CreateDepthStencilView(r->tex.Get(), &v, &x);
    r->dsv[k] = x; return x.Get();
}
// Single-sample copy of a resource for reading (StretchRect source, present, PNGs, probes). MSAA colour surfaces are
// resolved into a cached texture; other resources are returned as they are. Returns false for MSAA depth (no resolve).
static bool resolve(Res* r, ID3D11Resource** tex, ID3D11ShaderResourceView** srv) {
    if (r->samples <= 1) { *tex = r->tex.Get(); *srv = r->srv.Get(); return true; }
    if (r->fm.depth) return false;
    if (!r->resolved) {
        D3D11_TEXTURE2D_DESC d{}; d.Width = r->w11; d.Height = r->h11; d.MipLevels = 1; d.ArraySize = 1; d.Format = r->fm.res; d.SampleDesc.Count = 1;
        d.Usage = D3D11_USAGE_DEFAULT; d.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        if (FAILED(dev->CreateTexture2D(&d, nullptr, &r->resolved))) return false;
        D3D11_SHADER_RESOURCE_VIEW_DESC v{}; v.Format = r->fm.lin; v.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; v.Texture2D.MipLevels = 1;
        dev->CreateShaderResourceView(r->resolved.Get(), &v, &r->resolvedSrv);
        r->rsvDirty = true;
    }
    // resolve cache (luong V clear/copy, 07/12): the game StretchRects its x8 FP16 scene 4 times a frame, but draws into it
    // in between, so each resolve is needed (3015 resolves, 11 cache hits on the baseline trace). Off; --v resolve_cache=1.
    if (r->rsvDirty || !g_resolveCache) { ctx->ResolveSubresource(r->resolved.Get(), 0, r->tex.Get(), 0, r->fm.lin); r->rsvDirty = false; g_resolves++; }
    else g_resolvesSaved++;
    *tex = r->resolved.Get(); *srv = r->resolvedSrv.Get();
    return true;
}
static void mipDims(const Res& r, uint32_t lv, uint32_t& w9, uint32_t& h9, uint32_t& w11, uint32_t& h11) {
    w9 = std::max(1u, r.w >> lv); h9 = std::max(1u, r.h >> lv); w11 = std::max(1u, r.w11 >> lv); h11 = std::max(1u, r.h11 >> lv);
}
// ---- texhd (09/12): BC7 replacements of DXT1 textures. MOD\analysis\textures_hd (claude2 tex_hd_src): manifest.tsv lists
// fnv1a64 of the D3D9 mip 0 bytes (rows of 4x4 blocks packed, no header) and a DX10 BC7 .dds (full mips, may be larger).
// The host hashes the mip 0 rows as the game uploads them; on a match it binds the BC7 texture in place of the game's.
// Dir: <game>\_ultra_tools\texhd (game) or MOD\analysis\textures_hd (replay / not installed). [v] texhd=1. CHUA THU in game.
namespace thd {
static fs::path g_dir; static bool g_loaded; static std::unordered_map<uint64_t, std::string> g_map;
struct Hd { ComPtr<ID3D11ShaderResourceView> lin, srgb; bool failed = false; };
static std::unordered_map<uint64_t, Hd> g_cache;
static uint64_t g_hashed, g_hits, g_partial; static bool g_changed; static uint32_t g_loadedN; static uint64_t g_bytes;
static void load() {
    g_loaded = true;
    std::vector<fs::path> dirs; if (!g_dir.empty()) dirs.push_back(g_dir); dirs.push_back(g_analysis / "textures_hd");
    for (auto& d : dirs) {
        FILE* f = _wfopen((d / "manifest.tsv").c_str(), L"rb"); if (!f) continue;
        char line[2048]; int col_fnv = -1, col_file = -1;
        while (fgets(line, sizeof line, f)) {
            if (line[0] == '#') continue;
            std::vector<std::string> c; std::string cur;
            for (char* p = line; *p && *p != '\r' && *p != '\n'; p++) { if (*p == '\t') { c.push_back(cur); cur.clear(); } else cur += *p; }
            c.push_back(cur);
            if (col_fnv < 0 || col_file < 0) { for (int i = 0; i < (int)c.size(); i++) { if (c[i] == "fnv1a64_mip0") col_fnv = i; if (c[i] == "file_bc7") col_file = i; } continue; }
            if (col_fnv >= (int)c.size() || col_file >= (int)c.size()) continue;
            g_map[_strtoui64(c[col_fnv].c_str(), nullptr, 16)] = (d / c[col_file]).string();
        }
        fclose(f); g_dir = d;
        Log("texhd: %zu BC7 replacements listed in %s", g_map.size(), (d / "manifest.tsv").string().c_str());
        return;
    }
    Log("texhd: no manifest.tsv found (dirs: %s, %s): nothing replaced", g_dir.string().c_str(), (g_analysis / "textures_hd").string().c_str());
}
// DX10 .dds with BC7 (98 / 99) or BC7_TYPELESS (97), 2D, full or partial mip chain
static bool loadDds(const std::string& path, Hd& out) {
    FILE* f = fopen(path.c_str(), "rb"); if (!f) { Log("texhd: cannot open %s", path.c_str()); return false; }
    std::vector<uint8_t> b; fseek(f, 0, SEEK_END); b.resize((size_t)ftell(f)); fseek(f, 0, SEEK_SET);
    const size_t got = fread(b.data(), 1, b.size(), f); fclose(f);
    auto u32 = [&](size_t o) { uint32_t x; memcpy(&x, &b[o], 4); return x; };
    if (got != b.size() || b.size() < 148 || u32(0) != 0x20534444 || u32(84) != 0x30315844) { Log("texhd: %s is not a DX10 .dds", path.c_str()); return false; }
    const uint32_t h = u32(12), w = u32(16), fmt = u32(128); uint32_t mips = std::max(1u, u32(28));
    if (fmt < 97 || fmt > 99 || !w || !h) { Log("texhd: %s has DXGI format %u (%ux%u), expected BC7", path.c_str(), fmt, w, h); return false; }
    std::vector<D3D11_SUBRESOURCE_DATA> sd; size_t off = 148;
    for (uint32_t m = 0; m < mips; m++) {
        const uint32_t mw = std::max(1u, w >> m), mh = std::max(1u, h >> m), row = ((mw + 3) / 4) * 16, rows = (mh + 3) / 4;
        if (off + (size_t)row * rows > b.size()) { mips = m; break; }
        sd.push_back({&b[off], row, row * rows}); off += (size_t)row * rows;
    }
    if (!mips) return false;
    D3D11_TEXTURE2D_DESC d{}; d.Width = w; d.Height = h; d.MipLevels = mips; d.ArraySize = 1; d.Format = DXGI_FORMAT_BC7_TYPELESS;
    d.SampleDesc.Count = 1; d.Usage = D3D11_USAGE_IMMUTABLE; d.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    ComPtr<ID3D11Texture2D> t; HRESULT hr = dev->CreateTexture2D(&d, sd.data(), &t);
    if (FAILED(hr)) { Log("texhd: CreateTexture2D %ux%u BC7 %u mips failed 0x%08X (%s)", w, h, mips, (unsigned)hr, path.c_str()); return false; }
    D3D11_SHADER_RESOURCE_VIEW_DESC v{}; v.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; v.Texture2D.MipLevels = (UINT)-1;
    v.Format = DXGI_FORMAT_BC7_UNORM; dev->CreateShaderResourceView(t.Get(), &v, &out.lin);
    v.Format = DXGI_FORMAT_BC7_UNORM_SRGB; dev->CreateShaderResourceView(t.Get(), &v, &out.srgb);
    g_loadedN++; g_bytes += off - 148;
    Log("texhd: loaded %s (%ux%u, %u mips, %.1f MB)", path.c_str(), w, h, mips, (off - 148) / 1048576.0);
    return out.lin && out.srgb;
}
// every upload of a texture: hash the DXT1 mip 0 rows in order; when the last row arrives, look the hash up
static void onUpload(Res* r, const UploadTexRec& u, const uint8_t* data) {
    if (u.level != 0 || u.face != 0 || r->type != RT_TEX2D || r->fmt != (uint32_t)D3DFMT_DXT1 || r->w < 64 || r->h < 64) return;
    const uint32_t bw = (r->w + 3) / 4, bh = (r->h + 3) / 4;
    if (u.left != 0 || u.right != r->w || u.top != 0 || u.rowBytes != bw * 8) { r->hdNextRow = ~0u; r->hdSrv.Reset(); r->hdSrvSrgb.Reset(); g_partial++; return; }
    if (u.firstRow == 0) { r->hdHash = 1469598103934665603ull; r->hdNextRow = 0; r->hdSrv.Reset(); r->hdSrvSrgb.Reset(); }
    if (u.firstRow != r->hdNextRow) { r->hdNextRow = ~0u; g_partial++; return; }
    const uint8_t* p = data; for (size_t i = 0, n = (size_t)u.rowBytes * u.rowCount; i < n; i++) { r->hdHash ^= p[i]; r->hdHash *= 1099511628211ull; }
    r->hdNextRow += u.rowCount;
    if (r->hdNextRow < bh) return;
    r->hdNextRow = ~0u; g_hashed++;
    if (!g_loaded) load();
    auto it = g_map.find(r->hdHash); if (it == g_map.end()) return;
    Hd& hd = g_cache[r->hdHash];
    if (!hd.lin && !hd.failed && !loadDds(it->second, hd)) hd.failed = true;
    if (hd.failed) return;
    r->hdSrv = hd.lin; r->hdSrvSrgb = hd.srgb; g_hits++; g_changed = true;
    if (g_hits <= 64) Log("texhd: texture %u (%ux%u DXT1) -> %s", u.res, r->w, r->h, it->second.c_str());
}
static void report() { if (g_v.texhd) Log("texhd: %llu DXT1 mip-0 uploads hashed, %llu replaced (%u BC7 files, %.1f MB), %llu partial/out-of-order uploads not hashed",
    g_hashed, g_hits, g_loadedN, g_bytes / 1048576.0, g_partial); }
}   // namespace thd
namespace sky { static void onUpload(const Res& r, const UploadTexRec& u, const uint8_t* data); }   // sky_clouds: is it a picture of one of our skies?
static void uploadTex(const UploadTexRec& u, const uint8_t* data) {
    Res* r = res(u.res);
    if (!r || !r->tex || u.level >= r->levels) return;
    if (g_v.texhd) thd::onUpload(r, u, data);
    sky::onUpload(*r, u, data);
    r->uploads++;
    if (u.level < 64) r->upMask |= 1ull << u.level;
    if (r->warnedNoUp && r->uploads == 1) Log("texture %u: first upload arrived after it was sampled", u.res);
    const FmtMap& f = r->fm;
    uint32_t w9, h9, w11, h11; mipDims(*r, u.level, w9, h9, w11, h11);
    const uint32_t y0 = u.top + u.firstRow * f.bw, y1 = std::min(u.bottom, u.top + (u.firstRow + u.rowCount) * f.bw);
    D3D11_BOX b{u.left, y0, u.slice, u.right == w9 ? w11 : u.right, y1 == h9 ? h11 : y1, u.slice + 1};
    b.right = std::min(b.right, w11); b.bottom = std::min(b.bottom, h11);
    if (b.right <= b.left || b.bottom <= b.top) return;
    // BC: the box must cover whole 4x4 blocks even when the mip is smaller (2x2, 1x1). A box of the mip size is
    // silently ignored by D3D11 (tested 07/12) -> those mips stayed uninitialized -> colour noise on minified
    // textures (the 4x4 Camo texture of ship0T3).
    if (f.bw == 4) { b.right = (b.right + 3) & ~3u; b.bottom = (b.bottom + 3) & ~3u; }
    keepInRecord(b, u.rowBytes, u.rowCount, f.srcBpb, f.bw);            // memreview: UpdateSubresource reads what the box says
    const uint32_t sub = r->type == RT_VOLUME ? u.level : D3D11CalcSubresource(u.level, u.face, r->levels);
    if (f.conv == CV_NONE) { ctx->UpdateSubresource(r->tex.Get(), sub, &b, data, u.rowBytes, u.rowBytes * u.rowCount); return; }
    const uint32_t px = u.rowBytes / f.srcBpb, dstRow = px * f.dstBpb;
    std::vector<uint8_t> tmp((size_t)dstRow * u.rowCount);
    for (uint32_t i = 0; i < u.rowCount; i++) convertRow(f.conv, data + (size_t)i * u.rowBytes, &tmp[(size_t)i * dstRow], px);
    ctx->UpdateSubresource(r->tex.Get(), sub, &b, tmp.data(), dstRow, dstRow * u.rowCount);
}

// ------------------------------------------------------------------ device state (D3D9 semantics)
static uint32_t RS[256];
static uint32_t SS[20][16];                 // [0..15] PS samplers, [16..19] VS samplers (D3DVERTEXTEXTURESAMPLER0..3)
static uint32_t TEX[20];
static float VSC[256][4], PSC[256][4];
static float CLIPPLANE[6][4];               // D3D9 SetClipPlane (clip space when shaders are used)
static bool vscDirty = true, pscDirty = true;
static uint32_t g_vscTop = 16, g_pscTop = 16;   // registers ever set, rounded up to 16 (only that much is copied per draw)
static bool g_texDirty = true;                  // SetTexture / SetSamplerState / object changes since the last draw
static uint32_t curVS, curPS, curDecl, curFVF, curIB;
static struct { uint32_t id, off, stride; } STREAM[16];
static uint32_t FREQ[16];
static uint32_t RT[4], DS;
static D3D11_VIEWPORT VP; static D3D11_RECT SCISSOR;

static uint32_t g_rsSet[8], g_ssSet[20];    // states the game has set since the last Reset (trace snapshots write only these)
static void resetState(bool autoDepth) {
    g_rsGen++; vscDirty = pscDirty = g_texDirty = true;
    memset(g_rsSet, 0, sizeof g_rsSet); memset(g_ssSet, 0, sizeof g_ssSet);
    memset(RS, 0, sizeof RS); memset(CLIPPLANE, 0, sizeof CLIPPLANE);
    RS[D3DRS_ZENABLE] = autoDepth; RS[D3DRS_FILLMODE] = D3DFILL_SOLID; RS[D3DRS_ZWRITEENABLE] = 1; RS[D3DRS_SRCBLEND] = D3DBLEND_ONE; RS[D3DRS_DESTBLEND] = D3DBLEND_ZERO;
    RS[D3DRS_CULLMODE] = D3DCULL_CCW; RS[D3DRS_ZFUNC] = D3DCMP_LESSEQUAL; RS[D3DRS_ALPHAFUNC] = D3DCMP_ALWAYS; RS[D3DRS_STENCILFAIL] = RS[D3DRS_STENCILZFAIL] = RS[D3DRS_STENCILPASS] = D3DSTENCILOP_KEEP;
    RS[D3DRS_STENCILFUNC] = D3DCMP_ALWAYS; RS[D3DRS_STENCILMASK] = RS[D3DRS_STENCILWRITEMASK] = 0xFFFFFFFF; RS[D3DRS_COLORWRITEENABLE] = RS[D3DRS_COLORWRITEENABLE1] = RS[D3DRS_COLORWRITEENABLE2] = RS[D3DRS_COLORWRITEENABLE3] = 0xF;
    RS[D3DRS_BLENDOP] = RS[D3DRS_BLENDOPALPHA] = D3DBLENDOP_ADD; RS[D3DRS_SRCBLENDALPHA] = D3DBLEND_ONE; RS[D3DRS_DESTBLENDALPHA] = D3DBLEND_ZERO; RS[D3DRS_BLENDFACTOR] = 0xFFFFFFFF;
    RS[D3DRS_CCW_STENCILFAIL] = RS[D3DRS_CCW_STENCILZFAIL] = RS[D3DRS_CCW_STENCILPASS] = D3DSTENCILOP_KEEP; RS[D3DRS_CCW_STENCILFUNC] = D3DCMP_ALWAYS;
    for (auto& s : SS) { memset(s, 0, sizeof s); s[D3DSAMP_ADDRESSU] = s[D3DSAMP_ADDRESSV] = s[D3DSAMP_ADDRESSW] = D3DTADDRESS_WRAP; s[D3DSAMP_MAGFILTER] = s[D3DSAMP_MINFILTER] = D3DTEXF_POINT; s[D3DSAMP_MAXANISOTROPY] = 1; }
    memset(TEX, 0, sizeof TEX); memset(STREAM, 0, sizeof STREAM); for (auto& f : FREQ) f = 1;
    curVS = curPS = curDecl = curFVF = curIB = 0;
    RT[0] = kIdBackBuffer; RT[1] = RT[2] = RT[3] = 0; DS = autoDepth ? kIdAutoDepth : 0;
    VP = {0, 0, (float)g_bbW, (float)g_bbH, 0, 1}; SCISSOR = {0, 0, (LONG)g_bbW, (LONG)g_bbH};
}

// ------------------------------------------------------------------ fixed GPU objects
static ComPtr<ID3D11Buffer> cbVS, cbPS, cbFixVS, cbFixPS, zeroVB, upVB, upIB, cbBlit;
static uint32_t upVBPos, upIBPos;
static const uint32_t kUpBytes = 8u << 20;
static ComPtr<ID3D11VertexShader> blitVS; static ComPtr<ID3D11PixelShader> blitPS, fillPS;
static ComPtr<ID3D11SamplerState> sampPoint, sampLinear;
static ComPtr<ID3D11RasterizerState> rsBlit; static ComPtr<ID3D11DepthStencilState> dsOff; static ComPtr<ID3D11BlendState> bsOff;
static const char* kBlit = R"(
cbuffer cb : register(b0) { float4 uvRect; float4 color; float4 z; };
Texture2D T : register(t0); SamplerState S : register(s0);
struct V { float4 p : SV_Position; float2 uv : TEXCOORD0; };
V vs(uint id : SV_VertexID) { V o; float2 t = float2((id << 1) & 2, id & 2); o.p = float4(t * float2(2, -2) + float2(-1, 1), z.x, 1); o.uv = uvRect.xy + t * uvRect.zw; return o; }
float4 ps(V i) : SV_Target { return T.Sample(S, i.uv); }
float4 fill(V i) : SV_Target { return color; }
)";
// V4 post AA (own FXAA-style pass, 08/12): runs on the tonemapped LDR target right after the game's hdrfinalpass draw, so the
// HUD drawn later stays sharp. Luma edge test -> edge orientation -> walk along the edge to both ends -> blend across it, plus a
// sub-pixel term for single-pixel detail. cb: color.xy = 1 / target size.
static const char* kFxaa = R"(
cbuffer cb : register(b0) { float4 uvRect; float4 rcpf; float4 z; };
Texture2D T : register(t0); SamplerState S : register(s0);
struct V { float4 p : SV_Position; float2 uv : TEXCOORD0; };
float L(float3 c) { return dot(c, float3(0.299, 0.587, 0.114)); }
float Lt(float2 uv) { return L(T.SampleLevel(S, uv, 0).rgb); }
float4 fxaa(V i) : SV_Target {
    float2 uv = i.uv, px = rcpf.xy;
    float4 cM = T.SampleLevel(S, uv, 0); float lM = L(cM.rgb);
    float lN = Lt(uv + float2(0, -px.y)), lS = Lt(uv + float2(0, px.y)), lW = Lt(uv + float2(-px.x, 0)), lE = Lt(uv + float2(px.x, 0));
    float lMin = min(lM, min(min(lN, lS), min(lW, lE))), lMax = max(lM, max(max(lN, lS), max(lW, lE))), range = lMax - lMin;
    if (range < max(0.0625, lMax * 0.166)) return cM;   // edge thresholds: higher = fewer pixels touched (less texture blur)
    float lNW = Lt(uv - px), lSE = Lt(uv + px), lNE = Lt(uv + float2(px.x, -px.y)), lSW = Lt(uv + float2(-px.x, px.y));
    float sub = saturate(abs((2 * (lN + lS + lW + lE) + lNW + lNE + lSW + lSE) / 12 - lM) / range);
    sub = smoothstep(0, 1, sub); sub = sub * sub * 0.5;   // sub-pixel amount 0.5 (0.75 softened texture detail too much)
    float eH = abs(lNW + lSW - 2 * lW) + 2 * abs(lN + lS - 2 * lM) + abs(lNE + lSE - 2 * lE);
    float eV = abs(lNW + lNE - 2 * lN) + 2 * abs(lW + lE - 2 * lM) + abs(lSW + lSE - 2 * lS);
    bool hz = eH >= eV;
    float l1 = hz ? lN : lW, l2 = hz ? lS : lE, g1 = l1 - lM, g2 = l2 - lM;
    bool first = abs(g1) >= abs(g2);
    float gs = 0.25 * max(abs(g1), abs(g2)), stepLen = hz ? px.y : px.x, lLoc;
    if (first) { stepLen = -stepLen; lLoc = 0.5 * (l1 + lM); } else lLoc = 0.5 * (l2 + lM);
    float2 cur = uv; if (hz) cur.y += 0.5 * stepLen; else cur.x += 0.5 * stepLen;
    float2 off = hz ? float2(px.x, 0) : float2(0, px.y);
    float2 u1 = cur - off, u2 = cur + off;
    float e1 = Lt(u1) - lLoc, e2 = Lt(u2) - lLoc; bool r1 = abs(e1) >= gs, r2 = abs(e2) >= gs;
    static const float Q[10] = {1, 1, 1, 1, 1.5, 2, 2, 2, 4, 8};
    [unroll] for (int k = 0; k < 10; k++) {
        if (r1 && r2) break;
        if (!r1) { u1 -= off * Q[k]; e1 = Lt(u1) - lLoc; r1 = abs(e1) >= gs; }
        if (!r2) { u2 += off * Q[k]; e2 = Lt(u2) - lLoc; r2 = abs(e2) >= gs; }
    }
    float d1 = hz ? uv.x - u1.x : uv.y - u1.y, d2 = hz ? u2.x - uv.x : u2.y - uv.y;
    bool near1 = d1 < d2; float dmin = min(d1, d2), len = d1 + d2;
    bool good = ((near1 ? e1 : e2) < 0) != (lM < lLoc);
    float f = max(good ? 0.5 - dmin / len : 0, sub);
    float2 fuv = uv; if (hz) fuv.y += f * stepLen; else fuv.x += f * stepLen;
    return float4(T.SampleLevel(S, fuv, 0).rgb, cM.a);
}
)";
static ComPtr<ID3D11PixelShader> fxaaPS;
// V7 upscale (own, 08/12): Catmull-Rom bicubic from 9 bilinear taps, then contrast-adaptive sharpening (negative cross lobe whose
// weight shrinks where the neighbourhood already has strong contrast, so edges do not ring). cb color: up = (src w, h, 1/w, 1/h);
// sharpen = (1/w, 1/h, amount 0..1, 0).
static const char* kUpscale = R"(
cbuffer cb : register(b0) { float4 uvRect; float4 p; float4 z; };
Texture2D T : register(t0); SamplerState S : register(s0);
struct V { float4 p : SV_Position; float2 uv : TEXCOORD0; };
float4 up(V i) : SV_Target {
    float2 sp = i.uv * p.xy, tc = floor(sp - 0.5) + 0.5, f = sp - tc;
    float2 w0 = f * (-0.5 + f * (1.0 - 0.5 * f)), w1 = 1.0 + f * f * (-2.5 + 1.5 * f), w2 = f * (0.5 + f * (2.0 - 1.5 * f)), w3 = f * f * (-0.5 + 0.5 * f);
    float2 w12 = w1 + w2, t0 = (tc - 1) * p.zw, t3 = (tc + 2) * p.zw, t12 = (tc + w2 / w12) * p.zw;
    float4 r = T.SampleLevel(S, float2(t0.x, t0.y), 0) * w0.x * w0.y + T.SampleLevel(S, float2(t12.x, t0.y), 0) * w12.x * w0.y + T.SampleLevel(S, float2(t3.x, t0.y), 0) * w3.x * w0.y
             + T.SampleLevel(S, float2(t0.x, t12.y), 0) * w0.x * w12.y + T.SampleLevel(S, float2(t12.x, t12.y), 0) * w12.x * w12.y + T.SampleLevel(S, float2(t3.x, t12.y), 0) * w3.x * w12.y
             + T.SampleLevel(S, float2(t0.x, t3.y), 0) * w0.x * w3.y + T.SampleLevel(S, float2(t12.x, t3.y), 0) * w12.x * w3.y + T.SampleLevel(S, float2(t3.x, t3.y), 0) * w3.x * w3.y;
    return float4(saturate(r.rgb), 1);
}
float4 sharpen(V i) : SV_Target {
    float2 px = p.xy;
    float3 c = T.SampleLevel(S, i.uv, 0).rgb, n = T.SampleLevel(S, i.uv - float2(0, px.y), 0).rgb, s = T.SampleLevel(S, i.uv + float2(0, px.y), 0).rgb;
    float3 w = T.SampleLevel(S, i.uv - float2(px.x, 0), 0).rgb, e = T.SampleLevel(S, i.uv + float2(px.x, 0), 0).rgb;
    float3 mn = min(c, min(min(n, s), min(w, e))), mx = max(c, max(max(n, s), max(w, e)));
    float3 amp = sqrt(saturate(min(mn, 1 - mx) / max(mx, 1e-4)));
    float3 k = -amp * lerp(0.08, 0.2, p.z);
    return float4(saturate((c + k * (n + s + w + e)) / (1 + 4 * k)), 1);
}
)";
static ComPtr<ID3D11PixelShader> upPS, sharpPS;
// V7 FidelityFX (MIT): bytecode compiled from ffx\v7_fsr.hlsl / v7_cas.hlsl by build.ps1 (fxc), constants in cb slot b1.
#include "ffx/v7_easu.h"
#include "ffx/v7_rcas.h"
#include "ffx/v7_cas.h"
static ComPtr<ID3D11PixelShader> easuPS, rcasPS, casPS; static ComPtr<ID3D11Buffer> cbFfx;
static inline uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static uint16_t f2h(float f) {   // float -> half (RCAS/CAS packed term; only used by their 16-bit paths, kept for completeness)
    uint32_t x = fbits(f), s = (x >> 16) & 0x8000; int e = (int)((x >> 23) & 0xFF) - 112; uint32_t m = x & 0x7FFFFF;
    if (e <= 0) return (uint16_t)s; if (e >= 31) return (uint16_t)(s | 0x7C00);
    return (uint16_t)(s | (e << 10) | ((m + 0x1000) >> 13));
}
// FsrEasuCon (ffx_fsr1.h) for viewport = input size = (iw, ih), output (ow, oh)
static void easuCon(uint32_t c[16], float iw, float ih, float ow, float oh) {
    c[0] = fbits(iw / ow); c[1] = fbits(ih / oh); c[2] = fbits(0.5f * iw / ow - 0.5f); c[3] = fbits(0.5f * ih / oh - 0.5f);
    c[4] = fbits(1.f / iw); c[5] = fbits(1.f / ih); c[6] = fbits(1.f / iw); c[7] = fbits(-1.f / ih);
    c[8] = fbits(-1.f / iw); c[9] = fbits(2.f / ih); c[10] = fbits(1.f / iw); c[11] = fbits(2.f / ih);
    c[12] = fbits(0.f); c[13] = fbits(4.f / ih); c[14] = c[15] = 0;
}
static void rcasCon(uint32_t c[16], float stops) {   // FsrRcasCon
    const float s = exp2f(-stops); memset(c, 0, 64); c[0] = fbits(s); c[1] = f2h(s) | ((uint32_t)f2h(s) << 16);
}
static void casCon(uint32_t c[16], float sharp) {   // CasSetup with input size = output size (sharpen only)
    memset(c, 0, 64); c[0] = fbits(1.f); c[1] = fbits(1.f); c[2] = fbits(0.f); c[3] = fbits(0.f);
    const float s = -1.f / (8.f + (5.f - 8.f) * std::clamp(sharp, 0.f, 1.f));
    c[4] = fbits(s); c[5] = f2h(s); c[6] = fbits(8.f);
}
static bool g_v7Shown;   // the frame being presented went through a V7 pass (g_vUp[1] holds it)
static ComPtr<ID3D11Texture2D> g_vUp[2]; static ComPtr<ID3D11ShaderResourceView> g_vUpSrv[2]; static ComPtr<ID3D11RenderTargetView> g_vUpRtv[2]; static UINT g_vUpW, g_vUpH;
static void initFixed() {
    auto mkcb = [](UINT n, ComPtr<ID3D11Buffer>& b) { D3D11_BUFFER_DESC d{n, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0}; dev->CreateBuffer(&d, nullptr, &b); };
    auto mkdyn = [](UINT n, ComPtr<ID3D11Buffer>& b) { D3D11_BUFFER_DESC d{n, D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0}; dev->CreateBuffer(&d, nullptr, &b); };
    mkdyn(4096, cbVS); mkdyn(4096, cbPS); mkdyn(128, cbFixVS); mkdyn(32, cbFixPS); mkcb(48, cbBlit);   // VS cbFix: g_fix + g_clip[6] + g_life (island life)
    { float z[16] = {}; D3D11_BUFFER_DESC d{64, D3D11_USAGE_IMMUTABLE, D3D11_BIND_VERTEX_BUFFER, 0, 0, 0}; D3D11_SUBRESOURCE_DATA s{z}; dev->CreateBuffer(&d, &s, &zeroVB); }
    { D3D11_BUFFER_DESC d{kUpBytes, D3D11_USAGE_DYNAMIC, D3D11_BIND_VERTEX_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0}; dev->CreateBuffer(&d, nullptr, &upVB); }
    { D3D11_BUFFER_DESC d{kUpBytes, D3D11_USAGE_DYNAMIC, D3D11_BIND_INDEX_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0}; dev->CreateBuffer(&d, nullptr, &upIB); }
    std::string s = kBlit;
    ComPtr<ID3DBlob> b, e;
    if (SUCCEEDED(bspCompile(s.data(), s.size(), "blit", nullptr, "vs", "vs_5_0", 0, &b, &e))) dev->CreateVertexShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &blitVS);
    if (SUCCEEDED(bspCompile(s.data(), s.size(), "blit", nullptr, "ps", "ps_5_0", 0, &b, &e))) dev->CreatePixelShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &blitPS);
    if (SUCCEEDED(bspCompile(s.data(), s.size(), "blit", nullptr, "fill", "ps_5_0", 0, &b, &e))) dev->CreatePixelShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &fillPS);
    {   std::string f = kFxaa; ComPtr<ID3DBlob> fb, fe;
        if (SUCCEEDED(bspCompile(f.data(), f.size(), "fxaa", nullptr, "fxaa", "ps_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, &fb, &fe))) dev->CreatePixelShader(fb->GetBufferPointer(), fb->GetBufferSize(), nullptr, &fxaaPS);
        else Log("fxaa compile failed: %s", fe ? (const char*)fe->GetBufferPointer() : "?"); }
    {   std::string f = kUpscale; ComPtr<ID3DBlob> fb, fe;
        if (SUCCEEDED(bspCompile(f.data(), f.size(), "upscale", nullptr, "up", "ps_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, &fb, &fe))) dev->CreatePixelShader(fb->GetBufferPointer(), fb->GetBufferSize(), nullptr, &upPS);
        else Log("upscale compile failed: %s", fe ? (const char*)fe->GetBufferPointer() : "?");
        fb.Reset(); fe.Reset();
        if (SUCCEEDED(bspCompile(f.data(), f.size(), "upscale", nullptr, "sharpen", "ps_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, &fb, &fe))) dev->CreatePixelShader(fb->GetBufferPointer(), fb->GetBufferSize(), nullptr, &sharpPS);
        else Log("sharpen compile failed: %s", fe ? (const char*)fe->GetBufferPointer() : "?"); }
    {   // V7 FidelityFX (precompiled)
        dev->CreatePixelShader(g_psEasu, sizeof g_psEasu, nullptr, &easuPS); dev->CreatePixelShader(g_psRcas, sizeof g_psRcas, nullptr, &rcasPS);
        dev->CreatePixelShader(g_psCas, sizeof g_psCas, nullptr, &casPS); mkcb(64, cbFfx);
        if (!easuPS || !rcasPS || !casPS) Log("V7: FidelityFX shader creation failed (easu %d rcas %d cas %d)", (int)!!easuPS, (int)!!rcasPS, (int)!!casPS); }
    D3D11_SAMPLER_DESC sd{}; sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP; sd.MaxLOD = D3D11_FLOAT32_MAX;
    sd.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT; dev->CreateSamplerState(&sd, &sampPoint);
    sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR; dev->CreateSamplerState(&sd, &sampLinear);
    D3D11_RASTERIZER_DESC rd{}; rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.DepthClipEnable = TRUE; rd.ScissorEnable = TRUE; dev->CreateRasterizerState(&rd, &rsBlit);
    D3D11_DEPTH_STENCIL_DESC dd{}; dev->CreateDepthStencilState(&dd, &dsOff);
    D3D11_BLEND_DESC bd{}; bd.RenderTarget[0].RenderTargetWriteMask = 15; dev->CreateBlendState(&bd, &bsOff);
}

// ------------------------------------------------------------------ state objects from D3D9 render/sampler states
static std::unordered_map<std::string, ComPtr<ID3D11BlendState>> g_bs;
static std::unordered_map<std::string, ComPtr<ID3D11DepthStencilState>> g_dss;
static std::unordered_map<std::string, ComPtr<ID3D11RasterizerState>> g_rs;
static std::unordered_map<std::string, ComPtr<ID3D11SamplerState>> g_samp;
template <class... T> static std::string key(T... v) { std::string k; ((k.append((const char*)&v, sizeof v)), ...); return k; }

static D3D11_BLEND blend9(uint32_t b, bool alpha) {
    switch (b) {
    case D3DBLEND_ZERO: return D3D11_BLEND_ZERO; case D3DBLEND_ONE: return D3D11_BLEND_ONE;
    case D3DBLEND_SRCCOLOR: return alpha ? D3D11_BLEND_SRC_ALPHA : D3D11_BLEND_SRC_COLOR;
    case D3DBLEND_INVSRCCOLOR: return alpha ? D3D11_BLEND_INV_SRC_ALPHA : D3D11_BLEND_INV_SRC_COLOR;
    case D3DBLEND_SRCALPHA: return D3D11_BLEND_SRC_ALPHA; case D3DBLEND_INVSRCALPHA: return D3D11_BLEND_INV_SRC_ALPHA;
    case D3DBLEND_DESTALPHA: return D3D11_BLEND_DEST_ALPHA; case D3DBLEND_INVDESTALPHA: return D3D11_BLEND_INV_DEST_ALPHA;
    case D3DBLEND_DESTCOLOR: return alpha ? D3D11_BLEND_DEST_ALPHA : D3D11_BLEND_DEST_COLOR;
    case D3DBLEND_INVDESTCOLOR: return alpha ? D3D11_BLEND_INV_DEST_ALPHA : D3D11_BLEND_INV_DEST_COLOR;
    case D3DBLEND_SRCALPHASAT: return D3D11_BLEND_SRC_ALPHA_SAT;
    case D3DBLEND_BLENDFACTOR: return D3D11_BLEND_BLEND_FACTOR; case D3DBLEND_INVBLENDFACTOR: return D3D11_BLEND_INV_BLEND_FACTOR;
    default: return D3D11_BLEND_ONE;
    }
}
// D3D9 driver hacks for alpha-to-coverage (NVIDIA: D3DRS_ADAPTIVETESS_Y = 'ATOC'; ATI: D3DRS_POINTSIZE = 'A2M1' on, 'A2M0'
// off). DXVK honours both: with alpha test enabled, coverage comes from alpha instead of the test. Found 07/12 with the Pearl
// Harbor trace: distant palm trees fade in through a coverage dither under DXVK and were solid black in DX11.
constexpr uint32_t kFourccATOC = 0x434F5441, kFourccA2M1 = 0x314D3241, kFourccA2M0 = 0x304D3241;
static bool g_a2m;
static uint32_t g_rtSamples = 1;   // samples of the bound render target 0 (bindTargets)
// V4: alpha-tested, unblended draws on an MSAA target -> sharpened alpha-to-coverage instead of the hard test (wires, leaves,
// railings get anti-aliased edges). Only for GREATER / GREATEREQUAL, the funcs where "alpha above ref" means "opaque".
static inline bool vA2C() {
    const uint32_t f = RS[D3DRS_ALPHAFUNC];
    return g_v.a2c && g_rtSamples > 1 && RS[D3DRS_ALPHATESTENABLE] && !RS[D3DRS_ALPHABLENDENABLE] && (f == D3DCMP_GREATER || f == D3DCMP_GREATEREQUAL);
}
static bool atocActive() { return RS[D3DRS_ALPHATESTENABLE] && (RS[D3DRS_ADAPTIVETESS_Y] == kFourccATOC || g_a2m); }
static bool a2cActive() { return atocActive() || vA2C(); }
static ID3D11BlendState* blendState() {
    const uint32_t en = RS[D3DRS_ALPHABLENDENABLE], sep = RS[D3DRS_SEPARATEALPHABLENDENABLE], a2c = a2cActive() ? 1u : 0u;
    {   // memo: same inputs as the previous call -> same object (no string key, no hash)
        static uint32_t last[13] = {~0u}; static ID3D11BlendState* lastS;
        const uint32_t in[13] = {en, sep, RS[D3DRS_SRCBLEND], RS[D3DRS_DESTBLEND], RS[D3DRS_BLENDOP], RS[D3DRS_SRCBLENDALPHA], RS[D3DRS_DESTBLENDALPHA], RS[D3DRS_BLENDOPALPHA],
                                 RS[D3DRS_COLORWRITEENABLE], RS[D3DRS_COLORWRITEENABLE1], RS[D3DRS_COLORWRITEENABLE2], RS[D3DRS_COLORWRITEENABLE3], a2c};
        if (lastS && !memcmp(in, last, sizeof in)) return lastS;
        memcpy(last, in, sizeof in); lastS = nullptr;
        ID3D11BlendState* s = nullptr;
        std::string k = key(en, sep, RS[D3DRS_SRCBLEND], RS[D3DRS_DESTBLEND], RS[D3DRS_BLENDOP], RS[D3DRS_SRCBLENDALPHA], RS[D3DRS_DESTBLENDALPHA], RS[D3DRS_BLENDOPALPHA],
                            RS[D3DRS_COLORWRITEENABLE], RS[D3DRS_COLORWRITEENABLE1], RS[D3DRS_COLORWRITEENABLE2], RS[D3DRS_COLORWRITEENABLE3], a2c);
        auto it = g_bs.find(k); if (it != g_bs.end()) s = it->second.Get();
        if (s) return lastS = s;
    }
    std::string k = key(en, sep, RS[D3DRS_SRCBLEND], RS[D3DRS_DESTBLEND], RS[D3DRS_BLENDOP], RS[D3DRS_SRCBLENDALPHA], RS[D3DRS_DESTBLENDALPHA], RS[D3DRS_BLENDOPALPHA],
                        RS[D3DRS_COLORWRITEENABLE], RS[D3DRS_COLORWRITEENABLE1], RS[D3DRS_COLORWRITEENABLE2], RS[D3DRS_COLORWRITEENABLE3], a2c);
    auto it = g_bs.find(k); if (it != g_bs.end()) return it->second.Get();
    D3D11_BLEND_DESC d{}; d.IndependentBlendEnable = TRUE;
    d.AlphaToCoverageEnable = a2c != 0;   // driver hack ATOC / A2M1 (07/12: distant palm trees fade with it under DXVK)
    uint32_t src = RS[D3DRS_SRCBLEND], dst = RS[D3DRS_DESTBLEND];
    if (src == D3DBLEND_BOTHSRCALPHA) { src = D3DBLEND_SRCALPHA; dst = D3DBLEND_INVSRCALPHA; }
    if (src == D3DBLEND_BOTHINVSRCALPHA) { src = D3DBLEND_INVSRCALPHA; dst = D3DBLEND_SRCALPHA; }
    const uint32_t masks[4] = {RS[D3DRS_COLORWRITEENABLE], RS[D3DRS_COLORWRITEENABLE1], RS[D3DRS_COLORWRITEENABLE2], RS[D3DRS_COLORWRITEENABLE3]};
    for (int i = 0; i < 4; i++) {
        auto& t = d.RenderTarget[i];
        t.BlendEnable = en != 0;
        t.SrcBlend = blend9(src, false); t.DestBlend = blend9(dst, false); t.BlendOp = (D3D11_BLEND_OP)std::clamp<uint32_t>(RS[D3DRS_BLENDOP], 1, 5);
        if (sep) { t.SrcBlendAlpha = blend9(RS[D3DRS_SRCBLENDALPHA], true); t.DestBlendAlpha = blend9(RS[D3DRS_DESTBLENDALPHA], true); t.BlendOpAlpha = (D3D11_BLEND_OP)std::clamp<uint32_t>(RS[D3DRS_BLENDOPALPHA], 1, 5); }
        else { t.SrcBlendAlpha = blend9(src, true); t.DestBlendAlpha = blend9(dst, true); t.BlendOpAlpha = t.BlendOp; }
        t.RenderTargetWriteMask = (UINT8)(masks[i] & 15);
    }
    ComPtr<ID3D11BlendState> s; dev->CreateBlendState(&d, &s); g_bs[k] = s; return s.Get();   // memo filled on the next call
}
static ID3D11DepthStencilState* depthStateSlow();
static ID3D11DepthStencilState* depthState() {
    static uint32_t last[15] = {~0u}; static ID3D11DepthStencilState* lastS;
    const uint32_t in[15] = {RS[D3DRS_ZENABLE], RS[D3DRS_ZWRITEENABLE], RS[D3DRS_ZFUNC], RS[D3DRS_STENCILENABLE], RS[D3DRS_STENCILFAIL], RS[D3DRS_STENCILZFAIL], RS[D3DRS_STENCILPASS],
                             RS[D3DRS_STENCILFUNC], RS[D3DRS_STENCILMASK], RS[D3DRS_STENCILWRITEMASK], RS[D3DRS_TWOSIDEDSTENCILMODE], RS[D3DRS_CCW_STENCILFAIL],
                             RS[D3DRS_CCW_STENCILZFAIL], RS[D3DRS_CCW_STENCILPASS], RS[D3DRS_CCW_STENCILFUNC]};
    if (lastS && !memcmp(in, last, sizeof in)) return lastS;
    memcpy(last, in, sizeof in);
    lastS = depthStateSlow();
    return lastS;
}
static ID3D11DepthStencilState* depthStateSlow() {
    std::string k = key(RS[D3DRS_ZENABLE], RS[D3DRS_ZWRITEENABLE], RS[D3DRS_ZFUNC], RS[D3DRS_STENCILENABLE], RS[D3DRS_STENCILFAIL], RS[D3DRS_STENCILZFAIL], RS[D3DRS_STENCILPASS],
                        RS[D3DRS_STENCILFUNC], RS[D3DRS_STENCILMASK], RS[D3DRS_STENCILWRITEMASK], RS[D3DRS_TWOSIDEDSTENCILMODE], RS[D3DRS_CCW_STENCILFAIL],
                        RS[D3DRS_CCW_STENCILZFAIL], RS[D3DRS_CCW_STENCILPASS], RS[D3DRS_CCW_STENCILFUNC]);
    auto it = g_dss.find(k); if (it != g_dss.end()) return it->second.Get();
    D3D11_DEPTH_STENCIL_DESC d{};
    d.DepthEnable = RS[D3DRS_ZENABLE] != 0; d.DepthWriteMask = RS[D3DRS_ZWRITEENABLE] ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
    d.DepthFunc = (D3D11_COMPARISON_FUNC)std::clamp<uint32_t>(RS[D3DRS_ZFUNC], 1, 8);
    d.StencilEnable = RS[D3DRS_STENCILENABLE] != 0; d.StencilReadMask = (UINT8)RS[D3DRS_STENCILMASK]; d.StencilWriteMask = (UINT8)RS[D3DRS_STENCILWRITEMASK];
    auto op = [](uint32_t v) { return (D3D11_STENCIL_OP)std::clamp<uint32_t>(v, 1, 8); };
    d.FrontFace = {op(RS[D3DRS_STENCILFAIL]), op(RS[D3DRS_STENCILZFAIL]), op(RS[D3DRS_STENCILPASS]), (D3D11_COMPARISON_FUNC)std::clamp<uint32_t>(RS[D3DRS_STENCILFUNC], 1, 8)};
    d.BackFace = RS[D3DRS_TWOSIDEDSTENCILMODE] ? D3D11_DEPTH_STENCILOP_DESC{op(RS[D3DRS_CCW_STENCILFAIL]), op(RS[D3DRS_CCW_STENCILZFAIL]), op(RS[D3DRS_CCW_STENCILPASS]),
                                                                          (D3D11_COMPARISON_FUNC)std::clamp<uint32_t>(RS[D3DRS_CCW_STENCILFUNC], 1, 8)} : d.FrontFace;
    ComPtr<ID3D11DepthStencilState> s; dev->CreateDepthStencilState(&d, &s); g_dss[k] = s; return s.Get();
}
static ID3D11RasterizerState* rasterStateSlow(uint32_t depthBits, bool shadowDbg);
static bool isShadowAtlasDraw();
static ID3D11RasterizerState* rasterState(uint32_t depthBits) {
    static uint32_t last[7] = {~0u}; static ID3D11RasterizerState* lastS;
    const bool sh = (g_v.dbgShadowBias || g_v.dbgShadowSlope > 0) && isShadowAtlasDraw();
    const uint32_t in[7] = {RS[D3DRS_FILLMODE], RS[D3DRS_CULLMODE], RS[D3DRS_SCISSORTESTENABLE], RS[D3DRS_DEPTHBIAS], RS[D3DRS_SLOPESCALEDEPTHBIAS], depthBits, (uint32_t)sh};
    if (lastS && !memcmp(in, last, sizeof in)) return lastS;
    memcpy(last, in, sizeof in);
    return lastS = rasterStateSlow(depthBits, sh);
}
static ID3D11RasterizerState* rasterStateSlow(uint32_t depthBits, bool shadowDbg) {
    float bias, slope; memcpy(&bias, &RS[D3DRS_DEPTHBIAS], 4); memcpy(&slope, &RS[D3DRS_SLOPESCALEDEPTHBIAS], 4);
    int ibias = (int)lround(bias * (float)(1u << depthBits));
    if (shadowDbg) { ibias += g_v.dbgShadowBias; slope += g_v.dbgShadowSlope; }
    std::string k = key(RS[D3DRS_FILLMODE], RS[D3DRS_CULLMODE], RS[D3DRS_SCISSORTESTENABLE], ibias, slope);
    auto it = g_rs.find(k); if (it != g_rs.end()) return it->second.Get();
    D3D11_RASTERIZER_DESC d{};
    d.FillMode = RS[D3DRS_FILLMODE] == D3DFILL_WIREFRAME ? D3D11_FILL_WIREFRAME : D3D11_FILL_SOLID;
    d.CullMode = RS[D3DRS_CULLMODE] == D3DCULL_CW ? D3D11_CULL_FRONT : RS[D3DRS_CULLMODE] == D3DCULL_CCW ? D3D11_CULL_BACK : D3D11_CULL_NONE;
    d.DepthBias = ibias; d.SlopeScaledDepthBias = slope; d.DepthClipEnable = TRUE; d.ScissorEnable = RS[D3DRS_SCISSORTESTENABLE] != 0;
    ComPtr<ID3D11RasterizerState> s; dev->CreateRasterizerState(&d, &s); g_rs[k] = s; return s.Get();
}
static ID3D11SamplerState* samplerStateSlow(int slot, bool cmp, uint32_t aniso, float bias);
// V1: aniso = forced anisotropy for this draw (0 = as the game set it). Only mipmapped, linear-minified, non-comparison
// pixel samplers are upgraded; point/no-mip samplers (UI, post, look-up tables) never are.
static ID3D11SamplerState* samplerState(int slot, bool cmp, uint32_t aniso = 0, float bias = 0.f) {   // memo per slot
    static uint32_t last[20][13]; static ID3D11SamplerState* lastS[20];
    const uint32_t* s = SS[slot];
    if (aniso && (cmp || slot >= 16 || s[D3DSAMP_MIPFILTER] == D3DTEXF_NONE || s[D3DSAMP_MINFILTER] < D3DTEXF_LINEAR)) aniso = 0;
    if (bias != 0.f && (cmp || slot >= 16 || s[D3DSAMP_MIPFILTER] == D3DTEXF_NONE || s[D3DSAMP_MINFILTER] < D3DTEXF_LINEAR)) bias = 0.f;
    uint32_t biasBits; memcpy(&biasBits, &bias, 4);
    const uint32_t in[13] = {s[D3DSAMP_ADDRESSU], s[D3DSAMP_ADDRESSV], s[D3DSAMP_ADDRESSW], s[D3DSAMP_BORDERCOLOR], s[D3DSAMP_MAGFILTER], s[D3DSAMP_MINFILTER], s[D3DSAMP_MIPFILTER],
                             s[D3DSAMP_MIPMAPLODBIAS], s[D3DSAMP_MAXMIPLEVEL], s[D3DSAMP_MAXANISOTROPY], (uint32_t)cmp, aniso, biasBits};
    if (lastS[slot] && !memcmp(in, last[slot], sizeof in)) return lastS[slot];
    memcpy(last[slot], in, sizeof in);
    return lastS[slot] = samplerStateSlow(slot, cmp, aniso, bias);
}
static ID3D11SamplerState* samplerStateSlow(int slot, bool cmp, uint32_t aniso, float bias) {
    const uint32_t* s = SS[slot];
    std::string k = key(s[D3DSAMP_ADDRESSU], s[D3DSAMP_ADDRESSV], s[D3DSAMP_ADDRESSW], s[D3DSAMP_BORDERCOLOR], s[D3DSAMP_MAGFILTER], s[D3DSAMP_MINFILTER], s[D3DSAMP_MIPFILTER],
                        s[D3DSAMP_MIPMAPLODBIAS], s[D3DSAMP_MAXMIPLEVEL], s[D3DSAMP_MAXANISOTROPY], cmp, aniso, bias);
    auto it = g_samp.find(k); if (it != g_samp.end()) return it->second.Get();
    D3D11_SAMPLER_DESC d{};
    auto addr = [](uint32_t a) { return (D3D11_TEXTURE_ADDRESS_MODE)std::clamp<uint32_t>(a, 1, 5); };
    d.AddressU = addr(s[D3DSAMP_ADDRESSU]); d.AddressV = addr(s[D3DSAMP_ADDRESSV]); d.AddressW = addr(s[D3DSAMP_ADDRESSW]);
    const uint32_t bc = s[D3DSAMP_BORDERCOLOR];
    d.BorderColor[0] = ((bc >> 16) & 255) / 255.f; d.BorderColor[1] = ((bc >> 8) & 255) / 255.f; d.BorderColor[2] = (bc & 255) / 255.f; d.BorderColor[3] = (bc >> 24) / 255.f;
    const uint32_t mag = s[D3DSAMP_MAGFILTER], min = s[D3DSAMP_MINFILTER], mip = s[D3DSAMP_MIPFILTER];
    if (aniso) { d.Filter = D3D11_FILTER_ANISOTROPIC; d.MaxAnisotropy = std::clamp<uint32_t>(std::max(aniso, s[D3DSAMP_MAXANISOTROPY]), 1, 16); }
    else if (mag == D3DTEXF_ANISOTROPIC || min == D3DTEXF_ANISOTROPIC) { d.Filter = cmp ? D3D11_FILTER_COMPARISON_ANISOTROPIC : D3D11_FILTER_ANISOTROPIC; d.MaxAnisotropy = std::clamp<uint32_t>(s[D3DSAMP_MAXANISOTROPY], 1, 16); }
    else {
        int f = (mip == D3DTEXF_LINEAR ? 1 : 0) | (mag >= D3DTEXF_LINEAR ? 4 : 0) | (min >= D3DTEXF_LINEAR ? 16 : 0);
        d.Filter = (D3D11_FILTER)(f | (cmp ? 0x80 : 0));
    }
    float lb; memcpy(&lb, &s[D3DSAMP_MIPMAPLODBIAS], 4); d.MipLODBias = lb - (aniso ? g_v.lodbias / 10.f : 0.f) + bias;
    // like DXVK (the game's renderer): MAXMIPLEVEL limits only mipmapped sampling; without a mip filter level 0 is used
    d.MinLOD = mip == D3DTEXF_NONE ? 0.f : (float)s[D3DSAMP_MAXMIPLEVEL]; d.MaxLOD = mip == D3DTEXF_NONE ? 0.f : D3D11_FLOAT32_MAX;
    d.ComparisonFunc = cmp ? D3D11_COMPARISON_LESS_EQUAL : D3D11_COMPARISON_NEVER;
    ComPtr<ID3D11SamplerState> x; dev->CreateSamplerState(&d, &x); g_samp[k] = x; return x.Get();
}

// ------------------------------------------------------------------ input layouts
static const char* usageName(uint32_t u) {
    static const char* n[] = {"POSITION", "BLENDWEIGHT", "BLENDINDICES", "NORMAL", "PSIZE", "TEXCOORD", "TANGENT", "BINORMAL", "TESSFACTOR", "POSITIONT", "COLOR", "FOG", "DEPTH", "SAMPLE"};
    return u < 14 ? n[u] : "?";
}
static DXGI_FORMAT declFormat(uint32_t t, const char** intType) {
    *intType = nullptr;
    switch (t) {
    case D3DDECLTYPE_FLOAT1: return DXGI_FORMAT_R32_FLOAT; case D3DDECLTYPE_FLOAT2: return DXGI_FORMAT_R32G32_FLOAT;
    case D3DDECLTYPE_FLOAT3: return DXGI_FORMAT_R32G32B32_FLOAT; case D3DDECLTYPE_FLOAT4: return DXGI_FORMAT_R32G32B32A32_FLOAT;
    case D3DDECLTYPE_D3DCOLOR: return DXGI_FORMAT_B8G8R8A8_UNORM;
    case D3DDECLTYPE_UBYTE4: *intType = "uint4"; return DXGI_FORMAT_R8G8B8A8_UINT;
    case D3DDECLTYPE_SHORT2: *intType = "int4"; return DXGI_FORMAT_R16G16_SINT;
    case D3DDECLTYPE_SHORT4: *intType = "int4"; return DXGI_FORMAT_R16G16B16A16_SINT;
    case D3DDECLTYPE_UBYTE4N: return DXGI_FORMAT_R8G8B8A8_UNORM;
    case D3DDECLTYPE_SHORT2N: return DXGI_FORMAT_R16G16_SNORM; case D3DDECLTYPE_SHORT4N: return DXGI_FORMAT_R16G16B16A16_SNORM;
    case D3DDECLTYPE_USHORT2N: return DXGI_FORMAT_R16G16_UNORM; case D3DDECLTYPE_USHORT4N: return DXGI_FORMAT_R16G16B16A16_UNORM;
    case D3DDECLTYPE_UDEC3: *intType = "uint4"; return DXGI_FORMAT_R10G10B10A2_UINT;
    case D3DDECLTYPE_FLOAT16_2: return DXGI_FORMAT_R16G16_FLOAT; case D3DDECLTYPE_FLOAT16_4: return DXGI_FORMAT_R16G16B16A16_FLOAT;
    default: return DXGI_FORMAT_UNKNOWN;
    }
}
static std::vector<D3DVERTEXELEMENT9> fvfDecl(uint32_t fvf) {
    std::vector<D3DVERTEXELEMENT9> e; WORD off = 0;
    auto add = [&](BYTE type, BYTE usage, BYTE idx, WORD size) { e.push_back({0, off, type, D3DDECLMETHOD_DEFAULT, usage, idx}); off += size; };
    switch (fvf & D3DFVF_POSITION_MASK) {
    case D3DFVF_XYZ: add(D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 0, 12); break;
    case D3DFVF_XYZRHW: add(D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_POSITIONT, 0, 16); break;
    case D3DFVF_XYZW: add(D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_POSITION, 0, 16); break;
    default: if ((fvf & D3DFVF_POSITION_MASK) >= D3DFVF_XYZB1) { add(D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 0, 12); int nb = (((fvf & D3DFVF_POSITION_MASK) - D3DFVF_XYZB1) >> 1) + 1; off += (WORD)(4 * nb); } break;
    }
    if (fvf & D3DFVF_NORMAL) add(D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_NORMAL, 0, 12);
    if (fvf & D3DFVF_PSIZE) add(D3DDECLTYPE_FLOAT1, D3DDECLUSAGE_PSIZE, 0, 4);
    if (fvf & D3DFVF_DIFFUSE) add(D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 0, 4);
    if (fvf & D3DFVF_SPECULAR) add(D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 1, 4);
    const int nt = (fvf & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
    for (int i = 0; i < nt; i++) {
        const int fmt = (fvf >> (16 + 2 * i)) & 3;   // 0 = 2 floats, 1 = 3, 2 = 4, 3 = 1
        static const BYTE ty[4] = {D3DDECLTYPE_FLOAT2, D3DDECLTYPE_FLOAT3, D3DDECLTYPE_FLOAT4, D3DDECLTYPE_FLOAT1};
        static const WORD sz[4] = {8, 12, 16, 4};
        add(ty[fmt], D3DDECLUSAGE_TEXCOORD, (BYTE)i, sz[fmt]);
    }
    return e;
}
struct Layout { ComPtr<ID3D11InputLayout> il; ID3D11VertexShader* vs = nullptr; uint32_t streamMask = 0; bool zero = false; std::string ikey; std::map<std::string, const char*> ints; };   // ikey/ints: integer inputs of the VS variant (thin_aa.inl builds its VS the same way)
static std::unordered_map<std::string, Layout> g_layouts;
static Layout* layoutFor(Shader& vs, const std::vector<D3DVERTEXELEMENT9>& decl, uint32_t declKey, bool fvf, uint32_t instMask) {
    std::string k = key(curVS, declKey, (uint32_t)fvf, instMask);
    auto it = g_layouts.find(k); if (it != g_layouts.end()) return it->second.il ? &it->second : nullptr;
    hh::CreateTimer _ct(&hh::g_createQ), _lt(&hh::g_layoutQ, &hh::g_layoutMost); hh::countLayout();
    Layout L; std::vector<D3D11_INPUT_ELEMENT_DESC> el; std::map<std::string, const char*> ints; std::string ikey;
    for (auto& in : vs.inputs) {
        const D3DVERTEXELEMENT9* m = nullptr;
        for (auto& e : decl) if (in.sem == usageName(e.Usage) && in.idx == e.UsageIndex) { m = &e; break; }
        if (!m && in.sem == "POSITION" && in.idx == 0) for (auto& e : decl) if (e.Usage == D3DDECLUSAGE_POSITIONT) { m = &e; break; }
        D3D11_INPUT_ELEMENT_DESC d{in.sem.c_str(), (UINT)in.idx, DXGI_FORMAT_R32G32B32A32_FLOAT, 16, 0, D3D11_INPUT_PER_VERTEX_DATA, 0};
        if (m) {
            const char* it2; d.Format = declFormat(m->Type, &it2);
            if (d.Format == DXGI_FORMAT_UNKNOWN) { WARN_ONCE("decltype" + std::to_string(m->Type), "vertex element type %u not supported", m->Type); d.Format = DXGI_FORMAT_R32G32B32A32_FLOAT; d.InputSlot = 16; d.AlignedByteOffset = 0; L.zero = true; }
            else {
                d.InputSlot = m->Stream; d.AlignedByteOffset = m->Offset; L.streamMask |= 1u << m->Stream;
                if (instMask & (1u << m->Stream)) { d.InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA; d.InstanceDataStepRate = 1; }
                if (it2) { std::string s = in.sem + std::to_string(in.idx); ints[s] = it2; ikey += s + it2; }
            }
        } else L.zero = true;
        el.push_back(d);
    }
    ID3DBlob* blob = vs.blob.Get(); L.vs = vs.vs.Get();
    if (!ints.empty()) L.vs = vsVariant(vs, ikey, ints, &blob);
    L.ikey = ikey; L.ints = ints;
    if (!L.vs || !blob || FAILED(dev->CreateInputLayout(el.data(), (UINT)el.size(), blob->GetBufferPointer(), blob->GetBufferSize(), &L.il))) {
        WARN_ONCE("il" + vs.name, "input layout failed for %s", vs.name.c_str());
        g_layouts[k] = Layout{}; return nullptr;
    }
    return &(g_layouts[k] = L);
}

// ------------------------------------------------------------------ targets
static uint32_t g_drawn, g_skipped, g_frame, g_frameDraws; static int g_dump; static bool g_dumpDirty;
static int g_probeX = -1, g_probeY = -1; static bool g_probePending; static std::vector<std::pair<int,int>> g_probes, g_probeNote; static std::string g_lastDrawDesc;   // g_probes: all pixels of the dump frame (r4_probe.txt, the white-rect guard, or note "probe x,y x,y" from the game process: ring.cpp probe=); g_probeX/Y = the first one
static int g_wrgProbeX = -1, g_wrgProbeY = -1;   // DX11 09/12: probe point set by the white-rect guard   // debug pixel probe (probeAfterDraw)   // g_dump: log every command of the frame (after a capture)
static const char* fmtName(uint32_t f) { static char b[16]; if (f > 255) { memcpy(b, &f, 4); b[4] = 0; } else sprintf_s(b, "%u", f); return b; }
// DX11 09/12 ([v] magenta=1, default on): a texture the game bound that has no SRV in the host (unknown id, MSAA surface,
// format not created) is drawn MAGENTA instead of black / undefined, and logged once per id with its description.
static ID3D11ShaderResourceView* missingTexSrv(uint32_t id, int slot, const std::string& psName) {
    static ComPtr<ID3D11ShaderResourceView> srv; static std::set<uint32_t> logged;
    if (!srv) {
        const uint32_t px = 0xFFFF00FFu; D3D11_TEXTURE2D_DESC d{}; d.Width = d.Height = 1; d.MipLevels = d.ArraySize = 1; d.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        d.SampleDesc.Count = 1; d.Usage = D3D11_USAGE_IMMUTABLE; d.BindFlags = D3D11_BIND_SHADER_RESOURCE; D3D11_SUBRESOURCE_DATA sd{&px, 4, 4};
        ComPtr<ID3D11Texture2D> t; if (SUCCEEDED(dev->CreateTexture2D(&d, &sd, &t))) dev->CreateShaderResourceView(t.Get(), nullptr, &srv);
    }
    if (logged.size() < 64 && logged.insert(id).second) Log("missing texture: %s bound at s%d for ps %s has no SRV here - drawn magenta", texDesc(id).c_str(), slot, psName.c_str());
    return srv.Get();
}
static std::string texDesc(uint32_t id) {
    const Res* it = res(id); if (!it) return id ? "?" + std::to_string(id) : "-";
    const Res& r = *it; char b[128]; sprintf_s(b, "%u[%s %ux%u t%u l%u u%X p%u up%u cp%u%s]", id, fmtName(r.fmt), r.w, r.h, r.type, r.levels, r.usage, r.pool, r.uploads, r.copiesIn, r.tex ? "" : " NOGPU"); return b;
}
static std::map<std::string, int> g_skipWhy;
struct DepthTex { ComPtr<ID3D11Texture2D> tex; ComPtr<ID3D11ShaderResourceView> srv; ComPtr<ID3D11DepthStencilView> dsv; UINT w = 0, h = 0; uint32_t samples = 0; };
static std::map<uint64_t, DepthTex> g_proxyDS;
static DepthTex g_boundDepth;   // shimmer 25.12: the depth the bound draws really use: the game's, or its proxy when the scene is drawn at another size (render scale, upscaler)
static void skip(const std::string& why) { g_skipped++; g_skipWhy[why]++; }

static Res* g_rtW[4];                       // resources of the bound render targets (resolve cache: marked written per draw)
static inline void markTargetsWritten() { for (Res* r : g_rtW) if (r) r->rsvDirty = true; }
static float g_vsx = 1.f, g_vsy = 1.f;     // V7: D3D11 / D3D9 pixel ratio of the bound target (1 unless render scale is on)
static inline D3D11_VIEWPORT scaledVP(const D3D11_VIEWPORT& v) { return {v.TopLeftX * g_vsx, v.TopLeftY * g_vsy, v.Width * g_vsx, v.Height * g_vsy, v.MinDepth, v.MaxDepth}; }
static inline D3D11_RECT scaledRect(const D3D11_RECT& r, float sx, float sy) {
    return {(LONG)floorf(r.left * sx), (LONG)floorf(r.top * sy), (LONG)ceilf(r.right * sx), (LONG)ceilf(r.bottom * sy)};
}
// B2 (r7g shadow mode): while set, draws go into copies of the bound targets (bsp_r4host_r7g.inl startRun / onD3dDraw)
static bool g_r7Ovr; static ID3D11RenderTargetView* g_r7RtvOvr[4]; static ID3D11DepthStencilView* g_r7DsvOvr;
static bool bindTargets(uint32_t& outW, uint32_t& outH, uint32_t& depthBits) {
    ID3D11RenderTargetView* rtv[4] = {}; UINT n = 0; outW = outH = 0; uint32_t rtSamples = 0, out11W = 0, out11H = 0; g_rtSamples = 1;
    const bool srgb = RS[D3DRS_SRGBWRITEENABLE] != 0;
    for (int i = 0; i < 4; i++) {
        g_rtW[i] = nullptr;
        if (!RT[i]) continue;
        Res* r; uint32_t lv; rtv[i] = rtvOf(RT[i], srgb, &r, &lv);
        if (rtv[i]) g_rtW[i] = r;
        if (r && (rtv[i] || r->fm.null) && !outW) {
            outW = std::max(1u, r->w >> lv); outH = std::max(1u, r->h >> lv); rtSamples = r->samples; g_rtSamples = std::max(1u, r->samples);
            out11W = std::max(1u, r->w11 >> lv); out11H = std::max(1u, r->h11 >> lv);
        }
        if (rtv[i]) n = i + 1;
    }
    Res* dr = nullptr; ID3D11DepthStencilView* dsv = DS ? dsvOf(DS, &dr) : nullptr;
    depthBits = dr && dr->fm.dsv == DXGI_FORMAT_D16_UNORM ? 16 : 24;
    if (!outW && dr) { out11W = dr->w11; out11H = dr->h11; }
    g_vsx = outW ? (float)out11W / outW : dr && dr->w ? (float)dr->w11 / dr->w : 1.f;   // V7: D3D9 pixels -> D3D11 pixels of this target
    g_vsy = outH ? (float)out11H / outH : dr && dr->h ? (float)dr->h11 / dr->h : 1.f;
    if (dsv && dr && outW && (dr->w11 != out11W || dr->h11 != out11H || dr->samples != rtSamples)) {
        // D3D11 needs equal sizes: the draws use a proxy depth of the render target's size. It is bound even when depth
        // and stencil are off, because the game's Clear(Z|STENCIL) happens in that state and must reach the proxy
        // (07/12: the reflection pass' proxy was never cleared -> reflection alpha wrong -> ship shadows on water missing)
        {
            const uint64_t k = ((uint64_t)rtSamples << 56) | ((uint64_t)out11W << 28) | out11H;   // proxy depth of the render target size / samples
            auto& p = g_proxyDS[k];
            if (!p.dsv) {
                D3D11_TEXTURE2D_DESC d{}; d.Width = out11W; d.Height = out11H; d.MipLevels = 1; d.ArraySize = 1; d.Format = DXGI_FORMAT_R24G8_TYPELESS; d.SampleDesc.Count = std::max(1u, rtSamples); d.BindFlags = D3D11_BIND_DEPTH_STENCIL | (d.SampleDesc.Count == 1 ? D3D11_BIND_SHADER_RESOURCE : 0);
                dev->CreateTexture2D(&d, nullptr, &p.tex); p.w = out11W; p.h = out11H; p.samples = d.SampleDesc.Count;
                D3D11_DEPTH_STENCIL_VIEW_DESC v{}; v.Format = DXGI_FORMAT_D24_UNORM_S8_UINT; v.ViewDimension = p.samples > 1 ? D3D11_DSV_DIMENSION_TEXTURE2DMS : D3D11_DSV_DIMENSION_TEXTURE2D; dev->CreateDepthStencilView(p.tex.Get(), &v, &p.dsv);
                if (p.samples == 1) { D3D11_SHADER_RESOURCE_VIEW_DESC sv{}; sv.Format = DXGI_FORMAT_R24_UNORM_X8_TYPELESS; sv.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; sv.Texture2D.MipLevels = 1; dev->CreateShaderResourceView(p.tex.Get(), &sv, &p.srv); }
                ctx->ClearDepthStencilView(p.dsv.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1, 0);
                WARN_ONCE("proxyds" + std::to_string(k), "render target %ux%u x%u does not match its depth buffer %ux%u x%u: separate depth used (D3D11 rule)", outW, outH, rtSamples, dr->w, dr->h, dr->samples);
            }
            dsv = p.dsv.Get(); if (tmpOn()) g_boundDepth = p;
        }
    } else if (tmpOn() && dsv && dr) { g_boundDepth.dsv = dsv; g_boundDepth.srv = dr->srv; g_boundDepth.w = dr->w11; g_boundDepth.h = dr->h11; g_boundDepth.samples = dr->samples; g_boundDepth.tex = (ID3D11Texture2D*)dr->tex.Get(); }
    if (!outW && dr) { outW = dr->w; outH = dr->h; }
    if (g_r7Ovr) { for (int i = 0; i < 4; i++) if (rtv[i]) rtv[i] = g_r7RtvOvr[i]; if (dsv) dsv = g_r7DsvOvr; }   // B2 shadow: same views, copied resources
    ctx->OMSetRenderTargets(n, rtv, dsv);
    return n || dsv;
}

// ------------------------------------------------------------------ draw
static D3D11_PRIMITIVE_TOPOLOGY topo(uint32_t t) {
    switch (t) {
    case D3DPT_POINTLIST: return D3D11_PRIMITIVE_TOPOLOGY_POINTLIST; case D3DPT_LINELIST: return D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
    case D3DPT_LINESTRIP: return D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP; case D3DPT_TRIANGLELIST: return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    case D3DPT_TRIANGLESTRIP: return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP; default: return D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED;
    }
}
static uint32_t vertsFor(uint32_t t, uint32_t n) {
    switch (t) { case D3DPT_POINTLIST: return n; case D3DPT_LINELIST: return 2 * n; case D3DPT_LINESTRIP: return n + 1; case D3DPT_TRIANGLELIST: return 3 * n; default: return n + 2; }
}
static uint32_t upload(ComPtr<ID3D11Buffer>& b, uint32_t& pos, const void* data, uint32_t n, uint32_t align) {
    pos = (pos + align - 1) / align * align;
    D3D11_MAP m = D3D11_MAP_WRITE_NO_OVERWRITE;
    if (pos + n > kUpBytes) { pos = 0; m = D3D11_MAP_WRITE_DISCARD; }
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(b.Get(), 0, m, 0, &ms))) return UINT32_MAX;
    memcpy((uint8_t*)ms.pData + pos, data, n); ctx->Unmap(b.Get(), 0);
    const uint32_t at = pos; pos += n; return at;
}

// ---- per-draw binding cache (07/12: 5 400 draws/frame in a battle cost 28 ms at ~5 us each; most of it was setting
// every state again, string keys for the state-object maps and unbinding/rebinding 20 SRVs around each draw).
// D3D11 calls are made only for what changed since the previous draw. invalidateBinds() after any code that binds
// its own pipeline state (blits, clears, stretch, present, snapshots) or destroys objects.
static struct Bound {
    bool valid = false;
    ID3D11VertexShader* vs; ID3D11PixelShader* ps; ID3D11InputLayout* il; D3D11_PRIMITIVE_TOPOLOGY topo;
    ID3D11Buffer* vb[17]; UINT vst[17], vof[17];
    ID3D11BlendState* bs; float bf[4]; ID3D11DepthStencilState* dss; UINT sref; ID3D11RasterizerState* rs;
    ID3D11ShaderResourceView* srv[16]; ID3D11SamplerState* smp[16]; ID3D11ShaderResourceView* vsrv[4]; ID3D11SamplerState* vsmp[4];
    ID3D11Buffer* vcb[2]; ID3D11Buffer* pcb[2]; UINT vcbFirst, pcbFirst, vcbCount, pcbCount;
    D3D11_VIEWPORT vp; D3D11_RECT sc;
    ID3D11Buffer* ib; DXGI_FORMAT ibFmt; UINT ibOff;
    bool srvValid = false;                      // cleared when render targets change (D3D11 may have nulled an SRV)
} g_b;
static struct TargetMemo { uint32_t rt[4], ds, srgb, zen, sen; uint32_t w, h, bits; bool ok, valid; } g_tm;
static void invalidateBinds() { g_b.valid = false; g_b.srvValid = false; g_tm.valid = false; g_b.ib = nullptr; }
// g_tm (targets memo): same render targets / depth / sRGB / z state as the previous draw -> no rebinding at all

// D3D11.1 constant buffer offsetting: the 256-register DX9 constant files go into one ring buffer written with
// NO_OVERWRITE (no buffer renaming per draw) and are bound by offset.
static ComPtr<ID3D11DeviceContext1> ctx1; static ComPtr<ID3D11Buffer> cbRing; static uint32_t cbRingPos; static bool g_cbOffsets;
static uint32_t kCbRing = 16u << 20;   // env R4_CBRING_KB: smaller ring for tests (wraps often)
static void bindIB(ID3D11Buffer* b, DXGI_FORMAT f, UINT off) {
    if (!g_b.valid || g_b.ib != b || g_b.ibFmt != f || g_b.ibOff != off) { ctx->IASetIndexBuffer(b, f, off); g_b.ib = b; g_b.ibFmt = f; g_b.ibOff = off; }
}
// what the last draw bound, for quickDraw(): its constant ranges and the state it was made for
static UINT g_vsFirst, g_psFirst, g_vsNum = 256, g_psNum = 256, g_vsHas, g_psHas;
static uint32_t g_stateGen = 1;                                          // counts every change except constants, streams, the index buffer and draws
static bool g_quickCall; static uint64_t g_quickDraws; static Shader *g_quickVs, *g_quickPs;
static struct { uint32_t gen = 0; uint32_t prim; struct Layout* L; UINT vNeed, pNeed; } g_quick;
static void writeConstants(UINT vNeed, UINT pNeed) {                      // only what the two shaders read; a change above that stays noted for a later shader
    bool v = vscDirty || vNeed > g_vsHas || (g_vscPart && g_vscLow < vNeed), p = pscDirty || pNeed > g_psHas || (g_pscPart && g_pscLow < pNeed);
    if (!v && !p) return;
    D3D11_MAP m = D3D11_MAP_WRITE_NO_OVERWRITE; if (cbRingPos + ((v ? vNeed : 0) + (p ? pNeed : 0)) * 16 > kCbRing) { cbRingPos = 0; m = D3D11_MAP_WRITE_DISCARD; v = p = true; }
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(cbRing.Get(), 0, m, 0, &ms))) return;
    if (v) { memcpy((uint8_t*)ms.pData + cbRingPos, VSC, vNeed * 16); g_vsFirst = cbRingPos / 16; g_vsNum = g_vsHas = vNeed; cbRingPos += vNeed * 16; vscDirty = g_vscPart = false; g_vscLow = 256; }
    if (p) { memcpy((uint8_t*)ms.pData + cbRingPos, PSC, pNeed * 16); g_psFirst = cbRingPos / 16; g_psNum = g_psHas = pNeed; cbRingPos += pNeed * 16; pscDirty = g_pscPart = false; g_pscLow = 256; }
    ctx->Unmap(cbRing.Get(), 0);
}
static void bindConstants(bool all) {
    ID3D11Buffer* b = cbRing.Get();
    if (all || g_b.vcb[0] != b || g_b.vcbFirst != g_vsFirst || g_b.vcbCount != g_vsNum) { ctx1->VSSetConstantBuffers1(0, 1, &b, &g_vsFirst, &g_vsNum); g_b.vcb[0] = b; g_b.vcbFirst = g_vsFirst; g_b.vcbCount = g_vsNum; }
    if (all || g_b.pcb[0] != b || g_b.pcbFirst != g_psFirst || g_b.pcbCount != g_psNum) { ctx1->PSSetConstantBuffers1(0, 1, &b, &g_psFirst, &g_psNum); g_b.pcb[0] = b; g_b.pcbFirst = g_psFirst; g_b.pcbCount = g_psNum; }
}
static void initCbRing() {
    D3D11_FEATURE_DATA_D3D11_OPTIONS o{};
    if (FAILED(dev->CheckFeatureSupport(D3D11_FEATURE_D3D11_OPTIONS, &o, sizeof o)) || !o.ConstantBufferOffsetting || !o.MapNoOverwriteOnDynamicConstantBuffer || FAILED(ctx.As(&ctx1))) {
        Log("constant buffer offsetting / NO_OVERWRITE on constant buffers not available: per-draw DISCARD path"); return;
    }
    if (const char* e = getenv("R4_CBRING_KB")) { kCbRing = std::max(16u, (uint32_t)atoi(e)) << 10; Log("constant ring %u KB (R4_CBRING_KB)", kCbRing >> 10); }
    D3D11_BUFFER_DESC d{kCbRing, D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0};
    g_cbOffsets = SUCCEEDED(dev->CreateBuffer(&d, nullptr, &cbRing));
}

// oceanopt 19/12: the sea PS emulates the D3D9 alpha test with discard, and the sea draw writes depth: a PS with discard + depth write makes
// the GPU test depth / stencil AFTER shading (late Z), so every sea pixel behind the ships (drawn before the sea) and outside the stencil
// mask was shaded for nothing. The sea always writes alpha 1.0, so when the game's alpha test passes 1.0 (USN17: alpha test off) the host
// binds the same PS built without the discard (V5_ATEST=0): same picture, early Z. g_v5NoAT = this draw may use it.
// Bug check (owner rule): oceanPsCheck runs once at V5 init on all four sea PS blobs (disassembly): none may shade per sample
// (SV_SampleIndex / sample interpolation: MSAA x4 = 4x the cost), the two V5_ATEST=0 ones must have no discard, the two others must have
// one; a failing no-discard blob is not used (the discard variant stays) and the log says "BSPCHECK ocean_ps FAIL".
// tools/checks/ocean_ps_check.py checks the same at build time.
static bool g_v5NoAT;
static bool alphaTestPassesOne() {   // same rule as the PS (g_fix.x = func, g_fix.y = ref) for alpha = 1.0
    if (!RS[D3DRS_ALPHATESTENABLE] || atocActive()) return true;
    const uint32_t f = RS[D3DRS_ALPHAFUNC]; const float a = 1.f, r = (RS[D3DRS_ALPHAREF] & 255) / 255.f;
    return f == 0 || f == 8 || (f == 2 && a < r) || (f == 3 && a == r) || (f == 4 && a <= r) || (f == 5 && a > r) || (f == 6 && a != r) || (f == 7 && a >= r);
}
static bool oceanPsCheck(const void* bc, size_t n, bool wantDiscard, const char* name) {
    bool perSample = false, discard = false;
    if (!shaderScan(bc, n, perSample, discard, name)) { Log("BSPCHECK ocean_ps FAIL %s: cannot disassemble", name); return false; }
    const bool ok = !perSample && discard == wantDiscard;
    Log("BSPCHECK ocean_ps %s %s: per-sample %d, discard %d (want %d)", ok ? "ok" : "FAIL", name, (int)perSample, (int)discard, (int)wantDiscard);
    return ok;
}
static const float* oceanViewProj();   // wakebuf v2: cViewProjMat of the sea draw (defined after loadVsRegs)
namespace flashmeter { static bool pending; static void noteFinal(); static void draw(); }   // 25.12: how bright the picture is before a flash: bsp_r4host_flashmeter.inl
namespace nightl { static bool pending; static void noteDraw(const std::string& psName); static void draw(); static bool wanted(); static void onRecord(const Rec* r); static void summary(); }   // night lights 22/12: bsp_r4host_night.inl
#include "bsp_r4host_wake.inl"   // ship wake S1 (namespace wakeh), used by v5::beforeDraw
#include "bsp_r4host_rainfx.inl"   // V4 rain / lightning (namespace rainfx): cbRainFx for the sea draw, flash kick in prepareDraw
#include "bsp_r4host_birds.inl"   // island life J8 (namespace islandh): foliage wind (cbFix.g_life) + birds after the sea draw
#include "bsp_r4host_sky.inl"   // sky_clouds (namespace sky): our skies as a cube, their clock, sky::sunThroughCloud() for the sea draw
#include "flag_packet.h"   // vflag: GPU flags (OP_FLAG_INST / OP_FLAG_TEX from clean\own\fx\flags.cpp)
namespace flagsh { static void onDraw(Shader& vs, Shader& ps); static void onQuickDraw(Shader* vs); static void after(); static void onRecord(const Rec* r); static void summary(); }   // bsp_r4host_flags.inl
namespace farmarksh { static bool pending; static void onDraw(Shader& vs, Shader& ps); static void draw(); }   // bsp_r4host_farmarks.inl

// ------------------------------------------------------------------ V5 ocean pass (ocean_v5=1, ban patch 09/12)
// The game draws the sea once per frame with ocean_vertexsampler0T3 (or ocean0*): that PS is replaced by PS_OceanV5, which
// redoes the game's steps (ship reflection RT, shadow + wake foam, sky cube, refraction + depth, fog, water mask, HDR encode)
// and changes the shading (Fresnel with roughness, roughness over distance, dark water body + per-channel absorption, crest SSS,
// GGX sun, Jacobian foam). Extra inputs, bound only for that draw: b2 = cbV5, t12 = the game's 64x64 wave tile (the HeightMap
// of oceanheightmapgen), t13 = slope / J / foam (CS_SurfaceV5, once per frame, ping-pong for the foam decay), s12 = linear wrap.
namespace sunpost {
static bool pending;
static uint32_t frame;
static float u, v, fade;
static void capture(const float* m, const float* light, const float* color, float& spec) {
    fade = 0;
    // Weak direct light is the overcast proxy.
    if (!m || !(light[1] > 0 && color[0] + color[1] + color[2] > 0.45f)) return;
    auto project = [&](int i) {
        return m[i*4] * light[0] + m[i*4+1] * light[1] + m[i*4+2] * light[2];
    };
    const float x = project(0), y = project(1), w = project(3);
    if (!(w > 0 && fabsf(x) < w && fabsf(y) < w)) return;
    frame = g_frame;
    u = 0.5f + 0.5f * x / w;
    v = 0.5f - 0.5f * y / w;
    fade = std::min(1.f, 12.f * (1.f - std::max(fabsf(x), fabsf(y)) / w)) * std::min(1.f, 20.f * light[1]);
    spec *= 1.f + fade * std::max(0.f, 1.f - 2.f * light[1]) * g_v.sunSea * 0.008f;
}
}
namespace v5 {
static ComPtr<ID3D11PixelShader> psNoAT; static unsigned g_v5NoATDraws = 0;
// oceanopt 19/12 hash lattice: 513 x 513 RG32F, entry (x + 256, y + 256) = hash22(x, y) (ocean_v5_game.hlsl), filled once by CS_HashLattice at
// init and bound at t11 for every sea draw. latOk = filled and the self-check passed (BSPCHECK ocean_hash); the sea PS has no other hash path.
static ComPtr<ID3D11Texture2D> latTex; static ComPtr<ID3D11ShaderResourceView> latSrv; static bool latOk; static unsigned latUnbound;
static void cpuHash22(int x, int y, float out[2]) {   // hash22 of ocean_v5_game.hlsl on the CPU (self-check only; integers: bit-exact)
    uint32_t a = ((uint32_t)x & 511u) * 1664525u + 1013904223u, b = ((uint32_t)y & 511u) * 1664525u + 1013904223u;
    for (int k = 0; k < 2; k++) { a += b * 1664525u; b += a * 1664525u; a ^= a >> 16; b ^= b >> 16; }
    out[0] = (float)(a >> 8) / 16777216.f; out[1] = (float)(b >> 8) / 16777216.f;
}
static bool latticeInit() {
    D3D11_TEXTURE2D_DESC td{513, 513, 1, 1, DXGI_FORMAT_R32G32_FLOAT, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS, 0, 0};
    ComPtr<ID3D11ComputeShader> c; ComPtr<ID3D11UnorderedAccessView> u;
    if (FAILED(dev->CreateComputeShader(g_csHashLattice, sizeof g_csHashLattice, nullptr, &c)) || FAILED(dev->CreateTexture2D(&td, nullptr, &latTex)) ||
        FAILED(dev->CreateShaderResourceView(latTex.Get(), nullptr, &latSrv)) || FAILED(dev->CreateUnorderedAccessView(latTex.Get(), nullptr, &u))) { Log("BSPCHECK ocean_hash FAIL: cannot create the lattice"); return false; }
    ctx->CSSetShader(c.Get(), nullptr, 0); ctx->CSSetUnorderedAccessViews(0, 1, u.GetAddressOf(), nullptr); ctx->Dispatch(65, 65, 1);
    ID3D11UnorderedAccessView* nu = nullptr; ctx->CSSetUnorderedAccessViews(0, 1, &nu, nullptr); ctx->CSSetShader(nullptr, nullptr, 0);
    // self-check: 64 entries (corners, the +-256 tie rows, spread) read back and compared with the CPU hash
    td.Usage = D3D11_USAGE_STAGING; td.BindFlags = 0; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ; ComPtr<ID3D11Texture2D> st;
    if (FAILED(dev->CreateTexture2D(&td, nullptr, &st))) { Log("BSPCHECK ocean_hash FAIL: no staging texture"); return false; }
    ctx->CopyResource(st.Get(), latTex.Get()); D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(st.Get(), 0, D3D11_MAP_READ, 0, &ms))) { Log("BSPCHECK ocean_hash FAIL: map"); return false; }
    int exact = 0, nonzero = 0;
    for (int k = 0; k < 64; k++) {
        const int x = k < 4 ? (k & 1) * 512 : (k * 97 + 13) % 513, y = k < 4 ? (k >> 1) * 512 : (k * 61 + 7) % 513;
        const float* g = (const float*)((const uint8_t*)ms.pData + y * ms.RowPitch) + 2 * x; float h[2]; cpuHash22(x - 256, y - 256, h);
        exact += g[0] == h[0] && g[1] == h[1]; nonzero += g[0] != 0.f && g[1] != 0.f;
    }
    ctx->Unmap(st.Get(), 0);
    const bool ok = exact == 64 && nonzero >= 60;
    Log("BSPCHECK ocean_hash %s: lattice 513x513 filled by CS_HashLattice, 64 entries vs CPU hash: %d exact, %d non-zero",
        ok ? "ok" : "FAIL", exact, nonzero);
    return ok;
}   // oceanopt 19/12: PS_OceanV5 without discard; draws that could use it
struct Cb { float scatter[4], sss[4], absorb[4], rough[4], foam[4], tile[4], sun[4], sunCol[4], haze[4], mix[4], foam2[4], ext[4], shoreA[4], shoreB[4], cloud[4]; };   // ext: V5.1 (cbV5.v5Ext); foam2: DX11 10/12; shoreA/B: J3 22/12
static_assert(sizeof(Cb) == 240, "cbV5");
struct Preset { float scatter[4], sss[4], absorb[4], rough[4], foam[3], haze[4], skyGain, sunSpec, sunMax, csBias, csScale, csDecay, foamCov, specRough; };
// MOD\migrate\ocean\v5_proto\README.md (presets): 1 deep Pacific, 2 tropical coast, 3 overcast. absorb.w = share of the game's grey C28.x
static const Preset kPreset[3] = {
    {{0.f, 0.006f, 0.030f, 1.f}, {0.09f, 0.50f, 0.46f, 1.0f}, {0.340f, 0.0565f, 0.0092f, 0.5f}, {0.07f, 0.32f, 3000.f, 0.0204f}, {1.0f, 0.55f, 0.85f}, {1.f, 7000.f, 1.f, 700.f}, 0.92f, 1.2f, 4.f, 0.35f, 2.0f, 0.6f, 0.040f, 0.11f},
    {{0.f, 0.018f, 0.035f, 1.f}, {0.10f, 0.62f, 0.52f, 1.2f}, {0.45f, 0.090f, 0.060f, 0.5f},     {0.06f, 0.28f, 3000.f, 0.0204f}, {0.6f, 0.60f, 0.85f}, {1.f, 6000.f, 1.f, 500.f}, 0.92f, 1.2f, 4.f, 0.30f, 2.0f, 0.7f, 0.025f, 0.10f},
    {{0.004f, 0.016f, 0.020f, 1.f}, {0.12f, 0.40f, 0.36f, 0.5f}, {0.40f, 0.10f, 0.08f, 0.5f},    {0.12f, 0.42f, 2200.f, 0.0204f}, {1.0f, 0.55f, 0.80f}, {1.f, 2600.f, 1.f, 600.f}, 0.85f, 0.4f, 2.f, 0.40f, 1.6f, 0.4f, 0.070f, 0.16f},   // V5.1: p3 = default since DX11 09/12 -> foam cover kept at 4% like p1; 24.12: 7% = the cover of a full storm (foamOfSea takes it down on a calmer sea)
};
// J3 (22/12, [v] ocean_v5_region=1): the sea colour of each scene. ocean_v5/sea_presets.tsv, built in as g_seaPresetsSrc: preset rows = a base
// kPreset (roughness, sun, foam cover, haze) with their own body colour (scatter), absorption, crest light, shallow tint and shore foam; scene rows =
// the preset of each scene, "*" = every scene not listed. The game sends the mission's scene (OP_SEA_SCENE) at mission start. Checked by
// tools/checks/sea_presets.py (every scene of the game data has a row; the shallow tint's depth rule on WARP).
struct SeaPreset { std::string name; int base = 3; float scatter[3] = {}, absorb[3] = {}, sss[3] = {}, nearC[3] = {}, deepC[3] = {}, shallowMax = 0.f, shoreFoam = 0.f; };
struct SeaRow { int preset = -1; std::string region, time, weather; };
static std::vector<SeaPreset> g_seaP; static std::map<std::string, SeaRow> g_seaRows; static bool g_seaParsed = false;
static int g_seaCur = -1; static std::string g_seaKey; static std::vector<uint8_t> g_seaRec;   // the scene's row; the last OP_SEA_SCENE (a trace starts with it)
static uint32_t g_seaScenes = 0, g_seaUnknown = 0;
static std::string seaKey(const char* path) {   // = key() of tools/checks/sea_presets.py: lower case, '/', after "scenes/", no "realistic/", no ".scn"
    std::string p(path); for (char& ch : p) ch = ch == '\\' ? '/' : (char)tolower((unsigned char)ch);
    const size_t i = p.rfind("scenes/"); if (i != std::string::npos) p = p.substr(i + 7);
    if (p.rfind("realistic/", 0) == 0) p = p.substr(10);
    if (p.size() > 4 && p.compare(p.size() - 4, 4, ".scn") == 0) p.resize(p.size() - 4);
    return p;
}
static void seaParse() {
    if (g_seaParsed) return;
    g_seaParsed = true;
    std::map<std::string, int> idx; std::vector<std::pair<std::string, std::vector<std::string>>> scenes; int lineNo = 0, bad = 0;
    for (const char* s = g_seaPresetsSrc; *s;) {
        const char* e = strchr(s, '\n'); if (!e) e = s + strlen(s);
        std::string line(s, e); s = *e ? e + 1 : e; lineNo++;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        std::vector<std::string> c; for (size_t a = 0;;) { const size_t b = line.find('\t', a); c.push_back(line.substr(a, b == std::string::npos ? std::string::npos : b - a)); if (b == std::string::npos) break; a = b + 1; }
        auto tri = [](const std::string& t, float* v) { return sscanf_s(t.c_str(), "%f %f %f", v, v + 1, v + 2) == 3; };
        if (c[0] == "preset" && c.size() >= 10 && g_seaP.size() < 16) {
            SeaPreset p; p.name = c[1]; p.base = std::clamp(atoi(c[2].c_str()), 1, 3);
            if (tri(c[3], p.scatter) && tri(c[4], p.absorb) && tri(c[5], p.sss) && tri(c[6], p.nearC) && tri(c[7], p.deepC)) {
                p.shallowMax = std::clamp((float)atof(c[8].c_str()), 0.f, 1.f); p.shoreFoam = std::clamp((float)atof(c[9].c_str()), 0.f, 1.f);
                idx[p.name] = (int)g_seaP.size(); g_seaP.push_back(p);
            } else bad++;
        } else if (c[0] == "scene" && c.size() >= 7) scenes.push_back({c[1], c});
        else bad++;
    }
    for (auto& [k, c] : scenes) { auto it = idx.find(c[6]); if (it == idx.end()) { bad++; continue; } g_seaRows[k] = SeaRow{it->second, c[3], c[4], c[5]}; }
    Log("sea presets: %zu presets, %zu scenes (sea_presets.tsv, %d lines, %d bad rows)%s", g_seaP.size(), g_seaRows.size(), lineNo, bad, g_seaRows.count("*") ? "" : ", NO default row");
}
static void seaOnRecord(const Rec* r) {
    const uint32_t n = r->size - (uint32_t)sizeof(Rec);
    if (n < sizeof(seasc::Scene)) { WARN_ONCE("searec", "sea scene: record of %u bytes", n); return; }
    seasc::Scene sc; memcpy(&sc, r + 1, sizeof sc); sc.path[sizeof sc.path - 1] = 0;
    g_seaRec.assign((const uint8_t*)r, (const uint8_t*)r + r->size);
    const std::string k = seaKey(sc.path);
    if (k == g_seaKey) return;
    seaParse(); g_seaKey = k; g_seaScenes++;
    auto it = g_seaRows.find(k); const bool known = it != g_seaRows.end();
    if (!known) { g_seaUnknown++; it = g_seaRows.find("*"); }
    g_seaCur = it != g_seaRows.end() ? it->second.preset : -1;
    if (g_seaCur >= 0) Log("sea: scene %s -> preset %s (%s, %s, %s)%s", sc.path, g_seaP[g_seaCur].name.c_str(), it->second.region.c_str(), it->second.time.c_str(),
                           it->second.weather.c_str(), known ? "" : " - scene not in sea_presets.tsv: default row");
    else Log("sea: scene %s: no row and no default row in sea_presets.tsv, kPreset %d", sc.path, g_v.oceanV5Preset);
}
static const SeaPreset* seaCurrent() {   // nullptr = the old fixed kPreset[ocean_v5_preset]
    if (!g_v.oceanV5Region) return nullptr;
    seaParse();
    if (g_v.oceanV5RegionForce > 0) return g_v.oceanV5RegionForce <= (int)g_seaP.size() ? &g_seaP[g_v.oceanV5RegionForce - 1] : nullptr;
    if (g_seaCur < 0) { auto it = g_seaRows.find("*"); return it != g_seaRows.end() ? &g_seaP[it->second.preset] : nullptr; }   // before the first scene (menu)
    return &g_seaP[g_seaCur];
}
static ComPtr<ID3D11ComputeShader> cs; static ComPtr<ID3D11Buffer> cb, csCb; static ComPtr<ID3D11SamplerState> smp;
static ComPtr<ID3D11Texture2D> surf[2]; static ComPtr<ID3D11ShaderResourceView> surfSrv[2]; static ComPtr<ID3D11UnorderedAccessView> surfUav[2];
static int cur = 0; static bool ready = false, failed = false;
static uint32_t tileId = 0, lastCsFrame = ~0u, draws = 0, csRuns = 0, noTile = 0;
static float tileL = 0.f, waveScale[3] = {}, simTime = 0.f;
// V5.1 automatic foam threshold: every 30 CS runs the newest slope/J/foam tile (mip 0) is copied to a staging texture and read
// back without waiting a few frames later (foamTileCopy / foamTileRead: only after the GPU said the copy is done). A feedback loop keeps the share of the tile with
// foam > 0.25 (foam lasts 1/decay s, so it covers more than the J seeds) at foamCov: seed share covSeed is scaled by
// sqrt(target / measured), bias = the J value below which covSeed of the tile lies, scale = 1 / (bias - J at covSeed/10).
static bool syncReadback;   // replay (--bench): wait for the read-back, so the foam threshold changes at the same frame every run (OCEAN-64 09/12)
static uint32_t autoN = 0;
// Three staging copies in turn, oldest first; no free copy = this round is left out, the threshold keeps its value. Nothing here may ask DXVK about work that is
// still on its way: Map (DO_NOT_WAIT or not) AND GetData of a query (DONOTFLUSH or not) first wait until its worker thread has worked off everything recorded before,
// with the GPU behind that is the whole queue (25.12: 90 .. 140 ms every 30th frame in GetData, PW02 at 4K on an A40; 13 .. 67 ms in Map on an RTX 3080). The value of a
// fence is only read from memory. Without fences (Windows before 1703): a copy is asked for after 16 frames.
// Checks: tools/checks/readback_wait.py (source), tools/visuals/beat_judge.py (slow frames at a fixed distance in a flight).
struct FoamTile { ComPtr<ID3D11Texture2D> tex; bool pending = false; uint32_t order = 0, frame = 0; };
static FoamTile foamTiles[3]; static uint32_t foamOrder = 0, foamReads = 0, foamSkips = 0;
static ComPtr<ID3D11Fence> foamFence; static ComPtr<ID3D11DeviceContext4> foamCtx;
static bool foamTilesReady() {
    if (foamTiles[2].tex) return true;
    D3D11_TEXTURE2D_DESC td{64, 64, 1, 1, DXGI_FORMAT_R16G16B16A16_FLOAT, {1, 0}, D3D11_USAGE_STAGING, 0, D3D11_CPU_ACCESS_READ, 0};
    for (FoamTile& f : foamTiles) if (!f.tex && FAILED(dev->CreateTexture2D(&td, nullptr, &f.tex))) return false;
    ComPtr<ID3D11Device5> d5;
    if (FAILED(dev->QueryInterface(__uuidof(ID3D11Device5), (void**)d5.GetAddressOf())) || FAILED(ctx->QueryInterface(__uuidof(ID3D11DeviceContext4), (void**)foamCtx.ReleaseAndGetAddressOf()))
        || FAILED(d5->CreateFence(0, D3D11_FENCE_FLAG_NONE, __uuidof(ID3D11Fence), (void**)foamFence.ReleaseAndGetAddressOf()))) foamFence.Reset();
    Log("V5 ocean pass: foam read-back by %s", foamFence ? "fence" : "age (no ID3D11Fence)");
    return true;
}
static void foamTileCopy(ID3D11Texture2D* tile) {
    for (FoamTile& f : foamTiles) if (!f.pending) {
        ctx->CopySubresourceRegion(f.tex.Get(), 0, 0, 0, 0, tile, 0, nullptr); f.pending = true; f.order = ++foamOrder; f.frame = g_frame;
        if (foamFence && FAILED(foamCtx->Signal(foamFence.Get(), f.order))) foamFence.Reset();
        return; }
    foamSkips++;
}
static bool foamTileRead(std::vector<uint16_t>& px, bool wait) {   // the oldest finished copy as 64 x 64 half4; false = none is finished
    FoamTile* o = nullptr; for (FoamTile& f : foamTiles) if (f.pending && (!o || f.order < o->order)) o = &f;
    if (!o) return false;
    const bool done = foamFence ? foamFence->GetCompletedValue() >= o->order : g_frame - o->frame >= 16;
    if (!done && !wait) return false;
    D3D11_MAPPED_SUBRESOURCE ms; const HRESULT hr = ctx->Map(o->tex.Get(), 0, D3D11_MAP_READ, wait ? 0 : D3D11_MAP_FLAG_DO_NOT_WAIT, &ms);
    if (hr == DXGI_ERROR_WAS_STILL_DRAWING) return false;
    o->pending = false; if (FAILED(hr)) return false;
    px.resize(64 * 64 * 4); for (int y = 0; y < 64; y++) memcpy(&px[y * 256], (const uint8_t*)ms.pData + y * ms.RowPitch, 512);
    ctx->Unmap(o->tex.Get(), 0); foamReads++; return true;
}
static float autoBias = -1.f, autoScale = 2.f, jP[5] = {}, covSeed = -1.f, foamFrac = 0.f;   // jP = J at 0.1 / 1 / 5 / 50 / 99 %
// The state of the sea (24.12; owner: white patches on calm water): the target above is the cover of a storm. The threshold loop alone reached it on ANY
// sea, a calm one too, by calling ever flatter water "breaking". seaFold = how far the steepest 1 % of the wave tile is folded (1 - J at 1 %; slow mean):
// 0.30 the calm training ground, 0.38 a breeze (PW02), 0.65 a storm (IJN23); the cover grows with its power 3.4, as whitecaps do with the wind
// (Monahan & O'Muircheartaigh 1980, wind ~ steepness). Judge: tools/visuals/sea_judge.py (foam cover against this line of the log).
static float seaFold = -1.f;
static float foamOfSea(float cov, float fold) { return cov * std::clamp(powf(std::max(fold, 0.f) / 0.65f, 3.4f), 0.005f, 1.f); }
static float h2f(uint16_t h) { uint32_t s = (h & 0x8000u) << 16, e = (h >> 10) & 31, m = h & 1023, b;
    if (e == 0) { if (!m) b = s; else { float f = m / 16777216.f; return s ? -f : f; } } else if (e == 31) b = s | 0x7F800000u | (m << 13);
    else b = s | ((e + 112) << 23) | (m << 13); float f; memcpy(&f, &b, 4); return f; }
static void autoFoam(float cov) {
    if (!foamTilesReady()) { WARN_ONCE("v5stage", "V5 ocean pass: staging texture failed: fixed foam bias"); return; }
    const bool copyNow = csRuns % 30 == 1;
    static std::vector<uint16_t> px;
    if (foamTileRead(px, syncReadback)) {
        std::vector<float> j; j.reserve(4096); int nf = 0;
        for (int y = 0; y < 64; y++) { const uint16_t* r = &px[y * 256];
            for (int x = 0; x < 64; x++) { const float v = h2f(r[x * 4 + 2]); j.push_back(v == v ? v : 1.f); nf += h2f(r[x * 4 + 3]) > 0.25f; } }
        foamFrac = nf / 4096.f;
        std::sort(j.begin(), j.end());
        auto q = [&](float f) { return j[std::clamp((int)(f * 4095.f + 0.5f), 0, 4095)]; };
        jP[0] = q(0.001f); jP[1] = q(0.01f); jP[2] = q(0.05f); jP[3] = q(0.5f); jP[4] = q(0.99f);
        if (jP[4] - jP[0] < 0.01f) {   // flat tile (no spectrum yet, e.g. native64 before its real one): nothing to calibrate on;
            autoN = 0; covSeed = -1.f; seaFold = -1.f;    // a threshold taken here sits at J = 1 and floods the first real waves with foam (10/12)
            if (copyNow) foamTileCopy(surf[cur].Get());
            return;
        }
        const float fold = std::clamp(1.f - jP[1], 0.f, 1.5f); seaFold = seaFold < 0.f ? fold : seaFold + (fold - seaFold) * 0.25f;
        cov = foamOfSea(cov, seaFold);
        if (covSeed < 0.f) covSeed = cov * 0.3f;
        else covSeed = std::clamp(covSeed * std::clamp(sqrtf(cov / std::max(foamFrac, cov * 0.1f)), 0.5f, 2.f), std::min(0.00025f, cov), cov);
        const float b = q(covSeed), lo = q(covSeed * 0.1f), sc = 1.f / std::max(b - lo, 0.03f);
        const float old = autoBias;
        if (!autoN) { autoBias = b; autoScale = sc; } else { autoBias += (b - autoBias) * 0.5f; autoScale += (sc - autoScale) * 0.5f; }
        if (autoN++ < 4 || autoN % 8 == 0 || fabsf(old - autoBias) > 0.02f)   // every 8th: the steady state shows in the log too
            Log("V5 ocean pass: wave tile J p0.1 %.3f p1 %.3f p5 %.3f p50 %.3f p99 %.3f, foam %.2f%% of tile (target %.2f%%, sea fold %.2f) -> seeds %.2f%%, bias %.3f scale %.2f",
                jP[0], jP[1], jP[2], jP[3], jP[4], foamFrac * 100.f, cov * 100.f, seaFold, covSeed * 100.f, autoBias, autoScale);
    }
    if (copyNow) foamTileCopy(surf[cur].Get());
}
// trace state (tools/render_replay): the ocean's own time, the automatic foam threshold and the slope / J / foam tiles (foam decays from frame to frame)
static std::vector<uint8_t> statePending;
static void stateSave(std::vector<uint8_t>& out) {
    out.clear(); if (!ready) return;
    StateOut o; o.put(simTime); o.put(autoBias); o.put(autoScale); o.put(covSeed); o.put(foamFrac); o.put(autoN); o.put(csRuns); o.put(cur);
    for (int i = 0; i < 2; i++) { std::vector<uint8_t> t; if (!hostTexRead(surf[i].Get(), 0, t)) t.clear(); o.bytes(t); }
    out = std::move(o.b);
}
static void stateApply() {
    if (statePending.empty() || !ready) return;
    StateIn in{statePending.data(), statePending.size()};
    simTime = in.get<float>(); autoBias = in.get<float>(); autoScale = in.get<float>(); covSeed = in.get<float>(); foamFrac = in.get<float>(); autoN = in.get<uint32_t>(); csRuns = in.get<uint32_t>(); cur = in.get<int>();
    int tex = 0; for (int i = 0; i < 2 && in.ok; i++) { size_t n = 0; const uint8_t* t = in.bytes(n); if (in.ok && n && hostTexWrite(surf[i].Get(), 0, t, n)) { ctx->GenerateMips(surfSrv[i].Get()); tex++; } }
    Log("V5 ocean pass: state of the trace restored (%s): time %.1f s, foam bias %.3f scale %.2f (%u calibrations), %d tiles", in.ok ? "ok" : "SHORT", simTime, autoBias, autoScale, autoN, tex);
    statePending.clear();
}
static void stateLoad(const uint8_t* p, size_t n) { statePending.assign(p, p + n); stateApply(); }
static bool init() {
    if (ready || failed) return ready;
    failed = true;
    if (FAILED(dev->CreateComputeShader(g_csSurfaceV5, sizeof g_csSurfaceV5, nullptr, &cs))) { Log("V5 ocean pass: CreateComputeShader failed"); return false; }
    D3D11_BUFFER_DESC bd{sizeof(Cb), D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0};
    if (FAILED(dev->CreateBuffer(&bd, nullptr, &cb))) return false;
    bd.ByteWidth = 32; if (FAILED(dev->CreateBuffer(&bd, nullptr, &csCb))) return false;
    D3D11_SAMPLER_DESC sd{D3D11_FILTER_MIN_MAG_MIP_LINEAR, D3D11_TEXTURE_ADDRESS_WRAP, D3D11_TEXTURE_ADDRESS_WRAP, D3D11_TEXTURE_ADDRESS_WRAP, 0, 1, D3D11_COMPARISON_NEVER, {0, 0, 0, 0}, 0, D3D11_FLOAT32_MAX};
    if (FAILED(dev->CreateSamplerState(&sd, &smp))) return false;
    for (int i = 0; i < 2; i++) {
        D3D11_TEXTURE2D_DESC td{64, 64, 7, 1, DXGI_FORMAT_R16G16B16A16_FLOAT, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_RENDER_TARGET, 0, D3D11_RESOURCE_MISC_GENERATE_MIPS};
        if (FAILED(dev->CreateTexture2D(&td, nullptr, &surf[i])) || FAILED(dev->CreateShaderResourceView(surf[i].Get(), nullptr, &surfSrv[i]))) return false;
        D3D11_UNORDERED_ACCESS_VIEW_DESC ud{}; ud.Format = td.Format; ud.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2D; ud.Texture2D.MipSlice = 0;
        if (FAILED(dev->CreateUnorderedAccessView(surf[i].Get(), &ud, &surfUav[i]))) return false;
        const float z[4] = {0, 0, 1, 0}; ctx->ClearUnorderedAccessViewFloat(surfUav[i].Get(), z);
    }
    failed = false; ready = true;
    Log("V5 ocean pass: ready (CS %zu bytes, PS %zu bytes)", sizeof g_csSurfaceV5, sizeof g_psOceanV5);
    latOk = latticeInit();
    {   // lookrender 23/12: the blobs of ocean_v5_look (Off = the stock ones)
        const int lk = g_v.oceanV5Look; const sealook::Blob &lb = sealook::ps(sealook::kBase, lk), &lw = sealook::ps(sealook::kWake, lk), &ln = sealook::ps(sealook::kNoAT, lk);
        oceanPsCheck(lb.p, lb.n, true, "PS_OceanV5");   // oceanopt: the discard variants only report (they stay the fallback)
        oceanPsCheck(lw.p, lw.n, true, "PS_OceanV5 wake");
        if (!oceanPsCheck(ln.p, ln.n, false, "PS_OceanV5 no-discard") || FAILED(dev->CreatePixelShader(ln.p, ln.n, nullptr, &psNoAT))) psNoAT.Reset();
        if (lk) Log("V5 ocean pass: ocean_v5_look %s (PS %zu / wake %zu / no-discard %zu bytes)", sealook::name(lk), lb.n, lw.n, ln.n);
    }
    stateApply();
    return true;
}
// oceanheightmapgen draw: HeightMap (s0) = the 64x64 tile, VS c81.x = cLayerScale (tile period, m), PS c77 = cWaveScale
static unsigned g_v5Draws = 0;   // ocean-64 10/12: V5 ocean draws with PS_OceanV5 (BSPCHECK at exit)
static void onHeightGen() {
    if (VSC[81][0] != tileL || memcmp(waveScale, PSC[77], 12)) {   // (the game swaps two tiles every frame: log scale changes only)
        Res* r = res(TEX[0]);
        // the two tiles have different scales, so this is every frame in play (97 % of all lines until 25.12): the first time, then at most once in 600 frames
        static uint32_t said = 0, changes = 0; ++changes;
        if (!said || g_frame - said >= 600) { said = std::max(1u, (uint32_t)g_frame); Log("V5 ocean pass: wave tile %s, cLayerScale %g (VS c81 %g %g %g %g), cEyePos c82 %g %g %g, cWaveScale %g %g %g %g, change %u",
            texDesc(TEX[0]).c_str(), VSC[81][0], VSC[81][0], VSC[81][1], VSC[81][2], VSC[81][3], VSC[82][0], VSC[82][1], VSC[82][2], PSC[77][0], PSC[77][1], PSC[77][2], PSC[77][3], changes); }
        if (r && (r->w != 64 || r->h != 64)) WARN_ONCE("v5tile", "V5 ocean pass: wave tile is %ux%u, not 64x64: foam off", r->w, r->h);
    }
    tileId = TEX[0]; tileL = VSC[81][0]; memcpy(waveScale, PSC[77], 12);
}
static void beforeDraw() {
    if (!init()) return;
    ++g_v5Draws;
    const SeaPreset* R = seaCurrent();   // J3: the scene's preset (ocean_v5_region=1), else none
    const Preset& P = kPreset[(R ? R->base : g_v.oceanV5Preset) - 1];
    Res* t = tileId ? res(tileId) : nullptr;
    const bool tileOk = t && t->srv && t->w == 64 && t->h == 64 && tileL > 0.f;
    if (!tileOk) noTile++;
    float dt = PSC[34][0];   // cElapsedTime = seconds since the previous frame (log 09/12: 0.0167..0.0173)
    if (!(dt >= 0.f && dt < 0.5f)) dt = 0.f;
    if (tileOk && lastCsFrame != g_frame) {   // once per frame: slope / J / foam of the tile (+ foam decay from the previous one)
        GpuSection gpuSim(PG_OCEAN_SIM);   // gpuprof: the CS + mips go to ocean_sim, not to the sea draw that asked for them
        lastCsFrame = g_frame; simTime += dt;
        const float cov = g_v.oceanV5FoamCov >= 0 ? g_v.oceanV5FoamCov / 1000.f : P.foamCov;
        const bool useAuto = g_v.oceanV5Foam < 0 && cov > 0.f && autoN > 0;   // autoN, not autoBias >= 0: the J threshold is negative on a folding sea
        const float bias = g_v.oceanV5Foam >= 0 ? g_v.oceanV5Foam / 100.f : (cov <= 0.f ? -1.f : (useAuto ? autoBias : P.csBias));
        const float c[8] = {waveScale[0], waveScale[1], waveScale[2], tileL, dt, bias, useAuto ? autoScale : P.csScale, P.csDecay};
        D3D11_MAPPED_SUBRESOURCE ms; if (SUCCEEDED(ctx->Map(csCb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) { memcpy(ms.pData, c, sizeof c); ctx->Unmap(csCb.Get(), 0); }
        ID3D11ShaderResourceView* nul[2] = {};
        ctx->PSSetShaderResources(12, 2, nul); g_b.srv[12] = g_b.srv[13] = nullptr;
        ID3D11ShaderResourceView* in[2] = {t->srv.Get(), surfSrv[cur].Get()};
        ctx->CSSetShader(cs.Get(), nullptr, 0); ctx->CSSetConstantBuffers(0, 1, csCb.GetAddressOf());
        ctx->CSSetShaderResources(0, 2, in); ctx->CSSetUnorderedAccessViews(0, 1, surfUav[cur ^ 1].GetAddressOf(), nullptr);
        ctx->Dispatch(8, 8, 1);
        ID3D11UnorderedAccessView* nu = nullptr; ctx->CSSetUnorderedAccessViews(0, 1, &nu, nullptr); ctx->CSSetShaderResources(0, 2, nul); ctx->CSSetShader(nullptr, nullptr, 0);
        ctx->GenerateMips(surfSrv[cur ^ 1].Get());
        cur ^= 1; csRuns++;
        if (g_v.oceanV5Foam < 0 && (g_v.oceanV5FoamCov >= 0 ? g_v.oceanV5FoamCov / 1000.f : P.foamCov) > 0.f)
            autoFoam(g_v.oceanV5FoamCov >= 0 ? g_v.oceanV5FoamCov / 1000.f : P.foamCov);
    }
    Cb c{};
    memcpy(c.scatter, P.scatter, 16); memcpy(c.sss, P.sss, 16); memcpy(c.absorb, P.absorb, 16); memcpy(c.rough, P.rough, 16);
    if (R) { memcpy(c.scatter, R->scatter, 12); memcpy(c.sss, R->sss, 12); memcpy(c.absorb, R->absorb, 12); }   // J3: the scene's colours over the base preset
    if (g_v.oceanV5Shore) {   // J3: shallow tint + shore foam (PS: v5ShoreA.w = 0 -> off); without a scene preset the tropical colours of the old V5_SHORE
        static const SeaPreset kOld = [] { SeaPreset p; const float n[3] = {0.10f, 0.55f, 0.50f}, d[3] = {0.04f, 0.28f, 0.40f}; memcpy(p.nearC, n, 12); memcpy(p.deepC, d, 12); p.shallowMax = 0.6f; p.shoreFoam = 0.8f; return p; }();
        const SeaPreset& S = R ? *R : kOld;
        memcpy(c.shoreA, S.nearC, 12); c.shoreA[3] = S.shallowMax; memcpy(c.shoreB, S.deepC, 12); c.shoreB[3] = S.shoreFoam;
    }
    c.foam[0] = P.foam[0]; c.foam[1] = P.foam[1]; c.foam[2] = P.foam[2]; c.foam[3] = tileOk ? 1.f : 0.f;
    c.tile[0] = tileL; c.tile[1] = tileL > 0.f ? 1.f / tileL : 0.f; c.tile[2] = P.skyGain; c.tile[3] = (waveScale[1] < 0.f ? -1.f : 1.f) / 0.46f;
    {   // sun: cDirLightWorldSpaceDir c52 = direction TO the sun (building0F3: Phong with reflect(-c52, N)), cDirLightDiffuseColor c44;
        // the last values the game set (the ocean PS does not use them; the passes before it set c52/c44 for the world)
        float L[3] = {PSC[52][0], PSC[52][1], PSC[52][2]}; const float n = sqrtf(L[0] * L[0] + L[1] * L[1] + L[2] * L[2]);
        if (n > 1e-4f) { c.sun[0] = L[0] / n; c.sun[1] = L[1] / n; c.sun[2] = L[2] / n; } else { c.sun[0] = 0.f; c.sun[1] = 0.5f; c.sun[2] = 0.866f; }
        c.sun[3] = P.sunSpec * g_v.oceanV5Sun / 100.f; memcpy(c.sunCol, PSC[44], 12); c.sunCol[3] = P.sunMax;
        c.cloud[0] = sky::sunSeen();   // no disc behind thick cloud: no glitter (v5Cloud.x) and no glare; light cloud weakens both alike
        if (g_v.postSun) {
            sunpost::fade = 0;
            if (n > 1e-4f) sunpost::capture(oceanViewProj(), c.sun, c.sunCol, c.sun[3]);
            sunpost::fade *= c.cloud[0];
        }
    }
    memcpy(c.haze, P.haze, 16); c.haze[0] = g_v.oceanV5Haze ? 1.f : 0.f;
    c.mix[0] = g_v.oceanV5Mix / 100.f; c.mix[1] = simTime; c.mix[2] = (float)g_v.oceanV5Dbg; c.mix[3] = g_v.oceanV5Macro / 100.f;
    c.foam2[0] = g_v.oceanV5Foam2 ? 1.f : 0.f; c.foam2[1] = 0.45f; c.foam2[2] = 1.5f; c.foam2[3] = 0.7f;   // on, uv warp (tiles), edge softness, inner texture
    c.ext[0] = g_v.oceanV5SunVis ? 1.f : 0.f; c.ext[1] = P.specRough; c.ext[2] = 0.4f; c.ext[3] = 170.f;   // sunvis, sun roughness floor, cube lod x roughness, foam mid-scale (m)
    D3D11_MAPPED_SUBRESOURCE ms; if (SUCCEEDED(ctx->Map(cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) { memcpy(ms.pData, &c, sizeof c); ctx->Unmap(cb.Get(), 0); }
    ctx->PSSetConstantBuffers(2, 1, cb.GetAddressOf());
    ID3D11ShaderResourceView* srv[2] = {tileOk ? t->srv.Get() : nullptr, surfSrv[cur].Get()};
    ctx->PSSetShaderResources(12, 2, srv); g_b.srv[12] = srv[0]; g_b.srv[13] = srv[1];
    ctx->PSSetSamplers(12, 1, smp.GetAddressOf()); g_b.smp[12] = smp.Get();
    g_texDirty = true;   // the next draw rebinds the game's t12/t13/s12 if it uses them
    { ID3D11ShaderResourceView* l = latOk ? latSrv.Get() : nullptr; ctx->PSSetShaderResources(11, 1, &l); g_b.srv[11] = l; if (!l && latUnbound++ == 0) Log("BSPCHECK ocean_hash FAIL: sea draw without the hash lattice (noise reads 0)"); }
    g_v5NoAT = alphaTestPassesOne(); if (g_v5NoAT) ++g_v5NoATDraws;
    rainfx::beforeOcean(simTime);   // V4: b5 = rain rings / rain sea / flash, or unbound (dry and dark)
    const bool wakePs = wakeh::beforeOcean(PSC[6], oceanViewProj());   // ship wake S1: other PS + b3, only with ocean_v5_wake=1 and ships (else nothing)
    islandh::noteOcean(PSC[6], oceanViewProj());   // island life: the birds are drawn right after this sea draw (afterDraw)
    if (!wakePs && g_v5NoAT && psNoAT) { ctx->PSSetShader(psNoAT.Get(), nullptr, 0); g_b.ps = psNoAT.Get(); }   // oceanopt: early Z (the next draw binds its own PS again)
    if (draws++ < 2) Log("V5 ocean pass: draw %u frame %u: sun dir %.3f %.3f %.3f col %.3f %.3f %.3f | C6 eye %.1f %.1f %.1f, C28 %g, C34 %g %g, C74 %.3f %.3f %.3f, C87 %.3f %.3f %.3f, C89 %g %g %g, C90 %g %g %g %g, C91 %g %g %g %g, tile %s",
        draws, g_frame, c.sun[0], c.sun[1], c.sun[2], c.sunCol[0], c.sunCol[1], c.sunCol[2], PSC[6][0], PSC[6][1], PSC[6][2], PSC[28][0], PSC[34][0], PSC[34][1],
        PSC[74][0], PSC[74][1], PSC[74][2], PSC[87][0], PSC[87][1], PSC[87][2], PSC[89][0], PSC[89][1], PSC[89][2], PSC[90][0], PSC[90][1], PSC[90][2], PSC[90][3],
        PSC[91][0], PSC[91][1], PSC[91][2], PSC[91][3], tileOk ? "ok" : "missing (no foam / SSS height)");
}
static void summary() {
    if (g_v.oceanV5Region) Log("sea: %u scenes, %u not in sea_presets.tsv (default row), last preset %s, shore %s", g_seaScenes, g_seaUnknown, seaCurrent() ? seaCurrent()->name.c_str() : "none", g_v.oceanV5Shore ? "on" : "off");
    if (g_v.oceanV5) Log("V5 ocean pass: %u draws without the alpha-test discard (early Z; PS %s), hash lattice %s, %u draws without it", g_v5NoATDraws, psNoAT ? "ok" : "not built: discard kept", latOk ? "ok" : "FAILED", latUnbound);
    if (g_v.oceanV5) Log("V5 ocean pass: %u ocean draws, CS %u runs, %u draws without the wave tile, foam bias %s %.3f scale %.2f (%u readbacks; J p1 %.3f p50 %.3f)",
    draws, csRuns, noTile, autoN ? "auto" : "preset", autoBias, autoScale, autoN, jP[1], jP[3]);
    if (g_v.oceanV5 && autoN) Log("V5 ocean pass: foam %.1f%% of the wave tile at the last readback (seeds %.2f%%)", foamFrac * 100.f, covSeed * 100.f); }
}   // namespace v5

// profile of prepareDraw sections (QPC ticks), logged with the 10 s statistics
static long long g_seg[6]; static uint32_t g_segN;
static inline long long qpc() { LARGE_INTEGER q; QueryPerformanceCounter(&q); return q.QuadPart; }
// common part of every draw: shaders, layout, states, constants, textures. upStride != 0: stream 0 = UP data.
// [v] nan_watch=N (DX11 12/12, diagnosis, default 0 = off): ALL-ON USN21 has no 3D world and NaN matrices on the compass. Which draw
// and frame gets the first NaN, and is the view itself NaN? At most N lines, see nanWatchDraw. Read-only.
static void nanWatchDraw(const Shader& vs, const Shader& ps);
static bool screenPass;
static ID3D11ShaderResourceView* screenColour();
namespace tmp { extern bool g_mainDraw; void beforeDrawIdx(); void beforeDepthClear(); void beforeUpload(const Res* r); void onDraw(const Shader& vs, const Shader& ps, D3D11_VIEWPORT& v); void afterDrawIdx(const DrawIdxRec& d, uint32_t inst); ID3D11ShaderResourceView* resolve(Res* scene); void screenMiss(Res* scene); void noteFinal(); bool screenByShape(); void screenNote(); void endFrame(); void summary(); }   // taa 22/12
#include "thin_aa.inl"   // thinaa 22/12: wires / railings / antennas at distance (namespace thin)
#include "bsp_r4host_look_smoke.inl"   // look_smoke: cbuffer b6 (sun direction) for the patched smoke PS (namespace looksmoke)
static float lookHazeM() {   // look_terrain: the V5 sea's horizon haze distance (m), 0 = the sea draws none
    if (!g_v.oceanV5 || !g_v.oceanV5Haze) return 0.f;
    const v5::SeaPreset* R = v5::seaCurrent(); return v5::kPreset[(R ? R->base : g_v.oceanV5Preset) - 1].haze[1];
}
static bool prepareDraw(uint32_t primType, uint32_t upStride, uint32_t upOffset, uint32_t& instances) {
    instances = 1;
    const bool clock = !g_lean; const long long q0 = clock ? qpc() : 0;
    const D3D11_PRIMITIVE_TOPOLOGY tp = topo(primType);
    if (tp == D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED) { skip("triangle fan"); return false; }
    static uint32_t mVS = ~0u, mPS = ~0u; static Shader *pVS, *pPS;           // shader lookups (memo reset by g_shaderGen)
    static uint32_t mGen = ~0u;
    if (mGen != g_shaderGen) { mGen = g_shaderGen; mVS = mPS = ~0u; }
    if (curVS != mVS) { auto it = g_shaders.find(curVS); pVS = it == g_shaders.end() ? nullptr : &it->second; mVS = curVS; }
    if (curPS != mPS) { auto it = g_shaders.find(curPS); pPS = it == g_shaders.end() ? nullptr : &it->second; mPS = curPS; }
    if (g_rtProbe && g_frame == (uint32_t)g_rtProbe) rtgProbeDraw(pVS, pPS, primType);
    if (!pVS || !pPS) { skip(curVS && curPS ? "shader not created" : "fixed function (no shader)"); return false; }
    Shader& vs = *pVS; Shader& ps = *pPS;
    if (!prepareShader(vs)) { skip("vs " + (vs.name.empty() ? std::string("not in shaders.bin") : vs.name)); return false; }
    if (!prepareShader(ps)) { skip("ps " + (ps.name.empty() ? std::string("not in shaders.bin") : ps.name)); return false; }
    auto* colour = screenPass || (nativeScreen() && tmp::screenByShape()) ? screenColour() : nullptr;   // taa 22/12: no program sends "screen begin" (render_scene=0): by shape, FSR1 and temporal
    uint32_t instMask = 0;
    if (!upStride && (FREQ[0] & D3DSTREAMSOURCE_INDEXEDDATA)) {
        instances = std::max(1u, FREQ[0] & 0x3FFFFFFF);
        for (int s = 1; s < 16; s++) if (FREQ[s] & D3DSTREAMSOURCE_INSTANCEDATA) instMask |= 1u << s;
    }
    static uint32_t lk[5] = {~0u}; static Layout* lL;                          // layout memo
    const uint32_t lkey[5] = {curVS, curDecl, curFVF, instMask, mGen};
    Layout* L;
    if (!memcmp(lk, lkey, sizeof lk)) L = lL;
    else {
        std::vector<D3DVERTEXELEMENT9> fv; const std::vector<D3DVERTEXELEMENT9>* decl;
        if (curDecl) { auto d = g_decls.find(curDecl); if (d == g_decls.end()) { skip("unknown declaration"); return false; } decl = &d->second; }
        else if (curFVF) { fv = fvfDecl(curFVF); decl = &fv; }
        else { skip("no vertex declaration"); return false; }
        L = layoutFor(vs, *decl, curDecl ? curDecl : curFVF, !curDecl, instMask);
        memcpy(lk, lkey, sizeof lk); lL = L;
    }
    if (!L) { skip("input layout"); return false; }
    const long long q1 = clock ? qpc() : 0;
    uint32_t W, Hh, depthBits;
    {
        const uint32_t srgb = RS[D3DRS_SRGBWRITEENABLE] != 0, zen = RS[D3DRS_ZENABLE] != 0, sen = RS[D3DRS_STENCILENABLE] != 0;
        if (g_tm.valid && g_b.valid && !memcmp(g_tm.rt, RT, sizeof RT) && g_tm.ds == DS && g_tm.srgb == srgb && g_tm.zen == zen && g_tm.sen == sen) {
            W = g_tm.w; Hh = g_tm.h; depthBits = g_tm.bits;
            if (!g_tm.ok) { skip("no render target"); return false; }
        } else {
            const bool ok = bindTargets(W, Hh, depthBits);
            memcpy(g_tm.rt, RT, sizeof RT); g_tm.ds = DS; g_tm.srgb = srgb; g_tm.zen = zen; g_tm.sen = sen;
            g_tm.w = W; g_tm.h = Hh; g_tm.bits = depthBits; g_tm.ok = ok; g_tm.valid = true;
            g_b.srvValid = false;                                              // D3D11 unbinds SRVs that became outputs
            if (!ok) { skip("no render target"); return false; }
        }
    }
    markTargetsWritten();
    const long long q2 = clock ? qpc() : 0;
    const bool all = !g_b.valid;
    {   // V7: viewport / scissor in the target's D3D11 pixels (identical to VP / SCISSOR without render scale); memo on the scaled values
        D3D11_VIEWPORT v = (g_vsx == 1.f && g_vsy == 1.f) ? VP : scaledVP(VP);
        if (tmpOn()) tmp::onDraw(vs, ps, v);   // taa 22/12: sub-pixel jitter of scene draws, camera, depth, opaque copy
        const D3D11_RECT s = (g_vsx == 1.f && g_vsy == 1.f) ? SCISSOR : scaledRect(SCISSOR, g_vsx, g_vsy);
        if (all || memcmp(&g_b.vp, &v, sizeof v)) { ctx->RSSetViewports(1, &v); g_b.vp = v; }
        if (all || memcmp(&g_b.sc, &s, sizeof s)) { ctx->RSSetScissorRects(1, &s); g_b.sc = s; }
    }
    if (all || g_b.il != L->il.Get()) { ctx->IASetInputLayout(L->il.Get()); g_b.il = L->il.Get(); }
    if (all || g_b.topo != tp) { ctx->IASetPrimitiveTopology(tp); g_b.topo = tp; }
    for (uint32_t mask = L->streamMask & 0xffffu; mask; mask &= mask - 1) {
        const uint32_t s = _tzcnt_u32(mask);
        ID3D11Buffer* b; UINT st, of;
        if (upStride && s == 0) { b = upVB.Get(); st = upStride; of = upOffset; }
        else {
            static ResSlot kept[16]; Res* r = resC(STREAM[s].id, kept[s]);
            b = r ? r->buf.Get() : nullptr; st = STREAM[s].stride; of = STREAM[s].off;
            if (!b) { skip("vertex buffer missing"); return false; }
            // diagnostic (DX11 12/12, USN21 white box), same idea as the texture one below: drawn before any upload reached the host
            if (!r->uploads && !r->warnedNoUp) {
                r->warnedNoUp = true; static uint32_t shown;
                if (++shown <= 100) Log("UNWRITTEN VB %u (%u bytes, usage %X) drawn, frame %u, stream %d stride %u off %u, vs %s ps %s%s", STREAM[s].id, r->bytes, r->usage,
                                        g_frame, s, st, of, vs.name.c_str(), ps.name.c_str(), shown == 100 ? " (last line shown)" : "");
            }
        }
        if (all || g_b.vb[s] != b || g_b.vst[s] != st || g_b.vof[s] != of) { ctx->IASetVertexBuffers(s, 1, &b, &st, &of); g_b.vb[s] = b; g_b.vst[s] = st; g_b.vof[s] = of; }
    }
    if (L->zero && (all || g_b.vb[16] != zeroVB.Get())) { UINT st = 0, of = 0; ctx->IASetVertexBuffers(16, 1, zeroVB.GetAddressOf(), &st, &of); g_b.vb[16] = zeroVB.Get(); }
    ID3D11VertexShader* vsBind = g_v.thin ? thin::onDraw(vs, ps, *L, g_b.vp, all) : L->vs;   // thinaa: the wire GS + its VS variant on scene draws of ships / guns / planes / ropes
    if (g_v.hullDecals && vsBind == L->vs) if (ID3D11VertexShader* t = thin::vsFor(vs, *L)) vsBind = t;   // every ship colour draw hands the hull marks their place (t8), hit or not: no compile at the first hit
    if (all || g_b.vs != vsBind) { ctx->VSSetShader(vsBind, nullptr, 0); g_b.vs = vsBind; }
    if (all || g_b.ps != ps.ps.Get()) { ctx->PSSetShader(ps.ps.Get(), nullptr, 0); g_b.ps = ps.ps.Get(); }
    auto cbWrite = [](ID3D11Buffer* b, const void* p, size_t n) {   // dynamic constant buffer: rename, never stall
        D3D11_MAPPED_SUBRESOURCE ms; if (SUCCEEDED(ctx->Map(b, 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) { memcpy(ms.pData, p, n); ctx->Unmap(b, 0); }
    };
    float dofSave[2]; const bool dofOff = !g_v.dof && ps.name.rfind("hdrfinalpass_dof", 0) == 0;   // [v] dof=0: sharp final pass
    if (dofOff) { dofSave[0] = PSC[81][2]; dofSave[1] = PSC[82][0]; PSC[81][2] = PSC[82][0] = 0.f; pscDirty = true; g_pscTop = std::max(g_pscTop, 96u); }
    const int rfKick = rainfx::kickBefore(vs.name, ps.name);   // V4 lightning: exposure / sky / cloud lift of this draw during a flash (0 = none)
    if (g_cbOffsets) {
        // registers the game never set read as 0 beyond the bound range (D3D11.1 rule), which is their value anyway
        if (g_lean) {                                                          // only what the two shaders read; a change above that stays noted for a later shader
            writeConstants(std::min(g_vscTop, vs.top), std::min(g_pscTop, ps.top));
        } else if (vscDirty || pscDirty) {   // one map for both files, only the used registers; offsets in 16-constant units
            const uint32_t vb = g_vscTop * 16, pb = g_pscTop * 16;
            D3D11_MAP m = D3D11_MAP_WRITE_NO_OVERWRITE;
            // wrap: DISCARD drops the whole ring, so BOTH files must be written again (07/12: only the dirty one was ->
            // the other stage read discarded memory after every wrap: smeared geometry / colour streaks in battles)
            if (cbRingPos + vb + pb > kCbRing) { cbRingPos = 0; m = D3D11_MAP_WRITE_DISCARD; vscDirty = pscDirty = true; }
            D3D11_MAPPED_SUBRESOURCE ms;
            if (SUCCEEDED(ctx->Map(cbRing.Get(), 0, m, 0, &ms))) {
                if (vscDirty) { memcpy((uint8_t*)ms.pData + cbRingPos, VSC, vb); g_vsFirst = cbRingPos / 16; g_vsNum = g_vscTop; cbRingPos += vb; }
                if (pscDirty) { memcpy((uint8_t*)ms.pData + cbRingPos, PSC, pb); g_psFirst = cbRingPos / 16; g_psNum = g_pscTop; cbRingPos += pb; }
                ctx->Unmap(cbRing.Get(), 0);
                vscDirty = pscDirty = false;
            }
        }
        bindConstants(all);
    } else {
        if (vscDirty) { cbWrite(cbVS.Get(), VSC, sizeof VSC); vscDirty = false; }
        if (pscDirty) { cbWrite(cbPS.Get(), PSC, sizeof PSC); pscDirty = false; }
        if (all || g_b.vcb[0] != cbVS.Get()) { ctx->VSSetConstantBuffers(0, 1, cbVS.GetAddressOf()); g_b.vcb[0] = cbVS.Get(); }
        if (all || g_b.pcb[0] != cbPS.Get()) { ctx->PSSetConstantBuffers(0, 1, cbPS.GetAddressOf()); g_b.pcb[0] = cbPS.Get(); }
    }
    if (dofOff) { PSC[81][2] = dofSave[0]; PSC[82][0] = dofSave[1]; pscDirty = true; WARN_ONCE("dofoff", "V: hdrfinalpass_dof drawn sharp (dof=0)"); }   // uploaded already: the next draw gets the game's values back
    if (rfKick) rainfx::kickAfter();
    // D3D9 samples pixel centres at integer viewport coordinates, D3D11 at +0.5: move geometry half a pixel right/down
    float fixVS[32] = {VP.Width > 0 ? 1.f / (VP.Width * g_vsx) : 0.f, VP.Height > 0 ? -1.f / (VP.Height * g_vsy) : 0.f, 0, 0};   // in D3D11 pixels (V7)
    for (int i = 0; i < 6; i++) if (RS[D3DRS_CLIPPLANEENABLE] & (1u << i)) memcpy(&fixVS[4 + 4 * i], CLIPPLANE[i], 16);   // off = 0 plane
    islandh::life(&fixVS[28]);   // island life: g_life (clock, wind, colour) for the patched foliage shaders; 0 = stock picture
    // alpha test, except when the alpha-to-coverage driver hack replaces it (as DXVK and the D3D9 drivers do)
    const bool sharpA2C = !atocActive() && vA2C();   // V4: shader writes alpha = coverage around ref instead of discarding
    if (lookt::g_level) fixVS[2] = lookt::hazeOf(lookHazeM());   // look_terrain: g_fix.z of the patched VS (trees, houses)
    if (lookt::g_level && lookt::isTarget(ps.name)) {   // look_terrain: g_look of the patched terrain PS (clock, the V5 sea's haze distance, eye x z); kept between draws
        lookt::psConst(PSC[34][0], g_frame, VSC[6], lookHazeM());
    }
    const float fixPS[8] = {RS[D3DRS_ALPHATESTENABLE] && !atocActive() ? (float)RS[D3DRS_ALPHAFUNC] : 0.f, (RS[D3DRS_ALPHAREF] & 255) / 255.f, sharpA2C ? 1.f : 0.f, 0,
                            lookt::g_look[0], lookt::g_look[1], lookt::g_look[2], lookt::g_look[3]};   // [4..7] = g_look (look_terrain; all 0 while it is off)
    {   // only when changed
        static float lastVS[32], lastPS[8]; static bool init;
        if (!init || memcmp(lastVS, fixVS, sizeof fixVS)) { cbWrite(cbFixVS.Get(), fixVS, sizeof fixVS); memcpy(lastVS, fixVS, sizeof fixVS); }
        if (!init || memcmp(lastPS, fixPS, sizeof fixPS)) { cbWrite(cbFixPS.Get(), fixPS, sizeof fixPS); memcpy(lastPS, fixPS, sizeof fixPS); }
        init = true;
    }
    if (all || g_b.vcb[1] != cbFixVS.Get()) { ctx->VSSetConstantBuffers(1, 1, cbFixVS.GetAddressOf()); g_b.vcb[1] = cbFixVS.Get(); }
    if (all || g_b.pcb[1] != cbFixPS.Get()) { ctx->PSSetConstantBuffers(1, 1, cbFixPS.GetAddressOf()); g_b.pcb[1] = cbFixPS.Get(); }
    if (g_lookSmoke) looksmoke::bindFor(ps);   // look_smoke: b6 = the sun in pixel-view axes, for the patched smoke PS only
    const long long q3 = clock ? qpc() : 0;
    if (wrg::g_recTex) wrg::noteDraw(ps.name.c_str());   // DX11 09/12: white-rect guard, GUI textures of the frame after an event
    if (wrg::g_attrOn) wrg::attrNote(ps.name.c_str());   // DX11 12/12: white-rect guard, which draw turns a SMALL block white (HUD art or not)
    if (g_nanWatch > 0) nanWatchDraw(vs, ps);
    const bool srvAll = all || !g_b.srvValid;
    static uint32_t lastPsCmp = ~0u, lastVsCmp = ~0u, lastAniso = ~0u;
    const uint32_t aniso = g_v.aniso && vAnisoPass(ps.pass) ? g_v.aniso : 0;   // V1
    const float bias = tmpOn() && tmp::g_mainDraw ? g_mipBias : 0.f; static float lastBias = 0.f;   // scene draws of a temporal frame alone (onDraw, above)
    const bool texAll = srvAll || g_texDirty || !g_lean || ps.cmpMask != lastPsCmp || vs.cmpMask != lastVsCmp || aniso != lastAniso || bias != lastBias; const uint32_t texSlots = g_texSlots;
    if (srvAll || g_texDirty || texSlots || ps.cmpMask != lastPsCmp || vs.cmpMask != lastVsCmp || aniso != lastAniso || bias != lastBias) {
    lastPsCmp = ps.cmpMask; lastVsCmp = vs.cmpMask; lastAniso = aniso; lastBias = bias; g_texDirty = false; g_texSlots = 0; static ResSlot texKept[20];
    for (int i = 0; i < 16; i++) {
        if (!texAll && !(texSlots >> i & 1)) continue;
        Res* r = TEX[i] ? resC(TEX[i], texKept[i]) : nullptr;
        ID3D11ShaderResourceView* v = !r ? nullptr : r->hdSrv ? (SS[i][D3DSAMP_SRGBTEXTURE] ? r->hdSrvSrgb.Get() : r->hdSrv.Get())
                                    : ((SS[i][D3DSAMP_SRGBTEXTURE] && r->srvSrgb) ? r->srvSrgb.Get() : r->srv.Get());
        if (!i && colour) v = colour;
        if (TEX[i] && !v && g_v.magenta) v = missingTexSrv(TEX[i], i, ps.name);   // DX11 09/12: bound by the game, nothing to sample here
        ID3D11SamplerState* sm = samplerState(i, (ps.cmpMask >> i) & 1, aniso, bias);
        if (srvAll) g_b.srv[i] = v;
        else if (g_b.srv[i] != v) { ctx->PSSetShaderResources(i, 1, &v); g_b.srv[i] = v; }
        if (all) g_b.smp[i] = sm;
        else if (g_b.smp[i] != sm) { ctx->PSSetSamplers(i, 1, &sm); g_b.smp[i] = sm; }
        // diagnostic: a texture that is not a render target, sampled while some of its levels never got data
        // (D3D11 memory of such levels is undefined -> colour noise; seen 07/12 on a cruiser's stern)
        if (r && r->tex && !r->copiesIn && !r->warnedNoUp && !(r->usage & (D3DUSAGE_RENDERTARGET | D3DUSAGE_DEPTHSTENCIL)) && r->type <= RT_VOLUME) {
            const uint32_t lv = (r->usage & D3DUSAGE_AUTOGENMIPMAP) ? 1 : std::min(r->levels, 63u);
            const uint64_t full = (1ull << lv) - 1;
            if ((r->upMask & full) != full) {
                r->warnedNoUp = true;
                Log("texture %s sampled (s%d, ps %s) with levels never uploaded: mask %llX", texDesc(TEX[i]).c_str(), i, ps.name.c_str(), (unsigned long long)r->upMask);
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        static const bool noVsTex = getenv("R4_NO_VS_TEX") != nullptr;   // debug: vertex textures off
        if (!texAll && !(texSlots >> (16 + i) & 1)) continue;
        Res* r = TEX[16 + i] && !noVsTex ? resC(TEX[16 + i], texKept[16 + i]) : nullptr; ID3D11ShaderResourceView* v = r ? r->srv.Get() : nullptr;
        ID3D11SamplerState* sm = samplerState(16 + i, (vs.cmpMask >> i) & 1);
        if (srvAll || g_b.vsrv[i] != v) { ctx->VSSetShaderResources(i, 1, &v); g_b.vsrv[i] = v; }
        if (all || g_b.vsmp[i] != sm) { ctx->VSSetSamplers(i, 1, &sm); g_b.vsmp[i] = sm; }
    }
    }
    if (srvAll) ctx->PSSetShaderResources(0, 16, g_b.srv);
    if (all) ctx->PSSetSamplers(0, 16, g_b.smp);
    if (sky::isBox(ps.name)) sky::onDraw(vs, ps);   // sky_clouds: b10 / t20 / t21 / s14 of the patched sky box PS (after the game's samplers)
    g_b.srvValid = true;
    const long long q4 = clock ? qpc() : 0;
    static uint32_t rsDone, rsDepth; if (!g_lean || all || rsDone != g_rsGen || rsDepth != depthBits) { rsDone = g_rsGen; rsDepth = depthBits;   // blend, depth and raster state follow from the render states alone
    float bf[4] = {((RS[D3DRS_BLENDFACTOR] >> 16) & 255) / 255.f, ((RS[D3DRS_BLENDFACTOR] >> 8) & 255) / 255.f, (RS[D3DRS_BLENDFACTOR] & 255) / 255.f, (RS[D3DRS_BLENDFACTOR] >> 24) / 255.f};
    ID3D11BlendState* bs = blendState(); ID3D11DepthStencilState* dss = depthState(); ID3D11RasterizerState* rst = rasterState(depthBits);
    const UINT sref = RS[D3DRS_STENCILREF] & 255;
    if (all || g_b.bs != bs || memcmp(g_b.bf, bf, sizeof bf)) { ctx->OMSetBlendState(bs, bf, 0xFFFFFFFF); g_b.bs = bs; memcpy(g_b.bf, bf, sizeof bf); }
    if (all || g_b.dss != dss || g_b.sref != sref) { ctx->OMSetDepthStencilState(dss, sref); g_b.dss = dss; g_b.sref = sref; }
    if (all || g_b.rs != rst) { ctx->RSSetState(rst); g_b.rs = rst; }
    }
    g_b.valid = true;
    g_quick = {g_stateGen, primType, L, std::min(g_vscTop, vs.top), std::min(g_pscTop, ps.top)}; g_quickVs = &vs; g_quickPs = &ps; if (upStride || instances != 1 || dofOff || rfKick || g_dump || wrg::g_recTex || wrg::g_attrOn || g_nanWatch > 0 || !g_cbOffsets || !g_lean || (g_gpuProf && !audit::frames)) g_quick.gen = 0;
    const long long q5 = clock ? qpc() : 0;
    g_seg[0] += q1 - q0; g_seg[1] += q2 - q1; g_seg[2] += q3 - q2; g_seg[3] += q4 - q3; g_seg[4] += q5 - q4; g_segN++;
    g_drawn++; g_frameDraws++;
    if (g_dump == 1) { g_dumpDirty = true; g_probePending = !g_probes.empty() || g_probeX >= 0; }
    if (g_dump) {
        std::string tx; for (int i = 0; i < 20; i++) if (TEX[i]) tx += " s" + std::to_string(i) + "=" + texDesc(TEX[i]) + (SS[i < 20 ? i : 0][D3DSAMP_SRGBTEXTURE] ? "srgb" : "");
        { float db, sb; memcpy(&db, &RS[D3DRS_DEPTHBIAS], 4); memcpy(&sb, &RS[D3DRS_SLOPESCALEDEPTHBIAS], 4);
          Log("  draw %u zfunc %u bias %g slope %g depthBits %u stencil %u (func %u ref %u mask %X wmask %X fail %u zfail %u pass %u 2side %u) clipplanes %X", g_frameDraws, RS[D3DRS_ZFUNC], db, sb, depthBits, RS[D3DRS_STENCILENABLE],
              RS[D3DRS_STENCILFUNC], RS[D3DRS_STENCILREF], RS[D3DRS_STENCILMASK], RS[D3DRS_STENCILWRITEMASK], RS[D3DRS_STENCILFAIL], RS[D3DRS_STENCILZFAIL], RS[D3DRS_STENCILPASS], RS[D3DRS_TWOSIDEDSTENCILMODE], RS[D3DRS_CLIPPLANEENABLE]); }
        Log("  draw %u prim %u vs %s ps %s rt0 %s ds %s vp %.0f,%.0f %.0fx%.0f blend %u(%u,%u) z %u/%u cull %u atest %u/%u srgbw %u cw %X%s",
            g_frameDraws, primType, vs.name.c_str(), ps.name.c_str(), texDesc(surfRes(RT[0]) ? g_surf[RT[0]].res : 0).c_str(), texDesc(surfRes(DS) ? g_surf[DS].res : 0).c_str(),
            VP.TopLeftX, VP.TopLeftY, VP.Width, VP.Height, RS[D3DRS_ALPHABLENDENABLE], RS[D3DRS_SRCBLEND], RS[D3DRS_DESTBLEND], RS[D3DRS_ZENABLE], RS[D3DRS_ZWRITEENABLE],
            RS[D3DRS_CULLMODE], RS[D3DRS_ALPHATESTENABLE], RS[D3DRS_ALPHAREF], RS[D3DRS_SRGBWRITEENABLE], RS[D3DRS_COLORWRITEENABLE], tx.c_str());
        { char b[160]; snprintf(b, sizeof b, "draw %u prim %u vs ", g_frameDraws, primType); char c[64]; snprintf(c, sizeof c, " blend %u(%u,%u) srgbw %u textures", RS[D3DRS_ALPHABLENDENABLE], RS[D3DRS_SRCBLEND], RS[D3DRS_DESTBLEND], RS[D3DRS_SRGBWRITEENABLE]);   // 21.12: no fixed buffer for the texture list (12 textures = 700+ chars: sprintf_s fail-fast 0xC0000409 in dump frames)
          g_lastDrawDesc = std::string(b) + vs.name + " ps " + ps.name + c + tx; }
        {   // samplers (08/12, blurry carrier deck): D3D9 filters min/mag/mip, max aniso, LOD bias, max mip level + the host's V1 aniso
            std::string sm; const uint32_t an = g_v.aniso && vAnisoPass(ps.pass) ? g_v.aniso : 0;
            for (int i = 0; i < 16; i++) if (TEX[i]) { float lb; memcpy(&lb, &SS[i][D3DSAMP_MIPMAPLODBIAS], 4); char b[96];
                sprintf_s(b, " s%d=f%u/%u/%u a%u lb%g mml%u", i, SS[i][D3DSAMP_MINFILTER], SS[i][D3DSAMP_MAGFILTER], SS[i][D3DSAMP_MIPFILTER], SS[i][D3DSAMP_MAXANISOTROPY], lb, SS[i][D3DSAMP_MAXMIPLEVEL]); sm += b; }
            Log("  draw %u samplers: pass %u host aniso %u%s", g_frameDraws, ps.pass, an, sm.c_str());
        }
        if (vs.name.rfind("gui", 0) == 0) {   // DX11 09/12 21:00 (B21: the white box = draw of guicursor0T3 on the back buffer): GUI draws of a
            // dump frame also log the constants their VS/PS read (c15-18 view-proj, c77+ world / element scale+offset / colour), the
            // vertex declaration and the first vertices of stream 0 read back from the GPU buffer -> geometry vs constants vs colour.
            auto f4 = [](const float* v) { char b[80]; sprintf_s(b, "(%g %g %g %g)", v[0], v[1], v[2], v[3]); return std::string(b); };
            std::string k = " vs c15-18"; for (int r = 15; r < 19; r++) k += f4(VSC[r]);
            k += " c77-88"; for (int r = 77; r < 89; r++) k += f4(VSC[r]);
            k += " | ps c77-81"; for (int r = 77; r < 82; r++) k += f4(PSC[r]);
            Log("  draw %u gui consts%s", g_frameDraws, k.c_str());
            std::string dl; auto dc = g_decls.find(curDecl);
            if (dc != g_decls.end()) for (const auto& e : dc->second) { char b[64]; sprintf_s(b, " [s%u +%u t%u u%u/%u]", e.Stream, e.Offset, e.Type, e.Usage, e.UsageIndex); dl += b; }
            else { char b[32]; sprintf_s(b, " fvf %X", curFVF); dl = b; }
            std::string vx; Res* vb = res(STREAM[0].id);
            if (vb && vb->buf && STREAM[0].stride && STREAM[0].off < vb->bytes) {
                const uint32_t n = std::min<uint32_t>(vb->bytes - STREAM[0].off, std::min<uint32_t>(8u, (vb->bytes - STREAM[0].off) / STREAM[0].stride) * STREAM[0].stride);
                D3D11_BUFFER_DESC bd{}; bd.ByteWidth = (n + 15) & ~15u; bd.Usage = D3D11_USAGE_STAGING; bd.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
                ComPtr<ID3D11Buffer> st;
                if (n && SUCCEEDED(dev->CreateBuffer(&bd, nullptr, &st))) {
                    D3D11_BOX bx{STREAM[0].off, 0, 0, STREAM[0].off + n, 1, 1}; ctx->CopySubresourceRegion(st.Get(), 0, 0, 0, 0, vb->buf.Get(), 0, &bx);
                    D3D11_MAPPED_SUBRESOURCE ms;
                    if (SUCCEEDED(ctx->Map(st.Get(), 0, D3D11_MAP_READ, 0, &ms))) {
                        const uint8_t* q = (const uint8_t*)ms.pData;
                        for (uint32_t v = 0; v * STREAM[0].stride < n; v++) {
                            vx += " v" + std::to_string(v) + ":";
                            for (uint32_t w = 0; w + 4 <= STREAM[0].stride && w < 32; w += 4) { uint32_t x; float f; memcpy(&x, q + v * STREAM[0].stride + w, 4); memcpy(&f, &x, 4); char b[40]; sprintf_s(b, (std::fabs(f) < 1e7f && std::fabs(f) > 1e-7f) || x == 0 ? " %g" : " %08X", f, x); if (!((std::fabs(f) < 1e7f && std::fabs(f) > 1e-7f) || x == 0)) sprintf_s(b, " %08X", x); vx += b; }
                        }
                        ctx->Unmap(st.Get(), 0);
                    }
                }
            }
            Log("  draw %u gui decl%s | vb %u (%u bytes, usage %X) off %u stride %u:%s", g_frameDraws, dl.c_str(), STREAM[0].id, vb ? vb->bytes : 0, vb ? vb->usage : 0, STREAM[0].off, STREAM[0].stride, vx.c_str());
        }
    }
    if (g_v.postSun && sunpost::frame == g_frame && sunpost::fade > 0 &&
        (g_v.sunGlare || g_v.sunRays) && ps.name.rfind("hdrfinalpass", 0) == 0) sunpost::pending = true;
    if (g_v.nightLights) { nightl::noteDraw(ps.name); if (nightl::wanted() && ps.name.rfind("hdrfinalpass", 0) == 0) nightl::pending = true; }   // night lights: collect depth, pass after hdrfinalpass
    if (rainfx::flashesPossible() && ps.name.rfind("hdrfinalpass", 0) == 0) flashmeter::noteFinal();
    if (g_v.aa == 1 && ps.name.rfind("hdrfinalpass", 0) == 0) g_aaPending = true;   // V4: FXAA on this target after the draw
    if (nativeScreen() && ps.name.rfind("hdrfinalpass", 0) == 0) tmp::noteFinal();   // taa 22/12: its target is what the screen pass samples
    if (ps.v5 == 1) v5::beforeDraw(); else if (ps.v5 == 2) v5::onHeightGen();   // V5 ocean pass (ocean_v5=1 only)
    farmarksh::onDraw(vs, ps);   // max_altitude2: the camera of the main view; the discs follow this draw
    flagsh::onDraw(vs, ps);   // vflag: world registers for the flag pass, its place after the main sea draw
    return true;
}
static void unbindInputs() { ID3D11ShaderResourceView* z[16] = {}; ctx->PSSetShaderResources(0, 16, z); ctx->VSSetShaderResources(0, 4, z); g_b.srvValid = false; }

// ------------------------------------------------------------------ clear / blit
static void fsQuad(ID3D11PixelShader* ps, ID3D11ShaderResourceView* srv, ID3D11SamplerState* smp, const float uv[4], const float color[4], float z) {
    float cb[12] = {uv[0], uv[1], uv[2], uv[3], color[0], color[1], color[2], color[3], z, 0, 0, 0};
    ctx->UpdateSubresource(cbBlit.Get(), 0, nullptr, cb, 0, 0);
    ctx->IASetInputLayout(nullptr); ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    thin::unbindGs(); ctx->VSSetShader(blitVS.Get(), nullptr, 0); ctx->PSSetShader(ps, nullptr, 0);
    ctx->VSSetConstantBuffers(0, 1, cbBlit.GetAddressOf()); ctx->PSSetConstantBuffers(0, 1, cbBlit.GetAddressOf());
    ctx->PSSetShaderResources(0, 1, &srv); ctx->PSSetSamplers(0, 1, &smp);
    ctx->RSSetState(rsBlit.Get());
    if (audit::frames) audit::rows[audit::view].draw(4,1);
    ctx->Draw(3, 0);
    unbindInputs();
}
// Debug (dump frame after F11): PNG of a render target's current content, converted to BGRA8 (floats clamp to 0..1).
// Written to <analysis>\r4_dump\NNN_r<id>_f<d3dfmt>_<w>x<h>.png in the order the targets are left.
static int g_dumpShot;
static std::string g_dumpDir;
static std::vector<uint32_t> g_probeTex;     // r4_probe.txt "tex <id>": resources saved at the end of the dump frame
static void snapshotTarget(uint32_t surfId, uint32_t resId = 0, const char* toPath = nullptr) {
    SurfRef s{resId, 0, 0}; Res* r = resId ? res(resId) : surfRes(surfId, &s);
    if (resId) g_surf[0xFFFFFFF0u] = s, surfId = 0xFFFFFFF0u;   // label for the file name
    ID3D11Resource* rtex = nullptr; ID3D11ShaderResourceView* rsrv = nullptr;
    if (!r || r->type == RT_SURF_DS || r->type == RT_CUBE || r->type == RT_VOLUME || (!toPath && g_dumpShot >= 80) || !resolve(r, &rtex, &rsrv) || !rsrv) return;
    const UINT w = std::max(1u, r->w >> s.level), h = std::max(1u, r->h >> s.level);
    D3D11_TEXTURE2D_DESC td{w, h, 1, 1, DXGI_FORMAT_B8G8R8A8_UNORM, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_RENDER_TARGET, 0, 0};
    ComPtr<ID3D11Texture2D> t; ComPtr<ID3D11RenderTargetView> v;
    if (FAILED(dev->CreateTexture2D(&td, nullptr, &t)) || FAILED(dev->CreateRenderTargetView(t.Get(), nullptr, &v))) return;
    ID3D11RenderTargetView* vv = v.Get(); ctx->OMSetRenderTargets(1, &vv, nullptr);
    ctx->OMSetBlendState(bsOff.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(dsOff.Get(), 0);
    D3D11_VIEWPORT vp{0, 0, (float)w, (float)h, 0, 1}; ctx->RSSetViewports(1, &vp); D3D11_RECT sc{0, 0, (LONG)w, (LONG)h}; ctx->RSSetScissorRects(1, &sc);
    const float uv[4] = {0, 0, 1, 1}, col[4] = {};
    fsQuad(blitPS.Get(), rsrv, sampPoint.Get(), uv, col, 0);
    td.Usage = D3D11_USAGE_STAGING; td.BindFlags = 0; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    ComPtr<ID3D11Texture2D> stg; if (FAILED(dev->CreateTexture2D(&td, nullptr, &stg))) return;
    ctx->CopyResource(stg.Get(), t.Get());
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(stg.Get(), 0, D3D11_MAP_READ, 0, &ms))) return;
    std::vector<uint8_t> px((size_t)w * h * 4);
    const bool alphaView = toPath && strstr(toPath, "_alpha");   // replay debugging: the alpha channel as grey
    for (UINT y = 0; y < h; y++) {
        memcpy(&px[(size_t)y * w * 4], (uint8_t*)ms.pData + (size_t)y * ms.RowPitch, w * 4);
        for (UINT x = 0; x < w; x++) { uint8_t* q = &px[((size_t)y * w + x) * 4]; if (alphaView) q[0] = q[1] = q[2] = q[3]; q[3] = 255; }
    }
    ctx->Unmap(stg.Get(), 0);
    if (g_dumpDir.empty()) { g_dumpDir = (g_out / "r4_dump").string(); std::error_code ec; fs::create_directories(g_dumpDir, ec); }
    char p[1024]; snprintf(p, sizeof p, "%s%c%06u_%03d_r%u_f%u_%ux%u.png", g_dumpDir.c_str(), (char)fs::path::preferred_separator, g_frame, g_dumpShot++, g_surf.count(surfId) ? g_surf[surfId].res : surfId, r->fmt, w, h);   // 21.12: snprintf (a long dump folder must not fail-fast)
    if (toPath) snprintf(p, sizeof p, "%s", toPath);
#ifndef _WIN32   // linux_native R3: no WIC on Linux
    if (bsppng::writeBGRA(p, w, h, px.data())) Log("  snapshot %s", p); else Log("  snapshot %s: cannot write", p);
    return;
#else
    ComPtr<IWICImagingFactory> f; if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&f)))) return;
    std::string ps(p); std::wstring wp(ps.begin(), ps.end());
    DeleteFileW(wp.c_str());   // 13/12: copies of the game share files by hard link: a new file, never a write into the shared one
    ComPtr<IWICStream> st; f->CreateStream(&st); if (FAILED(st->InitializeFromFilename(wp.c_str(), GENERIC_WRITE))) return;
    ComPtr<IWICBitmapEncoder> enc; f->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc); enc->Initialize(st.Get(), WICBitmapEncoderNoCache);
    ComPtr<IWICBitmapFrameEncode> fr; enc->CreateNewFrame(&fr, nullptr); fr->Initialize(nullptr); fr->SetSize(w, h);
    WICPixelFormatGUID pf = GUID_WICPixelFormat32bppBGRA; fr->SetPixelFormat(&pf);
    fr->WritePixels(h, w * 4, (UINT)px.size(), px.data()); fr->Commit(); enc->Commit();
    Log("  snapshot %s", p);
#endif
}
// Debug (dump frame): <analysis>\r4_probe.txt = "x y" -> after every draw, log the pixel (x, y) of render target 0 when
// it changed. Finds the draw that writes a wrong pixel.
static std::string g_probeLast; static uint32_t g_probeRT;
static void probeLoad() {
    g_probeX = g_probeY = -1; g_probeLast.clear(); g_probeRT = 0; g_probeTex.clear(); g_probes.clear();
    if (!g_probeNote.empty()) { g_probes = g_probeNote; g_probeNote.clear(); for (auto& q : g_probes) Log("  probe pixel %d,%d (probe= of the flight tool)", q.first, q.second); }
    std::ifstream f(g_out / "r4_probe.txt"); int x, y;
    if (g_probes.empty()) { if (f >> x >> y) { g_probes.push_back({x, y}); Log("  probe pixel %d,%d", x, y); }
        else if (g_wrgProbeX >= 0) { g_probes.push_back({g_wrgProbeX, g_wrgProbeY}); Log("  probe pixel %d,%d (inside the white box of the white-rect guard; back-buffer pixels)", g_wrgProbeX, g_wrgProbeY); } }
    if (!g_probes.empty()) { g_probeX = g_probes[0].first; g_probeY = g_probes[0].second; }
    f.clear(); f.seekg(0); std::string w; uint32_t id;
    while (f >> w >> id) if (w == "tex") g_probeTex.push_back(id);
}
static float half2f(uint16_t h) {
    const uint32_t s = (h >> 15) & 1, e = (h >> 10) & 31, m = h & 1023;
    float v = e == 0 ? std::ldexp((float)m, -24) : e == 31 ? (m ? NAN : INFINITY) : std::ldexp((float)(m | 1024), (int)e - 25);
    return s ? -v : v;
}
static std::vector<std::string> g_probeLasts;
static void probeAfterDraw(const char* what) {
    g_probePending = false;
    SurfRef s; Res* r = surfRes(RT[0], &s);
    if (!r || !r->tex || r->type == RT_CUBE || r->type == RT_VOLUME) return;
    const UINT w = std::max(1u, r->w >> s.level), h = std::max(1u, r->h >> s.level);
    ID3D11Resource* rtex = nullptr; ID3D11ShaderResourceView* rsrv = nullptr; if (!resolve(r, &rtex, &rsrv)) return;
    if (g_probeLasts.size() != g_probes.size()) g_probeLasts.assign(g_probes.size(), std::string());
    for (size_t k = 0; k < g_probes.size(); ++k) {
        const int px = g_probes[k].first, py = g_probes[k].second; if (px < 0 || (UINT)px >= w || (UINT)py >= h) continue;
        D3D11_TEXTURE2D_DESC td; ((ID3D11Texture2D*)r->tex.Get())->GetDesc(&td);
        td.Width = td.Height = 1; td.MipLevels = td.ArraySize = 1; td.SampleDesc = {1, 0}; td.Usage = D3D11_USAGE_STAGING; td.BindFlags = 0; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ; td.MiscFlags = 0;
        ComPtr<ID3D11Texture2D> stg; if (FAILED(dev->CreateTexture2D(&td, nullptr, &stg))) continue;
        D3D11_BOX b{(UINT)px, (UINT)py, 0, (UINT)px + 1, (UINT)py + 1, 1};
        ctx->CopySubresourceRegion(stg.Get(), 0, 0, 0, 0, rtex, D3D11CalcSubresource(s.level, s.face, r->levels), &b);
        D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(stg.Get(), 0, D3D11_MAP_READ, 0, &ms))) continue;
        char v[160]; const uint8_t* p = (const uint8_t*)ms.pData;
        if (r->fmt == D3DFMT_A16B16G16R16F) { const uint16_t* q = (const uint16_t*)p; sprintf_s(v, "rgba %.5f %.5f %.5f %.5f (fp16)", half2f(q[0]), half2f(q[1]), half2f(q[2]), half2f(q[3])); }
        else if (r->fmt == D3DFMT_A32B32G32R32F) { const float* q = (const float*)p; sprintf_s(v, "rgba %.5f %.5f %.5f %.5f (fp32)", q[0], q[1], q[2], q[3]); }
        else sprintf_s(v, "raw %02X %02X %02X %02X (b g r a for 8888)", p[0], p[1], p[2], p[3]);
        ctx->Unmap(stg.Get(), 0);
        const std::string cur = std::to_string(RT[0]) + v;
        if (cur != g_probeLasts[k]) Log("  probe %d,%d after %s %u -> rt %u (fmt %u): %s | writer: %s", px, py, what, g_frameDraws, g_surf[RT[0]].res, r->fmt, v, g_lastDrawDesc.c_str());
        g_probeLasts[k] = cur;
    }
    g_probeRT = RT[0];
}
static void argb(uint32_t c, float o[4]) { o[0] = ((c >> 16) & 255) / 255.f; o[1] = ((c >> 8) & 255) / 255.f; o[2] = (c & 255) / 255.f; o[3] = (c >> 24) / 255.f; }

static void doClear(const ClearRec& c, const int32_t* rects) {
    if (tmpOn() && (c.flags & D3DCLEAR_ZBUFFER)) tmp::beforeDepthClear();
    uint32_t W, Hh, depthBits;
    // sRGB write applies to Clear too (DXVK, the game's own renderer, clears through the sRGB view; fuzz test 07/12)
    const bool any = bindTargets(W, Hh, depthBits);
    g_tm.valid = false;   // targets rebound here: the draw cache re-checks (g_rtW now matches this binding anyway)
    if (!any) return;
    markTargetsWritten();
    float col[4]; argb(c.color, col);
    const bool full = !c.count && VP.TopLeftX == 0 && VP.TopLeftY == 0 && (uint32_t)VP.Width == W && (uint32_t)VP.Height == Hh && !RS[D3DRS_SCISSORTESTENABLE];
    ID3D11RenderTargetView* rtv[4] = {}; ID3D11DepthStencilView* dsv = nullptr;
    ctx->OMGetRenderTargets(4, rtv, &dsv);
    if (g_dump) Log("  clear flags %u color %08X z %g stencil %u rects %u rt0 %s ds %s (%ux%u, dsv %s) full %d", c.flags, c.color, c.z, c.stencil, c.count,
                    texDesc(surfRes(RT[0]) ? g_surf[RT[0]].res : 0).c_str(), texDesc(surfRes(DS) ? g_surf[DS].res : 0).c_str(), W, Hh, dsv ? "bound" : "NONE", (int)full);
    if (full) {
        if (c.flags & D3DCLEAR_TARGET) for (auto* v : rtv) if (v) ctx->ClearRenderTargetView(v, col);
        if (dsv && (c.flags & (D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL)))
            ctx->ClearDepthStencilView(dsv, ((c.flags & D3DCLEAR_ZBUFFER) ? D3D11_CLEAR_DEPTH : 0) | ((c.flags & D3DCLEAR_STENCIL) ? D3D11_CLEAR_STENCIL : 0), c.z, (UINT8)c.stencil);
    } else {   // partial clear: quad limited by viewport, scissor and rects
        D3D11_BLEND_DESC bd{}; for (int i = 0; i < 4; i++) bd.RenderTarget[i].RenderTargetWriteMask = (c.flags & D3DCLEAR_TARGET) ? 15 : 0;
        ComPtr<ID3D11BlendState> bs; dev->CreateBlendState(&bd, &bs);
        D3D11_DEPTH_STENCIL_DESC dd{}; dd.DepthEnable = (c.flags & D3DCLEAR_ZBUFFER) != 0; dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; dd.DepthFunc = D3D11_COMPARISON_ALWAYS;
        dd.StencilEnable = (c.flags & D3DCLEAR_STENCIL) != 0; dd.StencilReadMask = dd.StencilWriteMask = 0xFF;
        dd.FrontFace = dd.BackFace = {D3D11_STENCIL_OP_REPLACE, D3D11_STENCIL_OP_REPLACE, D3D11_STENCIL_OP_REPLACE, D3D11_COMPARISON_ALWAYS};
        ComPtr<ID3D11DepthStencilState> ds; dev->CreateDepthStencilState(&dd, &ds);
        ctx->OMSetBlendState(bs.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(ds.Get(), c.stencil & 255);
        D3D11_VIEWPORT vp = scaledVP(VP); vp.MinDepth = 0; vp.MaxDepth = 1; ctx->RSSetViewports(1, &vp);   // V7: D3D11 pixels
        std::vector<D3D11_RECT> rs;
        D3D11_RECT v{(LONG)VP.TopLeftX, (LONG)VP.TopLeftY, (LONG)(VP.TopLeftX + VP.Width), (LONG)(VP.TopLeftY + VP.Height)};
        if (RS[D3DRS_SCISSORTESTENABLE]) { v.left = std::max(v.left, SCISSOR.left); v.top = std::max(v.top, SCISSOR.top); v.right = std::min(v.right, SCISSOR.right); v.bottom = std::min(v.bottom, SCISSOR.bottom); }
        if (!c.count) rs.push_back(v);
        for (uint32_t i = 0; i < c.count; i++) rs.push_back({std::max<LONG>(v.left, rects[4 * i]), std::max<LONG>(v.top, rects[4 * i + 1]), std::min<LONG>(v.right, rects[4 * i + 2]), std::min<LONG>(v.bottom, rects[4 * i + 3])});
        const float uv[4] = {0, 0, 1, 1};
        for (auto& r : rs) { if (r.right <= r.left || r.bottom <= r.top) continue; const D3D11_RECT s = scaledRect(r, g_vsx, g_vsy); ctx->RSSetScissorRects(1, &s); fsQuad(fillPS.Get(), nullptr, sampPoint.Get(), uv, col, c.z); }
    }
    for (auto* v : rtv) if (v) v->Release();
    if (dsv) dsv->Release();
}
static void colorFill(uint32_t sid, const int32_t* rect, uint32_t color) {
    Res* r; uint32_t lv; ID3D11RenderTargetView* v = rtvOf(sid, false, &r, &lv);
    if (!v) return;
    r->rsvDirty = true;
    float col[4]; argb(color, col);
    if (!rect) { ctx->ClearRenderTargetView(v, col); return; }
    ctx->OMSetRenderTargets(1, &v, nullptr); ctx->OMSetBlendState(bsOff.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(dsOff.Get(), 0);
    D3D11_VIEWPORT vp{0, 0, (float)std::max(1u, r->w11 >> lv), (float)std::max(1u, r->h11 >> lv), 0, 1}; ctx->RSSetViewports(1, &vp);
    const D3D11_RECT sc = scaledRect({rect[0], rect[1], rect[2], rect[3]}, r->w ? (float)r->w11 / r->w : 1.f, r->h ? (float)r->h11 / r->h : 1.f); ctx->RSSetScissorRects(1, &sc);
    const float uv[4] = {0, 0, 1, 1}; fsQuad(fillPS.Get(), nullptr, sampPoint.Get(), uv, col, 0);
}
static void stretch(const StretchRec& s) {
    SurfRef a, b; Res* ra = surfRes(s.src, &a); Res* rb = surfRes(s.dst, &b);
    if (!ra || !rb || !ra->tex || !rb->tex) { WARN_ONCE("stretchmiss", "StretchRect with unknown surface(s) %u -> %u", s.src, s.dst); return; }
    rb->rsvDirty = true;
    const uint32_t aw = std::max(1u, ra->w >> a.level), ah = std::max(1u, ra->h >> a.level), bw = std::max(1u, rb->w >> b.level), bh = std::max(1u, rb->h >> b.level);
    int32_t sr[4] = {0, 0, (int32_t)aw, (int32_t)ah}, dr[4] = {0, 0, (int32_t)bw, (int32_t)bh};
    if (s.hasSrc) memcpy(sr, s.srcRect, 16);
    if (s.hasDst) memcpy(dr, s.dstRect, 16);
    // V7: from here on everything is in D3D11 pixels of each surface (same numbers without render scale)
    const uint32_t aw11 = std::max(1u, ra->w11 >> a.level), ah11 = std::max(1u, ra->h11 >> a.level), bw11 = std::max(1u, rb->w11 >> b.level), bh11 = std::max(1u, rb->h11 >> b.level);
    const bool scaledAny = aw11 != aw || ah11 != ah || bw11 != bw || bh11 != bh;
    if (scaledAny && ra->fm.bw == 1 && rb->fm.bw == 1) {
        auto sc4 = [](int32_t* q, float fx, float fy) { q[0] = (int32_t)lroundf(q[0] * fx); q[1] = (int32_t)lroundf(q[1] * fy); q[2] = (int32_t)lroundf(q[2] * fx); q[3] = (int32_t)lroundf(q[3] * fy); };
        sc4(sr, (float)aw11 / aw, (float)ah11 / ah); sc4(dr, (float)bw11 / bw, (float)bh11 / bh);
    }
    const uint32_t aw9 = aw, ah9 = ah; (void)aw9; (void)ah9;
    const uint32_t awD = scaledAny ? aw11 : aw, ahD = scaledAny ? ah11 : ah;
    const bool sameSize = sr[2] - sr[0] == dr[2] - dr[0] && sr[3] - sr[1] == dr[3] - dr[1];
    const bool whole = sameSize && sr[0] == 0 && sr[1] == 0 && (uint32_t)sr[2] == awD && (uint32_t)sr[3] == ahD && dr[0] == 0 && dr[1] == 0;
    {   // inventory of the kinds of StretchRect the game does (luong V clear/copy work), once per kind
        char k[160]; sprintf_s(k, "stretch res%u fmt%u %ux%u x%u lv%u -> res%u fmt%u %ux%u x%u lv%u rect %d,%d-%d,%d -> %d,%d-%d,%d filter %u", g_surf[s.src].res, ra->fmt, aw, ah, ra->samples, a.level,
                      g_surf[s.dst].res, rb->fmt, bw, bh, rb->samples, b.level, sr[0], sr[1], sr[2], sr[3], dr[0], dr[1], dr[2], dr[3], s.filter);
        WARN_ONCE(k, "%s", k);
    }
    // gpuprof (oceanopt 19/12): one label per kind of StretchRect, so "misc" splits into resolves, copies and blits
    auto mark = [&](const char* how) { if (!g_gpuProf) return; char k[128]; sprintf_s(k, "misc stretch %ux%u x%u -> %ux%u x%u %s", aw11, ah11, ra->samples, bw11, bh11, rb->samples, how); gpuMark(PG_MISC, gpuLabelId(k)); };
    // MSAA -> MSAA of the same kind: whole-surface copy only (D3D11 rule)
    if (ra->samples > 1 && rb->samples == ra->samples && whole && ra->fm.res == rb->fm.res) { mark("copy"); ctx->CopySubresourceRegion(rb->tex.Get(), 0, 0, 0, 0, ra->tex.Get(), 0, nullptr); return; }
    // MSAA source (the game's scene resolve, 5886 -> texture): resolve first, then copy / scale from the resolved copy
    ID3D11Resource* srcTex = ra->tex.Get(); ID3D11ShaderResourceView* srcSrv = nullptr;
    if (ra->samples > 1 && rb->samples == 1 && whole && ra->fm.res == rb->fm.res && !rb->fm.depth && !ra->fm.depth && rb->w11 == ra->w11 && rb->h11 == ra->h11 && g_directResolve) {
        // luong V clear/copy: resolve straight into the destination (saves the copy out of the resolve texture, 1080p FP16 = 16 MB r+w)
        mark("resolve"); ctx->ResolveSubresource(rb->tex.Get(), D3D11CalcSubresource(b.level, b.face, rb->levels), ra->tex.Get(), 0, ra->fm.lin); g_resolves++; return;
    }
    if (ra->samples > 1) {
        mark(ra->fm.depth ? "depth" : "resolve+");
        if (!resolve(ra, &srcTex, &srcSrv)) { WARN_ONCE("stretchmsdepth", "StretchRect from a multisampled depth surface not mirrored"); return; }
        if (rb->samples == 1 && whole && ra->fm.res == rb->fm.res && !rb->fm.depth && rb->w11 == ra->w11 && rb->h11 == ra->h11) {
            ctx->CopySubresourceRegion(rb->tex.Get(), D3D11CalcSubresource(b.level, b.face, rb->levels), 0, 0, 0, srcTex, 0, nullptr); return;
        }
    }
    if (ra->fm.depth || rb->fm.depth || (sameSize && ra->fm.res == rb->fm.res && rb->samples == 1)) {
        if (!sameSize || ra->fm.res != rb->fm.res || rb->samples != 1) { WARN_ONCE("stretchdepth", "depth StretchRect with scaling/format/MSAA change not mirrored"); return; }
        D3D11_BOX box{(UINT)sr[0], (UINT)sr[1], 0, (UINT)sr[2], (UINT)sr[3], 1};
        mark("copy rect"); ctx->CopySubresourceRegion(rb->tex.Get(), D3D11CalcSubresource(b.level, b.face, rb->levels), dr[0], dr[1], 0, srcTex, ra->samples > 1 ? 0 : D3D11CalcSubresource(a.level, a.face, ra->levels), &box);
        return;
    }
    ID3D11RenderTargetView* v = rtvOf(s.dst, false);
    if (!v || (!ra->srv && !srcSrv)) return;
    ctx->OMSetRenderTargets(1, &v, nullptr); ctx->OMSetBlendState(bsOff.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(dsOff.Get(), 0);
    D3D11_VIEWPORT vp{(float)dr[0], (float)dr[1], (float)(dr[2] - dr[0]), (float)(dr[3] - dr[1]), 0, 1}; ctx->RSSetViewports(1, &vp);
    D3D11_RECT sc{dr[0], dr[1], dr[2], dr[3]}; ctx->RSSetScissorRects(1, &sc);
    const float uv[4] = {sr[0] / (float)awD, sr[1] / (float)ahD, (sr[2] - sr[0]) / (float)awD, (sr[3] - sr[1]) / (float)ahD}, col[4] = {};
    // the blit samples mip "a.level" only when the SRV starts there: use a single-mip view
    ComPtr<ID3D11ShaderResourceView> one;
    D3D11_SHADER_RESOURCE_VIEW_DESC sv{}; sv.Format = ra->fm.lin;
    if (ra->type == RT_CUBE) { sv.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY; sv.Texture2DArray.MostDetailedMip = a.level; sv.Texture2DArray.MipLevels = 1; sv.Texture2DArray.FirstArraySlice = a.face; sv.Texture2DArray.ArraySize = 1; }
    else { sv.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; sv.Texture2D.MostDetailedMip = a.level; sv.Texture2D.MipLevels = 1; }
    if (ra->type == RT_CUBE) { WARN_ONCE("stretchcube", "StretchRect from a cube face not mirrored"); return; }
    if (!srcSrv) { dev->CreateShaderResourceView(ra->tex.Get(), &sv, &one); srcSrv = one.Get(); }
    mark("blit"); fsQuad(blitPS.Get(), srcSrv, s.filter >= D3DTEXF_LINEAR ? sampLinear.Get() : sampPoint.Get(), uv, col, 0);
}
// V4 post AA ([v] aa=fxaa): copy the hdrfinalpass target, then run kFxaa from the copy back into it (same encoding both ways).
static ComPtr<ID3D11Texture2D> g_aaTmp; static ComPtr<ID3D11ShaderResourceView> g_aaTmpSrv; static D3D11_TEXTURE2D_DESC g_aaDesc{};
static void postAA() {
    if (!fxaaPS) return;
    SurfRef s; Res* r = surfRes(RT[0], &s);
    if (!r || !r->tex || r->samples > 1 || r->type == RT_CUBE || r->type == RT_VOLUME) { WARN_ONCE("aatarget", "post AA: hdrfinalpass target not a plain 2D texture, skipped"); return; }
    D3D11_TEXTURE2D_DESC d; static_cast<ID3D11Texture2D*>(r->tex.Get())->GetDesc(&d);
    const UINT w = std::max(1u, d.Width >> s.level), h = std::max(1u, d.Height >> s.level);
    if (!g_aaTmp || g_aaDesc.Width != w || g_aaDesc.Height != h || g_aaDesc.Format != d.Format) {
        D3D11_TEXTURE2D_DESC t{w, h, 1, 1, d.Format, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE, 0, 0};
        g_aaTmp.Reset(); g_aaTmpSrv.Reset();
        if (FAILED(dev->CreateTexture2D(&t, nullptr, &g_aaTmp))) { WARN_ONCE("aatmp", "post AA: cannot create the copy texture"); return; }
        D3D11_SHADER_RESOURCE_VIEW_DESC v{}; v.Format = r->fm.lin; v.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; v.Texture2D.MipLevels = 1;
        dev->CreateShaderResourceView(g_aaTmp.Get(), &v, &g_aaTmpSrv); g_aaDesc = t;
        Log("post AA: FXAA-style pass on %ux%u (format %u)", w, h, (unsigned)d.Format);
    }
    ctx->CopySubresourceRegion(g_aaTmp.Get(), 0, 0, 0, 0, r->tex.Get(), D3D11CalcSubresource(s.level, s.face, r->levels), nullptr);
    ID3D11RenderTargetView* v = rtvOf(RT[0], false); if (!v || !g_aaTmpSrv) return;
    ctx->OMSetRenderTargets(1, &v, nullptr); ctx->OMSetBlendState(bsOff.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(dsOff.Get(), 0);
    D3D11_VIEWPORT vp{0, 0, (float)w, (float)h, 0, 1}; ctx->RSSetViewports(1, &vp); D3D11_RECT sc{0, 0, (LONG)w, (LONG)h}; ctx->RSSetScissorRects(1, &sc);
    const float uv[4] = {0, 0, 1, 1}, rc[4] = {1.f / w, 1.f / h, 0, 0};
    fsQuad(fxaaPS.Get(), g_aaTmpSrv.Get(), sampLinear.Get(), uv, rc, 0);
    invalidateBinds();
}
static void updateSurface(const UpdateSurfRec& u) {
    SurfRef a, b; Res* ra = surfRes(u.src, &a); Res* rb = surfRes(u.dst, &b);
    if (onceCount("updsurf") < 30) Log("UpdateSurface %u(res %u l%u) -> %u(res %u l%u) rect %u point %u", u.src, ra ? a.res : 0, a.level, u.dst, rb ? b.res : 0, b.level, u.hasRect, u.hasPoint);
    if (!ra || !rb || !ra->tex || !rb->tex) return;
    rb->copiesIn++;
    const uint32_t aw = std::max(1u, ra->w11 >> a.level), ah = std::max(1u, ra->h11 >> a.level);
    D3D11_BOX box{0, 0, 0, aw, ah, 1};
    if (u.hasRect) box = {(UINT)u.rect[0], (UINT)u.rect[1], 0, (UINT)u.rect[2], (UINT)u.rect[3], 1};
    ctx->CopySubresourceRegion(rb->tex.Get(), D3D11CalcSubresource(b.level, b.face, rb->levels), u.hasPoint ? u.point[0] : box.left, u.hasPoint ? u.point[1] : box.top, 0,
                               ra->tex.Get(), D3D11CalcSubresource(a.level, a.face, ra->levels), &box);
}
static void updateTexture(uint32_t src, uint32_t dst) {
    Res* a = res(src); Res* b = res(dst);
    if (onceCount("updtex") < 30) Log("UpdateTexture %s -> %s", texDesc(src).c_str(), texDesc(dst).c_str());
    if (!a || !b || !a->tex || !b->tex || a->fm.res != b->fm.res) return;
    b->copiesIn++;
    uint32_t off = 0; while (off < a->levels && (a->w >> off) > b->w) off++;     // D3D9 matches levels by size
    const uint32_t faces = a->type == RT_CUBE ? 6 : 1;
    for (uint32_t f = 0; f < faces; f++)
        for (uint32_t l = 0; l < b->levels && l + off < a->levels; l++)
            ctx->CopySubresourceRegion(b->tex.Get(), a->type == RT_VOLUME ? l : D3D11CalcSubresource(l, f, b->levels), 0, 0, 0, a->tex.Get(),
                                       a->type == RT_VOLUME ? l + off : D3D11CalcSubresource(l + off, f, a->levels), nullptr);
}

// ------------------------------------------------------------------ window / present
static HWND g_wnd; static ComPtr<IDXGISwapChain> g_sc; static ComPtr<ID3D11RenderTargetView> g_scRTV;
static std::string g_capturePath; static bool g_saveNext, g_benchMode, g_benchVsync;
static std::atomic<bool> g_quit{false};
// R5: presentMode 1 = our window is a CHILD of the game's device window (another process) and covers its client area.
// It is disabled (mouse goes to the game) and never activated, so the game keeps focus and input.
static bool g_presentMode, g_presentFailed; static HWND g_gameWnd; static RECT g_parentRC;
static R4Header* H; static uint8_t* g_data;
static HWND g_ownTop;   // x64_s2s3_1312: BSP.exe's top-level window: the swap chain is made on it directly (no child window, the UI thread owns it)
static uint8_t* g_rbView; static uint32_t g_rbServed;   // R6 read-back mapping (null device only)
static UINT g_scFlags;                                   // swap chain flags (P-a: DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING when supported)
// fpscap 22/12: the sync word of the in-process renderer (r4_sync, d3d9/video_pace.cpp): low byte = DXGI sync interval 0..4,
// 0x100 = adaptive (a frame later than its vblank budget is shown at once, with tearing where allowed, instead of waiting a whole
// extra refresh). The host process (null device) reads the same word from R4Header.syncInterval.
#if defined(__linux__)
#include <dlfcn.h>   // syncpace::probe (L20.10)
#endif
static volatile uint32_t g_syncWord = 1;
namespace syncpace {
static double periodMs;   // one refresh of the monitor under the window, ms (0 = unknown: adaptive then never tears)
static long long lastCall;
static double qpcMs() { static const double f = [] { LARGE_INTEGER q; QueryPerformanceFrequency(&q); return (double)q.QuadPart / 1000.0; }(); LARGE_INTEGER t; QueryPerformanceCounter(&t); return (double)t.QuadPart / f; }
static void probe(HWND w) {   // refresh of the monitor the window is on (Wine: the X screen's RandR rate)
    periodMs = 0;
#if defined(__linux__)   // L20.10: DXVK-native's HWND is the SDL_Window*; SDL2 is in the process (bsp_native) but not linked by the renderer: looked up,
                         // so a program without SDL (facade tests, off screen) keeps "unknown" (adaptive then never tears) instead of failing to link
    struct SdlMode { uint32_t format; int w, h, refresh_rate; void* driverdata; };   // SDL2's SDL_DisplayMode
    auto idxOf = (int (*)(void*))dlsym(RTLD_DEFAULT, "SDL_GetWindowDisplayIndex");
    auto modeOf = (int (*)(int, SdlMode*))dlsym(RTLD_DEFAULT, "SDL_GetCurrentDisplayMode");
    int di = w && idxOf ? idxOf((void*)w) : 0; SdlMode md{};
    if (modeOf && modeOf(di < 0 ? 0 : di, &md) == 0 && md.refresh_rate > 1) periodMs = 1000.0 / md.refresh_rate;
#else
    HMONITOR m = MonitorFromWindow(w ? w : GetDesktopWindow(), MONITOR_DEFAULTTOPRIMARY); MONITORINFOEXW mi{}; mi.cbSize = sizeof mi;
    DEVMODEW d{}; d.dmSize = sizeof d;
    if (m && GetMonitorInfoW(m, &mi) && EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &d) && d.dmDisplayFrequency > 1) periodMs = 1000.0 / d.dmDisplayFrequency;
#endif
    Log("present: monitor refresh %s", periodMs > 0 ? std::to_string((int)(1000.0 / periodMs + 0.5)).append(" Hz").c_str() : "unknown");
}
// interval for this Present: adaptive drops to 0 when the time since the last Present call is more than the budget of `n` refreshes
static UINT pick(UINT n, bool adaptive) {
    const double t = qpcMs(); const double last = (double)lastCall / 1000.0; lastCall = (long long)(t * 1000.0);
    if (!n || !adaptive || periodMs <= 0 || last <= 0) return n;
    return t - last > n * periodMs * 1.08 ? 0u : n;
}
}
static void resizeSwap() {
    if (!g_sc) return;
    g_scRTV.Reset(); ctx->OMSetRenderTargets(0, nullptr, nullptr);
    g_sc->ResizeBuffers(0, 0, 0, DXGI_FORMAT_UNKNOWN, g_scFlags);   // flags must match the creation flags (ALLOW_TEARING)
    ComPtr<ID3D11Texture2D> bb; g_sc->GetBuffer(0, IID_PPV_ARGS(&bb)); dev->CreateRenderTargetView(bb.Get(), nullptr, &g_scRTV);
}
static LRESULT CALLBACK wndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_SIZE: if (dev) resizeSwap(); return 0;
    case WM_KEYDOWN:
        if (w == 'S') g_saveNext = true;
        if (w == 'F') { Log("stats: frame %u, draws %u, skipped %u", g_frame, g_drawn, g_skipped); for (auto& s : g_skipWhy) Log("  skip %-50s %d", s.first.c_str(), s.second); }
        return 0;
    case WM_CLOSE: g_quit = true; return 0;
    case WM_NCHITTEST: if (g_presentMode) return HTTRANSPARENT; break;
    case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
    case WM_ERASEBKGND: return 1;
    }
    return DefWindowProcW(h, m, w, l);
}
static bool createSwap() {
    ComPtr<IDXGIDevice> dd; dev.As(&dd); ComPtr<IDXGIAdapter> ad; dd->GetAdapter(&ad); ComPtr<IDXGIFactory> f; ad->GetParent(IID_PPV_ARGS(&f));
    DXGI_SWAP_CHAIN_DESC sd{}; sd.BufferCount = 2; sd.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM; sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; sd.OutputWindow = g_wnd;
    sd.SampleDesc.Count = 1; sd.Windowed = TRUE; sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    {   // P-a: tearing allowed when presenting without vsync (sync=0 / bench): no compositor wait, lowest latency on VRR screens
        ComPtr<IDXGIFactory5> f5; BOOL tear = FALSE;
        if (!getenv("R4_NO_TEARING") && SUCCEEDED(f.As(&f5)) && SUCCEEDED(f5->CheckFeatureSupport(DXGI_FEATURE_PRESENT_ALLOW_TEARING, &tear, sizeof tear)) && tear) g_scFlags = DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
        sd.Flags = g_scFlags;
        WARN_ONCE("tearing", "present: tearing %s", g_scFlags ? "supported (used when sync interval is 0)" : "not supported by the system");
    }
    HRESULT hr = f->CreateSwapChain(dev.Get(), &sd, &g_sc);
    if (FAILED(hr)) { Log("CreateSwapChain failed 0x%08X", (unsigned)hr); return false; }
    syncpace::probe(g_wnd);
    f->MakeWindowAssociation(g_wnd, DXGI_MWA_NO_ALT_ENTER | DXGI_MWA_NO_WINDOW_CHANGES);
    resizeSwap();
    return true;
}
static void registerClass() {
    static bool done; if (done) return; done = true;
    WNDCLASSW wc{}; wc.lpfnWndProc = wndProc; wc.hInstance = GetModuleHandleW(nullptr); wc.lpszClassName = L"bsp_r4host"; wc.hCursor = nullptr;
    RegisterClassW(&wc);
}
// R5: child window over the game's client area. Returns false -> caller falls back to the mirror window.
static bool createChildWindow() {
    if (!g_gameWnd || !IsWindow(g_gameWnd)) { Log("present: game window %p not valid", (void*)g_gameWnd); return false; }
    registerClass();
    GetClientRect(g_gameWnd, &g_parentRC);
    g_wnd = CreateWindowExW(WS_EX_NOPARENTNOTIFY | WS_EX_NOACTIVATE, L"bsp_r4host", L"bsp_r4host", WS_CHILD | WS_DISABLED | WS_CLIPSIBLINGS,
                            0, 0, std::max<LONG>(1, g_parentRC.right), std::max<LONG>(1, g_parentRC.bottom), g_gameWnd, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!g_wnd) { Log("present: CreateWindowEx(child of %p) failed %lu", (void*)g_gameWnd, GetLastError()); return false; }
    if (!createSwap()) { DestroyWindow(g_wnd); g_wnd = nullptr; return false; }
    SetWindowPos(g_wnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    Log("present: child window %p in game window %p (%ldx%ld)", (void*)g_wnd, (void*)g_gameWnd, g_parentRC.right, g_parentRC.bottom);
    return true;
}
static void createWindow() {
    registerClass();
    int w = (int)g_bbW, h = (int)g_bbH; while (w > 1280) { w /= 2; h /= 2; }
    RECT r{0, 0, w, h}; AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    g_wnd = CreateWindowExW(WS_EX_NOACTIVATE, L"bsp_r4host", L"BSP R4 shadow (DX11, 64-bit)  S = PNG  F = stats", WS_OVERLAPPEDWINDOW, g_benchMode ? -4000 : 40, g_benchMode ? -4000 : 40, r.right - r.left, r.bottom - r.top, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    ShowWindow(g_wnd, SW_SHOWNOACTIVATE);   // the game may be fullscreen: taking the focus would minimise it
    createSwap();
}
// One PNG file from BGRA8 rows (alpha already 255). Windows: WIC (compressed); Linux: bsppng (stored blocks). Any thread (WIC wants COM on it: done here).
static bool writePNG(const std::string& path, uint32_t w, uint32_t h, const uint8_t* px) {
#ifndef _WIN32   // linux_native R3: no WIC on Linux
    return bsppng::writeBGRA(path, w, h, px);
#else
    struct Com { bool on; Com() : on(SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {} ~Com() { if (on) CoUninitialize(); } } com;   // S_FALSE (already) counts: balanced
    ComPtr<IWICImagingFactory> f; if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&f)))) return false;
    const std::wstring wp = fs::u8path(path).wstring();   // 23.12: the path is UTF-8 (a user folder with letters outside ASCII)
    DeleteFileW(wp.c_str());   // 13/12: copies of the game share files by hard link: a new file, never a write into the shared one
    ComPtr<IWICStream> st; f->CreateStream(&st); if (FAILED(st->InitializeFromFilename(wp.c_str(), GENERIC_WRITE))) return false;
    ComPtr<IWICBitmapEncoder> enc; f->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc); if (FAILED(enc->Initialize(st.Get(), WICBitmapEncoderNoCache))) return false;
    ComPtr<IWICBitmapFrameEncode> fr; if (FAILED(enc->CreateNewFrame(&fr, nullptr)) || FAILED(fr->Initialize(nullptr)) || FAILED(fr->SetSize(w, h))) return false;
    WICPixelFormatGUID pf = GUID_WICPixelFormat32bppBGRA; fr->SetPixelFormat(&pf);
    return SUCCEEDED(fr->WritePixels(h, w * 4, (UINT)((size_t)w * h * 4), (BYTE*)px)) && SUCCEEDED(fr->Commit()) && SUCCEEDED(enc->Commit());
#endif
}
static bool savePNG(Res* r, const std::string& path) {
    ID3D11Resource* rtex = nullptr; ID3D11ShaderResourceView* rsrv = nullptr;
    if (!r || !r->tex || !resolve(r, &rtex, &rsrv)) return false;
    if (g_v7Shown && g_vUp[1]) rtex = g_vUp[1].Get();   // V7: save the upscaled / sharpened frame (what the player sees)
    D3D11_TEXTURE2D_DESC td; ((ID3D11Texture2D*)rtex)->GetDesc(&td);
    td.Format = r->fm.lin; td.Usage = D3D11_USAGE_STAGING; td.BindFlags = 0; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ; td.MiscFlags = 0; td.MipLevels = 1; td.ArraySize = 1; td.SampleDesc = {1, 0};
    if (td.Format != DXGI_FORMAT_B8G8R8A8_UNORM && td.Format != DXGI_FORMAT_B8G8R8X8_UNORM) { Log("PNG: back buffer format %d not BGRA8", td.Format); return false; }
    td.Format = r->fm.res;
    ComPtr<ID3D11Texture2D> stg; if (FAILED(dev->CreateTexture2D(&td, nullptr, &stg))) return false;
    ctx->CopySubresourceRegion(stg.Get(), 0, 0, 0, 0, rtex, 0, nullptr);
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(stg.Get(), 0, D3D11_MAP_READ, 0, &ms))) return false;
    std::vector<uint8_t> px((size_t)td.Width * td.Height * 4);
    for (UINT y = 0; y < td.Height; y++) { memcpy(&px[(size_t)y * td.Width * 4], (uint8_t*)ms.pData + (size_t)y * ms.RowPitch, td.Width * 4); for (UINT x = 0; x < td.Width; x++) px[((size_t)y * td.Width + x) * 4 + 3] = 255; }
    ctx->Unmap(stg.Get(), 0);
    return writePNG(path, td.Width, td.Height, px.data());
}
// ---- the screenshot key (branch shotkey 23.12). The game's input action IC_SCREENSHOT (own/menu/screenshot_key.cpp, Print Screen) sends the note "shot"
// through the ring. In presentFrame, on the finished frame (after the V7 upscale / CAS, before the 2D layer and the perf line, so the picture has no
// overlay): ONE copy into a staging texture on this thread (GPU side, no wait). A later present maps it with DO_NOT_WAIT (no stall: still drawing = try the
// next frame), copies the rows out and hands them to a worker, which makes the folder, encodes and renames (shot_file.h). The result comes back to this
// thread: one log line, and the note on the screen (a small box over the swap chain only, never in a picture). Windows (DX11) and Linux (DXVK) run this code.
namespace shot {
static bool g_want;                                              // note "shot" came: take the next finished frame
struct Pend { ComPtr<ID3D11Texture2D> stg; ID3D11Device* owner; UINT w, h; uint32_t frame, age; long long t0; };
static std::vector<Pend> g_pend;
struct Work { uint32_t w, h, frame; std::vector<uint8_t> px; long long t0; };
struct Done { bool ok; std::string line; };
struct Shared { std::mutex m; std::condition_variable cv; std::deque<Work> work; std::vector<Done> done; bool started = false; };
static Shared& S() { static Shared* s = new Shared; return *s; }   // never freed: the worker may still run when statics die at exit
static long long nowMs() { return (long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
static std::string g_toast; static long long g_toastUntil;        // text and end time of the note on the screen
static void finish(bool ok, const std::string& line) { S().m.lock(); S().done.push_back({ok, line}); S().m.unlock(); }
static void worker() {
    for (;;) {
        Work w; { std::unique_lock<std::mutex> l(S().m); S().cv.wait(l, [] { return !S().work.empty(); }); w = std::move(S().work.front()); S().work.pop_front(); }
        const std::string folder = shotfile::dir();
        std::string why, path;
        if (folder.empty()) why = "no folder for the pictures (no Documents folder, no HOME)";
        else { path = shotfile::name(folder, std::time(nullptr)); shotfile::write(path, w.w, w.h, w.px.data(), writePNG, why); }
        if (why.empty()) { char b[112]; snprintf(b, sizeof b, " (%ux%u, frame %u, %lld ms after the key)", w.w, w.h, w.frame, nowMs() - w.t0); finish(true, "screenshot: " + path + b); }
        else finish(false, "screenshot: not saved: " + why);
    }
}
static void fail(const std::string& why) { finish(false, "screenshot: not saved: " + why); }
static void begin(Res* bb) {
    g_want = false; ID3D11Resource* rtex = nullptr; ID3D11ShaderResourceView* rsrv = nullptr;
    if (!bb || !bb->tex || !resolve(bb, &rtex, &rsrv)) return fail("no finished frame");
    if (g_v7Shown && g_vUp[1]) rtex = g_vUp[1].Get();   // the upscaled / sharpened frame: what the player sees
    D3D11_TEXTURE2D_DESC td; ((ID3D11Texture2D*)rtex)->GetDesc(&td);
    if (bb->fm.lin != DXGI_FORMAT_B8G8R8A8_UNORM && bb->fm.lin != DXGI_FORMAT_B8G8R8X8_UNORM) return fail("the frame is not BGRA8 (format " + std::to_string((int)bb->fm.lin) + ")");
    td.Format = bb->fm.res; td.Usage = D3D11_USAGE_STAGING; td.BindFlags = 0; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ; td.MiscFlags = 0; td.MipLevels = 1; td.ArraySize = 1; td.SampleDesc = {1, 0};
    Pend p; p.owner = dev.Get(); p.w = td.Width; p.h = td.Height; p.frame = g_frame; p.age = 0; p.t0 = nowMs();
    if (FAILED(dev->CreateTexture2D(&td, nullptr, &p.stg))) return fail("no staging texture");
    ctx->CopySubresourceRegion(p.stg.Get(), 0, 0, 0, 0, rtex, 0, nullptr);
    if (shotfile::env("BSP_SHOT_REF") == "1") {   // proof runs only: the same frame through the synchronous capture of the runner's pictures (SavePNG), to compare with the file
        const std::string d = shotfile::dir(); std::error_code ec; fs::create_directories(fs::u8path(d), ec);
        if (!savePNG(bb, d + "/ref_" + std::to_string(g_frame) + ".png")) Log("screenshot: reference picture not written");
    }
    g_pend.push_back(std::move(p));
}
static void poll() {   // every present: finished copies go to the worker, finished files are logged and shown
    for (size_t i = 0; i < g_pend.size();) {
        Pend& p = g_pend[i]; if (p.owner != dev.Get()) { fail("the graphics device was replaced before the copy was read"); g_pend.erase(g_pend.begin() + i); continue; }   // lost device: a new renderer
        D3D11_MAPPED_SUBRESOURCE ms{}; const HRESULT hr = ctx->Map(p.stg.Get(), 0, D3D11_MAP_READ, D3D11_MAP_FLAG_DO_NOT_WAIT, &ms);
        if (hr == DXGI_ERROR_WAS_STILL_DRAWING) { if (++p.age > 600) { fail("the graphics card did not finish the copy"); g_pend.erase(g_pend.begin() + i); } else ++i; continue; }
        if (FAILED(hr)) { fail("Map failed 0x" + std::to_string((unsigned)hr)); g_pend.erase(g_pend.begin() + i); continue; }
        Work w; w.w = p.w; w.h = p.h; w.frame = p.frame; w.t0 = p.t0; w.px.resize((size_t)p.w * p.h * 4);
        for (UINT y = 0; y < p.h; ++y) {
            uint8_t* d = &w.px[(size_t)y * p.w * 4]; memcpy(d, (const uint8_t*)ms.pData + (size_t)y * ms.RowPitch, (size_t)p.w * 4);
            for (UINT x = 0; x < p.w; ++x) d[x * 4 + 3] = 255;
        }
        ctx->Unmap(p.stg.Get(), 0); g_pend.erase(g_pend.begin() + i);
        { std::lock_guard<std::mutex> l(S().m); S().work.push_back(std::move(w)); if (!S().started) { S().started = true; std::thread(worker).detach(); } }
        S().cv.notify_one();
    }
    std::vector<Done> d; { std::lock_guard<std::mutex> l(S().m); d.swap(S().done); }
    for (const Done& x : d) { Log("%s", x.line.c_str()); g_toast = x.ok ? "Screenshot saved" : "Screenshot failed"; g_toastUntil = nowMs() + 2200; }
}
static void drawToast(int W, int H) {   // over the swap chain: a box at the top middle
    if (g_toast.empty() || nowMs() > g_toastUntil || W < 64 || H < 64) return;
    static ComPtr<ID3D11ShaderResourceView> srv; static std::string made; static int mw, mh; static ID3D11Device* madeOn; const int px = std::max(2, H / 300);
    const std::string key = g_toast + "#" + std::to_string(px);
    if (madeOn != dev.Get()) { srv.Reset(); made.clear(); madeOn = dev.Get(); }   // a new renderer after a lost device: the old texture is not ours
    if (made != key) {
        srv.Reset(); made = key; std::vector<uint32_t> bits = shottoast::make(g_toast.c_str(), px, mw, mh);
        D3D11_TEXTURE2D_DESC d{}; d.Width = mw; d.Height = mh; d.MipLevels = d.ArraySize = 1; d.Format = DXGI_FORMAT_B8G8R8A8_UNORM; d.SampleDesc.Count = 1; d.Usage = D3D11_USAGE_IMMUTABLE; d.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA sd{bits.data(), (UINT)mw * 4, 0}; ComPtr<ID3D11Texture2D> t;
        if (SUCCEEDED(dev->CreateTexture2D(&d, &sd, &t))) dev->CreateShaderResourceView(t.Get(), nullptr, &srv);
    }
    if (!srv) return;
    const LONG x = (W - mw) / 2, y = H / 25;
    D3D11_VIEWPORT vp{(float)x, (float)y, (float)mw, (float)mh, 0, 1}; ctx->RSSetViewports(1, &vp);
    D3D11_RECT sc{x, y, x + mw, y + mh}; ctx->RSSetScissorRects(1, &sc);
    const float uv[4] = {0, 0, 1, 1}, col[4] = {};
    fsQuad(blitPS.Get(), srv.Get(), sampPoint.Get(), uv, col, 0);
    D3D11_VIEWPORT full{0, 0, (float)W, (float)H, 0, 1}; ctx->RSSetViewports(1, &full); D3D11_RECT fr{0, 0, W, H}; ctx->RSSetScissorRects(1, &fr);   // as the blit left them
}
}  // namespace shot
// scaling 25.12: size of the finished picture: the screen target's own (nativeScreen: upscaler, then HUD on top), else what the pass at the frame's end makes
static temporal::Size2 screenSize() { Res* b = nativeScreen() ? res(kIdBackBuffer) : nullptr; return b && b->tex ? temporal::Size2{b->w11, b->h11} : pictureSize(); }
// V7: back buffer rendered at render scale -> full size: Catmull-Rom upscale into g_vUp[0], sharpen into g_vUp[1]
static ComPtr<ID3D11ShaderResourceView> screenGamma;
static bool v7Targets(Res* bb, UINT W, UINT Hh) {
    static DXGI_FORMAT format;
    if (!g_vUp[0] || g_vUpW != W || g_vUpH != Hh || format != bb->fm.res) {
        g_vUpW = 0;
        screenGamma.Reset();
        format = bb->fm.res;
        for (int i = 0; i < 2; i++) {
            D3D11_TEXTURE2D_DESC d{W, Hh, 1, 1, bb->fm.res, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET, 0, 0};
            g_vUp[i].Reset(); g_vUpSrv[i].Reset(); g_vUpRtv[i].Reset();
            if (FAILED(dev->CreateTexture2D(&d, nullptr, &g_vUp[i]))) return false;
            D3D11_SHADER_RESOURCE_VIEW_DESC sv{}; sv.Format = bb->fm.lin; sv.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; sv.Texture2D.MipLevels = 1;
            D3D11_RENDER_TARGET_VIEW_DESC rv{}; rv.Format = bb->fm.lin; rv.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
            dev->CreateShaderResourceView(g_vUp[i].Get(), &sv, &g_vUpSrv[i]); dev->CreateRenderTargetView(g_vUp[i].Get(), &rv, &g_vUpRtv[i]);
        }
        g_vUpW = W; g_vUpH = Hh;
        if (bb->w11 != W) Log("V7: upscale %ux%u -> %ux%u, sharpen %.2f (%s)", bb->w11, bb->h11, W, Hh, g_vSharp, g_v.upscaler ? "FSR1 EASU+RCAS" : "own");
        else Log("V7: CAS %d at %ux%u", g_v.cas, W, Hh);
    }
    ctx->OMSetBlendState(bsOff.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(dsOff.Get(), 0);
    D3D11_VIEWPORT vp{0, 0, (float)W, (float)Hh, 0, 1}; ctx->RSSetViewports(1, &vp); D3D11_RECT sc{0, 0, (LONG)W, (LONG)Hh}; ctx->RSSetScissorRects(1, &sc);
    return true;
}
static void ffxPass(ID3D11PixelShader* ps, int dst, ID3D11ShaderResourceView* src, const uint32_t con[16]) {
    ctx->UpdateSubresource(cbFfx.Get(), 0, nullptr, con, 0, 0); ctx->PSSetConstantBuffers(1, 1, cbFfx.GetAddressOf());
    ID3D11RenderTargetView* v = g_vUpRtv[dst].Get(); ctx->OMSetRenderTargets(1, &v, nullptr);
    const float uv[4] = {0, 0, 1, 1}, c[4] = {}; fsQuad(ps, src, sampLinear.Get(), uv, c, 0);
    ID3D11Buffer* none = nullptr; ctx->PSSetConstantBuffers(1, 1, &none);
}
// V7 CAS at native size (no render scale): back buffer -> g_vUp[1]
static ID3D11ShaderResourceView* v7Cas(Res* bb) {
    ID3D11Resource* t = nullptr; ID3D11ShaderResourceView* src = nullptr;
    if (!casPS || !cbFfx || !resolve(bb, &t, &src) || !src || !v7Targets(bb, bb->w11, bb->h11)) return nullptr;
    uint32_t con[16]; casCon(con, g_v.cas / 100.f); ffxPass(casPS.Get(), 1, src, con);
    invalidateBinds();
    return g_vUpSrv[1].Get();
}
static ID3D11ShaderResourceView* v7Upscale(Res* bb) {
    const temporal::Size2 out = screenSize();
    ID3D11Resource* t = nullptr; ID3D11ShaderResourceView* src = nullptr;
    if (g_v.upscaler == 1 && easuPS && rcasPS && cbFfx) {
        if (!resolve(bb, &t, &src) || !src || !v7Targets(bb, out.w, out.h)) return nullptr;
        uint32_t con[16]; easuCon(con, (float)bb->w11, (float)bb->h11, (float)out.w, (float)out.h); ffxPass(easuPS.Get(), 0, src, con);
        rcasCon(con, (1.f - g_vSharp) * 2.f); ffxPass(rcasPS.Get(), 1, g_vUpSrv[0].Get(), con);
        invalidateBinds();
        return g_vUpSrv[1].Get();
    }
    if (!upPS || !sharpPS || !resolve(bb, &t, &src) || !src) return nullptr;
    const UINT W = out.w, Hh = out.h;
    if (!g_vUp[0] || g_vUpW != W || g_vUpH != Hh) {
        for (int i = 0; i < 2; i++) {
            D3D11_TEXTURE2D_DESC d{W, Hh, 1, 1, bb->fm.res, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET, 0, 0};
            g_vUp[i].Reset(); g_vUpSrv[i].Reset(); g_vUpRtv[i].Reset();
            if (FAILED(dev->CreateTexture2D(&d, nullptr, &g_vUp[i]))) return nullptr;
            D3D11_SHADER_RESOURCE_VIEW_DESC sv{}; sv.Format = bb->fm.lin; sv.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; sv.Texture2D.MipLevels = 1;
            D3D11_RENDER_TARGET_VIEW_DESC rv{}; rv.Format = bb->fm.lin; rv.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
            dev->CreateShaderResourceView(g_vUp[i].Get(), &sv, &g_vUpSrv[i]); dev->CreateRenderTargetView(g_vUp[i].Get(), &rv, &g_vUpRtv[i]);
        }
        g_vUpW = W; g_vUpH = Hh; Log("V7: upscale %ux%u -> %ux%u, sharpen %.2f", bb->w11, bb->h11, W, Hh, g_vSharp);
    }
    ctx->OMSetBlendState(bsOff.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(dsOff.Get(), 0);
    D3D11_VIEWPORT vp{0, 0, (float)W, (float)Hh, 0, 1}; ctx->RSSetViewports(1, &vp); D3D11_RECT sc{0, 0, (LONG)W, (LONG)Hh}; ctx->RSSetScissorRects(1, &sc);
    const float uv[4] = {0, 0, 1, 1};
    ID3D11RenderTargetView* v0 = g_vUpRtv[0].Get(); ctx->OMSetRenderTargets(1, &v0, nullptr);
    const float pu[4] = {(float)bb->w11, (float)bb->h11, 1.f / bb->w11, 1.f / bb->h11}; fsQuad(upPS.Get(), src, sampLinear.Get(), uv, pu, 0);
    ID3D11RenderTargetView* v1 = g_vUpRtv[1].Get(); ctx->OMSetRenderTargets(1, &v1, nullptr);
    const float ps[4] = {1.f / W, 1.f / Hh, g_vSharp, 0}; fsQuad(sharpPS.Get(), g_vUpSrv[0].Get(), sampPoint.Get(), uv, ps, 0);
    invalidateBinds();
    return g_vUpSrv[1].Get();
}
// DX11 09/12 17:20 (L: p99 for B16D vs B17T): interval between the game's frame ends as the host sees them (= the game's
// frame pacing in the null-device mode: the host's Present paces it). Every 600 frames and at exit:
// "frametime: p50 .. p95 .. p99 .. max .. ms over N frames" (session line starts "frametime session:").
namespace hh { static void onFrame(float ms); static void summary(); }
// on-screen line: overlay_lib.inl
namespace r4perfh { void frameStart(); void beforePresent(ID3D11RenderTargetView* rtv, int W, int H); void afterPresent(long long q0); long long now(); void shutdown(); }
namespace r4ui { void draw(ID3D11RenderTargetView* rtv, int W, int H); }   // ui_layer.inl (library build)
// DX11 13/12: OP_DESTROY is the first op that sends the batched buffer uploads (upFlush), so "op5" time is not release time alone.
// One line per 3600 frames: both parts, ms per frame.
namespace dsplit {
long long flush, erase; uint32_t n, frames;
long long now() { LARGE_INTEGER t; QueryPerformanceCounter(&t); return t.QuadPart; }
void tick() {
    if (++frames < 3600) return;
    LARGE_INTEGER f; QueryPerformanceFrequency(&f); const double k = 1000.0 / f.QuadPart / frames;
    Log("destroy split: %.2f destroys/frame, sending waiting uploads %.3f ms/frame, releasing %.3f ms/frame (%u frames)", double(n) / frames, flush * k, erase * k, frames);
    flush = erase = 0; n = frames = 0;
}
}
namespace ftime {
std::vector<float> win, all; long long last;
void line(const char* tag, std::vector<float> v) {
    if (v.size() < 10) return; std::sort(v.begin(), v.end()); auto q = [&](double f) { return v[std::min(v.size() - 1, (size_t)(f * v.size()))]; };
    double sum = 0; for (float x : v) sum += x;
    Log("frametime%s: avg %.2f p50 %.2f p95 %.2f p99 %.2f max %.2f ms over %zu frames (%.1f fps)", tag, sum / v.size(), q(.5), q(.95), q(.99), v.back(), v.size(), 1000.0 * v.size() / sum);
}
void tick() {
    LARGE_INTEGER t, f; QueryPerformanceCounter(&t); QueryPerformanceFrequency(&f);
    if (last) { const float ms = float(1000.0 * (t.QuadPart - last) / f.QuadPart); hh::onFrame(ms); if (ms < 2000.f) { win.push_back(ms); all.push_back(ms); } }
    last = t.QuadPart;
    if (win.size() >= 600) { line("", win); win.clear(); }
}
void summary() { line(" session", all); hh::summary(); }
}
// The final effect samples tone-mapped colour at slot zero. Leave its other inputs alone.
static ID3D11ShaderResourceView* screenColour() {
    Res* scene = res(TEX[0]);
    if (!scene || !scene->tex || scene->w != g_bbW || scene->h != g_bbH || (scene->w11 == scene->w && !tmpOn())) { if (tmpOn()) tmp::screenMiss(scene); return nullptr; }
    auto* colour = tmpOn() ? tmp::resolve(scene) : v7Upscale(scene);   // taa 22/12: temporal resolve (also at 100 %), output in g_vUp[1] as FSR1's
    if (colour) g_upscaledFrame = g_frame;
    if (!colour || !SS[0][D3DSAMP_SRGBTEXTURE] || !scene->srvSrgb) return colour;
    if (screenGamma) return screenGamma.Get();
    D3D11_SHADER_RESOURCE_VIEW_DESC desc{};
    desc.Format = scene->fm.srgb;
    desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    desc.Texture2D.MipLevels = 1;
    if (FAILED(dev->CreateShaderResourceView(g_vUp[1].Get(), &desc, &screenGamma))) return nullptr;
    return screenGamma.Get();
}
#ifndef _WIN32
// Off screen there is no swap chain, so nothing kept the frames from piling up in front of the card, and the sea's read-back every 30 frames (v5::autoFoam, syncReadback) waited
// for the whole pile: 40-66 ms at once. The same rule as in the player's window (r4api_linux.cpp: Latency(1)): a frame's end waits until the card has done the frame before.
namespace offscreen {
static void frameEnd() {
    static ComPtr<ID3D11Buffer> mark, seen[2]; static uint32_t n; static bool failed;
    if (!mark && !failed) {
        const D3D11_BUFFER_DESC m{16, D3D11_USAGE_DEFAULT, D3D11_BIND_VERTEX_BUFFER, 0, 0, 0}, s{16, D3D11_USAGE_STAGING, 0, D3D11_CPU_ACCESS_READ, 0, 0};
        failed = FAILED(dev->CreateBuffer(&m, nullptr, &mark)) || FAILED(dev->CreateBuffer(&s, nullptr, &seen[0])) || FAILED(dev->CreateBuffer(&s, nullptr, &seen[1]));
        if (failed) Log("off screen: no buffers to wait for the card with, frames are not limited");
    }
    if (failed) return;
    ctx->CopyResource(seen[n & 1].Get(), mark.Get()); ctx->Flush(); ++n;   // seen[k] is written when the card has done everything before it
    D3D11_MAPPED_SUBRESOURCE ms; if (n > 1 && SUCCEEDED(ctx->Map(seen[n & 1].Get(), 0, D3D11_MAP_READ, 0, &ms))) ctx->Unmap(seen[n & 1].Get(), 0);
}
}
#endif
// scaling 25.12: the window got another size (or is known for the first time): the screen target follows it. While somebody drags the frame of the window it waits.
static bool makeScreen(uint32_t fmt, uint32_t msaa, bool depth, uint32_t depthFmt);
static ResetRec g_lastReset; static bool g_haveReset;
static uint64_t g_picFrames, g_picStretched, g_picScenes, g_picMissed; static temporal::Size2 g_picSaid;
#ifndef _WIN32
extern "C" void bsp_screen_sizes(int32_t o[6]) __attribute__((weak));   // imports/linux/user_sdl.cpp: panel w h, desktop w h, window w h (0 = not known); a program without it: the window's size counts
#endif
static void screenOf(temporal::Size2 win, temporal::Size2& desk, temporal::Size2& panel) {   // Windows: the game counts real pixels (DPI aware), the desktop is never bigger than the panel
    desk = panel = win; if (g_windowTest.w || g_panelTest.w) { if (g_panelTest.w) panel = g_panelTest; return; }
#ifndef _WIN32
    static int32_t s[6]; static temporal::Size2 of; static uint32_t at; if (bsp_screen_sizes && (of != win || g_frame - at > 300)) { of = win; at = g_frame; bsp_screen_sizes(s); }   // asked again now and then: the desktop's scale can change
    if (s[0] > 0 && s[1] > 0 && s[2] > 0 && s[3] > 0) { panel = {(uint32_t)s[0], (uint32_t)s[1]}; desk = {(uint32_t)s[2], (uint32_t)s[3]}; }
#endif
}
static void followWindow(LONG w, LONG h) {
    if (g_windowTest.w) { w = (LONG)g_windowTest.w; h = (LONG)g_windowTest.h; }
    H->reserved[temporal::kGameSizeIndex] = temporal::packSize({g_bbW, g_bbH});
    if (w <= 0 || h <= 0) return;   // minimised: keep the picture
    const temporal::Size2 win{(uint32_t)w, (uint32_t)h}; temporal::Size2 desk, panel; screenOf(win, desk, panel); const temporal::Size2 now = temporal::shownSize(win, desk, panel); static temporal::Size2 seen; static uint32_t still; if (now != seen) { seen = now; still = 0; } else if (still < 1000) still++;
    if (now != g_window && (!g_window.w || still >= 10)) {
        const temporal::Size2 before = screenSize(); g_window = now;
        if (nativeScreen() && g_haveReset && pictureSize() != before) {
            ID3D11Resource* t = nullptr; ID3D11ShaderResourceView* s = nullptr; Res* old = res(kIdBackBuffer); ComPtr<ID3D11ShaderResourceView> keep; if (old && old->tex && resolve(old, &t, &s)) keep = s;
            const ResetRec& r = g_lastReset; g_resGen++; makeScreen(r.bbFormat, r.msaa, r.autoDepth != 0, r.autoDepthFormat);
            if (keep) if (ID3D11RenderTargetView* v = rtvOf(kIdBackBuffer, false)) {   // a screen that is drawn once (loading) keeps its picture
                ctx->OMSetRenderTargets(1, &v, nullptr); ctx->OMSetBlendState(bsOff.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(dsOff.Get(), 0); const temporal::Size2 p = screenSize();
                D3D11_VIEWPORT vp{0, 0, (float)p.w, (float)p.h, 0, 1}; ctx->RSSetViewports(1, &vp); D3D11_RECT sc{0, 0, (LONG)p.w, (LONG)p.h}; ctx->RSSetScissorRects(1, &sc); const float uv[4] = {0, 0, 1, 1}, col[4] = {}; fsQuad(blitPS.Get(), keep.Get(), sampLinear.Get(), uv, col, 0); }
            invalidateBinds();
        }
    }
    H->reserved[temporal::kShownSizeIndex] = temporal::packSize(g_window);   // the Video menu shows the sizes
    const bool scaled = g_rscale < 0.999f || tmpOn(); const temporal::Size2 p = scaled ? screenSize() : temporal::Size2{g_bbW, g_bbH}, drawn = temporal::renderSize2({g_bbW, g_bbH}, g_rscale);
    g_repeat = temporal::panelPixels(win, desk, panel) && p == panel;
    if (now == g_window && scaled) { g_picFrames++; const temporal::Size2 want = temporal::outputSize({g_bbW, g_bbH}, drawn, g_window, g_v.upscaler); if (p != want) g_picStretched++;
        if (nativeScreen() && tmp::sceneShown()) { g_picScenes++; if (g_upscaledFrame != g_frame) g_picMissed++; } }   // want: as near to the window as the upscaler can
    static temporal::Size2 saidWin; if (now == g_window && (p != g_picSaid || win != saidWin)) { g_picSaid = p; saidWin = win; char d[96] = ""; if (desk != panel) snprintf(d, sizeof d, " (panel %ux%u, desktop %ux%u%s)", panel.w, panel.h, desk.w, desk.h, g_repeat ? ": pixels repeated" : "");
        if (scaled) Log("picture: drawn %ux%u -> %ux%u (%s), window %ux%u%s, the game's resolution %ux%u%s", drawn.w, drawn.h, p.w, p.h, temporal::upscalerName(g_v.upscaler), win.w, win.h, d, g_bbW, g_bbH, p == now ? "" : " - stretched once more to the window");
        else Log("picture: drawn %ux%u, window %ux%u%s%s", g_bbW, g_bbH, win.w, win.h, d, now.w == g_bbW && now.h == g_bbH ? "" : " - stretched to the window (no upscaler)"); }
}
static void pictureCheck() { if (g_picFrames) Log("BSPCHECK picture_size %s: %llu scaled frames, %llu not at the window's size; %llu with a scene, %llu of them past the upscaler", g_picStretched || g_picMissed > g_picScenes / 100 ? "FAIL" : "ok", (unsigned long long)g_picFrames, (unsigned long long)g_picStretched, (unsigned long long)g_picScenes, (unsigned long long)g_picMissed); }
static void presentFrame(bool dropped) {
    screenPass = false;
    Res* bb = res(kIdBackBuffer);
    if (tmpOn()) tmp::endFrame();   // taa 22/12: previous camera, object tracker, next jitter
    ftime::tick();
    dsplit::tick();
    r4perfh::frameStart();
    ID3D11ShaderResourceView* v7Out = nullptr;
    {   // only for frames that are shown or captured (present_every > 1 skips the others)
        const uint32_t ev = std::max(1u, (uint32_t)H->presentEvery);
        const bool shown = !(ev > 1 && H->hostPresenting && (g_frame % ev) != 0);
        if (bb && bb->tex && !nativeScreen() && bb->w11 != bb->w && !dropped && (shown || !g_capturePath.empty() || g_saveNext || shot::g_want)) { gpuMark(PG_PRESENT); v7Out = v7Upscale(bb); }
        else if (bb && bb->tex && !nativeScreen() && g_v.cas > 0 && !dropped && (shown || !g_capturePath.empty() || g_saveNext || shot::g_want)) { gpuMark(PG_PRESENT); v7Out = v7Cas(bb); }
        g_v7Shown = v7Out != nullptr;
    }
    if (wrg::g_every) {   // DX11 09/12: white-rect guard on the finished frame (also in replays, which may not present)
        ID3D11ShaderResourceView* ws = nullptr; ID3D11Resource* wt = nullptr;
        if (bb && bb->tex && !dropped && g_frame % (uint32_t)wrg::g_every == 0 && !v7Out) resolve(bb, &wt, &ws);
        wrg::onPresent(bb, v7Out ? v7Out : ws);
    }
    if (!g_capturePath.empty()) { Log("capture -> %s : %s", g_capturePath.c_str(), savePNG(bb, g_capturePath) ? "ok" : "FAILED"); g_capturePath.clear(); }
    if (g_saveNext) { g_saveNext = false; char p[64]; sprintf_s(p, "r4_frame_%05u.png", g_frame); Log("saved %s : %d", p, savePNG(bb, p)); }
    if (shot::g_want && !dropped) shot::begin(bb);   // the screenshot key: the finished frame, no overlay yet
    shot::poll();
#ifndef _WIN32   // linux_p L4: off screen (no SDL window given): nothing to show, no window and no swap chain to make (they failed every frame before)
    if (!g_ownTop) { followWindow(0, 0); if (r7post::g_mode) r7post::onFrameEnd(); offscreen::frameEnd(); g_frame++; g_frameDraws = 0; return; }
#endif
    const HWND gw = (HWND)(intptr_t)(int32_t)H->gameWindow;   // USER handle: sign-extend the 32 significant bits
    if (g_ownTop) {   // x64_s2s3_1312: BSP.exe's own window; its size is looked at once per frame
        if (!g_sc && !g_presentFailed) {
            g_wnd = g_ownTop; g_gameWnd = gw; GetClientRect(g_wnd, &g_parentRC);
            if (!createSwap()) { g_presentFailed = true; g_quit = true; Log("present: no swap chain on BSP.exe's window: stop"); }
            else Log("present: BSP.exe window %p (%ldx%ld)", (void*)g_wnd, g_parentRC.right, g_parentRC.bottom);
        } else if (!dropped) {
            RECT pr; GetClientRect(g_wnd, &pr);
            if ((pr.right != g_parentRC.right || pr.bottom != g_parentRC.bottom) && pr.right > 0 && pr.bottom > 0) {
                g_parentRC = pr; resizeSwap(); Log("present: window client area %ldx%ld", pr.right, pr.bottom);
            }
        }
        if (dropped) { g_frame++; g_frameDraws = 0; return; }
    } else if (g_presentMode && g_wnd && gw != g_gameWnd) {         // device window changed (Reset): move to the new one
        Log("present: game window changed %p -> %p", (void*)g_gameWnd, (void*)gw);
        H->hostPresenting = 0; g_scRTV.Reset(); g_sc.Reset(); DestroyWindow(g_wnd); g_wnd = nullptr;
    }
    if (!g_wnd) {
        g_gameWnd = gw;
        if (g_presentMode && !g_presentFailed && !createChildWindow()) { g_presentFailed = true; g_presentMode = false; Log("present: falling back to the mirror window; the game keeps drawing itself"); }
        if (!g_wnd) createWindow();
    }
    if (g_presentMode && !g_ownTop) {
        if (dropped) { g_frame++; g_frameDraws = 0; return; }  // draws of this frame were not recorded: keep showing the last one
        RECT pr; GetClientRect(g_gameWnd, &pr);
        if ((pr.right != g_parentRC.right || pr.bottom != g_parentRC.bottom) && pr.right > 0 && pr.bottom > 0) {
            g_parentRC = pr;
            SetWindowPos(g_wnd, nullptr, 0, 0, pr.right, pr.bottom, SWP_NOZORDER | SWP_NOACTIVATE);   // WM_SIZE -> resizeSwap
            Log("present: game client area %ldx%ld", pr.right, pr.bottom);
        }
    }
    // speed-up: [r4] present_every=N shows 1 of N frames (every record was still processed; the game waits on
    // framesConsumed, not on presents). Captures above still see every frame.
    const uint32_t every = std::max(1u, (uint32_t)H->presentEvery);
    if (every > 1 && H->hostPresenting && (g_frame % every) != 0) { g_frame++; g_frameDraws = 0; return; }
    ID3D11Resource* bbTex = nullptr; ID3D11ShaderResourceView* bbSrv = nullptr;
    gpuMark(PG_PRESENT);
    if (bb && bb->tex && g_scRTV && resolve(bb, &bbTex, &bbSrv) && bbSrv) {
        RECT cr; GetClientRect(g_wnd, &cr);
        ID3D11RenderTargetView* v = g_scRTV.Get(); ctx->OMSetRenderTargets(1, &v, nullptr);
        ctx->OMSetBlendState(bsOff.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(dsOff.Get(), 0);
        D3D11_VIEWPORT vp{0, 0, (float)std::max<LONG>(1, cr.right), (float)std::max<LONG>(1, cr.bottom), 0, 1}; ctx->RSSetViewports(1, &vp);
        D3D11_RECT sc{0, 0, cr.right, cr.bottom}; ctx->RSSetScissorRects(1, &sc);
        const float uv[4] = {0, 0, 1, 1}, col[4] = {};
        fsQuad(blitPS.Get(), v7Out ? v7Out : bbSrv, g_repeat ? sampPoint.Get() : sampLinear.Get(), uv, col, 0);
#ifdef BSP_R4_LIB
        r4ui::draw(v, (int)cr.right, (int)cr.bottom);   // ui_layer.inl: the boot program's 2D layer (profile screen) over the picture
#endif
        shot::drawToast((int)cr.right, (int)cr.bottom);   // "Screenshot saved": over the swap chain only
        r4perfh::beforePresent(v, (int)cr.right, (int)cr.bottom);   // perf panel over the blit (restores the state it touches)
        // R5: the game's D3D9 Present waits for vsync. R5b null device: nothing else does, the host's Present paces the game.
        const uint32_t sw = H->nullDevice ? (uint32_t)H->syncInterval : g_benchVsync ? std::max(1u, (uint32_t)g_syncWord & 0xFFu) | ((uint32_t)g_syncWord & 0x100u) : 0u;   // fpscap: low byte interval, 0x100 adaptive
        const UINT interval = syncpace::pick(std::min(4u, sw & 0xFFu), (sw & 0x100u) != 0);
        const long long pq0 = r4perfh::now(), gq0 = g_gpuProf ? gpuQpc() : 0;
        HRESULT hr; { hh::CreateTimer wait(&hh::g_presentQ); hr = g_sc->Present(interval, interval == 0 && g_scFlags ? DXGI_PRESENT_ALLOW_TEARING : 0); }   // the wait for the screen, named in the "hitch:" line
        r4perfh::afterPresent(pq0);
        if (g_gpuProf) g_gpuPresentMs = gpuQpcMs(gq0, gpuQpc());   // CPU ms Present blocked: queue full (GPU behind) or vsync
        if (g_presentMode) {
            if (SUCCEEDED(hr)) {
                if (!H->hostPresenting) Log("present: frame %u shown in the game window", g_frame);
                H->framesPresented = H->framesPresented + 1; MemoryBarrier(); H->hostPresenting = 1;
            } else {
                Log("present: Present failed 0x%08X - the game draws itself again", (unsigned)hr); H->hostPresenting = 0;
                if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) g_quit = true;
            }
        }
    }
    { RECT cr{}; if (g_wnd && (g_ownTop || g_presentMode)) GetClientRect(g_wnd, &cr); followWindow(cr.right, cr.bottom); }
    if (r7post::g_mode) r7post::onFrameEnd();
    g_frame++; g_frameDraws = 0;
}

// ------------------------------------------------------------------ R7.1: shadow caster cull in the host (no engine hook)
// Draws into the shadow atlas (square RT >= 1024, pixel shader of the shadow pass) are bounded on the CPU: box of the
// positions in the static VB (CPU copy, R6 / kept when shadow_cull is on), decoded like the VS does (v0 * cVtxElemScale +
// cVtxElemOffset), through cWorldMat and cViewProjMat (registers from vs_regs.tsv, make_vs_regs.ps1). A caster whose box
// lies outside the cascade viewport, or covers fewer than N texels, is not drawn. Skinned (indexed) shaders are never culled.
struct VsRegs { int world = -1, vp = -1, scale = -1, offset = -1; bool skinned = false; bool moved = false; float pad = 0.f; };
static std::unordered_map<std::string, VsRegs> g_vsRegs;
// DX11 09/12: vertex shaders that move the mesh with the camera (asm: "add rN.xz, rN, c6" = cWorldSpaceEyePos after
// cWorldMat): fogsurface* (fog sheet follows the eye, y = eye.y - 3800), oceanshadow_vsampler4*, skybox*. Their box is
// not cWorldMat * mesh box, so they are never bounded (scene cull counted 216-401 false near/far culls of fogsurface3T3).
static bool camRelativeVs(const std::string& n) {
    for (const char* p : {"fogsurface", "oceanshadow_vsampler", "skybox"}) if (!n.compare(0, strlen(p), p)) return true;
    return false;
}
// review B1 09/12: VS whose clip position is NOT "VB position * cWorldMat * cViewProjMat" (MOD\migrate\shfx\out\sm5), so the
// VB box does not bound what is drawn. moved = never culled (billboards expanded in the VS, eye-relative sky / fog, wind,
// custom paths). pad = the VS moves a vertex by at most this much (units of the decoded position): grow the box. The pass
// filter of scull alone is not enough: fogsurface and bush are "world", and reflection passes keep sky / cloud / particle.
static void vsRegsMoves(const std::string& name, VsRegs& r) {
    static const char* kMoved[] = {"bush", "fogsurface", "skybox", "cloud", "shadow_static_cloud", "particle", "ocean", "rain", "lightning", "3dlightning",
                                   "thunder", "traceline", "beam", "rope", "airfield", "mapmodel", "map_textured", "watertracer", "waterspray", "waterflowdist", "seaweed", "coral"};
    static const struct { const char* prefix; float pad; } kPad[] = {{"foliage", 0.2f}, {"pimpdecal", 0.1f}, {"shipwindow", 0.3f}, {"shipnumber", 2.f}, {"waterflow", 2.f}, {"shore", 5.f}};
    for (const char* m : kMoved) if (name.rfind(m, 0) == 0) r.moved = true;
    for (const auto& p : kPad) if (name.rfind(p.prefix, 0) == 0) r.pad = p.pad;
}
struct BoxCache { float mn[4], mx[4]; bool ok; };
static std::unordered_map<uint64_t, BoxCache> g_boxes;
static uint64_t g_shadowCulled, g_shadowTested;
static void loadVsRegs(decltype(g_vsRegs)& regs=g_vsRegs) {
    std::ifstream f(g_analysis / "shaders_bin" / "vs_regs.tsv"); std::string line; int n = 0;
    while (std::getline(f, line)) {
        std::istringstream s(line); std::string name; VsRegs r;
        if (!(s >> name >> r.world >> r.vp >> r.scale >> r.offset)) continue;
        r.skinned = name.find("indexed") != std::string::npos || name.find("skined") != std::string::npos;
        vsRegsMoves(name, r);
        regs[name] = r; n++;
    }
    Log("R7.1: vs_regs %d vertex shaders%s", n, n ? "" : " (vs_regs.tsv missing: run make_vs_regs.ps1; shadow cull off)");
}
// wakebuf v2 (bsp_r4host_wake.inl bufRun): cViewProjMat of the sea draw's VS (vs_regs.tsv; ocean_vertexsampler*: c15..c18), rows as
// cornerClip reads them; nullptr = unknown (the wake buffer is then filled without the view cull)
static const float* oceanViewProj() {
    static bool tried = false; if (g_vsRegs.empty() && !tried) { tried = true; loadVsRegs(); }
    auto vs = g_shaders.find(curVS); if (vs == g_shaders.end()) return nullptr;
    auto rg = g_vsRegs.find(vs->second.name); if (rg == g_vsRegs.end() || rg->second.vp < 0 || rg->second.vp > 252) return nullptr;
    return VSC[rg->second.vp];
}

// ------------------------------------------------------------------ P-b: batched buffer uploads
// The game sends ~440 buffer uploads per frame (2.2 MB, avg 5 KB; mostly its 16 MB dynamic VB). One UpdateSubresource each
// cost ~3 us of host CPU (Zuiryu: 1.85 ms/frame). Instead: memcpy into one DYNAMIC staging ring that stays mapped while
// uploads arrive back to back, then before the next GPU-using command Unmap and issue the copies in order (GPU timeline
// order is the same as before). Large uploads (> 256 KB) still go through UpdateSubresource. --v up_batch=0 turns it off.
static ComPtr<ID3D11Buffer> g_upRing; static uint8_t* g_upMap; static uint32_t g_upPos;
struct PendingCopy { ID3D11Buffer* dst; uint32_t dstOff, srcOff, bytes; };
static std::vector<PendingCopy> g_upPending; static uint64_t g_upBatched;
static constexpr uint32_t kUpRing = 8u << 20, kUpMaxBatch = 256u << 10;
static void upFlush() {
    if (!g_upMap) return;
    ctx->Unmap(g_upRing.Get(), 0); g_upMap = nullptr;
    for (const PendingCopy& c : g_upPending) { D3D11_BOX box{c.srcOff, 0, 0, c.srcOff + c.bytes, 1, 1}; ctx->CopySubresourceRegion(c.dst, 0, c.dstOff, 0, 0, g_upRing.Get(), 0, &box); }
    g_upPending.clear();
}
static bool upBatch(ID3D11Buffer* dst, uint32_t off, const uint8_t* data, uint32_t bytes) {
    if (!g_upBatch || bytes == 0 || bytes > kUpMaxBatch) return false;
    if (!g_upRing) { D3D11_BUFFER_DESC d{kUpRing, D3D11_USAGE_DYNAMIC, D3D11_BIND_VERTEX_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0}; if (FAILED(dev->CreateBuffer(&d, nullptr, &g_upRing))) { g_upBatch = false; return false; } g_upPos = kUpRing; }
    if (g_upMap && !g_upPending.empty()) {   // the game fills its dynamic VB front to back: extend the previous copy when contiguous
        PendingCopy& l = g_upPending.back();
        if (l.dst == dst && l.dstOff + l.bytes == off && l.srcOff + l.bytes == g_upPos && g_upPos + bytes <= kUpRing) {
            memcpy(g_upMap + g_upPos, data, bytes); l.bytes += bytes; g_upPos += bytes; g_upBatched++; return true;
        }
    }
    const uint32_t at = (g_upPos + 15) & ~15u;
    D3D11_MAP m = D3D11_MAP_WRITE_NO_OVERWRITE; uint32_t pos = at;
    if (at + bytes > kUpRing) { upFlush(); m = D3D11_MAP_WRITE_DISCARD; pos = 0; }   // wrap: earlier copies are queued, the driver renames
    if (!g_upMap || m == D3D11_MAP_WRITE_DISCARD) {
        if (g_upMap) upFlush();
        D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(g_upRing.Get(), 0, m, 0, &ms))) return false;
        g_upMap = static_cast<uint8_t*>(ms.pData);
    }
    memcpy(g_upMap + pos, data, bytes); g_upPending.push_back({dst, off, pos, bytes}); g_upPos = pos + bytes; g_upBatched++;
    return true;
}

// R7.1 decode of one position component set (D3D9 declaration types; missing components default to 0,0,0,1)
static bool decodePos(uint32_t type, const uint8_t* p, float o[4]) {
    o[0] = o[1] = o[2] = 0; o[3] = 1;
    switch (type) {
    case D3DDECLTYPE_FLOAT1: memcpy(o, p, 4); return true; case D3DDECLTYPE_FLOAT2: memcpy(o, p, 8); return true;
    case D3DDECLTYPE_FLOAT3: memcpy(o, p, 12); return true; case D3DDECLTYPE_FLOAT4: memcpy(o, p, 16); return true;
    case D3DDECLTYPE_SHORT2: { const int16_t* s = (const int16_t*)p; o[0] = s[0]; o[1] = s[1]; return true; }
    case D3DDECLTYPE_SHORT4: { const int16_t* s = (const int16_t*)p; for (int i = 0; i < 4; i++) o[i] = s[i]; return true; }
    case D3DDECLTYPE_SHORT2N: { const int16_t* s = (const int16_t*)p; o[0] = s[0] / 32767.f; o[1] = s[1] / 32767.f; return true; }
    case D3DDECLTYPE_SHORT4N: { const int16_t* s = (const int16_t*)p; for (int i = 0; i < 4; i++) o[i] = s[i] / 32767.f; return true; }
    case D3DDECLTYPE_UBYTE4: for (int i = 0; i < 4; i++) o[i] = p[i]; return true;
    case D3DDECLTYPE_UBYTE4N: for (int i = 0; i < 4; i++) o[i] = p[i] / 255.f; return true;
    case D3DDECLTYPE_FLOAT16_2: { const uint16_t* h = (const uint16_t*)p; o[0] = half2f(h[0]); o[1] = half2f(h[1]); return true; }
    case D3DDECLTYPE_FLOAT16_4: { const uint16_t* h = (const uint16_t*)p; for (int i = 0; i < 4; i++) o[i] = half2f(h[i]); return true; }
    default: return false;
    }
}
// a draw into the square shadow atlas with a shadow-pass PS (debug shadow_off / shadow_bias)
static bool isShadowAtlasDraw() {
    SurfRef sr; Res* rt = surfRes(RT[0], &sr);
    if (!rt || rt->w != rt->h || rt->w < 1024 || rt->w == g_scaleRefW) return false;
    auto ps = g_shaders.find(curPS); return ps != g_shaders.end() && ps->second.pass == P_SHADOW;
}
// box of the positions a DrawIndexed reads from the static VB (CPU copy), decoded like the VS does (v0 * cVtxElemScale +
// cVtxElemOffset); false when it cannot be bounded (no declaration / position, instanced stream, no CPU copy).
// bytes decodePos reads for a position element (review B1: a fixed 16 dropped the last vertices of a buffer from the box)
static uint32_t posBytes(uint32_t type) {
    switch (type) {
    case D3DDECLTYPE_FLOAT1: case D3DDECLTYPE_SHORT2: case D3DDECLTYPE_SHORT2N: case D3DDECLTYPE_UBYTE4: case D3DDECLTYPE_UBYTE4N: case D3DDECLTYPE_FLOAT16_2: return 4;
    case D3DDECLTYPE_FLOAT2: case D3DDECLTYPE_SHORT4: case D3DDECLTYPE_SHORT4N: case D3DDECLTYPE_FLOAT16_4: return 8;
    case D3DDECLTYPE_FLOAT3: return 12;
    default: return 16;
    }
}
// per vertex shader (L's review): (a) first draw with ANY non-finite register, stale ones included; (b) first draw whose OWN
// view-projection / world rows are not finite, logged even after (a); (c) nanWatchReport: a scene shader (known view-projection)
// that stopped drawing for 30 frames, with its last frame and the eye then. A NaN camera makes the ENGINE cull everything, so
// "no shader had a NaN view" does not clear the camera: look at the eye just before the scene draws stop.
struct NanSeen { uint64_t draws = 0; uint32_t lastFrame = 0, vp = 0; float eye[3] = {}; bool any = false, own = false, stopped = false; };
static std::unordered_map<std::string, NanSeen> g_nanSeen; static int g_nanLines;
static bool nanLine() { if (++g_nanLines <= g_nanWatch) return true; if (g_nanLines == g_nanWatch + 1) Log("nan watch: line limit %d reached", g_nanWatch); return false; }
static bool nanRow(uint32_t r) { for (int i = 0; i < 4; i++) if (!std::isfinite(VSC[r & 255][i])) return true; return false; }
// (d) camera trace (L 12/12: compare the first intro frames, the short burst of full scene and just after it). MAIN VIEW only: by the
// pixel shader class and a viewport of the back buffer size (shadow / reflection maps have their own camera); rt0 is in the line. Per frame: the view-projection of the first
// world / underwater draw (else the first ocean draw) with known registers, the eye c6 (can be stale) and the eye solved from the
// view-projection itself (x = y = w = 0), and the number of world + underwater draws. Logged: the first 8 scene frames, 5 frames before ..
// 5 after each crossing of 50 draws, and where frames without any world draw in the main view start and end.
struct CamFrame { uint32_t frame = ~0u, scene = 0, rt = 0; int src = 0; char vs[40] = {}; float eye[3] = {}, vp[16] = {}; };
static void camLog(const char* why, const CamFrame& c) {
    static int n; if (++n > 600) { if (n == 601) Log("cam trace: line limit 600 reached"); return; }
    const float* m = c.vp;
    if (!c.src) { Log("cam trace %s: frame %u, %u world draws, no main-view world / ocean draw with known registers", why, c.frame, c.scene); return; }
    const double a[3][4] = {{m[0], m[1], m[2], -m[3]}, {m[4], m[5], m[6], -m[7]}, {m[12], m[13], m[14], -m[15]}};
    auto det = [&](int p, int q, int r) { return a[0][p] * (a[1][q] * a[2][r] - a[1][r] * a[2][q]) - a[0][q] * (a[1][p] * a[2][r] - a[1][r] * a[2][p]) + a[0][r] * (a[1][p] * a[2][q] - a[1][q] * a[2][p]); };
    const double d = det(0, 1, 2);   // 0 (orthographic) or NaN: the solved eye prints as inf / nan
    Log("cam trace %s: frame %u, %u world draws, eye from vp (%g %g %g), c6 (%g %g %g), rt0 %u, %s %s, vp (%g %g %g %g)(%g %g %g %g)(%g %g %g %g)(%g %g %g %g)", why, c.frame, c.scene, det(3, 1, 2) / d, det(0, 3, 2) / d, det(0, 1, 3) / d,
        c.eye[0], c.eye[1], c.eye[2], c.rt, c.src == 2 ? "world" : "ocean", c.vs, m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);
}
static void camTrace(const Shader& vs, const Shader& ps) {
    static CamFrame cur, past[5]; static int first = 8, after = 0; static bool full = false, seen = false, gap = false;
    if (cur.frame != g_frame) {
        if (cur.frame != ~0u) {                                        // the previous frame with draws is complete
            const bool now = cur.scene >= 50, any = cur.scene || cur.src;
            if (now != full) { for (auto& c : past) if (c.frame != ~0u) camLog("before", c); camLog(now ? "FULL" : "LOST", cur); full = now; after = 5; }
            else if (after > 0) { --after; camLog("after", cur); }
            else if (first > 0 && any) camLog("first", cur);
            if (first > 0 && any) --first;
            seen |= cur.scene > 0;
            if (seen && (cur.scene == 0) != gap) { gap = !gap; camLog(gap ? "GAP starts (no world draw)" : "GAP ends", cur); }
            for (int i = 0; i < 4; i++) past[i] = past[i + 1];
            past[4] = cur;
        }
        cur = CamFrame(); cur.frame = g_frame;
    }
    const int src = ps.pass == P_WORLD || ps.pass == P_UNDERWATER ? 2 : ps.pass == P_OCEAN ? 1 : 0;
    if (!src) return;
    if (VP.Width != (float)g_bbW || VP.Height != (float)g_bbH) return;
    if (src == 2) ++cur.scene;
    if (src <= cur.src) return;
    auto rg = g_vsRegs.find(vs.name); if (rg == g_vsRegs.end() || rg->second.vp < 0 || rg->second.vp > 252) return;
    cur.src = src; cur.rt = RT[0]; strncpy_s(cur.vs, vs.name.c_str(), _TRUNCATE); memcpy(cur.eye, VSC[6], 12); memcpy(cur.vp, VSC[rg->second.vp], 64);
}
static void nanWatchDraw(const Shader& vs, const Shader& ps) {
    camTrace(vs, ps);
    NanSeen& S = g_nanSeen[vs.name]; ++S.draws;
    auto rg = g_vsRegs.find(vs.name); const bool known = rg != g_vsRegs.end();
    auto rowsBad = [&](int b) { if (b < 0) return false; bool n = false; for (int i = 0; i < 4; i++) n |= nanRow((uint32_t)b + i); return n; };
    const bool vpBad = known && rowsBad(rg->second.vp), wBad = known && rowsBad(rg->second.world);
    if (known && rg->second.vp >= 0) {
        S.vp = 1; if (S.stopped) { S.stopped = false; if (nanLine()) Log("nan watch: vs %s draws again, frame %u, eye c6 (%g %g %g)", vs.name.c_str(), g_frame, VSC[6][0], VSC[6][1], VSC[6][2]); }
        S.lastFrame = g_frame; memcpy(S.eye, VSC[6], 12);
    }
    if ((vpBad || wBad) && !S.own) {
        S.own = true;
        if (nanLine()) Log("nan watch OWN: frame %u draw %u vs %s ps %s rt0 %u: view-projection c%d %s, world c%d %s; eye c6 (%g %g %g); %llu earlier draws of this shader", g_frame, g_frameDraws, vs.name.c_str(), ps.name.c_str(), RT[0],
            rg->second.vp, vpBad ? "NaN" : "ok", rg->second.world, wBad ? "NaN" : "ok", VSC[6][0], VSC[6][1], VSC[6][2], (unsigned long long)(S.draws - 1));
    }
    if (S.any) return;
    const uint32_t top = std::min<uint32_t>(g_vscTop, 256);
    uint32_t first = 0; while (first < top && !nanRow(first)) ++first;
    if (first == top) return;
    S.any = true; if (!nanLine()) return;
    std::string k; for (uint32_t r = first; r < top && k.size() < 160; r++) if (nanRow(r)) { uint32_t e = r; while (e + 1 < top && nanRow(e + 1)) ++e; k += " c" + std::to_string(r) + (e > r ? "-" + std::to_string(e) : ""); r = e; }
    Log("nan watch any: frame %u draw %u vs %s ps %s rt0 %u: not finite%s (may be stale); own registers %s; eye c6 (%g %g %g); %llu earlier draws were finite", g_frame, g_frameDraws, vs.name.c_str(), ps.name.c_str(), RT[0],
        k.c_str(), !known ? "unknown" : vpBad || wBad ? "NaN, see OWN" : "ok", VSC[6][0], VSC[6][1], VSC[6][2], (unsigned long long)(S.draws - 1));
}
static void nanWatchReport() {   // every 10 s with the frame line
    for (auto& [n, S] : g_nanSeen) if (S.vp && !S.stopped && g_frame > S.lastFrame + 30) {
        S.stopped = true;
        if (nanLine()) Log("nan watch STOPPED: vs %s last drew in frame %u (now %u), %llu draws, eye c6 then (%g %g %g)", n.c_str(), S.lastFrame, g_frame, (unsigned long long)S.draws, S.eye[0], S.eye[1], S.eye[2]);
    }
    Log("nan watch: frame %u, eye c6 now (%g %g %g), %d lines", g_frame, VSC[6][0], VSC[6][1], VSC[6][2], g_nanLines);
}
static bool drawBox(const DrawIdxRec& d, const VsRegs& R, float lo[4], float hi[4], decltype(g_boxes)& cache=g_boxes) {
    auto dc = g_decls.find(curDecl); if (!curDecl || dc == g_decls.end()) return false;
    const D3DVERTEXELEMENT9* pe = nullptr; for (auto& e : dc->second) if (e.Usage == D3DDECLUSAGE_POSITION && e.UsageIndex == 0) { pe = &e; break; }
    if (!pe || pe->Stream >= 16 || (FREQ[pe->Stream] & 0xC0000000u)) return false;       // instanced streams: no
    Res* vb = res(STREAM[pe->Stream].id); if (!vb || vb->cpu.empty() || !STREAM[pe->Stream].stride) return false;
    const uint32_t stride = STREAM[pe->Stream].stride, first = (uint32_t)std::max(0, d.baseVertex + (int)d.minIndex);
    uint64_t k = fnv(&d, sizeof d); const uint32_t kk[5] = {STREAM[pe->Stream].id, STREAM[pe->Stream].off, stride, (uint32_t)pe->Offset | ((uint32_t)pe->Type << 16), vb->uploads};
    k ^= fnv(kk, sizeof kk) * 31;
    auto it = cache.find(k);
    if (it == cache.end()) {
        BoxCache b{{1e30f, 1e30f, 1e30f, 1e30f}, {-1e30f, -1e30f, -1e30f, -1e30f}, false};
        const size_t base = (size_t)STREAM[pe->Stream].off + pe->Offset;
        for (uint32_t i = 0; i < d.numVertices; i++) {
            const size_t at = base + (size_t)(first + i) * stride; if (at + posBytes(pe->Type) > vb->cpu.size()) break;
            float v[4]; if (!decodePos(pe->Type, vb->cpu.data() + at, v)) break;
            for (int c = 0; c < 4; c++) { b.mn[c] = std::min(b.mn[c], v[c]); b.mx[c] = std::max(b.mx[c], v[c]); }
            b.ok = &cache==&g_boxes || i+1==d.numVertices;
        }
        if (cache.size() > 200000) cache.clear();
        it = cache.emplace(k, b).first;
    }
    if (!it->second.ok) return false;
    for (int c = 0; c < 4; c++) {   // v0 * scale + offset, per component
        const float s = R.scale >= 0 ? VSC[R.scale][c] : 1.f, o = R.offset >= 0 ? VSC[R.offset][c] : 0.f;
        const float a = it->second.mn[c] * s + o, b2 = it->second.mx[c] * s + o; lo[c] = std::min(a, b2); hi[c] = std::max(a, b2);
        if (c < 3) { lo[c] -= R.pad; hi[c] += R.pad; }
    }
    return true;
}
// clip-space position of box corner `corner` (bit 0 x, bit 1 y, bit 2 z) through cWorldMat (if any) and cViewProjMat
static void cornerClip(const VsRegs& R, const float lo[4], const float hi[4], int corner, float c4[4]) {
    const float p[4] = {corner & 1 ? hi[0] : lo[0], corner & 2 ? hi[1] : lo[1], corner & 4 ? hi[2] : lo[2], 0.5f * (lo[3] + hi[3])};
    float w[4]; for (int i = 0; i < 4; i++) w[i] = R.world >= 0 ? p[0] * VSC[R.world + i][0] + p[1] * VSC[R.world + i][1] + p[2] * VSC[R.world + i][2] + p[3] * VSC[R.world + i][3] : p[i];
    for (int i = 0; i < 4; i++) c4[i] = w[0] * VSC[R.vp + i][0] + w[1] * VSC[R.vp + i][1] + w[2] * VSC[R.vp + i][2] + w[3] * VSC[R.vp + i][3];
}
// true = do not draw (caster outside the cascade or smaller than g_v.shadowMinPx texels)
static bool shadowCullDraw(const DrawIdxRec& d) {
    if (!isShadowAtlasDraw()) return false;                                               // the shadow atlas only
    auto vs = g_shaders.find(curVS); if (vs == g_shaders.end()) return false;
    auto rg = g_vsRegs.find(vs->second.name); if (rg == g_vsRegs.end() || rg->second.skinned || rg->second.moved || rg->second.vp < 0 || camRelativeVs(vs->second.name)) return false;
    const VsRegs& R = rg->second;
    float lo[4], hi[4]; if (!drawBox(d, R, lo, hi)) return false;
    g_shadowTested++;
    float nx0 = 1e30f, nx1 = -1e30f, ny0 = 1e30f, ny1 = -1e30f;
    for (int corner = 0; corner < 8; corner++) {
        float c4[4]; cornerClip(R, lo, hi, corner, c4);
        if (c4[3] <= 1e-6f) return false;   // behind a perspective eye: keep (shadow cascades are orthographic)
        const float x = c4[0] / c4[3], y = c4[1] / c4[3];
        nx0 = std::min(nx0, x); nx1 = std::max(nx1, x); ny0 = std::min(ny0, y); ny1 = std::max(ny1, y);
    }
    if (nx1 < -1.f || nx0 > 1.f || ny1 < -1.f || ny0 > 1.f) return true;             // outside this cascade's viewport
    const float px = std::max((nx1 - nx0) * 0.5f * VP.Width, (ny1 - ny0) * 0.5f * VP.Height);
    return px < g_v.shadowMinPx;                                                         // sub-texel caster
}

// ------------------------------------------------------------------ B1 R7.3/R7.4: scene cull (scull) of engine draws
// Every D3D9 DrawIndexed that is paired with an engine record (EOP_DRAW from the DLL, or SD_ENGINE of a SOP_DRAW) is bounded
// like R7.1 does (static VB box -> cWorldMat -> cViewProjMat) and tested against the current target: all 8 corners outside one
// clip plane (x/y with a 2 pixel guard, z < 0, z > w) = frustum / near-far; smaller than scene_cull_px pixels (shadow atlas:
// scene_cull_shadow_px texels) = size; nearest corner farther than scene_cull_dist (perspective w) = distance. Draws that
// cannot be bounded (skinned VS, instanced / dynamic VB, no vs_regs entry, post / HUD / particle / sky / ocean pass) are drawn.
// scene_cull=1 (shadow): everything is drawn; a would-be-culled draw is wrapped in an occlusion query and a culled draw that
// still passed depth / stencil for >= 1 sample is a "false cull" (per reason and per VS, logged). scene_cull=2: not drawn.
namespace scull {
enum Why : uint8_t { W_NONE, W_FRUSTUM, W_NEARFAR, W_DIST, W_SIZE, W_COUNT };
static const char* kWhy[W_COUNT] = {"-", "frustum", "near/far", "distance", "size"};
static bool g_paired;   // the current D3D9 draw has an equal engine record (r7h::onD3d)
static uint64_t g_seen, g_tested, g_culled[W_COUNT], g_cullPrims[W_COUNT], g_falseN[W_COUNT], g_falseSamples[W_COUNT], g_queried, g_noQuery, g_shadowSeen, g_shadowCulled;
struct Pending { ID3D11Query* q; uint8_t why; std::string vs; };
static std::vector<ComPtr<ID3D11Query>> g_pool; static std::vector<ID3D11Query*> g_free;
static std::vector<Pending> g_cur; static std::deque<std::vector<Pending>> g_frames;
static std::map<std::string, std::pair<uint64_t, uint64_t>> g_falseByVs, g_sizeByVs;   // VS -> (false culls, samples); size: sub-pixel threshold, lossy by design
static constexpr uint32_t kMaxQueriesPerFrame = 16384;
static std::string g_lastVs;

static float g_px;
static Why test(const DrawIdxRec& d) {
    g_seen++;
    auto ps = g_shaders.find(curPS); if (ps == g_shaders.end()) return W_NONE;
    const uint8_t pass = ps->second.pass;
    if (pass == P_POST || pass == P_HUD || pass == P_CLEAR || pass == P_PRESENT || pass == P_PARTICLE || pass == P_SKY || pass == P_OCEAN) return W_NONE;
    for (int s = 0; s < 16; s++) if (FREQ[s] & 0xC0000000u) return W_NONE;               // hardware instancing: per-instance transforms
    auto vs = g_shaders.find(curVS); if (vs == g_shaders.end()) return W_NONE;
    auto rg = g_vsRegs.find(vs->second.name); if (rg == g_vsRegs.end() || rg->second.skinned || rg->second.moved || rg->second.vp < 0 || camRelativeVs(vs->second.name)) return W_NONE;
    const VsRegs& R = rg->second;
    float lo[4], hi[4]; if (!drawBox(d, R, lo, hi)) return W_NONE;
    g_tested++;
    const bool shadow = isShadowAtlasDraw(); g_shadowSeen += shadow;
    const float gx = 1.f + 4.f / std::max(1.f, VP.Width), gy = 1.f + 4.f / std::max(1.f, VP.Height);   // 2 pixel guard band
    int outL = 0, outR = 0, outB = 0, outT = 0, outN = 0, outF = 0; bool front = true; float minW = 1e30f, maxW = -1e30f;
    float nx0 = 1e30f, nx1 = -1e30f, ny0 = 1e30f, ny1 = -1e30f;
    for (int corner = 0; corner < 8; corner++) {
        float c[4]; cornerClip(R, lo, hi, corner, c);
        const float aw = std::fabs(c[3]);
        outL += c[0] < -gx * aw; outR += c[0] > gx * aw; outB += c[1] < -gy * aw; outT += c[1] > gy * aw;
        outN += c[2] < -1e-5f * aw; outF += c[2] > c[3] * (1.f + 1e-5f) && c[3] > 0;
        if (!(c[3] > 1e-6f)) { front = false; continue; }   // also NaN
        minW = std::min(minW, c[3]); maxW = std::max(maxW, c[3]);
        const float x = c[0] / c[3], y = c[1] / c[3];
        nx0 = std::min(nx0, x); nx1 = std::max(nx1, x); ny0 = std::min(ny0, y); ny1 = std::max(ny1, y);
    }
    // x/y planes are only exact for corners in front of the eye (w > 0); behind it the signs flip, so require front
    if (front && (outL == 8 || outR == 8 || outB == 8 || outT == 8)) return W_FRUSTUM;
    if (outN == 8 || outF == 8) return W_NEARFAR;
    if (!front) return W_NONE;
    const bool persp = maxW - minW > 1e-4f * maxW || std::fabs(minW - 1.f) > 1e-4f;
    if (!shadow && persp && g_v.sceneCullDist > 0 && minW > g_v.sceneCullDist) return W_DIST;
    const float minPx = shadow ? g_v.sceneCullShadowPx : g_v.sceneCullPx;
    if (minPx > 0) {
        const float px = std::max((std::min(nx1, 1.f) - std::max(nx0, -1.f)) * 0.5f * VP.Width, (std::min(ny1, 1.f) - std::max(ny0, -1.f)) * 0.5f * VP.Height);
        g_px = px; if (px < minPx) return W_SIZE;
    }
    return W_NONE;
}
// [v] cull_stat=1: how large the draws of each kind of target are (size of the box in pixels / texels), written at the end
static std::map<std::string, std::array<uint64_t, 10>> g_sizes;
static void stat(const DrawIdxRec& d) {
    const float a = g_v.sceneCullPx, b = g_v.sceneCullShadowPx; g_v.sceneCullPx = g_v.sceneCullShadowPx = 1e-9f; g_px = -1; const Why w = test(d); g_v.sceneCullPx = a; g_v.sceneCullShadowPx = b;
    char k[80]; auto ps = g_shaders.find(curPS); sprintf_s(k, "pass %d %.0fx%.0f at %.0f,%.0f", ps == g_shaders.end() ? -1 : ps->second.pass, VP.Width, VP.Height, VP.TopLeftX, VP.TopLeftY); auto& n = g_sizes[k];
    ++n[w == W_FRUSTUM || w == W_NEARFAR ? 1 : g_px < 0 ? 0 : g_px < 0.5f ? 2 : g_px < 1 ? 3 : g_px < 1.5f ? 4 : g_px < 2 ? 5 : g_px < 3 ? 6 : g_px < 4 ? 7 : g_px < 8 ? 8 : 9];
}
static void statReport() { if (g_v.cullStat) for (auto& [k, n] : g_sizes) { uint64_t all = 0; for (auto v : n) all += v; const double f = std::max(1u, g_frame); if (all / f > 5) Log("size of draws, %s: %.0f a frame | unknown %.0f outside %.0f | <0.5 %.0f <1 %.0f <1.5 %.0f <2 %.0f <3 %.0f <4 %.0f <8 %.0f more %.0f", k.c_str(), all / f, n[0] / f, n[1] / f, n[2] / f, n[3] / f, n[4] / f, n[5] / f, n[6] / f, n[7] / f, n[8] / f, n[9] / f); } }
static void counted(Why w, const DrawIdxRec& d) { g_culled[w]++; g_cullPrims[w] += d.primCount; g_shadowCulled += isShadowAtlasDraw(); }
// shadow mode: open an occlusion query around the draw that would have been culled (nullptr = over the per-frame limit)
static ID3D11Query* begin(Why w) {
    if (g_cur.size() >= kMaxQueriesPerFrame) { g_noQuery++; return nullptr; }
    if (g_free.empty()) {
        D3D11_QUERY_DESC qd{D3D11_QUERY_OCCLUSION, 0}; ComPtr<ID3D11Query> q;
        if (FAILED(dev->CreateQuery(&qd, &q))) { g_noQuery++; return nullptr; }
        g_pool.push_back(q); g_free.push_back(q.Get());
    }
    ID3D11Query* q = g_free.back(); g_free.pop_back();
    auto vs = g_shaders.find(curVS);
    g_cur.push_back({q, (uint8_t)w, vs != g_shaders.end() ? vs->second.name : std::string("?")});
    ctx->Begin(q); g_queried++;
    return q;
}
static void end(ID3D11Query* q) { ctx->End(q); }
static void resolve(std::vector<Pending>& v) {
    for (Pending& p : v) {
        UINT64 n = 0; HRESULT hr;
        while ((hr = ctx->GetData(p.q, &n, sizeof n, 0)) == S_FALSE) YieldProcessor();
        if (hr == S_OK && n) { g_falseN[p.why]++; g_falseSamples[p.why] += n; auto& e = (p.why == W_SIZE ? g_sizeByVs : g_falseByVs)[p.vs]; e.first++; e.second += n; }
        g_free.push_back(p.q);
    }
    v.clear();
}
// at OP_FRAME_END: queries are read two frames later (no stall on the frame just submitted); flush = all of them
static void frameEnd(bool flush) {
    if (!g_cur.empty() || flush) { g_frames.push_back(std::move(g_cur)); g_cur.clear(); }
    while (!g_frames.empty() && (flush || g_frames.size() > 2)) { resolve(g_frames.front()); g_frames.pop_front(); }
}
static void summary() {
    if (!g_v.sceneCull || !g_seen) return;
    uint64_t all = 0, allP = 0; std::string s;
    for (int w = 1; w < W_COUNT; w++) { all += g_culled[w]; allP += g_cullPrims[w]; if (g_culled[w]) { char b[160]; sprintf_s(b, "  %s %llu (%llu prims)", kWhy[w], g_culled[w], g_cullPrims[w]); s += b; } }
    Log("scene cull %s: %llu engine draws, %llu bounded, %llu %s (%.1f%% of engine draws; shadow atlas %llu of %llu):%s", g_v.sceneCull == 2 ? "replace" : "shadow",
        g_seen, g_tested, all, g_v.sceneCull == 2 ? "not drawn" : "would be culled", 100.0 * all / g_seen, g_shadowCulled, g_shadowSeen, s.c_str());
    if (g_v.sceneCull == 1) {
        std::string f; for (int w = 1; w < W_COUNT; w++) if (g_culled[w]) { char b[160]; sprintf_s(b, "  %s %llu/%llu (%llu samples)", kWhy[w], g_falseN[w], g_culled[w], g_falseSamples[w]); f += b; }
        Log("scene cull shadow: false culls (culled draw with >= 1 visible sample) per reason:%s; %llu queries, %llu draws over the query limit", f.c_str(), g_queried, g_noQuery);
        std::vector<std::pair<uint64_t, std::string>> t; for (auto& [n, e] : g_falseByVs) t.push_back({e.first, n});
        std::sort(t.rbegin(), t.rend());
        for (size_t i = 0; i < t.size() && i < 8; i++) Log("  false culls VS %-40s %llu draws, %llu samples", t[i].second.c_str(), t[i].first, g_falseByVs[t[i].second].second);
        t.clear(); for (auto& [n, e] : g_sizeByVs) t.push_back({e.first, n}); std::sort(t.rbegin(), t.rend());
        for (size_t i = 0; i < t.size() && i < 4; i++) Log("  size culls with samples (below the px threshold, lossy by design) VS %-32s %llu draws, %llu samples (%.2f per draw)",
                                                     t[i].second.c_str(), t[i].first, g_sizeByVs[t[i].second].second, (double)g_sizeByVs[t[i].second].second / t[i].first);
    }
}
}  // namespace scull

// ------------------------------------------------------------------ command dispatch
// both starts of the renderer (exe and lib), after hostInitDevice: the caps, and the word the Video menu reads
static void msaaStart() {
    g_msaaCap = std::max(1u, (uint32_t)H->msaaMax); g_msaaMax = std::min(g_msaaCap, bsp::msaa::menuSamples(msaaAsk(0)));
    if (g_v.msaa) Log("V: MSAA capped at x%u", g_msaaMax);
    H->reserved[bsp::msaa::kCapsIndex] = bsp::msaa::capsWord(msaaCard, 0);
    Log("AA: the card has%s%s%s for the scene (colour, HDR and depth)", msaaCard(2) ? " 2x" : "", msaaCard(4) ? " 4x" : "", msaaCard(8) ? " 8x" : msaaCard(2) ? "" : " no MSAA");
}
// after a reset: what the scene really has against what the menu says (one line per change; read by linux/boot/aa_fly.sh and people)
static void msaaReport(uint32_t gameType, uint32_t used) {
    const bsp::msaa::Ask a = msaaAsk(gameType); const std::string why = bsp::msaa::whyNot(a, used);
    H->reserved[bsp::msaa::kCapsIndex] = bsp::msaa::capsWord(msaaCard, used);
    Log("AA in use: x%u, menu x%u%s%s%s%s", used, bsp::msaa::menuSamples(a), g_v.aa ? " + FXAA" : "", why.empty() ? "" : " (", why.c_str(), why.empty() ? "" : ")");
}
static bool makeScreen(uint32_t fmt, uint32_t msaa, bool depth, uint32_t depthFmt) {   // the game's back buffer and depth, at the size of the finished picture (createTexture)
    for (uint32_t id : {kIdBackBuffer, kIdAutoDepth}) { g_res.erase(id); g_surf.erase(id); }
    TexRec bb{kIdBackBuffer, RT_SURF_RT, g_bbW, g_bbH, 1, 1, D3DUSAGE_RENDERTARGET, fmt ? fmt : (uint32_t)D3DFMT_X8R8G8B8, D3DPOOL_DEFAULT, msaa};
    bool ok = createTexture(kIdBackBuffer, bb); if (!ok) { bb.format = D3DFMT_X8R8G8B8; ok = createTexture(kIdBackBuffer, bb); }
    if (depth) { TexRec ds{kIdAutoDepth, RT_SURF_DS, g_bbW, g_bbH, 1, 1, D3DUSAGE_DEPTHSTENCIL, depthFmt, D3DPOOL_DEFAULT, msaa}; createTexture(kIdAutoDepth, ds); }
    return ok;
}
static void onReset(const ResetRec& r) {
    g_bbW = std::max(1u, r.bbWidth); g_bbH = std::max(1u, r.bbHeight); g_scaleRefW = g_bbW; g_scaleRefH = g_bbH;
    g_lastReset = r; g_haveReset = true; g_resGen++; makeScreen(r.bbFormat, r.msaa, r.autoDepth != 0, r.autoDepthFormat);
    g_proxyDS.clear();
    resetState(r.autoDepth != 0);
    Res* rb = res(kIdBackBuffer);
    Log("reset: back buffer %ux%u fmt %u, auto depth %u fmt %u, msaa %u (host x%u)", g_bbW, g_bbH, r.bbFormat, r.autoDepth, r.autoDepthFormat, r.msaa, rb ? rb->samples : 0);
    msaaReport(r.msaa, rb ? rb->samples : 1);
}

// ------------------------------------------------------------------ trace (MIGRATE_MAP 6.10): benchmark recording
// --trace <file|auto>: the host keeps a CPU shadow of everything that defines the scene (resources and their uploads,
// buffer contents, shaders, declarations, last Reset). When a segment starts ("trace start" note = F9 in the game, or
// --trace-start <frame>), it writes a SNAPSHOT (the shadow + the complete current device state, as ordinary r4
// records) and then every record it consumes for --trace-frames frames. The file therefore replays on its own:
// through the D3D9 replayer (reference picture) and through this host (bsp_r4replay.exe feeds it a ring).
// File: "BSPT" header, then chunks [u32 rawBytes][u32 packedBytes][XPRESS_HUFF data]; raw = whole r4 records.
struct TraceHeader { uint32_t magic, version, ringVersion, headerBytes, startFrame, frames, bbW, bbH; uint64_t rawBytes, packedBytes; uint32_t reserved[4]; };
static_assert(sizeof(TraceHeader) == 64, "TraceHeader");
static bool g_traceOn, g_traceRec, g_traceStartReq; static std::string g_traceArg; static uint32_t g_traceFrames = 1800, g_traceLeft; static int64_t g_traceStartFrame = -1;
static FILE* g_tf; static std::string g_tracePath; static TraceHeader g_th;
static std::vector<uint8_t> g_tchunk;
static COMPRESSOR_HANDLE g_tcomp;
struct TexShadow { TexRec rec; std::vector<std::vector<uint8_t>> ups; };   // upload records (whole records)
static std::map<uint32_t, TexShadow> g_shTex;
struct BufShadow { BufRec rec; std::vector<uint8_t> bytes; };
static std::map<uint32_t, BufShadow> g_shBuf;
static std::map<uint32_t, std::vector<uint8_t>> g_shShader, g_shDecl;      // whole records
static std::map<uint32_t, SurfRec> g_shSurf;
static ResetRec g_shReset; static bool g_shHaveReset;
static void traceFlush() {
    if (!g_tf || g_tchunk.empty()) return;
    SIZE_T need = 0; std::vector<uint8_t> out(g_tchunk.size() + g_tchunk.size() / 8 + 4096);
    if (!Compress(g_tcomp, g_tchunk.data(), g_tchunk.size(), out.data(), out.size(), &need)) { Log("trace: compress failed %lu", GetLastError()); need = 0; }
    uint32_t hdr[2] = {(uint32_t)g_tchunk.size(), (uint32_t)need};
    if (!need) { hdr[1] = 0; fwrite(hdr, 8, 1, g_tf); fwrite(g_tchunk.data(), 1, g_tchunk.size(), g_tf); g_th.packedBytes += g_tchunk.size() + 8; }   // stored
    else { fwrite(hdr, 8, 1, g_tf); fwrite(out.data(), 1, need, g_tf); g_th.packedBytes += need + 8; }
    g_th.rawBytes += g_tchunk.size(); g_tchunk.clear();
}
static void traceAppend(const void* rec, uint32_t bytes) {
    const uint8_t* b = (const uint8_t*)rec;
    g_tchunk.insert(g_tchunk.end(), b, b + bytes);
    if (g_tchunk.size() >= (8u << 20)) traceFlush();
}
static void traceEmit(uint16_t op, const void* payload, uint32_t bytes) {
    const uint32_t size = AlignUp((uint32_t)sizeof(Rec) + bytes);
    std::vector<uint8_t> r(size, 0); Rec h{op, 0, size}; memcpy(r.data(), &h, sizeof h); if (bytes) memcpy(r.data() + sizeof h, payload, bytes);
    traceAppend(r.data(), size);
}
static void traceEmitU(uint16_t op, std::initializer_list<uint32_t> v) { traceEmit(op, v.begin(), (uint32_t)(v.size() * 4)); }
// keep the shadow current (always while --trace is given)
static void traceObserve(const Rec* rec) {
    const uint8_t* p = (const uint8_t*)(rec + 1); const uint32_t* u = (const uint32_t*)p;
    switch (rec->op) {
    case OP_RESET: g_shReset = *(const ResetRec*)p; g_shHaveReset = true; g_shTex.erase(kIdBackBuffer); g_shTex.erase(kIdAutoDepth); break;
    case OP_CREATE_TEX: { auto& t = *(const TexRec*)p; g_shTex[t.id] = TexShadow{t, {}}; } break;
    case OP_UPLOAD_TEX: {
        auto& up = *(const UploadTexRec*)p; auto it = g_shTex.find(up.res); if (it == g_shTex.end()) break;
        auto& v = it->second.ups;
        // drop older uploads of the same subresource region that this one covers completely
        const uint32_t y0 = up.firstRow, y1 = up.firstRow + up.rowCount;   // rows in block units
        v.erase(std::remove_if(v.begin(), v.end(), [&](const std::vector<uint8_t>& o) {
            auto& q = *(const UploadTexRec*)(o.data() + sizeof(Rec));
            return q.face == up.face && q.level == up.level && q.slice == up.slice && q.left >= up.left && q.right <= up.right && q.top == up.top && q.bottom == up.bottom &&
                   q.firstRow >= y0 && q.firstRow + q.rowCount <= y1;
        }), v.end());
        if (v.size() < 4096) v.emplace_back((const uint8_t*)rec, (const uint8_t*)rec + rec->size);
    } break;
    case OP_CREATE_BUF: { auto& b = *(const BufRec*)p; g_shBuf[b.id] = BufShadow{b, std::vector<uint8_t>(b.bytes)}; } break;
    case OP_UPLOAD_BUF: {
        auto& b = *(const UploadBufRec*)p; auto it = g_shBuf.find(b.id);
        if (it != g_shBuf.end() && b.offset < it->second.bytes.size()) memcpy(it->second.bytes.data() + b.offset, p + sizeof(UploadBufRec), std::min<size_t>(b.bytes, it->second.bytes.size() - b.offset));
    } break;
    case OP_CREATE_SHADER: g_shShader[((const ShaderRec*)p)->id].assign((const uint8_t*)rec, (const uint8_t*)rec + rec->size); break;
    case OP_CREATE_DECL: g_shDecl[((const DeclRec*)p)->id].assign((const uint8_t*)rec, (const uint8_t*)rec + rec->size); break;
    case OP_SURFACE: { auto& s = *(const SurfRec*)p; g_shSurf[s.surf] = s; } break;
    case OP_DESTROY: { const bool tex = g_shTex.erase(u[0]) != 0; g_shBuf.erase(u[0]); g_shShader.erase(u[0]); g_shDecl.erase(u[0]); g_shSurf.erase(u[0]);
        if (!tex) break; }   // DX11 13/12: only textures have surfaces; the scan ran for every destroyed buffer (0.2 ms each, 1-2 ms per frame)
        for (auto it = g_shSurf.begin(); it != g_shSurf.end();) it = it->second.res == u[0] ? g_shSurf.erase(it) : std::next(it); break;
    default: break;
    }
}
static void ocTraceSnapshot();
static void traceBegin() {
    if (g_traceArg == "auto" || g_traceArg.empty()) {
        SYSTEMTIME t; GetLocalTime(&t); char n[64]; sprintf_s(n, "%04d%02d%02d_%02d%02d%02d_f%u.bsptrace", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, g_frame);
        fs::path d = g_out / "r5trace"; std::error_code ec; fs::create_directories(d, ec); g_tracePath = (d / n).string();
    } else g_tracePath = g_traceArg;
    if (fopen_s(&g_tf, g_tracePath.c_str(), "wb") || !g_tf) { Log("trace: cannot create %s", g_tracePath.c_str()); g_traceOn = false; return; }
    if (!g_tcomp && !CreateCompressor(COMPRESS_ALGORITHM_XPRESS_HUFF, nullptr, &g_tcomp)) { Log("trace: no compressor %lu", GetLastError()); fclose(g_tf); g_tf = nullptr; g_traceOn = false; return; }
    g_th = {}; g_th.magic = 0x54505342; g_th.version = 1; g_th.ringVersion = kVersion; g_th.headerBytes = sizeof g_th; g_th.startFrame = g_frame; g_th.bbW = g_bbW; g_th.bbH = g_bbH;
    fwrite(&g_th, sizeof g_th, 1, g_tf);
    // ---- snapshot: objects (ids kept), then the full device state
    if (g_shHaveReset) traceEmit(OP_RESET, &g_shReset, sizeof g_shReset);
    for (auto& [id, t] : g_shTex) { if (id < kFirstId) continue; traceEmit(OP_CREATE_TEX, &t.rec, sizeof t.rec); for (auto& r : t.ups) traceAppend(r.data(), (uint32_t)r.size()); }
    for (auto& [id, s] : g_shSurf) traceEmit(OP_SURFACE, &s, sizeof s);
    for (auto& [id, b] : g_shBuf) {
        traceEmit(OP_CREATE_BUF, &b.rec, sizeof b.rec);
        for (uint32_t off = 0; off < b.bytes.size(); off += 4u << 20) {
            const uint32_t n = std::min<uint32_t>(4u << 20, (uint32_t)b.bytes.size() - off);
            std::vector<uint8_t> pl(sizeof(UploadBufRec) + n); UploadBufRec h{id, off, n, 0}; memcpy(pl.data(), &h, sizeof h); memcpy(pl.data() + sizeof h, b.bytes.data() + off, n);
            traceEmit(OP_UPLOAD_BUF, pl.data(), (uint32_t)pl.size());
        }
    }
    for (auto& [id, r] : g_shShader) traceAppend(r.data(), (uint32_t)r.size());
    for (auto& [id, r] : g_shDecl) traceAppend(r.data(), (uint32_t)r.size());
    ocTraceSnapshot();   // R9 ocean spectra
    if (!v5::g_seaRec.empty()) traceAppend(v5::g_seaRec.data(), (uint32_t)v5::g_seaRec.size());   // J3: the scene of the sea colours
    {   // host passes' own state (tools/render_replay): a replay starts from what the game had (foam histories, clocks, ship paths)
        std::vector<uint8_t> st;
        for (uint32_t kind : {(uint32_t)HOST_STATE_WAKE, (uint32_t)HOST_STATE_V5}) {
            if (kind == HOST_STATE_WAKE) wakeh::stateSave(st); else v5::stateSave(st);
            if (st.empty()) continue;
            std::vector<uint8_t> pl(4 + st.size()); memcpy(pl.data(), &kind, 4); memcpy(pl.data() + 4, st.data(), st.size()); traceEmit(OP_HOST_STATE, pl.data(), (uint32_t)pl.size());
            Log("trace: host state %u, %zu bytes", kind, st.size());
            if (kind == HOST_STATE_WAKE && g_v.oceanV5WakeLog > 0) {   // diagnosis (tools/render_replay): the foam history as raw RGBA8 768 x 768 (last bytes of the state)
                FILE* f = nullptr; const size_t tb = (size_t)wakeh::kTex * wakeh::kTex * 4;
                if (st.size() >= tb && !fopen_s(&f, (g_tracePath + ".wakefoam.raw").c_str(), "wb") && f) { fwrite(st.data() + st.size() - tb, 1, tb, f); fclose(f); Log("trace: wake foam history -> %s.wakefoam.raw (origin %d %d texels of %.0f m)", g_tracePath.c_str(), wakeh::g_ox, wakeh::g_oz, wakeh::kTexel); }
            }
        }
    }
    // only states the game set: the others keep the D3D9 defaults of the replay device (07/12: writing the host's zero
    // for MULTISAMPLEMASK made every MSAA draw of the D3D9 reference replay invisible)
    for (uint32_t i = 0; i < 256; i++) if (g_rsSet[i >> 5] & (1u << (i & 31))) traceEmitU(OP_SET_RS, {i, RS[i]});
    for (uint32_t s = 0; s < 20; s++) {
        const uint32_t smp = s < 16 ? s : D3DVERTEXTEXTURESAMPLER0 + (s - 16);
        for (uint32_t t = 1; t < 14; t++) if (g_ssSet[s] & (1u << t)) traceEmitU(OP_SET_SS, {smp, t, SS[s][t]});
        traceEmitU(OP_SET_TEX, {smp, TEX[s]});
    }
    { std::vector<uint8_t> pl(8 + 4096); uint32_t h[2] = {0, 256}; memcpy(pl.data(), h, 8); memcpy(pl.data() + 8, VSC, 4096); traceEmit(OP_SET_VSC, pl.data(), (uint32_t)pl.size());
      memcpy(pl.data() + 8, PSC, 4096); traceEmit(OP_SET_PSC, pl.data(), (uint32_t)pl.size()); }
    traceEmitU(OP_SET_VS, {curVS}); traceEmitU(OP_SET_PS, {curPS});
    if (curDecl) traceEmitU(OP_SET_DECL, {curDecl}); else traceEmitU(OP_SET_FVF, {curFVF});
    for (uint32_t s = 0; s < 16; s++) { traceEmitU(OP_SET_STREAM, {s, STREAM[s].id, STREAM[s].off, STREAM[s].stride}); traceEmitU(OP_SET_FREQ, {s, FREQ[s]}); }
    traceEmitU(OP_SET_INDICES, {curIB});
    for (uint32_t i = 0; i < 4; i++) traceEmitU(OP_SET_RT, {i, RT[i]});
    traceEmitU(OP_SET_DS, {DS});
    { uint32_t v[6] = {(uint32_t)VP.TopLeftX, (uint32_t)VP.TopLeftY, (uint32_t)VP.Width, (uint32_t)VP.Height}; memcpy(&v[4], &VP.MinDepth, 4); memcpy(&v[5], &VP.MaxDepth, 4); traceEmit(OP_VIEWPORT, v, 24); }
    { int32_t r[4] = {SCISSOR.left, SCISSOR.top, SCISSOR.right, SCISSOR.bottom}; traceEmit(OP_SCISSOR, r, 16); }
    for (uint32_t i = 0; i < 6; i++) { uint8_t pl[20]; memcpy(pl, &i, 4); memcpy(pl + 4, CLIPPLANE[i], 16); traceEmit(OP_CLIPPLANE, pl, 20); }
    traceFlush();
    g_traceRec = true; g_traceLeft = g_traceFrames; g_traceStartReq = false;
    Log("trace: recording %u frames from frame %u -> %s (snapshot %.1f MB raw, %.1f MB packed)", g_traceFrames, g_frame, g_tracePath.c_str(), g_th.rawBytes / 1048576.0, g_th.packedBytes / 1048576.0);
}
// r7_synth_check=2 (DX11 10/12): second trace, same format ("BSPT" + XPRESS_HUFF chunks of whole records), its own buffer
// and compressor; header startFrame = [v] r7_synth_check_frame0 (the original trace's start, e.g. 1762) so gopdump --frame N
// means the same frame in both files. Path: <out>\r5trace\synthcheck_f<frame0>.bsptrace.
static FILE* g_scf; static TraceHeader g_sch; static std::vector<uint8_t> g_scChunk; static COMPRESSOR_HANDLE g_scComp;
static void scFlush() {
    if (!g_scf || g_scChunk.empty()) return;
    SIZE_T need = 0; std::vector<uint8_t> out(g_scChunk.size() + g_scChunk.size() / 8 + 4096);
    if (!Compress(g_scComp, g_scChunk.data(), g_scChunk.size(), out.data(), out.size(), &need)) need = 0;
    uint32_t hdr[2] = {(uint32_t)g_scChunk.size(), (uint32_t)need}; fwrite(hdr, 8, 1, g_scf);
    if (need) { fwrite(out.data(), 1, need, g_scf); g_sch.packedBytes += need + 8; } else { fwrite(g_scChunk.data(), 1, g_scChunk.size(), g_scf); g_sch.packedBytes += g_scChunk.size() + 8; }
    g_sch.rawBytes += g_scChunk.size(); g_scChunk.clear();
}
static void scAppend(const void* rec, uint32_t bytes) {
    const uint8_t* b = (const uint8_t*)rec; g_scChunk.insert(g_scChunk.end(), b, b + bytes);
    if (((const Rec*)rec)->op == OP_FRAME_END) g_sch.frames++;
    if (g_scChunk.size() >= (8u << 20)) scFlush();
}
static void scOpen() {
    if (g_scLevel < 2 || g_scf) return;
    char n[64]; sprintf_s(n, "synthcheck_f%u.bsptrace", g_scFrame0);
    fs::path d = g_out / "r5trace"; std::error_code ec; fs::create_directories(d, ec); const std::string path = (d / n).string();
    if (fopen_s(&g_scf, path.c_str(), "wb") || !g_scf) { Log("r7g synth-check: cannot create %s", path.c_str()); g_scf = nullptr; return; }
    if (!g_scComp && !CreateCompressor(COMPRESS_ALGORITHM_XPRESS_HUFF, nullptr, &g_scComp)) { fclose(g_scf); g_scf = nullptr; return; }
    g_sch = {}; g_sch.magic = 0x54505342; g_sch.version = 1; g_sch.ringVersion = kVersion; g_sch.headerBytes = sizeof g_sch; g_sch.startFrame = g_scFrame0;
    fwrite(&g_sch, sizeof g_sch, 1, g_scf);
    r7gh::g_scOut = scAppend;
    Log("r7g synth-check: second trace -> %s", path.c_str());
}
static void scClose() {
    if (!g_scf) return;
    scFlush(); g_sch.bbW = g_bbW; g_sch.bbH = g_bbH;
    fseek(g_scf, 0, SEEK_SET); fwrite(&g_sch, sizeof g_sch, 1, g_scf); fclose(g_scf); g_scf = nullptr; r7gh::g_scOut = nullptr;
    Log("r7g synth-check: second trace done, %u frames, %.1f MB raw", g_sch.frames, g_sch.rawBytes / 1048576.0);
}
static void traceEnd() {
    if (!g_tf) return;
    traceFlush();
    g_th.frames = g_traceFrames - g_traceLeft;
    fseek(g_tf, 0, SEEK_SET); fwrite(&g_th, sizeof g_th, 1, g_tf); fclose(g_tf); g_tf = nullptr; g_traceRec = false;
    Log("trace: done, %u frames, %.1f MB raw, %.1f MB packed: %s", g_th.frames, g_th.rawBytes / 1048576.0, g_th.packedBytes / 1048576.0, g_tracePath.c_str());
}
// ---- R9/V5 ocean, step B1 (shadow; MOD\migrate\ocean\RENDER_HOST.md): the DLL sends the spectrum (0x180) once per sim
// and the Advance time (0x181) every Ocean_Update, before that frame's upload of the height texture (64x64, 7 mips,
// A16B16G16R16F). The host advances + packs with bspocean (bit-exact with 0xB95D30 / 0xB9D7B0 / 0xBA5030) and compares
// every byte with the game's OP_UPLOAD_TEX of that texture. Nothing is drawn differently; the log says how many bytes differ.
// B2 (replace) will fill the texture itself when the time record carries OCEAN_DLL_SKIPPED_UPLOAD.
namespace oc {
struct Ocean { BspoHost* h = nullptr; uint32_t gen = 0; float hs = 1.f; float ext[4] = {}; std::vector<uint8_t> specRec; bool filled = false; };
// B2 ext mailbox (ocean_ipc.h v3 OceanExtMailbox) in R4Header.reserved at offset 104 (ocean-64 proposal 08/12; L confirms the
// offset in r4_ipc.h). Seqlock, the host is the only writer: seq odd -> data -> seq even. owned = 1 once the host has packed and
// written the texture of oceanId; the DLL may then skip its upload (OCEAN_DLL_SKIPPED_UPLOAD) and max-merges ext into field+104..+110.
struct OceanExtMailbox { volatile uint32_t owned, seq, oceanId; volatile float ext[4]; };
static_assert(sizeof(OceanExtMailbox) == 28, "OceanExtMailbox");
constexpr uint32_t kMboxOffset = 104;
static_assert(kMboxOffset >= offsetof(R4Header, reserved) && kMboxOffset + sizeof(OceanExtMailbox) <= sizeof(R4Header), "mailbox inside reserved");
OceanExtMailbox* mbox() { return H ? (OceanExtMailbox*)((uint8_t*)H + kMboxOffset) : nullptr; }
void mboxWrite(uint32_t id, const float e[4], bool owned) {
    OceanExtMailbox* m = mbox(); if (!m) return;
    m->seq = m->seq + 1; MemoryBarrier(); m->oceanId = id; for (int k = 0; k < 4; k++) m->ext[k] = e[k]; MemoryBarrier(); m->seq = m->seq + 1;
    m->owned = owned ? 1u : 0u;
}
void mboxDisown() { if (OceanExtMailbox* m = mbox()) m->owned = 0; }
std::map<uint32_t, Ocean> g_oc;
std::vector<float> g_h(BSPO_GRID_FLOATS), g_d(BSPO_GRID_FLOATS);
std::vector<uint16_t> g_pack(BSPO_HOST_MIP_TEXELS * 4);
uint32_t g_expTex = 0, g_expMask = 0, g_expFrame = 0;   // texture expected this frame, mip levels not yet seen (bit per level)
uint64_t g_frames, g_levelsCmp, g_bytesCmp, g_bytesDiff, g_texDiff, g_levelsMissing, g_noSpec;
uint64_t g_filled, g_upDropped; uint32_t g_fillTex;   // B2: frames the host wrote the texture itself, game uploads of it ignored (ocean_b2 test)
double g_usAdv, g_usPack; uint32_t g_logged; DWORD g_lastLog;
uint32_t mipOff(uint32_t lv) { uint32_t o = 0; for (uint32_t k = 0; k < lv; k++) o += (64u >> k) * (64u >> k); return o; }
double usSince(LARGE_INTEGER a) { LARGE_INTEGER b, f; QueryPerformanceCounter(&b); QueryPerformanceFrequency(&f); return double(b.QuadPart - a.QuadPart) * 1e6 / double(f.QuadPart); }
// ocean64_1412 B3 stage 9 (CHUA THU): snapshot mapping made by the DLL ([ocean] snap=1|2), the host only opens it (retry every 2 s)
static_assert(BSPO_GRID_FLOATS == oceansnap::kGridFloats, "ocean snap grid size");
oceansnap::Header* g_snap = nullptr; DWORD g_snapTry = 0; bool g_snapTried = false, g_snapMissLogged = false;
// finish9_sea_1412 (CHUA THU): early worker. The DLL ([ocean] snap_early=1) posts the exact Advance time as soon as the frame's
// game clock is final; this thread computes that grid with its own BspoHost (one handle per thread) and writes a KIND_EARLY slot.
// REMOVE_OLD: only this thread writes slots (the ring thread's guessed EXACT / PREDICTED slots are gone); g_snapLock kept for clarity.
SRWLOCK g_snapLock = SRWLOCK_INIT, g_wSpecLock = SRWLOCK_INIT;
struct WSpec { BspoHost* h = nullptr; uint32_t gen = 0; };
std::map<uint32_t, WSpec> g_wSpec;   // worker copies of the spectra (under g_wSpecLock)
HANDLE g_snapEv = nullptr;
std::thread g_snapThread;
std::atomic<bool> g_snapStop{false};
std::vector<float> g_wh(BSPO_GRID_FLOATS), g_wd(BSPO_GRID_FLOATS);
uint32_t g_wRefLogged;
void snapWrite(uint32_t oceanId, uint32_t gen, uint32_t fpu, float time, uint32_t frame, uint32_t kind, const float* h, const float* d, uint32_t us) {
    AcquireSRWLockExclusive(&g_snapLock);
    oceansnap::Write(g_snap, oceanId, gen, fpu, time, frame, kind, h, d, us);
    ReleaseSRWLockExclusive(&g_snapLock);
}
void wRefuse(const char* why, const oceansnap::Req& q) {
    g_snap->reqRefused = g_snap->reqRefused + 1;
    if (g_wRefLogged < 40) { g_wRefLogged++; Log("ocean snap worker: request refused #%u (%s): ocean %u gen %u fpu %u time %.6f frame %u source %u", g_wRefLogged, why, q.oceanId, q.gen, q.fpu, (double)oceansnap::FromBits(q.timeBits), q.frame, q.source); }
}
DWORD WINAPI snapWorker(void*) {
    uint32_t rd = g_snap->reqWrite;   // requests posted before the worker started are stale
    uint32_t lastOcean = 0, lastGen = 0, lastFpu = 9, lastTime = 0;
    g_snap->reqRead = rd; g_snap->workerUp = 1;
    Log("ocean snap worker: running (early requests, event + spin)");
    while (!g_snapStop.load()) {
        if (rd == g_snap->reqWrite) {   // short spin first (the DLL usually posts 1..2 requests back to back), then sleep on the event
            bool got = false;
            for (int k = 0; k < 2000 && !got; k++) { YieldProcessor(); got = rd != g_snap->reqWrite; }
            if (!got) WaitForSingleObject(g_snapEv, 100);
            continue;
        }
        if (g_snap->reqWrite - rd > oceansnap::kReqs) rd = g_snap->reqWrite - oceansnap::kReqs;   // overrun: oldest lost
        oceansnap::Req q{};
        g_snap->reqBusy = rd + 1;
        if (!oceansnap::Take(g_snap, rd, q)) wRefuse("torn / overwritten", q);
        else if (q.oceanId == lastOcean && q.gen == lastGen && q.fpu == lastFpu && q.timeBits == lastTime) g_snap->reqDup = g_snap->reqDup + 1;
        else {
            LARGE_INTEGER q0; QueryPerformanceCounter(&q0);
            AcquireSRWLockShared(&g_wSpecLock);
            auto it = g_wSpec.find(q.oceanId);
            const bool ok = it != g_wSpec.end() && it->second.h && it->second.gen == q.gen;
            if (ok) bspo_host_advance(it->second.h, oceansnap::FromBits(q.timeBits), (int)q.fpu, g_wh.data(), g_wd.data(), nullptr);
            const bool noSpec = it == g_wSpec.end() || !it->second.h;
            ReleaseSRWLockShared(&g_wSpecLock);
            if (!ok) wRefuse(noSpec ? "no spectrum yet" : "spectrum gen differs", q);
            else {
                snapWrite(q.oceanId, q.gen, q.fpu, oceansnap::FromBits(q.timeBits), q.frame, oceansnap::KIND_EARLY, g_wh.data(), g_wd.data(), (uint32_t)usSince(q0));
                g_snap->reqDone = g_snap->reqDone + 1;
                lastOcean = q.oceanId; lastGen = q.gen; lastFpu = q.fpu; lastTime = q.timeBits;
            }
        }
        rd++; MemoryBarrier(); g_snap->reqRead = rd; g_snap->reqBusy = 0;
    }
    g_snap->workerUp = 0;
    return 0;
}
void wSpecSet(uint32_t id, uint32_t gen, const float* f) {   // ring thread: copy of the spectrum for the worker
    AcquireSRWLockExclusive(&g_wSpecLock);
    WSpec& w = g_wSpec[id];
    if (w.h) bspo_host_set_spectrum(w.h, f, f + kOceanInitFloats, f + kOceanInitFloats + kOceanCellFloats);
    else w.h = bspo_host_create(f, f + kOceanInitFloats, f + kOceanInitFloats + kOceanCellFloats);
    w.gen = gen;
    ReleaseSRWLockExclusive(&g_wSpecLock);
}
void wSpecDrop(uint32_t id) {
    AcquireSRWLockExclusive(&g_wSpecLock);
    auto it = g_wSpec.find(id); if (it != g_wSpec.end()) { if (it->second.h) bspo_host_destroy(it->second.h); g_wSpec.erase(it); }
    ReleaseSRWLockExclusive(&g_wSpecLock);
}
void snapWorkerStart() {
    char en[64]; oceansnap::EventName(en, sizeof en, H->gamePid);
    g_snapEv = OpenEventA(SYNCHRONIZE, FALSE, en);
    if (!g_snapEv) { Log("ocean snap worker: event %s not found (DLL older than v2?) - no early slots", en); return; }
    for (auto& [id, o] : g_oc)   // spectra that came before the mapping was opened
        if (o.specRec.size() >= sizeof(Rec) + sizeof(OceanSpectrumRec) + 4u * (kOceanInitFloats + 2 * kOceanCellFloats))
            wSpecSet(id, o.gen, (const float*)(o.specRec.data() + sizeof(Rec) + sizeof(OceanSpectrumRec)));
    g_snapStop.store(false);
    try {
        g_snapThread = std::thread(snapWorker, nullptr);
    } catch (const std::system_error& e) {
        Log("ocean snap worker: thread creation failed: %s", e.what());
        CloseHandle(g_snapEv);
        g_snapEv = nullptr;
        return;
    }
#ifdef _WIN32
    SetThreadPriority(g_snapThread.native_handle(), THREAD_PRIORITY_ABOVE_NORMAL);
#endif
}
// Ring and direct hosts share this owner. The event is wait-only (100 ms timeout).
void snapWorkerStop() {
    g_snapStop.store(true);
    if (g_snapThread.joinable()) g_snapThread.join();
    if (g_snapEv) { CloseHandle(g_snapEv); g_snapEv = nullptr; }
    while (!g_wSpec.empty()) wSpecDrop(g_wSpec.begin()->first);
}
void snapTry() {
    if (g_snap || !H || !H->gamePid) return;
    const DWORD now = GetTickCount();
    if (g_snapTried && now - g_snapTry < 2000) return;
    g_snapTried = true; g_snapTry = now;
    char nm[64]; oceansnap::MapName(nm, sizeof nm, H->gamePid);
    HANDLE m = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, nm);
    if (!m) { if (!g_snapMissLogged) { g_snapMissLogged = true; Log("ocean snap: mapping %s not found (DLL [ocean] snap=0?), retrying every 2 s", nm); } return; }
    void* v = MapViewOfFile(m, FILE_MAP_ALL_ACCESS, 0, 0, oceansnap::kMappingBytes);
    CloseHandle(m);   // the view keeps the section alive
    if (!v) { if (!g_snapMissLogged) { g_snapMissLogged = true; Log("ocean snap: MapViewOfFile %s failed (%lu)", nm, GetLastError()); } return; }
    g_snap = (oceansnap::Header*)v;
    if (g_snap->magic != oceansnap::kMagic || g_snap->version != oceansnap::kVersion) {   // finish9_sea_1412: the DLL makes the header (v2)
        Log("ocean snap: mapping %s has magic %08X version %u (host wants v%u) - not used", nm, g_snap->magic, g_snap->version, oceansnap::kVersion);
        UnmapViewOfFile(v); g_snap = nullptr; return; }
    oceansnap::Init(g_snap, GetCurrentProcessId());
    Log("ocean snap: mapping %s open (B3 stage 9, v%u, DLL early mode %u)", nm, oceansnap::kVersion, g_snap->dllEarly);
    snapWorkerStart();   // finish9_sea_1412
}
void summary(bool force) {
    if (!g_frames || (!force && GetTickCount() - g_lastLog < 10000)) return;
    g_lastLog = GetTickCount();
    Log("ocean B1: %llu frames, %llu mip uploads compared (%llu bytes): %llu bytes / %llu texels differ, %llu levels never uploaded, %llu times without spectrum; host advance %.1f us, pack %.1f us per frame; B2 host-filled %llu frames (game uploads ignored %llu)",
        g_frames, g_levelsCmp, g_bytesCmp, g_bytesDiff, g_texDiff, g_levelsMissing, g_noSpec, g_usAdv / g_frames, g_usPack / g_frames, g_filled, g_upDropped);
    if (g_snap) Log("ocean snap: early worker %s: %u requests posted, %u computed, %u duplicates, %u refused",   // B3 stage 9 (CHUA THU)
                    g_snap->workerUp ? "up" : "down", g_snap->reqWrite, g_snap->reqDone, g_snap->reqDup, g_snap->reqRefused);   // finish9_sea_1412
}
void op(const Rec* r) {
    const uint8_t* p = (const uint8_t*)(r + 1); const uint32_t n = r->size - (uint32_t)sizeof(Rec);
    if (r->op == OP_OCEAN_SPECTRUM && n >= sizeof(OceanSpectrumRec)) {
        auto& s = *(const OceanSpectrumRec*)p;
        snapTry();   // ocean64_1412 B3 stage 9 (CHUA THU)
        if (s.initialFloats != kOceanInitFloats || s.freqFloats != kOceanCellFloats || s.weightFloats != kOceanCellFloats ||
            n < sizeof s + 4u * (kOceanInitFloats + 2 * kOceanCellFloats)) { WARN_ONCE("ocspec", "ocean: spectrum record with unexpected layout (%u/%u/%u floats, %u bytes)", s.initialFloats, s.freqFloats, s.weightFloats, n); return; }
        const float* f = (const float*)(p + sizeof s);
        Ocean& o = g_oc[s.oceanId];
        if (o.h) bspo_host_set_spectrum(o.h, f, f + kOceanInitFloats, f + kOceanInitFloats + kOceanCellFloats);
        else o.h = bspo_host_create(f, f + kOceanInitFloats, f + kOceanInitFloats + kOceanCellFloats);
        o.gen = s.gen; o.hs = s.heightScale; o.specRec.assign((const uint8_t*)r, (const uint8_t*)r + r->size); o.filled = false; mboxDisown();   // new spectrum: not owned until packed + written
        if (g_snapThread.joinable()) wSpecSet(s.oceanId, s.gen, f);   // finish9_sea_1412: the early worker gets its own copy
        Log("ocean: spectrum of ocean %u gen %u (height scale %g, textures %u / %u)", s.oceanId, s.gen, s.heightScale, s.texRes[0], s.texRes[1]);
    } else if (r->op == OP_OCEAN_TIME && n >= sizeof(OceanTimeRec)) {
        auto& t = *(const OceanTimeRec*)p;
        snapTry();   // ocean64_1412 B3 stage 9 (CHUA THU)
        if (g_expMask) g_levelsMissing += __popcnt(g_expMask);
        g_expMask = 0;
        auto it = g_oc.find(t.oceanId); if (it == g_oc.end() || !it->second.h) { g_noSpec++; return; }
        Ocean& o = it->second;
        LARGE_INTEGER q0; QueryPerformanceCounter(&q0);
        const uint32_t fpu = ((t.cwX87 >> 8) & 3) == 0 ? 1 : 0;
        bspo_host_advance(o.h, t.time, fpu, g_h.data(), g_d.data(), nullptr);
        const double usAdv = usSince(q0);
        g_usAdv += usAdv; QueryPerformanceCounter(&q0);
        float hsT; memcpy(&hsT, (const uint8_t*)&t + 28, 4);   // ocean_ipc v3: heightScale at +28 when flag 8 (OCEAN_TIME_HAS_SCALE)
        bspo_host_pack(o.h, g_h.data(), g_d.data(), g_pack.data(), o.ext, (t.flags & 8) ? hsT : o.hs);
        g_usPack += usSince(q0);
        g_frames++; g_expFrame = t.frame;
        // B2: the host writes this frame's texture when the DLL skipped its upload (or ocean_b2 test), and once per spectrum anyway
        // so it can claim ownership (owned = 1); in that case the game's upload follows with the same bits and is still compared.
        const bool skipped = (t.flags & OCEAN_DLL_SKIPPED_UPLOAD) || g_v.oceanB2;
        if (skipped || !o.filled) {
            for (uint32_t lv = 0; lv < 7; lv++) { const uint32_t w = 64u >> lv; const UploadTexRec u{t.texRes, 0, lv, 0, 0, 0, w, w, w * 8, 0, w, 0};
                uploadTex(u, (const uint8_t*)(g_pack.data() + 4 * mipOff(lv))); }
            o.filled = true; if (skipped) g_filled++;
        }
        if (skipped) { g_fillTex = t.texRes; g_expMask = 0; } else { g_fillTex = 0; g_expTex = t.texRes; g_expMask = 0x7F; }
        mboxWrite(t.oceanId, o.ext, o.filled);
        summary(false);
    } else if (r->op == OP_OCEAN_DROP && n >= sizeof(OceanDropRec)) {
        auto it = g_oc.find(((const OceanDropRec*)p)->oceanId);
        if (it != g_oc.end()) { if (it->second.h) bspo_host_destroy(it->second.h); g_oc.erase(it); }
        if (g_snapThread.joinable()) wSpecDrop(((const OceanDropRec*)p)->oceanId);   // finish9_sea_1412
        mboxDisown();
        g_expMask = 0;
    }
}
// called for every OP_UPLOAD_TEX: compares the rows with the packed texels when it is this frame's ocean texture
void checkUpload(const UploadTexRec& up, const uint8_t* rows) {
    if (!g_expMask || up.res != g_expTex || up.level > 6) return;
    const uint32_t w = 64u >> up.level;
    if (up.rowBytes != w * 8 || up.left != 0 || up.right != w) { WARN_ONCE("ocrows", "ocean: upload of level %u is %u..%u x rows of %u bytes (expected full rows of %u)", up.level, up.left, up.right, up.rowBytes, w * 8); return; }
    const uint16_t* exp = g_pack.data() + 4 * mipOff(up.level);
    for (uint32_t i = 0; i < up.rowCount; i++) {
        const uint32_t y = up.firstRow + i; if (y >= w) break;
        const uint16_t* got = (const uint16_t*)(rows + (size_t)i * up.rowBytes); const uint16_t* e = exp + 4 * (size_t)y * w;
        g_bytesCmp += up.rowBytes;
        if (!memcmp(got, e, up.rowBytes)) continue;
        for (uint32_t x = 0; x < w; x++) {
            if (!memcmp(got + 4 * x, e + 4 * x, 8)) continue;
            g_texDiff++; for (int c = 0; c < 4; c++) g_bytesDiff += (got[4 * x + c] != e[4 * x + c]) * 2;
            if (g_logged < 12) { g_logged++; Log("ocean B1: frame %u level %u texel %u,%u game %04X %04X %04X %04X host %04X %04X %04X %04X", g_expFrame, up.level, x, y,
                got[4 * x], got[4 * x + 1], got[4 * x + 2], got[4 * x + 3], e[4 * x], e[4 * x + 1], e[4 * x + 2], e[4 * x + 3]); }
        }
    }
    if (up.firstRow + up.rowCount >= w) { g_expMask &= ~(1u << up.level); g_levelsCmp++; }
}
}  // namespace oc
// ---- R7.2 S0 (sprint B1): engine-level draw records (r7_ipc.h, DLL [r7] shadow=1). Each EOP_DRAW comes before the D3D9
// records of its draw; it is paired with the next OP_DRAW / OP_DRAW_IDX and the draw parameters are compared. The host also
// keeps the engine draw list of the frame: pass / material keys, mesh = (vb, ib, start, count) of the D3D9 binding, and
// whether the world matrix can be read (cWorldMat register of the VS, vs_regs.tsv). Log every 10 s; nothing is drawn from it.
namespace r7h {
r7::E_Draw g_pend; bool g_have, g_regs;
uint64_t g_eng, g_match, g_mismatch, g_engOrphan, g_d3dOrphan, g_upDraws, g_withWorld, g_fPrim, g_fIdx, g_fStart, g_fCount, g_fMin, g_fNum;
uint32_t g_logged; DWORD g_last;
std::unordered_map<uint64_t, uint32_t> g_mesh; std::set<uint32_t> g_pass, g_mat;
uint64_t g_catDraws[P_COUNT + 1], g_catBad[P_COUNT + 1]; std::set<uint64_t> g_catMesh[P_COUNT + 1];   // B2/B15/B16: per pass class
const char* kCat[P_COUNT + 1] = {"world", "ocean", "sky", "particle", "shadow", "reflect", "underwater", "post", "hud", "clear", "misc", "present", "?"};
void summary(bool force) {
    if (!g_eng || (!force && GetTickCount() - g_last < 10000)) return;
    g_last = GetTickCount();
    Log("r7 S0: %llu engine draws: %llu paired and equal, %llu paired with differences (prim %llu, indexed %llu, start %llu, count %llu, minVertex %llu, numVertices %llu), %llu engine draws without D3D9 draw, %llu D3D9 draws without engine record (+%llu UP draws); engine list: %zu meshes, %zu passes, %zu materials, world matrix readable for %llu draws",
        g_eng, g_match, g_mismatch, g_fPrim, g_fIdx, g_fStart, g_fCount, g_fMin, g_fNum, g_engOrphan, g_d3dOrphan, g_upDraws, g_mesh.size(), g_pass.size(), g_mat.size(), g_withWorld);
    std::string c; for (int i = 0; i <= P_COUNT; i++) if (g_catDraws[i]) { char b[96]; sprintf_s(b, "  %s %llu/%llu bad/%zu meshes", kCat[i], g_catDraws[i], g_catBad[i], g_catMesh[i].size()); c += b; }
    Log("r7 S0 by pass class (draws/differences/meshes):%s", c.c_str());
    Log("COMP r7.s0 mode=shadow calls=%llu fallback=0 bad=%llu", g_match, g_mismatch);   // MOD/native/COMP_LINE.md (host log)
    scull::summary();
}
void onEngine(const Rec* r) {
    if (r->op != r7::EOP_DRAW || r->size < sizeof(Rec) + sizeof(r7::E_Draw)) return;
    if (g_have) g_engOrphan++;
    memcpy(&g_pend, r + 1, sizeof g_pend); g_have = true; g_eng++;
    if (!g_regs) { g_regs = true; if (g_vsRegs.empty()) loadVsRegs(); }
}
// type = D3DPRIMITIVETYPE; d = indexed params or nullptr; start / count for DrawPrimitive
void onD3d(uint32_t type, const DrawIdxRec* d, uint32_t start, uint32_t count) {
    scull::g_paired = false;
    if (!g_have) { if (g_eng) g_d3dOrphan++; return; }
    g_have = false;
    const r7::E_Draw& e = g_pend;
    const bool fi = (e.indexed != 0) != (d != nullptr), fp = e.prim != type;
    const bool fs = (d ? d->startIndex : start) != e.startIndex, fc = (d ? d->primCount : count) != e.primCount;
    const bool fm = d && d->minIndex != e.minVertex, fn = d && d->numVertices != e.numVertices;
    g_fIdx += fi; g_fPrim += fp; g_fStart += fs; g_fCount += fc; g_fMin += fm; g_fNum += fn;
    if (fi || fp || fs || fc || fm || fn) {
        g_mismatch++;
        if (g_logged < 10) { g_logged++; Log("r7 S0: frame %u engine draw %u (pass %08X) %s prim %u start %u count %u min %u num %u  vs D3D9 %s prim %u start %u count %u min %u num %u", g_frame, e.seq, e.passId,
            e.indexed ? "idx" : "seq", e.prim, e.startIndex, e.primCount, e.minVertex, e.numVertices, d ? "idx" : "seq", type, d ? d->startIndex : start, d ? d->primCount : count, d ? d->minIndex : 0, d ? d->numVertices : 0); }
    } else { g_match++; scull::g_paired = d != nullptr; }   // scene cull: only indexed draws equal to their engine record
    const uint64_t key = ((uint64_t)STREAM[0].id << 40) ^ ((uint64_t)(d ? curIB : 0) << 20) ^ ((uint64_t)e.startIndex << 8) ^ e.primCount;
    // As for g_catMesh below, bound the distinct-id diagnostics over a long session.
    if (g_mesh.size() < 100000) g_mesh[key]++;
    if (g_pass.size() < 100000) g_pass.insert(e.passId);
    if (e.material && g_mat.size() < 100000) g_mat.insert(e.material);
    { auto ps = g_shaders.find(curPS); const int cat = ps == g_shaders.end() || ps->second.pass >= P_COUNT ? P_COUNT : ps->second.pass;
      g_catDraws[cat]++; g_catBad[cat] += (fi || fp || fs || fc || fm || fn); if (g_catMesh[cat].size() < 100000) g_catMesh[cat].insert(key); }
    auto vs = g_shaders.find(curVS);
    if (vs != g_shaders.end()) { auto rg = g_vsRegs.find(vs->second.name); if (rg != g_vsRegs.end() && rg->second.world >= 0) g_withWorld++; }
    summary(false);
}
}  // namespace r7h
// B2 (09/12): the two D3D9 draw kinds as functions, so the r7g path can issue the same draw from an engine op
#include "frame_audit.inl"
#include "gpu_detail.inl"   // guest64: labels of the GPU time stamps
#include "bsp_r4host_rt.inl"   // RT phase 2 (rt_vk): ray-traced sun shadows into the game's ShadowTexture (Linux / DXVK)
static void execDraw(uint32_t prim, uint32_t start, uint32_t count) {
    if ((g_v.dbgShadowOff || g_rtSkipAtlas) && isShadowAtlasDraw()) return;
    gpuDraw(curPS);
    uint32_t inst; if (!prepareDraw(prim, 0, 0, inst)) return;
    if (audit::frames) audit::rows[audit::view].draw(prim,count);
    ctx->Draw(vertsFor(prim, count), start);
}
// The usual case in a battle: since the last draw only constants, streams and the index buffer changed. Everything else is bound already.
#include "bsp_r4host_hulldecal.inl"   // hull damage decals (namespace hdecal): the decal pass after a ship's colour draw
static bool quickDraw(const DrawIdxRec& d, Res* ib) {
    if (g_quick.gen != g_stateGen || g_quick.prim != d.type || !g_b.valid || !g_b.srvValid || !g_tm.valid || g_texDirty || g_texSlots || g_v.cullStat || g_v.sceneCull && g_v.cullAll || g_v.shadowCull || g_v.dbgShadowOff || g_rtSkipAtlas) return false;
    if (g_vscTop > g_quick.vNeed || g_pscTop > g_quick.pNeed) { g_quick.vNeed = std::min(g_vscTop, g_quickVs->top); g_quick.pNeed = std::min(g_pscTop, g_quickPs->top); }
    const Layout* L = g_quick.L; static ResSlot kept[16];
    for (uint32_t m = L->streamMask & 0xFFFF; m; m &= m - 1) {
        const uint32_t s = (uint32_t)_tzcnt_u32(m); const Res* r = resC(STREAM[s].id, kept[s]); if (!r || !r->buf || !r->uploads) return false;
        ID3D11Buffer* b = r->buf.Get(); const UINT st = STREAM[s].stride, of = STREAM[s].off;
        if (g_b.vb[s] != b || g_b.vst[s] != st || g_b.vof[s] != of) { ctx->IASetVertexBuffers(s, 1, &b, &st, &of); g_b.vb[s] = b; g_b.vst[s] = st; g_b.vof[s] = of; }
    }
    if (audit::frames) { gpuDraw(curPS); audit::indexed(d,1); }
    writeConstants(g_quick.vNeed, g_quick.pNeed); bindConstants(false); markTargetsWritten(); g_drawn++; g_frameDraws++; g_segN++; g_quickDraws++; flagsh::onQuickDraw(g_quickVs);
    bindIB(ib->buf.Get(), ib->ibFmt == D3DFMT_INDEX32 ? DXGI_FORMAT_R32_UINT : DXGI_FORMAT_R16_UINT, 0); ctx->DrawIndexed(vertsFor(d.type, d.primCount), d.startIndex, d.baseVertex);
    if (hdecal::g_active) hdecal::afterDraw(d, 1);   // hull damage decals of this draw (nothing without a damaged ship); first: it needs the game's pipeline, which it leaves as it was
    if (tmpOn()) tmp::afterDrawIdx(d, 1);   // taa 22/12: object velocity of a moved mesh (binds its own pipeline, then invalidateBinds)
    return true;
}
static void execDrawIdx(const DrawIdxRec& d) {
    if (g_rtOpt.mode) rtg::onDraw(d);   // RT phase 2: geometry, collect pass, RT shadows before ShadowTexture is first read
    static ResSlot kept; Res* ib = resC(curIB, kept);
    if (!ib || !ib->buf) { skip("index buffer missing"); return; }
    if (tmpOn()) tmp::beforeDrawIdx();   // look_dlss 24/12: vectors of the moved meshes so far, before a sea draw
    if (g_quickCall && quickDraw(d, ib)) return;
    if (g_v.shadowCull && shadowCullDraw(d)) { g_shadowCulled++; return; }   // R7.1
    scull::Why sw = scull::W_NONE;   // B1 scene cull: engine draws only
    if (g_v.cullStat) scull::stat(d);
    if (g_v.sceneCull && (scull::g_paired || g_v.cullAll)) { scull::g_paired = false; sw = scull::test(d); if (sw) { scull::counted(sw, d); if (g_v.sceneCull == 2) return; } }
    if ((g_v.dbgShadowOff || g_rtSkipAtlas) && isShadowAtlasDraw()) return;
    gpuDraw(curPS);
    uint32_t inst; if (!prepareDraw(d.type, 0, 0, inst)) return;
    bindIB(ib->buf.Get(), ib->ibFmt == D3DFMT_INDEX32 ? DXGI_FORMAT_R32_UINT : DXGI_FORMAT_R16_UINT, 0);
    ID3D11Query* sq = sw ? scull::begin(sw) : nullptr;
    if (audit::frames) audit::indexed(d,inst);
    if (inst > 1) ctx->DrawIndexedInstanced(vertsFor(d.type, d.primCount), inst, d.startIndex, d.baseVertex, 0);
    else ctx->DrawIndexed(vertsFor(d.type, d.primCount), d.startIndex, d.baseVertex);
    if (sq) scull::end(sq);
    if (hdecal::g_active) hdecal::afterDraw(d, inst);   // hull damage decals of this draw (nothing without a damaged ship); before taa, see quickDraw
    if (tmpOn()) tmp::afterDrawIdx(d, inst);   // taa 22/12
}
#include "bsp_r4host_night.inl"  // night lights 22/12 (star shells, searchlights): after the game's hdrfinalpass
#include "bsp_r4host_flashmeter.inl"  // 25.12: the picture's brightness, for the limit of a lightning flash
#include "bsp_r4host_post.inl"  // R7.4b post chain (owner OCEAN-64), asked by r7gh::onD3dDraw for G_POST in replace mode
#include "bsp_r4host_temporal.inl"   // taa 22/12: jitter, motion vectors, reactive mask, TAA, upscaler backends (off unless upscaler= names one)
#include "bsp_r4host_r7g.inl"   // B2 render passes: r7gh (engine group ops, shadow / replace)
#include "bsp_r4host_wrg.inl"   // white-rect guard (exact-white solid box on the shown frame -> log, dump, r7g replace off)
#include "bsp_r4host_fp.inl"    // frame packet (OP_FP_FRAME / OP_FP_RANGE / OP_FP_CASCADE; parallel_frame_1312, render64_e2_1312), CHUA THU
static void ocTraceSnapshot() { for (auto& [id, o] : oc::g_oc) if (!o.specRec.empty()) traceAppend(o.specRec.data(), (uint32_t)o.specRec.size()); }
static void r7sSummary();
static void dispatch(const Rec* rec) {
    const uint8_t* p = (const uint8_t*)(rec + 1);
    const uint32_t* u = (const uint32_t*)p;
    if (g_traceOn) { traceObserve(rec); if (g_traceRec && rec->op != OP_WRAP && rec->op != OP_NOTE && rec->op != OP_READBACK) traceAppend(rec, rec->size); }
    if (fphost::g_live) fphost::onDispatch(rec);   // frame packet open: templates / compare at old-way draws, slot release at frame end
    if (r7h::g_eng) switch (rec->op) {   // R7.2 S0: pair with the engine record
        case OP_DRAW_IDX: { auto& d = *(const DrawIdxRec*)p; r7h::onD3d(d.type, &d, 0, 0); } break;
        case OP_DRAW: r7h::onD3d(u[0], nullptr, u[1], u[2]); break;
        case OP_DRAW_UP: case OP_DRAW_IDX_UP: r7h::g_upDraws++; break;
        default: break;
    }
    switch (rec->op) {   // ops that bind their own pipeline state or replace objects: the draw binding cache restarts
    case OP_SET_RS: case OP_SET_SS: case OP_SET_TEX: case OP_SET_RT: case OP_SET_DS: case OP_VIEWPORT: case OP_SCISSOR: case OP_SET_VSC:
    case OP_SET_PSC: case OP_SET_VS: case OP_SET_PS: case OP_SET_DECL: case OP_SET_FVF: case OP_SET_STREAM: case OP_SET_FREQ: case OP_SET_INDICES:
    case OP_DRAW: case OP_DRAW_IDX: case OP_DRAW_UP: case OP_DRAW_IDX_UP: case OP_UPLOAD_TEX: case OP_UPLOAD_BUF: case OP_CREATE_BUF:
    case OP_CREATE_DECL: case OP_CLIPPLANE: case OP_NOTE: case OP_SURFACE: case OP_WRAP: case OP_READBACK: break;
    default: invalidateBinds(); break;
    }
    if (rec->op == OP_SET_TEX || rec->op == OP_SET_SS || rec->op == OP_DESTROY || rec->op == OP_CREATE_TEX || rec->op == OP_RESET) g_texDirty = true;
    if (g_upMap) switch (rec->op) {   // P-b: batched uploads reach the GPU before anything that may use or free a buffer
        case OP_UPLOAD_BUF: case OP_SET_RS: case OP_SET_SS: case OP_SET_TEX: case OP_SET_RT: case OP_SET_DS: case OP_VIEWPORT: case OP_SCISSOR: case OP_SET_VSC:
        case OP_SET_PSC: case OP_SET_VS: case OP_SET_PS: case OP_SET_DECL: case OP_SET_FVF: case OP_SET_STREAM: case OP_SET_FREQ: case OP_SET_INDICES:
        case OP_CLIPPLANE: case OP_WRAP: case OP_READBACK: break;
        default: if (rec->op == OP_DESTROY) { const long long t0 = dsplit::now(); upFlush(); dsplit::flush += dsplit::now() - t0; } else upFlush(); break;
    }
    if (r7gh::g_on) switch (rec->op) {   // B2: ops that write targets outside the group's draws end a shadow run
        case OP_SET_RT: case OP_SET_DS: case OP_CLEAR: case OP_STRETCH: case OP_UPDATE_SURF: case OP_UPDATE_TEX: case OP_COLORFILL: case OP_GEN_MIPS:
        case OP_FRAME_END: case OP_RESET: case OP_DESTROY: case OP_DRAW_UP: case OP_DRAW_IDX_UP: case OP_CREATE_TEX: r7gh::boundary(); break;
        default: break;
    }
    // speed tests ([r4] present_every N > 1, [v] skip_hidden=1 default on): frames that will not be shown skip their GPU work
    // (draws, clears, copies); uploads, state and read-backs still run, so the next shown frame is complete except for effects
    // that accumulate over frames (adaptation, foam). Captures and traces are not affected (traces record the stream).
    if (g_v.skipHidden && H->presentEvery > 1 && H->hostPresenting && (g_frame % H->presentEvery) != 0 && g_capturePath.empty() && !g_dump) {
        switch (rec->op) {
        case OP_DRAW: case OP_DRAW_IDX: case OP_DRAW_UP: case OP_DRAW_IDX_UP: case OP_CLEAR: case OP_STRETCH: case OP_COLORFILL: case OP_GEN_MIPS:
            g_hiddenSkipped++; if (rec->op == OP_DRAW_UP || rec->op == OP_DRAW_IDX_UP) STREAM[0] = {0, 0, 0}; if (rec->op == OP_DRAW_IDX_UP) curIB = 0; return;
        default: break;
        }
    }
    if (g_dump && rec->op != OP_DRAW && rec->op != OP_DRAW_IDX && rec->op != OP_DRAW_UP && rec->op != OP_DRAW_IDX_UP && rec->op != OP_SET_VSC && rec->op != OP_SET_PSC && rec->op != OP_SET_RS && rec->op != OP_SET_SS)
        Log("  op %u size %u  %08X %08X %08X %08X", rec->op, rec->size, rec->size > 8 ? u[0] : 0, rec->size > 12 ? u[1] : 0, rec->size > 16 ? u[2] : 0, rec->size > 20 ? u[3] : 0);
    switch (rec->op) {
    case OP_WRAP: break;
    case OP_FRAME_END:
        if (g_dump == 1) { snapshotTarget(RT[0]); snapshotTarget(kIdBackBuffer); for (uint32_t t : g_probeTex) snapshotTarget(0, t); g_dumpDirty = false; }
        if (g_dump && !--g_dump) Log("---- end of dump"); { const uint32_t fr = g_frame; presentFrame(rec->size >= sizeof(Rec) + 8 && u[1] != 0); if (audit::frames) audit::finish(fr); gpuFrameEnd(fr); } H->framesConsumed = g_frame;
        if (g_v.sceneCull == 1) scull::frameEnd(false);
        fphost::frameEndIdle();   // frame packet not open yet: try again (an older DLL never makes it)
        if (g_benchMode && g_frame % 100 == 0) { oc::summary(true); r7h::summary(true); r7sSummary(); thd::report(); }   // replay runs are short: totals every 100 frames
        if (g_benchMode && r7gh::g_on && (g_frame % 100 == 0 || g_frame % 30 == 29)) r7gh::summary(true);   // B2: replay kills the host at the end
        if (g_traceRec) { if (--g_traceLeft == 0) traceEnd(); }
        else if (g_traceOn && (g_traceStartReq || (g_traceStartFrame >= 0 && (int64_t)g_frame >= g_traceStartFrame))) { g_traceStartFrame = -1; traceBegin(); } if (g_dumpAt >= 0 && g_frame + 1 == (uint32_t)g_dumpAt && !g_dump) g_dump = 2;
        if (g_dump == 2) { g_dump = 1; g_dumpShot = 0; g_dumpDirty = false; Log("---- dump of frame %u", g_frame); probeLoad(); } break;
    case OP_RESET: for (Res*& w : g_rtW) w = nullptr; onReset(*(const ResetRec*)p); break;
    case OP_CREATE_TEX: { auto& t = *(const TexRec*)p; createTexture(t.id, t); } break;
    case OP_DESTROY: { const long long t0 = dsplit::now();
        r7gh::g_texUse.erase(u[0]);
        g_shaderGen++; g_resGen++; for (Res*& w : g_rtW) w = nullptr; g_res.erase(u[0]); g_surf.erase(u[0]); g_shaders.erase(u[0]); g_decls.erase(u[0]);
        dsplit::erase += dsplit::now() - t0; dsplit::n++; } break;
    case OP_SURFACE: { auto& s = *(const SurfRec*)p; g_surf[s.surf] = {s.res, s.face, s.level}; } break;
    case OP_UPLOAD_TEX: if (oc::g_expMask) oc::checkUpload(*(const UploadTexRec*)p, p + sizeof(UploadTexRec));
        if (g_v.oceanB2 && oc::g_fillTex && ((const UploadTexRec*)p)->res == oc::g_fillTex) { oc::g_upDropped++; break; }
        uploadTex(*(const UploadTexRec*)p, p + sizeof(UploadTexRec)); if (thd::g_changed) { thd::g_changed = false; g_texDirty = true; } break;
    case OP_CREATE_BUF: {
        auto& b = *(const BufRec*)p; auto r = std::make_unique<Res>(); r->isBuf = true; r->bytes = b.bytes; r->ibFmt = b.format; r->usage = b.usage;
        D3D11_BUFFER_DESC d{(b.bytes + 15) & ~15u, D3D11_USAGE_DEFAULT, (UINT)(b.kind ? D3D11_BIND_INDEX_BUFFER : D3D11_BIND_VERTEX_BUFFER), 0, 0, 0};
        // DX11 12/12 (USN21 full-screen white on main): zero-filled like the null device's CPU copy. Without initial data a buffer
        // the game creates and draws but never locks holds whatever the driver left there (another panel's quad, an index list).
        static std::vector<uint8_t> zeros; if (zeros.size() < d.ByteWidth) zeros.resize(d.ByteWidth, 0);
        const D3D11_SUBRESOURCE_DATA zi{zeros.data(), 0, 0};
        if (FAILED(dev->CreateBuffer(&d, d.ByteWidth ? &zi : nullptr, &r->buf))) Log("CreateBuffer %u bytes failed", b.bytes);
        if ((audit::frames || g_rbView || g_v.shadowCull || g_v.sceneCull || g_rtOpt.mode) && !(b.usage & D3DUSAGE_DYNAMIC)) r->cpu.assign(b.bytes, 0);   // R6 read-back / R7.1 caster bounds; RT: static buffers here, dynamic ones only once RT reads them (rtg::snap, phase 5: every dynamic upload was copied, ~3.6 MB a frame)
        g_res[b.id] = std::move(r); g_resGen++;
    } break;
    case OP_UPLOAD_BUF: {
        auto& b = *(const UploadBufRec*)p; Res* r = res(b.id); if (r && r->objPend && tmpOn()) tmp::beforeUpload(r);
        if (r && !(r->usage & D3DUSAGE_DYNAMIC)) g_staticUps++;
        if (r && ++r->uploads == 1 && r->warnedNoUp) Log("UNWRITTEN VB %u: first upload arrived AFTER it was drawn (frame %u, %u+%u bytes)", b.id, g_frame, b.offset, b.bytes);
        if (r && r->buf && !upBatch(r->buf.Get(), b.offset, p + sizeof(UploadBufRec), b.bytes)) {
            upFlush();   // keep the order with the batched copies queued before this one
            D3D11_BOX box{b.offset, 0, 0, b.offset + b.bytes, 1, 1}; ctx->UpdateSubresource(r->buf.Get(), 0, &box, p + sizeof(UploadBufRec), 0, 0);
        }
        if (r && b.offset < r->cpu.size()) memcpy(r->cpu.data() + b.offset, p + sizeof(UploadBufRec), std::min<size_t>(b.bytes, r->cpu.size() - b.offset));
        if (r && !r->rtCov.empty() && b.bytes && b.offset < r->cpu.size()) { const size_t e = std::min<size_t>((size_t)b.offset + b.bytes, r->cpu.size()) - 1;   // RT: blocks written since the mirror started
            for (size_t k = b.offset / 256; k <= e / 256 && k / 64 < r->rtCov.size(); k++) r->rtCov[k / 64] |= 1ull << (k % 64); }
    } break;
    case OP_READBACK: {   // R6: copy the bytes for the game, then publish the request as done (the game is waiting)
        auto& q = *(const ReadbackRec*)p; Res* r = res(q.id); uint32_t st = 0;
        if (g_rbView && r && q.bytes <= kReadbackBytes && (uint64_t)q.offset + q.bytes <= r->cpu.size()) { memcpy(g_rbView, r->cpu.data() + q.offset, q.bytes); st = 1; }
        else WARN_ONCE("rbfail", "read-back of buffer %u (%u+%u) not available (cpu copy %u bytes)", q.id, q.offset, q.bytes, r ? (unsigned)r->cpu.size() : 0u);
        ++g_rbServed; H->rbStatus = st; H->rbBytes = q.bytes; MemoryBarrier(); H->rbDone = q.seq;
    } break;
    case OP_CREATE_SHADER: {
        auto& s = *(const ShaderRec*)p; Shader sh; sh.stage = s.stage;
        const uint8_t* bc = p + sizeof(ShaderRec);
        fph::ScanShaderReads(reinterpret_cast<const uint32_t*>(bc), s.bytes / 4, sh.fpRead);   // one pass over the tokens (frame packet compare)
        if (sh.fpRead.known) { uint32_t t = 0; for (uint32_t i = 0; i < 256; i++) if (sh.fpRead.consts.Has(i)) t = i + 1; sh.top = std::max(16u, (t + 15) & ~15u); }
        auto it = g_shaderByHash.find(fnv(bc, s.bytes));
        if (it != g_shaderByHash.end()) { sh.name = it->second; auto pp = g_passByName.find(sh.name); if (pp != g_passByName.end()) sh.pass = pp->second; }
        else {
            char nm[64]; sprintf_s(nm, "%016llx.%s", (unsigned long long)fnv(bc, s.bytes), s.stage ? "pso" : "vso");
            fs::path dir = g_out / "r4_unknown_shaders"; std::error_code ec; fs::create_directories(dir, ec);
            std::ofstream(dir / nm, std::ios::binary).write((const char*)bc, s.bytes);
            WARN_ONCE(std::string("unk") + nm, "shader not in shaders.bin (%u bytes) saved as r4_unknown_shaders\\%s", s.bytes, nm);
        }
        g_shaders[s.id] = std::move(sh); g_shaderGen++;
    } break;
    case OP_CREATE_DECL: { auto& d = *(const DeclRec*)p; auto* e = (const D3DVERTEXELEMENT9*)(p + sizeof(DeclRec)); g_decls[d.id].assign(e, e + d.count); } break;
    case OP_SET_RS:
        if (u[0] == D3DRS_POINTSIZE && (u[1] == kFourccA2M1 || u[1] == kFourccA2M0)) {   // ATI driver hack: a command, not a point size
            g_rsGen++; g_a2m = u[1] == kFourccA2M1; WARN_ONCE("a2m", "game uses the alpha-to-coverage driver hack (POINTSIZE = A2M1/A2M0)"); break;
        }
        if (u[0] == D3DRS_ADAPTIVETESS_Y && u[1] == kFourccATOC) WARN_ONCE("atoc", "game uses the alpha-to-coverage driver hack (ADAPTIVETESS_Y = ATOC)");
        if (u[0] < 256) { g_rsGen++; RS[u[0]] = u[1]; g_rsSet[u[0] >> 5] |= 1u << (u[0] & 31); } break;
    case OP_SET_SS: { uint32_t s = u[0] >= D3DVERTEXTEXTURESAMPLER0 ? 16 + (u[0] - D3DVERTEXTEXTURESAMPLER0) : u[0]; if (s < 20 && u[1] < 16) { SS[s][u[1]] = u[2]; g_ssSet[s] |= 1u << u[1]; } } break;
    case OP_SET_TEX: { uint32_t s = u[0] >= D3DVERTEXTEXTURESAMPLER0 ? 16 + (u[0] - D3DVERTEXTEXTURESAMPLER0) : u[0]; if (s < 20) TEX[s] = u[1]; } break;
    case OP_SET_RT:
        if (u[0] < 4) {
            if (u[0] == 0 && g_dump == 1 && g_dumpDirty && RT[0] != u[1]) { snapshotTarget(RT[0]); g_dumpDirty = false; }
            RT[u[0]] = u[1];
            if (u[0] == 0) {                       // D3D9: SetRenderTarget(0) resets viewport and scissor to the whole target
                SurfRef s; Res* r = surfRes(u[1], &s);
                if (r) { const float w = (float)std::max(1u, r->w >> s.level), h = (float)std::max(1u, r->h >> s.level); VP = {0, 0, w, h, 0, 1}; SCISSOR = {0, 0, (LONG)w, (LONG)h}; }
            }
        }
        break;
    case OP_SET_DS: DS = u[0]; break;
    case OP_VIEWPORT: { float z[2]; memcpy(z, p + 16, 8); VP = {(float)u[0], (float)u[1], (float)u[2], (float)u[3], z[0], z[1]}; } break;
    case OP_SCISSOR: { const int32_t* r = (const int32_t*)p; SCISSOR = {r[0], r[1], r[2], r[3]}; } break;
    case OP_CLEAR: { gpuMark(PG_CLEAR); auto& c = *(const ClearRec*)p; doClear(c, (const int32_t*)(p + sizeof(ClearRec))); } break;
    case OP_SET_VSC: if (u[0] < 256) { const uint32_t n = std::min(u[1], 256 - u[0]); memcpy(VSC[u[0]], p + 8, n * 16); vscDirty = true; if (u[0] + n > 77) g_rtPalDirty = true; g_vscTop = std::max(g_vscTop, (u[0] + n + 15) & ~15u);
        if (g_v.dbgShadowZBias > 0)   // debug: receivers compare z = row 2 of cShadowMapMat0..3 (c53/57/61/65) -> pull the reference towards the light
            for (uint32_t r = 55; r <= 67; r += 4) if (r >= u[0] && r < u[0] + n) VSC[r][3] -= g_v.dbgShadowZBias; } break;
    case OP_SET_PSC: if (u[0] < 256) { const uint32_t n = std::min(u[1], 256 - u[0]); memcpy(PSC[u[0]], p + 8, n * 16); pscDirty = true; g_pscTop = std::max(g_pscTop, (u[0] + n + 15) & ~15u); } break;
    case OP_SET_VS: curVS = u[0]; break;
    case OP_SET_PS: curPS = u[0]; break;
    case OP_SET_DECL: curDecl = u[0]; if (u[0]) curFVF = 0; break;
    case OP_SET_FVF: curFVF = u[0]; curDecl = 0; break;
    case OP_SET_STREAM: if (u[0] < 16) STREAM[u[0]] = {u[1], u[2], u[3]}; break;
    case OP_SET_FREQ: if (u[0] < 16) FREQ[u[0]] = u[1]; break;
    case OP_SET_INDICES: curIB = u[0]; break;
    case OP_DRAW:
        if (r7gh::g_on && r7gh::onD3dDraw(nullptr, u[0], u[1], u[2], &execDrawIdx, &execDraw)) break;   // B2: drawn from the engine op
        execDraw(u[0], u[1], u[2]); break;
    case OP_DRAW_IDX: {
        auto& d = *(const DrawIdxRec*)p;
        if (r7gh::g_on && r7gh::onD3dDraw(&d, d.type, 0, 0, &execDrawIdx, &execDraw)) break;
        execDrawIdx(d);
    } break;
    case OP_DRAW_UP: {
        const uint32_t type = u[0], n = u[1], stride = u[2], vb = u[3];
        gpuDraw(curPS);
        const uint8_t* vdata = p + 16; std::vector<uint8_t> fan;
        uint32_t t = type, cnt = vertsFor(type, n);
        if (type == D3DPT_TRIANGLEFAN) {         // expand to a list
            fan.resize((size_t)n * 3 * stride);
            for (uint32_t i = 0; i < n; i++) { memcpy(&fan[(3 * i) * stride], vdata, stride); memcpy(&fan[(3 * i + 1) * stride], vdata + (i + 1) * stride, stride); memcpy(&fan[(3 * i + 2) * stride], vdata + (i + 2) * stride, stride); }
            vdata = fan.data(); t = D3DPT_TRIANGLELIST; cnt = 3 * n;
        }
        const uint32_t bytes = type == D3DPT_TRIANGLEFAN ? (uint32_t)fan.size() : vb;
        const uint32_t at = upload(upVB, upVBPos, vdata, bytes, stride ? stride : 4);
        uint32_t inst;
        if (at != UINT32_MAX && stride && prepareDraw(t, stride, at, inst)) {
            if (audit::frames) audit::rows[audit::view].draw(t,n);
            ctx->Draw(cnt, 0);
        }
        STREAM[0] = {0, 0, 0};                     // D3D9: UP draws leave stream 0 unset
    } break;
    case OP_DRAW_IDX_UP: {
        auto& d = *(const DrawIdxUpRec*)p; const uint8_t* idx = p + sizeof(DrawIdxUpRec); const uint8_t* vd = idx + AlignUp(d.ibytes);
        if (d.type == D3DPT_TRIANGLEFAN) { skip("indexed UP triangle fan"); break; }
        gpuDraw(curPS);
        const uint32_t va = upload(upVB, upVBPos, vd, d.vbytes, d.stride ? d.stride : 4), ia = upload(upIB, upIBPos, idx, d.ibytes, 4);
        uint32_t inst;
        if (va != UINT32_MAX && ia != UINT32_MAX && d.stride && prepareDraw(d.type, d.stride, va, inst)) {
            bindIB(upIB.Get(), d.indexFormat == D3DFMT_INDEX32 ? DXGI_FORMAT_R32_UINT : DXGI_FORMAT_R16_UINT, ia);
            if (audit::frames) audit::rows[audit::view].draw(d.type,d.primCount);
            ctx->DrawIndexed(vertsFor(d.type, d.primCount), 0, 0);
        }
        STREAM[0] = {0, 0, 0}; curIB = 0;
    } break;
    case OP_STRETCH: gpuMark(PG_MISC); stretch(*(const StretchRec*)p); break;
    case OP_UPDATE_SURF: gpuMark(PG_MISC); updateSurface(*(const UpdateSurfRec*)p); break;
    case OP_UPDATE_TEX: gpuMark(PG_MISC); updateTexture(u[0], u[1]); break;
    case OP_COLORFILL: gpuMark(PG_MISC); colorFill(u[0], u[1] ? (const int32_t*)(u + 2) : nullptr, u[6]); break;
    case OP_GEN_MIPS: { Res* r = res(u[0]); if (r && r->srv) ctx->GenerateMips(r->srv.Get()); } break;
    case OP_CLIPPLANE: if (u[0] < 6) memcpy(CLIPPLANE[u[0]], p + 4, 16); break;
    case OP_NOTE: {
        std::string s((const char*)p, strnlen((const char*)p, rec->size - sizeof(Rec)));
        if (nativeScreen() && (s == "screen begin" || s == "screen end")) {
            screenPass = s == "screen begin";
            if (screenPass && tmpOn()) tmp::screenNote();   // taa 22/12: counted (the shape rule is only for programs that send no note)
            invalidateBinds();
        }
        else if (s.rfind("audit ",0)==0 && !audit::frames) audit::open(s.substr(6));
        else if (audit::frames && s=="counts") audit::receive(p,rec->size-sizeof(Rec));
        else if (audit::frames && s.rfind("view ",0)==0) {
            unsigned v; float fog;
            if (sscanf_s(s.c_str(),"view %u %f",&v,&fog)==2 && v<frameaudit::Views) {
                audit::view=v;
                audit::fog=fog;
            }
        }
        else if (s.rfind("capture ", 0) == 0) { g_capturePath = s.substr(8); if (!g_dump && !g_benchMode) g_dump = 3; }
        else if (s == "shot") shot::g_want = true;   // the screenshot key (own/menu/screenshot_key.cpp): the next finished frame
        else if (s.rfind("snaptex ", 0) == 0) { invalidateBinds(); char pth[MAX_PATH]{}; unsigned id = 0; if (sscanf_s(s.c_str() + 8, "%u %259[^\n]", &id, pth, (unsigned)sizeof pth) == 2) snapshotTarget(0, id, pth); }
        else if (s.rfind("gpuprof ", 0) == 0) { if (s == "gpuprof end") gpuFlush(true); else gpuOpen(s.substr(8)); }
        else if (s.rfind("probe ", 0) == 0) { g_probeNote.clear(); const char* q = s.c_str() + 6; int x, y, n; while (sscanf_s(q, "%d,%d%n", &x, &y, &n) == 2) { g_probeNote.push_back({x, y}); q += n; while (*q == ' ') ++q; } Log("probe note: %zu pixel(s)", g_probeNote.size()); if (!g_dump && !g_benchMode) g_dump = 2; }   // armed: the NEXT frame is dumped (a note arrives at the end of a frame; a dump of that frame holds no draw)
        else if (s == "dump") { g_dump = 1; g_dumpShot = 0; g_dumpDirty = false; Log("---- dump of frame %u", g_frame); probeLoad(); }
        else if (s.rfind("snaprt ", 0) == 0) { invalidateBinds(); snapshotTarget(RT[0], 0, s.c_str() + 7); }
        else if (s.rfind("trace on ", 0) == 0) { char pth[MAX_PATH]{}; unsigned n = 0; if (sscanf_s(s.c_str() + 9, "%u %259[^\n]", &n, pth, (unsigned)sizeof pth) == 2) { g_traceOn = true; g_traceFrames = n; g_traceArg = pth; } }
        else if (s == "trace start") { if (g_traceOn && !g_traceRec) { g_traceStartReq = true; Log("trace: start requested by the game (F9)"); } else Log("trace: start key ignored (%s)", g_traceOn ? "already recording" : "host started without --trace"); }
        else Log("game: %s", s.c_str());
    } break;
    default: WARN_ONCE("op" + std::to_string(rec->op), "unknown op %u", rec->op); break;
    }
    if (farmarksh::pending) farmarksh::draw();
    if (g_flagsPending) flagsh::after();
    if (g_probePending) probeAfterDraw("draw");
    if (wrg::g_attrPending) wrg::attrAfterDraw();
    if (sunpost::pending) sunpost::draw(); if (nightl::pending) nightl::draw(); if (flashmeter::pending) flashmeter::draw(); if (g_aaPending) { g_aaPending = false; postAA(); }
}

// ------------------------------------------------------------------ main
static long long g_opTime[OP_COUNT]; static uint32_t g_opCount[OP_COUNT], g_profFrame0;   // CPU profile per op
#include "hitch_host_frame.inl"
#include "overlay_lib.inl"   // the one on-screen line (17/12: the old own-process host panel bsp_r4host_perf.inl is gone, the lib is the only renderer)
#ifdef BSP_R4_LIB
#include "ui_layer.inl"   // profile screen of the xlive replacement (16.12): the boot program's 2D layer
#include "bsp_r4host_flags.inl"   // vflag 22/12: GPU flags (namespace flagsh; uses r4ui::readAll)
#include "bsp_r4host_farmarks.inl"   // max_altitude2 25/12: flak bursts and far planes stay visible (namespace farmarksh; uses flagsh::roleOf)
#endif
static void precompileAll() {
    fs::path dir = g_analysis / "shaders_sm5"; int ok = 0, bad = 0; std::error_code ec;
    for (auto& e : fs::directory_iterator(dir, ec)) {
        std::string n = e.path().filename().string();
        if (n.size() < 9 || n.substr(n.size() - 5) != ".hlsl") continue;
        bool ps = n.find(".pso.") != std::string::npos;
        if (compileCached(n, ps ? "ps_5_0" : "vs_5_0")) ok++; else bad++;
        if ((ok + bad) % 200 == 0) Log("  %d ...", ok + bad);
    }
    Log("precompile: %d ok, %d failed", ok, bad);
}

// ---- B1 R7.3: static meshes by id (r7s_ipc.h). The DLL ([r7] scene=1) sends SOP_MESH_DEF once per mesh and SOP_DRAW per draw
// (mesh id + only the constants the host does not have, CB cache per pass / material); the decoder expands each SOP_DRAW
// back into the D3D9 records the host would have received (binding diff, SET_VSC / SET_PSC spans, EOP_DRAW, DRAW_IDX), so
// everything below (R7.1/R7.2, scene cull, captures, traces) sees the same stream. Ring D3D9 records go through observe().
struct R7sHostSink : r7s::DecSink {
    void rec(const Rec* r) override {
        if (r->op >= r7::EOP_FIRST && r->op < r7::EOP_LAST_) { if (g_traceRec) traceAppend(r, r->size); r7h::onEngine(r); return; }
        LARGE_INTEGER q0, q1; QueryPerformanceCounter(&q0);
        dispatch(r);
        QueryPerformanceCounter(&q1); g_opTime[r->op] += q1.QuadPart - q0.QuadPart; g_opCount[r->op]++;
    }
};
static R7sHostSink g_r7sSink; static r7s::Decoder g_r7sDec; static uint64_t g_r7sRecs, g_r7sBytes;
static void r7sSummary() {
    if (!g_r7sRecs) return;
    if (g_r7sDec.stateRecs) Log("r7.4a state: %llu D3D9 state records from SD_STATE (key blocks + explicit entries)", (unsigned long long)g_r7sDec.stateRecs);
    Log("r7.3 scene: %llu SOP records (%.1f MB): %llu draws expanded into %llu records, %llu mesh defs, %llu resets, %llu errors",
        g_r7sRecs, g_r7sBytes / 1048576.0, g_r7sDec.draws, g_r7sDec.expandedRecs, g_r7sDec.meshDefs, g_r7sDec.resets, g_r7sDec.errors);
    Log("COMP r7.scene.host mode=replace calls=%llu fallback=0 bad=%llu", (unsigned long long)g_r7sDec.draws, (unsigned long long)g_r7sDec.errors);
}
// ---- one record of any kind (D3D9 records, ocean V5, r7g group ops, r7 / r7s scene records). The ring loop of main() and
// the in-process lib (BSP_R4_LIB, native64 N3, 09/12) both go through here, so the lib renders exactly what the host does.
static void routeRecInner(const Rec* r);
#include "bsp_r4host_pt.inl"   // particles64_1412: particle records -> vertices
// The validated wake marker is ordered with the draw stream. Keep device objects,
// fence sequence numbers and cumulative profiling counters alive.
void wakeh::forgetRendererWorld() {
    r7gh::boundary();
    r7gh::g_clones.clear();
    r7gh::g_texUse.clear();
    g_boxes.clear();
    // Both the layout memo and the quick path keep raw pointers into this map.
    ++g_shaderGen;
    invalidateBinds();
    g_layouts.clear();
    for (auto& ship : hdecal::g_s) ship = hdecal::HostShip{};
    hdecal::g_active = 0;
    hdecal::g_meshes.clear();
    hdecal::g_geoBytes = 0;
    nightl::g_count = 0;
    nightl::pending = false;
    nightl::g_depthFrame = ~0u;
    islandh::g_have = islandh::g_pending = false;
    farmarksh::g_marks.clear();
    farmarksh::pending = farmarksh::g_haveLight = false;
    flagsh::g_list.clear();
    flagsh::g_snapOk = g_flagsPending = false;
    flagsh::g_snapFrame = ~0u;
    rainfx::g_pkt = {};
    rainfx::g_pktFrame = ~0u;
    rainfx::g_bright = -1.f;
    flashmeter::pending = false;
    flashmeter::g_lastFlash = ~0u;
    for (auto& copy : flashmeter::g_copies) copy.pending = false;
    v5::g_seaKey.clear();
    v5::g_seaRec.clear();
    v5::g_seaCur = -1;
    for (auto& tile : v5::foamTiles) tile.pending = false;
    v5::tileId = 0;
    v5::lastCsFrame = ~0u;
    v5::csRuns = 0;
    if (v5::ready) {
        // beforeDraw decays the previous tile into the next, independently of wake foam.
        const float flat[4] = {0, 0, 1, 0};
        for (int i = 0; i < 2; ++i) {
            ctx->ClearUnorderedAccessViewFloat(v5::surfUav[i].Get(), flat);
            ctx->GenerateMips(v5::surfSrv[i].Get());
        }
    }
    v5::autoN = 0;
    v5::covSeed = v5::seaFold = -1.f;
    rtg::forgetWorld();
}
static inline void afterDraw() { if (farmarksh::pending) farmarksh::draw(); if (g_flagsPending) flagsh::after(); if (islandh::g_pending) islandh::afterOcean(); if (g_probePending) probeAfterDraw("draw"); if (wrg::g_attrPending) wrg::attrAfterDraw(); if (sunpost::pending) sunpost::draw(); if (nightl::pending) nightl::draw(); if (flashmeter::pending) flashmeter::draw(); if (g_aaPending) { g_aaPending = false; postAA(); } }
// the records a battle consists of; false = dispatch() does it (everything rare, and all of them while a recording, a dump or an engine-record mode runs)
static bool fastRec(const Rec* r) {
    if (g_traceOn || g_dump || fphost::g_live || r7gh::g_on || g_v.skipHidden && H->presentEvery > 1) return false;
    const uint8_t* p = (const uint8_t*)(r + 1); const uint32_t* u = (const uint32_t*)p;
    switch (r->op) {
    case OP_SET_RS: if (u[0] >= 256 || u[0] == D3DRS_POINTSIZE || u[0] == D3DRS_ADAPTIVETESS_Y) return false; if (RS[u[0]] != u[1]) { RS[u[0]] = u[1]; g_rsGen++; g_stateGen++; } g_rsSet[u[0] >> 5] |= 1u << (u[0] & 31); break;
    case OP_SET_SS: { const uint32_t s = u[0] >= D3DVERTEXTEXTURESAMPLER0 ? 16 + (u[0] - D3DVERTEXTEXTURESAMPLER0) : u[0]; if (s < 20 && u[1] < 16) { if (SS[s][u[1]] != u[2]) { SS[s][u[1]] = u[2]; g_texSlots |= 1u << s; } g_ssSet[s] |= 1u << u[1]; } } break;
    case OP_SET_TEX: { const uint32_t s = u[0] >= D3DVERTEXTEXTURESAMPLER0 ? 16 + (u[0] - D3DVERTEXTEXTURESAMPLER0) : u[0]; if (s < 20 && TEX[s] != u[1]) { TEX[s] = u[1]; g_texSlots |= 1u << s; } } break;
    case OP_SET_VSC: {
        if (u[0] >= 256) break; const uint32_t n = std::min(u[1], 256 - u[0]); if (!memcmp(VSC[u[0]], p + 8, n * 16)) break;
        memcpy(VSC[u[0]], p + 8, n * 16); g_vscPart = true; if (u[0] + n > 77) g_rtPalDirty = true; g_vscLow = std::min(g_vscLow, u[0]); g_vscTop = std::max(g_vscTop, (u[0] + n + 15) & ~15u);
        if (g_v.dbgShadowZBias > 0) for (uint32_t k = 55; k <= 67; k += 4) if (k >= u[0] && k < u[0] + n) VSC[k][3] -= g_v.dbgShadowZBias;
    } break;
    case OP_SET_PSC: { if (u[0] >= 256) break; const uint32_t n = std::min(u[1], 256 - u[0]); if (!memcmp(PSC[u[0]], p + 8, n * 16)) break; memcpy(PSC[u[0]], p + 8, n * 16); g_pscPart = true; g_pscLow = std::min(g_pscLow, u[0]); g_pscTop = std::max(g_pscTop, (u[0] + n + 15) & ~15u); } break;
    case OP_SET_VS: if (curVS != u[0]) { curVS = u[0]; g_stateGen++; } break;
    case OP_SET_PS: if (curPS != u[0]) { curPS = u[0]; g_stateGen++; } break;
    case OP_SET_DECL: g_stateGen += curDecl != u[0] || u[0] && curFVF; curDecl = u[0]; if (u[0]) curFVF = 0; break;
    case OP_SET_FVF: g_stateGen++; curFVF = u[0]; curDecl = 0; break;
    case OP_SET_STREAM: if (u[0] < 16) STREAM[u[0]] = {u[1], u[2], u[3]}; break;
    case OP_SET_FREQ: if (u[0] < 16 && FREQ[u[0]] != u[1]) { FREQ[u[0]] = u[1]; g_stateGen++; } break;
    case OP_SET_INDICES: curIB = u[0]; break;
    case OP_DRAW_IDX: if (r7h::g_eng) return false; upFlush(); g_quickCall = true; execDrawIdx(*(const DrawIdxRec*)p); g_quickCall = false; afterDraw(); break;
    case OP_DRAW: if (r7h::g_eng) return false; upFlush(); execDraw(u[0], u[1], u[2]); afterDraw(); break;
    default: return false;
    }
    if (g_lean < 2) g_r7sDec.observe(r); ++g_opCount[r->op]; return true;
}
static void routeRec(const Rec* r) {
    if (g_lean && !g_scLevel && r->op < OP_COUNT && fastRec(r)) return;
    if (g_scLevel >= 2 && !g_scf) scOpen();
    routeRecInner(r);   // synth's ops for a draw are written while it is handled, so they land before the draw record
    if (g_scf && !((r->op == r7g::GOP_SYS || r->op == r7g::GOP_DRAW) && !(r->flags & r7g::GF_SYNTH))) scAppend(r, r->size);
}
static void routeRecInner(const Rec* r) {
    g_stateGen++;
    if (r->op >= OP_OCEAN_SPECTRUM && r->op <= OP_OCEAN_DROP) {   // R9/V5 ocean records (B1 shadow)
        if (g_traceRec) traceAppend(r, r->size);
        oc::op(r); return;
    }
    if (r->op >= r7g::GOP_FIRST && r->op < r7g::GOP_LAST_) {   // B2 engine group ops (r7g_ipc.h)
        if (g_traceRec) traceAppend(r, r->size);
        r7gh::onEngine(r); return;
    }
    if (r->op >= r7::EOP_FIRST && r->op < r7::EOP_LAST_) {   // R7.2 engine-level records (S0: shadow EOP_DRAW)
        if (g_traceRec) traceAppend(r, r->size);
        r7h::onEngine(r); return;
    }
    if (r7s::Decoder::handles(r->op)) {   // B1 R7.3 static mesh by id: expanded to D3D9 records + EOP_DRAW
        g_r7sRecs++; g_r7sBytes += r->size;
        g_r7sDec.expand(r); return;
    }
    if (r->op >= OP_COUNT) {   // a newer DLL's record (R7 engine-level ops 0x100..): skip it by its size, keep going
        if (r->op == fp::OP_FP_RANGE || r->op == fp::OP_FP_FRAME || r->op == fp::OP_FP_CASCADE) {   // frame packet (bsp_r4host_fp.inl); traced like the other ops
            if (g_traceRec) traceAppend(r, r->size);
            fphost::onRecord(r); return;
        }
        if (r->op == pt::OP_PT_DEF || r->op == pt::OP_PT_QUADS) { pthost::onRecord(r); return; }
        if (r->op == wake::OP_SHIP_WAKE) { if (g_traceRec) traceAppend(r, r->size); wakeh::onRecord(r); return; }
        if (r->op == seasc::OP_SEA_SCENE) { if (g_traceRec) traceAppend(r, r->size); v5::seaOnRecord(r); return; }   // J3: the mission's scene (sea colours)
        if (r->op == weatherfx::OP_WEATHER_FX) { if (g_traceRec) traceAppend(r, r->size); rainfx::onRecord(r); return; }   // V4 rain / lightning
        if (r->op == island::OP_ISLAND_LIFE) { if (g_traceRec) traceAppend(r, r->size); islandh::onRecord(r); return; }   // island life J8
        if (r->op == splash::OP_SPLASH_FOAM) { if (g_traceRec) traceAppend(r, r->size); wakeh::onSplash(r); return; }   // V6 22/12: splash foam seeds
        if (r->op == hulldecal::OP_HULL_DECALS) { if (g_traceRec) traceAppend(r, r->size); hdecal::onRecord(r); return; }   // hull damage decals
        if (r->op == farmk::OP_FAR_MARKS) { if (g_traceRec) traceAppend(r, r->size); farmarksh::onRecord(r); return; }   // max_altitude2
        if (r->op == nl::OP_NIGHT_LIGHT) { if (g_traceRec) traceAppend(r, r->size); nightl::onRecord(r); return; }   // night lights 22/12
        if (r->op == flagpk::OP_FLAG_INST || r->op == flagpk::OP_FLAG_TEX || r->op == flagpk::OP_FLAG_VIEW) { if (g_traceRec) traceAppend(r, r->size); flagsh::onRecord(r); return; }   // vflag
        if (r->op == OP_HOST_STATE) {   // trace only (traceBegin): restore a host pass's state
            const uint8_t* p = (const uint8_t*)(r + 1); const size_t n = r->size - sizeof(Rec); uint32_t kind = 0; if (n >= 4) memcpy(&kind, p, 4);
            if (kind == HOST_STATE_WAKE) wakeh::stateLoad(p + 4, n - 4); else if (kind == HOST_STATE_V5) v5::stateLoad(p + 4, n - 4);
            return;
        }   // ship wake S0   // becomes an OP_UPLOAD_BUF (traces hold that one)
        WARN_ONCE("op" + std::to_string(r->op), "unknown record op 0x%X (%u bytes) skipped: DLL newer than this host?", r->op, r->size);
        return;
    }
    LARGE_INTEGER q0, q1; QueryPerformanceCounter(&q0);
    g_r7sDec.observe(r);   // R7.3: binding mirror of the decoder = what the host has
    dispatch(r);
    QueryPerformanceCounter(&q1); g_opTime[r->op] += q1.QuadPart - q0.QuadPart; g_opCount[r->op]++;
}

// Adapter choice: a PC with an iGPU and a dGPU must not render on whatever D3D11CreateDevice(nullptr) takes first (the adapter of the primary
// display, the iGPU when the monitor is plugged into the motherboard). Order: BSP_ADAPTER=<part of the name> (read once), else the system's
// HIGH_PERFORMANCE answer (IDXGIFactory6), else the adapter with the most dedicated video memory. Software adapters (WARP) are skipped.
// Every adapter and the choice are logged ("adapter: using ..."; tools/checks/adapter_check.py pins both).
static std::string adapterName(const DXGI_ADAPTER_DESC1& d) { char nm[128] = {}; WideCharToMultiByte(CP_UTF8, 0, d.Description, -1, nm, sizeof nm, nullptr, nullptr); return nm; }
static ComPtr<IDXGIAdapter1> hostPickAdapter() {
    static const std::string forced = [] { char v[128] = {}; GetEnvironmentVariableA("BSP_ADAPTER", v, sizeof v); return std::string(v); }();
    ComPtr<IDXGIFactory1> f1;
    if (FAILED(CreateDXGIFactory1(IID_PPV_ARGS(&f1)))) { Log("adapter: CreateDXGIFactory1 failed, default adapter"); return nullptr; }
    ComPtr<IDXGIAdapter1> byName, byMem, preferred; SIZE_T mostMem = 0;
    ComPtr<IDXGIFactory6> f6;
    if (SUCCEEDED(f1.As(&f6))) f6->EnumAdapterByGpuPreference(0, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&preferred));
    for (UINT i = 0;; ++i) {
        ComPtr<IDXGIAdapter1> a;
        if (f1->EnumAdapters1(i, &a) == DXGI_ERROR_NOT_FOUND) break;
        DXGI_ADAPTER_DESC1 d; a->GetDesc1(&d);
        const bool soft = (d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) != 0;
        const std::string nm = adapterName(d);
        Log("adapter %u: %s, %llu MB dedicated%s", i, nm.c_str(), (unsigned long long)(d.DedicatedVideoMemory >> 20), soft ? " (software, skipped)" : "");
        if (soft) continue;
        if (!byName && !forced.empty() && nm.find(forced) != std::string::npos) byName = a;
        if (d.DedicatedVideoMemory > mostMem || !byMem) { byMem = a; mostMem = d.DedicatedVideoMemory; }
    }
    const char* why = "BSP_ADAPTER";
    ComPtr<IDXGIAdapter1> pick = byName;
    if (!pick) { pick = preferred; why = "high-performance"; }
    if (!pick) { pick = byMem; why = "most video memory"; }
    if (!pick) return nullptr;
    DXGI_ADAPTER_DESC1 d; pick->GetDesc1(&d);
    Log("adapter: using %s (%s)", adapterName(d).c_str(), why);
    return pick;
}

#include "shader_prewarm.inl"   // every shader of the session, made before play (hh::prewarmStart / beforePlay / prewarmStop)
// device + tables + [v] options (main and the lib). ext: share the caller's device (its immediate context then carries
// this renderer's state between Submit calls: the caller must set its own state again before it draws).
static bool hostInitDevice(const std::string& vArg, ID3D11Device* ext) {
    if (ext) { dev = ext; ext->GetImmediateContext(&ctx); Log("device: the caller's (shared)"); }
    else {
        D3D_FEATURE_LEVEL fl = D3D_FEATURE_LEVEL_11_0;
        ComPtr<IDXGIAdapter1> pick = hostPickAdapter();   // null = the old behaviour (default adapter), logged
#ifndef _WIN32
        {   // RT phase 2: DXVK enables the ray-query extensions only when asked before the device (patched DXVK, renderer/rt_vk/dxvk_rt_patch.py)
            const std::string o = "," + vArg; const size_t at = o.find(",rt=");
            if (at != std::string::npos && at + 4 < o.size() && o[at + 4] >= '1' && o[at + 4] <= '9') setenv("DXVK_BSP_RT", "1", 0);
        }
#endif
        if (FAILED(D3D11CreateDevice(pick.Get(), pick ? D3D_DRIVER_TYPE_UNKNOWN : D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, &fl, 1, D3D11_SDK_VERSION, &dev, nullptr, &ctx))) { Log("D3D11CreateDevice failed"); return false; }
#ifdef _WIN32   // linux_native R3: on Linux dxgi is DXVK-native's libdxvk_dxgi.so, linked by the build
        // DX11 10/12: dxgi.dll must be the system one (a wrapper next to the game exe = log it and stop, never die silently)
        wchar_t dp[MAX_PATH] = {}, sys[MAX_PATH] = {};
        if (HMODULE dm = GetModuleHandleW(L"dxgi.dll")) GetModuleFileNameW(dm, dp, MAX_PATH);
        GetSystemDirectoryW(sys, MAX_PATH);
        const fs::path dpp(dp);
        Log("dxgi=%ls", dp[0] ? dp : L"(not loaded)");
        if (!dp[0] || _wcsicmp(dpp.parent_path().c_str(), sys) != 0) { Log("dxgi.dll is not the System32 one (%ls): stop, the DLL falls back to D3D9", dp); return false; }
#endif
    }
    loadShaderDB(); loadPassMap(); initFixed(); initCbRing(); resetState(true);
    depthPackCheck();
    if (!vArg.empty()) parseV(vArg); else fogSkirtCheck();   // skyband: the fog skirt line also without [v]
    thin::init();   // after parseV: probe + log line
    if (g_v.shadowCull || g_v.cullAll || g_v.cullStat) loadVsRegs();
    hh::prewarmStart();   // last: every option that changes a shader is known
    return true;
}

// end of a session: summaries to the log (main and the lib)
static void hostExit() {
    oc::snapWorkerStop();
    pthost::logLine(true);
    fphost::exitSummary();   // frame packet: BSPCHECK fp_host_* line, hostOpen = 0, caps bit cleared
    thin::summary();
    if (g_traceRec) traceEnd();
    scClose();
    if (g_gpuProf) { gpuFlush(true); if (g_gpuOverflow) Log("gpuprof: %u stamps over the %u/frame limit (charged to the previous pass)", g_gpuOverflow, kGpuMaxStamps); }
    H->hostPresenting = 0; MemoryBarrier(); H->hostReady = 0;
    r7post::summary();
    tmp::summary(); pictureCheck();
    wrg::summary();
    nightl::summary();
    if (audit::frames) audit::summary();
    ftime::summary(); scull::statReport(); if (g_lean) Log("lean: %llu of %u draws took the quick way", (unsigned long long)g_quickDraws, g_drawn);
    r7gh::summary(true);   // B2 (own line: keeps the next lines identical to upstream / ocean_v5)
    hh::prewarmStop();
    if (g_wnd && !g_ownTop) DestroyWindow(g_wnd);
    Log("exit: frames %u, draws %u, skipped %u, presented into game %u", g_frame, g_drawn, g_skipped, H->framesPresented);
    {   // L 10/12 (coordinator / DX11 / ocean-64): one key=value line for the pipeline's numeric checks (BSPCHECK)
        uint64_t fb = 0; for (int g = 1; g < r7g::G_COUNT; g++) fb += r7gh::g_st[g].fallback;
        Log("BSPCHECK host_frames=%u host_draws=%u host_skipped=%u presented=%u shaders_classified=%d r7_fallback=%llu synth_draws=%llu synth_check_draws=%llu synth_differ=%llu white_rect=%llu white_small=%llu ocean_v5_on=%d ocean_v5_draws=%u ocean_v5_ps_bytes=%zu",
            g_frame, g_drawn, g_skipped, H->framesPresented, r7gh::g_classified, (unsigned long long)fb, (unsigned long long)r7gh::g_synthOps,
            (unsigned long long)r7gh::g_scDraws, (unsigned long long)(r7gh::g_scDraws - r7gh::g_scEqual), (unsigned long long)wrg::g_events,
            (unsigned long long)wrg::g_smallEvents, int(g_v.oceanV5), v5::g_v5Draws, sizeof g_psOceanV5);
    }
    for (auto& s : g_skipWhy) Log("  skip %-50s %d", s.first.c_str(), s.second);
    if (g_v.sceneCull == 1) scull::frameEnd(true);
    oc::summary(true); r7h::summary(true); r7sSummary(); thd::report(); v5::summary(); wakeh::summary(); rainfx::summary(); islandh::summary(); sky::summary(); hdecal::summary(); flagsh::summary(); farmarksh::summary();
    if (oc::g_snap) { UnmapViewOfFile(oc::g_snap); oc::g_snap = nullptr; }
    sc::report();   // linux_native R2: shader cache line (only when BSP_SHADER_CACHE is set, or on Linux)
}

#ifndef BSP_R4_LIB
// the whole host program. bsp_r4host.exe: main() below. BSP.exe in mode s2 (x64_s2s3_1312): a thread calls it, lib/bsp_r4ring.h
static int hostMain(int argc, char** argv) {
    uint32_t pid = 0; bool pre = false, analysisArg = false; std::string vArg;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a == "--pid" && i + 1 < argc) pid = (uint32_t)strtoul(argv[++i], nullptr, 10);
        else if (a == "--analysis" && i + 1 < argc) { g_analysis = argv[++i]; analysisArg = true; }
        else if (a == "--precompile") pre = true;
        else if (a == "--trace" && i + 1 < argc) { g_traceOn = true; g_traceArg = argv[++i]; }
        else if (a == "--trace-frames" && i + 1 < argc) g_traceFrames = std::max(1u, (uint32_t)strtoul(argv[++i], nullptr, 10));
        else if (a == "--trace-start" && i + 1 < argc) g_traceStartFrame = _strtoi64(argv[++i], nullptr, 10);
        else if (a == "--bench") { g_benchMode = true; v5::syncReadback = true; }            // replay of a trace: no dumps after captures, own window off screen
        else if (a == "--vsync") g_benchVsync = true;
        else if (a == "--gpuprof" && i + 1 < argc) g_gpuCsvPath = argv[++i];   // "auto" = <host dir>\gpuprof_<game pid>.csv
        else if (a == "--v" && i + 1 < argc) vArg = argv[++i];                 // luong V options
    }
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    char exe[MAX_PATH]; GetModuleFileNameA(nullptr, exe, MAX_PATH);
    fs::path exeDir = fs::path(exe).parent_path();
    pickAnalysisDir(exeDir, analysisArg);   // before the releases\ adjustment below: the folder the exe really is in
    pickOutDir();
    if (exeDir.parent_path().filename() == "releases") exeDir = exeDir.parent_path().parent_path();   // frozen r4host\releases\<stamp>\ build: log where the tools look
    fs::path logp = exeDir / "bsp_r4host.log";
    logOpen(_wfsopen(logp.c_str(), L"ab", _SH_DENYNO));
    Log("---- bsp_r4host start pid=%u analysis=%s (%s) out=%s (%s)", pid, g_analysis.string().c_str(), g_analysisFrom, g_out.string().c_str(), g_outFrom);
    if (pre) { precompileAll(); return 0; }
    if (!pid) { Log("usage: bsp_r4host --pid <game pid> | --precompile"); return 2; }
    char nm[64];
    sprintf_s(nm, "Local\\bsp_r4_ring_%u", pid);
    HANDLE map = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, nm);
    if (!map) { Log("cannot open %s (%lu)", nm, GetLastError()); return 1; }
    auto* base = (uint8_t*)MapViewOfFile(map, FILE_MAP_ALL_ACCESS, 0, 0, 0);
    H = (R4Header*)base;
    if (!base || H->magic != kMagic || H->version != kVersion) { Log("bad shared header"); return 1; }
    g_data = base + H->headerBytes;
    const uint32_t size = H->dataBytes, mask = size - 1;
    sprintf_s(nm, "Local\\bsp_r4_data_%u", pid); HANDLE evData = OpenEventA(SYNCHRONIZE, FALSE, nm);
    sprintf_s(nm, "Local\\bsp_r4_space_%u", pid); HANDLE evSpace = OpenEventA(EVENT_MODIFY_STATE, FALSE, nm);
    HANDLE game = OpenProcess(SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);   // DX11 11/12: + query, for the exit code
    {   // [v] keys the DLL does not pass on: the host reads them from bsp_ultra.ini next to the game exe (no DLL rebuild per option)
        //   shadow_zbias=N  receiver shadow bias N/10000 (08/12: 20 removes the self-shadow acne on the Burke, user approved)
        char gexe[MAX_PATH] = {}; DWORD gn = MAX_PATH;
        if (HANDLE q = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) { QueryFullProcessImageNameA(q, 0, gexe, &gn); CloseHandle(q); }
        if (gexe[0]) {
            const std::string ini = (fs::path(gexe).parent_path() / "bsp_ultra.ini").string();
            hh::readIni(ini);
            //   08/12 18:25: also V7 (scale, sharp, upscaler, cas), deck blur (lodbias, dof), shipmetal, shadow_cull: the DLL
            //   passes only preset/aniso/soft/tonemap/a2c/msaa/aa, so these did nothing in the game before (replay passes --v itself)
            thd::g_dir = fs::path(gexe).parent_path() / "_ultra_tools" / "texhd";
            // [v] host keys + [r7] groups through the shared reader (shared4_vini.h: same keys, order and parsing as native64;
            // [r7] values parsed by the DLL's rule r7g::ParseMode). Same log lines as before, one per entry taken
            const std::string hostV = r4vini::R4VHostPart(ini.c_str(), [&](const char* k, int x, const char* raw) {
                if (raw) Log("r7g: from %s: [r7] %s=%s", ini.c_str(), k, raw); else Log("V: from %s: %s=%d", ini.c_str(), k, x); });
            if (!hostV.empty()) vArg += (vArg.empty() ? "" : ",") + hostV;
        }
    }
    if (!hostInitDevice(vArg, nullptr)) return 1;
    if (!g_gpuCsvPath.empty()) gpuOpen(g_gpuCsvPath == "auto" ? (exeDir / ("gpuprof_" + std::to_string(pid) + ".csv")).string() : g_gpuCsvPath);
    g_presentMode = H->presentMode == 1; H->hostPresenting = 0; msaaStart();
    if (H->nullDevice) {   // R6: read-back channel for static buffers the DLL freed (created by the game side before the host starts)
        sprintf_s(nm, "Local\\bsp_r4_rb_%u", pid);
        if (HANDLE rb = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, nm)) g_rbView = (uint8_t*)MapViewOfFile(rb, FILE_MAP_ALL_ACCESS, 0, 0, kReadbackBytes);
        H->hostReadback = g_rbView ? 1u : 0u;
        Log("read-back channel %s", g_rbView ? "on (CPU copies of static buffers kept)" : "not available (game DLL without R6 read-back)");
    }
    g_r7sDec.init(&g_r7sSink);
    H->reserved[r7s::kHostCapsIndex] |= wake::kHostCapForgetWorld;
    if (g_v.oceanV5Wake) H->reserved[r7s::kHostCapsIndex] |= wake::kHostCapShipWake;   // ship wake: the module sends its list only to a host that draws it
    if (g_v.oceanV5Region) H->reserved[r7s::kHostCapsIndex] |= seasc::kHostCapSeaScene;   // J3: the module sends the scene only to a host that colours the sea by it
    if (rainfx::on()) H->reserved[r7s::kHostCapsIndex] |= weatherfx::kHostCapWeatherFx;   // V4 rain / lightning: ring.cpp sends the weather only then
    H->reserved[r7s::kHostCapsIndex] |= islandh::caps();   // island life: wind (foliage) / birds, as the keys and the device allow
    if (g_v.oceanV5SplashFoam) H->reserved[r7s::kHostCapsIndex] |= splash::kHostCapSplashFoam;   // V6 22/12: splash foam seeds only to a host that writes them
    if (hdecal::on()) H->reserved[r7s::kHostCapsIndex] |= hulldecal::kHostCapHullDecals;   // hull damage decals: the game sends its decals only then
    if (g_v.nightLights) H->reserved[r7s::kHostCapsIndex] |= nl::kHostCapNightLight;   // night lights 22/12: lights only to a host that draws them
    // L20.10: the cap only when the flag pass is really ready (shaders from the compiler / the Linux shader cache, buffers, texture array): with the
    // cap set the game stops its own cloth and draws no flag, so a host that cannot draw them must not ask for them (then the game's flags stay)
    H->reserved[r7s::kHostCapsIndex] |= farmarksh::caps();   // max_altitude2: this host keeps bursts and far planes visible ([aa_aids])
    if (flagsh::init()) H->reserved[r7s::kHostCapsIndex] |= flagpk::kHostCapFlags;   // vflag: this host draws the flags the module "flags" sends ([flags] flags_gpu=1)
    else Log("flags: GPU flag pass NOT available on this device / shader cache: the game keeps its own cloth flags");
    H->reserved[r7s::kHostCapsIndex] |= r7s::kHostCapR7s | r7s::kHostCapState | pt::kHostCapParticles;   // R7.3: this host expands SOP_* (r7s_ipc.h handshake); R7.4a (DX11 09/12): + SD_STATE material state
    fphost::tryOpen();   // frame packet: + fp::kHostCapFramePacket only when the DLL made "Local\bsp_fp_<pid>" (retried at frame ends)
    H->hostPid = GetCurrentProcessId(); MemoryBarrier(); H->hostReady = 1;
    Log("attached to game pid %u, ring %u MB, %s", pid, size >> 20, H->nullDevice ? "NULL DEVICE: the only renderer, present into the game window (R5b)" :
        g_presentMode ? "PRESENT into the game window (R5)" : "mirror window (R4)");
    uint32_t rpos = H->readPos, lastPub = rpos; DWORD lastStat = GetTickCount();
    while (!g_quit) {
        MSG m; while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) { TranslateMessage(&m); DispatchMessageW(&m); }
        const uint32_t w = H->writePos; MemoryBarrier();
        if (rpos == w) {
            if (game && WaitForSingleObject(game, 0) != WAIT_TIMEOUT) {
                DWORD code = 0; const BOOL ok = GetExitCodeProcess(game, &code);   // 1 = the exe's own unhandled filter (0x4255C0), 3 = its watchdog (0x4258D0)
                if (ok) Log("game exited, exit code %lu (0x%08lX)", code, code); else Log("game exited (exit code unknown, error %lu)", GetLastError());
                break;
            }
            WaitForSingleObject(evData, 10); continue;
        }
        const DWORD t0 = GetTickCount();
        while (rpos != w && GetTickCount() - t0 < 30) {
            const Rec* r = (const Rec*)(g_data + (rpos & mask));
            if (r->size < sizeof(Rec) || (r->size & 7) || r->op == 0 || r->size > size) { Log("ring corrupt at %u (op %u size %u) - stopping", rpos, r->op, r->size); g_quit = true; break; }
            routeRec(r);   // N3 (09/12): shared with the in-process lib (BSP_R4_LIB)
            rpos += r->size;
            if (rpos - lastPub > (1u << 20) || r->op == OP_FRAME_END) { MemoryBarrier(); H->readPos = rpos; lastPub = rpos; SetEvent(evSpace); }
        }
        MemoryBarrier(); H->readPos = rpos; lastPub = rpos; SetEvent(evSpace);
        if (GetTickCount() - lastStat > 10000) {
            lastStat = GetTickCount(); if (g_nanWatch > 0) nanWatchReport(); Log("frame %u, draws %u (last frame %u), skipped %u, game frames %u dropped %u%s", g_frame, g_drawn, g_frameDraws, g_skipped, H->framesProduced, H->framesDropped,
                                           g_hiddenSkipped ? (", GPU ops of hidden frames skipped " + std::to_string(g_hiddenSkipped)).c_str() : "");
            r7gh::summary(false);
            if (g_v.shadowCull) Log("  R7.1 shadow cull: %llu of %llu tested casters culled (%zu boxes cached)", (unsigned long long)g_shadowCulled, (unsigned long long)g_shadowTested, g_boxes.size());
            // CPU profile of the last window: ms per frame spent in each op (top 6)
            LARGE_INTEGER fq; QueryPerformanceFrequency(&fq);
            const uint32_t frames = std::max(1u, g_frame - g_profFrame0); g_profFrame0 = g_frame;
            std::vector<std::pair<long long, int>> v; long long tot = 0;
            for (int i = 0; i < OP_COUNT; i++) { if (g_opTime[i]) v.push_back({g_opTime[i], i}); tot += g_opTime[i]; }
            std::sort(v.rbegin(), v.rend());
            std::string s; for (size_t i = 0; i < v.size() && i < 6; i++) { char b[64]; sprintf_s(b, "  op%d %.2fms/%u", v[i].second, 1000.0 * v[i].first / fq.QuadPart / frames, g_opCount[v[i].second] / frames); s += b; }
            Log("  cpu %.2f ms/frame over %u frames:%s", 1000.0 * tot / fq.QuadPart / frames, frames, s.c_str());
            if (g_segN) { const double k = 1e6 / fq.QuadPart / g_segN;
                Log("  prepareDraw us/draw: shaders+layout %.2f, targets %.2f, ia/vs/ps/cb %.2f, textures %.2f, om %.2f", g_seg[0] * k, g_seg[1] * k, g_seg[2] * k, g_seg[3] * k, g_seg[4] * k); }
            memset(g_seg, 0, sizeof g_seg); g_segN = 0;
            if (g_gpuProf && g_gpuWinN) {   // GPU ms per frame by group over the window
                std::string s; for (int i = 0; i < PG_COUNT; i++) if (g_gpuWin[i] / g_gpuWinN >= 0.005) { char b[48]; sprintf_s(b, "  %s %.2f", kGroupName[i], g_gpuWin[i] / g_gpuWinN); s += b; }
                Log("  gpu %.2f ms/frame over %u frames:%s%s  (MSAA resolves %u, cached %u)", g_gpuWin[PG_COUNT] / g_gpuWinN, g_gpuWinN, s.c_str(), g_gpuDisjoint ? "  (disjoint frames dropped)" : "", g_resolves, g_resolvesSaved);
                memset(g_gpuWin, 0, sizeof g_gpuWin); g_gpuWinN = 0;
            }
            memset(g_opTime, 0, sizeof g_opTime); memset(g_opCount, 0, sizeof g_opCount);
        }
    }
    r4perfh::shutdown();
    hostExit();
    return 0;
}
#ifdef BSP_R4_RINGLIB
#include "lib/bsp_r4ring_impl.inl"
#else
int main(int argc, char** argv) {
    SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_SYSTEM32);   // before any d3d11 / d3dcompiler call (see the delay-load note at the top)
    SetProcessDPIAware();   // R5: sizes of the game window in real pixels
    return hostMain(argc, argv);
}
#endif
#else
#include "lib/bsp_r4lib_impl.inl"   // N3: in-process API (lib/bsp_r4lib.h), no ring, no IPC
#endif
