// R4 shadow backend, 32-bit side (MIGRATE_MAP 6.7). CHUA THU trong game.
// Records every Direct3D 9 call of the game that changes what is drawn into a shared-memory ring (r4_ipc.h).
// The 64-bit bsp_r4host.exe replays it on Direct3D 11 with the SM5 shaders of R3 in a second window (R4) or, with
// [r4] present=1, inside the game window (R5: the game then skips its own D3D9 draws while the host shows frames).
// Hooks call the original first or last; the only changed results are: R5 skipped draws return D3D_OK, and a lock
// of a DYNAMIC vertex/index buffer returns a CPU mirror (copied to DXVK on Unlock). If the host is missing, dies or
// stalls, recording stops for the session and the game draws itself.
//
// Interception (no exe bytes on disk are changed):
//   0xA4C2A8  "jmp [0xCE23DC]" = the exe's import thunk for d3d9!Direct3DCreate9 (only reference to that IAT slot;
//             LAYERGUARD's cave 0xCE18C0 also ends with "jmp 0xA4C2A8"). Replaced in memory by "jmp Create9Hook".
//   IDirect3D9::CreateDevice, then the device and resource vtables (patched in place, once per class).
// Settings (bsp_ultra.ini):
//   [r4]
//   enabled=1
//   host=bsp_r4host.exe
//   ring_mb=64          ; power of two, 16..256 (address space of the game!)
//   wait_host_ms=15000  ; how long Direct3DCreate9 waits for the host window
//   present=0           ; R5: 1 = host presents into the game window (opt-in)
//   skip_d3d9=1         ; R5: skip the game's own D3D9 draws while the host presents
//   max_lead=2          ; R5: frames the game may run ahead of the host
//   capture_key=122     ; F11: D3D9 + DX11 image pair in r4_capture;  toggle_key=121 (F10): D3D9 draws on/off
//   null_device=0       ; R5b: 1 = no D3D9 device at all (r4null.cpp), the host is the only renderer (implies present=1)
//   null_system_d3d9=0  ; R5b: 1 = IDirect3D9 (caps/formats) from Windows' d3d9.dll instead of the game folder's
#define CINTERFACE
#define NOMINMAX
#include "entry_link.h"
#include "world_publish.h"   // C1 world mirror (world64_1412)
#include "world_shots_publish.h"   // projectiles + guns (world_projectiles)
#include "../../entry_x64/common/entry_ipc.h"
#include "ultra.h"
#include <d3d9.h>
#include "r4_ipc.h"
#include "r7_ipc.h"
#include "r7g_ipc.h"   // B2 (09/12): engine group ops terrain / weather / GUI / post
#include "r7groups.h"
#include "r7s_enc.h"    // R7.3 (B1, 09/12): compact engine draws, [r7] scene=1
#include "r7scene.h"
#include "load_prof.h"     // simcost_1412: [simprof] frame boundaries
#include "hitch_probe.h"   // D1 (09/12): [hitch] enabled=1 scopes, off = one global read
#include "r4_perf_ipc.h"   // claude3 perf_overlay (10/12): game numbers for the host's perf panel (CHUA THU in game)
#include "short_path.h"    // short_path_build_1312 (DX11 13/12): sp:: module API (modules/render_core)
#include "short_path_ops.h" // sp::Program / sp::Recorder: this file is the recorder (CHUA THU in game)
#include "r4rec_fast.h"     // frame_cost_1312: [r4] fast_rec id tables (CHUA THU in game)
#include "../../shared/particle_packet.h"   // particles64_1412
#include "frame_packet.h"   // parallel_frame_1312: [frame_packet] shadow (fpk::), OP_FP_RANGE / OP_FP_FRAME (CHUA THU in game)
#include <cstring>
#include <cstdio>
#include <map>
#include <memory>
#include <new>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <xmmintrin.h>   // DX11 12/12 gui_tint_probe: _mm_getcsr

namespace ultra::r4null {
HRESULT CreateDevice(IDirect3D9* d3d, UINT adapter, D3DDEVTYPE type, HWND focus, DWORD flags, D3DPRESENT_PARAMETERS* pp, IDirect3DDevice9** out);   // r4null.cpp
uint8_t* DynMem(const void* vb, uint32_t* bytes);   // r4null.cpp
}
namespace ultra::r4shadow {
void SpFrame();                                  // short_path_build_1312: defined after r7rec, called at Present
void SpRecorderInstall(IDirect3DDevice9* dev);   // short_path_build_1312: from Hk_D3D_CreateDevice, under Lock
namespace {
using namespace r4;

// ------------------------------------------------------------------ ring (producer)
CRITICAL_SECTION g_cs;
// DX11 13/12: the render thread takes this lock for every recorded D3D9 call (about 0.7 ms per frame in the harbour view). It can't go away: loader threads create,
// fill and release buffers / textures through the same ring and the same encoder. [r4] light_lock=1: same rule (one thread at a time, the owner may enter again),
// but nested entries and leaving need no bus-locked instruction. 0 = the Windows critical section. Read once, before the first Lock.
int g_lightLock = -1;
volatile LONG g_lockOwner; int g_lockDepth;   // owner thread id, 0 = free; depth belongs to the owner
int g_lockWaitUs;   // [fast_particles] lock_wait_us (0 = off): how long light_lock keeps yielding before it sleeps
uint32_t QpcUs() { static const int64_t perUs = [] { LARGE_INTEGER q; QueryPerformanceFrequency(&q); return std::max<int64_t>(1, q.QuadPart / 1000000); }(); LARGE_INTEGER n; QueryPerformanceCounter(&n); return static_cast<uint32_t>(n.QuadPart / perUs); }
__declspec(noinline) void LockSlow(LONG me) {
    using DownFn = BOOLEAN(NTAPI*)();
    static const DownFn down = reinterpret_cast<DownFn>(GetProcAddress(GetModuleHandleA("ntdll.dll"), "RtlDllShutdownInProgress"));
    const uint32_t since = g_lockWaitUs > 0 ? QpcUs() : 0;
    for (unsigned i = 0;; ++i) {
        if (!g_lockOwner && !InterlockedCompareExchange(&g_lockOwner, me, 0)) return;
        if (i < 200) YieldProcessor();
        else if (i < 260 || (g_lockWaitUs > 0 && static_cast<int>(QpcUs() - since) < g_lockWaitUs)) SwitchToThread();   // [fast_particles] lock_wait_us: Sleep(1) costs 1-2 ms for a hold of a few dozen us
        else {
            if (down && down()) { InterlockedExchange(&g_lockOwner, me); g_lockDepth = 0; return; }   // the process is ending and the owner thread is gone: don't hang
            Sleep(1);
        }
    }
}
struct Lock {
    Lock() {
        if (g_lightLock <= 0) {
            if (!ultra::hitch::g_on) { EnterCriticalSection(&g_cs); return; }
            if (!TryEnterCriticalSection(&g_cs)) { HITCH_SCOPE(K_LOCK); EnterCriticalSection(&g_cs); }   // hitch_1412: contended wait only
            return;
        }
        const LONG me = static_cast<LONG>(__readfsdword(0x24));
        if (g_lockOwner == me) { ++g_lockDepth; return; }
        if (InterlockedCompareExchange(&g_lockOwner, me, 0)) { HITCH_SCOPE(K_LOCK); LockSlow(me); }   // hitch_1412: contended wait only
    }
    ~Lock() {
        if (g_lightLock <= 0) { LeaveCriticalSection(&g_cs); return; }
        if (g_lockDepth) { --g_lockDepth; return; }
        _ReadWriteBarrier(); g_lockOwner = 0;   // x86: a plain store releases
    }
    Lock(const Lock&) = delete; Lock& operator=(const Lock&) = delete;
};

// ---- short_path_build_1312 (DX11 13/12, CHUA THU in game): recorder side of the short draw path (short_path_ops.h).
// g_spGen = *sp::g_recorder.generation: bumped when a tracked native object is really destroyed (Destroyed), when a create
// returns an address still in the tables (reuse without a seen destroy: shaders and declarations have no destroy hook), on
// device Reset and at mission start / end. Packets built under an older value are rebuilt by the module.
// Capture (short_path=2): t_spCap = the Program of this thread's captureBegin; every device hook of an OpKind appends its
// call (kind + arguments as passed, constant data copied into consts) BEFORE calling the original, so the order is the call
// order. No capture anywhere = one global compare per hook (g_spCapOn).
volatile uint32_t g_spGen = 1;
volatile LONG g_spCapOn;
thread_local sp::Program* t_spCap;
thread_local uint32_t t_spCapDrop;   // ops / constants that did not fit: captureEnd appends one OK_NONE op with a = count
void SpGenBump() { InterlockedIncrement(reinterpret_cast<volatile LONG*>(&g_spGen)); }
void SpCapOp(uint8_t kind, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t g, const void* p) {
    sp::Program* q = t_spCap;
    if (!q) return;
    if (q->n < 0 || q->n >= sp::kMaxOps - 1) { ++t_spCapDrop; return; }   // the last slot stays free for the overflow marker
    sp::Op& o = q->op[q->n++];
    o.kind = kind; o.pad0 = o.pad1 = o.pad2 = 0; o.a = a; o.b = b; o.c = c; o.d = d; o.e = e; o.g = g; o.p = p;
}
void SpCapData(uint8_t kind, uint32_t a, uint32_t b, const float* src, uint32_t floats) {   // VSC / PSC (b = count), CLIP
    sp::Program* q = t_spCap;
    if (!q) return;
    if (!src) { SpCapOp(kind, a, b, 0, 0, 0, 0, nullptr); return; }
    if (q->n < 0 || q->n >= sp::kMaxOps - 1 || q->nConsts < 0 || floats > static_cast<uint32_t>(sp::kMaxConstFloats - q->nConsts)) { ++t_spCapDrop; return; }
    float* dst = q->consts + q->nConsts;
    memcpy(dst, src, floats * 4u);
    q->nConsts += static_cast<int>(floats);
    SpCapOp(kind, a, b, 0, 0, 0, 0, dst);
}
#define SP_CAP(...) do { if (g_spCapOn) SpCapOp(__VA_ARGS__); } while (0)
#define SP_CAPDATA(...) do { if (g_spCapOn) SpCapData(__VA_ARGS__); } while (0)

HANDLE g_map, g_evData, g_evSpace, g_host;
R4Header* H;
uint8_t* g_data;
uint32_t g_size, g_mask, g_wpos, g_published, g_maxPayload;
bool g_active, g_drop, g_csInit;
uint32_t g_frame, g_draws, g_frameBytes0;
// R5: [r4] present=1 -> the host shows its replay inside the game window; skip_d3d9=1 -> while it does, the game's own
// D3D9 draws are skipped (state, uploads, clears and copies still run). max_lead = frames the game may run ahead.
bool g_present, g_skipCfg, g_skipFrame;
uint32_t g_maxLead = 2;
int g_syncCfg = -1;           // [r4] sync: -1 = game's PresentationInterval, 0 = host presents without vsync, 1 = with
HWND g_focusWnd;
// R5b: [r4] null_device=1 -> the game's device is r4null.cpp (CPU only, no D3D9 runtime device): the host is the only
// renderer. g_nullCfg = asked for (read in Create9Hook), g_null = the current device is the null device.
bool g_nullCfg, g_null;

void* g_realCreate9;
const uint8_t* g_rbView;      // R6 read-back mapping (null device), see ReadBackBuffer
uint32_t g_rbSeq, g_rbCount, g_rbFail;

void Stop(const char* why) {
    if (!g_active) return;
    g_active = false;
    if (H) H->producerState = 2;
    Log("r4: recording stopped (%s) after %u frames", why, g_frame);
}

void Publish() {
    if (!H || g_published == g_wpos) return;
    MemoryBarrier();
    H->writePos = g_wpos;
    g_published = g_wpos;
    SetEvent(g_evData);
}

bool HostAlive() { return g_host && WaitForSingleObject(g_host, 0) == WAIT_TIMEOUT && !ultra::entry::HostFailed(); }   // HostFailed: BSP.exe in mode s2

bool WaitSpace(uint32_t need) {
    DWORD start = GetTickCount();
    while (g_size - (g_wpos - H->readPos) < need) {
        HITCH_SCOPE(K_RINGWAIT);   // ring full: only the waits are counted (hitch_1412: own kind, K_UPLOAD = the copies)
        Publish();
        WaitForSingleObject(g_evSpace, 20);
        if (!HostAlive()) { Stop("host process gone"); return false; }
        if (GetTickCount() - start > 5000) { Stop("host did not consume for 5 s"); return false; }
    }
    return true;
}

// ---- R7.3 (B1, 09/12, CHUA THU): compact engine draws ([r7] scene=1, r7s_enc.h / r7s_ipc.h). While on, the binding and
// constant calls (SetStreamSource/Freq, SetIndices, SetVertexDeclaration, SetFVF, Set*ShaderConstantF) only update the
// encoder's state; DrawPrimitive / DrawIndexedPrimitive go through it (one SOP_DRAW per engine draw, D3D9 records for the
// others); every other record passes Begin() below, which lets the encoder send pending differences first when that
// record depends on them (UP draws, Reset). All under g_cs. Only with a host that sets r7s::kHostCapsIndex bit 0.
r7s::Encoder* g_r7s;
bool g_r7sIn;                 // the encoder is writing (its own records skip the barrier)
uint8_t* Begin(uint16_t op, uint32_t payload);
struct R7sSink final : r7s::EncSink {
    uint8_t* begin(uint16_t op, uint32_t payload) override { return Begin(op, payload); }
} g_r7sSink;
struct R7sGuard { R7sGuard() { g_r7sIn = true; } ~R7sGuard() { g_r7sIn = false; } };
void R7sLogStats();

// ---- parallel_frame_1312 frame_packet (13/12, CHUA THU in game): objects the main thread put into the frame packet wait in ONE
// pending range; its OP_FP_RANGE record goes into the ring before ANY other record of the main thread, so the ring order is the
// old way's order. Begin and BeginSmall test fpk::g_pending first (one global load while [frame_packet] shadow=0: it stays 0).
// Only the main (presenting) thread flushes: the range is its own state, records of loader threads don't belong to the walk.
// The range record: pending cleared first (TakePending, no recursion), written with g_r7sIn forced on (no r7s barrier: the record
// reads no deferred state, the host saves / restores its state around the objects), the caller's g_r7sIn restored (the flush can
// happen inside an encoder write, before the encoder's first record of a draw).
void FpFlush() {   // render64_e2_1312: OP_FP_RANGE, then OP_FP_CASCADE when a cascade of the one-walk way is complete
    ultra::fpk::FlushRec r;
    while (ultra::fpk::TakePending(r)) {
        const bool was = g_r7sIn;
        g_r7sIn = true;
        if (uint8_t* p = Begin(r.op, r.bytes)) memcpy(p, r.payload, r.bytes);
        g_r7sIn = was;
    }
}
inline void FpFlushIfMain() { if (static_cast<uint32_t>(__readfsdword(0x24)) == ultra::fpk::g_mainTid) FpFlush(); }

// Reserve one record with `payload` bytes after the header; returns the payload pointer or nullptr.
uint8_t* Begin(uint16_t op, uint32_t payload) {
    if (ultra::fpk::g_pending) FpFlushIfMain();   // frame_packet: the pending range first (see FpFlush)
    if (!g_active) return nullptr;
    if (g_r7s && !g_r7sIn) { R7sGuard g; g_r7s->barrier(op); }
    // DX11 13/12: only finished records may be published. This stood after the reservation, so the host could read a big upload before its
    // bytes were copied in and got old ring contents (black sky side). Every earlier record is complete when Begin is called again.
    if (g_wpos - g_published > (1u << 18)) Publish();   // keep the host busy during big uploads
    const uint32_t need = AlignUp(sizeof(Rec) + payload);
    if (need > g_size / 4) { Log("r4: record op %u too large (%u bytes)", op, need); return nullptr; }
    uint32_t off = g_wpos & g_mask;
    if (g_size - off < need) {                          // pad to the end, continue at 0
        const uint32_t tail = g_size - off;
        if (!WaitSpace(tail)) return nullptr;
        Rec* w = reinterpret_cast<Rec*>(g_data + off); w->op = OP_WRAP; w->flags = 0; w->size = tail;
        g_wpos += tail; off = 0;
    }
    if (!WaitSpace(need)) return nullptr;
    Rec* r = reinterpret_cast<Rec*>(g_data + off); r->op = op; r->flags = 0; r->size = need;
    g_wpos += need;
    return reinterpret_cast<uint8_t*>(r + 1);
}

// R7.4a ([r7] scene_state=1 + kHostCapState): render / sampler state, texture and shader records of the tracked slots are
// deferred into the encoder (sent inside the next SOP_DRAW or as D3D9 records before any record that may depend on them)
void PutState(uint16_t op, std::initializer_list<uint32_t> v);
template <class T> T* BeginT(uint16_t op, uint32_t extra = 0) { return reinterpret_cast<T*>(Begin(op, sizeof(T) + extra)); }
void Put(uint16_t op, std::initializer_list<uint32_t> v) {
    if (uint8_t* p = Begin(op, static_cast<uint32_t>(v.size() * 4))) memcpy(p, v.begin(), v.size() * 4);
}
void PutState(uint16_t op, std::initializer_list<uint32_t> v) {
    if (g_r7s && g_active && g_r7s->stateOn()) {
        const uint32_t sl = r7s::Encoder::slotOf(op, v.begin());
        if (sl < r7s::kSlots) { g_r7s->state(sl, r7s::Encoder::valueOf(op, v.begin())); return; }
    }
    Put(op, v);
}

bool StartHost() {
    // x64_s2s3_1312, mode s2: BSP.exe has made the ring, the events and the read-back mapping under the same names and draws the
    // picture on a thread. Everything below is the same; only the size comes from its ring and no process is started.
    const bool inEntry = ultra::entry::HostRingOffered();
    char host[MAX_PATH];
    {
        char ini[MAX_PATH]; GetModuleFileNameA(nullptr, ini, MAX_PATH);
        char* s = strrchr(ini, '\\'); if (s) strcpy_s(s + 1, MAX_PATH - (s + 1 - ini), "bsp_ultra.ini");
        GetPrivateProfileStringA("r4", "host", "", host, MAX_PATH, ini);
    }
    if (!host[0] && !inEntry) { Log("r4: [r4] host= is empty"); return false; }
    if (!inEntry && ultra::entry::Active()) {   // finish8 REMOVE_OLD: never bsp_r4host.exe in the game's own window under BSP.exe
        const bspe::EntryBlock* eb = ultra::entry::Block();
        Log("ERROR r4: started by BSP.exe but its ring is not offered (mode %u, hostFlags 0x%X, hostReady %u): no bsp_r4host.exe of our own (old way, removed)",
            eb->h.mode, eb->h.hostFlags, eb->h.hostReady);
        return false;
    }
    uint32_t mb = static_cast<uint32_t>(IniInt("r4", "ring_mb", 64));
    mb = std::clamp(mb, 16u, 256u);
    uint32_t p2 = 16; while (p2 * 2 <= mb) p2 *= 2;
    g_size = p2 << 20; g_mask = g_size - 1;
    g_maxPayload = std::min<uint32_t>(4u << 20, g_size / 8);
    const DWORD pid = GetCurrentProcessId();
    char name[64];
    sprintf_s(name, "Local\\bsp_r4_ring_%lu", pid);
    g_map = inEntry ? OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, name) : CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, kHeaderBytes + g_size, name);
    if (!g_map) { Log("r4: CreateFileMapping failed %lu", GetLastError()); return false; }
    auto* base = static_cast<uint8_t*>(MapViewOfFile(g_map, FILE_MAP_ALL_ACCESS, 0, 0, 0));
    if (!base) { Log("r4: MapViewOfFile failed %lu (%u MB)", GetLastError(), p2); return false; }
    H = reinterpret_cast<R4Header*>(base); g_data = base + kHeaderBytes;
    if (inEntry) {
        if (H->magic != kMagic || H->version != kVersion || H->gamePid != pid || !H->dataBytes || (H->dataBytes & (H->dataBytes - 1))) {
            Log("r4: BSP.exe's ring is not usable (magic %08X version %u pid %u size %u)", H->magic, H->version, H->gamePid, H->dataBytes); return false;
        }
        g_size = H->dataBytes; g_mask = g_size - 1; g_maxPayload = std::min<uint32_t>(4u << 20, g_size / 8); p2 = g_size >> 20;
    } else memset(H, 0, sizeof *H);
    H->magic = kMagic; H->version = kVersion; H->headerBytes = kHeaderBytes; H->dataBytes = g_size; H->gamePid = pid;
    g_present = IniInt("r4", "present", 0) != 0;
    g_skipCfg = IniInt("r4", "skip_d3d9", 1) != 0;
    g_maxLead = static_cast<uint32_t>(std::clamp(IniInt("r4", "max_lead", 2), 1, 8));
    if (g_nullCfg) g_present = true;                    // null device: the host's picture is the only one
    H->presentMode = g_present ? 1u : 0u;
    H->nullDevice = g_nullCfg ? 1u : 0u;
    g_syncCfg = IniInt("r4", "sync", -1);   // -1 = as the game asks (PresentationInterval), 0 = never vsync, 1 = always
    H->syncInterval = g_syncCfg >= 0 ? static_cast<uint32_t>(g_syncCfg) : 1u;
    H->presentEvery = static_cast<uint32_t>(std::clamp(IniInt("r4", "present_every", 1), 1, 8));
    if (g_syncCfg >= 0 || H->presentEvery > 1) Log("r4: host present sync=%d, 1 of %u frames shown (speed-up)", g_syncCfg, H->presentEvery);
    H->msaaMax = static_cast<uint32_t>(std::clamp(IniInt("r4", "msaa", 8), 0, 16));   // host MSAA cap (the game asks for 8)
    if (g_nullCfg) {   // R6: read-back mapping (the host opens it at start and then sets H->hostReadback)
        sprintf_s(name, "Local\\bsp_r4_rb_%lu", pid);
        if (HANDLE rb = CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, kReadbackBytes, name))
            g_rbView = static_cast<const uint8_t*>(MapViewOfFile(rb, FILE_MAP_READ, 0, 0, kReadbackBytes));
    }
    sprintf_s(name, "Local\\bsp_r4_data_%lu", pid);  g_evData = CreateEventA(nullptr, FALSE, FALSE, name);
    sprintf_s(name, "Local\\bsp_r4_space_%lu", pid); g_evSpace = CreateEventA(nullptr, FALSE, FALSE, name);
    char cmd[MAX_PATH + 160];
    sprintf_s(cmd, "\"%s\" --pid %lu", host, pid);
    if (IniInt("r4", "trace", 0)) {   // benchmark trace (MIGRATE_MAP 6.10): F9 (trace_key) starts a segment of trace_frames frames
        char t[96]; sprintf_s(t, " --trace auto --trace-frames %d", std::max(1, IniInt("r4", "trace_frames", 1800)));
        strcat_s(cmd, t);
        const int start = IniInt("r4", "trace_start_frame", -1);
        if (start >= 0) { sprintf_s(t, " --trace-start %d", start); strcat_s(cmd, t); }
        Log("r4: trace enabled (host keeps a shadow of the scene; F9 = record %d frames)", IniInt("r4", "trace_frames", 1800));
    }
    if (IniInt("r4", "gpu_prof", 0)) {   // luong V step 0: host logs GPU ms per pass every 10 s, CSV gpuprof_<pid>.csv next to the host
        strcat_s(cmd, " --gpuprof auto"); Log("r4: GPU profile per pass on (gpuprof_%lu.csv)", pid);
    }
    {   // luong V: [v] preset=0..3 (off/Low/Med/High), per-item keys override (-1 = from the preset). All off by default.
        char v[128]; const int preset = IniInt("v", "preset", 0), aniso = IniInt("v", "aniso", -1), soft = IniInt("v", "soft_particles", -1), tone = IniInt("v", "tonemap", -1),
                  a2c = IniInt("v", "a2c", -1), vmsaa = IniInt("v", "msaa", -1);
        char aa[16] = {}; IniString("v", "aa", "", aa, sizeof aa);   // V4 post AA: off | fxaa (| smaa later)
        const int aaN = !_stricmp(aa, "fxaa") || !strcmp(aa, "1") ? 1 : !_stricmp(aa, "smaa") || !strcmp(aa, "2") ? 2 : aa[0] ? 0 : -1;
        if (preset > 0 || aniso >= 0 || soft >= 0 || tone >= 0 || a2c >= 0 || vmsaa >= 0 || aaN >= 0) {
            sprintf_s(v, " --v \"preset=%d,aniso=%d,soft=%d,tonemap=%d,a2c=%d,msaa=%d,aa=%d\"", preset, aniso, soft, tone, a2c, vmsaa, aaN); strcat_s(cmd, v);
            Log("r4: V options%s", v);
        }
    }
    STARTUPINFOA si{}; si.cb = sizeof si; PROCESS_INFORMATION pi{};
    if (inEntry) {
        g_host = OpenProcess(SYNCHRONIZE, FALSE, ultra::entry::LauncherPid());
        if (!g_host) { Log("r4: cannot open BSP.exe (%lu)", GetLastError()); return false; }
        const char* args = strstr(cmd, " --pid "); args = args ? strchr(args + 7, ' ') : nullptr;   // without the program name and --pid N
        ultra::entry::OfferPicture(args ? args : "");
        MemoryBarrier();
        H->producerState = bspe::kProducerOffer;
        Log("r4: BSP.exe draws (no bsp_r4host.exe)");
    } else {
    si.dwFlags = STARTF_USESHOWWINDOW; si.wShowWindow = SW_SHOWNOACTIVATE;   // never take the focus from the (fullscreen) game
    if (!CreateProcessA(nullptr, cmd, nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        Log("r4: cannot start host '%s' (%lu)", host, GetLastError()); return false;
    }
    CloseHandle(pi.hThread); g_host = pi.hProcess;
    }
    const DWORD wait = static_cast<DWORD>(IniInt("r4", "wait_host_ms", 15000)), t0 = GetTickCount();
    while (!H->hostReady) {
        if (!HostAlive()) { Log("r4: host exited during start"); return false; }
        if (GetTickCount() - t0 > wait) { Log("r4: host not ready after %lu ms", wait); return false; }
        Sleep(10);
    }
    H->producerState = 1;
    Log("r4: host pid %lu attached, ring %u MB, present %d skip_d3d9 %d max_lead %u null_device %d", H->hostPid, p2, g_present, g_skipCfg, g_maxLead, g_nullCfg);
    return true;
}

