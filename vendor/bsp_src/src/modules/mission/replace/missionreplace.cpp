// missionreplace.cpp - B13 [missionload] replace=1: the 9 scene readers of ApplyHeaderProperties 0x4F1D70 answered
// from the pre-generated bit-exact data (MOD\migrate\data missions_game.bspd) instead of the exe reading the property
// bag (claude2 b13_mission_replace, 09/12/2026). CHUA THU trong game. x86 only (part of bsp_ultra.dll).
//
// Hooks (replace_hook.h; prologues checked byte for byte, all-or-nothing):
//   0x8F67B0 PropLibrary::LoadFile  entry, Exe: a library file that is not a source of the data -> replace off
//   0x469BF0 scene header block     entry: FNV-1a 64 of the .scn buffer ([tok+82Ch], size [tok+830h]) -> scene of
//                                    the data, record = [esp+8]; ExeExit: one log line per header, context cleared
//   readers (entry; Skip = replaced, Exe = fallback, ExeExit = check):
//     0x4E82F0 player (ECX = slot 0..7, [esp+4] = record, ret 4): slot 0 replays all 8 slots, slots 1..7 skip
//     0x4EB9B0 water, 0x4ECA30 weather, 0x4ED690 sound, 0x4E6C00 map, 0x4EE450 sky, 0x4EE9E0 terrain,
//     0x4E8510 post, 0x4E7220 cloud (ECX = sub-bag, EDX = record, ret)
//   A reader is replaced only when called from its 0x4F1D70 call site (return address), with the record of the
//   current 469BF0 call, a known scene, x87 cw PC24/PC53 (nearest, masked) and b13::Decide = Replaced. Everything is
//   decided before the first write. Replay = record / water struct / global memcpy, NativeString assign (0x41DD40 +
//   memcpy, like the exe), exe calls (thiscall thunks, caller's x87 cw restored first), in the exe's order.
//   check: on the 1st header and every check_every-th after, the exe readers run and their result is compared with
//   the data (b13::Compare); a difference -> log "missionload CHECK DIFF", replace off for the rest of the process.
//
// ini (bsp_ultra.ini):
//   [missionload]
//   replace=1          ; this module (main.cpp: instead of the capture, both hook 469BF0 / 8F67B0)
//   file=              ; data file, empty = <game>\_ultra_tools\data\missions_game.bspd
//   verify_sources=1   ; hash the 15 library files of the data at open (stale -> off)
//   check_every=4      ; header 1, 1+N, 1+2N... run the exe readers and compare (0 = never, 1 = always: exe only)
//   readers=all        ; or a list: player,water,weather,sound,map,sky,terrain,post,cloud
//   log_headers=1      ; one log line per 469BF0 call
//
// DATA64 (claude2 b10_b13_bit64, 09/12/2026, CHUA THU): the data file is opened by the 64-bit worker (include\lg_dt64.h).
//   [missionload] shadow64=1: the DLL opens the file itself as before (all decisions from it); the worker opens it too
//     (0x366) and, per header, sends the scene as a .bspd slice (0x368 -> 0x369); slice vs local compared field by field.
//   [missionload] replace64=1 (remote64): the 16.5 MB file stays in the worker. Open status + SRCS (HasSource) and one
//     slice per header come from the worker; b13 Decide / Apply / Compare run on the slice (MissionData::OpenSlice).
//     No answer at open -> the DLL opens the file itself (fallback); no answer for a header -> the local data when it
//     was opened, else the exe for that header (NoScene) (fallback).
//   budget64_open_ms=5000 (first open: worker start + file + source hashes), budget64_us=200000 per header.
// COMP line "missionload64": calls = answers used / compared (open + headers), fallback = no answer, bad = differences.
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "ultra.h"
#include "safe_probe.h"       // MOD\native\src\shared (DLL include dir): t_safeProbe around expected AV probes
#include "replace_hook.h"
#include "b13_core.h"
#include "lg_dt64.h"
#include "dt64_client.h"

#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

