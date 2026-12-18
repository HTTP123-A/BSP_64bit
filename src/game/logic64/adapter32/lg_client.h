// lg_client.h - LOGIC64 adapter side, generic (any module; 32-bit game process, also builds x64 for tests). Windows only.
// From Codex task logic64_ipc (MOD\agents\codex\logic64_ipc\src\lg_client.h, verified 08/12: 10 min soak, 7 fault kinds),
// made generic by luong G: no job type inside, modules post their own ops and read their own answers.
//   Create(): mapping LG_CLIENT_PREFIX "<pid>_<n>" (default "Local\lg_", a name not in use yet) + events, starts the worker suspended in a kill-on-close job, resumes it.
//   Per tick: Drain(fn) -> BeginTick(t, time) -> Post(op, ...)* -> EndTick() -> [WaitDone(t, budget) -> Drain(fn)]
//   BeginTick() == false: worker dead / restarting / previous tick not done / ring full -> the caller computes locally.
//   `epoch` grows every time OP_RESET is posted (worker started, faulted, tick lost, RequestReset): the worker has no
//   module state any more, modules re-send their tables and checkpoints (seeds) when they see a new epoch.
// Never blocks longer than the caller's budget, never throws. Restarts: at most `restartLimit` launches a minute.
// NAMES_V2 (claude2 audio64_hang, 09/12/2026, CHUA THU in game): the ring name was "Local\lg_<pid>_<n>" with `n` a
// static counter PER MODULE. bsp_ultra.dll and au_inproc64.dll both count from 1, so au_inproc64 opened bsp_ultra's live
// mapping + events (CreateFileMapping/CreateEvent return the existing object), memset it and started bsp_au64.exe on it:
// two workers served one request ring, and the response write position moved past records this side cannot see (the
// other worker's response ring sits at another offset) -> Drain looped forever on a zero record (game hang at
// au_inproc64.dll+0x6348..0x63FC). Now: (1) Create() skips every name whose mapping or events already exist
// (ERROR_ALREADY_EXISTS) and tries the next counter; (2) a module may define LG_CLIENT_PREFIX before including this header
// (au_inproc64: "Local\lgau64_"), so a module still built with the OLD header can never pick its name; (3) Drain()
// checks every response record (size >= 16, multiple of 8, inside the ring and below the write position) and reads at most
// one ring's worth per call: a bad record drops the rest of the response ring, counts `badRecs` and asks for a reset
// (OP_RESET goes out with the next tick) instead of spinning.
// V3 (claude2 opt_one_worker, 09/12/2026, CHUA THU in game; lg_ipc.h v3): same API for every existing adapter, plus
//   * WaitDone: spins `waitSpinUs` (default 150), then - only for a v3 worker (kWfSignalResp) and only while at least
//     `sleepMinUs` (default 1000) of the budget is left - sleeps on evResp with clientWaiting = 1 (a high-resolution
//     waitable timer bounds the sleep to the budget). Budgets of a few hundred us keep spinning as in v2; vfs64 / mmodload
//     (2 s budgets) no longer burn a core while the worker inflates.
//   * EndTick: SetEvent(evReq) only when the worker is not polling (workerSpinning, Dekker with FullFence).
//   * Healthy: the process handle is polled (syscall) at most once per GetTickCount64 step (~1-16 ms), not on every tick.
//   * shared process: CreateChannel() makes the mapping + events only; BindShared() attaches a WorkerProc that a Hub
//     (lg_hub.h) launches ONCE for all of its channels. Recover() then asks the hub to relaunch (all channels together).
//   * PostTagged / WaitProgress / LastEnd for the hub (per-request tags in LgRec::tick, progressive answers).
// S5 (x64_s5s6_1312, 13/12/2026, CHUA THU in game): with bsp_entry.ini logic=host a thread of BSP.exe serves the ring instead of a new
// bsp_logic64.exe (shared\ipc\lg_host.h). Only for a client whose `module` is set before Create(), and only when BSP.exe offers it
// (environment variable BSP_ENTRY_LOGIC). When that thread ends or hangs, the client goes on with bsp_logic64.exe on a NEW ring for the
// rest of the game (MoveToExe: the old thread may still write the old ring, so that one is never used again).
#pragma once
#if defined(_M_IX86) && defined(BSP_HITCH)
#include "hitch_probe.h"   // opt_hitches D1 (bsp_ultra.dll only: define BSP_HITCH where hitch_probe.cpp is linked)
#endif
#ifdef LG_CAPTURE
#include "lg_capture.h"   // TEST ONLY: request/answer capture (tests)
#endif
#define LG_CLIENT_NAMES_V2 1
#define LG_CLIENT_V3 1
#ifndef LG_CLIENT_BREAKER
#define LG_CLIENT_BREAKER 1   // logic-64 11/12: Client::breaker default (au64_proxy.h sets 0)
#endif
#ifndef LG_CLIENT_PREFIX
#define LG_CLIENT_PREFIX "Local\\lg_"
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <immintrin.h>
#include <cstdio>
#include <cstring>
#include <deque>
#include <string>
#include "lg_ipc.h"
#include "lg_breaker_stats.h"
#include "lg_host.h"

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