// ------------------------------------------------------------------ object tables (32-bit side only)
// mirror: CPU copy of a DYNAMIC vertex/index buffer. DXVK maps dynamic buffers in write-combined memory: reading the
// locked range back for the ring cost ~20 ms/frame in a mission (07/12). The game writes into the mirror instead;
// Unlock copies mirror -> DXVK (fast WC write) and mirror -> ring (cached read).
struct Obj { uint32_t id, type, w, h, d, levels, fmt, usage, pool, bytes; std::vector<uintptr_t> surfs; std::unique_ptr<uint8_t[]> mirror;
             uint8_t* base = nullptr; std::vector<uint8_t> sent;     // base/sent: null_verify_buffers (dynamic + re-locked static buffers, null device)
             uint32_t locks = 0; };
struct Surf { uint32_t id, res, face, level; };
struct LockRec { uint8_t* p; uint32_t pitch, slicePitch, res, face, level, l, t, r, b, front, back, fmt, isBuf, offset, bytes; uint8_t* real; };
std::unordered_map<uintptr_t, Obj> g_obj;      // textures, volume/cube textures, standalone surfaces, buffers
std::unordered_map<uintptr_t, Surf> g_surf;    // every surface the game used: texture levels and standalone
std::unordered_map<uintptr_t, uint32_t> g_sh, g_decl;
std::map<std::pair<uintptr_t, uint32_t>, LockRec> g_locks;
uint32_t g_nextId = kFirstId;
uint32_t g_rsKnown[8], g_rs[256];               // redundant-state filter (bit = value known)
std::unordered_map<uint32_t, uint32_t> g_ss;    // (sampler << 8 | type) -> value
uint32_t g_bbW, g_bbH;

uintptr_t K(const void* p) { return reinterpret_cast<uintptr_t>(p); }

// ---- parallel_frame_1312 frame_packet (CHUA THU in game): the device bindings as r4 ids (fpk::g_dev) for learning what an old-way
// shadow draw really bound (the renderer cache skips unchanged setters, so the state is kept across draws). Under the ring lock,
// only while fpk::g_track != 0 ([frame_packet] shadow != 0 and the ring started): otherwise one global test per setter.
// FpRetire: an r4 id is gone (destroy, or the address came back without a seen destroy: the SpGenBump sites).
inline void FpStream(uint32_t s, uint32_t id, uint32_t off, uint32_t stride) {
    if (ultra::fpk::g_track && s < 2) { ultra::fpk::g_dev.vb[s] = id; ultra::fpk::g_dev.vbOff[s] = off; ultra::fpk::g_dev.vbStride[s] = stride; }
}
inline void FpFreq(uint32_t s, uint32_t v) { if (ultra::fpk::g_track && s < 2) ultra::fpk::g_dev.freq[s] = v; }
inline void FpIndices(uint32_t id) { if (ultra::fpk::g_track) ultra::fpk::g_dev.ib = id; }
inline void FpDecl(uint32_t id) { if (ultra::fpk::g_track) ultra::fpk::g_dev.decl = id; }
inline void FpShader(bool pixel, uint32_t id) { if (ultra::fpk::g_track) (pixel ? ultra::fpk::g_dev.ps : ultra::fpk::g_dev.vs) = id; }
inline void FpTex(uint32_t st, uint32_t id) { if (ultra::fpk::g_track && st < 8) ultra::fpk::g_dev.tex[st] = id; }
inline void FpRetire(uint32_t id) { if (ultra::fpk::g_track) ultra::fpk::OnRetire(id); }

// ---- [r4] fast_rec (frame_cost_1312, 13/12, CHUA THU in game). Cheaper records of the per-draw setters on the render thread.
//   0 = today's path (default).
//   1 = SetTexture / SetStreamSource / SetIndices / SetVertex|PixelShader / SetVertexDeclaration find the id in flat tables
//       (r4rec_fast.h IdTable, copies of the ids in g_obj / g_sh / g_decl) instead of std::unordered_map::find, and the hot
//       records (setters, constants, draws, EOP_DRAW) are written with direct stores after one combined check (BeginSmall)
//       instead of Begin + initializer_list memcpy. Same ring bytes as 0 (recorder\test\recbench.cpp, trace-driven).
//   2 = like 1, and the old computation runs too: ids from the maps and the bytes Put would have written are compared with
//       what the fast path produced; differences counted, "BSPCHECK fastrec_bad=<n>" at exit (and every 1800 frames).
// Read once at install, before any device object exists, so the tables see every insert / erase of the maps (all under Lock).
// Out of memory in a table: fast_rec goes back to 0 for the session (the maps are always complete).
int g_fastCfg, g_fastRec;
r4fast::IdTable g_fObj, g_fSh, g_fDecl;
uint32_t g_readCache;                 // BeginSmall: last H->readPos seen (never ahead of the real one)
uint32_t g_fastBad; uint64_t g_fastChecks;
void FastSet(r4fast::IdTable& t, const void* p, uint32_t id) {
    if (!g_fastRec || t.set(K(p), id)) return;
    g_fastRec = 0;
    Log("r4: fast_rec off for this session (no memory for the id table), records as before");
}
void FastErase(r4fast::IdTable& t, const void* p) { if (g_fastRec) t.erase(K(p)); }
// id of g_obj[p] (texture, surface, buffer), 0 = none / unknown, like the map lookups of the hooks
uint32_t FastObjId(const void* p) {
    const uint32_t id = g_fObj.find(K(p));
    if (g_fastRec == 2) {
        auto it = p ? g_obj.find(K(p)) : g_obj.end();
        ++g_fastChecks;
        if (id != (it != g_obj.end() ? it->second.id : 0u)) ++g_fastBad;
    }
    return id;
}
uint32_t FastMapId(const r4fast::IdTable& t, const std::unordered_map<uintptr_t, uint32_t>& m, const void* p) {   // g_sh / g_decl
    const uint32_t id = t.find(K(p));
    if (g_fastRec == 2) {
        auto it = m.find(K(p));
        ++g_fastChecks;
        if (id != (it != m.end() ? it->second : 0u)) ++g_fastBad;
    }
    return id;
}
// Begin for small records: when Begin would only reserve (recording, no R7.3 encoder, no publish due, no wrap, free space)
// the header is written here; every other case goes through Begin itself. H->readPos is read only when the remembered value
// does not prove enough space (the host only moves it forward).
uint32_t* BeginSmall(uint16_t op, uint32_t payload) {
    if (ultra::fpk::g_pending) FpFlushIfMain();   // frame_packet: this path reserves without Begin, so it flushes too
    const uint32_t need = AlignUp(sizeof(Rec) + payload), off = g_wpos & g_mask;
    if (g_active && !g_r7s && g_wpos - g_published <= (1u << 18) && g_size - off >= need) {
        if (g_wpos - g_readCache > g_size - need) g_readCache = H->readPos;
        if (g_wpos - g_readCache <= g_size - need) {
            Rec* r = reinterpret_cast<Rec*>(g_data + off); r->op = op; r->flags = 0; r->size = need;
            g_wpos += need;
            return reinterpret_cast<uint32_t*>(r + 1);
        }
    }
    return reinterpret_cast<uint32_t*>(Begin(op, payload));
}
// fast_rec=2: the record at p must be what Put(op, v) writes (header, then the values)
void FastCheckRec(const uint32_t* p, uint16_t op, std::initializer_list<uint32_t> v) {
    if (!p) return;
    const Rec* r = reinterpret_cast<const Rec*>(p) - 1;
    ++g_fastChecks;
    if (r->op != op || r->flags || r->size != AlignUp(static_cast<uint32_t>(sizeof(Rec) + v.size() * 4)) || memcmp(p, v.begin(), v.size() * 4)) ++g_fastBad;
}
void Put1(uint16_t op, uint32_t a) {
    uint32_t* p = BeginSmall(op, 4);
    if (p) p[0] = a;
    if (g_fastRec == 2) FastCheckRec(p, op, {a});
}
void Put2(uint16_t op, uint32_t a, uint32_t b) {
    uint32_t* p = BeginSmall(op, 8);
    if (p) { p[0] = a; p[1] = b; }
    if (g_fastRec == 2) FastCheckRec(p, op, {a, b});
}
void Put3(uint16_t op, uint32_t a, uint32_t b, uint32_t c) {
    uint32_t* p = BeginSmall(op, 12);
    if (p) { p[0] = a; p[1] = b; p[2] = c; }
    if (g_fastRec == 2) FastCheckRec(p, op, {a, b, c});
}
void Put4(uint16_t op, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    uint32_t* p = BeginSmall(op, 16);
    if (p) { p[0] = a; p[1] = b; p[2] = c; p[3] = d; }
    if (g_fastRec == 2) FastCheckRec(p, op, {a, b, c, d});
}
// PutState sites: with the R7.3 encoder on, state may be deferred into it (PutState); without it PutState = Put
void PutState1(uint16_t op, uint32_t a) { if (g_r7s) PutState(op, {a}); else Put1(op, a); }
void PutState2(uint16_t op, uint32_t a, uint32_t b) { if (g_r7s) PutState(op, {a, b}); else Put2(op, a, b); }
void PutState3(uint16_t op, uint32_t a, uint32_t b, uint32_t c) { if (g_r7s) PutState(op, {a, b, c}); else Put3(op, a, b, c); }
void InitRecorderCfg() {   // once, with g_csInit (Install or Create9Hook, whichever runs first)
    if (g_lightLock < 0) { g_lightLock = IniInt("r4", "light_lock", 0) != 0; g_lockWaitUs = IniInt("fast_particles", "lock_wait_us", 0); }
    g_fastCfg = g_fastRec = std::clamp(IniInt("r4", "fast_rec", 0), 0, 2);
    if (g_fastCfg) Log("r4: fast_rec=%d (flat id tables, direct record stores%s)", g_fastCfg, g_fastCfg == 2 ? ", compared with the old computation" : "");
}
void FastLogCheck(const char* when) {
    if (!g_fastCfg) return;
    if (g_fastRec == 2 && (g_fObj.size() != g_obj.size() || g_fSh.size() != g_sh.size() || g_fDecl.size() != g_decl.size())) ++g_fastBad;   // table sizes too
    Log("BSPCHECK fastrec_bad=%u mode=%d checks=%llu tables=%u/%u/%u maps=%u/%u/%u (%s)", g_fastBad, g_fastRec, static_cast<unsigned long long>(g_fastChecks),
        g_fObj.size(), g_fSh.size(), g_fDecl.size(), static_cast<unsigned>(g_obj.size()), static_cast<unsigned>(g_sh.size()), static_cast<unsigned>(g_decl.size()), when);
}

struct Fmt { uint32_t bpb, bw; };
Fmt FmtOf(uint32_t f) {
    switch (f) {
    case MAKEFOURCC('D', 'X', 'T', '1'): case MAKEFOURCC('A', 'T', 'I', '1'): return {8, 4};
    case MAKEFOURCC('D', 'X', 'T', '2'): case MAKEFOURCC('D', 'X', 'T', '3'): case MAKEFOURCC('D', 'X', 'T', '4'):
    case MAKEFOURCC('D', 'X', 'T', '5'): case MAKEFOURCC('A', 'T', 'I', '2'): return {16, 4};
    case D3DFMT_A8R8G8B8: case D3DFMT_X8R8G8B8: case D3DFMT_A8B8G8R8: case D3DFMT_X8B8G8R8: case D3DFMT_A2R10G10B10:
    case D3DFMT_A2B10G10R10: case D3DFMT_G16R16: case D3DFMT_R32F: case D3DFMT_G16R16F: case D3DFMT_D24S8: case D3DFMT_D24X8:
    case D3DFMT_D32: case D3DFMT_Q8W8V8U8: case MAKEFOURCC('I', 'N', 'T', 'Z'): case D3DFMT_D32F_LOCKABLE: return {4, 1};
    case D3DFMT_R5G6B5: case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5: case D3DFMT_A4R4G4B4: case D3DFMT_A8L8: case D3DFMT_L16:
    case D3DFMT_R16F: case D3DFMT_D16: case D3DFMT_V8U8: case D3DFMT_X4R4G4B4: return {2, 1};
    case D3DFMT_L8: case D3DFMT_A8: case D3DFMT_P8: return {1, 1};
    case D3DFMT_R8G8B8: return {3, 1};
    case D3DFMT_A16B16G16R16: case D3DFMT_A16B16G16R16F: case D3DFMT_G32R32F: case D3DFMT_Q16W16V16U16: return {8, 1};
    case D3DFMT_A32B32G32R32F: return {16, 1};
    default: return {0, 0};
    }
}

uint32_t NewTex(const void* p, uint32_t type, uint32_t w, uint32_t h, uint32_t d, uint32_t levels, uint32_t usage, uint32_t fmt, uint32_t pool, uint32_t samples = 0) {
    auto it = g_obj.find(K(p));
    if (it != g_obj.end()) { for (uintptr_t s : it->second.surfs) g_surf.erase(s); SpGenBump(); FpRetire(it->second.id); }   // address reused without a seen Release
    Obj o{g_nextId++, type, w, h, d, levels, fmt, usage, pool, 0, {}};
    if (TexRec* r = BeginT<TexRec>(OP_CREATE_TEX)) *r = {o.id, type, w, h, d, levels, usage, fmt, pool, samples};
    if (!FmtOf(fmt).bpb && pool != D3DPOOL_DEFAULT) Log("r4: texture format %08X not mirrored (uploads skipped)", fmt);
    const uint32_t id = o.id;
    g_obj[K(p)] = std::move(o);
    FastSet(g_fObj, p, id);   // fast_rec: id table copy
    return id;
}

void Destroyed(uintptr_t p) {
    auto it = g_obj.find(p);
    if (it == g_obj.end()) {
        // texture level / cube face surface: DXVK counts its references apart from the texture (the last Release of
        // GetSurfaceLevel returns 0 while the texture lives on), so only forget the mapping; resolved again on next use
        g_surf.erase(p);
        return;
    }
    Put(OP_DESTROY, {it->second.id});
    SpGenBump();   // short_path_build_1312: a tracked native object is gone (its address may come back)
    FpRetire(it->second.id);   // parallel_frame_1312 frame_packet
    for (uintptr_t s : it->second.surfs) g_surf.erase(s);
    g_surf.erase(it->first);
    g_obj.erase(it);
    FastErase(g_fObj, reinterpret_cast<const void*>(p));
}

// rows of one locked region -> OP_UPLOAD_TEX records (split to stay under g_maxPayload)
void SendRows(uint32_t res, uint32_t face, uint32_t level, uint32_t slice, uint32_t l, uint32_t t, uint32_t r, uint32_t b,
              uint32_t fmt, const uint8_t* src, uint32_t pitch) {
    const Fmt f = FmtOf(fmt);
    if (!f.bpb || r <= l || b <= t || !src) return;
    const uint32_t rowBytes = (r - l + f.bw - 1) / f.bw * f.bpb, rows = (b - t + f.bw - 1) / f.bw;
    const uint32_t per = std::max<uint32_t>(1, g_maxPayload / rowBytes);
    HITCH_SCOPE(K_UPLOAD); ultra::hitch::Count(ultra::hitch::C_UPLOAD_BYTES, rowBytes * rows);   // hitch_1412
    for (uint32_t first = 0; first < rows; first += per) {
        const uint32_t n = std::min(per, rows - first);
        auto* u = BeginT<UploadTexRec>(OP_UPLOAD_TEX, n * rowBytes);
        if (!u) return;
        *u = {res, face, level, slice, l, t, r, b, rowBytes, first, n, 0};
        uint8_t* d = reinterpret_cast<uint8_t*>(u + 1);
        for (uint32_t i = 0; i < n; ++i) memcpy(d + i * rowBytes, src + static_cast<size_t>(first + i) * pitch, rowBytes);
    }
}

void SendBuf(uint32_t id, uint32_t offset, const uint8_t* src, uint32_t bytes) {
    HITCH_SCOPE(K_UPLOAD); ultra::hitch::Count(ultra::hitch::C_UPLOAD_BYTES, bytes);   // hitch_1412
    for (uint32_t done = 0; done < bytes;) {
        const uint32_t n = std::min(bytes - done, g_maxPayload);
        auto* u = BeginT<UploadBufRec>(OP_UPLOAD_BUF, n);
        if (!u) return;
        *u = {id, offset + done, n, 0};
        memcpy(u + 1, src + done, n);
        done += n;
    }
}

uint32_t BytecodeBytes(const DWORD* f) {
    const DWORD* p = f + 1;
    for (int guard = 0; guard < 262144; ++guard) {
        const DWORD t = *p;
        if (t == 0x0000FFFF) return static_cast<uint32_t>((p - f + 1) * 4);
        if ((t & 0xFFFF) == 0xFFFE) p += 1 + ((t >> 16) & 0x7FFF);    // comment block (CTAB...)
        else p += 1 + ((t >> 24) & 0x0F);                                // SM2+ instruction length
    }
    return 0;
}

uint32_t VertsFor(D3DPRIMITIVETYPE t, uint32_t prims) {
    switch (t) {
    case D3DPT_POINTLIST: return prims;
    case D3DPT_LINELIST: return prims * 2;
    case D3DPT_LINESTRIP: return prims + 1;
    case D3DPT_TRIANGLELIST: return prims * 3;
    default: return prims + 2;   // strip, fan
    }
}

// ------------------------------------------------------------------ vtable patching
// One runtime may have several classes (vtables) per interface (native D3D9: managed vs dynamic buffers, texture
// levels vs standalone surfaces). Each patched vtable keeps its own original, looked up by the object's vtable.
template <class F> struct Orig {
    const void* vt[16] = {}; F fn[16] = {}; int n = 0;
    F operator()(const void* obj) const {
        const void* v = *static_cast<const void* const*>(obj);
        for (int i = 0; i < n; ++i) if (vt[i] == v) return fn[i];
        return fn[0];
    }
};
template <class F> bool PatchSlot(const void* vtbl, F* slot, F hook, Orig<F>& orig, const char* what) {
    if (*slot == hook) return true;
    if (orig.n == 16) { Log("r4: %s: too many implementations", what); return false; }
    orig.vt[orig.n] = vtbl; orig.fn[orig.n] = *slot;
    DWORD old;
    if (!VirtualProtect(slot, sizeof(F), PAGE_READWRITE, &old)) { Log("r4: VirtualProtect vtable %s failed", what); return false; }
    ++orig.n;                                  // recorded before the slot points to the hook
    *slot = hook;
    VirtualProtect(slot, sizeof(F), old, &old);
    return true;
}
#define PATCH(vt, Member, what) PatchSlot((vt), &(vt)->Member, &Hk_##what##_##Member, O_##what##_##Member, #what "::" #Member)