namespace ultra::missionreplace {
namespace {
static_assert(sizeof(void*) == 4, "missionreplace hooks exe code: 32-bit DLL only");

using b13::OpTarget;
using b13::Why;

// ------------------------------------------------------------------ exe addresses (tools\scan_sites.txt)
constexpr uintptr_t kLibLoad = 0x8F67B0, kHeader = 0x469BF0;
constexpr uint32_t kHeaderRet = 0x46E740;           // one caller 0x46E73B
constexpr uint32_t kLinearize = 0xF88A0C, kWorld = 0xE188A8;
constexpr uint32_t kFoliage = 0xF8C210, kDialog = 0xF8BBCC, kPost = 0xF8D39C;
constexpr uint32_t kStrResize = 0x41DD40;           // NativeString::Resize(n, keep) thiscall, ret 8
constexpr uint32_t kExtFn[] = {0x4D5BD0, 0x4C7150, 0xAD7140, 0xAD7FE0, 0xAD5730, 0xA79480, 0x4BA870, 0xB0E9B0, 0xB0EA20, 0xB0EA70};
static_assert(sizeof kExtFn / sizeof kExtFn[0] == size_t(b13::Ext::Count), "ext table");

struct Pro { uint8_t b[9]; uint32_t n; };
const Pro kProLib = {{0x6A, 0xFF, 0x68, 0x5D, 0x4C, 0xCA, 0x00}, 7};          // push -1; push 0CA4C5Dh
const Pro kProHeader = {{0x64, 0xA1, 0x00, 0x00, 0x00, 0x00}, 6};             // mov eax, fs:[0]
const Pro kProReader[b13::kReaders] = {
    {{0x83, 0xEC, 0x28, 0x56, 0x8B, 0xF1}, 6},                                // player: sub esp,28h; push esi; mov esi,ecx
    {{0x51, 0x55, 0x56, 0x8B, 0xE9}, 5},                                      // water: push ecx; push ebp; push esi; mov ebp,ecx
    {{0x83, 0xEC, 0x18, 0x53, 0x55}, 5},                                      // weather: sub esp,18h; push ebx; push ebp
    {{0x53, 0x55, 0x56, 0x57, 0x68, 0xDC, 0x60, 0xCE, 0x00}, 9},              // sound: push ebx..edi; push 0CE60DCh
    {{0x83, 0xEC, 0x14, 0x56, 0x68, 0x30, 0x8B, 0xCE, 0x00}, 9},              // map: sub esp,14h; push esi; push 0CE8B30h
    {{0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8}, 6},                                // sky: push ebp; mov ebp,esp; and esp,-8
    {{0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8}, 6},                                // terrain: same
    {{0x83, 0xEC, 0x30, 0x53, 0x55}, 5},                                      // post: sub esp,30h; push ebx; push ebp
    {{0x83, 0xEC, 0x44, 0x53, 0x55}, 5},                                      // cloud: sub esp,44h; push ebx; push ebp
};
enum { SLOT_LIB = 0, SLOT_HDR = 1, SLOT_RD0 = 2 };   // readers: SLOT_RD0 + ReaderId

// ------------------------------------------------------------------ state
SRWLOCK g_lk = SRWLOCK_INIT;
b13::MissionData* g_data;                           // opened on the first header (load time, not in DllMain)
b13::MissionData* g_index;                          // SRCS for HasSource: g_data, or the worker's SRCS slice (replace64)
bool g_remote;                                      // replace64 and the worker opened the file: scenes come from it
int g_mode64;                                       // 0 off, 1 shadow64, 2 replace64
double g_budgetOpenUs = 5e6, g_budgetSceneUs = 2e5;
volatile long g_m64calls, g_m64fb, g_m64bad, g_m64logged;
bool g_opened, g_openFailed;
volatile long g_off;                                // 1: replace off for the rest of the process (everything -> exe)
char g_offWhy[160];
std::vector<std::string>* g_libs;                   // library files loaded before the data was opened
std::string g_file, g_gameDir;
bool g_verify = true, g_logHeaders = true;
long g_checkEvery = 4;
uint32_t g_readerMask = 0x1FF;
volatile long g_seq;
volatile long g_cnt[int(Why::Count)], g_checked, g_checkDiff, g_skipSlots, g_headers, g_noData;

struct Ctx {
    bool active = false;
    uint32_t rec = 0, espAt = 0;
    long seq = 0;
    const b13::SceneRec* scene = nullptr;
    const b13::MissionData* d = nullptr;           // g_data or `slice` (the data the scene points into)
    std::shared_ptr<b13::MissionData> slice;       // DATA64: this header's scene from the worker
    bool check = false;
    bool playerReplaced = false, playerCheck = false;
    b13::Plan plan[b13::kReaders];
    long rep = 0, fb = 0, chk = 0, diff = 0;
    char fbWhy[200] = {};
};
thread_local Ctx* t_ctx;                            // POD pointer (load runs on one thread; nested calls do not happen)
Ctx& C() { if (!t_ctx) t_ctx = new Ctx(); return *t_ctx; }

void SetOff(const char* why) {
    if (_InterlockedExchange(&g_off, 1) == 0) {
        strncpy_s(g_offWhy, why, _TRUNCATE);
        Log("missionload replace: OFF for the rest of the process: %s (everything -> exe)", why);
    }
}

// ------------------------------------------------------------------ memory access
bool SafeRead(void* dst, uint32_t src, uint32_t n) {
    if (!n) return true;
    if (src < 0x10000) return false;
    bool ok;
    ++ultra::t_safeProbe;
    __try { memcpy(dst, reinterpret_cast<const void*>(uintptr_t(src)), n); ok = true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
    --ultra::t_safeProbe;
    return ok;
}
uint32_t RU(uint32_t a) { uint32_t v = 0; SafeRead(&v, a, 4); return v; }

struct Live {
    uint32_t rec;
    uint32_t Base(OpTarget t) const {
        if (t == OpTarget::Record) return rec;
        return RU(rec + (t == OpTarget::WaterParticle ? bspdata::kRecParticlePtr : bspdata::kRecBeamPtr));
    }
    // M
    bool ReadRec(uint32_t off, uint32_t n, uint8_t* dst) { return SafeRead(dst, rec + off, n); }
    bool ReadGlob(uint32_t va, uint32_t n, uint8_t* dst) { return SafeRead(dst, va, n); }
    bool StrEmpty(uint32_t off) { uint32_t len = 1; return SafeRead(&len, rec + off, 4) && len == 0; }
    uint32_t RecWord(uint32_t off) { return RU(rec + off); }
    bool WritableTarget(OpTarget t, uint32_t off, uint32_t n) { const uint32_t b = Base(t); return b >= 0x10000 && rhook::RangeOk(b + off, n, true); }
    bool WritableGlob(uint32_t va, uint32_t n) { return rhook::RangeOk(va, n, true); }
    // R (check)
    bool ReadTarget(OpTarget t, uint32_t off, uint32_t n, uint8_t* dst) { const uint32_t b = Base(t); return b && SafeRead(dst, b + off, n); }
    static bool ReadNs(uint32_t a, std::string* s) {
        uint32_t len = 0, p = 0;
        if (!SafeRead(&len, a, 4) || !SafeRead(&p, a + 4, 4) || len > (1u << 20)) return false;
        s->assign(len, '\0');
        return !len || (p && SafeRead(&(*s)[0], p, len));
    }
    bool ReadString(OpTarget t, uint32_t off, std::string* s) { const uint32_t b = Base(t); return b && ReadNs(b + off, s); }
    bool ReadGlobString(uint32_t va, std::string* s) { return ReadNs(va, s); }
};

// ------------------------------------------------------------------ exe calls
// thiscall / stdcall with callee cleanup; ESP is put back afterwards whatever the callee popped
uint32_t CallThis(uint32_t fn, uint32_t self, const uint32_t* args, int n) {
    uint32_t res = 0, saved = 0;
    __asm {
        mov saved, esp
        mov ecx, n
        mov edx, args
    push_loop:
        test ecx, ecx
        jz pushed
        dec ecx
        push dword ptr [edx + ecx * 4]
        jmp push_loop
    pushed:
        mov ecx, self
        call fn
        mov res, eax
        mov esp, saved
    }
    return res;
}
// NativeString {len, char*} at `a` = s (exe: Resize(n, keep) 0x41DD40 then memcpy n bytes; keep only copies the old
// prefix that the memcpy overwrites anyway, and n == len does not reallocate: final content identical)
void AssignNs(uint32_t a, const char* s, uint32_t n) {
    const uint32_t args[2] = {n, 0};
    CallThis(kStrResize, a, args, 2);
    const uint32_t p = RU(a + 4);
    if (n && p) memcpy(reinterpret_cast<void*>(uintptr_t(p)), s, n);
}

struct LiveHost : Live {
    void Write(OpTarget t, uint32_t off, const uint8_t* p, uint32_t n) { memcpy(reinterpret_cast<void*>(uintptr_t(Base(t) + off)), p, n); }
    void Global(uint32_t va, const uint8_t* p, uint32_t n) { memcpy(reinterpret_cast<void*>(uintptr_t(va)), p, n); }
    void SetString(OpTarget t, uint32_t off, const char* s, uint32_t n) { AssignNs(Base(t) + off, s, n); }
    void GlobalString(uint32_t va, const char* s, uint32_t n) { AssignNs(va, s, n); }
    void Ext(const b13::ExtCall& c) {
        const uint32_t fn = kExtFn[size_t(c.kind)];
        switch (c.kind) {
        case b13::Ext::ApplyMapBounds: CallThis(fn, RU(kWorld), nullptr, 0); break;
        case b13::Ext::SetBorderZoneSide: CallThis(fn, RU(kWorld), c.u, 3); break;
        case b13::Ext::SetBushDiffuseFactor:
        case b13::Ext::SetBushNormalAllowed: CallThis(fn, RU(kFoliage), c.u, 1); break;
        case b13::Ext::SetBushTextureName: {            // NativeString by value, destroyed by the callee (0x4EAA43..85)
            uint32_t ns[2] = {0, 0};
            AssignNs(uint32_t(uintptr_t(ns)), c.s.data(), uint32_t(c.s.size()));
            CallThis(fn, RU(kFoliage), ns, 2);
            break;
        }
        case b13::Ext::DialogSetSlot: { const uint32_t a[3] = {rec + c.u[0], c.u[1], c.u[2]}; CallThis(fn, RU(kDialog), a, 3); break; }
        case b13::Ext::ScatterClouds: CallThis(fn, rec, nullptr, 0); break;
        case b13::Ext::SetHdrParams:
        case b13::Ext::SetMotionBlurParams:
        case b13::Ext::SetUnderwaterWaveParams: {
            alignas(16) uint8_t st[0x30] = {};
            memcpy(st, c.mem, c.memSize);
            const uint32_t a[1] = {uint32_t(uintptr_t(st))};
            CallThis(fn, RU(kPost), a, 1);
            break;
        }
        default: break;
        }
    }
};
// the objects the external calls use as ECX must exist (the exe would call them the same way; NULL -> exe decides)
bool ExtTargetsOk(const b13::Plan& p) {
    for (const auto& c : p.calls) {
        uint32_t o = 0x10000;                         // ScatterClouds: ECX = record (checked by Decide)
        switch (c.kind) {
        case b13::Ext::ApplyMapBounds: case b13::Ext::SetBorderZoneSide: o = RU(kWorld); break;
        case b13::Ext::SetBushDiffuseFactor: case b13::Ext::SetBushNormalAllowed: case b13::Ext::SetBushTextureName: o = RU(kFoliage); break;
        case b13::Ext::DialogSetSlot: o = RU(kDialog); break;
        case b13::Ext::SetHdrParams: case b13::Ext::SetMotionBlurParams: case b13::Ext::SetUnderwaterWaveParams: o = RU(kPost); break;
        default: break;
        }
        if (o < 0x10000) return false;
    }
    return true;
}

// ------------------------------------------------------------------ data
std::string RelLib(const char* path) {
    std::string r = path ? path : "";
    for (auto& c : r) { if (c == '\\') c = '/'; if (c >= 'A' && c <= 'Z') c = char(c + 32); }
    const size_t u = r.find("universe/");
    return u == std::string::npos ? r : r.substr(u);
}
void CheckLib(const std::string& rel) {
    if (rel.size() < 6) return;
    const std::string ext = rel.substr(rel.size() - 6);
    if (ext != ".enums" && ext != ".props") return;
    if (!g_index || !g_index->HasSource(rel)) {
        char t[160];
        _snprintf_s(t, sizeof t, _TRUNCATE, "library %s is not a source of the data (new file?)", rel.c_str());
        SetOff(t);
    }
}
void Bad64(const char* fmt, const char* a, const char* b) {
    _InterlockedIncrement(&g_m64bad);
    if (_InterlockedIncrement(&g_m64logged) <= 10) Log(fmt, a, b);
}
// DATA64 open: status + SRCS slice from the worker. false = no answer.
bool RemoteOpen(uint32_t* status, std::string* detail, b13::MissionData* srcs) {
    lg::Legacy32_MsnOpen q{};
    q.seq = ultra::dt64::NextSeq();
    q.verify = g_verify ? 1 : 0;
    q.pathLen = uint32_t(g_file.size());
    q.dirLen = uint32_t(g_gameDir.size());
    const ultra::dt64::Part parts[3] = {{&q, sizeof q}, {g_file.data(), q.pathLen}, {g_gameDir.data(), q.dirLen}};
    std::vector<uint8_t> a;
    if (!ultra::dt64::Call(lg::OP_MSN_OPEN, parts, 3, lg::OP_MSN_OPEN_RES, q.seq, g_budgetOpenUs, &a)) return false;
    lg::Legacy32_MsnOpenRes r;
    if (a.size() < sizeof r) return false;
    memcpy(&r, a.data(), sizeof r);
    if (!lg::dt64::FitsPadded(sizeof r + uint64_t(r.detailLen) + r.sliceLen, a.size())) return false;
    *status = r.status;
    detail->assign(reinterpret_cast<const char*>(a.data()) + sizeof r, r.detailLen);
    if (r.status == uint32_t(bspdata::Status::Ok)) {
        std::vector<uint8_t> sl(a.begin() + sizeof r + r.detailLen, a.begin() + sizeof r + r.detailLen + r.sliceLen);
        if (srcs->OpenSlice(std::move(sl)) != bspdata::Status::Ok) return false;
    }
    Log("missionload64: worker opened %s: %s %s, %u scenes, %u ms", g_file.c_str(), bspdata::StatusName(bspdata::Status(r.status)),
        detail->c_str(), r.scenes, r.openMs);
    return true;
}
// DATA64 scene: the slice of (hash, size). false = no answer; *found = false: not in the data.
bool RemoteScene(uint64_t h, uint32_t size, std::shared_ptr<b13::MissionData>* out, bool* found) {
    lg::Legacy32_MsnScene q{};
    q.seq = ultra::dt64::NextSeq();
    q.size = size;
    q.hash = h;
    const ultra::dt64::Part parts[1] = {{&q, sizeof q}};
    std::vector<uint8_t> a;
    if (!ultra::dt64::Call(lg::OP_MSN_SCENE, parts, 1, lg::OP_MSN_SCENE_RES, q.seq, g_budgetSceneUs, &a)) return false;
    lg::Legacy32_MsnSceneRes r;
    if (a.size() < sizeof r) return false;
    memcpy(&r, a.data(), sizeof r);
    if (!lg::dt64::FitsPadded(sizeof r + uint64_t(r.sliceLen), a.size())) return false;
    *found = false;
    if (r.status == lg::DT_NOSCENE) return true;
    if (r.status != lg::DT_OK) return false;
    auto d = std::make_shared<b13::MissionData>();
    if (d->OpenSlice(std::vector<uint8_t>(a.begin() + sizeof r, a.begin() + sizeof r + r.sliceLen)) != bspdata::Status::Ok) return false;
    uint32_t n = 0;
    const b13::SceneRec* s = d->Scenes(&n);
    if (n != 1 || s->contentHash != h || s->size != size) return false;
    *out = std::move(d);
    *found = true;
    return true;
}
bool OpenLocal() {
    g_data = new b13::MissionData();
    bspdata::SourceReader rd = bspdata::DiskReader(g_gameDir);
    const DWORD t0 = GetTickCount();
    const bspdata::Status st = g_data->Open(g_file, g_verify ? &rd : nullptr);
    if (st != bspdata::Status::Ok) {
        Log("missionload replace: data %s: %s %s - replace off (exe)", g_file.c_str(), bspdata::StatusName(st), g_data->Detail().c_str());
        delete g_data;
        g_data = nullptr;
        return false;
    }
    uint32_t ns = 0;
    g_data->Scenes(&ns);
    Log("missionload replace: data %s ok, %u scenes, %u ms (sources %s)", g_file.c_str(), ns, unsigned(GetTickCount() - t0),
        g_verify ? "verified" : "not verified");
    return true;
}
bool EnsureData() {
    AcquireSRWLockExclusive(&g_lk);
    if (!g_opened) {
        g_opened = true;
        bool ok = false;
        if (g_mode64 == 2) {                        // replace64: the worker holds the file
            uint32_t st = 0;
            std::string detail;
            auto* srcs = new b13::MissionData();
            if (RemoteOpen(&st, &detail, srcs)) {
                _InterlockedIncrement(&g_m64calls);
                if (st == uint32_t(bspdata::Status::Ok)) { g_index = srcs; g_remote = true; ok = true; }
                else { delete srcs; Log("missionload64: data %s: %s %s - replace off (exe)", g_file.c_str(), bspdata::StatusName(bspdata::Status(st)), detail.c_str()); }
            } else {
                delete srcs;
                _InterlockedIncrement(&g_m64fb);
                Log("missionload64: no answer from the worker at open - the DLL opens the data itself");
                ok = OpenLocal();
                g_index = g_data;
            }
        } else {
            ok = OpenLocal();
            g_index = g_data;
            if (g_mode64 == 1) {                    // shadow64: the worker opens it too; status and sources compared
                uint32_t st = 0;
                std::string detail;
                b13::MissionData srcs;
                if (RemoteOpen(&st, &detail, &srcs)) {
                    _InterlockedIncrement(&g_m64calls);
                    if ((st == uint32_t(bspdata::Status::Ok)) != ok) Bad64("missionload64: DIFF open status x86 %s x64 %s", ok ? "ok" : "not ok", bspdata::StatusName(bspdata::Status(st)));
                    else if (ok) {
                        const std::string d = lg::dt64::CompareSources(*g_data, srcs);
                        if (!d.empty()) Bad64("missionload64: DIFF sources: %s%s", d.c_str(), "");
                    }
                } else {
                    _InterlockedIncrement(&g_m64fb);
                }
            }
        }
        if (!ok) {
            g_openFailed = true;
            SetOff("data file not usable");
        } else if (g_libs) {
            for (const auto& l : *g_libs) CheckLib(l);
        }
    }
    const bool ok = !g_openFailed;
    ReleaseSRWLockExclusive(&g_lk);
    return ok;
}

// ------------------------------------------------------------------ hooks
void Count(Ctx& c, int reader, Why w) {
    _InterlockedIncrement(&g_cnt[int(w)]);
    if (w == Why::Replaced) { ++c.rep; return; }
    ++c.fb;
    const size_t l = strlen(c.fbWhy);
    if (l + 24 < sizeof c.fbWhy) _snprintf_s(c.fbWhy + l, sizeof c.fbWhy - l, _TRUNCATE, "%s%s:%s", l ? "," : "", bspdata::ReaderName(uint8_t(reader)), b13::WhyName(w));
}

bool SafeHash(uint32_t data, uint32_t size, uint64_t* h) {   // FNV-1a 64 of the .scn buffer (~1 MB: a few ms)
    bool ok;
    ++ultra::t_safeProbe;
    __try { *h = bspdata::Fnv1a64(reinterpret_cast<const void*>(uintptr_t(data)), size); ok = true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
    --ultra::t_safeProbe;
    return ok;
}

rhook::Act OnHeader(rhook::Regs* r) {
    uint32_t* st = rhook::EntryStack(r);
    Ctx& c = C();
    c = Ctx();
    if (st[0] != kHeaderRet) return rhook::Act::Exe;
    c.seq = _InterlockedIncrement(&g_seq);
    _InterlockedIncrement(&g_headers);
    c.active = true;
    c.rec = st[2];
    c.espAt = uint32_t(uintptr_t(st));
    if (g_off || !EnsureData() || g_off) return rhook::Act::ExeExit;
    const uint32_t tok = st[1];
    const uint32_t data = RU(tok + 0x82C), size = RU(tok + 0x830);
    if (!data || !size || size > (256u << 20) || !rhook::RangeOk(data, size, false)) { _InterlockedIncrement(&g_noData); return rhook::Act::ExeExit; }
    uint64_t h = 0;
    if (!SafeHash(data, size, &h)) { _InterlockedIncrement(&g_noData); return rhook::Act::ExeExit; }
    if (g_data) { c.scene = g_data->FindSceneHash(h, size); c.d = g_data; }
    if (g_mode64 == 2 && g_remote) {                 // remote64: the scene from the worker
        std::shared_ptr<b13::MissionData> sl;
        bool found = false;
        if (RemoteScene(h, size, &sl, &found)) {
            _InterlockedIncrement(&g_m64calls);
            c.slice = std::move(sl);
            if (found) { uint32_t n = 0; c.scene = c.slice->Scenes(&n); c.d = c.slice.get(); }
            else { c.scene = nullptr; c.d = nullptr; }
        } else {
            _InterlockedIncrement(&g_m64fb);         // g_data is NULL here unless the open fell back: then it is used
        }
    } else if (g_mode64 == 1) {                      // shadow64: compare the worker's slice with the local scene
        std::shared_ptr<b13::MissionData> sl;
        bool found = false;
        if (RemoteScene(h, size, &sl, &found)) {
            _InterlockedIncrement(&g_m64calls);
            uint32_t n = 0;
            if (found != (c.scene != nullptr)) Bad64("missionload64: DIFF scene found: x86 %s x64 %s", c.scene ? "yes" : "no", found ? "yes" : "no");
            else if (found) {
                const std::string d = lg::dt64::CompareScene(*g_data, *c.scene, *sl, *sl->Scenes(&n));
                if (!d.empty()) Bad64("missionload64: DIFF scene %s: %s", g_data->Str(c.scene->relPath).c_str(), d.c_str());
            }
        } else {
            _InterlockedIncrement(&g_m64fb);
        }
    }
    if (!c.scene) c.d = nullptr;
    c.check = g_checkEvery > 0 && ((c.seq - 1) % g_checkEvery) == 0;
    return rhook::Act::ExeExit;
}

void OnHeaderExit(rhook::Regs*) {
    Ctx& c = C();
    if (g_logHeaders && c.active) {
        Log("missionload replace: header %ld scene %s: %ld %s, %ld fallback%s%s%s, %ld checked, %ld diff%s", c.seq,
            c.scene && c.d ? c.d->Str(c.scene->relPath).c_str() : "<not in data>", c.rep, c.check ? "replaceable (check: the exe read them)" : "replaced", c.fb, c.fb ? " (" : "", c.fbWhy, c.fb ? ")" : "",
            c.chk, c.diff, g_off ? " [replace OFF]" : "");
    }
    if (c.active && g_mode64) ultra::heapcheck::Check("missionload64");
    c.active = false;
}

rhook::Act OnReader(int reader, rhook::Regs* r) {
    uint32_t* st = rhook::EntryStack(r);
    Ctx& c = C();
    if (!c.active || st[0] != b13::kReaderRet[reader]) return rhook::Act::Exe;      // other caller (cloud from sky)
    const bool player = reader == bspdata::RdPlayer;
    const uint32_t rec = player ? st[1] : r->edx;
    if (player && r->ecx != 0) {                     // slots 1..7 of the player loop
        if (c.playerReplaced) { _InterlockedIncrement(&g_skipSlots); return rhook::Act::Skip; }
        return (c.playerCheck && r->ecx == 7) ? rhook::Act::ExeExit : rhook::Act::Exe;
    }
    Why w = Why::Replaced;
    if (g_off || !(g_readerMask & (1u << reader))) w = Why::Off;
    else if (rec != c.rec) w = Why::Caller;
    else if (!c.scene) w = Why::NoScene;
    uint8_t lin = 0;
    SafeRead(&lin, kLinearize, 1);
    const uint16_t cw = rhook::SavedCw(r);
    b13::Plan& p = c.plan[reader];
    Live m{rec};
    if (w == Why::Replaced) {
        std::string mission;
        if (reader == bspdata::RdTerrain) {          // [[0xE188A8]+5FCh]+90Ch, read by the exe at the end of terrain
            const uint32_t world = RU(kWorld), mis = world ? RU(world + 0x5FC) : 0;
            if (mis) Live::ReadNs(mis + 0x90C, &mission);
        }
        w = b13::Decide(*c.d, *c.scene, reader, lin != 0, cw, mission, m, &p);
        if (w == Why::Replaced && !ExtTargetsOk(p)) w = Why::Memory;
    }
    Count(c, reader, w);
    if (w != Why::Replaced) return rhook::Act::Exe;
    if (c.check) {                                   // the exe reads; compared at exit (player: after slot 7)
        ++c.chk;
        if (player) { c.playerCheck = true; return rhook::Act::Exe; }
        return rhook::Act::ExeExit;
    }
    rhook::SetCw(cw);                                // exe calls below run with the caller's precision
    LiveHost hst{{rec}};
    if (!b13::Apply(*c.d, p, hst)) SetOff("Apply failed after Decide (data inconsistent)");   // not reached: checked
    if (player) c.playerReplaced = true;
    return rhook::Act::Skip;
}

void OnReaderExit(int reader, rhook::Regs*) {
    Ctx& c = C();
    if (!c.active || !c.plan[reader].rr || !c.d) return;
    _InterlockedIncrement(&g_checked);
    b13::Expect e;
    b13::BuildExpect(*c.d, c.plan[reader], &e);
    Live m{c.rec};
    const std::string d = b13::Compare(e, m);
    if (d.empty()) return;
    ++c.diff;
    _InterlockedIncrement(&g_checkDiff);
    Log("missionload CHECK DIFF header %ld scene %s reader %s: %s", c.seq, c.scene ? c.d->Str(c.scene->relPath).c_str() : "?",
        bspdata::ReaderName(uint8_t(reader)), d.c_str());
    SetOff("CHECK DIFF");
}

rhook::Act OnEntry(int slot, rhook::Regs* r) {
    if (slot == SLOT_LIB) {
        const std::string rel = RelLib(reinterpret_cast<const char*>(uintptr_t(rhook::EntryStack(r)[1])));
        AcquireSRWLockExclusive(&g_lk);
        if (g_opened && !g_openFailed) { ReleaseSRWLockExclusive(&g_lk); CheckLib(rel); }
        else { if (!g_libs) g_libs = new std::vector<std::string>(); g_libs->push_back(rel); ReleaseSRWLockExclusive(&g_lk); }
        return rhook::Act::Exe;
    }
    if (slot == SLOT_HDR) return OnHeader(r);
    return OnReader(slot - SLOT_RD0, r);
}
void OnExit(int slot, rhook::Regs* r) {
    if (slot == SLOT_HDR) OnHeaderExit(r);
    else if (slot >= SLOT_RD0) OnReaderExit(slot - SLOT_RD0, r);
}

void Report() {
    char t[256] = {};
    size_t l = 0;
    for (int i = 1; i < int(Why::Count); ++i)
        if (g_cnt[i] && l + 24 < sizeof t) l += size_t(_snprintf_s(t + l, sizeof t - l, _TRUNCATE, " %s %ld", b13::WhyName(Why(i)), g_cnt[i]));
    Log("missionload replace: %ld headers, %ld reader calls replaced (+%ld player slots skipped), fallback:%s%s, %ld checked, %ld diff%s%s",
        g_headers, g_cnt[0], g_skipSlots, l ? t : " 0", g_noData ? " (+ .scn buffer unreadable)" : "", g_checked, g_checkDiff,
        g_off ? ", OFF: " : "", g_off ? g_offWhy : "");
    if (g_mode64) {
        const ultra::dt64::Counters k = ultra::dt64::Get();
        Log("missionload64: %s %ld answers, %ld no answer, %ld differences (client: %ld calls, %ld no worker, %ld busy, %ld ring full, "
            "%ld timeouts, %ld launches, max wait %.0f us)", g_mode64 == 2 ? (g_remote ? "remote64" : "remote64 (local data)") : "shadow",
            g_m64calls, g_m64fb, g_m64bad, k.calls, k.noWorker, k.busy, k.ringFull, k.timeouts, k.launches, k.maxWaitUs);
    }
}
void Comp64(ultra::CompStats& s) {
    s.calls = g_m64calls;
    s.fallback = g_m64fb;
    s.bad = g_m64bad;
    s.mode = g_mode64 == 2 ? "remote64" : "shadow";
}

}  // namespace

void Install() {
    if (!IniInt("missionload", "replace", 0)) return;
    char buf[MAX_PATH];
    GetModuleFileNameA(nullptr, buf, sizeof buf);
    g_gameDir = buf;
    g_gameDir = g_gameDir.substr(0, g_gameDir.find_last_of("\\/"));
    IniString("missionload", "file", "", buf, sizeof buf);
    g_file = buf[0] ? std::string(buf) : g_gameDir + "\\_ultra_tools\\data\\missions_game.bspd";
    if (g_file.size() > 1 && g_file[1] != ':' && g_file[0] != '\\') g_file = g_gameDir + "\\" + g_file;
    g_verify = IniInt("missionload", "verify_sources", 1) != 0;
    g_checkEvery = IniInt("missionload", "check_every", 4);
    g_logHeaders = IniInt("missionload", "log_headers", 1) != 0;
    g_mode64 = (IniInt("missionload", "replace64", 0) || IniInt("missionload", "remote64", 0)) ? 2 : IniInt("missionload", "shadow64", 0) ? 1 : 0;
    g_budgetOpenUs = 1000.0 * IniInt("missionload", "budget64_open_ms", 5000);
    g_budgetSceneUs = double(IniInt("missionload", "budget64_us", 200000));
    IniString("missionload", "readers", "all", buf, sizeof buf);
    if (_stricmp(buf, "all") != 0) {
        g_readerMask = 0;
        for (char* tok = strtok(buf, ", "); tok; tok = strtok(nullptr, ", ")) {
            const int id = bspdata::ReaderFromName(tok);
            if (id >= 0) g_readerMask |= 1u << id; else Log("missionload replace: readers: unknown name %s", tok);
        }
    }
    char why[128];
    int n = 0;
    n += rhook::Install(SLOT_LIB, kLibLoad, kProLib.b, kProLib.n, 4, &OnEntry, nullptr, why, sizeof why) ? 1 : (Log("missionload replace: 8F67B0: %s", why), 0);
    n += rhook::Install(SLOT_HDR, kHeader, kProHeader.b, kProHeader.n, 16, &OnEntry, &OnExit, why, sizeof why) ? 1 : (Log("missionload replace: 469BF0: %s", why), 0);
    for (int i = 0; i < b13::kReaders; ++i)
        n += rhook::Install(SLOT_RD0 + i, b13::kReaderVA[i], kProReader[i].b, kProReader[i].n, b13::kReaderPop[i], &OnEntry, &OnExit, why, sizeof why)
                 ? 1 : (Log("missionload replace: %08X: %s", unsigned(b13::kReaderVA[i]), why), 0);
    if (n < 2 + b13::kReaders) { SetOff("not every hook installed"); return; }
    AddFlush(&Report);
    if (g_mode64) CompRegister("missionload64", g_mode64 == 2 ? "remote64" : "shadow", &Comp64);
    Log("missionload replace: on, 11 hooks (8F67B0 469BF0 + 9 readers), data %s, check_every %ld, readers mask %03X (CHUA THU)", g_file.c_str(),
        g_checkEvery, g_readerMask);
}

}  // namespace ultra::missionreplace
