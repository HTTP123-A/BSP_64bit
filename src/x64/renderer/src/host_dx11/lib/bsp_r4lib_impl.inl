// bsp_r4lib_impl.inl - in-process API of the r4host renderer (lib\bsp_r4lib.h). Included at the end of bsp_r4host.cpp
// when it is built with /DBSP_R4_LIB (lib\build.ps1). Uses the host's own init / record routing / exit (routeRec,
// hostInitDevice, hostExit), so the lib and bsp_r4host.exe execute the same code for every record.
#include "bsp_r4lib.h"

static R4Header g_libHdr;   // stands in for the shared ring header: the renderer reads its present / MSAA settings and
                            // writes its progress (framesConsumed, hostPresenting) here. Nothing else ever reads it.

namespace bsp_r4 {
static bool s_on, s_done;
static uint64_t s_recs, s_bad;

bool Init(const InitDesc& d) {
    if (s_on) return true;
    if (s_done) return false;   // static renderer state: one session per process
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);   // WIC (PNG captures); a caller that already chose STA keeps it (RPC_E_CHANGED_MODE is fine)
    if (d.analysisDir && *d.analysisDir) g_analysis = d.analysisDir;
    if (!g_logf) logOpen(_wfsopen(d.logPath && *d.logPath ? d.logPath : L"bsp_r4lib.log", L"ab", _SH_DENYNO));
    Log("---- bsp_r4lib start (in process, no ring / IPC), api %u, analysis=%s", kApiVersion, g_analysis.string().c_str());
    memset(&g_libHdr, 0, sizeof g_libHdr); H = &g_libHdr;
    H->magic = kMagic; H->version = kVersion; H->headerBytes = kHeaderBytes; H->gamePid = GetCurrentProcessId();
    H->msaaMax = std::max(1u, d.msaa); H->syncInterval = d.vsync ? 1 : 0;
    H->presentMode = d.window ? 1 : 0; H->gameWindow = (uint32_t)(uintptr_t)d.window;   // USER handles: low 32 bits are the handle
    g_benchMode = d.offscreen; g_benchVsync = d.vsync; v5::syncReadback = d.replay;
#ifndef _WIN32   // linux_p L4: the window is DXVK-native's HWND = SDL_Window* (64 bits, not a USER handle): the swap chain goes straight on it, as on
                 // BSP.exe's own window (g_ownTop); no window = off screen: no window and no swap chain at all, SavePNG reads the back buffer
    H->presentMode = 0; H->gameWindow = 0; g_ownTop = (HWND)d.window; if (!d.window) g_benchMode = true;
#endif
    if (!hostInitDevice(d.vOptions ? d.vOptions : "", (ID3D11Device*)d.device)) return false;
    g_presentMode = H->presentMode == 1; H->hostPresenting = 0; msaaStart();
    g_r7sDec.init(&g_r7sSink);
    H->reserved[r7s::kHostCapsIndex] |= r7s::kHostCapR7s | r7s::kHostCapState | pt::kHostCapParticles;
    if (g_v.oceanV5Wake) H->reserved[r7s::kHostCapsIndex] |= wake::kHostCapShipWake;   // ship wake S0/S1 (bsp_r4host_wake.inl)
    if (g_v.oceanV5Region) H->reserved[r7s::kHostCapsIndex] |= seasc::kHostCapSeaScene;   // J3: sea colour by scene (OP_SEA_SCENE)
    if (rainfx::on()) H->reserved[r7s::kHostCapsIndex] |= weatherfx::kHostCapWeatherFx;   // V4 rain / lightning (bsp_r4host_rainfx.inl)
    H->reserved[r7s::kHostCapsIndex] |= islandh::caps();   // island life J8 (bsp_r4host_birds.inl): wind / birds as keys and device allow
    H->reserved[r7s::kHostCapsIndex] |= farmarksh::caps();   // max_altitude2 (bsp_r4host_farmarks.inl): the linked-in renderer (boot.exe, Linux) says so too
    if (g_v.oceanV5SplashFoam) H->reserved[r7s::kHostCapsIndex] |= splash::kHostCapSplashFoam;   // V6 22/12: splash foam seeds (bsp_r4host_wake.inl wakeh::onSplash)
    if (hdecal::on()) H->reserved[r7s::kHostCapsIndex] |= hulldecal::kHostCapHullDecals;   // hull damage decals (bsp_r4host_hulldecal.inl)
    if (g_v.nightLights) H->reserved[r7s::kHostCapsIndex] |= nl::kHostCapNightLight;   // night lights 22/12 (bsp_r4host_night.inl)
    if (flagsh::init()) H->reserved[r7s::kHostCapsIndex] |= flagpk::kHostCapFlags;   // vflag: GPU flags (bsp_r4host_flags.inl); B20.8: the linked-in renderer of boot.exe says so too
    else Log("flags: GPU flag pass NOT available on this device / shader cache: the game keeps its own cloth flags");   // L20.10: no cap without a ready pass
    fphost::tryOpen();   // frame packet "Local\bsp_fp_<own pid>": + fp::kHostCapFramePacket only if a caller made it
    H->hostPid = GetCurrentProcessId(); H->hostReady = 1;
    #ifdef _WIN32
    Log("bsp_r4lib: ready, %s, MSAA cap x%u", d.window ? "present into the caller's window (child window)" : d.offscreen ? "own window off screen" : "own window", g_msaaMax);
#else
    Log("bsp_r4lib: ready, %s, MSAA cap x%u", d.window ? "swap chain on the caller's SDL window" : "off screen (no window, no swap chain)", g_msaaMax);
#endif
    s_on = true; return true;
}