namespace lg {

// ---- one worker process in a kill-on-close job (owned by one Client, or shared by every channel of a Hub)
class WorkerProc {
public:
    uint32_t restartLimit = 24;      // launches per minute
    uint32_t launches = 0;
    HANDLE proc = nullptr;
    bool starting = false;
    ULONGLONG startedAt = 0;

    bool Init() {
        if (job_) return true;
        job_ = CreateJobObjectA(nullptr, nullptr);
        if (!job_) return false;
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION li{};
        li.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        return SetInformationJobObject(job_, JobObjectExtendedLimitInformation, &li, sizeof li) != 0;
    }
    bool CanLaunch() {   // restart limit (per minute)
        const ULONGLONG now = GetTickCount64();
        while (!starts_.empty() && now - starts_.front() >= 60000) starts_.pop_front();
        return starts_.size() < restartLimit;
    }
    bool Launch(const std::string& exe, std::string cmd) {
        if (!CanLaunch()) return false;
        const ULONGLONG now = GetTickCount64();
        starts_.push_back(now);
        STARTUPINFOA si{}; si.cb = sizeof si;
        PROCESS_INFORMATION pi{};
        if (!CreateProcessA(exe.c_str(), cmd.data(), nullptr, nullptr, FALSE, CREATE_SUSPENDED | CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi))
            return false;
        proc = pi.hProcess;
        if (!AssignProcessToJobObject(job_, pi.hProcess) || ResumeThread(pi.hThread) == DWORD(-1)) {
            CloseHandle(pi.hThread);
            Kill(0);
            return false;
        }
        CloseHandle(pi.hThread);
        ++launches;
        starting = true; startedAt = now;
        aliveAt_ = 0;
        return true;
    }
    // the caller already asked the worker to stop (h->stop + events); waits `graceMs`, then terminates.
    // logic-64 12/12 (audio64 bad=1 on LG): true = the process is gone. TerminateProcess is asynchronous; a worker that is
    // still running when the caller rewrites the ring positions (PrepareLaunch) can publish a response into the new ring
    // epoch (torn / stale record -> Drain drops it, badRecs). So the handle is kept until the process has really exited:
    // false = still exiting after `exitMs`; the caller must not touch the rings and asks again later (Recover each tick).
    bool Kill(DWORD graceMs, DWORD exitMs = 1000) {   // worst case = the old 100 + 1000 ms
        if (!proc) return true;
        if (WaitForSingleObject(proc, graceMs) != WAIT_OBJECT_0) {
            if (!exiting) { TerminateProcess(proc, 9); exiting = true; }
            if (WaitForSingleObject(proc, exitMs) != WAIT_OBJECT_0) { ++slowExits; return false; }
        }
        CloseHandle(proc); proc = nullptr;
        starting = false; exiting = false;
        return true;
    }
    bool AliveNow() { return proc && WaitForSingleObject(proc, 0) == WAIT_TIMEOUT; }
    // v3: the syscall at most once per GetTickCount64 step; a dead worker is seen within ~16 ms (beat check covers hangs)
    bool Alive() {
        if (!proc) return false;
        const ULONGLONG now = GetTickCount64();
        if (now != aliveAt_) { aliveAt_ = now; alive_ = WaitForSingleObject(proc, 0) == WAIT_TIMEOUT; }
        return alive_;
    }
    DWORD Pid() const { return proc ? GetProcessId(proc) : 0; }
    bool exiting = false;      // logic-64 12/12: TerminateProcess sent, process not gone yet (Kill returned false)
    uint32_t slowExits = 0;    // Kill() calls that found the worker still exiting after exitMs
    ~WorkerProc() {
        if (proc) { TerminateProcess(proc, 9); CloseHandle(proc); }
        if (job_) CloseHandle(job_);
    }

private:
    HANDLE job_ = nullptr;
    ULONGLONG aliveAt_ = 0;
    bool alive_ = false;
    std::deque<ULONGLONG> starts_;
};

class Client {
public:
    LgHeader* h = nullptr;
    RingW out{};
    RingR in{};
    uint32_t epoch = 0;              // +1 per OP_RESET posted
    uint32_t restartLimit = 24;      // launches per minute (own process)
    // counters (logged by the modules)
    uint32_t posted = 0, timeouts = 0, ringFull = 0, busy = 0, launches = 0, badTicks = 0, unhealthy = 0;
    uint32_t badRecs = 0, nameSkips = 0;   // NAMES_V2: malformed response records dropped, names skipped (already in use)
    // logic-64 11/12: last Recover() of an own worker: pid, hung (alive, beat stale -> terminated, exit code 9) or dead (exit code =
    // its own, e.g. 0xC0000005), how long the beat had not moved
    uint32_t recoveries = 0; DWORD lastDeadPid = 0, lastExitCode = 0; bool lastHung = false; double lastStaleMs = 0;
    double maxWaitUs = 0, sumWaitUs = 0;
    uint32_t waits = 0;
    // V3
    double waitSpinUs = 150;         // WaitDone / WaitProgress: spin this long before sleeping on evResp
    double sleepMinUs = 1000;        // sleep only while at least this much budget is left (and the worker signals)
    double hangMs = 200;             // a pending tick whose worker beat did not move this long = hung worker
    uint32_t sleepsDone = 0, reqSignals = 0, reqSkipped = 0;
    // BREAKER (logic-64 11/12, CHUA THU in game): user 13:39-13:46 lag spiral - a channel whose worker answers late makes
    // the game wait the whole budget AND run the exe path. Over a `breakerMs` window, when more than half of the ticks got
    // no answer in time (WaitDone timeout or previous tick still busy), BeginTick returns false for the next `breakerMs`
    // (caller computes locally at once, nothing posted, the worker goes idle); then the channel is tried again.
    bool breaker = LG_CLIENT_BREAKER;
    double breakerMs = 2000;
    uint32_t breakerTrips = 0, breakerSkips = 0;
    // S5: the module this client talks to (a name of logic64\win\lg_mods.inc); null = never served by BSP.exe
    const char* module = nullptr;
    uint32_t hostMoves = 0;          // 1 = BSP.exe's thread was lost, bsp_logic64.exe took over
    bool Hosted() const { return slot_ != nullptr; }

