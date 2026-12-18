// entry_driven.cpp - W1 "BSP.exe drives the frame" (worker32_1312, 13/12/2026), the DLL's side. CHUA THU in game.
// Also compiled into the 32-bit stand-in of the game (src\entry_x64\tests\dummy32), so the offline tests run this exact code.
//
// The exe's main loop (Win32Platform_RunLoop 0xBEC1A0, owned by b8 / platform_core / entry_driven_hook.cpp) calls Gate() instead of
// RunFrame when no window message is waiting and frames are on (common\driven_gate.h). Gate:
//   obey  : a new tickSeq from BSP.exe = run ONE frame, report it (frameStartQpc, frameEndQpc, doneSeq, _done event).
//           No new tick = MsgWaitForMultipleObjectsEx(_tick event + BSP.exe's process, QS_ALLINPUT): a window message returns to the
//           loop's PeekMessage at once (no starving), the wait time keeps counting from the last report.
//           drivenTimeoutMs (200) since the last report without a tick, or BSP.exe's process ended = run alone (fallback), this same call.
//   alone : one frame per call as the exe does. A fresh tick seen by a frame is answered (so BSP.exe keeps ticking); drivenResumeTicks
//           of them, each less than drivenTimeoutMs after the one before = obey again (hysteresis).
//   gone  : BSP.exe ended, quit command or stopRequest: alone for good.
// Commands (cmdSeq) are read on every call: quit = WM_CLOSE to the game's window (no window known: the loop's own quit flag
// [self+0x181]) and alone for good; load mission / extract frame answer kCmdNotImplemented.
// Cost per frame (tick already there): 4 QueryPerformanceCounter, a few loads / stores, SetEvent(_done): see work\driven\bench.md.
#include "entry_link.h"
#include "ultra.h"
#include "../../entry_x64/common/entry_ipc.h"
#include "../../entry_x64/common/driven_gate.h"
#include <cstdio>

