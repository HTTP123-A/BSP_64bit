#pragma once
#include <windows.h>
#include <cstddef>
namespace bsp_dispatch {
struct Event { void** vtable; HANDLE handle; };
BOOL __fastcall setEvent(Event* event);
DWORD __fastcall waitEvent(Event* event);
BOOL __fastcall resetEvent(Event* event);
struct Entry { void* target; void* argument; };
// Entries immediately follow this header in one allocation.
struct Header {
    void* unknown0;
    HANDLE* handles;
    void* unknown8;      // DWORD[]: thread ids (lpThreadId of CreateThread, BE2D5E)
    void** signals;
    void** workers;
    volatile LONG count;
    volatile LONG active;
    LONG unknown1c;      // stop flag: BE2DCC StopWorkers sets it to 1, then dispatches threaded
    volatile LONG pending;
};
#if defined(_M_IX86)
static_assert(sizeof(Header) == 0x24 && offsetof(Header, pending) == 0x20);
#endif
// L 13/12, [render_core] inline_jobs=N: a job list with at most N entries is worked off by the calling thread alone. Harbour of ijn_1_pearl: the helper threads were
// 98 % idle (about 0.5 ms of work per frame), but waking them and waiting for them cost the main thread about 3 ms. 0 = as the game does it.
struct Stats { LONG lists, entries, direct; LONG bySize[6]; unsigned long long directTicks, threadedTicks; };   // sizes 0, 1, 2-4, 5-16, 17-64, more; plain adds
extern LONG inlineLimit; extern Stats stats;
// modern_algos_1312 (claude2 film_hot_items wake_cap + claude3 smart_wake, 13/12, CHUA THU in game).
// The exe makes one helper per logical CPU minus one (BE4800: 15 on the main PC) and wakes ALL of them for EVERY list, about 21 lists per frame: some
// 315 Reset + Signal + ResumeThread + Wait each, about 3.5 ms per frame on the main thread, although most lists hold a few microseconds of work.
// [render_core] wake_cap=1:   wake at most size-1 helpers (a further one can only find the list empty).
// [render_core] smart_wake=1: wake as many helpers as the list is worth: work W = entries x cost per entry of the same job object (measured on the calling
//   thread), cost of one wake (measured), and [render_core] wake_latency_us (default 15) until a woken helper starts; formula at bestHelpers.
//   Unknown job objects: all helpers, as the game does. Includes wake_cap, and leaves out system calls that do nothing: ResumeThread of a thread that
//   already runs, and Signal + Wait of "done" events in lists the exe runs on the calling thread alone (mode 0). smart_wake=2 = the same + a check of the
//   pool's idle state after every list (slow; counts smartBad). Never applied while the stop flag is set: StopWorkers must reach every helper.
// A helper that isn't woken keeps the event state it has between two lists (done = set, start = clear: exe BE2D5C / BE2F0E / BE2F68).
extern LONG wakeCap, smartWake; extern float wakeLatencyUs;
extern volatile LONG wakesSkipped, wakesDone, smartBad, resumesSkipped;   // plain adds (statistics only)
LONG bestHelpers(float work, float wakeTicks, float latencyTicks, LONG most);   // for the offline test
// simcost_1412 DRAFT_2 (CHUA THU): [render_core] bell=1. SIMPROF: NtSetEvent 11.4 % of slow-frame samples on the game thread; this pool is the biggest
// caller (about 150 helper wakes per frame = Reset(done) + SetEvent(start) + Wait(done) each). bell=1 swaps WorkerMain (vtable slot 3, BE2EA0) for
// workerMain below: a helper started in it spins [render_core] bell_spin_us (default 30) on its own "go" counter after each list, then publishes
// sleeping = 1 (full fence), checks go again and sleeps on an event of its own. The game thread bumps go (full fence) and rings that event only when
// the helper sleeps; "done" is a counter the game thread spins on for bell_wait_us (default 50), then sleeps with the same flag + recheck pattern.
// The exe's start / done events keep their idle state (start clear, done set), so StopWorkers and helpers still in the exe loop (started before the
// swap, or not yet started: they get the exe protocol) work as before. Same jobs, same threads; only fewer kernel calls. bell=0 = today.
extern LONG bell; extern float bellSpinUs, bellWaitUs;
struct BellStats { volatile LONG rung, skipped, exeProtocol, mainSpinHits, mainSleeps, helpersIn, helpersOut, fallbacks; const char* volatile fallbackWhy; };
extern BellStats bellStats;   // plain adds (statistics only)
// simcost_1412 DRAFT_4 (CHUA THU): [render_core] one_wake=1 (installs the same WorkerMain swap as bell). FLIGHT_3: NtSetEvent +5.5 ms per step frame,
// ~137 helper wakes per frame. One wake per list: the game thread publishes ONE ticket (sequence | helpers wanted | tree bit, one locked exchange) and
// rings at most helper 0 if it sleeps; every woken helper i first rings its sleeping children 2i+1, 2i+2 (a tree: the rest of the wakes leave the
// game thread). Done = one counter; the last helper rings the game thread only if it sleeps. Helpers wanted = min(chosen, entries - 1).
// Inside a fixed step (byte [F876A1] != 0) the first [render_core] step_spinners helpers (default -1 = logical CPUs - 2) keep spinning on the ticket
// after a list (at most step_spin_us, default 2000, per idle gap), so the waves of one step need no wake; outside the step only bell_spin_us.
// Helper priority is lowered to the game thread's if higher. Same entries, same exactly-once (shared pending counter), same order of lists.
// DRAFT_5 (CHUA THU): A110 flight with one_wake=1: step frames 40.9 ms (32.5 before), game thread 45 % in NtWaitForSingleObject of run(): it waited
// for EVERY wanted helper to wake through the tree and count, also the ones that found nothing left. [render_core] one_wake_claim=1: done = every entry
// claimed (the game thread's own work() ended) and no helper inside work(); a helper counts itself inside (full fence) and works only while the list is
// open, so one that wakes late skips and nobody waits for it. Entries still run exactly once (same pending counter); pending is 0 again when run() returns.
// Not for the stop list or lists with exe-protocol helpers (old done counter). step_spinners default now min(4, CPUs - 2).
extern LONG oneWake, oneWakeClaim, stepSpinners; extern float stepSpinUs; extern const volatile unsigned char* stepFlag;   // stepFlag: nullptr = never in step
struct OneWakeStats { volatile LONG lists, mixed, mainRings, treeRings, mainSpinHits, mainSleeps, helperSleeps, stepSpinHits, idleSpinHits, steps, stepLists, stepMainRings, prioLowered, claimLists, claimFree, helperWorked, lateSkips; };
extern OneWakeStats oneStats;   // plain adds except where noted (statistics only)
// simcost_1412 DRAFT_6 (CHUA THU): [render_core] job_account=1 (FLIGHT_4 wanted 2: how much work do the lists really hold?). Every work() call (game thread
// and helpers) adds its rdtsc span to the open list of its pool; run() then books per list: wall (run() start..end), work summed over all threads, the game
// thread's own part, threads that got >= 1 entry, helpers woken. Tables by list size, by job function (exe VA of vtable slot 0 of the job object; names via
// migrate\bsp_names.tsv) and inside fixed steps (byte [F876A1]). Swaps WorkerMain like bell (needed to see helper time); with bell=0 and one_wake=0 the
// helpers then run an exact copy of the exe loop BE2EA0 (wait start, reset start, stop flag, work, signal done). Log "rendercore job work" every 20 s + exit.
extern LONG jobAccount;
void accountReport(void (*log)(const char*, ...));
// offline test hook: the helper loop without the exe calls (register / unregister / original WorkerMain)
void oneWakeHelper(Header* state, LONG index);
void __fastcall workerMain(Header* state, void*);   // exe BE2EA0 replacement (thiscall: ecx = pool, no stack arguments)
void run(Header& state, unsigned char threaded, volatile LONG& globalCounter);
}