    bool Create(uint32_t reqBytes, uint32_t respBytes, const char* exe, unsigned spinUs = 0, bool belowNormal = false) {
        exe_ = exe ? exe : ""; spin_ = spinUs; below_ = belowNormal;
        if (module && StartHosted(reqBytes, respBytes)) return true;
        if (!CreateChannel(reqBytes, respBytes)) return false;
        if (!own_.Init()) return false;
#ifdef LG_CAPTURE
        cap_.Open();
#endif
        return exe_.empty() ? true : Start(true);
    }
    // x64_s2s3_1312 (S4, CHUA THU in game): as Create(), but does not wait for the new worker: BeginTick() is false until it is
    // ready, as after a relaunch. Used by au64_proxy.h only (BSP.exe's mixer went away in the middle of the game).
    bool CreateNoWait(uint32_t reqBytes, uint32_t respBytes, const char* exe, unsigned spinUs) {
        if (!CreateChannel(reqBytes, respBytes) || !own_.Init()) return false;
        exe_ = exe; spin_ = spinUs;
        return Start(false);
    }
    // V3: mapping + events only (a Hub launches the shared worker)
    bool CreateChannel(uint32_t reqBytes, uint32_t respBytes) {
        if (reqBytes < 64 || respBytes < 64 || (reqBytes & (reqBytes - 1)) || (respBytes & (respBytes - 1))) return false;
        QueryPerformanceFrequency(&freq_);
        static unsigned serial;
        const uint32_t total = kHeaderBytes + reqBytes + respBytes;
        // NAMES_V2: a name whose mapping or events already exist belongs to another client (another module): never share it
        map_ = nullptr;
        for (int k = 0; k < 256 && !map_; ++k) {
            char buf[80];
            std::snprintf(buf, sizeof buf, LG_CLIENT_PREFIX "%lu_%u", GetCurrentProcessId(), ++serial);
            SetLastError(0);   // ERROR_ALREADY_EXISTS must come from this call
            HANDLE m = CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, total, buf);
            bool taken = !m || GetLastError() == ERROR_ALREADY_EXISTS;
            HANDLE e[3] = {};
            static const char* const suf[3] = {"q", "r", "s"};
            for (int i = 0; i < 3 && !taken; ++i) {
                SetLastError(0);
                e[i] = CreateEventA(nullptr, FALSE, i == 2 ? TRUE : FALSE, (std::string(buf) + suf[i]).c_str());
                taken = !e[i] || GetLastError() == ERROR_ALREADY_EXISTS;
            }
            if (taken) {
                for (HANDLE x : e) if (x) CloseHandle(x);
                if (m) CloseHandle(m);
                ++nameSkips;
                continue;
            }
            name_ = buf; map_ = m; evReq_ = e[0]; evResp_ = e[1]; evStop_ = e[2];
        }
        if (!map_ || !evReq_ || !evResp_ || !evStop_) return false;
        void* base = MapViewOfFile(map_, FILE_MAP_ALL_ACCESS, 0, 0, total);
        if (!base) return false;
        std::memset(base, 0, total);
        h = static_cast<LgHeader*>(base);
        h->magic = kMagic; h->version = kVersion; h->headerBytes = kHeaderBytes; h->reqBytes = reqBytes; h->respBytes = respBytes;
        h->gamePid = GetCurrentProcessId();
        uint8_t* p = reinterpret_cast<uint8_t*>(h + 1);
        out = RingW{p, reqBytes, &h->reqWrite, &h->reqRead};
        in = RingR{p + reqBytes, respBytes, &h->respWrite, &h->respRead};
        return true;
    }
    // V3: this channel is served by a process somebody else launches; relaunch(ctx) is asked when it is dead / hung
    void BindShared(WorkerProc* p, void (*relaunch)(void*), void* ctx) { proc_ = p; relaunch_ = relaunch; relaunchCtx_ = ctx; }
    bool Shared() const { return proc_ != &own_; }
    // "<mapping> <req> <resp> <stop>" for the worker command line
    std::string Names() const { return name_ + " " + name_ + "q " + name_ + "r " + name_ + "s"; }
    // before (re)launching the worker that serves this channel: no worker attached, we own both positions
    void PrepareLaunch() {
        h->stop = 0; h->workerReady = 0; h->clientWaiting = 0; h->workerSpinning = 0;
        h->reqRead = h->reqWrite; h->respRead = h->respWrite;
        h->tickPosted = h->tickDone = 0;
        out.Abort(); out.failed = false;
        reset_ = true;
        opened_ = false;
        ResetEvent(evStop_);
        ResetEvent(evResp_);
    }
    void SignalStop() {
        if (!h) return;
        h->stop = 1;
        SetEvent(evStop_); SetEvent(evReq_);
    }
    ~Client() {
        if (slot_ || !Shared()) Stop();
        if (hostProc_.proc) { CloseHandle(hostProc_.proc); hostProc_.proc = nullptr; }   // BSP.exe: only the handle, never the process
    }

