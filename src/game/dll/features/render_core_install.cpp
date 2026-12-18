#include "../ultra.h"
#include "hook/game32.h"
#include "short_path.h"   // short_path_build_1312 (DX11 13/12, CHUA THU): sp::Configure / sp::LogStats
#include <cstdlib>
#include <cstring>

namespace ultra::rendercore {
bool g_fpBindHooked = false;   // parallel_frame_1312 frame_packet: Bind 0xB44750 entry installed (set by Install below)
namespace {
enum class SiteKind { Call, Vtable, Entry };
struct Site {
    uint32_t va;
    uint32_t callee;
    const void* target;
    uint8_t bytes[10];
    SiteKind kind = SiteKind::Call;
    unsigned length = 10;
    LONG original = 0;
    bool installed = false;
};
Site sites[] = {
#include "rc_hooks.inc"
    {} // Supports an empty generated inventory.
};
// simcost_1412 DRAFT_2 (CHUA THU): [render_core] bell=1 -> WorkerMain (vtable slot 3 +0xC, BE2EA0; thread entry BE2BA0 calls it) = bsp_dispatch::workerMain.
// The same two vtables whose slot 2 (Dispatch) rc_hooks.inc swaps. bell=0 (default): not installed, today's behaviour.
Site bellSites[] = {
    {0x00CE7560, 0x00BE2EA0, reinterpret_cast<const void*>(&bsp_dispatch::workerMain), {}, SiteKind::Vtable},
    {0x00D6865C, 0x00BE2EA0, reinterpret_cast<const void*>(&bsp_dispatch::workerMain), {}, SiteKind::Vtable},
};

void Report(CompStats& stats) {
    stats.calls = static_cast<unsigned>(InterlockedCompareExchange(&dispatchCalls, 0, 0));
    const unsigned applied = static_cast<unsigned>(InterlockedCompareExchange(&applyCalls, 0, 0));
    const unsigned bound = static_cast<unsigned>(InterlockedCompareExchange(&bindCalls, 0, 0));
    const unsigned frames = static_cast<unsigned>(InterlockedCompareExchange(&runFrameCalls, 0, 0));
    stats.calls += applied + bound + frames;
    const bsp_dispatch::Stats& d = bsp_dispatch::stats;
    Log("rendercore job lists: %ld lists, %ld entries, %ld worked off directly (inline_jobs=%ld) | lists by size 0:%ld 1:%ld 2-4:%ld 5-16:%ld 17-64:%ld more:%ld | million cycles direct %llu, with helper threads %llu | wake_cap=%ld smart_wake=%ld helper wakes done %ld skipped %ld, resumes skipped %ld",
        d.lists, d.entries, d.direct, bsp_dispatch::inlineLimit, d.bySize[0], d.bySize[1], d.bySize[2], d.bySize[3], d.bySize[4], d.bySize[5], d.directTicks / 1000000, d.threadedTicks / 1000000,
        bsp_dispatch::wakeCap, bsp_dispatch::smartWake, bsp_dispatch::wakesDone, bsp_dispatch::wakesSkipped, bsp_dispatch::resumesSkipped);
    if (bsp_dispatch::smartWake == 2) Log("BSPCHECK smart_wake_bad=%ld", bsp_dispatch::smartBad);   // must be 0
    if (bsp_dispatch::bell) {   // simcost_1412 DRAFT_2: start bells rung / skipped (helper awake) on the game thread, done waits, fallbacks
        const bsp_dispatch::BellStats& b = bsp_dispatch::bellStats;
        Log("rendercore bell: start signals done %ld skipped %ld, exe protocol %ld | done waits spin %ld sleep %ld | helpers in bell loop %ld left %ld | fallbacks %ld%s%s (bell_spin_us=%.0f bell_wait_us=%.0f, CHUA THU)",
            b.rung, b.skipped, b.exeProtocol, b.mainSpinHits, b.mainSleeps, b.helpersIn, b.helpersOut, b.fallbacks,
            b.fallbackWhy ? ", last: " : "", b.fallbackWhy ? b.fallbackWhy : "", bsp_dispatch::bellSpinUs, bsp_dispatch::bellWaitUs);
    }
    if (bsp_dispatch::oneWake) {   // simcost_1412 DRAFT_4: SetEvents on the game thread per list / per step, tree wakes by helpers, spins
        const bsp_dispatch::OneWakeStats& o = bsp_dispatch::oneStats;
        const double lists = o.lists ? static_cast<double>(o.lists) : 1.0, steps = o.steps ? static_cast<double>(o.steps) : 1.0;
        Log("rendercore one_wake: lists %ld (mixed %ld, exe protocol %ld) | game thread SetEvents %ld = %.3f per list, in steps %ld lists %ld SetEvents = %.2f per step (%ld steps) | tree SetEvents by helpers %ld | helper spin hits idle %ld step %ld, helper sleeps %ld | done waits spin %ld sleep %ld | priority lowered %ld | claim lists %ld (no helper inside at close %ld), helper work() runs %ld, late wakes skipped %ld | step_spinners=%ld step_spin_us=%.0f bell_spin_us=%.0f bell_wait_us=%.0f fallbacks %ld%s%s (CHUA THU)",
            o.lists, o.mixed, bsp_dispatch::bellStats.exeProtocol, o.mainRings, o.mainRings / lists, o.stepLists, o.stepMainRings, o.stepMainRings / steps, o.steps,
            o.treeRings, o.idleSpinHits, o.stepSpinHits, o.helperSleeps, o.mainSpinHits, o.mainSleeps, o.prioLowered, o.claimLists, o.claimFree, o.helperWorked, o.lateSkips,
            bsp_dispatch::stepSpinners, bsp_dispatch::stepSpinUs, bsp_dispatch::bellSpinUs, bsp_dispatch::bellWaitUs, bsp_dispatch::bellStats.fallbacks,
            bsp_dispatch::bellStats.fallbackWhy ? ", last: " : "", bsp_dispatch::bellStats.fallbackWhy ? bsp_dispatch::bellStats.fallbackWhy : "");
    }
    bsp_dispatch::accountReport(&Log);   // simcost_1412 DRAFT_6 job_account (nothing when 0)
    Log("BSPCHECK rcport_runframe_calls=%u", frames);
    Log("BSPCHECK rcport_bind_calls=%u", bound);
    Log("BSPCHECK rcport_apply_calls=%u", applied);
    Log("BSPCHECK rcport_calls=%lld rcport_used=%u", stats.calls, unsigned(stats.calls != 0));
}
bool listed(const char* list, uint32_t va) {
    while (*list) {
        list += strspn(list, " ,\t");
        const size_t n = strcspn(list, " ,\t");
        if (!n) break;
        char* end;
        const unsigned long value = strtoul(list, &end, 16);
        if (end == list + n && value == va) return true;
        list += n;
    }
    return false;
}
// short_path_build_1312 (DX11 13/12, CHUA THU in game): [render_core] short_path=0|1|2, short_groups=shadow,reflect,drsh,scne,
// short_check_frames=N, short_ab=N, short_special=0|1 (missing key = 0 = today). Only when the Bind entry 0xB44750 is really hooked; the
// recorder (r4shadow, sp::g_recorder) comes later with the device, until then every draw goes the old way.
void ShortPathExit() { sp::LogStats(true); }
void ConfigureShortPath(bool bindHooked) {
    const int mode = IniInt("render_core", "short_path", 0);
    char list[256] = {};
    IniString("render_core", "short_groups", "", list, sizeof list);
    unsigned groups = 0;
    static const char* const kGroup[4] = {"shadow", "reflect", "drsh", "scne"};   // bit 0..3 (sp::Settings::groups)
    for (const char* p = list; *p;) {
        p += strspn(p, " ,\t");
        const size_t n = strcspn(p, " ,\t");
        if (!n) break;
        int g = 0;
        while (g < 4 && !(strlen(kGroup[g]) == n && !_strnicmp(p, kGroup[g], n))) ++g;
        if (g < 4) groups |= 1u << g;
        else Log("short_path: [render_core] short_groups: unknown group '%.*s' ignored", static_cast<int>(n), p);
        p += n;
    }
    if (!bindHooked) {
        if (mode) Log("short_path: [render_core] short_path=%d but Bind 0xB44750 is not hooked: short path off", mode);
        return;
    }
    sp::Settings s{};
    s.mode = mode; s.groups = groups;
    s.checkFrames = IniInt("render_core", "short_check_frames", 0);
    s.ab = IniInt("render_core", "short_ab", 0);
    s.fastSpecial = IniInt("render_core", "short_special", 0);   // lead: mode-2 special pass fast too (default 0 = old way, TASK decision 3; checking mode predicts them anyway)
    s.log = &Log;
    sp::Configure(s);
    if (mode) AddFlush(&ShortPathExit);   // BSPCHECK short_path / short_check lines at exit (FlushReports)
}
bool Update(Site& site, uintptr_t base, bool restore) {
    const uintptr_t at = base + (site.va - 0x400000);
    auto* call = reinterpret_cast<uint8_t*>(at);
    const uintptr_t callee = base + (site.callee - 0x400000);
    if (site.kind == SiteKind::Entry) {
        // ApplyState addresses engine globals by their preferred image VA.
        if (base != 0x400000) {
            Log("rendercore %08X: unsupported image base", site.va);
            return false;
        }
        if (!restore) {
            volatile long* counter = nullptr;
            if (site.target == reinterpret_cast<const void*>(&Apply)) counter = &applyCalls;
            if (site.target == reinterpret_cast<const void*>(&Bind)) counter = &bindCalls;
            if (site.target == reinterpret_cast<const void*>(&Frame)) counter = &runFrameCalls;
            site.installed = HookJmpCounted("rendercore entry", at, site.bytes, site.length, site.target, counter);
            return site.installed;
        }
        uint8_t expected[sizeof site.bytes];
        memset(expected, 0x90, site.length);
        expected[0] = 0xE9;
        const uint32_t disp = reinterpret_cast<uintptr_t>(site.target) - (at + 5);
        memcpy(expected + 1, &disp, sizeof disp);
        if (memcmp(call, expected, site.length)) {
            Log("rendercore %08X: entry changed, skipping restore", site.va);
            return false;
        }
        DWORD old, ignored;
        if (!VirtualProtect(call, site.length, PAGE_EXECUTE_READWRITE, &old)) return false;
        memcpy(call, site.bytes, site.length);
        VirtualProtect(call, site.length, old, &ignored);
        FlushInstructionCache(GetCurrentProcess(), call, site.length);
        site.installed = false;
        return true;
    }
    if (site.kind == SiteKind::Vtable) {
        auto* slot = reinterpret_cast<LONG*>(at);
        const LONG thunk = reinterpret_cast<LONG>(site.target);
        const LONG expected = restore ? thunk : static_cast<LONG>(callee);
        const LONG desired = restore ? site.original : thunk;
        if (*static_cast<volatile LONG*>(slot) != expected) {
            Log("rendercore %08X: slot changed, skipping %s", site.va, restore ? "restore" : "install");
            return false;
        }
        DWORD old, ignored;
        if (!VirtualProtect(slot, sizeof *slot, PAGE_READWRITE, &old)) {
            Log("rendercore %08X: VirtualProtect failed (%lu)", site.va, GetLastError());
            return false;
        }
        const LONG previous = InterlockedCompareExchange(slot, desired, expected);
        if (!VirtualProtect(slot, sizeof *slot, old, &ignored))
            Log("rendercore %08X: protection restore failed (%lu)", site.va, GetLastError());
        if (previous != expected) {
            Log("rendercore %08X: slot changed during swap", site.va);
            return false;
        }
        if (!restore) site.original = previous;
        site.installed = !restore;
        return true;
    }
    const uint32_t replacement = reinterpret_cast<uintptr_t>(site.target) - (at + 5);
    uint32_t original;
    memcpy(&original, site.bytes + 1, sizeof original);
    if (site.bytes[0] != 0xE8 || at + 5 + original != callee) {
        Log("rendercore %08X: invalid generated call guard", site.va);
        return false;
    }
    const uint32_t expected = restore ? replacement : original;
    const uint32_t desired = restore ? original : replacement;
    if (call[0] != 0xE8 || memcmp(call + 1, &expected, sizeof expected)) {
        Log("rendercore %08X: call changed, skipping %s", site.va, restore ? "restore" : "install");
        return false;
    }
    DWORD old;
    if (!VirtualProtect(call + 1, sizeof desired, PAGE_EXECUTE_READWRITE, &old)) {
        Log("rendercore %08X: VirtualProtect failed (%lu)", site.va, GetLastError());
        return false;
    }
    memcpy(call + 1, &desired, sizeof desired);
    DWORD ignored;
    if (!VirtualProtect(call + 1, sizeof desired, old, &ignored))
        Log("rendercore %08X: protection restore failed (%lu)", site.va, GetLastError());
    if (!FlushInstructionCache(GetCurrentProcess(), call, 5))
        Log("rendercore %08X: instruction cache flush failed (%lu)", site.va, GetLastError());
    site.installed = !restore;
    return true;
}
}

void Restore() {
    const auto base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    for (Site& site : sites)
        if (site.installed) Update(site, base, true);
    for (Site& site : bellSites)   // simcost_1412: running helpers stay in workerMain; only new threads would get the exe loop again
        if (site.installed) Update(site, base, true);
}

void Install() {
    if (!IniInt("render_core", "enabled", 0) || !IniInt("render_core", "replace", 0)) return;
    // o_port_entry_cost G2 (12/12, CHUA THU): [hook] lift_checks read once, before any HookJmp / vtable swap.
    // 1 = today's entries exactly (LOCK-ed counters, PcScope, Runtime callbacks); 0 (default) = fast entries.
    rc32_lift_checks = IniInt("hook", "lift_checks", 0) != 0 ? 1 : 0;
    rc32_pc_fold = IniInt("frame_cost", "pc_fold", 1) != 0 ? 1 : 0;   // frame_cost2_1312 PART_1 (render_core_game32.cpp InvokeLinear, CHUA THU)
    bsp_dispatch::inlineLimit = IniInt("render_core", "inline_jobs", 0);   // L 13/12, dispatch.h
    bsp_dispatch::wakeCap = IniInt("render_core", "wake_cap", 0);       // claude2 film_hot_items_1312, dispatch.h (CHUA THU)
    bsp_dispatch::smartWake = IniInt("render_core", "smart_wake", 0);   // claude3 modern_algos_1312, dispatch.h (CHUA THU)
    bsp_dispatch::wakeLatencyUs = IniFloat("render_core", "wake_latency_us", 15.0f);
    bsp_dispatch::bellSpinUs = IniFloat("render_core", "bell_spin_us", 30.0f);   // simcost_1412 DRAFT_2 (CHUA THU), dispatch.h
    bsp_dispatch::bellWaitUs = IniFloat("render_core", "bell_wait_us", 50.0f);
    const bool wantOne = IniInt("render_core", "one_wake", 0) != 0;   // simcost_1412 DRAFT_4 (CHUA THU), dispatch.h; wins over bell
    const bool wantBell = wantOne || IniInt("render_core", "bell", 0) != 0;
    const bool wantAccount = IniInt("render_core", "job_account", 0) != 0;   // simcost_1412 DRAFT_6 (CHUA THU), dispatch.h
    {
        const LONG cores = static_cast<LONG>(GetActiveProcessorCount(ALL_PROCESSOR_GROUPS));
        const LONG ini = IniInt("render_core", "step_spinners", -1);
        bsp_dispatch::stepSpinners = ini >= 0 ? ini : (cores > 6 ? 4 : cores > 2 ? cores - 2 : 0);   // DRAFT_5: was cores - 2 (16 spinners on LG next to host + workers)
        bsp_dispatch::oneWakeClaim = IniInt("render_core", "one_wake_claim", 0) != 0;   // DRAFT_5 (CHUA THU), dispatch.h
        bsp_dispatch::stepSpinUs = IniFloat("render_core", "step_spin_us", 2000.0f);
        bsp_dispatch::stepFlag = reinterpret_cast<const volatile unsigned char*>(static_cast<uintptr_t>(0xF876A1));   // exe .data (frame_clock.h, world_reader.cpp InFixedStep)
    }
    char only[2048], skip[2048];
    IniString("render_core", "only", "", only, sizeof only);
    IniString("render_core", "skip", "", skip, sizeof skip);
    const auto base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    dispatchGlobal = reinterpret_cast<volatile LONG*>(base + 0xC9DBE4);   // the counter Dispatch passes to run()
    const bool seh = IniInt("render_core", "seh", 0) != 0;
    unsigned installed = 0;
    for (Site& site : sites) {
        if (!site.va) break;
        if (site.callee == 0x737A50 && !seh) continue;
        if ((*only && !listed(only, site.va) && !listed(only, site.callee)) ||
            listed(skip, site.va) || listed(skip, site.callee)) continue;
        if (site.installed || Update(site, base, false)) ++installed;
    }
    if (wantBell || wantAccount) {   // both slots or none: a helper of either vtable must find the bell when run() uses it (run() checks per helper anyway)
        unsigned n = 0;
        for (Site& site : bellSites) if (Update(site, base, false)) ++n;
        if (n == 2) { if (wantOne) bsp_dispatch::oneWake = 1; else if (wantBell) bsp_dispatch::bell = 1; if (wantAccount) bsp_dispatch::jobAccount = 1; }
        else {
            for (Site& site : bellSites) if (site.installed) Update(site, base, true);
            Log("rendercore bell: WorkerMain slots not swapped (%u of 2, see above): bell off", n);
        }
        if (n == 2 && wantOne) Log("rendercore one_wake: ON (WorkerMain 0xBE2EA0 -> workerMain, step_spinners=%ld of %lu logical CPUs, step_spin_us=%.0f, CHUA THU)",
            bsp_dispatch::stepSpinners, GetActiveProcessorCount(ALL_PROCESSOR_GROUPS), bsp_dispatch::stepSpinUs);
        else if (n == 2 && wantBell) Log("rendercore bell: ON (WorkerMain 0xBE2EA0 -> workerMain, bell_spin_us=%.0f bell_wait_us=%.0f, CHUA THU)", bsp_dispatch::bellSpinUs, bsp_dispatch::bellWaitUs);
    }
    if (wantAccount) Log("rendercore job work: job_account %s (WorkerMain swapped: %s; helpers run %s, CHUA THU)", bsp_dispatch::jobAccount ? "ON" : "OFF",
        bsp_dispatch::jobAccount ? "yes" : "no", bsp_dispatch::oneWake ? "the one_wake loop" : bsp_dispatch::bell ? "the bell loop" : "a copy of the exe loop BE2EA0");
    bool bindHooked = false;
    for (const Site& site : sites) if (site.va == 0x00B44750 && site.kind == SiteKind::Entry && site.installed) bindHooked = true;
    ConfigureShortPath(bindHooked);   // short_path_build_1312
    g_fpBindHooked = bindHooked;      // parallel_frame_1312: frame_packet.cpp Install (main.cpp, right after this) reads it
    CompRegister("rendercore", installed ? "replace" : "off", &Report);
}
}
