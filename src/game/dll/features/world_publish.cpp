// world_publish.cpp - C1 piece 1 "MIRROR", the worker's side (claude2 world64_1412, 14/12/2026). CHUA THU in game.
// Once per game tick (r4shadow FrameEnd, only when the fixed-step counter moved) this walks the exe's live entities, READS their
// fields and writes one frame of common\world_link.h for BSP.exe (host\world_mirror.cpp). It never waits for BSP.exe. Always on when BSP.exe
// runs the game (it sets BSP_WORLD). Where each field comes from: world_exe.h (offsets proven by our own modules) and WORLD.md.
// hp goes the other way: BSP.exe decides every hp change (HpAttach below), the exe's own setter writes it at the old place.
#include "world_publish.h"
#include <intrin.h>
#include "ultra.h"
#include "world_exe.h"
#include "../../shared/safe_probe.h"
#include "../../entry_x64/common/world_link.h"
#include "../../entry_x64/common/world_publisher.h"
#include "../../entry_x64/common/world_owner_link.h"

namespace ultra::world {
namespace {
using wlink::Publisher;
wlink::WorldBlock* g_b;
HANDLE g_ev;
bool g_on;
uint32_t g_lastStep = 0xFFFFFFFFu;
uint32_t g_frameNo;
bool g_prevOk;                                  // the last attempt was published: frame[(no-1)&1] is the previous frame
LARGE_INTEGER g_fq;
long g_faultLogged, g_capLogged, g_staleLogged;
uint32_t g_failRow;                             // frames in a row that could not be published (fault / over cap)
constexpr uint32_t kMaxFailRow = 200;           // ~10 s of ticks: then the mirror turns itself off (no exception per tick for ever)
exe::FaultLog g_faults;                         // where the reads of the last frame faulted (first 40)

Publisher g_pub;                                // identity / events / change mask (common\world_publisher.h), ~300 KB .bss
// DRAFT_7 (FLIGHT_7: publish 922 us of game-thread time): with [world] finish_thread=1 the game thread only walks the exe (the part
// that must see the tick); serials / events / change mask, the owner's key table, the hash and the "complete" stamp run on a helper
// thread on OUR data only (the frame slot in the section), never on exe memory. The next walk waits until the helper is done with
// the previous frame (it diffs against the slot the walk overwrites next); PublishNow (readers want the frame at once) stays inline.
HANDLE g_helper, g_workEv, g_doneEv;
volatile long g_helperBusy;
struct Job { uint32_t no, step, count; int64_t t0; uint8_t prevOk; };
Job g_job;
DWORD g_firstPublishMs;                          // the 60 s BSPCHECK line (flight standard)
bool g_checks60;
volatile DWORD g_gameThread;                    // thread of FrameEnd (the game thread), set by the first FrameEnd

// ---- hp: decided by BSP.exe (common\world_owner_link.h). Both hooks are always in; they read hp / hpMax / armour, get the new hp and
// let the exe's own code write it. What BSP.exe cannot answer (started without it, timeout, object not published) is computed here with
// the same formula (wlink::OwnDecide) and counted (wComputedHere).
// 0x877B90 UnitInstance_SetHealth(this = unit, float hp) ret 4, the exe's only hp setter: clamps to [0, +36Ch], writes +370h, then
// reaction vt[1B0h] and host replication. 0x879070 UnitInstance_ApplyDamage(this = unit, float dmg) ret 4: early returns write nothing,
// else hp - damage after armour -> setter, then the script event. Both start with `mov eax, fs:[0]` (6 bytes, position independent).
constexpr uintptr_t kSetHealth = 0x877B90, kApplyDamage = 0x879070;
const uint8_t kHpOrig[6] = {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00};
// __fastcall (ecx, edx, one stack dword, the callee pops 4) has the layout of the exe's thiscall with one float; eax is passed back
// (the lifted 0x6F47F0 reads it). Values travel as bits: the caller's x87 state is never changed.
using HpFn = uint32_t(__fastcall*)(uint32_t unit, uint32_t edx, uint32_t bits);
HpFn g_setHealth, g_applyDamage;                // trampolines: the 6 original bytes + jmp behind them
volatile long g_setHealthCalls, g_applyDamageCalls, g_applyNoChange;   // plain increments: statistics only
wlink::WorldHeader g_noHost;                    // the counters when BSP.exe is not there
wlink::WorldHeader* g_h = &g_noHost;            // = the section's header once attached
bool g_ask;                                     // BSP.exe answers (set once at attach)
HANDLE g_ownEv;
SRWLOCK g_askLock = SRWLOCK_INIT;               // one question at a time in the mailbox; never held while exe code runs
int64_t g_spinQpc, g_timeoutQpc;
volatile long g_ownLogged, g_unpubLogged;
struct Pending { uint32_t unit, result, req; bool consumed; };
DWORD g_tls = TLS_OUT_OF_INDEXES;               // -> the Pending on the stack of the ApplyDamage hook running on this thread (TlsAlloc:
                                                // implicit TLS of a late-loaded DLL on job threads was a crash suspect)
inline Pending* CurPending() { return static_cast<Pending*>(TlsGetValue(g_tls)); }

// the published keys of the last frame, for the hooks on any thread (lock free, two tables, the game thread fills the idle one after
// each publish). A reader racing a refill two frames later can only get a wrong yes / no: BSP.exe passes, or it is computed here.
constexpr uint32_t kKeySet = 2 * wlink::kCap;   // power of two
uint32_t g_keyTab[2][kKeySet];
volatile long g_keyCur = -1;                     // -1 = none yet
inline uint32_t KeyHash(uint32_t k) { return ((k >> 3) * 2654435761u) & (kKeySet - 1); }
void KeysPublish(const wlink::Frame& f, uint32_t count) {
    const long next = g_keyCur == 0 ? 1 : 0;
    uint32_t* t = g_keyTab[next];
    memset(t, 0, sizeof g_keyTab[0]);
    for (uint32_t i = 0; i < count; i++) {
        if (!f.hpMax[i]) continue;                               // no hp: never asked about
        uint32_t j = KeyHash(f.key[i]);
        while (t[j] && t[j] != f.key[i]) j = (j + 1) & (kKeySet - 1);
        t[j] = f.key[i];
    }
    InterlockedExchange(&g_keyCur, next);
}
bool KeyPublished(uint32_t k) {
    const long c = g_keyCur;
    if (c < 0) return false;
    const uint32_t* t = g_keyTab[c];
    for (uint32_t j = KeyHash(k), n = 0; n < kKeySet; j = (j + 1) & (kKeySet - 1), n++) {
        if (t[j] == k) return true;
        if (!t[j]) return false;
    }
    return false;
}

void OwnLog(volatile long& logged, const char* fmt, ...) {
    const long k = InterlockedIncrement(&logged);
    if (k > 40) return;
    char line[300]; va_list a; va_start(a, fmt); vsnprintf(line, sizeof line, fmt, a); va_end(a);
    Log("world: hp: %s%s", line, k == 40 ? " (40 lines: no more of these)" : "");
}
inline void Bump(volatile uint32_t& v) { InterlockedIncrement(reinterpret_cast<volatile long*>(&v)); }
inline uint32_t CallerCw() {                    // the caller's x87 control word (its precision field decides float / double)
    unsigned short cw;
    __asm { fnstcw cw }
    return cw;
}

// false = no answer in time
bool Ask(const wlink::OwnQuestion& q, wlink::OwnAnswer& a) {
    wlink::WorldHeader& h = *g_h;
    uint32_t us = 0;
    AcquireSRWLockExclusive(&g_askLock);
    const bool ok = wlink::OwnAsk(h, g_ownEv, q, g_spinQpc, g_timeoutQpc, g_fq.QuadPart, a, us);
    h.wAsks = h.wAsks + 1;
    if (ok) { h.wAnswered = h.wAnswered + 1; h.wAskUsSum = h.wAskUsSum + us; if (us > h.wAskUsMax) h.wAskUsMax = us; if (a.status == wlink::kOwnAnsPass) h.wPass = h.wPass + 1; }
    else h.wTimeouts = h.wTimeouts + 1;
    ReleaseSRWLockExclusive(&g_askLock);
    if (!ok) OwnLog(g_ownLogged, "no answer in %u us (%s key %08X, caller %08X): computed here", us,
                    q.kind == wlink::kOwnAskApply ? "apply" : "setter", q.key, q.caller);
    return ok;
}

// the new hp for a question whose hp changes
wlink::OwnAnswer Decide(const wlink::OwnQuestion& q) {
    wlink::OwnAnswer a;
    if (g_ask && g_on) {
        if (!KeyPublished(q.key)) {
            Bump(g_h->wUnpublished);
            OwnLog(g_unpubLogged, "object %08X is not a published unit (%s, caller %08X): computed here", q.key,
                   q.kind == wlink::kOwnAskApply ? "apply" : "setter", q.caller);
        } else if (Ask(q, a) && a.status == wlink::kOwnAnsValue) return a;
    }
    Bump(g_h->wComputedHere);
    return wlink::OwnDecide(q);
}

// ~24,000 setter calls/s, 94 % on job threads, almost all with hp unchanged (RepairTask_RepairSubObjects 0x93C860): when the setter's
// own rule leaves +370h as it is, the original runs at once: no lock, no question.
uint32_t __fastcall SetHealthHook(uint32_t unit, uint32_t edx, uint32_t hpBits) {
    g_setHealthCalls = g_setHealthCalls + 1;
    const uint32_t before = exe::R32(unit + exe::kHp), hpMax = exe::R32(unit + exe::kHpMax);   // the setter reads them itself: no new fault
    Pending* p = CurPending();
    if (p && (p->unit != unit || p->consumed)) p = nullptr;
    if (!p && wlink::SetterResultBits(before, hpBits, hpMax) == before) {
        g_h->setterNoChange = g_h->setterNoChange + 1;           // statistics (plain increment)
        return g_setHealth(unit, edx, hpBits);
    }
    const uint32_t caller = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(_ReturnAddress()));
    uint32_t want;
    if (p) {                                                     // called by the ApplyDamage body below: already decided
        p->consumed = true; want = p->result;
        if (hpBits != p->req) {
            Bump(g_h->wReqDiffer);
            OwnLog(g_ownLogged, "unit %08X: exe asked %08X, decided %08X (result %08X), caller %08X: the decided value is written", unit, hpBits, p->req, want, caller);
        }
    } else {
        Bump(g_h->wSetterAsks);
        want = Decide({wlink::kOwnAskSetter, unit, hpBits, before, hpMax, 0, 0, 0, CallerCw(), caller}).result;
    }
    const uint32_t r = g_setHealth(unit, edx, want);
    const uint32_t after = exe::R32(unit + exe::kHp);
    if (after == want) Bump(g_h->wCopied);
    else { Bump(g_h->wCopyWrong); OwnLog(g_ownLogged, "COPY WRONG unit %08X: +370h %08X after the setter, decided %08X (before %08X, caller %08X)", unit, after, want, before, caller); }
    Bump(g_h->hpWrites);                                         // after the write: FrameHeader.hpWritesBefore
    return r;
}

// Same layout as the setter hook. "No change" is decided here with the same formula (10.2 M calls in 90 s, ~47 k real hp changes): then
// the exe's body runs untouched. A wrong "no change" is still safe: the setter hook sees the real change.
uint32_t __fastcall ApplyDamageHook(uint32_t unit, uint32_t edx, uint32_t dmgBits) {
    g_applyDamageCalls = g_applyDamageCalls + 1;
    const uint32_t game = exe::R32(exe::kGame);                 // the exe body reads the same fields first: no new fault possible
    const wlink::OwnQuestion q{wlink::kOwnAskApply, unit, dmgBits, exe::R32(unit + exe::kHp), exe::R32(unit + exe::kHpMax), exe::R32(unit + 0x150),
                               game ? exe::R32(game + 0x1FE4) : 0u, exe::R8(unit + exe::kDying), CallerCw(),
                               static_cast<uint32_t>(reinterpret_cast<uintptr_t>(_ReturnAddress()))};
    Pending* const saved = CurPending();
    uint32_t r;
    if (!wlink::OwnChanges(q)) {
        g_applyNoChange = g_applyNoChange + 1;
        if (!(saved && saved->unit == unit)) return g_applyDamage(unit, edx, dmgBits);
        TlsSetValue(g_tls, nullptr);                             // nested call on the same unit: its setter must not take the outer answer
        r = g_applyDamage(unit, edx, dmgBits);
        TlsSetValue(g_tls, saved);
        return r;
    }
    if (saved) Bump(g_h->wNested);
    Bump(g_h->wValue);
    const wlink::OwnAnswer a = Decide(q);
    Pending mine{unit, a.result, a.requested, false};
    TlsSetValue(g_tls, &mine);
    r = g_applyDamage(unit, edx, dmgBits);                       // the exe's own body: its setter call takes the decided value
    if (!mine.consumed) {                                        // the exe body returned before its setter (its inputs differ)
        Bump(g_h->wForced);
        OwnLog(g_ownLogged, "unit %08X: exe ApplyDamage(%08X) ended without its setter call, decided %08X: setter called by the hook (caller %08X)",
               unit, dmgBits, a.result, q.caller);
        SetHealthHook(unit, 0, a.requested);
    }
    TlsSetValue(g_tls, saved);
    return r;
}

// builds the trampoline from the bytes we expect; HookJmpCounted compares them with the exe's (another patch there = refused and logged,
// the exe keeps its code)
bool HookHp(const char* name, uintptr_t at, HpFn& tramp, const void* hook, volatile long* calls) {
    auto* t = static_cast<uint8_t*>(VirtualAlloc(nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!t) { Log("ERROR world: hp: VirtualAlloc failed (%lu): %08X not hooked", GetLastError(), at); return false; }
    memcpy(t, kHpOrig, sizeof kHpOrig);
    t[6] = 0xE9;
    const int32_t rel = static_cast<int32_t>((at + 6) - (reinterpret_cast<uintptr_t>(t) + 11));
    memcpy(t + 7, &rel, 4);
    DWORD old;
    VirtualProtect(t, 4096, PAGE_EXECUTE_READ, &old);
    FlushInstructionCache(GetCurrentProcess(), t, 11);
    tramp = reinterpret_cast<HpFn>(t);                           // before the jump goes in
    if (HookJmpCounted(name, at, kHpOrig, sizeof kHpOrig, hook, calls)) return true;
    tramp = nullptr; VirtualFree(t, 0, MEM_RELEASE);
    Log("ERROR world: hp: %08X not hooked (the line above says why; none = [fast_leaves] owns it): the exe decides there", at);
    return false;
}

// section = the name of BSP.exe's section, nullptr = no BSP.exe (everything is computed here)
void HpAttach(const char* section) {
    const int spin = IniInt("world", "owner_spin_us", 200), timeout = IniInt("world", "owner_timeout_us", 3000);
    g_tls = TlsAlloc();
    if (g_tls == TLS_OUT_OF_INDEXES) { Log("ERROR world: hp: TlsAlloc failed (%lu): the exe decides hp itself", GetLastError()); return; }
    if (section) {
        char ev[112]; strcpy_s(ev, section); strcat_s(ev, "_own");
        g_ownEv = OpenEventA(EVENT_MODIFY_STATE, FALSE, ev);
        if (!g_ownEv) Log("ERROR world: hp: event %s not found (%lu): hp is computed here, BSP.exe is not asked", ev, GetLastError());
        const int64_t fq = g_fq.QuadPart ? g_fq.QuadPart : 10000000;
        g_spinQpc = fq * spin / 1000000; g_timeoutQpc = fq * timeout / 1000000;
        g_ask = g_ownEv != nullptr;                              // before the jumps go in: the first call already asks
    }
    if (!HookHp("world_hp_setter", kSetHealth, g_setHealth, reinterpret_cast<const void*>(&SetHealthHook), &g_setHealthCalls)) { g_ask = false; return; }
    HookHp("world_hp_apply", kApplyDamage, g_applyDamage, reinterpret_cast<const void*>(&ApplyDamageHook), &g_applyDamageCalls);   // refused: the setter hook asks
    if (g_ask) wlink::StoreRelease(&g_h->wOwnerOn, 1);
    if (g_ask) Log("world: hp is decided by BSP.exe (spin %d us, timeout %d us, then the same formula here)", spin, timeout);
    else Log("world: hp: BSP.exe is not asked: the same formula runs here");
}

// SEH-guarded gather (a unit freed in the middle of the walk must not take the game down); no C++ objects with destructors here.
int GatherGuarded(wlink::Frame& f, uint32_t& count, uint32_t& faults, char* why, size_t whyN) {
    ++t_safeProbe;
    int r;
    __try { r = exe::Gather(f, count, faults, why, whyN, &g_faults); }
    __except (EXCEPTION_EXECUTE_HANDLER) { r = -1; }
    --t_safeProbe;
    return r;
}

// the roots of the walk, read again under a guard, for the first failure lines (FLIGHT_1 had none)
void LogRoots() {
    uint32_t game = 0, w = 0, chain = 0, first = 0, count = 0;
    ++t_safeProbe;
    __try {
        game = exe::R32(exe::kGame);
        if (exe::LooksPtr(game)) w = exe::R32(game + exe::kGameWorld);
        if (exe::LooksPtr(w)) chain = exe::R32(w + exe::kWorldChain);
        if (exe::LooksPtr(chain)) { first = exe::R32(chain); count = exe::R32(chain + 8); }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
    --t_safeProbe;
    Log("world: roots: Game [E188A8]=%08X, World [Game+19CC]=%08X, chain [World+4]=%08X, first=%08X, chain count [+8]=%u", game, w, chain, first, count);
}

void LogFaults(uint32_t no) {
    for (uint32_t k = 0; k < g_faults.n && k < 5; k++) {
        const exe::FaultInfo& x = g_faults.item[k];
        Log("world: frame %u fault %u/%u: entity #%u at %08X kind %X, %s", no, k + 1, g_faults.n, x.index, x.entity, x.kind, exe::StageName(x.stage));
    }
}

void LogCensus(const char* when) {
    const exe::Census& c = exe::g_census;
    char line[1024]; int n = 0;
    for (uint32_t i = 0; i < 257 && n < 960; i++)
        if (c.seen[i]) n += i < 256 ? sprintf_s(line + n, sizeof line - n, " %X:%u/%u", i, c.published[i], c.seen[i])
                                    : sprintf_s(line + n, sizeof line - n, " other:%u/%u", c.published[i], c.seen[i]);
    if (exe::g_shotsSkipped) n += sprintf_s(line + n, sizeof line - n, " (projectiles left out: %u)", exe::g_shotsSkipped);
    Log("world: census %s (kind id: published/seen entity-frames):%s", when, n ? line : " none");
}

void LogHp(const char* when) {                  // also without BSP.exe
    const wlink::WorldHeader& h = *g_h;
    if (!g_setHealth) return;
    Log("BSPCHECK world_owner (%s) on=%u asks=%u answered=%u timeouts=%u pass=%u value=%u setter_asks=%u req_differ=%u forced=%u copied=%u "
        "copy_wrong=%u computed_here=%u unpublished=%u nested=%u ask_avg_us=%.1f ask_max_us=%u host_asks=%u host_pass=%u adopted=%u frames=%u "
        "frame_equal=%u frame_differ=%u frame_newer=%u answer_max_us=%u apply_calls=%ld apply_no_change=%ld setter_calls=%ld setter_no_change=%u",
        when, h.wOwnerOn, h.wAsks, h.wAnswered, h.wTimeouts, h.wPass, h.wValue, h.wSetterAsks, h.wReqDiffer, h.wForced, h.wCopied,
        h.wCopyWrong, h.wComputedHere, h.wUnpublished, h.wNested, h.wAnswered ? static_cast<double>(h.wAskUsSum) / h.wAnswered : 0.0,
        h.wAskUsMax, h.hAsks, h.hPass, h.hAdopted, h.hFrames, h.hFrameEqual, h.hFrameDiffer, h.hFrameNewer, h.hAnswerUsMax,
        g_applyDamageCalls, g_applyNoChange, g_setHealthCalls, h.setterNoChange);
}

void LogChecks(const char* when) {
    LogHp(when);
    if (!g_b) return;
    const wlink::WorldHeader& h = g_b->h;
    const double fq = g_fq.QuadPart ? static_cast<double>(g_fq.QuadPart) : 1e7;
    const double us = 1e6 / fq, np = h.published ? static_cast<double>(h.published) : 1.0;
    // publish_avg_us = game-thread time per frame (the walk, plus the finish unless [world] finish_thread=1); the sums are 32-bit QPC
    // ticks: at 10 MHz they wrap after ~430 s of publishing, so the 60 s line is the one to trust in long flights
    Log("BSPCHECK world_mirror (%s) published=%u over_cap=%u read_faults=%u (seh=%u pose_nan=%u) max_rows=%u walked_max=%u publish_avg_us=%.1f "
        "publish_max_us=%.1f gather_avg_us=%.1f finish_avg_us=%.1f finish_max_us=%.1f finish_thread=%d helper_waits=%u helper_refused=%u "
        "shots_skipped=%u copied=%u torn=%u checked=%u wrong=%u healed=%u/%u bad_events=%u no_vel_kinds=%u vel_faults=%u", when, h.published,
        h.overCap, h.readFaults, h.sehFaults, h.poseBad, h.maxRows, h.walkedMax, h.publishQpcSum * us / np, h.publishQpcMax * us,
        h.gatherQpcSum * us / np, h.finishQpcSum * us / np, h.finishQpcMax * us, g_helper ? 1 : 0, h.helperWaits, h.helperRefused,
        h.shotsSkipped, h.copied, h.torn, h.checked, h.wrong, h.healedCreates, h.healedDestroys, h.badEvents, h.noVelKinds, h.velFaults);
}
void Flush() {
    if (g_b) LogCensus("at exit");
    LogChecks("at exit");
}

// the second half of a frame: our data only (the slot, the previous slot, Publisher, the key tables, the header). Game thread
// (inline) or the helper, never both at once (g_helperBusy + the wait before each walk).
void Complete(const Job& j) {
    wlink::WorldHeader& h = g_b->h;
    LARGE_INTEGER c0; QueryPerformanceCounter(&c0);
    wlink::Frame& f = g_b->frame[j.no & 1];
    g_pub.Finish(f, j.count, h, j.prevOk ? &g_b->frame[(j.no - 1) & 1] : nullptr);   // serials, create / destroy events, change mask
    if (g_ask) KeysPublish(f, j.count);                                  // hp: which keys the hooks may ask about
    const uint32_t ce = h.checkEvery; const bool hashed = ce && (j.no % ce) == 0;   // hash only the frames BSP.exe will check
    f.h.op = wlink::kOpFrame; f.h.flags = hashed ? wlink::kFrameHashed : 0; f.h.frameNo = j.no; f.h.gameFrame = j.step;
    const uint64_t hash = hashed ? wlink::FrameHash(f, j.count) : 0;
    f.h.hashLo = static_cast<uint32_t>(hash); f.h.hashHi = static_cast<uint32_t>(hash >> 32);
    LARGE_INTEGER t1; QueryPerformanceCounter(&t1);
    f.h.qpcLo = static_cast<uint32_t>(t1.QuadPart); f.h.qpcHi = static_cast<uint32_t>(t1.QuadPart >> 32);
    wlink::StoreRelease(&f.h.seq, 2 * j.no + 2);                         // complete
    wlink::StoreRelease(&h.latest, j.no + 1);
    if (g_ev) SetEvent(g_ev);
    const uint32_t dq = static_cast<uint32_t>(t1.QuadPart - c0.QuadPart);
    h.finishQpcSum = h.finishQpcSum + dq; if (dq > h.finishQpcMax) h.finishQpcMax = dq;
    h.workerState = wlink::kWorkerPublishing;
}

DWORD WINAPI HelperProc(void*) {
    for (;;) {
        if (WaitForSingleObject(g_workEv, INFINITE) != WAIT_OBJECT_0) return 1;
        Complete(g_job);
        InterlockedExchange(&g_helperBusy, 0);
        SetEvent(g_doneEv);
    }
}

void HelperStart() {
    g_workEv = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    g_doneEv = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    g_helper = g_workEv && g_doneEv ? CreateThread(nullptr, 64 * 1024, &HelperProc, nullptr, 0, nullptr) : nullptr;
    if (!g_helper) { Log("world: [world] finish_thread=1 refused: thread / events not created (%lu): the publish stays on the game thread", GetLastError()); return; }
    Log("world: [world] finish_thread=1: serials / events / keys / hash / complete run on a helper thread, the game thread only walks");
}

// before a walk: the helper must be done with the previous frame. false = still busy after 100 ms (frame refused, counted)
bool HelperIdle() {
    if (!g_helper || !g_helperBusy) return true;
    wlink::WorldHeader& h = g_b->h;
    h.helperWaits = h.helperWaits + 1;
    for (int k = 0; k < 100 && g_helperBusy; k++) WaitForSingleObject(g_doneEv, 1);
    if (!g_helperBusy) return true;
    h.helperRefused = h.helperRefused + 1;
    static long logged;
    if (logged++ < 40) Log("world: helper still busy with frame %u after 100 ms: this frame is not published", g_job.no);
    return false;
}
}  // namespace

namespace {
// BSP.exe's section (its name is in BSP_WORLD); nullptr = started without BSP.exe, or not usable (logged)
wlink::WorldBlock* OpenSection(char (&name)[96]) {
    const DWORD n = GetEnvironmentVariableA(wlink::kEnvName, name, sizeof name);
    if (!n || n >= sizeof name) { Log("world: no BSP.exe (%s not set): nothing published", wlink::kEnvName); return nullptr; }
    SetEnvironmentVariableA(wlink::kEnvName, nullptr);                      // helpers (r4host, logic64, au64) must not inherit it
    HANDLE m = OpenFileMappingA(FILE_MAP_READ | FILE_MAP_WRITE, FALSE, name);
    auto* b = m ? static_cast<wlink::WorldBlock*>(MapViewOfFile(m, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof(wlink::WorldBlock))) : nullptr;
    if (b && wlink::LoadAcquire(&b->h.magic) == wlink::kMagic && b->h.version == wlink::kVersion && b->h.totalBytes == sizeof(wlink::WorldBlock) &&
        b->h.cap == wlink::kCap && b->h.frameBytes == wlink::kFrameBytes) return b;
    Log("ERROR world: section %s not usable (error %lu, version %u, this DLL speaks v%u): nothing published", name, b ? 0 : GetLastError(),
        b ? b->h.version : 0, wlink::kVersion);
    if (b) UnmapViewOfFile(b);
    if (m) CloseHandle(m);
    return nullptr;
}
}  // namespace

void Attach() {
    const int wantSkipShots = IniInt("world", "skip_shots", 0);   // read every start (IniAudit)
    const int wantHelper = IniInt("world", "finish_thread", 0);
    char name[96];
    QueryPerformanceFrequency(&g_fq);
    AddFlush(&Flush);
    wlink::WorldBlock* const b = OpenSection(name);
    if (!b) { HpAttach(nullptr); return; }
    char ev[112]; strcpy_s(ev, name); strcat_s(ev, "_frame");
    g_ev = OpenEventA(EVENT_MODIFY_STATE, FALSE, ev);                       // optional: without it BSP.exe polls every 50 ms
    g_b = b; g_h = &b->h;
    b->h.workerPid = GetCurrentProcessId();
    b->h.qpcFreqLo = static_cast<uint32_t>(g_fq.QuadPart);
    b->h.workerState = wlink::kWorkerAttached;
    g_on = true;
    Log("world: attached %s (cap %u rows, event %s): publishing once per game tick", name, wlink::kCap, g_ev ? "yes" : "NO");
    exe::g_skipShots = wantSkipShots != 0;
    Log("world: [world] skip_shots=%d: %s", wantSkipShots, wantSkipShots ? "projectile classes 29-2C, 31-34 left out of the mirror (world_shots carries them)"
                                                                          : "bullets 29h / bombs 2Ah published as rows");
    if (wantHelper) HelperStart(); else Log("world: [world] finish_thread=0: the whole publish runs on the game thread");
    HpAttach(name);
}

namespace {
// one frame: walk, publish, signal (game thread only). false = not published (BSP.exe gone, walk refused, over cap)
bool PublishFrame(uint32_t step, bool async) {
    wlink::WorldHeader& h = g_b->h;
    if (!HelperIdle()) return false;
    if (GetTickCount() - wlink::LoadAcquire(&h.hostBeatMs) > h.staleMs) {   // BSP.exe gone / hung: nobody reads it, stop for good
        if (!g_staleLogged++) Log("world: BSP.exe heartbeat older than %u ms: publishing stopped", h.staleMs);
        h.workerState = wlink::kWorkerOff; g_on = false; return false;
    }
    LARGE_INTEGER t0; QueryPerformanceCounter(&t0);
    const uint32_t no = g_frameNo;
    wlink::Frame& f = g_b->frame[no & 1];
    wlink::StoreRelease(&f.h.seq, 2 * no + 1);                            // odd: being written
    f.h.hpWritesBefore = wlink::LoadAcquire(&h.hpWrites);                 // hp writes before this point are in the rows gathered now
    uint32_t count = 0, faults = 0; char why[160] = "";
    const int r = GatherGuarded(f, count, faults, why, sizeof why);
    if (faults) {                                                          // objects skipped; the frame still goes out without them
        h.readFaults = h.readFaults + faults;
        if (g_faultLogged < 40) { if (!g_faultLogged) LogRoots(); g_faultLogged++; Log("world: frame %u: %u objects skipped: %s", no, faults, why); LogFaults(no); }
    }
    if (r < 0 || count > wlink::kCap) {                                    // walk refused / too many: this frame is not published
        if (r == 1 || count > wlink::kCap) { h.overCap = h.overCap + 1; if (g_capLogged++ < 40) Log("world: frame %u: %u live entities, more than %u: not published", no, count, wlink::kCap); }
        else if (g_faultLogged < 40) {
            if (!g_faultLogged) { LogRoots(); LogCensus("at the first refused walk"); }
            g_faultLogged++; Log("world: frame %u: walk refused (%s): not published", no, why[0] ? why : "access violation outside the per-entity guard");
        }
        f.h.seq = 0;                                                       // never "complete" with this number
        g_prevOk = false;
        if (++g_failRow >= kMaxFailRow) {
            Log("world: %u frames in a row not published: the mirror turns itself OFF for this run (last reason: %s)", g_failRow, why[0] ? why : "-");
            h.workerState = wlink::kWorkerOff; g_on = false;
        }
        return false;
    }
    LARGE_INTEGER tg; QueryPerformanceCounter(&tg);
    { const uint32_t dg = static_cast<uint32_t>(tg.QuadPart - t0.QuadPart); h.gatherQpcSum = h.gatherQpcSum + dg; }
    if (exe::g_walked > h.walkedMax) h.walkedMax = exe::g_walked;
    h.poseBad = exe::g_poseBad; h.sehFaults = exe::g_sehFaults; h.shotsSkipped = exe::g_shotsSkipped;
    g_failRow = 0;
    if (exe::g_noVelKinds != h.noVelKinds) {                               // a kind learned "no Dyn controller" this frame (FLIGHT_3)
        char k[256]; int n = 0;
        for (uint32_t i = 0; i < 256 && n < 240; i++) if (exe::g_noVel[i]) n += sprintf_s(k + n, sizeof k - n, " %X", i);
        Log("world: frame %u: velocity through +1018h faulted (%u so far): kinds without Dyn controller now:%s", no, exe::g_velFaults, k);
    }
    h.noVelKinds = exe::g_noVelKinds; h.velFaults = exe::g_velFaults;
    exe::MapRect(f.h.map);
    f.h.gameTime = exe::GameTime();                                        // exe memory: read here, on the game thread
    const Job j{no, step, count, t0.QuadPart, static_cast<uint8_t>(g_prevOk ? 1 : 0)};
    g_frameNo = no + 1;
    g_prevOk = true;
    if (count > h.maxRows) h.maxRows = count;
    if (async && g_helper) {                                               // DRAFT_7: the rest on the helper
        g_job = j;
        InterlockedExchange(&g_helperBusy, 1);
        SetEvent(g_workEv);
    } else Complete(j);
    LARGE_INTEGER t1; QueryPerformanceCounter(&t1);
    const uint32_t dq = static_cast<uint32_t>(t1.QuadPart - t0.QuadPart);  // game-thread time of this frame
    h.published = h.published + 1; h.publishQpcSum = h.publishQpcSum + dq; if (dq > h.publishQpcMax) h.publishQpcMax = dq;
    if (!g_firstPublishMs) g_firstPublishMs = GetTickCount();
    if (!g_checks60 && GetTickCount() - g_firstPublishMs > 60000) { g_checks60 = true; LogChecks("60 s"); LogCensus("at 60 s"); }
    static DWORD lastCensus = GetTickCount();
    if (GetTickCount() - lastCensus > ReportMs() && ReportMs()) { lastCensus = GetTickCount(); LogCensus("so far"); }
    return true;
}
}  // namespace

void FrameEnd() {
    if (!g_on) return;
    // once per tick: only when the fixed-step counter moved (no publish while loading / in menus / paused)
    const uint32_t step = exe::StepCounter();
    if (step == g_lastStep) return;
    g_lastStep = step;
    if (!g_gameThread) g_gameThread = GetCurrentThreadId();
    PublishFrame(step, true);
}

// REQUEST world_readers 1: an EXTRA frame at the caller's moment (e.g. right after 0x904BF0, before AI 0x914EF0). Game thread only;
// FrameEnd's own frame of this step is NOT used up (g_lastStep untouched), so readers may see two frames with the same gameFrame:
// the later one (end of frame) is the newer. frameNo = the number this frame got (FrameHeader.frameNo).
bool PublishNow(uint32_t* frameNo) {
    if (!g_on) return false;
    const DWORD me = GetCurrentThreadId();
    if (g_gameThread && me != g_gameThread) {
        static long logged;
        if (logged++ < 40) Log("world: PublishNow refused: thread %lu is not the game thread %lu", me, g_gameThread);
        return false;
    }
    const uint32_t no = g_frameNo;
    if (!PublishFrame(exe::StepCounter(), false)) return false;   // inline: the reader looks at h.latest right after
    if (frameNo) *frameNo = no;
    return true;
}

}  // namespace ultra::world