    bool Start(bool waitReady) {
#if defined(_M_IX86) && defined(BSP_HITCH)
        HITCH_SCOPE(K_SPAWN);   // opt_hitches D1: worker launch time on the calling thread
#endif
        if (!Stop()) return false;   // old worker still exiting: no PrepareLaunch over a ring it may still write
        own_.restartLimit = restartLimit;
        if (!own_.CanLaunch()) return false;
        PrepareLaunch();
        std::string cmd = "\"" + exe_ + "\" " + std::to_string(h->gamePid) + " " + name_ + " " + name_ + "q " + name_ + "r --spin " +
                          std::to_string(spin_) + " --below " + (below_ ? "1 " : "0 ") + name_ + "s";
        if (!own_.Launch(exe_, cmd)) return false;
        ++launches;
        if (!waitReady) return true;
        const ULONGLONG now = GetTickCount64();
        while (!LoadAcq(h->workerReady) && own_.AliveNow() && GetTickCount64() - now < 5000) WaitForSingleObject(own_.proc, 1);
        return Attached();
    }
    // true = no own worker process left (or shared: the hub stops it)
    bool Stop() {
        if (slot_) {   // S5: the thread of BSP.exe ends; this client would go on with bsp_logic64.exe (Healthy() false -> Recover)
            opened_ = false;
            SignalStop();
            GiveUpSlot(0, 0);
            for (int i = 0; i < 50 && slot_->state == kSlotServing; ++i) Sleep(2);
            return true;
        }
        if (Shared()) return true;   // the hub stops the shared worker
        opened_ = false;
        if (!own_.proc) return true;
        if (!own_.exiting) SignalStop();
        return own_.Kill(100);
    }
    // worker alive, attached and its heartbeat moved within hangMs (an idle worker blocks: beat stops, that is fine)
    bool Healthy() {
        if (HostGone()) return false;
        if (!opened_ && !Attached()) return false;
        if (!proc_->Alive() || h->version != kVersion) return false;
        const ULONGLONG now = GetTickCount64();
        if (h->workerBeat != beat_ || LoadAcq(h->tickDone) == h->tickPosted) { beat_ = h->workerBeat; beatAt_ = now; }
        return double(now - beatAt_) <= hangMs;
    }
    // called when not Healthy(): wait for a starting worker, kill a hung one, relaunch a dead one (no waiting here)
    void Recover() {
        if (Shared()) { if (relaunch_) relaunch_(relaunchCtx_); return; }
        if (own_.proc) {
            const bool alive = own_.AliveNow();
            if (alive && own_.starting && GetTickCount64() - own_.startedAt < 5000) return;
            // logic-64 12/12: a worker already terminated by an earlier Recover() but not gone yet: wait (bounded, short)
            // again, relaunch only once it has exited; its stats were taken the first time
            if (own_.exiting) { if (own_.Kill(0, 20)) Start(false); return; }
            // logic-64 11/12 (audio64 restart on LG): why the worker went away, for the module's log
            lastDeadPid = GetProcessId(own_.proc);
            lastStaleMs = double(GetTickCount64() - beatAt_);
            lastHung = alive;
            if (alive) { TerminateProcess(own_.proc, 9); own_.exiting = true; WaitForSingleObject(own_.proc, 100); }
            DWORD c = 0;
            if (GetExitCodeProcess(own_.proc, &c)) lastExitCode = c;
            ++recoveries;
        }
        if (!exe_.empty()) Start(false);
    }
    void RequestReset() { reset_ = true; }