size_t Submit(const void* data, size_t bytes) {
    if (!s_on || !data) return 0;
    if (audit::frames) audit::began=gpuQpc();
    const uint8_t* p = (const uint8_t*)data; size_t o = 0;
    while (o + sizeof(Rec) <= bytes) {
        const Rec* r = (const Rec*)(p + o);
        if (r->size < sizeof(Rec) || (r->size & 7) || r->op == 0 || r->size > bytes - o) {
            s_bad++; Log("bsp_r4lib: malformed record at +%zu (op %u size %u): rest of the batch (%zu bytes) dropped", o, r->op, r->size, bytes - o);
            break;
        }
        if (r->op != OP_WRAP) routeRec(r);
        s_recs++; o += r->size;
    }
    if (audit::frames) audit::replay+=gpuQpcMs(audit::began,gpuQpc());
    return o;
}

void Note(const char* text) {
    if (!s_on || !text) return;
    const size_t n = strlen(text);
    std::vector<uint64_t> b((AlignUp((uint32_t)(sizeof(Rec) + n + 1)) + 7) / 8, 0);
    Rec* r = (Rec*)b.data(); r->op = OP_NOTE; r->flags = 0; r->size = AlignUp((uint32_t)(sizeof(Rec) + n + 1));
    memcpy(r + 1, text, n + 1);
    routeRec(r);
}

void Pump() {
    if (!g_wnd) return;
    MSG m; while (PeekMessageW(&m, g_wnd, 0, 0, PM_REMOVE)) { TranslateMessage(&m); DispatchMessageW(&m); }
}

uint32_t FramesDone() { return s_on ? H->framesConsumed : 0; }

Stats GetStats() { Stats s; s.records = s_recs; s.badBatches = s_bad; s.frames = g_frame; s.draws = g_drawn; s.skipped = g_skipped; return s; }

bool GetTargets(void** device, void** context, void** rtv, uint32_t* width, uint32_t* height) {
    if (!s_on) return false;
    Res* r = nullptr; ID3D11RenderTargetView* v = rtvOf(kIdBackBuffer, false, &r);
    if (device) *device = dev.Get(); if (context) *context = ctx.Get(); if (rtv) *rtv = v;
    if (width) *width = r ? r->w11 : 0; if (height) *height = r ? r->h11 : 0;
    return v != nullptr;
}

bool SavePNG(const char* path) { if (!s_on || !path) return false; Res* bb = res(kIdBackBuffer); return bb && savePNG(bb, path); }

void Shutdown() {
    if (!s_on) return;
    r4perfh::shutdown(); hostExit(); g_wnd = nullptr;
    if (oc::g_snapThread) { oc::g_snapStop = 1; WaitForSingleObject(oc::g_snapThread, 3000); CloseHandle(oc::g_snapThread); oc::g_snapThread = nullptr; }   // G6.3: no thread of the renderer may outlive a session (r4session.cpp reset)
    if (ctx) { ctx->ClearState(); ctx->Flush(); }
    Log("bsp_r4lib: shutdown, %llu records, %llu malformed batches", (unsigned long long)s_recs, (unsigned long long)s_bad);
    x32::alog::flush();   // the session is over
    s_on = false; s_done = true;
}
}  // namespace bsp_r4