namespace ultra::entry {
namespace {
using RunFrameFn = void(__fastcall*)(uintptr_t self, uintptr_t edx);   // the exe's thiscall RunFrame (vtable +0x20, no stack arguments)

struct Driven {
    bspe::EntryBlock* b = nullptr;
    HANDLE wait[2] = {};             // _tick event, BSP.exe's process (SYNCHRONIZE)
    DWORD nWait = 0;
    HANDLE done = nullptr;           // _done event
    uint64_t freq = 1, timeoutQpc = 0;
    uint32_t timeoutMs = bspe::kDrivenTimeoutMs, resumeNeed = 3;
    uint32_t mode = bspe::kDrivenNone;
    uint32_t lastSeq = 0;            // last tick taken
    uint64_t waitFrom = 0;           // QPC of the last report / mode switch: the silence counts from here (0 = first call)
    uint32_t resumeSeen = 0;         // alone: fresh ticks in a row
    uint64_t resumeLast = 0;
    uint32_t cmdSeen = 0;
    uint32_t events = 0;             // log lines written by the gate (limited)
} g;

inline uint64_t Qpc() { LARGE_INTEGER t; QueryPerformanceCounter(&t); return static_cast<uint64_t>(t.QuadPart); }
inline uint32_t Ms(uint64_t q) { return static_cast<uint32_t>(q * 1000 / g.freq); }
const char* WhyName(uint32_t w) {
    switch (w) {
    case bspe::kWhySilent: return "BSP.exe silent";
    case bspe::kWhyLauncherGone: return "BSP.exe ended";
    case bspe::kWhyQuit: return "quit command";
    case bspe::kWhyStop: return "stopRequest";
    case bspe::kWhyWaitFailed: return "wait failed";
    default: return "?";
    }
}
bool LogEvent() { ++g.events; return g.events <= 50 || g.events % 100 == 0; }   // rare events; a flapping link must not fill the log

void SetMode(uint32_t m) { g.mode = m; bspe::StoreRelease(&g.b->h.drivenState, m); }

void GoAlone(uint32_t why, uint64_t now) {
    bspe::EntryHeader& h = g.b->h;
    const bool forGood = why != bspe::kWhySilent;
    const uint32_t silent = g.waitFrom ? Ms(now - g.waitFrom) : 0;
    if (g.mode == bspe::kDrivenObey) {
        h.fallbacks = h.fallbacks + 1;
        h.fallbackWhy = why;
        h.fallbackSilenceMs = silent;
    }
    if (LogEvent()) Log("entry: driven: runs ALONE (%s, %u ms after the last report, fallback %u)%s", WhyName(why), silent, h.fallbacks, forGood ? " for good" : "");
    SetMode(forGood ? bspe::kDrivenGone : bspe::kDrivenAlone);
    g.resumeSeen = 0;
}

void Command(uintptr_t self) {
    bspe::EntryHeader& h = g.b->h;
    const uint32_t seq = bspe::LoadAcquire(&h.cmdSeq);
    if (seq == g.cmdSeen) return;
    g.cmdSeen = seq;
    const uint32_t c = h.cmd;
    uint32_t res = bspe::kCmdUnknown;
    if (c == bspe::kCmdQuit) {
        res = bspe::kCmdOk;
        const HWND w = static_cast<HWND>(bspe::U32ToHwnd(h.workerWindow));
        if (w && PostMessageA(w, WM_CLOSE, 0, 0)) Log("entry: driven: quit command: WM_CLOSE to the game window %p", static_cast<void*>(w));
        else { *reinterpret_cast<volatile uint8_t*>(self + 0x181) = 1; Log("entry: driven: quit command: no game window, the main loop's quit flag is set"); }
        if (g.mode != bspe::kDrivenGone) GoAlone(bspe::kWhyQuit, Qpc());
    } else if (c == bspe::kCmdLoadMission || c == bspe::kCmdExtractFrame) {
        res = bspe::kCmdNotImplemented;
        Log("entry: driven: command %u (%s) is not implemented yet", c, c == bspe::kCmdLoadMission ? "load mission" : "extract frame");
    } else Log("entry: driven: unknown command %u", c);
    h.cmdResult = res;
    h.cmdDone = c;
    bspe::StoreRelease(&h.cmdAck, seq);
    SetEvent(g.done);
}

// one frame; seq != 0 = report it as the answer to that tick
void Run(uintptr_t self, uint32_t seq, bool obey, uint64_t tIn, uint64_t waited) {
    bspe::EntryHeader& h = g.b->h;
    if (seq) g.lastSeq = seq;
    const uint64_t s = Qpc();
    reinterpret_cast<RunFrameFn>(*reinterpret_cast<const uintptr_t*>(*reinterpret_cast<const uintptr_t*>(self) + 0x20))(self, 0);
    const uint64_t e = Qpc();
    h.frameCount = h.frameCount + 1;
    if (obey) h.obeyedFrames = h.obeyedFrames + 1;
    if (seq) {
        h.frameStartQpc = s;
        h.frameEndQpc = e;
        bspe::StoreRelease(&h.doneSeq, seq);
        SetEvent(g.done);
        g.waitFrom = e;                                                 // BSP.exe's silence counts from this report
    }
    const uint64_t out = Qpc();
    h.gateQpc = h.gateQpc + (s - tIn - waited) + (out - e);
    if (waited) h.waitQpc = h.waitQpc + waited;
}

int __cdecl Gate(uint32_t selfArg) {
    const uintptr_t self = selfArg;
    const uint64_t tIn = Qpc();
    bspe::EntryHeader& h = g.b->h;
    h.gateCalls = h.gateCalls + 1;
    uint64_t waited = 0;
    while (g.mode == bspe::kDrivenObey) {
        if (bspe::LoadAcquire(&h.cmdSeq) != g.cmdSeen) { Command(self); continue; }
        if (h.stopRequest) { GoAlone(bspe::kWhyStop, Qpc()); break; }
        const uint32_t seq = bspe::LoadAcquire(&h.tickSeq);
        if (seq != g.lastSeq) { Run(self, seq, true, tIn, waited); return 1; }
        const uint64_t now = Qpc();
        if (!g.waitFrom) g.waitFrom = now;
        const uint64_t silent = now - g.waitFrom;
        if (silent >= g.timeoutQpc) { GoAlone(bspe::kWhySilent, now); break; }
        const DWORD ms = static_cast<DWORD>(((g.timeoutQpc - silent) * 1000 + g.freq - 1) / g.freq);
        const DWORD r = MsgWaitForMultipleObjectsEx(g.nWait, g.wait, ms, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        const uint64_t after = Qpc();
        waited += after - now;
        if (r == WAIT_OBJECT_0 || r == WAIT_TIMEOUT) continue;           // tick / command, or the deadline: look again
        if (r == WAIT_OBJECT_0 + 1 && g.nWait == 2) { GoAlone(bspe::kWhyLauncherGone, after); break; }
        if (r == WAIT_OBJECT_0 + g.nWait) {                              // a window message: back to PeekMessage, the silence keeps counting
            h.gateQpc = h.gateQpc + (Qpc() - tIn - waited);
            h.waitQpc = h.waitQpc + waited;
            return 1;
        }
        GoAlone(bspe::kWhyWaitFailed, after);
        break;
    }
    // alone (or gone): one frame now, as the exe would
    if (bspe::LoadAcquire(&h.cmdSeq) != g.cmdSeen) Command(self);
    uint32_t answer = 0;
    if (g.mode == bspe::kDrivenAlone) {
        if (h.stopRequest) GoAlone(bspe::kWhyStop, tIn);
        else if (WaitForSingleObject(g.wait[1], 0) == WAIT_OBJECT_0) GoAlone(bspe::kWhyLauncherGone, tIn);
        else {
            const uint32_t seq = bspe::LoadAcquire(&h.tickSeq);
            if (seq != g.lastSeq) {                                       // BSP.exe ticks again: answer it, count toward obeying
                if (g.resumeSeen && tIn - g.resumeLast > g.timeoutQpc) g.resumeSeen = 0;
                ++g.resumeSeen; g.resumeLast = tIn;
                answer = seq;
            }
        }
    }
    Run(self, answer, false, tIn, waited);
    if (answer && g.resumeNeed && g.resumeSeen >= g.resumeNeed && g.mode == bspe::kDrivenAlone) {
        h.resumes = h.resumes + 1;
        if (LogEvent()) Log("entry: driven: OBEYS again after %u fresh ticks (resume %u)", g.resumeSeen, h.resumes);
        g.resumeSeen = 0;
        SetMode(bspe::kDrivenObey);
    }
    return 1;
}
}  // namespace

bool DrivenOffered() { return Block() && Block()->h.drivenOffer == 1; }

void DrivenRefuse(const char* why) {
    if (!DrivenOffered()) return;
    bspe::StoreRelease(&Block()->h.drivenState, bspe::kDrivenRefused);
    Log("entry: driven: BSP.exe offers to drive the frame, REFUSED: %s - the game runs its frames on its own", why);
}

bool DrivenStart() {
    bspe::EntryBlock* b = Block();
    if (!b || b->h.drivenOffer != 1) return false;                          // not started by BSP.exe, or bsp_entry.ini driven=0
    if (bspe::g_drivenFrame) return true;
    if (!IniInt("entry", "driven", 1)) { DrivenRefuse("[entry] driven=0 in bsp_ultra.ini"); return false; }
    char name[96];
    bspe::TickEventName(name, sizeof name, b->h.launcherPid);
    HANDLE tick = OpenEventA(SYNCHRONIZE, FALSE, name);
    bspe::DoneEventName(name, sizeof name, b->h.launcherPid);
    HANDLE done = OpenEventA(EVENT_MODIFY_STATE, FALSE, name);
    HANDLE launcher = OpenProcess(SYNCHRONIZE, FALSE, b->h.launcherPid);
    if (!tick || !done || !launcher) {
        const DWORD e = GetLastError();
        if (tick) CloseHandle(tick);
        if (done) CloseHandle(done);
        if (launcher) CloseHandle(launcher);
        char t[96]; wsprintfA(t, "events / BSP.exe's process not opened (error %lu)", e);
        DrivenRefuse(t);
        return false;
    }
    g.b = b;
    g.wait[0] = tick; g.wait[1] = launcher; g.nWait = 2; g.done = done;
    LARGE_INTEGER f; QueryPerformanceFrequency(&f); g.freq = static_cast<uint64_t>(f.QuadPart);
    g.timeoutMs = b->h.drivenTimeoutMs ? b->h.drivenTimeoutMs : bspe::kDrivenTimeoutMs;
    g.timeoutQpc = g.freq * g.timeoutMs / 1000;
    g.resumeNeed = b->h.drivenResumeTicks;
    g.lastSeq = 0; g.cmdSeen = bspe::LoadAcquire(&b->h.cmdSeq);
    SetMode(bspe::kDrivenObey);
    bspe::g_drivenFrame = &Gate;
    Log("entry: driven: BSP.exe drives the frame: one frame per tick, alone after %u ms without one, obeys again after %u fresh ticks", g.timeoutMs, g.resumeNeed);
    return true;
}

bool DrivenActive() { return bspe::g_drivenFrame != nullptr; }

void DrivenSummary(char* buf, size_t n) {
    bspe::EntryBlock* b = Block();
    if (!b || !n) { if (n) buf[0] = 0; return; }
    const bspe::EntryHeader& h = b->h;
    LARGE_INTEGER f; QueryPerformanceFrequency(&f);
    const double fq = static_cast<double>(f.QuadPart);
    const uint32_t frames = h.frameCount;
    const double gateUs = frames ? static_cast<double>(h.gateQpc) * 1e6 / fq / frames : 0.0;
    const double waitUs = frames ? static_cast<double>(h.waitQpc) * 1e6 / fq / frames : 0.0;
    _snprintf_s(buf, n, _TRUNCATE, "driven_state=%u driven_frames=%u driven_obeyed=%u driven_alone=%u driven_fallbacks=%u driven_resumes=%u driven_last_why=%u "
                "driven_last_silence_ms=%u driven_gate_us=%.2f driven_wait_us=%.1f driven_gate_calls=%u", h.drivenState, frames, h.obeyedFrames,
                frames - h.obeyedFrames, h.fallbacks, h.resumes, h.fallbackWhy, h.fallbackSilenceMs, gateUs, waitUs, h.gateCalls);
}
}  // namespace ultra::entry