    // ---- one tick
    bool BeginTick(uint32_t t, double gameTime) {
        out.Abort(); out.failed = false; tick_ = t;
        if (breaker && g_brEnable && brOpenUntil_ && GetTickCount64() < brOpenUntil_) { ++breakerSkips; _InterlockedIncrement(&g_brSkips); return false; }
        if (!Healthy()) { ++unhealthy; Recover(); return false; }
        if (h->tickPosted != LoadAcq(h->tickDone)) { ++busy; BrNote(false); return false; }
        if (reset_) {
            if (!out.Reserve(OP_RESET, 0, t, 0)) { ++ringFull; return false; }
            ++epoch;
        }
        LgRec* r = out.Reserve(OP_TICK_BEGIN, sizeof(TickRec), t, 0);
        if (!r) { ++ringFull; return false; }
        *Payload<TickRec>(r) = TickRec{gameTime, t, 0};
        if (!usesWait_) BrNote(true);   // async channel (no WaitDone): a posted tick counts as answered, `busy` as not
        return true;
    }
    // copy `count` items of `bytes` total; nullptr = ring full (EndTick will fail, nothing of this tick is sent)
    LgRec* Post(uint16_t op, const void* data, uint32_t bytes, uint32_t count) {
        LgRec* r = out.Reserve(op, bytes, tick_, count);
        if (r && bytes) std::memcpy(r + 1, data, bytes);
        return r;
    }
    // V3 (hub): the record's tick is a per-request tag, flags e.g. LGF_ACK
    LgRec* PostTagged(uint16_t op, const void* data, uint32_t bytes, uint32_t count, uint32_t tag, uint16_t flags) {
        LgRec* r = out.Reserve(op, bytes, tag, count);
        if (!r) return nullptr;
        r->flags = flags;
        if (bytes) std::memcpy(r + 1, data, bytes);
        return r;
    }
    bool EndTick() {
        if (out.failed || !out.Reserve(OP_TICK_END, 0, tick_, 0)) { out.Abort(); reset_ = true; ++ringFull; return false; }
        reset_ = false;
        StoreRel(h->tickPosted, tick_);
#ifdef LG_CAPTURE
        cap_.Requests(out);
#endif
        out.Publish();
        FullFence();   // reqWrite stored; workerSpinning read (Dekker with the worker's spin exit)
        if (!LoadAcq(h->workerSpinning)) { SetEvent(evReq_); ++reqSignals; } else ++reqSkipped;
        ++posted;
        return true;
    }
    // sync: until the worker finished tick `t` or `budgetUs` passed
    bool WaitDone(uint32_t t, double budgetUs) {
        LARGE_INTEGER t0;
        QueryPerformanceCounter(&t0);
        const bool ok = WaitCore(t, false, 0, t0, budgetUs);
        LARGE_INTEGER t1;
        QueryPerformanceCounter(&t1);
        const double us = Us(t0, t1);
        sumWaitUs += us; ++waits;
        if (us > maxWaitUs) maxWaitUs = us;
        if (!ok) ++timeouts;
        usesWait_ = true; BrNote(ok);
        return ok;
    }
    bool BreakerOpen() const { return breaker && brOpenUntil_ && GetTickCount64() < brOpenUntil_; }
    // A committed multi-trip session (LUASYS64 RESUME, 11/12): its game-side work already happened, so giving up after
    // the budget loses that tick. Keep waiting while the worker process lives, up to capUs. Not counted in timeouts or
    // the breaker (the WaitDone that ran out before it already was).
    uint32_t lateWaits = 0, lateOk = 0;
    double lateMaxUs = 0, lastLateUs = 0;
    bool WaitLate(uint32_t t, double capUs) {
        ++lateWaits;
        LARGE_INTEGER t0, c;
        QueryPerformanceCounter(&t0);
        for (;;) {
            QueryPerformanceCounter(&c);
            const bool ok = WaitCore(t, false, 0, c, 20000.0);
            QueryPerformanceCounter(&c);
            const double us = Us(t0, c);
            if (us > lateMaxUs) lateMaxUs = us;
            lastLateUs = us;
            if (ok) { ++lateOk; return true; }
            if (!proc_ || !proc_->AliveNow() || HostGone() || us >= capUs) return false;
        }
    }
    // V3 (hub): until tick `t` is done OR the response write position moved from `respW0`, or `budgetUs` from t0 passed
    bool WaitProgress(uint32_t t, uint32_t respW0, const LARGE_INTEGER& t0, double budgetUs) { return WaitCore(t, true, respW0, t0, budgetUs); }
    // every answer record -> fn(const LgRec*); OP_TICK_END records set TickOk(tick) (flags != 0: worker fault, tick lost)
    // NAMES_V2: bounded and checked (never trusts the other process: a zero / torn / foreign record used to spin forever)
    template <class F> void Drain(F&& fn) {
        if (!h) return;
        for (uint32_t n = 0; n <= in.bytes / uint32_t(sizeof(LgRec)) + 1; ++n) {
            const uint32_t r0 = *in.rpos, w = LoadAcq(*in.wpos);
            if (r0 == w) return;
            if (w - r0 > in.bytes) { DropResponses(); return; }   // positions that do not belong to this ring
            const uint32_t off = r0 & (in.bytes - 1), tail = in.bytes - off;
            if (tail < sizeof(LgRec)) { StoreRel(*in.rpos, r0 + tail); continue; }
            const LgRec* r = reinterpret_cast<const LgRec*>(in.data + off);
            const uint32_t sz = r->size;
            if (sz < sizeof(LgRec) || (sz & (kAlign - 1)) || sz > tail || sz > w - r0) { DropResponses(); return; }
            if (r->op == OP_WRAP) { StoreRel(*in.rpos, r0 + sz); continue; }
#ifdef LG_CAPTURE
            cap_.Item('A', r);
#endif
            if (r->op == OP_TICK_END) {
                lastEnd_ = r->tick; lastEndOk_ = r->flags == 0;
                if (!lastEndOk_) { ++badTicks; reset_ = true; }
            } else fn(r);
            StoreRel(*in.rpos, r0 + sz);
        }
    }
    void DropResponses() { ++badRecs; reset_ = true; StoreRel(*in.rpos, LoadAcq(*in.wpos)); }
    bool TickOk(uint32_t t) const { return lastEnd_ == t && lastEndOk_; }
    uint32_t LastEnd() const { return lastEnd_; }
    bool Attached() {
        if (!opened_ && proc_->proc && LoadAcq(h->workerReady) && proc_->AliveNow()) {
            opened_ = true; proc_->starting = false; beat_ = h->workerBeat; beatAt_ = GetTickCount64();
        }
        return opened_;
    }
    double Us(const LARGE_INTEGER& a, const LARGE_INTEGER& b) const { return double(b.QuadPart - a.QuadPart) * 1e6 / double(freq_.QuadPart); }
    uint32_t WorkerPid() const { return h ? h->workerPid : 0; }
    uint32_t TickNow() const { return tick_; }
    // offline tests: BSP.exe suspends the thread that serves this ring
    void TestHangHost() {
        if (!slot_) return;
        slot_->testHang = 1; SetEvent(hostReq_);
        for (int i = 0; i < 500 && slot_->testHang != 2; ++i) Sleep(2);
    }
#ifdef LG_CAPTURE
    Capture cap_;
#endif

private:
    bool Cond(uint32_t t, bool progress, uint32_t respW0) const {
        return LoadAcq(h->tickDone) == t || (progress && LoadAcq(h->respWrite) != respW0);
    }
    bool WaitCore(uint32_t t, bool progress, uint32_t respW0, const LARGE_INTEGER& t0, double budgetUs) {
        LARGE_INTEGER t1;
        bool ok = Cond(t, progress, respW0);
        double spinUntil = waitSpinUs < budgetUs ? waitSpinUs : budgetUs;
        for (;;) {
            if (ok) return true;
            for (int i = 0; i < 32 && !ok; ++i) { _mm_pause(); ok = Cond(t, progress, respW0); }
            if (ok) return true;
            QueryPerformanceCounter(&t1);
            const double el = Us(t0, t1);
            if (el >= budgetUs) return false;
            if (HostGone()) return Cond(t, progress, respW0);   // S5: nobody will answer any more
            if (el < spinUntil) continue;
            double left = budgetUs - el;
            if (!(h->workerFlags & kWfSignalResp) || left < sleepMinUs) { spinUntil = budgetUs; continue; }   // v2 worker / short budget: spin on
            // sleep on evResp: clientWaiting = 1, fence, re-check (Dekker with the worker's NotifyResp)
            StoreRel(h->clientWaiting, 1);
            FullFence();
            ok = Cond(t, progress, respW0);
            if (!ok) {
                ++sleepsDone;
                if (slot_ && left > 50000.0) left = 50000.0;   // S5: look at the slot again (an ended thread signals nothing)
                HANDLE tm = Timer();
                if (tm) {
                    LARGE_INTEGER due;
                    due.QuadPart = -LONGLONG(left * 10.0);   // relative, 100 ns units
                    SetWaitableTimer(tm, &due, 0, nullptr, nullptr, FALSE);
                    HANDLE hs[2] = {evResp_, tm};
                    WaitForMultipleObjects(2, hs, FALSE, DWORD(left / 1000.0) + 2);
                } else {
                    const DWORD ms = DWORD((left - 500.0) / 1000.0);   // coarse timer: wake before the budget, spin the rest
                    if (ms >= 1 && left >= 20000.0) WaitForSingleObject(evResp_, ms);
                    else spinUntil = budgetUs;
                }
                ok = Cond(t, progress, respW0);
            }
            StoreRel(h->clientWaiting, 0);
        }
    }
    // high-resolution waitable timer per thread (POD thread_local: no TLS constructor in the DLL); null = not available
    static HANDLE Timer() {
        static thread_local HANDLE t_timer;
        static thread_local int t_tried;
        if (!t_tried) {
            t_tried = 1;
            t_timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
        }
        return t_timer;
    }