// A level can be locked through the texture and unlocked through its surface or the other way round (both legal in
// D3D9; the game's video player locks the surface and unlocks the texture): match an open lock by subresource.
bool FlushLockFor(uint32_t res, uint32_t face, uint32_t level) {
    for (auto it = g_locks.begin(); it != g_locks.end(); ++it) {
        const LockRec& L = it->second;
        if (!L.isBuf && L.res == res && L.face == face && L.level == level) {
            if (L.back - L.front > 1 || L.slicePitch)
                for (uint32_t z = L.front; z < L.back; ++z) SendRows(L.res, 0, L.level, z, L.l, L.t, L.r, L.b, L.fmt, L.p + static_cast<size_t>(z - L.front) * L.slicePitch, L.pitch);
            else SendRows(L.res, L.face, L.level, 0, L.l, L.t, L.r, L.b, L.fmt, L.p, L.pitch);
            g_locks.erase(it);
            return true;
        }
    }
    return false;
}

// ---- texture 2D
Orig<decltype(IDirect3DTexture9Vtbl::LockRect)> O_Tex_LockRect;
Orig<decltype(IDirect3DTexture9Vtbl::UnlockRect)> O_Tex_UnlockRect;
Orig<decltype(IDirect3DTexture9Vtbl::Release)> O_Tex_Release;
Orig<decltype(IDirect3DTexture9Vtbl::GenerateMipSubLevels)> O_Tex_GenerateMipSubLevels;
HRESULT STDMETHODCALLTYPE Hk_Tex_LockRect(IDirect3DTexture9* t, UINT lv, D3DLOCKED_RECT* lr, const RECT* rc, DWORD fl) {
    const HRESULT hr = O_Tex_LockRect(t)(t, lv, lr, rc, fl);
    Lock l;
    auto it = g_obj.find(K(t));
    if (SUCCEEDED(hr) && g_active && !(fl & D3DLOCK_READONLY) && it != g_obj.end()) {
        const Obj& o = it->second;
        const uint32_t w = std::max(1u, o.w >> lv), h = std::max(1u, o.h >> lv);
        LockRec L{static_cast<uint8_t*>(lr->pBits), static_cast<uint32_t>(lr->Pitch), 0, o.id, 0, lv,
                  rc ? static_cast<uint32_t>(rc->left) : 0, rc ? static_cast<uint32_t>(rc->top) : 0,
                  rc ? static_cast<uint32_t>(rc->right) : w, rc ? static_cast<uint32_t>(rc->bottom) : h, 0, 1, o.fmt, 0, 0, 0};
        g_locks[{K(t), lv}] = L;
    }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Tex_UnlockRect(IDirect3DTexture9* t, UINT lv) {
    {
        Lock l;
        auto it = g_locks.find({K(t), lv});
        if (it != g_locks.end()) {
            const LockRec& L = it->second;
            SendRows(L.res, 0, L.level, 0, L.l, L.t, L.r, L.b, L.fmt, L.p, L.pitch);
            g_locks.erase(it);
        } else if (auto o = g_obj.find(K(t)); o != g_obj.end()) FlushLockFor(o->second.id, 0, lv);
    }
    return O_Tex_UnlockRect(t)(t, lv);
}
ULONG STDMETHODCALLTYPE Hk_Tex_Release(IDirect3DTexture9* t) {
    const ULONG n = O_Tex_Release(t)(t);
    if (!n) { Lock l; Destroyed(K(t)); }
    return n;
}
void STDMETHODCALLTYPE Hk_Tex_GenerateMipSubLevels(IDirect3DTexture9* t) {
    { Lock l; auto it = g_obj.find(K(t)); if (it != g_obj.end()) Put(OP_GEN_MIPS, {it->second.id}); }
    O_Tex_GenerateMipSubLevels(t)(t);
}

// ---- cube texture
Orig<decltype(IDirect3DCubeTexture9Vtbl::LockRect)> O_Cube_LockRect;
Orig<decltype(IDirect3DCubeTexture9Vtbl::UnlockRect)> O_Cube_UnlockRect;
Orig<decltype(IDirect3DCubeTexture9Vtbl::Release)> O_Cube_Release;
HRESULT STDMETHODCALLTYPE Hk_Cube_LockRect(IDirect3DCubeTexture9* t, D3DCUBEMAP_FACES face, UINT lv, D3DLOCKED_RECT* lr, const RECT* rc, DWORD fl) {
    const HRESULT hr = O_Cube_LockRect(t)(t, face, lv, lr, rc, fl);
    Lock l;
    auto it = g_obj.find(K(t));
    if (SUCCEEDED(hr) && g_active && !(fl & D3DLOCK_READONLY) && it != g_obj.end()) {
        const Obj& o = it->second;
        const uint32_t w = std::max(1u, o.w >> lv);
        LockRec L{static_cast<uint8_t*>(lr->pBits), static_cast<uint32_t>(lr->Pitch), 0, o.id, static_cast<uint32_t>(face), lv,
                  rc ? static_cast<uint32_t>(rc->left) : 0, rc ? static_cast<uint32_t>(rc->top) : 0,
                  rc ? static_cast<uint32_t>(rc->right) : w, rc ? static_cast<uint32_t>(rc->bottom) : w, 0, 1, o.fmt, 0, 0, 0};
        g_locks[{K(t), (static_cast<uint32_t>(face) << 16) | lv}] = L;
    }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Cube_UnlockRect(IDirect3DCubeTexture9* t, D3DCUBEMAP_FACES face, UINT lv) {
    {
        Lock l;
        auto it = g_locks.find({K(t), (static_cast<uint32_t>(face) << 16) | lv});
        if (it != g_locks.end()) {
            const LockRec& L = it->second;
            SendRows(L.res, L.face, L.level, 0, L.l, L.t, L.r, L.b, L.fmt, L.p, L.pitch);
            g_locks.erase(it);
        } else if (auto o = g_obj.find(K(t)); o != g_obj.end()) FlushLockFor(o->second.id, static_cast<uint32_t>(face), lv);
    }
    return O_Cube_UnlockRect(t)(t, face, lv);
}
ULONG STDMETHODCALLTYPE Hk_Cube_Release(IDirect3DCubeTexture9* t) {
    const ULONG n = O_Cube_Release(t)(t);
    if (!n) { Lock l; Destroyed(K(t)); }
    return n;
}

// ---- volume texture
Orig<decltype(IDirect3DVolumeTexture9Vtbl::LockBox)> O_Vol_LockBox;
Orig<decltype(IDirect3DVolumeTexture9Vtbl::UnlockBox)> O_Vol_UnlockBox;
Orig<decltype(IDirect3DVolumeTexture9Vtbl::Release)> O_Vol_Release;
HRESULT STDMETHODCALLTYPE Hk_Vol_LockBox(IDirect3DVolumeTexture9* t, UINT lv, D3DLOCKED_BOX* lb, const D3DBOX* bx, DWORD fl) {
    const HRESULT hr = O_Vol_LockBox(t)(t, lv, lb, bx, fl);
    Lock l;
    auto it = g_obj.find(K(t));
    if (SUCCEEDED(hr) && g_active && !(fl & D3DLOCK_READONLY) && it != g_obj.end()) {
        const Obj& o = it->second;
        const uint32_t w = std::max(1u, o.w >> lv), h = std::max(1u, o.h >> lv), d = std::max(1u, o.d >> lv);
        LockRec L{static_cast<uint8_t*>(lb->pBits), static_cast<uint32_t>(lb->RowPitch), static_cast<uint32_t>(lb->SlicePitch), o.id, 0, lv,
                  bx ? bx->Left : 0, bx ? bx->Top : 0, bx ? bx->Right : w, bx ? bx->Bottom : h, bx ? bx->Front : 0, bx ? bx->Back : d, o.fmt, 0, 0, 0};
        g_locks[{K(t), lv}] = L;
    }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Vol_UnlockBox(IDirect3DVolumeTexture9* t, UINT lv) {
    {
        Lock l;
        auto it = g_locks.find({K(t), lv});
        if (it != g_locks.end()) {
            const LockRec& L = it->second;
            for (uint32_t z = L.front; z < L.back; ++z)
                SendRows(L.res, 0, L.level, z, L.l, L.t, L.r, L.b, L.fmt, L.p + static_cast<size_t>(z - L.front) * L.slicePitch, L.pitch);
            g_locks.erase(it);
        }
    }
    return O_Vol_UnlockBox(t)(t, lv);
}
ULONG STDMETHODCALLTYPE Hk_Vol_Release(IDirect3DVolumeTexture9* t) {
    const ULONG n = O_Vol_Release(t)(t);
    if (!n) { Lock l; Destroyed(K(t)); }
    return n;
}
// Volume LEVELS (IDirect3DVolume9 from GetVolumeLevel): D3DX fills volume textures through them, not through
// IDirect3DVolumeTexture9::LockBox (seen 07/12: the 16^3 ColorRemap LUT of passtrough0T3 had no upload -> black 3D).
struct VolLevel { uint32_t res, level, w, h, d, fmt; };
std::unordered_map<uintptr_t, VolLevel> g_volLevel;
Orig<decltype(IDirect3DVolumeTexture9Vtbl::GetVolumeLevel)> O_Vol_GetVolumeLevel;
Orig<decltype(IDirect3DVolume9Vtbl::LockBox)> O_Vl_LockBox;
Orig<decltype(IDirect3DVolume9Vtbl::UnlockBox)> O_Vl_UnlockBox;
constexpr uint32_t kVolLevelLock = 0x10000;            // g_locks key for a volume level (one lock per volume)
HRESULT STDMETHODCALLTYPE Hk_Vl_LockBox(IDirect3DVolume9* v, D3DLOCKED_BOX* lb, const D3DBOX* bx, DWORD fl) {
    const HRESULT hr = O_Vl_LockBox(v)(v, lb, bx, fl);
    Lock l;
    auto it = g_volLevel.find(K(v));
    if (SUCCEEDED(hr) && g_active && !(fl & D3DLOCK_READONLY) && it != g_volLevel.end()) {
        const VolLevel& o = it->second;
        LockRec L{static_cast<uint8_t*>(lb->pBits), static_cast<uint32_t>(lb->RowPitch), static_cast<uint32_t>(lb->SlicePitch), o.res, 0, o.level,
                  bx ? bx->Left : 0, bx ? bx->Top : 0, bx ? bx->Right : o.w, bx ? bx->Bottom : o.h, bx ? bx->Front : 0, bx ? bx->Back : o.d, o.fmt, 0, 0, 0};
        g_locks[{K(v), kVolLevelLock}] = L;
    }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Vl_UnlockBox(IDirect3DVolume9* v) {
    {
        Lock l;
        auto it = g_locks.find({K(v), kVolLevelLock});
        if (it != g_locks.end()) {
            const LockRec& L = it->second;
            for (uint32_t z = L.front; z < L.back; ++z)
                SendRows(L.res, 0, L.level, z, L.l, L.t, L.r, L.b, L.fmt, L.p + static_cast<size_t>(z - L.front) * L.slicePitch, L.pitch);
            g_locks.erase(it);
        }
    }
    return O_Vl_UnlockBox(v)(v);
}
HRESULT STDMETHODCALLTYPE Hk_Vol_GetVolumeLevel(IDirect3DVolumeTexture9* t, UINT lv, IDirect3DVolume9** out) {
    const HRESULT hr = O_Vol_GetVolumeLevel(t)(t, lv, out);
    if (SUCCEEDED(hr) && out && *out) {
        Lock l;
        auto it = g_obj.find(K(t));
        if (it != g_obj.end()) {
            const Obj& o = it->second;
            PATCH((*out)->lpVtbl, LockBox, Vl); PATCH((*out)->lpVtbl, UnlockBox, Vl);
            g_volLevel[K(*out)] = {o.id, lv, std::max(1u, o.w >> lv), std::max(1u, o.h >> lv), std::max(1u, o.d >> lv), o.fmt};   // refreshed on every call
        }
    }
    return hr;
}

// ---- surfaces (texture levels and standalone)
Orig<decltype(IDirect3DSurface9Vtbl::LockRect)> O_Surf_LockRect;
Orig<decltype(IDirect3DSurface9Vtbl::UnlockRect)> O_Surf_UnlockRect;
Orig<decltype(IDirect3DSurface9Vtbl::Release)> O_Surf_Release;
void PatchSurface(IDirect3DSurface9* s);
void PatchTexture(IDirect3DTexture9* t);
void PatchCube(IDirect3DCubeTexture9* t);

void MapSurface(IDirect3DSurface9* s, uint32_t res, uint32_t face, uint32_t level, Obj* owner) {
    const uint32_t id = g_nextId++;
    g_surf[K(s)] = {id, res, face, level};
    if (owner) owner->surfs.push_back(K(s));
    if (SurfRec* r = BeginT<SurfRec>(OP_SURFACE)) *r = {id, res, face, level};
    PatchSurface(s);
}

// id of a surface; unknown ones are resolved through their container (texture level / cube face) or, for
// standalone surfaces not created through our hooks, taken as the device's back buffer / automatic depth buffer.
uint32_t SurfId(IDirect3DSurface9* s) {
    if (!s) return 0;
    auto it = g_surf.find(K(s));
    if (it != g_surf.end()) return it->second.id;
    IDirect3DTexture9* t = nullptr;
    if (SUCCEEDED(s->lpVtbl->GetContainer(s, IID_IDirect3DTexture9, reinterpret_cast<void**>(&t))) && t) {
        auto o = g_obj.find(K(t));
        if (o != g_obj.end())
            for (UINT lv = 0; lv < o->second.levels; ++lv) {
                IDirect3DSurface9* q = nullptr;
                if (SUCCEEDED(t->lpVtbl->GetSurfaceLevel(t, lv, &q)) && q) {
                    const bool same = q == s;
                    q->lpVtbl->Release(q);
                    if (same) { MapSurface(s, o->second.id, 0, lv, &o->second); break; }
                }
            }
        t->lpVtbl->Release(t);
        it = g_surf.find(K(s));
        return it != g_surf.end() ? it->second.id : 0;
    }
    IDirect3DCubeTexture9* c = nullptr;
    if (SUCCEEDED(s->lpVtbl->GetContainer(s, IID_IDirect3DCubeTexture9, reinterpret_cast<void**>(&c))) && c) {
        auto o = g_obj.find(K(c));
        if (o != g_obj.end())
            for (UINT lv = 0; lv < o->second.levels; ++lv)
                for (UINT f = 0; f < 6; ++f) {
                    IDirect3DSurface9* q = nullptr;
                    if (SUCCEEDED(c->lpVtbl->GetCubeMapSurface(c, static_cast<D3DCUBEMAP_FACES>(f), lv, &q)) && q) {
                        const bool same = q == s;
                        q->lpVtbl->Release(q);
                        if (same) { MapSurface(s, o->second.id, f, lv, &o->second); lv = o->second.levels; break; }
                    }
                }
        c->lpVtbl->Release(c);
        it = g_surf.find(K(s));
        return it != g_surf.end() ? it->second.id : 0;
    }
    D3DSURFACE_DESC d{};
    s->lpVtbl->GetDesc(s, &d);
    const uint32_t id = (d.Usage & D3DUSAGE_DEPTHSTENCIL) ? kIdAutoDepth : kIdBackBuffer;
    g_surf[K(s)] = {id, id, 0, 0};
    PatchSurface(s);
    return id;
}

HRESULT STDMETHODCALLTYPE Hk_Surf_LockRect(IDirect3DSurface9* s, D3DLOCKED_RECT* lr, const RECT* rc, DWORD fl) {
    const HRESULT hr = O_Surf_LockRect(s)(s, lr, rc, fl);
    Lock l;
    if (SUCCEEDED(hr) && g_active && !(fl & D3DLOCK_READONLY)) {
        SurfId(s);
        auto it = g_surf.find(K(s));
        if (it != g_surf.end() && it->second.res >= kFirstId) {
            const Surf& sf = it->second;
            D3DSURFACE_DESC d{}; s->lpVtbl->GetDesc(s, &d);
            LockRec L{static_cast<uint8_t*>(lr->pBits), static_cast<uint32_t>(lr->Pitch), 0, sf.res, sf.face, sf.level,
                      rc ? static_cast<uint32_t>(rc->left) : 0, rc ? static_cast<uint32_t>(rc->top) : 0,
                      rc ? static_cast<uint32_t>(rc->right) : d.Width, rc ? static_cast<uint32_t>(rc->bottom) : d.Height, 0, 1,
                      static_cast<uint32_t>(d.Format), 0, 0, 0};
            g_locks[{K(s), 0xFFFFFFFFu}] = L;
        }
    }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Surf_UnlockRect(IDirect3DSurface9* s) {
    {
        Lock l;
        auto it = g_locks.find({K(s), 0xFFFFFFFFu});
        if (it != g_locks.end()) {
            const LockRec& L = it->second;
            SendRows(L.res, L.face, L.level, 0, L.l, L.t, L.r, L.b, L.fmt, L.p, L.pitch);
            g_locks.erase(it);
        } else if (SurfId(s)) { auto m = g_surf.find(K(s)); if (m != g_surf.end() && m->second.res >= kFirstId) FlushLockFor(m->second.res, m->second.face, m->second.level); }
    }
    return O_Surf_UnlockRect(s)(s);
}
ULONG STDMETHODCALLTYPE Hk_Surf_Release(IDirect3DSurface9* s) {
    const ULONG n = O_Surf_Release(s)(s);
    if (!n) { Lock l; Destroyed(K(s)); }
    return n;
}
void PatchSurface(IDirect3DSurface9* s) {
    PATCH(s->lpVtbl, LockRect, Surf); PATCH(s->lpVtbl, UnlockRect, Surf); PATCH(s->lpVtbl, Release, Surf);
}
Orig<decltype(IDirect3DTexture9Vtbl::GetSurfaceLevel)> O_Tex_GetSurfaceLevel;
Orig<decltype(IDirect3DCubeTexture9Vtbl::GetCubeMapSurface)> O_Cube_GetCubeMapSurface;
// level surfaces can be a class of their own (own vtable): patch it before the game can lock one
HRESULT STDMETHODCALLTYPE Hk_Tex_GetSurfaceLevel(IDirect3DTexture9* t, UINT lv, IDirect3DSurface9** s) {
    const HRESULT hr = O_Tex_GetSurfaceLevel(t)(t, lv, s);
    if (SUCCEEDED(hr) && s && *s) {
        Lock l;
        PatchSurface(*s);
        auto o = g_obj.find(K(t)); auto m = g_surf.find(K(*s));    // surface addresses get reused: refresh the mapping here
        if (o != g_obj.end() && (m == g_surf.end() || m->second.res != o->second.id || m->second.level != lv || m->second.face != 0)) MapSurface(*s, o->second.id, 0, lv, &o->second);
    }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Cube_GetCubeMapSurface(IDirect3DCubeTexture9* t, D3DCUBEMAP_FACES f, UINT lv, IDirect3DSurface9** s) {
    const HRESULT hr = O_Cube_GetCubeMapSurface(t)(t, f, lv, s);
    if (SUCCEEDED(hr) && s && *s) {
        Lock l;
        PatchSurface(*s);
        auto o = g_obj.find(K(t)); auto m = g_surf.find(K(*s));
        if (o != g_obj.end() && (m == g_surf.end() || m->second.res != o->second.id || m->second.level != lv || m->second.face != static_cast<uint32_t>(f))) MapSurface(*s, o->second.id, f, lv, &o->second);
    }
    return hr;
}
void PatchTexture(IDirect3DTexture9* t) {
    PATCH(t->lpVtbl, LockRect, Tex); PATCH(t->lpVtbl, UnlockRect, Tex); PATCH(t->lpVtbl, Release, Tex); PATCH(t->lpVtbl, GenerateMipSubLevels, Tex); PATCH(t->lpVtbl, GetSurfaceLevel, Tex);
}
void PatchCube(IDirect3DCubeTexture9* t) { PATCH(t->lpVtbl, GetCubeMapSurface, Cube); PATCH(t->lpVtbl, LockRect, Cube); PATCH(t->lpVtbl, UnlockRect, Cube); PATCH(t->lpVtbl, Release, Cube); }
void PatchVolume(IDirect3DVolumeTexture9* t) { PATCH(t->lpVtbl, LockBox, Vol); PATCH(t->lpVtbl, UnlockBox, Vol); PATCH(t->lpVtbl, Release, Vol); PATCH(t->lpVtbl, GetVolumeLevel, Vol); }

// ---- vertex / index buffers
Orig<decltype(IDirect3DVertexBuffer9Vtbl::Lock)> O_VB_Lock;
Orig<decltype(IDirect3DVertexBuffer9Vtbl::Unlock)> O_VB_Unlock;
Orig<decltype(IDirect3DVertexBuffer9Vtbl::Release)> O_VB_Release;
Orig<decltype(IDirect3DIndexBuffer9Vtbl::Lock)> O_IB_Lock;
Orig<decltype(IDirect3DIndexBuffer9Vtbl::Unlock)> O_IB_Unlock;
Orig<decltype(IDirect3DIndexBuffer9Vtbl::Release)> O_IB_Release;
// Buffer locks NEST in D3D9 (Lock A, Lock B, Unlock, Unlock is legal and the game does it in battles). Only the LAST
// Unlock makes the data valid, and the game may still write range A or B between the two Unlocks: every locked range of
// a nesting is copied (mirror -> runtime) and sent at the final Unlock. (07/12: sending at each Unlock, or only the last
// lock, left smeared particle / tracer geometry in BOTH the D3D9 and the DX11 picture.)
// 07/12 17:58 (R6 run, log with thread ids): most "nested" locks are NOT nested. Up to 7 game WORKER THREADS lock
// different ranges of the same 16 MB DYNAMIC|WRITEONLY vertex buffer at once (NOOVERWRITE). One shared depth counter per
// buffer held back thread A's finished range until the LAST thread unlocked, while the render thread was already drawing
// A's range -> the host drew stale vertices: the intermittent white streaks over sea and sky (mission 17). Lock state is
// therefore kept per (buffer, thread): a thread's ranges are sent when THAT thread's own depth returns to 0 (real nesting
// on one thread still waits for its final Unlock).
// 09/12 (L, white panel hunt with DX11): [r4] rb_log=N (default 0 = off) logs up to N lines about R6 read-backs of SMALL
// buffers (<= 128 bytes, e.g. the 96-byte GUI quads): the bytes read back from the host, the game's lock of that buffer
// (flags, range, thread) and the bytes sent at its Unlock. Each restored buffer is followed for its next 4 lock/unlocks.
int g_rbLog = -1;
LONG g_rbLogLines;
std::unordered_map<uint32_t, int> g_rbWatch;   // r4 id -> lock/unlocks still to log
bool RbLogOn() { if (g_rbLog < 0) g_rbLog = IniInt("r4", "rb_log", 0); return g_rbLog > 0 && g_rbLogLines < g_rbLog; }
std::string Hex32(const uint8_t* p, uint32_t n) {
    char t[3 * 32 + 1]; uint32_t k = 0; n = std::min<uint32_t>(n, 32);
    for (uint32_t i = 0; i < n; ++i) k += static_cast<uint32_t>(snprintf(t + k, sizeof t - k, i % 4 == 3 && i + 1 < n ? "%02X " : "%02X", p[i]));
    t[k] = 0; return t;
}
struct BufLockState { uint32_t depth = 0; std::vector<LockRec> ranges; std::vector<std::pair<uint32_t, uint32_t>> claims; };   // claims [from, to): the host has these bytes already (BufClaim)
uint64_t BufKey(const void* b) { return (static_cast<uint64_t>(K(b)) << 32) | GetCurrentThreadId(); }
std::unordered_map<uint64_t, BufLockState> g_bufLocks;     // only open locks: (buffer << 32 | thread id)
std::unordered_map<uintptr_t, uint32_t> g_bufLockers;      // buffer -> threads holding it locked (VerifyBuffers skips those)
void ForgetBufLocks(uintptr_t b) {
    for (auto it = g_bufLocks.begin(); it != g_bufLocks.end();) { if ((it->first >> 32) == b) it = g_bufLocks.erase(it); else ++it; }
    g_bufLockers.erase(b);
}
uint32_t g_nestedLocks, g_unpairedUnlocks, g_parallelLocks;
int g_verifyBuf = -1;                                    // [r4] null_verify_buffers=1: compare dynamic buffers every frame
// returns the pointer the game gets: the mirror for dynamic buffers, else the runtime's own
void* BufLocked(const void* b, UINT off, UINT bytes, void* p, DWORD fl) {
    Lock l;
    auto it = g_obj.find(K(b));
    if (!g_active || it == g_obj.end() || !p) return p;
    auto& st = g_bufLocks[BufKey(b)];
    if (st.depth && ++g_nestedLocks <= 10)
        Log("r4: nested lock of buffer %u on one thread (%u bytes, usage %08X, depth %u, lock %u+%u flags %08lX, thread %lu, %u so far)", it->second.id, it->second.bytes,
            it->second.usage, st.depth + 1, off, bytes, fl, GetCurrentThreadId(), g_nestedLocks);
    if (!st.depth) {
        uint32_t& n = g_bufLockers[K(b)];
        if (n && ++g_parallelLocks <= 5)
            Log("r4: buffer %u (%u bytes) locked by %u threads at once (thread %lu, %u+%u): each thread's ranges are sent at its own Unlock", it->second.id, it->second.bytes,
                n + 1, GetCurrentThreadId(), off, bytes);
        ++n;
    }
    ++st.depth;
    if (g_rbLog > 0 && !g_rbWatch.empty())
        if (auto w = g_rbWatch.find(it->second.id); w != g_rbWatch.end() && RbLogOn()) {
            ++g_rbLogLines;
            Log("r4 rb: lock buffer %u (%u bytes, usage %08X) %u+%u flags %08lX thread %lu frame %u, bytes now %s", it->second.id, it->second.bytes, it->second.usage,
                off, bytes, fl, GetCurrentThreadId(), g_frame, Hex32(static_cast<const uint8_t*>(p) - std::min(off, it->second.bytes), it->second.bytes).c_str());
        }
    const uint32_t total = it->second.bytes;
    if ((fl & D3DLOCK_READONLY) || off >= total) return p;
    if (!bytes || off + bytes > total) bytes = total - off;
    LockRec L{}; L.p = static_cast<uint8_t*>(p); L.res = it->second.id; L.isBuf = 1; L.offset = off; L.bytes = bytes;
    // verification: remember where the buffer lives (dynamic buffers only: R6 frees and re-allocates the memory of static
    // buffers, a remembered pointer would dangle)
    if (g_null && (it->second.usage & D3DUSAGE_DYNAMIC)) {
        if (g_verifyBuf < 0) g_verifyBuf = IniInt("r4", "null_verify_buffers", 0);
        // start from the current contents (= what the host has: everything was sent at earlier Unlocks), not zeros
        if (g_verifyBuf && !it->second.base) { it->second.base = L.p - off; it->second.sent.assign(it->second.base, it->second.base + total); }
    }
    if (it->second.mirror) { L.real = L.p; L.p = it->second.mirror.get() + off; }
    st.ranges.push_back(L);
    return L.p;
}
void BufUnlocked(const void* b) {
    Lock l;
    auto it = g_bufLocks.find(BufKey(b));
    if (it == g_bufLocks.end() || !it->second.depth) { if (g_active && ++g_unpairedUnlocks <= 10) Log("r4: Unlock of a buffer without an open lock on this thread"); return; }
    if (--it->second.depth) return;                       // this thread still holds it: nothing of this thread is final yet
    if (auto lk = g_bufLockers.find(K(b)); lk != g_bufLockers.end() && --lk->second == 0) g_bufLockers.erase(lk);
    auto o = g_obj.find(K(b));
    for (const LockRec& L : it->second.ranges) {
        if (g_rbLog > 0 && !g_rbWatch.empty())
            if (auto w = g_rbWatch.find(L.res); w != g_rbWatch.end()) {
                if (RbLogOn()) {
                    ++g_rbLogLines;
                    const uint32_t tot = o != g_obj.end() ? o->second.bytes : L.offset + L.bytes;
                    Log("r4 rb: unlock buffer %u sends %u+%u, buffer now %s", L.res, L.offset, L.bytes, Hex32(L.p - L.offset, tot).c_str());
                }
                if (--w->second <= 0) g_rbWatch.erase(w);
            }
        if (L.real) memcpy(L.real, L.p, L.bytes);       // mirror -> DXVK (sequential write, fine in WC memory)
        uint32_t from = L.offset; const uint32_t end = L.offset + L.bytes;
        for (const auto& [a, claimEnd] : it->second.claims) {   // finish6_fx_1412: in rising order (one writer, one cursor)
            const uint32_t z = std::min(claimEnd, end);        // a claim may reach past the lock (BufLockedAt)
            if (a < from || a >= end) continue;
            if (a > from) SendBuf(L.res, from, L.p + (from - L.offset), a - from);
            from = z;
        }
        if (from < end) SendBuf(L.res, from, L.p + (from - L.offset), end - from);
        if (o != g_obj.end() && !o->second.sent.empty()) memcpy(o->second.sent.data() + L.offset, L.p, L.bytes);
    }
    g_bufLocks.erase(it);
}
// [r4] null_verify_buffers=1 (null device): at every frame end, the CPU memory of each dynamic buffer is compared with
// what was sent; ranges the game wrote OUTSIDE its locks (or after Unlock) are logged and sent now.
void VerifyBuffers() {
    static uint64_t bytesFixed; static uint32_t events, frames;
    for (auto& [ptr, o] : g_obj) {
        if (!o.base || o.sent.empty() || g_bufLockers.count(ptr)) continue;
        const uint8_t* cur = o.base; uint8_t* snt = o.sent.data();
        for (uint32_t blk = 0; blk < o.bytes; blk += 4096) {
            const uint32_t n = std::min<uint32_t>(4096, o.bytes - blk);
            if (!memcmp(cur + blk, snt + blk, n)) continue;
            uint32_t a = 0; while (a < n && cur[blk + a] == snt[blk + a]) ++a;
            uint32_t z = n; while (z > a && cur[blk + z - 1] == snt[blk + z - 1]) --z;
            if (++events <= 20) Log("r4: frame %u: dynamic buffer %u (%u bytes) changed OUTSIDE its locks at %u..%u", g_frame, o.id, o.bytes, blk + a, blk + z);
            SendBuf(o.id, blk + a, cur + blk + a, z - a); memcpy(snt + blk + a, cur + blk + a, z - a); bytesFixed += z - a;
        }
    }
    if (++frames % 600 == 0 && events) Log("r4: buffer verification: %u writes outside locks so far, %llu bytes sent late", events, static_cast<unsigned long long>(bytesFixed));
}
HRESULT STDMETHODCALLTYPE Hk_VB_Lock(IDirect3DVertexBuffer9* b, UINT off, UINT n, void** pp, DWORD fl) {
    const HRESULT hr = O_VB_Lock(b)(b, off, n, pp, fl);
    if (SUCCEEDED(hr) && pp) *pp = BufLocked(b, off, n, *pp, fl);
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_VB_Unlock(IDirect3DVertexBuffer9* b) { BufUnlocked(b); return O_VB_Unlock(b)(b); }
ULONG STDMETHODCALLTYPE Hk_VB_Release(IDirect3DVertexBuffer9* b) { const ULONG n = O_VB_Release(b)(b); if (!n) { Lock l; Destroyed(K(b)); ForgetBufLocks(K(b)); } return n; }
HRESULT STDMETHODCALLTYPE Hk_IB_Lock(IDirect3DIndexBuffer9* b, UINT off, UINT n, void** pp, DWORD fl) {
    const HRESULT hr = O_IB_Lock(b)(b, off, n, pp, fl);
    if (SUCCEEDED(hr) && pp) *pp = BufLocked(b, off, n, *pp, fl);
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_IB_Unlock(IDirect3DIndexBuffer9* b) { BufUnlocked(b); return O_IB_Unlock(b)(b); }
ULONG STDMETHODCALLTYPE Hk_IB_Release(IDirect3DIndexBuffer9* b) { const ULONG n = O_IB_Release(b)(b); if (!n) { Lock l; Destroyed(K(b)); ForgetBufLocks(K(b)); } return n; }

// ------------------------------------------------------------------ device
using Dev = IDirect3DDevice9;
#define DEVO(M) Orig<decltype(IDirect3DDevice9Vtbl::M)> O_Dev_##M
DEVO(Reset); DEVO(Present); DEVO(GetBackBuffer); DEVO(CreateTexture); DEVO(CreateVolumeTexture); DEVO(CreateCubeTexture);
DEVO(CreateVertexBuffer); DEVO(CreateIndexBuffer); DEVO(CreateRenderTarget); DEVO(CreateDepthStencilSurface); DEVO(UpdateSurface);
DEVO(UpdateTexture); DEVO(StretchRect); DEVO(ColorFill); DEVO(CreateOffscreenPlainSurface); DEVO(SetRenderTarget); DEVO(GetRenderTarget);
DEVO(SetDepthStencilSurface); DEVO(GetDepthStencilSurface); DEVO(Clear); DEVO(SetViewport); DEVO(SetClipPlane); DEVO(SetRenderState);
DEVO(CreateStateBlock); DEVO(BeginStateBlock); DEVO(SetTexture); DEVO(SetSamplerState); DEVO(SetScissorRect); DEVO(DrawPrimitive);
DEVO(DrawIndexedPrimitive); DEVO(DrawPrimitiveUP); DEVO(DrawIndexedPrimitiveUP); DEVO(CreateVertexDeclaration); DEVO(SetVertexDeclaration);
DEVO(SetFVF); DEVO(CreateVertexShader); DEVO(SetVertexShader); DEVO(SetVertexShaderConstantF); DEVO(SetStreamSource);
DEVO(SetStreamSourceFreq); DEVO(SetIndices); DEVO(CreatePixelShader); DEVO(SetPixelShader); DEVO(SetPixelShaderConstantF);
DEVO(GetRenderTargetData); DEVO(CreateQuery);

void SendReset(Dev* d, const D3DPRESENT_PARAMETERS* pp) {
    g_bbW = pp->BackBufferWidth; g_bbH = pp->BackBufferHeight;
    if (!g_bbW || !g_bbH) {                              // windowed with 0x0 = client rect of the device window
        D3DSURFACE_DESC sd{}; IDirect3DSurface9* bb = nullptr;
        if (SUCCEEDED(O_Dev_GetBackBuffer(d)(d, 0, 0, D3DBACKBUFFER_TYPE_MONO, &bb)) && bb) { bb->lpVtbl->GetDesc(bb, &sd); bb->lpVtbl->Release(bb); }
        g_bbW = sd.Width; g_bbH = sd.Height;
    }
    for (auto it = g_surf.begin(); it != g_surf.end();) it = it->second.res < kFirstId ? g_surf.erase(it) : std::next(it);
    memset(g_rsKnown, 0, sizeof g_rsKnown); g_ss.clear();
    if (H) {   // R5: the window the host presents into (HWND = USER handle, 32 significant bits; see r4_ipc.h)
        const HWND w = pp->hDeviceWindow ? pp->hDeviceWindow : g_focusWnd;
        H->gameWindow = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(w));
        // the host's Present paces the null device (vsync unless the game asked for IMMEDIATE)
        H->syncInterval = g_syncCfg >= 0 ? static_cast<uint32_t>(g_syncCfg)
                        : pp->PresentationInterval == D3DPRESENT_INTERVAL_IMMEDIATE ? 0u : pp->PresentationInterval == D3DPRESENT_INTERVAL_TWO ? 2u : 1u;
    }
    if (ResetRec* r = BeginT<ResetRec>(OP_RESET))
        *r = {g_bbW, g_bbH, static_cast<uint32_t>(pp->BackBufferFormat), pp->BackBufferCount, static_cast<uint32_t>(pp->EnableAutoDepthStencil),
              static_cast<uint32_t>(pp->AutoDepthStencilFormat), static_cast<uint32_t>(pp->MultiSampleType), static_cast<uint32_t>(pp->Windowed)};
    Log("r4: device %ux%u fmt %u depth %u/%u msaa %u windowed %u", g_bbW, g_bbH, pp->BackBufferFormat, pp->EnableAutoDepthStencil,
        pp->AutoDepthStencilFormat, pp->MultiSampleType, pp->Windowed);
}

HRESULT STDMETHODCALLTYPE Hk_Dev_Reset(Dev* d, D3DPRESENT_PARAMETERS* pp) {
    sp::ReleaseAll("device reset");   // short_path_build_1312: no packet keeps a pass / section ref across Reset (game code: no lock held here)
    ultra::fpk::NewGeneration(ultra::fpk::GEN_RESET);   // parallel_frame_1312 frame_packet: keys + tables of the frame packet restart
    const HRESULT hr = O_Dev_Reset(d)(d, pp);
    if (SUCCEEDED(hr)) { Lock l; SendReset(d, pp); if (ultra::fpk::g_track) ultra::fpk::OnDevReset(); }   // frame_packet: bindings are null again
    SpGenBump();                      // short_path_build_1312: natives of D3DPOOL_DEFAULT objects are new
    return hr;
}
// claude3 perf_overlay (10/12): the host's perf panel reads these from R4Header.reserved[16..31] (r4_perf_ipc.h, seqlock,
// only this side writes). Called under the ring lock once per frame: ~15 stores + one QPC; GlobalMemoryStatusEx every 60
// frames. Floats only (the game thread may run x87 PC24: QPC deltas fit a float to 0.01 ms). An older host ignores it.
long long g_qpcFreqPf() { static LARGE_INTEGER f; if (!f.QuadPart) QueryPerformanceFrequency(&f); return f.QuadPart; }
float g_pfWaitMs;   // R5 pacing wait of the last frame (FrameEnd below), 0 without host present
LARGE_INTEGER g_spFrameQ;   // short_path_build_1312: FrameEnd's q1 (after the R5 pacing wait), 0 = not taken this frame
void PerfMailboxWrite(uint32_t used, uint32_t draws) {
    static LARGE_INTEGER last, fq; static uint32_t vaUsed, vaTotal, n;
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    if (!fq.QuadPart) QueryPerformanceFrequency(&fq);
    if (n++ % 60 == 0) {
        MEMORYSTATUSEX ms{}; ms.dwLength = sizeof ms;
        if (GlobalMemoryStatusEx(&ms)) { vaTotal = static_cast<uint32_t>(ms.ullTotalVirtual >> 20); vaUsed = static_cast<uint32_t>((ms.ullTotalVirtual - ms.ullAvailVirtual) >> 20); }
    }
    r4perf::PerfMailbox m{};
    m.frame = g_frame; m.gameTid = GetCurrentThreadId();
    m.frameMs = last.QuadPart ? static_cast<float>(now.QuadPart - last.QuadPart) * 1000.f / static_cast<float>(fq.QuadPart) : 0.f;
    m.waitMs = g_pfWaitMs; m.spaceMs = 0.f; m.ringKB = used >> 10; m.vaUsedMB = vaUsed; m.vaTotalMB = vaTotal;
    m.draws = draws; m.dropped = H->framesDropped;
    last = now;
    r4perf::Write(r4perf::MailboxOf(H), m);
}
void FrameEnd() {
    ultra::entry::Beat();   // x64_s2s3_1312: one per frame, BSP.exe watches it
    ultra::world::FrameEnd();   // C1 world mirror (world64_1412): one frame per game tick when BSP.exe offered it, else returns at once
    ultra::wshots::FrameEnd();  // projectiles + guns (world_projectiles): same rule
    {
        Lock l;
        // parallel_frame_1312 frame_packet: last range of the frame, slot complete (state 2), frame state reset - before OP_FRAME_END
        // (also when recording stopped: the frame state must not stay open)
        if (ultra::fpk::g_on) ultra::fpk::OnFrameEnd();
        if (!g_active) { g_skipFrame = false; return; }
        if (g_null && g_verifyBuf > 0) VerifyBuffers();
        Put(OP_FRAME_END, {g_frame, g_drop ? 1u : 0u});
        H->framesProduced = ++g_frame;
        if (g_drop) H->framesDropped = H->framesDropped + 1;
        Publish();
        const uint32_t used = g_wpos - H->readPos;
        g_drop = used > g_size / 2;                        // host behind: keep state + uploads, skip the next frame's draws
        PerfMailboxWrite(used, g_draws);                   // claude3 perf_overlay
        if (g_frame % 1800 == 1) Log("r4: frame %u draws %u ring %u KB used, dropped %u, host consumed %u presented %u", g_frame, g_draws,
                                     used >> 10, H->framesDropped, H->framesConsumed, H->framesPresented);
        if (g_frame % 1800 == 1) R7sLogStats();
        if (g_frame % 1800 == 1 && g_fastRec == 2) FastLogCheck("frame");   // fast_rec=2: differences so far
        g_draws = 0;
        if (!HostAlive()) Stop("host process gone");
    }
    if (!g_present || !g_active) {
        g_skipFrame = false;
        static bool told;
        if (g_null && !g_active && !told) { told = true; Log("r4: NULL DEVICE WITHOUT HOST: nothing is drawn any more (restart the game)"); }
        return;
    }
    // R5 pacing: the host presents what the game records, so the game may not run more than max_lead frames ahead.
    // Bounded wait (100 ms): a slow host makes the game slow, never stuck.
    LARGE_INTEGER q0, q1; QueryPerformanceCounter(&q0);
    const DWORD t0 = GetTickCount();
    { HITCH_SCOPE(K_PACING);
      while (g_frame - H->framesConsumed > g_maxLead && GetTickCount() - t0 < 100) WaitForSingleObject(g_evSpace, 2); }
    QueryPerformanceCounter(&q1);
    g_spFrameQ = q1;   // short_path_build_1312: the instant of the "r4: last 600 frames" number (SpFrame)
    g_pfWaitMs = static_cast<float>(q1.QuadPart - q0.QuadPart) * 1000.f / static_cast<float>(g_qpcFreqPf());   // claude3 perf_overlay
    if (ultra::fpk::g_on) ultra::fpk::OnFrameStart();   // [frame_packet] ab_frames: main-thread time of a frame without this wait
    if (ultra::hitch::g_on && ultra::fpk::g_on) {   // hitch_1412: frame_packet keys learned this frame (first use of a mesh key)
        static uint64_t lastLearned;
        const uint64_t learned = ultra::fpk::LearnedTotal();
        if (learned > lastLearned) ultra::hitch::Count(ultra::hitch::C_TEMPLATE_NEW, static_cast<uint32_t>(learned - lastLearned));
        lastLearned = learned;
    }
    ultra::hitch::FrameEnd(g_frame);   // D1: after the pacing wait, so the wait belongs to this frame
    ultra::loadprof::SimFrame(q0.QuadPart, q1.QuadPart);   // simcost_1412 [simprof]: one global read when off
    {   // timing log every 600 frames: frame time, pacing wait (waiting for the host)
        static LARGE_INTEGER last, fq; static long long sumFrame, sumWait; static uint32_t n;
        if (!fq.QuadPart) QueryPerformanceFrequency(&fq);
        if (last.QuadPart) { sumFrame += q1.QuadPart - last.QuadPart; sumWait += q1.QuadPart - q0.QuadPart; ++n; }
        last = q1;
        if (n == 600) {
            Log("r4: last 600 frames: %.2f ms/frame (%.1f fps), waiting for the host %.2f ms/frame", 1000.0 * sumFrame / fq.QuadPart / n,
                n * static_cast<double>(fq.QuadPart) / sumFrame, 1000.0 * sumWait / fq.QuadPart / n);
            sumFrame = sumWait = 0; n = 0;
        }
    }
    Lock l;
    if (g_null) { g_skipFrame = false; return; }         // nothing to toggle: there is no D3D9 picture
    {   // [r4] toggle_key (default F10): switch between the DX11 host picture and the game's own D3D9 drawing
        static int key = -1; static bool was;
        if (key < 0) key = IniInt("r4", "toggle_key", VK_F10);
        const bool down = key > 0 && (GetAsyncKeyState(key) & 0x8000) != 0;
        if (down && !was) {
            g_skipCfg = !g_skipCfg;
            Log("r4: toggle key: %s", g_skipCfg ? "DX11 host picture (D3D9 draws skipped)" : "D3D9 draws ON (host still presents on top)");
        }
        was = down;
    }
    const bool skip = g_active && g_skipCfg && H->hostPresenting && HostAlive();
    if (skip != g_skipFrame) Log("r4: frame %u: game's own D3D9 draws %s", g_frame, skip ? "SKIPPED (host presents)" : "ON");
    g_skipFrame = skip;
}
// [r4] capture_key (default F11): save this frame of the game (D3D9) as r4_capture\NNNN_d3d9.bmp and ask the host to
// save its replay of the same frame as NNNN_dx11.png. Original device calls only: nothing of this is recorded.
void TraceKey() {   // [r4] trace_key (default F9): ask the host to start a trace segment
    static int key = -1; static bool was;
    if (key < 0) key = IniInt("r4", "trace", 0) ? IniInt("r4", "trace_key", VK_F9) : 0;
    const bool down = key > 0 && (GetAsyncKeyState(key) & 0x8000) != 0;
    if (down && !was && g_active) { Note("trace start"); Log("r4: trace key -> host starts recording at frame %u", g_frame); }
    was = down;
}
void Capture(Dev* d) {
    TraceKey();
    static int key = -1, every = 0, n = 0; static bool was;
    if (key < 0) { key = IniInt("r4", "capture_key", VK_F11); every = IniInt("r4", "autocapture_every", 0); }
    const bool down = (GetAsyncKeyState(key) & 0x8000) != 0;
    const bool hit = (down && !was) || (every > 0 && n < 30 && g_frame % static_cast<uint32_t>(every) == static_cast<uint32_t>(every) - 1);
    was = down;
    if (!hit || !g_active) return;
    if (g_null) {                                        // no D3D9 picture: only the host's PNG
        char dir[MAX_PATH]; GetModuleFileNameA(nullptr, dir, MAX_PATH); if (char* s = strrchr(dir, '\\')) *s = 0;
        strcat_s(dir, "\\r4_capture"); CreateDirectoryA(dir, nullptr);
        char path[MAX_PATH + 32]; sprintf_s(path, "capture %s\\%04d_dx11.png", dir, n);
        Note(path); Log("r4: capture %04d (null device: DX11 picture only)", n); ++n;
        return;
    }
    IDirect3DSurface9 *bb = nullptr, *rt = nullptr, *sys = nullptr;
    if (FAILED(O_Dev_GetBackBuffer(d)(d, 0, 0, D3DBACKBUFFER_TYPE_MONO, &bb)) || !bb) return;
    D3DSURFACE_DESC sd{}; bb->lpVtbl->GetDesc(bb, &sd);
    bool ok = SUCCEEDED(O_Dev_CreateRenderTarget(d)(d, sd.Width, sd.Height, D3DFMT_X8R8G8B8, D3DMULTISAMPLE_NONE, 0, FALSE, &rt, nullptr)) &&
              SUCCEEDED(O_Dev_StretchRect(d)(d, bb, nullptr, rt, nullptr, D3DTEXF_NONE)) &&
              SUCCEEDED(O_Dev_CreateOffscreenPlainSurface(d)(d, sd.Width, sd.Height, D3DFMT_X8R8G8B8, D3DPOOL_SYSTEMMEM, &sys, nullptr)) &&
              SUCCEEDED(O_Dev_GetRenderTargetData(d)(d, rt, sys));
    char dir[MAX_PATH]; GetModuleFileNameA(nullptr, dir, MAX_PATH); if (char* s = strrchr(dir, '\\')) *s = 0;
    strcat_s(dir, "\\r4_capture"); CreateDirectoryA(dir, nullptr);
    char path[MAX_PATH + 32];
    D3DLOCKED_RECT lr{};
    if (ok && SUCCEEDED(sys->lpVtbl->LockRect(sys, &lr, nullptr, D3DLOCK_READONLY))) {
        sprintf_s(path, "%s\\%04d_d3d9.bmp", dir, n);
        FILE* f = nullptr;
        if (fopen_s(&f, path, "wb") == 0 && f) {
            const uint32_t W = sd.Width, Hh = sd.Height, img = W * Hh * 4;
            BITMAPFILEHEADER fh{0x4D42, static_cast<DWORD>(54 + img), 0, 0, 54};
            BITMAPINFOHEADER ih{40, static_cast<LONG>(W), -static_cast<LONG>(Hh), 1, 32, BI_RGB, img, 0, 0, 0, 0};
            fwrite(&fh, sizeof fh, 1, f); fwrite(&ih, sizeof ih, 1, f);
            for (uint32_t y = 0; y < Hh; ++y) fwrite(static_cast<uint8_t*>(lr.pBits) + static_cast<size_t>(y) * lr.Pitch, 4, W, f);
            fclose(f);
        }
        sys->lpVtbl->UnlockRect(sys);
        sprintf_s(path, "capture %s\\%04d_dx11.png", dir, n);
        Note(path);
        Log("r4: capture %04d (%ux%u)", n, sd.Width, sd.Height);
        ++n;
    } else Log("r4: capture failed");
    if (sys) sys->lpVtbl->Release(sys);
    if (rt) rt->lpVtbl->Release(rt);
    bb->lpVtbl->Release(bb);
}
volatile LONG g_inDevPresent;                          // device Present may call the swap chain's Present internally
HRESULT STDMETHODCALLTYPE Hk_Dev_Present(Dev* d, const RECT* a, const RECT* b, HWND w, const RGNDATA* r) {
    Capture(d);
    FrameEnd();
    SpFrame();   // short_path_build_1312: sp::OnFrame once per frame (main thread), mission poll
    InterlockedIncrement(&g_inDevPresent);
    const HRESULT hr = O_Dev_Present(d)(d, a, b, w, r);
    InterlockedDecrement(&g_inDevPresent);
    return hr;
}
Orig<decltype(IDirect3DSwapChain9Vtbl::Present)> O_SC_Present;
HRESULT STDMETHODCALLTYPE Hk_SC_Present(IDirect3DSwapChain9* sc, const RECT* a, const RECT* b, HWND w, const RGNDATA* r, DWORD fl) {
    if (!g_inDevPresent) {
        Dev* d = nullptr;
        if (SUCCEEDED(sc->lpVtbl->GetDevice(sc, &d)) && d) { Capture(d); d->lpVtbl->Release(d); }
        FrameEnd();
        SpFrame();   // short_path_build_1312
    }
    return O_SC_Present(sc)(sc, a, b, w, r, fl);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_GetBackBuffer(Dev* d, UINT sc, UINT i, D3DBACKBUFFER_TYPE t, IDirect3DSurface9** s) {
    const HRESULT hr = O_Dev_GetBackBuffer(d)(d, sc, i, t, s);
    if (SUCCEEDED(hr) && s && *s) { Lock l; if (!g_surf.count(K(*s))) { g_surf[K(*s)] = {kIdBackBuffer, kIdBackBuffer, 0, 0}; PatchSurface(*s); } }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_CreateTexture(Dev* d, UINT w, UINT h, UINT lv, DWORD u, D3DFORMAT f, D3DPOOL p, IDirect3DTexture9** t, HANDLE* sh) {
    const HRESULT hr = O_Dev_CreateTexture(d)(d, w, h, lv, u, f, p, t, sh);
    if (SUCCEEDED(hr) && t && *t) {
        Lock l;
        PatchTexture(*t);
        ultra::hitch::Count(ultra::hitch::C_TEX_NEW, 1);   // hitch_1412
        NewTex(*t, RT_TEX2D, w, h, 1, (*t)->lpVtbl->GetLevelCount(*t), u, f, p);
    }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_CreateVolumeTexture(Dev* d, UINT w, UINT h, UINT dp, UINT lv, DWORD u, D3DFORMAT f, D3DPOOL p, IDirect3DVolumeTexture9** t, HANDLE* sh) {
    const HRESULT hr = O_Dev_CreateVolumeTexture(d)(d, w, h, dp, lv, u, f, p, t, sh);
    if (SUCCEEDED(hr) && t && *t) { Lock l; ultra::hitch::Count(ultra::hitch::C_TEX_NEW, 1); PatchVolume(*t); NewTex(*t, RT_VOLUME, w, h, dp, (*t)->lpVtbl->GetLevelCount(*t), u, f, p); }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_CreateCubeTexture(Dev* d, UINT e, UINT lv, DWORD u, D3DFORMAT f, D3DPOOL p, IDirect3DCubeTexture9** t, HANDLE* sh) {
    const HRESULT hr = O_Dev_CreateCubeTexture(d)(d, e, lv, u, f, p, t, sh);
    if (SUCCEEDED(hr) && t && *t) { Lock l; ultra::hitch::Count(ultra::hitch::C_TEX_NEW, 1); PatchCube(*t); NewTex(*t, RT_CUBE, e, e, 1, (*t)->lpVtbl->GetLevelCount(*t), u, f, p); }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_CreateVertexBuffer(Dev* d, UINT n, DWORD u, DWORD fvf, D3DPOOL p, IDirect3DVertexBuffer9** b, HANDLE* sh) {
    const HRESULT hr = O_Dev_CreateVertexBuffer(d)(d, n, u, fvf, p, b, sh);
    if (SUCCEEDED(hr) && b && *b) {
        Lock l;
        ultra::hitch::Count(ultra::hitch::C_BUF_NEW, 1);   // hitch_1412
        PATCH((*b)->lpVtbl, Lock, VB); PATCH((*b)->lpVtbl, Unlock, VB); PATCH((*b)->lpVtbl, Release, VB);
        Obj o{g_nextId++, 0, 0, 0, 0, 0, 0, u, static_cast<uint32_t>(p), n, {}, nullptr};
        if ((u & D3DUSAGE_DYNAMIC) && !g_null) o.mirror.reset(new (std::nothrow) uint8_t[n]());   // null device memory is plain RAM already
        if (BufRec* r = BeginT<BufRec>(OP_CREATE_BUF)) *r = {o.id, 0, n, u, 0, 0};
        if (g_r7s) g_r7s->bufferInfo(o.id, u);   // R7.3: dynamic VB offsets are not part of a mesh key
        if (ultra::fpk::g_track && (u & D3DUSAGE_DYNAMIC)) ultra::fpk::NoteDynamic(o.id);   // frame_packet: never learned
        if (auto old = g_obj.find(K(*b)); old != g_obj.end()) { SpGenBump(); FpRetire(old->second.id); }   // short_path_build_1312: address reused without a seen Release
        const uint32_t id = o.id;
        g_obj[K(*b)] = std::move(o);
        FastSet(g_fObj, *b, id);
    }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_CreateIndexBuffer(Dev* d, UINT n, DWORD u, D3DFORMAT f, D3DPOOL p, IDirect3DIndexBuffer9** b, HANDLE* sh) {
    const HRESULT hr = O_Dev_CreateIndexBuffer(d)(d, n, u, f, p, b, sh);
    if (SUCCEEDED(hr) && b && *b) {
        Lock l;
        ultra::hitch::Count(ultra::hitch::C_BUF_NEW, 1);   // hitch_1412
        PATCH((*b)->lpVtbl, Lock, IB); PATCH((*b)->lpVtbl, Unlock, IB); PATCH((*b)->lpVtbl, Release, IB);
        Obj o{g_nextId++, 1, 0, 0, 0, 0, static_cast<uint32_t>(f), u, static_cast<uint32_t>(p), n, {}, nullptr};
        if ((u & D3DUSAGE_DYNAMIC) && !g_null) o.mirror.reset(new (std::nothrow) uint8_t[n]());
        if (BufRec* r = BeginT<BufRec>(OP_CREATE_BUF)) *r = {o.id, 1, n, u, static_cast<uint32_t>(f), 0};
        if (ultra::fpk::g_track && (u & D3DUSAGE_DYNAMIC)) ultra::fpk::NoteDynamic(o.id);   // frame_packet: never learned
        if (auto old = g_obj.find(K(*b)); old != g_obj.end()) { SpGenBump(); FpRetire(old->second.id); }   // short_path_build_1312: address reused without a seen Release
        const uint32_t id = o.id;
        g_obj[K(*b)] = std::move(o);
        FastSet(g_fObj, *b, id);
    }
    return hr;
}
void NewSurface(IDirect3DSurface9* s, uint32_t type, UINT w, UINT h, D3DFORMAT f, DWORD usage, D3DPOOL pool, uint32_t samples = 0) {
    const uint32_t id = NewTex(s, type, w, h, 1, 1, usage, f, pool, samples);
    g_surf[K(s)] = {id, id, 0, 0};
    PatchSurface(s);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_CreateRenderTarget(Dev* d, UINT w, UINT h, D3DFORMAT f, D3DMULTISAMPLE_TYPE ms, DWORD q, BOOL lk, IDirect3DSurface9** s, HANDLE* sh) {
    const HRESULT hr = O_Dev_CreateRenderTarget(d)(d, w, h, f, ms, q, lk, s, sh);
    if (SUCCEEDED(hr) && s && *s) { Lock l; NewSurface(*s, RT_SURF_RT, w, h, f, D3DUSAGE_RENDERTARGET, D3DPOOL_DEFAULT, static_cast<uint32_t>(ms)); }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_CreateDepthStencilSurface(Dev* d, UINT w, UINT h, D3DFORMAT f, D3DMULTISAMPLE_TYPE ms, DWORD q, BOOL dc, IDirect3DSurface9** s, HANDLE* sh) {
    const HRESULT hr = O_Dev_CreateDepthStencilSurface(d)(d, w, h, f, ms, q, dc, s, sh);
    if (SUCCEEDED(hr) && s && *s) { Lock l; NewSurface(*s, RT_SURF_DS, w, h, f, D3DUSAGE_DEPTHSTENCIL, D3DPOOL_DEFAULT, static_cast<uint32_t>(ms)); }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_CreateOffscreenPlainSurface(Dev* d, UINT w, UINT h, D3DFORMAT f, D3DPOOL p, IDirect3DSurface9** s, HANDLE* sh) {
    const HRESULT hr = O_Dev_CreateOffscreenPlainSurface(d)(d, w, h, f, p, s, sh);
    if (SUCCEEDED(hr) && s && *s) { Lock l; NewSurface(*s, RT_SURF_PLAIN, w, h, f, 0, p); }
    return hr;
}
void Rect4(int32_t* o, const RECT* r) { o[0] = r->left; o[1] = r->top; o[2] = r->right; o[3] = r->bottom; }
HRESULT STDMETHODCALLTYPE Hk_Dev_UpdateSurface(Dev* d, IDirect3DSurface9* a, const RECT* r, IDirect3DSurface9* b, const POINT* pt) {
    {
        Lock l;
        if (auto* u = BeginT<UpdateSurfRec>(OP_UPDATE_SURF)) {
            *u = {SurfId(a), SurfId(b), r ? 1u : 0u, pt ? 1u : 0u, {}, {}};
            if (r) Rect4(u->rect, r);
            if (pt) { u->point[0] = pt->x; u->point[1] = pt->y; }
        }
    }
    return O_Dev_UpdateSurface(d)(d, a, r, b, pt);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_UpdateTexture(Dev* d, IDirect3DBaseTexture9* a, IDirect3DBaseTexture9* b) {
    {
        Lock l;
        auto ia = g_obj.find(K(a)), ib = g_obj.find(K(b));
        if (ia != g_obj.end() && ib != g_obj.end()) Put(OP_UPDATE_TEX, {ia->second.id, ib->second.id});
    }
    return O_Dev_UpdateTexture(d)(d, a, b);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_StretchRect(Dev* d, IDirect3DSurface9* a, const RECT* ra, IDirect3DSurface9* b, const RECT* rb, D3DTEXTUREFILTERTYPE f) {
    {
        Lock l;
        if (!g_drop)
            if (auto* s = BeginT<StretchRec>(OP_STRETCH)) {
                *s = {SurfId(a), SurfId(b), static_cast<uint32_t>(f), ra ? 1u : 0u, rb ? 1u : 0u, 0, {}, {}};
                if (ra) Rect4(s->srcRect, ra);
                if (rb) Rect4(s->dstRect, rb);
            }
    }
    return O_Dev_StretchRect(d)(d, a, ra, b, rb, f);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_ColorFill(Dev* d, IDirect3DSurface9* s, const RECT* r, D3DCOLOR c) {
    {
        Lock l;
        if (!g_drop)
            if (uint8_t* p = Begin(OP_COLORFILL, 28)) {
                uint32_t v[7] = {SurfId(s), r ? 1u : 0u, 0, 0, 0, 0, c};
                if (r) Rect4(reinterpret_cast<int32_t*>(v + 2), r);
                memcpy(p, v, sizeof v);
            }
    }
    return O_Dev_ColorFill(d)(d, s, r, c);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetRenderTarget(Dev* d, DWORD i, IDirect3DSurface9* s) {
    const HRESULT hr = O_Dev_SetRenderTarget(d)(d, i, s);
    if (SUCCEEDED(hr)) { Lock l; const uint32_t id = SurfId(s); if (ultra::fpk::g_track && i == 0) ultra::fpk::g_dev.rt0 = id; Put(OP_SET_RT, {i, id}); }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_GetRenderTarget(Dev* d, DWORD i, IDirect3DSurface9** s) {
    const HRESULT hr = O_Dev_GetRenderTarget(d)(d, i, s);
    if (SUCCEEDED(hr) && s && *s) { Lock l; SurfId(*s); }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetDepthStencilSurface(Dev* d, IDirect3DSurface9* s) {
    const HRESULT hr = O_Dev_SetDepthStencilSurface(d)(d, s);
    if (SUCCEEDED(hr)) { Lock l; const uint32_t id = SurfId(s); if (ultra::fpk::g_track) ultra::fpk::g_dev.ds = id; Put(OP_SET_DS, {id}); }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_GetDepthStencilSurface(Dev* d, IDirect3DSurface9** s) {
    const HRESULT hr = O_Dev_GetDepthStencilSurface(d)(d, s);
    if (SUCCEEDED(hr) && s && *s) { Lock l; SurfId(*s); }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_Clear(Dev* d, DWORD n, const D3DRECT* r, DWORD fl, D3DCOLOR c, float z, DWORD st) {
    {
        Lock l;
        const uint32_t cnt = r ? n : 0;
        if (!g_drop)
            if (auto* p = BeginT<ClearRec>(OP_CLEAR, cnt * 16)) {
                *p = {cnt, fl, c, z, st, 0};
                if (cnt) memcpy(p + 1, r, cnt * 16);
            }
    }
    return O_Dev_Clear(d)(d, n, r, fl, c, z, st);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetViewport(Dev* d, const D3DVIEWPORT9* v) {
    const HRESULT hr = O_Dev_SetViewport(d)(d, v);
    if (SUCCEEDED(hr) && v) {
        Lock l;
        if (ultra::fpk::g_track) { uint32_t* vp = ultra::fpk::g_dev.vp; vp[0] = v->X; vp[1] = v->Y; vp[2] = v->Width; vp[3] = v->Height; }   // frame_packet
        if (uint8_t* p = Begin(OP_VIEWPORT, 24)) { uint32_t u[4] = {v->X, v->Y, v->Width, v->Height}; memcpy(p, u, 16); memcpy(p + 16, &v->MinZ, 4); memcpy(p + 20, &v->MaxZ, 4); }
    }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetClipPlane(Dev* d, DWORD i, const float* pl) {
    SP_CAPDATA(sp::OK_CLIP, i, 0, pl, 4);   // short_path_build_1312 capture (short_path=2)
    const HRESULT hr = O_Dev_SetClipPlane(d)(d, i, pl);
    if (SUCCEEDED(hr) && pl) { Lock l; if (uint8_t* p = Begin(OP_CLIPPLANE, 20)) { memcpy(p, &i, 4); memcpy(p + 4, pl, 16); } }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetRenderState(Dev* d, D3DRENDERSTATETYPE s, DWORD v) {
    SP_CAP(sp::OK_RS, static_cast<uint32_t>(s), v, 0, 0, 0, 0, nullptr);
    const HRESULT hr = O_Dev_SetRenderState(d)(d, s, v);
    if (SUCCEEDED(hr) && static_cast<uint32_t>(s) < 256) {
        Lock l;
        const uint32_t i = s, bit = 1u << (i & 31);
        if (!(g_rsKnown[i >> 5] & bit) || g_rs[i] != v) {
            g_rsKnown[i >> 5] |= bit; g_rs[i] = v;
            if (g_fastRec) PutState2(OP_SET_RS, i, v); else PutState(OP_SET_RS, {i, v});
        }
    }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_CreateStateBlock(Dev* d, D3DSTATEBLOCKTYPE t, IDirect3DStateBlock9** sb) {
    static int n; if (n++ < 5) Log("r4: game uses CreateStateBlock(%d): state applied by it is NOT mirrored", t);
    return O_Dev_CreateStateBlock(d)(d, t, sb);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_BeginStateBlock(Dev* d) {
    static int n; if (n++ < 5) Log("r4: game uses BeginStateBlock: state applied by it is NOT mirrored");
    return O_Dev_BeginStateBlock(d)(d);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetTexture(Dev* d, DWORD st, IDirect3DBaseTexture9* t) {
    SP_CAP(sp::OK_TEX, st, 0, 0, 0, 0, 0, t);
    const HRESULT hr = O_Dev_SetTexture(d)(d, st, t);
    if (SUCCEEDED(hr)) {
        Lock l;
        uint32_t id = 0;
        if (g_fastRec) {   // fast_rec: flat id table, direct stores
            id = FastObjId(t);
            if (t && !id) { static int n; if (n++ < 10) Log("r4: SetTexture(%lu) with an unknown texture", st); }
            FpTex(st, id);   // frame_packet
            PutState2(OP_SET_TEX, st, id);
            return hr;
        }
        if (t) {
            auto it = g_obj.find(K(t));
            if (it != g_obj.end()) id = it->second.id;
            else { static int n; if (n++ < 10) Log("r4: SetTexture(%lu) with an unknown texture", st); }
        }
        FpTex(st, id);   // frame_packet
        PutState(OP_SET_TEX, {st, id});
    }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetSamplerState(Dev* d, DWORD sm, D3DSAMPLERSTATETYPE t, DWORD v) {
    SP_CAP(sp::OK_SS, sm, static_cast<uint32_t>(t), v, 0, 0, 0, nullptr);
    const HRESULT hr = O_Dev_SetSamplerState(d)(d, sm, t, v);
    if (SUCCEEDED(hr)) {
        Lock l;
        const uint32_t k = (sm << 8) | (static_cast<uint32_t>(t) & 0xFF);
        auto it = g_ss.find(k);
        if (it == g_ss.end() || it->second != v) { g_ss[k] = v; if (g_fastRec) PutState3(OP_SET_SS, sm, static_cast<uint32_t>(t), v); else PutState(OP_SET_SS, {sm, static_cast<uint32_t>(t), v}); }
    }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetScissorRect(Dev* d, const RECT* r) {
    const HRESULT hr = O_Dev_SetScissorRect(d)(d, r);
    if (SUCCEEDED(hr) && r) { Lock l; if (uint8_t* p = Begin(OP_SCISSOR, 16)) Rect4(reinterpret_cast<int32_t*>(p), r); }
    return hr;
}
// R5: while the host presents into the game window, the game's own draws are not executed (g_skipFrame, set per frame).
HRESULT STDMETHODCALLTYPE Hk_Dev_DrawPrimitive(Dev* d, D3DPRIMITIVETYPE t, UINT sv, UINT n) {
    SP_CAP(sp::OK_DRAW, static_cast<uint32_t>(t), 0, sv, 0, 0, n, nullptr);
    r7groups::OnD3DDraw(d);   // L 09/12 [r7] state_op: a waiting group op takes the pass state of this draw (before its record)
    { Lock l;
      if (!g_drop) {
        if (g_r7s) { R7sGuard g; g_r7s->draw(false, static_cast<uint32_t>(t), 0, 0, 0, sv, n); }   // R7.3
        else if (g_fastRec) Put3(OP_DRAW, static_cast<uint32_t>(t), sv, n);
        else Put(OP_DRAW, {static_cast<uint32_t>(t), sv, n});
        ++g_draws; } if (g_skipFrame) return D3D_OK; }
    return O_Dev_DrawPrimitive(d)(d, t, sv, n);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_DrawIndexedPrimitive(Dev* d, D3DPRIMITIVETYPE t, INT bv, UINT mi, UINT nv, UINT si, UINT n) {
    SP_CAP(sp::OK_DRAW_IDX, static_cast<uint32_t>(t), static_cast<uint32_t>(bv), mi, nv, si, n, nullptr);
    r7groups::OnD3DDraw(d);   // L 09/12 [r7] state_op: a waiting group op takes the pass state of this draw (before its record)
    { Lock l;
      if (!g_drop) {
        if (g_r7s) { R7sGuard g; g_r7s->draw(true, static_cast<uint32_t>(t), bv, mi, nv, si, n); }   // R7.3
        else if (g_fastRec) {   // fast_rec: direct stores (DrawIdxRec layout)
            uint32_t* p = BeginSmall(OP_DRAW_IDX, sizeof(DrawIdxRec));
            if (p) { p[0] = static_cast<uint32_t>(t); p[1] = static_cast<uint32_t>(bv); p[2] = mi; p[3] = nv; p[4] = si; p[5] = n; }
            if (g_fastRec == 2) FastCheckRec(p, OP_DRAW_IDX, {static_cast<uint32_t>(t), static_cast<uint32_t>(bv), mi, nv, si, n});
        }
        else if (auto* p = BeginT<DrawIdxRec>(OP_DRAW_IDX)) *p = {static_cast<uint32_t>(t), bv, mi, nv, si, n};
        ++g_draws; } if (g_skipFrame) return D3D_OK; }
    return O_Dev_DrawIndexedPrimitive(d)(d, t, bv, mi, nv, si, n);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_DrawPrimitiveUP(Dev* d, D3DPRIMITIVETYPE t, UINT n, const void* v, UINT stride) {
    r7groups::OnD3DDraw(d);   // L 09/12 [r7] state_op: a waiting group op takes the pass state of this draw (before its record)
    {
        Lock l;
        if (ultra::fpk::g_track) FpStream(0, 0, 0, 0);   // frame_packet: D3D9 unsets stream 0 after an UP draw
        const uint32_t vb = VertsFor(t, n) * stride;
        if (!g_drop && v)
            if (uint8_t* p = Begin(OP_DRAW_UP, 16 + vb)) { uint32_t h[4] = {static_cast<uint32_t>(t), n, stride, vb}; memcpy(p, h, 16); memcpy(p + 16, v, vb); ++g_draws; }
        if (g_skipFrame) { d->lpVtbl->SetStreamSource(d, 0, nullptr, 0, 0); return D3D_OK; }   // D3D9 rule: UP draws unset stream 0
    }
    return O_Dev_DrawPrimitiveUP(d)(d, t, n, v, stride);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_DrawIndexedPrimitiveUP(Dev* d, D3DPRIMITIVETYPE t, UINT mi, UINT nv, UINT n, const void* idx, D3DFORMAT f, const void* v, UINT stride) {
    r7groups::OnD3DDraw(d);   // L 09/12 [r7] state_op (see Hk_Dev_DrawPrimitive)
    {
        Lock l;
        if (ultra::fpk::g_track) { FpStream(0, 0, 0, 0); FpIndices(0); }   // frame_packet: stream 0 and indices unset
        const uint32_t ib = VertsFor(t, n) * (f == D3DFMT_INDEX32 ? 4 : 2), vb = (mi + nv) * stride;
        if (!g_drop && idx && v)
            if (auto* p = BeginT<DrawIdxUpRec>(OP_DRAW_IDX_UP, AlignUp(ib) + vb)) {
                *p = {static_cast<uint32_t>(t), mi, nv, n, static_cast<uint32_t>(f), stride, ib, vb};
                uint8_t* q = reinterpret_cast<uint8_t*>(p + 1);
                memcpy(q, idx, ib); memcpy(q + AlignUp(ib), v, vb); ++g_draws;
            }
        if (g_skipFrame) { d->lpVtbl->SetStreamSource(d, 0, nullptr, 0, 0); d->lpVtbl->SetIndices(d, nullptr); return D3D_OK; }
    }
    return O_Dev_DrawIndexedPrimitiveUP(d)(d, t, mi, nv, n, idx, f, v, stride);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_CreateVertexDeclaration(Dev* d, const D3DVERTEXELEMENT9* e, IDirect3DVertexDeclaration9** o) {
    const HRESULT hr = O_Dev_CreateVertexDeclaration(d)(d, e, o);
    if (SUCCEEDED(hr) && e && o && *o) {
        Lock l;
        ultra::hitch::Count(ultra::hitch::C_DECL_NEW, 1);   // hitch_1412
        uint32_t n = 0; while (n < 64 && e[n].Stream != 0xFF) ++n;
        if (auto old = g_decl.find(K(*o)); old != g_decl.end()) { SpGenBump(); FpRetire(old->second); }   // short_path_build_1312: declarations have no destroy hook: reuse = new object (+ frame_packet)
        const uint32_t id = g_nextId++; g_decl[K(*o)] = id; FastSet(g_fDecl, *o, id);
        if (auto* p = BeginT<DeclRec>(OP_CREATE_DECL, n * 8)) { *p = {id, n}; memcpy(p + 1, e, n * 8); }
    }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetVertexDeclaration(Dev* d, IDirect3DVertexDeclaration9* x) {
    SP_CAP(sp::OK_DECL, 0, 0, 0, 0, 0, 0, x);
    const HRESULT hr = O_Dev_SetVertexDeclaration(d)(d, x);
    if (SUCCEEDED(hr) && g_fastRec) { Lock l; const uint32_t id = FastMapId(g_fDecl, g_decl, x); FpDecl(id); if (g_r7s) g_r7s->decl(id); else Put1(OP_SET_DECL, id); return hr; }   // fast_rec
    if (SUCCEEDED(hr)) { Lock l; auto it = g_decl.find(K(x)); const uint32_t id = it != g_decl.end() ? it->second : 0u; FpDecl(id);
        if (g_r7s) g_r7s->decl(id); else Put(OP_SET_DECL, {id}); }   // R7.3: deferred to the draw
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetFVF(Dev* d, DWORD f) {
    const HRESULT hr = O_Dev_SetFVF(d)(d, f);
    if (SUCCEEDED(hr)) { Lock l; FpDecl(ultra::fpk::kDeclFvf); if (g_r7s) g_r7s->fvf(f); else if (g_fastRec) Put1(OP_SET_FVF, f); else Put(OP_SET_FVF, {f}); }
    return hr;
}
void NewShader(const void* sh, const DWORD* fn, uint32_t stage) {
    const uint32_t bytes = BytecodeBytes(fn), id = g_nextId++;
    if (auto old = g_sh.find(K(sh)); old != g_sh.end()) { SpGenBump(); FpRetire(old->second); }   // short_path_build_1312: shaders have no destroy hook: reuse = new object (+ frame_packet)
    g_sh[K(sh)] = id;
    FastSet(g_fSh, sh, id);
    if (auto* p = BeginT<ShaderRec>(OP_CREATE_SHADER, bytes)) { *p = {id, stage, bytes, 0}; memcpy(p + 1, fn, bytes); }
}
HRESULT STDMETHODCALLTYPE Hk_Dev_CreateVertexShader(Dev* d, const DWORD* fn, IDirect3DVertexShader9** o) {
    const HRESULT hr = O_Dev_CreateVertexShader(d)(d, fn, o);
    if (SUCCEEDED(hr) && fn && o && *o) { Lock l; ultra::hitch::Count(ultra::hitch::C_SHADER_NEW, 1); NewShader(*o, fn, 0); }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_CreatePixelShader(Dev* d, const DWORD* fn, IDirect3DPixelShader9** o) {
    const HRESULT hr = O_Dev_CreatePixelShader(d)(d, fn, o);
    if (SUCCEEDED(hr) && fn && o && *o) { Lock l; ultra::hitch::Count(ultra::hitch::C_SHADER_NEW, 1); NewShader(*o, fn, 1); }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetVertexShader(Dev* d, IDirect3DVertexShader9* s) {
    SP_CAP(sp::OK_VS, 0, 0, 0, 0, 0, 0, s);
    const HRESULT hr = O_Dev_SetVertexShader(d)(d, s);
    if (SUCCEEDED(hr) && g_fastRec) { Lock l; const uint32_t id = FastMapId(g_fSh, g_sh, s); FpShader(false, id); PutState1(OP_SET_VS, id); return hr; }   // fast_rec
    if (SUCCEEDED(hr)) { Lock l; auto it = g_sh.find(K(s)); const uint32_t id = it != g_sh.end() ? it->second : 0u; FpShader(false, id); PutState(OP_SET_VS, {id}); }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetPixelShader(Dev* d, IDirect3DPixelShader9* s) {
    SP_CAP(sp::OK_PS, 0, 0, 0, 0, 0, 0, s);
    const HRESULT hr = O_Dev_SetPixelShader(d)(d, s);
    if (SUCCEEDED(hr) && g_fastRec) { Lock l; const uint32_t id = FastMapId(g_fSh, g_sh, s); FpShader(true, id); PutState1(OP_SET_PS, id); return hr; }   // fast_rec
    if (SUCCEEDED(hr)) { Lock l; auto it = g_sh.find(K(s)); const uint32_t id = it != g_sh.end() ? it->second : 0u; FpShader(true, id); PutState(OP_SET_PS, {id}); }
    return hr;
}
void Consts(uint16_t op, UINT start, const float* c, UINT n) {
    if (!c || !n || start >= 256) return;
    n = std::min<UINT>(n, 256 - start);
    if (g_r7s) { g_r7s->consts(op == OP_SET_PSC ? 1 : 0, start, c, n); return; }   // R7.3: words only, sent at the draw if changed
    if (g_fastRec) {   // fast_rec: one check, direct stores
        uint32_t* p = BeginSmall(op, 8 + n * 16);
        if (!p) return;
        p[0] = start; p[1] = n; memcpy(p + 2, c, n * 16);
        if (g_fastRec == 2) {
            const Rec* r = reinterpret_cast<const Rec*>(p) - 1;
            ++g_fastChecks;
            if (r->op != op || r->flags || r->size != AlignUp(sizeof(Rec) + 8 + n * 16) || memcmp(p + 2, c, n * 16)) ++g_fastBad;
        }
        return;
    }
    if (uint8_t* p = Begin(op, 8 + n * 16)) { uint32_t h[2] = {start, n}; memcpy(p, h, 8); memcpy(p + 8, c, n * 16); }
}
// ---- [r4] gui_tint_probe=N (DX11 12/12, diagnosis, default 0 = off). USN21 s11 on main only: the GUI panel / objective banner /
// compass tint came out white. The dump's GUI draw had vs c85-c88 = (1 0 0 0)(1 1 1 1)(1 0 0 0)(1 1 1 1) where LG shows a
// dark translucent panel. This keeps a copy of vs c81-c88. After a set that touches them leaves c86 = c88 = (1,1,1,1) with
// c85 = (1,0,0,0), it logs (at most N lines, one per distinct caller chain) the calling thread's x87 control word + MXCSR
// and the code addresses on the stack (exe / lifted DLL code). The first call also logs a baseline CW / MXCSR line.
// Compare main vs LG. Reads only the caller's constant array and the own stack (CaptureStackBackTrace).
int g_tintProbe = -1; volatile LONG g_tintLines; float g_vsShadow[8][4]; std::vector<uint32_t>* g_tintSeen;
void TintModOff(void* a, char* out, size_t n) {
    HMODULE m = nullptr; char path[MAX_PATH] = "?";
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, static_cast<LPCSTR>(a), &m) && m) {
        GetModuleFileNameA(m, path, MAX_PATH);
        const char* b = strrchr(path, '\\'); snprintf(out, n, "%s+%X", b ? b + 1 : path, static_cast<unsigned>(reinterpret_cast<uintptr_t>(a) - reinterpret_cast<uintptr_t>(m)));
    } else snprintf(out, n, "%p", a);
}
void TintProbe(UINT s, const float* c, UINT n) {
    if (g_tintProbe < 0) {
        g_tintProbe = IniInt("r4", "gui_tint_probe", 0);
        if (g_tintProbe > 0) {
            unsigned short cw = 0; __asm fnstcw cw
            Log("r4shadow: gui_tint_probe ON (%d lines); baseline device thread %lu CW %04X MXCSR %08X", g_tintProbe, GetCurrentThreadId(), cw, _mm_getcsr());
            g_tintSeen = new (std::nothrow) std::vector<uint32_t>;
        }
    }
    if (g_tintProbe <= 0 || !c || s > 88 || s + n <= 81 || g_tintLines >= g_tintProbe) return;
    for (UINT r = std::max<UINT>(s, 81); r < std::min<UINT>(s + n, 89); ++r) memcpy(g_vsShadow[r - 81], c + (r - s) * 4, 16);
    const float (&v)[8][4] = g_vsShadow;   // v[4] = c85 ... v[7] = c88
    auto eq = [](const float* a, float x, float y, float z, float w) { return a[0] == x && a[1] == y && a[2] == z && a[3] == w; };
    if (!(eq(v[4], 1, 0, 0, 0) && eq(v[5], 1, 1, 1, 1) && eq(v[7], 1, 1, 1, 1))) return;
    void* fr[24] = {}; const USHORT nf = CaptureStackBackTrace(1, 24, fr, nullptr);
    uint32_t h = 2166136261u; for (USHORT i = 0; i < nf; ++i) h = (h ^ static_cast<uint32_t>(reinterpret_cast<uintptr_t>(fr[i]))) * 16777619u;
    if (g_tintSeen) { for (uint32_t x : *g_tintSeen) if (x == h) return; g_tintSeen->push_back(h); }
    unsigned short cw = 0; __asm fnstcw cw
    char st[1600]; size_t len = 0; st[0] = 0;
    for (USHORT i = 0; i < nf && len + 2 < sizeof st; ++i) { char m[96]; TintModOff(fr[i], m, sizeof m); const int k = snprintf(st + len, sizeof st - len, " %s", m); if (k > 0) len += static_cast<size_t>(k); }
    InterlockedIncrement(&g_tintLines);
    Log("r4shadow: GUI TINT WHITE set c%u+%u thread %lu CW %04X MXCSR %08X c81 (%g %g %g %g) c84 (%g %g %g %g); code:%s", s, n, GetCurrentThreadId(), cw, _mm_getcsr(),
        v[0][0], v[0][1], v[0][2], v[0][3], v[3][0], v[3][1], v[3][2], v[3][3], st);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetVertexShaderConstantF(Dev* d, UINT s, const float* c, UINT n) {
    SP_CAPDATA(sp::OK_VSC, s, n, c, n * 4u);
    const HRESULT hr = O_Dev_SetVertexShaderConstantF(d)(d, s, c, n);
    if (SUCCEEDED(hr)) { Lock l; Consts(OP_SET_VSC, s, c, n); if (g_tintProbe) TintProbe(s, c, n); }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetPixelShaderConstantF(Dev* d, UINT s, const float* c, UINT n) {
    SP_CAPDATA(sp::OK_PSC, s, n, c, n * 4u);
    const HRESULT hr = O_Dev_SetPixelShaderConstantF(d)(d, s, c, n);
    if (SUCCEEDED(hr)) { Lock l; Consts(OP_SET_PSC, s, c, n); }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetStreamSource(Dev* d, UINT s, IDirect3DVertexBuffer9* b, UINT off, UINT stride) {
    SP_CAP(sp::OK_STREAM, s, off, stride, 0, 0, 0, b);
    const HRESULT hr = O_Dev_SetStreamSource(d)(d, s, b, off, stride);
    if (SUCCEEDED(hr) && g_fastRec) { Lock l; const uint32_t id = FastObjId(b); FpStream(s, id, off, stride); if (g_r7s) g_r7s->stream(s, id, off, stride); else Put4(OP_SET_STREAM, s, id, off, stride); return hr; }   // fast_rec
    if (SUCCEEDED(hr)) { Lock l; auto it = g_obj.find(K(b)); const uint32_t id = b && it != g_obj.end() ? it->second.id : 0u; FpStream(s, id, off, stride);
        if (g_r7s) g_r7s->stream(s, id, off, stride); else Put(OP_SET_STREAM, {s, id, off, stride}); }   // R7.3: deferred
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetStreamSourceFreq(Dev* d, UINT s, UINT v) {
    SP_CAP(sp::OK_FREQ, s, v, 0, 0, 0, 0, nullptr);
    const HRESULT hr = O_Dev_SetStreamSourceFreq(d)(d, s, v);
    if (SUCCEEDED(hr)) { Lock l; FpFreq(s, v); if (g_r7s) g_r7s->freq(s, v); else if (g_fastRec) Put2(OP_SET_FREQ, s, v); else Put(OP_SET_FREQ, {s, v}); }
    return hr;
}
HRESULT STDMETHODCALLTYPE Hk_Dev_SetIndices(Dev* d, IDirect3DIndexBuffer9* b) {
    SP_CAP(sp::OK_INDICES, 0, 0, 0, 0, 0, 0, b);
    const HRESULT hr = O_Dev_SetIndices(d)(d, b);
    if (SUCCEEDED(hr) && g_fastRec) { Lock l; const uint32_t id = FastObjId(b); FpIndices(id); if (g_r7s) g_r7s->indices(id); else Put1(OP_SET_INDICES, id); return hr; }   // fast_rec
    if (SUCCEEDED(hr)) { Lock l; auto it = g_obj.find(K(b)); const uint32_t id = b && it != g_obj.end() ? it->second.id : 0u; FpIndices(id);
        if (g_r7s) g_r7s->indices(id); else Put(OP_SET_INDICES, {id}); }   // R7.3: deferred

    return hr;
}

// R5 diagnostics: the game reading GPU results back (these would be empty while its D3D9 draws are skipped)
uint32_t g_readbacks;
HRESULT STDMETHODCALLTYPE Hk_Dev_GetRenderTargetData(Dev* d, IDirect3DSurface9* rt, IDirect3DSurface9* dst) {
    {
        Lock l; ++g_readbacks;
        static int n;
        if (n < 20) {
            ++n; D3DSURFACE_DESC sd{}; if (rt) rt->lpVtbl->GetDesc(rt, &sd);
            const uint32_t id = SurfId(rt); auto it = g_surf.find(K(rt));
            Log("r4: frame %u GetRenderTargetData(surface %u of res %u, %ux%u fmt %u)%s", g_frame, id, it != g_surf.end() ? it->second.res : 0,
                sd.Width, sd.Height, sd.Format, g_skipFrame ? " WHILE D3D9 DRAWS ARE SKIPPED" : "");
        }
    }
    return O_Dev_GetRenderTargetData(d)(d, rt, dst);
}
HRESULT STDMETHODCALLTYPE Hk_Dev_CreateQuery(Dev* d, D3DQUERYTYPE t, IDirect3DQuery9** q) {
    static int n; if (q && n < 10) { ++n; Log("r4: CreateQuery(type %d)", t); }
    return O_Dev_CreateQuery(d)(d, t, q);
}

void PatchDevice(Dev* d) {
    auto* vt = d->lpVtbl;
    PATCH(vt, Reset, Dev); PATCH(vt, Present, Dev); PATCH(vt, GetBackBuffer, Dev); PATCH(vt, CreateTexture, Dev); PATCH(vt, CreateVolumeTexture, Dev);
    PATCH(vt, CreateCubeTexture, Dev); PATCH(vt, CreateVertexBuffer, Dev); PATCH(vt, CreateIndexBuffer, Dev); PATCH(vt, CreateRenderTarget, Dev);
    PATCH(vt, CreateDepthStencilSurface, Dev); PATCH(vt, UpdateSurface, Dev); PATCH(vt, UpdateTexture, Dev); PATCH(vt, StretchRect, Dev);
    PATCH(vt, ColorFill, Dev); PATCH(vt, CreateOffscreenPlainSurface, Dev); PATCH(vt, SetRenderTarget, Dev); PATCH(vt, GetRenderTarget, Dev);
    PATCH(vt, SetDepthStencilSurface, Dev); PATCH(vt, GetDepthStencilSurface, Dev); PATCH(vt, Clear, Dev); PATCH(vt, SetViewport, Dev);
    PATCH(vt, SetClipPlane, Dev); PATCH(vt, SetRenderState, Dev); PATCH(vt, CreateStateBlock, Dev); PATCH(vt, BeginStateBlock, Dev);
    PATCH(vt, SetTexture, Dev); PATCH(vt, SetSamplerState, Dev); PATCH(vt, SetScissorRect, Dev); PATCH(vt, DrawPrimitive, Dev);
    PATCH(vt, DrawIndexedPrimitive, Dev); PATCH(vt, DrawPrimitiveUP, Dev); PATCH(vt, DrawIndexedPrimitiveUP, Dev);
    PATCH(vt, CreateVertexDeclaration, Dev); PATCH(vt, SetVertexDeclaration, Dev); PATCH(vt, SetFVF, Dev); PATCH(vt, CreateVertexShader, Dev);
    PATCH(vt, SetVertexShader, Dev); PATCH(vt, SetVertexShaderConstantF, Dev); PATCH(vt, SetStreamSource, Dev); PATCH(vt, SetStreamSourceFreq, Dev);
    PATCH(vt, SetIndices, Dev); PATCH(vt, CreatePixelShader, Dev); PATCH(vt, SetPixelShader, Dev); PATCH(vt, SetPixelShaderConstantF, Dev);
    PATCH(vt, GetRenderTargetData, Dev); PATCH(vt, CreateQuery, Dev);
}

// R7.3: turn the encoder on once the host is attached (before the device and its buffers exist). Needs the C01 window
// (r7scene, [r7] scene=1), the engine records of R7.2 ([r7] shadow=1) and a host that announced kHostCapR7s.
void R7sStart() {
    if (!IniInt("r7", "scene", 0) || g_r7s) return;
    if (!r7scene::Installed()) { Log("r7s: [r7] scene=1 but the C01 window is not installed: R7.3 off"); return; }
    MemoryBarrier();
    const uint32_t caps = H ? H->reserved[r7s::kHostCapsIndex] : 0;
    if (!(caps & r7s::kHostCapR7s)) { Log("r7s: host without R7.3 support (caps %08X): R7.3 off, D3D9 records as before", caps); return; }
    if (!IniInt("r7", "shadow", 0)) Log("r7s: [r7] shadow=0: no engine records, every draw goes as D3D9 records (only constant de-duplication)");
    static r7s::Encoder enc;
    enc.init(&g_r7sSink, IniInt("r7", "scene_cache", 1) ? 1 : 0);
    // R7.4a (DX11 09/12): material state in SOP_DRAW; default off, needs a host with kHostCapState
    const bool stOn = IniInt("r7", "scene_state", 0) != 0 && (caps & r7s::kHostCapState) != 0;
    if (IniInt("r7", "scene_state", 0) && !stOn) Log("r7s: [r7] scene_state=1 but the host has no R7.4a support (caps %08X): state as D3D9 records", caps);
    enc.setStateOn(stOn);
    g_r7s = &enc;
    { R7sGuard g; enc.reset(1); }
    Log("r7s: R7.3 compact engine draws ON (constant cache per pass/material %s, R7.4a material state %s)", IniInt("r7", "scene_cache", 1) ? "on" : "off", stOn ? "ON" : "off");
    // COMP lines (DX11 09/12, MOD/native/COMP_LINE.md), counters only. r7.scene: calls = engine draws sent compact (SOP_DRAW),
    // fallback = draws sent as D3D9 records (no engine record / not compactable), bad = 0 (the host's COMP r7.scene.host and
    // COMP r7.s0 lines in bsp_r4host.log carry the decode errors and differences). r7.state: calls = state sets deferred,
    // fallback 0 (sets flushed as D3D9 records before a state-reading op are part of the design, not a failure).
    ultra::CompRegister("r7.scene", "replace", [](ultra::CompStats& s) { if (const r7s::Encoder* e = g_r7s) { s.calls = (long long)e->st.compact; s.fallback = (long long)e->st.passD3d9; } });
    if (stOn) ultra::CompRegister("r7.state", "replace", [](ultra::CompStats& s) { if (const r7s::Encoder* e = g_r7s) s.calls = (long long)e->st.stIn; });
}
void R7sLogStats() {
    if (!g_r7s) return;
    const r7s::EncStats& s = g_r7s->st;
    Log("r7s: %llu compact draws, %llu D3D9 draws, %llu raw EOP, %u meshes (%llu defs, %llu offset overrides), %zu cb keys, constants written %llu / sent %llu / from cache %llu, resets %llu, %llu records %.1f MB",
        s.compact, s.passD3d9, s.eopRaw, g_r7s->meshCount(), s.meshDefs, s.offsetOverrides, g_r7s->cbKeys(), s.cIn, s.cSent, s.cFromCache, s.resets, s.recsOut, s.bytesOut / 1048576.0);
    if (g_r7s->stateOn()) Log("r7s: R7.4a state: %llu sets, %llu sent in SOP_DRAW, %llu from key blocks, %llu as D3D9 records", s.stIn, s.stSent, s.stKey, s.stRaw);
}

// ---- parallel_frame_1312 frame_packet (13/12, CHUA THU in game): the recorder side for fpk:: (all called on the main thread) and
// the shared memory, once the device exists and its slots are ours. [frame_packet] shadow=0: fpk::Install did nothing, OnRingStart
// returns at once (no mapping, g_on / g_track stay 0).
bool FpReady() { return g_active && !g_drop; }
uint32_t FpFrame() { return g_frame; }
bool FpEmit(uint16_t op, const void* payload, uint32_t bytes) {   // OP_FP_FRAME: like the range, no r7s barrier
    Lock l;
    const bool was = g_r7sIn;
    g_r7sIn = true;
    uint8_t* p = Begin(op, bytes);   // flushes a pending range first
    if (p) memcpy(p, payload, bytes);
    g_r7sIn = was;
    return p != nullptr;
}
void FpFlushLocked() { Lock l; FpFlush(); }
bool FpGroupBusy() { return r7groups::Busy(); }
bool FpEngineOp(uint32_t effect) {
    if (r7groups::IsWorldMesh(effect)) return false;
    const uint8_t g = r7groups::GroupOfEffect(effect); return (g == r7g::G_GUI && !ultra::fpk::Cfg().gui) || g == r7g::G_POST;   // drawn by the host's own code
}
bool FpGuiOp(uint32_t effect) { return r7groups::GroupOfEffect(effect) == r7g::G_GUI && !r7groups::IsWorldMesh(effect); }
void FpStart(IDirect3DDevice9* dev) {
    static bool once;
    if (once || !dev || !H) return;
    once = true;
    if (g_r7s) { Log("frame_packet: off: [r7] scene=1 defers state and constants, the host's state at a range would be old"); return; }   // render64_scne_1412
    const IDirect3DDevice9Vtbl* vt = dev->lpVtbl;   // every slot the learning reads must be ours
    const bool hooked = vt->SetStreamSource == &Hk_Dev_SetStreamSource && vt->SetStreamSourceFreq == &Hk_Dev_SetStreamSourceFreq &&
        vt->SetVertexDeclaration == &Hk_Dev_SetVertexDeclaration && vt->SetFVF == &Hk_Dev_SetFVF && vt->SetIndices == &Hk_Dev_SetIndices &&
        vt->SetTexture == &Hk_Dev_SetTexture && vt->SetVertexShader == &Hk_Dev_SetVertexShader && vt->SetPixelShader == &Hk_Dev_SetPixelShader &&
        vt->DrawIndexedPrimitive == &Hk_Dev_DrawIndexedPrimitive && vt->DrawPrimitive == &Hk_Dev_DrawPrimitive &&
        vt->DrawPrimitiveUP == &Hk_Dev_DrawPrimitiveUP && vt->DrawIndexedPrimitiveUP == &Hk_Dev_DrawIndexedPrimitiveUP &&
        vt->SetRenderTarget == &Hk_Dev_SetRenderTarget && vt->SetDepthStencilSurface == &Hk_Dev_SetDepthStencilSurface &&
        vt->SetViewport == &Hk_Dev_SetViewport && vt->Reset == &Hk_Dev_Reset && vt->Present == &Hk_Dev_Present;
    if (!hooked) { Log("frame_packet: device %p: a device slot is not hooked by r4shadow: frame packet off", static_cast<void*>(dev)); return; }
    const ultra::fpk::Recorder rec{&FpReady, &FpFrame, &FpEmit, &FpFlushLocked, &FpGroupBusy, &H->reserved[r7s::kHostCapsIndex], &FpEngineOp, &FpGuiOp};
    ultra::fpk::OnDevReset();   // a new device: default bindings
    ultra::fpk::OnRingStart(static_cast<uint32_t>(GetCurrentProcessId()), rec);
}

// ------------------------------------------------------------------ IDirect3D9
Orig<decltype(IDirect3D9Vtbl::CreateDevice)> O_D3D_CreateDevice;
HRESULT STDMETHODCALLTYPE Hk_D3D_CreateDevice(IDirect3D9* d3d, UINT a, D3DDEVTYPE t, HWND w, DWORD fl, D3DPRESENT_PARAMETERS* pp, IDirect3DDevice9** out) {
    ultra::entry::SetWindow(pp && pp->hDeviceWindow ? pp->hDeviceWindow : w);   // x64_s2s3_1312
    bool useNull = false;
    if (out && pp) {                                     // the host starts first: the null device cannot exist without it
        Lock l;
        static bool once;
        if (!once) {
            once = true;
            if (StartHost()) { g_active = true; R7sStart(); }
            else Log(g_nullCfg ? "r4: host not available: real D3D9 device instead of the null device" : "r4: host not available, game runs without the shadow window");
        }
        useNull = g_active && g_nullCfg;
    }
    const HRESULT hr = useNull ? r4null::CreateDevice(d3d, a, t, w, fl, pp, out) : O_D3D_CreateDevice(d3d)(d3d, a, t, w, fl, pp, out);
    if (SUCCEEDED(hr) && out && *out && pp) {
        Lock l;
        if (!g_active) return hr;
        g_null = useNull;
        g_focusWnd = w;
        PatchDevice(*out);
        IDirect3DSwapChain9* sc = nullptr;
        if (SUCCEEDED((*out)->lpVtbl->GetSwapChain(*out, 0, &sc)) && sc) { PATCH(sc->lpVtbl, Present, SC); sc->lpVtbl->Release(sc); }
        SendReset(*out, pp);
        IDirect3DSurface9* s = nullptr;                    // register the implicit back buffer / depth buffer
        if (SUCCEEDED(O_Dev_GetBackBuffer(*out)(*out, 0, 0, D3DBACKBUFFER_TYPE_MONO, &s)) && s) { g_surf[K(s)] = {kIdBackBuffer, kIdBackBuffer, 0, 0}; PatchSurface(s); s->lpVtbl->Release(s); }
        if (SUCCEEDED(O_Dev_GetDepthStencilSurface(*out)(*out, &s)) && s) { g_surf[K(s)] = {kIdAutoDepth, kIdAutoDepth, 0, 0}; PatchSurface(s); s->lpVtbl->Release(s); }
        Log("r4: device %p hooked (flags %08lX)", static_cast<void*>(*out), fl);
        SpRecorderInstall(*out);   // short_path_build_1312: sp::g_recorder (only with [r7] scene=0 and scene_state=0)
        FpStart(*out);             // parallel_frame_1312: frame packet shared memory ([frame_packet] shadow != 0 only)
    }
    return hr;
}
}  // namespace

// R6: the null device freed its CPU copy of a static buffer and the game locks it again without DISCARD (or READ-locks it):
// fetch the bytes back from the host's CPU copy. Synchronous (the one round trip of the protocol, rare by design): the
// request goes through the ring, so the host answers only after every earlier upload of this buffer was applied.
bool ReadBackReady() { return g_rbView && H && H->hostReadback && g_active; }
bool ReadBackBuffer(const void* buffer, uint32_t offset, uint32_t bytes, void* dst) {
    if (!g_csInit || !g_rbView) return false;
    HITCH_SCOPE(K_READBACK);
    Lock l;
    if (!g_active || !H || !H->hostReadback) return false;
    auto it = g_obj.find(K(buffer));
    if (it == g_obj.end()) return false;
    const uint32_t id = it->second.id;
    auto* out = static_cast<uint8_t*>(dst);
    for (uint32_t done = 0; done < bytes;) {
        const uint32_t n = std::min(bytes - done, kReadbackBytes);
        const uint32_t seq = ++g_rbSeq;
        Put(OP_READBACK, {seq, id, offset + done, n});
        Publish();
        const DWORD t0 = GetTickCount();
        while (H->rbDone != seq) {
            if (!HostAlive() || GetTickCount() - t0 > 3000) { if (++g_rbFail <= 5) Log("r4: read-back of buffer %u timed out", id); return false; }
            SwitchToThread();
        }
        MemoryBarrier();
        if (!H->rbStatus) { if (++g_rbFail <= 5) Log("r4: read-back of buffer %u: host has no copy", id); return false; }
        memcpy(out + done, g_rbView, n);
        done += n;
    }
    if ((++g_rbCount & (g_rbCount - 1)) == 0) Log("r4: %u buffer read-backs from the host so far (last: buffer %u, %u bytes)", g_rbCount, id, bytes);
    if (bytes <= 128 && RbLogOn()) {
        ++g_rbLogLines; g_rbWatch[id] = 4;
        Log("r4 rb: read back buffer %u (%u bytes, usage %08X) at frame %u: %s", id, it->second.bytes, it->second.usage, g_frame, Hex32(out, bytes).c_str());
    }
    return true;
}

// WP1012: r4 id of a buffer for r4null's late-write log (0 = unknown / recorder off). Takes the recorder lock.
uint32_t BufId(const void* buffer) {
    if (!g_csInit) return 0;
    Lock l;
    auto it = g_obj.find(K(buffer));
    return it == g_obj.end() ? 0 : it->second.id;
}

void SetRealCreate9(void* fn) { g_realCreate9 = fn; }
void SetSkipD3D9(bool on) { if (g_csInit) { Lock l; g_skipCfg = on; } else g_skipCfg = on; }

// 08/12 (L, for the ocean ops 0x180..0x182 of R9 B1): one raw record for another feature, and the r4 id of a texture held by a game
// object (the game's renderer wraps IDirect3DTexture9; the wrapper offset is not settled, so its first 64 dwords are searched).
bool SendOp(uint16_t op, const void* a, uint32_t na, const void* b, uint32_t nb) {
    if (!g_csInit) return false;
    Lock l;
    uint8_t* p = Begin(op, na + nb);
    if (!p) return false;
    memcpy(p, a, na);
    if (nb) memcpy(p + na, b, nb);
    return true;
}
namespace {
bool ReadDwords(const void* src, uintptr_t* out, int n) {
    __try { memcpy(out, src, static_cast<size_t>(n) * 4); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
}  // namespace
uint32_t TexIdIn(const void* gameObj, uint32_t* offset) {
    if (!g_csInit || !Ptr(gameObj)) return 0;
    uintptr_t v[64];
    if (!ReadDwords(gameObj, v, 64)) return 0;
    Lock l;
    for (int i = 0; i < 64; ++i) {
        const auto it = g_obj.find(v[i]);
        if (it != g_obj.end()) { if (offset) *offset = static_cast<uint32_t>(i * 4); return it->second.id; }
    }
    return 0;
}

// fast_particles.cpp ([fast_particles] direct / flag_guard): a dynamic buffer of the null device without its Lock / Unlock
uint8_t* BufDirect(const void* vb, uint32_t* bytes) { return g_null && g_active && g_verifyBuf <= 0 ? r4null::DynMem(vb, bytes) : nullptr; }
void BufSend(const void* vb, uint32_t off, const uint8_t* src, uint32_t bytes) {
    Lock l;
    if (auto it = g_obj.find(K(vb)); it != g_obj.end()) SendBuf(it->second.id, off, src, bytes);
}
// particles64.cpp (particles64_1412): the host expands particle records (shared\particle_packet.h). Called from the main thread and the pool helpers.
uint32_t PtReady() { return g_null && g_active && !g_drop && H && (H->reserved[r7s::kHostCapsIndex] & pt::kHostCapParticles) ? g_frame + 1 : 0; }
// finish6_fx_1412: the floating particles are written into a range the game holds locked (AF0C90 .. AF0EC0, main thread)
const void* BufLockedAt(const void* p, uint32_t bytes, uint32_t* off) {   // the buffer this thread holds locked around p, nullptr = none
    Lock l;
    const uint32_t me = GetCurrentThreadId();
    const uint8_t* const at = static_cast<const uint8_t*>(p);
    for (const auto& [key, s] : g_bufLocks) {
        if (static_cast<uint32_t>(key) != me || !s.depth) continue;
        for (const LockRec& L : s.ranges)
            if (at >= L.p && bytes <= L.bytes && static_cast<uint32_t>(at - L.p) <= L.bytes - bytes) { *off = L.offset + static_cast<uint32_t>(at - L.p); return reinterpret_cast<const void*>(static_cast<uintptr_t>(key >> 32)); }
    }
    // A123: the particles64 range can reach past what the game locked (its count is taken before the models are built). The bytes go to the host directly,
    // so they only have to lie in the same buffer.
    for (const auto& [key, s] : g_bufLocks) {
        if (static_cast<uint32_t>(key) != me || !s.depth) continue;
        const auto o = g_obj.find(static_cast<uintptr_t>(key >> 32));
        if (o == g_obj.end()) continue;
        for (const LockRec& L : s.ranges) {
            const uint8_t* const first = L.p - L.offset;
            if (at < first || static_cast<size_t>(at - first) + bytes > o->second.bytes) continue;
            static uint32_t wide;
            if (++wide <= 5 || wide % 5000 == 0) Log("r4: particle range %u+%u reaches past the game's lock %u+%u of buffer %u (%u bytes) - used, %u so far", static_cast<uint32_t>(at - first), bytes, L.offset, L.bytes, o->second.id, o->second.bytes, wide);
            *off = static_cast<uint32_t>(at - first);
            return reinterpret_cast<const void*>(static_cast<uintptr_t>(key >> 32));
        }
    }
    static uint32_t none;
    if (++none <= 8) {
        Log("r4: no lock around %p+%u on thread %lu; open locks:", p, bytes, me);
        for (const auto& [key, s] : g_bufLocks) for (const LockRec& L : s.ranges) Log("r4:   buffer %u thread %u depth %u at %p %u+%u", L.res, static_cast<uint32_t>(key), s.depth, L.p, L.offset, L.bytes);
    }
    return nullptr;
}
void BufClaim(const void* p, uint32_t bytes) {   // the host gets these bytes another way: BufUnlocked leaves them out
    Lock l;
    uint32_t off = 0;
    const void* const vb = BufLockedAt(p, bytes, &off);
    if (vb) g_bufLocks[BufKey(vb)].claims.emplace_back(off, off + bytes);
}
bool PtSend(uint16_t op, const void* head, uint32_t headBytes, const void* body, uint32_t bodyBytes, const void* tail, uint32_t tailBytes, const void* vb) {
    Lock l;
    uint32_t id = 0;
    if (vb) { const auto it = g_obj.find(K(vb)); if (it == g_obj.end()) return false; id = it->second.id; }
    const bool was = g_r7sIn;
    g_r7sIn = true;   // like an OP_UPLOAD_BUF: reads no deferred state, no r7s barrier
    uint8_t* p = Begin(op, headBytes + bodyBytes + tailBytes);
    g_r7sIn = was;
    if (!p) return false;
    memcpy(p, head, headBytes);
    if (vb) memcpy(p, &id, 4);
    memcpy(p + headBytes, body, bodyBytes);
    if (tailBytes) memcpy(p + headBytes + bodyBytes, tail, tailBytes);
    return true;
}
const void* HeaderPtr() { return g_csInit ? H : nullptr; }   // B2 ocean: features\ocean.cpp reads nullDevice/hostReady/OceanExtOf()

void Note(const char* text) {    if (!g_csInit) return;
    Lock l;
    const uint32_t n = static_cast<uint32_t>(strlen(text)) + 1;
    if (uint8_t* p = Begin(OP_NOTE, n)) memcpy(p, text, n);
}

void* __stdcall Create9Hook(unsigned sdk) {
    using Fn = IDirect3D9*(WINAPI*)(UINT);
    void* real = g_realCreate9 ? g_realCreate9 : At<void*>(0xCE23DC);   // IAT slot d3d9!Direct3DCreate9 (evidence: thunk 0xA4C2A8)
    static bool once;
    if (!once) {
        once = true;
        g_nullCfg = IniInt("r4", "null_device", 0) != 0;
        // null device: IDirect3D9 (adapters, caps, formats) can come from the Windows runtime instead of the game folder's
        // d3d9.dll (DXVK creates a Vulkan instance for it). Default 0 = same answers as before (parity with R5 tests).
        if (g_nullCfg && IniInt("r4", "null_system_d3d9", 0) != 0) {
            char sys[MAX_PATH]; GetSystemDirectoryA(sys, MAX_PATH); strcat_s(sys, "\\d3d9.dll");   // SysWOW64 for this 32-bit process
            if (HMODULE m = LoadLibraryA(sys)) if (void* f = reinterpret_cast<void*>(GetProcAddress(m, "Direct3DCreate9"))) { real = f; Log("r4: null device with %s for IDirect3D9", sys); }
        }
        if (g_nullCfg) Log("r4: [r4] null_device=1: no D3D9 device will be created, the 64-bit host draws everything");
    }
    IDirect3D9* d = reinterpret_cast<Fn>(real)(sdk);
    if (d) {
        if (!g_csInit) { InitializeCriticalSection(&g_cs); InitRecorderCfg(); g_csInit = true; }
        Lock l;
        PatchSlot(d->lpVtbl, &d->lpVtbl->CreateDevice,&Hk_D3D_CreateDevice, O_D3D_CreateDevice, "IDirect3D9::CreateDevice");
    }
    return d;
}

// ---- R7.2 S0 (DX11, sprint B1, 08/12): engine-level draw record, shadow only ([r7] shadow=1, default 0).
// MOD\analysis\r7\r7_engine_ipc_proposal.md: every game draw goes 0xB44AF2 (only call of 0xB43410
// MaterialPass_ApplyStateAndDraw) -> renderer vt+13Ch DrawIndexedPrimitive 0xB24010 (prim, minVertex, numVertices,
// startIndex, primCount; RET 14h) or vt+140h DrawPrimitive 0xB21B40 (prim, startVertex, primCount; RET 0Ch), both called
// only from 0xB43410. Hooks: C01 = the call site (thunk keeps ECX = pass and stack arg 1 = render entry, then jumps to the
// original), V12 / V13 = the two vtable slots 0xD5F1E4 / 0xD5F1E8 (emit r7::EOP_DRAW, then call the original, whose D3D9
// calls the recorder writes right after). The host pairs each EOP_DRAW with the next D3D9 draw and logs the differences.
namespace r7rec {
uint32_t g_pass, g_entry;            // set by the C01 thunk (main thread; the worker is skipped below)
uint32_t g_seq, g_seqFrame = ~0u, g_sent, g_skippedWorker;
bool g_c01Own, g_hookIdx, g_hookDraw;   // short_path_build_1312: ApplyThunk is on C01 (not r7scene), V12 / V13 hooked
using DrawIdxFn = uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
using DrawFn = uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t);
DrawIdxFn g_origDrawIdx; DrawFn g_origDraw; uint32_t g_origApply = 0xB43410;
__declspec(naked) void ApplyThunk() {
    __asm {
        mov g_pass, ecx
        mov eax, [esp + 4]
        mov g_entry, eax
        jmp g_origApply
    }
}
// short_path_build_1312: the record part of Emit with an explicit pass / entry, so a short-path draw (SpSubmit, OK_ENGINE_DRAW)
// writes the same EOP_DRAW (same seq, flags, material read) the draw-slot hook writes. Emit = the checks + EmitFor, unchanged.
void EmitFor(uint32_t pass, uint32_t entry, uint8_t indexed, uint32_t prim, uint32_t a, uint32_t b, uint32_t c, uint32_t primCount) {
    r7::E_Draw e{};
    {   // material = section+20h, section = entry+4 (Legacy32_RenderEntry_Prefix / DrawSection_Prefix): read guarded
        uintptr_t v[1] = {}; uintptr_t m[9] = {};
        if (entry && ReadDwords(reinterpret_cast<const void*>(entry + 4), v, 1) && v[0] && ReadDwords(reinterpret_cast<const void*>(v[0]), m, 9)) e.material = static_cast<uint32_t>(m[8]);
    }
    Lock l;
    if (!g_active || g_drop) return;
    if (g_seqFrame != g_frame) { g_seqFrame = g_frame; g_seq = 0; }
    e.seq = g_seq++; e.passId = pass; e.prim = static_cast<uint8_t>(prim); e.indexed = indexed; e.instanceCount = entry; e.stencilRef = -1;
    if (indexed) { e.minVertex = a; e.numVertices = b; e.startIndex = c; } else e.startIndex = a;
    e.primCount = primCount;
    if (g_r7s) { R7sGuard g; g_r7s->engineDraw(e); ++g_sent; return; }   // R7.3: becomes part of the SOP_DRAW
    uint8_t* p = g_fastRec ? reinterpret_cast<uint8_t*>(BeginSmall(r7::EOP_DRAW, sizeof e)) : Begin(r7::EOP_DRAW, sizeof e);   // fast_rec: one check
    if (p) { memcpy(p, &e, sizeof e); reinterpret_cast<Rec*>(p - sizeof(Rec))->flags = r7::EFLAG_SHADOW; ++g_sent; }
}
void Emit(uint8_t indexed, uint32_t prim, uint32_t a, uint32_t b, uint32_t c, uint32_t primCount) {
    if (*reinterpret_cast<volatile uint32_t*>(0x108D6DC)) { ++g_skippedWorker; return; }   // renderer worker on (loading)
    if (!g_csInit) return;
    uint32_t pass = g_pass, entry = g_entry;
    if (r7scene::Installed()) {   // R7.3: the window of this thread (thread_local), not the last C01 call of any thread
        const r7scene::Ctx* ctx = r7scene::Current();
        if (!ctx) { ++g_skippedWorker; return; }   // draw slot called outside 0xB43410: no engine record (stays D3D9)
        pass = ctx->pass; entry = ctx->entry;
    }
    EmitFor(pass, entry, indexed, prim, a, b, c, primCount);
}
uint32_t __fastcall DrawIdxHook(void* self, void*, uint32_t prim, uint32_t minV, uint32_t numV, uint32_t start, uint32_t count) {
    SP_CAP(sp::OK_ENGINE_DRAW, 1, prim, minV, numV, start, count, nullptr);   // short_path_build_1312 capture
    Emit(1, prim, minV, numV, start, count);
    return g_origDrawIdx(self, prim, minV, numV, start, count);
}
uint32_t __fastcall DrawHook(void* self, void*, uint32_t prim, uint32_t startV, uint32_t count) {
    SP_CAP(sp::OK_ENGINE_DRAW, 0, prim, startV, 0, 0, count, nullptr);   // short_path_build_1312 capture
    Emit(0, prim, startV, 0, 0, count);
    return g_origDraw(self, prim, startV, count);
}
bool PatchSlot(uintptr_t slot, uintptr_t expect, const void* fn, uintptr_t* orig) {
    if (*reinterpret_cast<const uintptr_t*>(slot) != expect) { Log("r7: slot %08X holds %08X, expected %08X: NOT hooked", (unsigned)slot, (unsigned)*reinterpret_cast<const uintptr_t*>(slot), (unsigned)expect); return false; }
    DWORD old; if (!VirtualProtect(reinterpret_cast<void*>(slot), 4, PAGE_READWRITE, &old)) return false;
    *orig = expect; *reinterpret_cast<uintptr_t*>(slot) = reinterpret_cast<uintptr_t>(fn);
    VirtualProtect(reinterpret_cast<void*>(slot), 4, old, &old); return true;
}
bool PatchCall(uintptr_t site, uintptr_t expectTarget, const void* fn) {
    const uint8_t* s = reinterpret_cast<const uint8_t*>(site);
    if (s[0] != 0xE8 || site + 5 + *reinterpret_cast<const int32_t*>(site + 1) != expectTarget) { Log("r7: call site %08X is not call %08X: NOT hooked", (unsigned)site, (unsigned)expectTarget); return false; }
    DWORD old; if (!VirtualProtect(reinterpret_cast<void*>(site), 5, PAGE_EXECUTE_READWRITE, &old)) return false;
    *reinterpret_cast<int32_t*>(site + 1) = static_cast<int32_t>(reinterpret_cast<uintptr_t>(fn) - (site + 5));
    VirtualProtect(reinterpret_cast<void*>(site), 5, old, &old); FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void*>(site), 5); return true;
}
void Install() {
    if (!IniInt("r7", "shadow", 0)) return;
    uintptr_t a = 0, b = 0;
    // R7.3: with the r7scene window on C01 (installed first, see Install below) the pass / entry come from its thread_local
    // context, so C01 is not patched a second time here
    const bool viaScene = r7scene::Installed();
    const bool c01 = viaScene || PatchCall(0xB44AF2, 0xB43410, reinterpret_cast<const void*>(&ApplyThunk));
    const bool v12 = c01 && PatchSlot(0xD5F1E4, 0xB24010, reinterpret_cast<const void*>(&DrawIdxHook), &a);
    const bool v13 = c01 && PatchSlot(0xD5F1E8, 0xB21B40, reinterpret_cast<const void*>(&DrawHook), &b);
    g_origDrawIdx = reinterpret_cast<DrawIdxFn>(a); g_origDraw = reinterpret_cast<DrawFn>(b);
    g_c01Own = c01 && !viaScene; g_hookIdx = v12; g_hookDraw = v13;   // short_path_build_1312
    Log("r7: engine draw shadow record %s (C01 %d, V12 %d, V13 %d): EOP_DRAW 0x%X on the r4 ring before each draw's D3D9 records",
        c01 && v12 && v13 ? "ON" : "PARTIAL", (int)c01, (int)v12, (int)v13, r7::EOP_DRAW);
}
}  // namespace r7rec

// ---- short_path_build_1312 (DX11 13/12, CHUA THU in game): sp::g_recorder (short_path_ops.h). Installed by Hk_D3D_CreateDevice
// only with [r7] scene=0 AND scene_state=0 (no encoder) and every device slot a program uses pointing at this file's hook.
// SpSubmit issues a program under ONE recorder lock through the device vtable: the hooks above write the same raw records the
// old way writes (VSC/PSC, STREAM, FREQ, INDICES, DECL, TEX/RS/SS/VS/PS, DRAW/DRAW_IDX), r4null / D3D9 keep state and refs.
// OK_ENGINE_DRAW = r7rec::EmitFor (same EOP_DRAW as the draw-slot hook), only where that hook is installed. No exe code is
// called in SpSubmit (r7rec / r7groups read engine memory through SEH-guarded copies only). Device calls are NOT skipped when
// recording is stopped (!g_active / g_drop): the old way would make them too and the hooks decide what is recorded.
namespace {
IDirect3DDevice9* g_spDevice;   // the device whose vtable PatchDevice hooked
volatile LONG g_spRefDevice, g_spRefWorker, g_spRefBad, g_spRefGroup, g_spRefThread;   // submit refusals (statistics, exit line)
volatile LONG g_spMainTid;      // the thread that presents (SpFrame); 0 before the first Present: everything old way
bool SpSubmit(const sp::Program& prog) {
    Dev* d = static_cast<Dev*>(prog.device);
    if (!g_spDevice || d != g_spDevice) { InterlockedIncrement(&g_spRefDevice); return false; }
    if (static_cast<LONG>(__readfsdword(0x24)) != g_spMainTid) { InterlockedIncrement(&g_spRefThread); return false; }   // r7groups state is per thread; lists of another thread: old way
    if (*reinterpret_cast<volatile uint32_t*>(0x108D6DC)) { InterlockedIncrement(&g_spRefWorker); return false; }   // loading worker (r7rec / r7groups skip it)
    if (prog.n < 0 || prog.n > sp::kMaxOps) { InterlockedIncrement(&g_spRefBad); return false; }
    bool engine = false; uint32_t prims = 0;
    for (int i = 0; i < prog.n; ++i) {
        const sp::Op& o = prog.op[i];
        if (o.kind == sp::OK_NONE || o.kind >= sp::OK_KINDS) { InterlockedIncrement(&g_spRefBad); return false; }
        if (o.kind == sp::OK_ENGINE_DRAW) { engine = true; prims = o.g; }
        else if ((o.kind == sp::OK_DRAW_IDX || o.kind == sp::OK_DRAW) && !engine) prims = o.g;
    }
    r7groups::FastNote note;   // r7groups: refuse what it would record, note what its slot hooks would store
    if (!r7groups::FastPrepare(prog.pass, prog.entry, note)) { InterlockedIncrement(&g_spRefGroup); return false; }
    // was the renderer's draw slot reached? With V12/V13 hooked every reached slot is an OK_ENGINE_DRAW; without them an empty
    // program is taken as a B44750 early return (nothing bound), anything else as a full draw.
    const bool full = (r7rec::g_hookIdx || r7rec::g_hookDraw) ? engine : prog.n > 0;
    const IDirect3DDevice9Vtbl* vt = d->lpVtbl;
    {
        Lock l;
        if (r7rec::g_c01Own) { r7rec::g_pass = prog.pass; r7rec::g_entry = prog.entry; }   // what ApplyThunk stores at C01
        for (int i = 0; i < prog.n; ++i) {
            const sp::Op& o = prog.op[i];
            switch (o.kind) {
            case sp::OK_STREAM: vt->SetStreamSource(d, o.a, static_cast<IDirect3DVertexBuffer9*>(const_cast<void*>(o.p)), o.b, o.c); break;
            case sp::OK_FREQ: vt->SetStreamSourceFreq(d, o.a, o.b); break;
            case sp::OK_DECL: vt->SetVertexDeclaration(d, static_cast<IDirect3DVertexDeclaration9*>(const_cast<void*>(o.p))); break;
            case sp::OK_INDICES: vt->SetIndices(d, static_cast<IDirect3DIndexBuffer9*>(const_cast<void*>(o.p))); break;
            case sp::OK_RS: vt->SetRenderState(d, static_cast<D3DRENDERSTATETYPE>(o.a), o.b); break;
            case sp::OK_SS: vt->SetSamplerState(d, o.a, static_cast<D3DSAMPLERSTATETYPE>(o.b), o.c); break;
            case sp::OK_TEX: vt->SetTexture(d, o.a, static_cast<IDirect3DBaseTexture9*>(const_cast<void*>(o.p))); break;
            case sp::OK_VS: vt->SetVertexShader(d, static_cast<IDirect3DVertexShader9*>(const_cast<void*>(o.p))); break;
            case sp::OK_PS: vt->SetPixelShader(d, static_cast<IDirect3DPixelShader9*>(const_cast<void*>(o.p))); break;
            case sp::OK_VSC: vt->SetVertexShaderConstantF(d, o.a, static_cast<const float*>(o.p), o.b); break;
            case sp::OK_PSC: vt->SetPixelShaderConstantF(d, o.a, static_cast<const float*>(o.p), o.b); break;
            case sp::OK_CLIP: vt->SetClipPlane(d, o.a, static_cast<const float*>(o.p)); break;
            case sp::OK_ENGINE_DRAW:
                if (o.a ? r7rec::g_hookIdx : r7rec::g_hookDraw) r7rec::EmitFor(prog.pass, prog.entry, static_cast<uint8_t>(o.a), o.b, o.c, o.d, o.e, o.g);
                break;
            case sp::OK_DRAW_IDX: vt->DrawIndexedPrimitive(d, static_cast<D3DPRIMITIVETYPE>(o.a), static_cast<INT>(o.b), o.c, o.d, o.e, o.g); break;
            case sp::OK_DRAW: vt->DrawPrimitive(d, static_cast<D3DPRIMITIVETYPE>(o.a), o.c, o.g); break;
            default: break;
            }
        }
    }
    if (full) r7groups::FastDone(note, prims);   // thread-local sticky state of r7groups, as its slot hooks would leave it
    return true;
}
uint32_t SpResourceId(const void* native) {
    if (!native || !g_csInit) return 0;
    Lock l;
    if (auto it = g_obj.find(K(native)); it != g_obj.end()) return it->second.id;
    if (auto it = g_sh.find(K(native)); it != g_sh.end()) return it->second;
    if (auto it = g_decl.find(K(native)); it != g_decl.end()) return it->second;
    return 0;
}
void SpCaptureBegin(sp::Program* out) {
    if (!out || t_spCap) return;   // one capture per thread at a time
    out->n = 0; out->nConsts = 0; t_spCapDrop = 0;
    t_spCap = out;
    InterlockedIncrement(&g_spCapOn);
}
void SpCaptureEnd() {
    sp::Program* q = t_spCap;
    if (!q) return;
    if (t_spCapDrop && q->n >= 0 && q->n < sp::kMaxOps) {   // overflow marker: the comparison sees a difference, never a silent pass
        sp::Op& o = q->op[q->n++];
        o = sp::Op{}; o.kind = sp::OK_NONE; o.a = t_spCapDrop;
    }
    t_spCap = nullptr;
    InterlockedDecrement(&g_spCapOn);
}
bool SpGroupBusy() { return r7groups::Busy(); }
// mission start / end from the game state [[0xE188A8]+5D4h] (0x0D = mission running, autostart.cpp), polled once per frame
void SpMissionPoll() {
    static int last = -2;
    int st = -1;
    uintptr_t g = 0, v = 0;
    if (ReadDwords(reinterpret_cast<const void*>(0xE188A8), &g, 1) && g >= 0x10000 && ReadDwords(reinterpret_cast<const void*>(g + 0x5D4), &v, 1)) st = static_cast<int>(v);
    if (st == last) return;
    if (last == 0x0D) { sp::ReleaseAll("mission end"); SpGenBump(); ultra::fpk::NewGeneration(ultra::fpk::GEN_MISSION); }
    if (st == 0x0D) { SpGenBump(); sp::OnMissionStart(); ultra::fpk::NewGeneration(ultra::fpk::GEN_MISSION); }   // + frame_packet
    last = st;
}
}  // namespace

bool g_spReleaseHooksOk;   // both mission release hooks installed (SpInstallMissionHooks, runs at DLL install, before any device)
void SpRecorderInstall(IDirect3DDevice9* dev) {
    if (sp::g_recorder.submit || !dev) return;
    if (!g_spReleaseHooksOk) {   // fail closed: packets would outlive the mission (refs on passes / sections)
        if (IniInt("render_core", "short_path", 0)) Log("short_path: mission release hooks missing: no recorder, every draw goes the old way");
        return;
    }
    const int scene = IniInt("r7", "scene", 0), state = IniInt("r7", "scene_state", 0);
    if (scene || state || g_r7s) {
        Log("short_path: [r7] scene=%d scene_state=%d (encoder %s): no recorder, every draw goes the old way", scene, state, g_r7s ? "on" : "off");
        return;
    }
    const IDirect3DDevice9Vtbl* vt = dev->lpVtbl;   // PATCH can fail (VirtualProtect): every slot a program uses must be ours
    const bool hooked = vt->SetStreamSource == &Hk_Dev_SetStreamSource && vt->SetStreamSourceFreq == &Hk_Dev_SetStreamSourceFreq &&
        vt->SetVertexDeclaration == &Hk_Dev_SetVertexDeclaration && vt->SetIndices == &Hk_Dev_SetIndices && vt->SetRenderState == &Hk_Dev_SetRenderState &&
        vt->SetSamplerState == &Hk_Dev_SetSamplerState && vt->SetTexture == &Hk_Dev_SetTexture && vt->SetVertexShader == &Hk_Dev_SetVertexShader &&
        vt->SetPixelShader == &Hk_Dev_SetPixelShader && vt->SetVertexShaderConstantF == &Hk_Dev_SetVertexShaderConstantF &&
        vt->SetPixelShaderConstantF == &Hk_Dev_SetPixelShaderConstantF && vt->SetClipPlane == &Hk_Dev_SetClipPlane &&
        vt->DrawIndexedPrimitive == &Hk_Dev_DrawIndexedPrimitive && vt->DrawPrimitive == &Hk_Dev_DrawPrimitive;
    if (!hooked) { Log("short_path: device %p: a device slot is not hooked by r4shadow: no recorder, every draw goes the old way", static_cast<void*>(dev)); return; }
    g_spDevice = dev;
    sp::g_recorder.resourceId = &SpResourceId;
    sp::g_recorder.captureBegin = &SpCaptureBegin;
    sp::g_recorder.captureEnd = &SpCaptureEnd;
    sp::g_recorder.groupBusy = &SpGroupBusy;
    sp::g_recorder.generation = &g_spGen;
    MemoryBarrier();
    sp::g_recorder.submit = &SpSubmit;   // last: a non-null submit means the recorder is complete
    Log("short_path: recorder ON (device %p; r7rec C01 %d V12 %d V13 %d)", static_cast<void*>(dev), (int)r7rec::g_c01Own, (int)r7rec::g_hookIdx, (int)r7rec::g_hookDraw);
}
// Present (Hk_Dev_Present / Hk_SC_Present after FrameEnd), the game's main thread, once per frame
void SpFrame() {
    static LARGE_INTEGER last, fq;
    LARGE_INTEGER now = g_spFrameQ;   // FrameEnd's q1 = the "r4: last 600 frames" instant (R5 pacing path)
    g_spFrameQ.QuadPart = 0;
    if (!now.QuadPart) QueryPerformanceCounter(&now);   // no pacing path this frame (present=0 / recording stopped): same place
    g_spMainTid = static_cast<LONG>(__readfsdword(0x24));
    if (!fq.QuadPart) QueryPerformanceFrequency(&fq);
    const double ms = last.QuadPart ? 1000.0 * static_cast<double>(now.QuadPart - last.QuadPart) / static_cast<double>(fq.QuadPart) : 0.0;
    last = now;
    SpMissionPoll();
    sp::OnFrame(ms);
}
// Mission end / game destroy (helper A, facts\group_threads.md c; the exact free point of scenes / pools is NOT found = SUSPECT):
// Game_DrainStateRequestQueue 0x4E4430 calls 0x4CD610 (transition: pause flags, 0x4CD0F0, 5 x Sleep(10)) at 0x4E476C right before it
// sets game state 11h (0x4E4778); GGame::OnDestroy 0x4DC5C0 (single caller 0x737FB9, application shutdown) sets state 10h at 0x4DC5D1.
// Entry hooks on both, only with [render_core] short_path != 0: sp::ReleaseAll on the game thread BEFORE the original runs, no lock held.
// 0x4CD610 is also reached from Lua (lua_lift BSP_Game_PrepareSoundTransition): an extra flush there costs one rebuild of the packets.
// The per-frame poll (SpMissionPoll, state leaves 0Dh) stays as the second net. Prologues are equal in vanilla bsp.exe and bsp_hybrid.exe.
namespace {
uintptr_t g_spContEnd = 0x4CD615, g_spContDestroy = 0x4DC5C7;
void __cdecl SpMissionEndHook() { sp::ReleaseAll("mission end (0x4CD610)"); SpGenBump(); }
void __cdecl SpGameDestroyHook() { sp::ReleaseAll("game destroy (0x4DC5C0)"); SpGenBump(); }
__declspec(naked) void SpMissionEndThunk() {   // replaces 83 EC 4C 56 57 (sub esp,4Ch; push esi; push edi)
    __asm {
        pushfd
        pushad
        cld
        call SpMissionEndHook
        popad
        popfd
        sub esp, 0x4C
        push esi
        push edi
        jmp dword ptr [g_spContEnd]
    }
}
__declspec(naked) void SpGameDestroyThunk() {   // replaces 56 57 68 98 7C CE 00 (push esi; push edi; push 0CE7C98h)
    __asm {
        pushfd
        pushad
        cld
        call SpGameDestroyHook
        popad
        popfd
        push esi
        push edi
        push 0x00CE7C98
        jmp dword ptr [g_spContDestroy]
    }
}
}  // namespace
void SpInstallMissionHooks() {
    if (!IniInt("render_core", "short_path", 0)) return;   // short_path=0: no byte written
    static const uint8_t kEnd[5] = {0x83, 0xEC, 0x4C, 0x56, 0x57};
    static const uint8_t kDestroy[7] = {0x56, 0x57, 0x68, 0x98, 0x7C, 0xCE, 0x00};
    const bool a = HookJmp("short_path mission end", 0x4CD610, kEnd, sizeof kEnd, reinterpret_cast<const void*>(&SpMissionEndThunk));
    const bool b = HookJmp("short_path game destroy", 0x4DC5C0, kDestroy, sizeof kDestroy, reinterpret_cast<const void*>(&SpGameDestroyThunk));
    g_spReleaseHooksOk = a && b;   // bytes differ (other patch / other exe): HookJmp logs it, the recorder stays off (old way)
    Log("short_path: packets released at mission end 0x4CD610 %s, game destroy 0x4DC5C0 %s, device Reset (r4 hook), state poll at Present",
        a ? "hooked" : "NOT hooked", b ? "hooked" : "NOT hooked");
}
void SpLogRefusals() {
    Log("BSPCHECK short_path_submit_refused device=%ld thread=%ld worker=%ld bad=%ld group=%ld gen=%lu", g_spRefDevice, g_spRefThread, g_spRefWorker, g_spRefBad,
        g_spRefGroup, static_cast<unsigned long>(g_spGen));
}

void Install() {
    if (!g_csInit) { InitializeCriticalSection(&g_cs); InitRecorderCfg(); g_csInit = true; }
    static const uint8_t kOrig[6] = {0xFF, 0x25, 0xDC, 0x23, 0xCE, 0x00};   // jmp dword ptr [0xCE23DC]
    if (HookJmp("r4shadow", 0xA4C2A8, kOrig, sizeof kOrig, reinterpret_cast<const void*>(&Create9Hook)))
        Log("r4: Direct3DCreate9 thunk hooked; host starts with the device");
    AddFlush([]() { if (sp::g_recorder.submit) SpLogRefusals(); });   // short_path_build_1312: exit line (FlushReports)
    AddFlush([]() { FastLogCheck("exit"); });   // frame_cost_1312 fast_rec: BSPCHECK fastrec_bad (counters read without the lock at exit)
    SpInstallMissionHooks();   // short_path_build_1312: [render_core] short_path != 0 only
    r7scene::Install();   // R7.3 ([r7] scene=1): engine draw window on C01, before r7rec so that r7rec uses it
    r7rec::Install();
    {   // B2 render passes (09/12, CHUA THU in game): engine-level group ops, after r7rec so the hooks chain.
        // [r7] terrain / weather / gui / post = off | shadow | replace (the host reads the same keys from bsp_ultra.ini)
        r7groups::Sink sink;
        sink.emit = [](uint16_t op, uint16_t flags, const void* payload, uint32_t bytes) -> bool {
            if (!g_csInit) return false;
            Lock l;
            if (!g_active || g_drop) return false;
            uint8_t* p = Begin(op, bytes); if (!p) return false;
            memcpy(p, payload, bytes); reinterpret_cast<Rec*>(p - sizeof(Rec))->flags = flags;
            return true;
        };
        sink.frame = []() -> uint32_t { return g_frame; };
        sink.log = &Log;
        r7groups::Config c;
        static const char* kKey[r7g::G_COUNT] = {nullptr, "terrain", "weather", "gui", "post"};
        for (int g = 1; g < r7g::G_COUNT; g++) { char v[32] = {}; IniString("r7", kKey[g], "off", v, sizeof v); c.mode[g] = r7groups::ParseMode(v); }
        c.phaseProf = IniInt("r7", "phase_prof", 0) != 0;   // DX11 09/12: render-thread ms per scene phase (log every 10 s)
        r7groups::Install(sink, c);
    }
}
}  // namespace ultra::r4shadow