    HANDLE map_ = nullptr, evReq_ = nullptr, evResp_ = nullptr, evStop_ = nullptr;
    // ---- S5: served by BSP.exe
    HostLink* link_ = nullptr;
    HostSlot* slot_ = nullptr;       // our slot while BSP.exe serves this client
    HANDLE hostReq_ = nullptr;
    WorkerProc hostProc_;            // proc = BSP.exe, SYNCHRONIZE only; never launched or ended from here
    bool HostGone() const { return slot_ && slot_->state != kSlotServing; }
    void GiveUpSlot(uint32_t why, uint32_t staleMs) {
        slot_->why = why; slot_->staleMs = staleMs;
        InterlockedExchange(reinterpret_cast<volatile long*>(&slot_->abandon), 1);
        SetEvent(hostReq_);
    }
    bool OpenHost() {
        char b[64];
        const DWORD n = GetEnvironmentVariableA(kHostEnv, b, sizeof b);
        if (!n || n >= sizeof b) return false;
        const uint32_t server = uint32_t(std::strtoul(b, nullptr, 10));
        HostLinkName(b, server);
        HANDLE m = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, b);
        if (!m) return false;
        link_ = static_cast<HostLink*>(MapViewOfFile(m, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(HostLink)));
        CloseHandle(m);
        HostEventName(b, server);
        hostReq_ = OpenEventA(EVENT_MODIFY_STATE, FALSE, b);
        hostProc_.proc = OpenProcess(SYNCHRONIZE, FALSE, server);
        // a program started by the game inherits the variable: only the game itself may ask
        return link_ && hostReq_ && hostProc_.proc && link_->magic == kHostMagic && link_->version == kHostVersion && link_->bytes == sizeof(HostLink) &&
               link_->workerPid == GetCurrentProcessId() && link_->open && hostProc_.AliveNow();
    }
    // false = not served: Create() goes on with a new ring and bsp_logic64.exe
    bool StartHosted(uint32_t reqBytes, uint32_t respBytes) {
        if (std::strlen(module) >= sizeof(HostSlot::module) || !OpenHost()) return false;
        HostSlot* s = nullptr;
        for (uint32_t i = 0; i < kHostSlots && !s; ++i)
            if (InterlockedCompareExchange(&link_->slot[i].state, kSlotClaimed, kSlotFree) == kSlotFree) s = &link_->slot[i];
        if (!s || !CreateChannel(reqBytes, respBytes)) return false;
        PrepareLaunch();
        std::snprintf(s->module, sizeof s->module, "%s", module);
        std::snprintf(s->mapName, sizeof s->mapName, "%s", name_.c_str());
        s->spinUs = spin_; s->belowNormal = below_;
        slot_ = s;
        proc_ = &hostProc_; relaunch_ = &HostLost; relaunchCtx_ = this;
        InterlockedExchange(&s->state, kSlotAsked);
        SetEvent(hostReq_);
        const ULONGLONG t0 = GetTickCount64();
        while (s->state == kSlotAsked && GetTickCount64() - t0 < 2000 && hostProc_.AliveNow()) Sleep(1);
        while (s->state == kSlotServing && !Attached() && GetTickCount64() - t0 < 5000) Sleep(1);
        if (opened_ && !HostGone()) { ++launches; return true; }
        if (s->state == kSlotAsked || s->state == kSlotServing) GiveUpSlot(kGiveUpLate, uint32_t(GetTickCount64() - t0));
        slot_ = nullptr; opened_ = false;
        proc_ = &own_; relaunch_ = nullptr; relaunchCtx_ = nullptr;
        return false;
    }
    static void HostLost(void* p) { static_cast<Client*>(p)->MoveToExe(); }
    // The thread of BSP.exe ended or hangs: its ring is left alone (it stays mapped: the module may still read an answer in it)
    void MoveToExe() {
        if (!slot_) return;
        const bool ended = HostGone();
        lastHung = !ended; lastStaleMs = ended ? 0 : double(GetTickCount64() - beatAt_);
        SignalStop();
        GiveUpSlot(ended ? kGiveUpEnded : kGiveUpHung, uint32_t(lastStaleMs));
        slot_ = nullptr; opened_ = false;
        proc_ = &own_; relaunch_ = nullptr; relaunchCtx_ = nullptr;
        ++hostMoves; ++recoveries;
        const uint32_t req = h->reqBytes, resp = h->respBytes;
        if (!CreateChannel(req, resp) || !own_.Init()) { exe_.clear(); return; }   // no ring: Healthy() stays false, the game computes itself
        PrepareLaunch();
        Start(false);
    }

    WorkerProc own_;
    WorkerProc* proc_ = &own_;
    void (*relaunch_)(void*) = nullptr;
    uint32_t brOk_ = 0, brMiss_ = 0;
    bool usesWait_ = false;
    ULONGLONG brWin_ = 0, brOpenUntil_ = 0;
    void BrNote(bool ok) {   // BREAKER: one answered / unanswered tick
        if (!breaker || !g_brEnable) return;
        ok ? ++brOk_ : ++brMiss_;
        const ULONGLONG now = GetTickCount64();
        if (!brWin_) brWin_ = now;
        if (double(now - brWin_) < breakerMs) return;
        const uint32_t n = brOk_ + brMiss_;
        if (n >= 16 && brMiss_ * 2 > n) { brOpenUntil_ = now + ULONGLONG(breakerMs); ++breakerTrips; _InterlockedIncrement(&g_brTrips); }
        brOk_ = brMiss_ = 0; brWin_ = now;
    }
    void* relaunchCtx_ = nullptr;
    std::string name_, exe_;
    unsigned spin_ = 0;
    bool below_ = false, opened_ = false, reset_ = true, lastEndOk_ = false;
    uint32_t tick_ = 0, beat_ = 0, lastEnd_ = 0;
    ULONGLONG beatAt_ = 0;
    LARGE_INTEGER freq_{};
};

}  // namespace lg
