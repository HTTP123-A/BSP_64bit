#include "dispatch.h"
#include <intrin.h>
#include <cstring>
#include <cstdio>
#include <cstdint>
#include <immintrin.h>
namespace bsp_dispatch {
LONG inlineLimit = 0; Stats stats;
LONG wakeCap = 0, smartWake = 0; float wakeLatencyUs = 15.0f;
volatile LONG wakesSkipped, wakesDone, smartBad, resumesSkipped;
BOOL __fastcall setEvent(Event* event) { return SetEvent(event->handle); }
DWORD __fastcall waitEvent(Event* event) { return WaitForSingleObject(event->handle, INFINITE); }
BOOL __fastcall resetEvent(Event* event) { return ResetEvent(event->handle); }

template<class... Args>
static void invoke(void* target, unsigned slot, Args... args) {
    using Method = void (__thiscall *)(void*, Args...);
    reinterpret_cast<Method>((*static_cast<void***>(target))[slot])(target, args...);
}

// ---- smart_wake: what does one entry of this job object cost? Direct-mapped table; a wrong or missing row only means a badly chosen number of helpers,
// never a wrong result (lists are started by the main thread, others are rare). Lists worked off alone give the true cost. With helpers the shared counter
// makes tiny jobs look several times dearer, so those readings count only when they are far higher (the job really became heavier).
struct Cost { void* target; float ticks; unsigned lists; };
static Cost costs[256];
static Cost& costOf(void* target) {
    const unsigned a = static_cast<unsigned>(reinterpret_cast<uintptr_t>(target)) >> 2;
    return costs[(a ^ a >> 8 ^ a >> 16) & 255];
}
static void learn(void* target, float ticks, bool alone) {
    Cost& c = costOf(target);
    if (c.target != target) { c.ticks = ticks; c.lists = 0; c.target = target; }
    else if (alone) c.ticks += (ticks - c.ticks) * 0.25f;
    else if (ticks > c.ticks * 4.0f) c.ticks += (ticks - c.ticks) * 0.5f;
}
// The time T a list of work W needs with n helpers: the caller needs c per helper to wake them all and then works, helper i starts after i*c + L.
//   W = (T - n*c) + sum(i=1..n)(T - i*c - L)  ->  T(n) = (W + n*c + n*L + c*n*(n+1)/2) / (n + 1).    The smallest n within 3 % of the best T.
LONG bestHelpers(float work, float wakeTicks, float latencyTicks, LONG most) {
    LONG best = 0; float bestTime = work;
    for (LONG n = 1; n <= most && n < 64; ++n) {
        const float k = static_cast<float>(n);
        const float time = (work + k * (wakeTicks + latencyTicks) + wakeTicks * k * (k + 1.0f) * 0.5f) / (k + 1.0f);
        if (time < bestTime * 0.97f) { best = n; bestTime = time; }
        else if (time > bestTime * 1.2f) break;
    }
    return best;
}
static float wakeTicks;   // measured: Reset + Signal (+ first ResumeThread) per woken helper
static LONG helpersFor(const Entry* entries, LONG size, LONG count, float ticksPerUs) {
    const LONG most = size - 1 < count ? (size > 1 ? size - 1 : 0) : count;   // = wake_cap: a further helper could only find the list empty
    if (most == 0 || ticksPerUs <= 0.0f) return most;
    float work = 0.0f;
    if (size <= 16) {
        for (LONG i = 0; i < size; ++i) {
            const Cost& c = costOf(entries[i].target);
            if (c.target != entries[i].target) return most;
            work += c.ticks;
        }
    } else {   // long lists hold one kind of job (tick waves, particles, sort jobs); four samples, the dearest counts
        float dear = 0.0f; Cost* dearest = nullptr;
        for (LONG k = 0; k < 4; ++k) {
            void* const target = entries[(size - 1) * k / 3].target;
            Cost& c = costOf(target);
            if (c.target != target) return most;
            if (!dearest || c.ticks > dear) { dear = c.ticks; dearest = &c; }
        }
        work = dear * static_cast<float>(size);
        const unsigned n = dearest->lists++;   // the 2nd and then every 128th list of a job alone: learns the true cost. At most about 0.5 ms, once in seconds.
        if ((n == 0 || (n & 127) == 0) && work < 500.0f * ticksPerUs * (n == 0 ? 4.0f : 1.0f)) return 0;
    }
    const float wake = wakeTicks > 0.0f ? wakeTicks : 6.0f * ticksPerUs;
    return bestHelpers(work, wake, wakeLatencyUs * ticksPerUs, most);
}
static float ticksPerUs() {   // 0 during the first 50 ms (TSC rate not known yet)
    static float result; static unsigned long long tsc0; static LARGE_INTEGER qpc0, rate;
    if (result > 0.0f) return result;
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    const unsigned long long tsc = __rdtsc();
    if (!tsc0) { QueryPerformanceFrequency(&rate); qpc0 = now; tsc0 = tsc; return 0.0f; }
    const double seconds = static_cast<double>(now.QuadPart - qpc0.QuadPart) / static_cast<double>(rate.QuadPart);
    if (seconds < 0.05) return 0.0f;
    return result = static_cast<float>(static_cast<double>(tsc - tsc0) / seconds * 1e-6);
}

// ---- ResumeThread: the helpers are created suspended (BE2D63) and nothing in the exe suspends them again (no SuspendThread import), so after a call that
// returned 0 or 1 the thread runs. Remembered per handle + thread id.
struct Running { const Header* pool; HANDLE handle; DWORD id; };
static Running running[64];
static void resume(Header& state, LONG i) {
    if (!smartWake || i >= 64 || !state.unknown8) { ResumeThread(state.handles[i]); return; }
    const DWORD id = static_cast<const DWORD*>(state.unknown8)[i];
    Running& r = running[i];
    if (r.pool == &state && r.handle == state.handles[i] && r.id == id) { resumesSkipped = resumesSkipped + 1; return; }
    const DWORD before = ResumeThread(state.handles[i]);
    if (before <= 1) r = {&state, state.handles[i], id};
}

static void prepare(Header& state, LONG wake) { // BE3110 (wake = state.count: the exe)
    for (LONG i = 0; i < wake; ++i) {
        invoke(state.workers[i], 3);
        invoke(state.signals[i], 1);
    }
}

// ---- DRAFT_6 job_account: one open-list slot per pool (lists of one pool never overlap: one pending counter)
LONG jobAccount = 0;
struct ListAcc { Header* volatile state; volatile LONG64 work; volatile LONG threads; LONG pad; };
static ListAcc listAcc[4];
static ListAcc* accFor(const Header* state) {
    for (ListAcc& a : listAcc) if (a.state == state) return &a;
    return nullptr;
}
static ListAcc* accClaim(const Header* state) {
    for (ListAcc& a : listAcc) {
        if (a.state == state) return &a;
        if (!a.state && InterlockedCompareExchangePointer(reinterpret_cast<PVOID volatile*>(&a.state), const_cast<Header*>(state), nullptr) == nullptr) return &a;
        if (a.state == state) return &a;
    }
    return nullptr;
}
static void accAdd(const Header& state, unsigned long long ticks, LONG entries) {   // before the caller signals done / leaves the list
    if (!entries) return;
    if (ListAcc* a = accFor(&state)) { InterlockedExchangeAdd64(&a->work, static_cast<LONG64>(ticks)); InterlockedIncrement(&a->threads); }
}

static void work(Header& state) { // BE2FA0, first half
    auto* entries = reinterpret_cast<Entry*>(&state + 1);
    const bool acc = jobAccount != 0; const unsigned long long t0 = acc ? __rdtsc() : 0; LONG n = 0;
    for (;;) {
        LONG index = InterlockedDecrement(&state.pending);
        if (index < 0) break;
        Entry& entry = entries[index];
        invoke(entry.target, 0, entry.argument);
        entry = {};
        ++n;
    }
    InterlockedIncrement(&state.pending);
    if (acc) accAdd(state, __rdtsc() - t0, n);
}

// ---- simcost_1412 DRAFT_2 bell (dispatch.h). One row per helper of up to 4 pools; a row is claimed by the helper thread itself when it starts.
LONG bell = 0; float bellSpinUs = 30.0f, bellWaitUs = 50.0f; BellStats bellStats;
static volatile unsigned long long bellSpinTicks, bellWaitTicks;   // 0 until the TSC rate is known: no spinning
struct Helper { volatile LONG go, done, sleeping, mainWaiting, ours; HANDLE ring, doneRing; volatile LONG seenTicket, assigned; char pad[28]; };   // DRAFT_4 one_wake: last ticket seen; ticket this helper is counted in   // 64 bytes: one row per helper
struct Pool {   // DRAFT_4 one_wake: ticket = sequence << 8 | tree bit 0x80 | helpers wanted (0..64); expect / doneCount: the done side
    Header* volatile state; volatile LONG ticket, expect, doneCount, mainWaiting; HANDLE doneRing;
    volatile LONG inside, closed;   // DRAFT_5 one_wake_claim: helpers inside work() of the open list; 1 = list closed (all entries claimed)
    char pad[64 - 2 * sizeof(void*) - 6 * sizeof(LONG)];
    Helper helpers[64];
};
static_assert(sizeof(Helper) == 64 || sizeof(void*) != 4, "one 64-byte row per helper");
LONG oneWake = 0, oneWakeClaim = 0, stepSpinners = -1; float stepSpinUs = 2000.0f; const volatile unsigned char* stepFlag; OneWakeStats oneStats;
static volatile unsigned long long stepSpinTicks;   // 0 until the TSC rate is known
static volatile LONG mainPriority = THREAD_PRIORITY_ERROR_RETURN;   // read by run() on the game thread
static Pool pools[4];
static Pool* findPool(const Header* state) {
    for (Pool& p : pools) if (p.state == state) return &p;
    return nullptr;
}
static Pool* claimPool(Header* state) {
    for (Pool& p : pools) {
        if (p.state == state) return &p;
        if (!p.state && InterlockedCompareExchangePointer(reinterpret_cast<PVOID volatile*>(&p.state), state, nullptr) == nullptr) return &p;
        if (p.state == state) return &p;
    }
    return nullptr;
}
static void bellFallback(const char* why) { bellStats.fallbackWhy = why; InterlockedIncrement(&bellStats.fallbacks); }
static void helperDone(Helper& h, LONG generation) {   // publish done (full fence), ring only a game thread that sleeps
    InterlockedExchange(&h.done, generation);
    if (h.mainWaiting) SetEvent(h.doneRing);
}
static void waitDone(Helper& h, LONG generation) {   // game thread
    if (h.done == generation) { bellStats.mainSpinHits = bellStats.mainSpinHits + 1; return; }
    const unsigned long long spin = bellWaitTicks;
    if (spin) {
        const unsigned long long t0 = __rdtsc();
        while (h.done != generation && __rdtsc() - t0 < spin) _mm_pause();
        if (h.done == generation) { bellStats.mainSpinHits = bellStats.mainSpinHits + 1; return; }
    }
    while (h.done != generation) {
        InterlockedExchange(&h.mainWaiting, 1);
        if (h.done != generation) { WaitForSingleObject(h.doneRing, INFINITE); bellStats.mainSleeps = bellStats.mainSleeps + 1; }
        InterlockedExchange(&h.mainWaiting, 0);
    }
}
// ---- DRAFT_4 one_wake: helper side. Returns when the stop flag is seen (StopWorkers) after signalling done both ways.
static void ringIfAsleep(Helper& c, volatile LONG& counter) { if (c.sleeping) { SetEvent(c.ring); counter = counter + 1; } }
static void oneWakeLoop(Header* state, Pool* pool, Helper& h, LONG index, Event* start, Event* done) {
    {   // never above the game thread (once its priority is known; helpers start when run() resumes them, after it has read it)
        const LONG mp = mainPriority; const HANDLE self = GetCurrentThread(); const int p = GetThreadPriority(self);
        if (mp != THREAD_PRIORITY_ERROR_RETURN && p != THREAD_PRIORITY_ERROR_RETURN && p > mp && SetThreadPriority(self, mp)) InterlockedIncrement(&oneStats.prioLowered);
    }
    const HANDLE waits[2] = {h.ring, start ? start->handle : h.ring};
    const DWORD nWaits = start ? 2 : 1;
    LONG seen = pool->ticket;
    for (;;) {
        if (pool->ticket == seen) {   // spin: always bell_spin_us; inside a fixed step the first step_spinners helpers up to step_spin_us
            const unsigned long long t0 = __rdtsc(), idle = bellSpinTicks, longSpin = stepSpinTicks;
            const volatile unsigned char* const flag = stepFlag;
            bool hit = false, stepHit = false;
            while (pool->ticket == seen) {
                const unsigned long long t = __rdtsc() - t0;
                if (t < idle) { _mm_pause(); continue; }
                if (longSpin && index < stepSpinners && flag && *flag && t < longSpin) { _mm_pause(); stepHit = true; continue; }
                break;
            }
            hit = pool->ticket != seen;
            if (hit) { if (stepHit) oneStats.stepSpinHits = oneStats.stepSpinHits + 1; else oneStats.idleSpinHits = oneStats.idleSpinHits + 1; }
        }
        bool exe = false;
        while (pool->ticket == seen) {
            InterlockedExchange(&h.sleeping, 1);   // full fence, then check the ticket again (Dekker with run() / the parent helper)
            if (pool->ticket != seen) { InterlockedExchange(&h.sleeping, 0); break; }
            oneStats.helperSleeps = oneStats.helperSleeps + 1;
            const DWORD r = WaitForMultipleObjects(nWaits, waits, FALSE, INFINITE);
            InterlockedExchange(&h.sleeping, 0);
            if (r == WAIT_OBJECT_0 + 1) { exe = true; break; }   // the exe protocol: run() did not know this helper yet
            if (r != WAIT_OBJECT_0) Sleep(1);
        }
        if (exe) {   // exactly the exe loop body: BE2F0E reset start, BE2F1B stop flag, work, BE2F68 signal done
            ResetEvent(start->handle);
            if (state->unknown1c) { SetEvent(done->handle); return; }
            work(*state);
            SetEvent(done->handle);
            continue;
        }
        const LONG t = pool->ticket;   // one read: sequence, tree bit and wanted count belong together
        seen = t; h.seenTicket = t;   // run() never publishes a ticket equal to the one a wanted helper last saw (sequence wrap after 2^24 lists)
        const LONG want = t & 0x7F;
        if (index >= want || h.assigned != t) continue;   // a spinner of a list that wants fewer helpers, or one run() gave the exe protocol (joined late)
        if (t & 0x80) {   // tree: wake my children before working (the game thread rang only helper 0)
            const LONG c1 = 2 * index + 1, c2 = c1 + 1;
            if (c1 < want) ringIfAsleep(pool->helpers[c1], oneStats.treeRings);
            if (c2 < want) ringIfAsleep(pool->helpers[c2], oneStats.treeRings);
        }
        if (t & 0x100) {   // DRAFT_5 claim list: count me inside (full fence), then work only if the list is still open; nobody waits for me otherwise
            InterlockedIncrement(&pool->inside);
            if (!pool->closed && pool->ticket == t) { work(*state); oneStats.helperWorked = oneStats.helperWorked + 1; }
            else oneStats.lateSkips = oneStats.lateSkips + 1;
            if (InterlockedDecrement(&pool->inside) == 0 && pool->mainWaiting) SetEvent(pool->doneRing);
            continue;
        }
        const LONG expect = pool->expect;   // read before my increment: run() cannot change it until every wanted helper has counted
        const bool stop = state->unknown1c != 0;
        if (!stop) work(*state);
        else if (done) SetEvent(done->handle);   // StopWorkers waits per helper on the exe done events too (BE2F70)
        if (InterlockedIncrement(&pool->doneCount) == expect && pool->mainWaiting) SetEvent(pool->doneRing);
        if (stop) return;
    }
}
void oneWakeHelper(Header* state, LONG index) {   // offline test: what workerMain does with one_wake, minus the exe calls
    Pool* pool = claimPool(state);
    Helper& h = pool->helpers[index];
    if (!h.ring) h.ring = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!pool->doneRing) { HANDLE e = CreateEventW(nullptr, FALSE, FALSE, nullptr); if (InterlockedCompareExchangePointer(&pool->doneRing, e, nullptr)) CloseHandle(e); }
    InterlockedExchange(&h.ours, 1);
    oneWakeLoop(state, pool, h, index, nullptr, nullptr);
    InterlockedExchange(&h.ours, 0);
}
void __fastcall workerMain(Header* state, void*) {   // exe BE2EA0 + the bell; the exe's start / done protocol still works (WaitForMultipleObjects)
    const uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    using Original = void (__fastcall*)(Header*, void*);
    using Plain = void (__cdecl*)();
    const auto original = reinterpret_cast<Original>(base + (0xBE2EA0 - 0x400000));
    const DWORD id = GetCurrentThreadId();
    const DWORD* ids = static_cast<const DWORD*>(state->unknown8);
    LONG index = -1;
    for (LONG i = 0; ids && i < state->count; ++i) if (ids[i] == id) { index = i; break; }
    if (index < 0 || index >= 64) { bellFallback("helper thread id not in the pool or index >= 64: exe loop"); original(state, nullptr); return; }
    if (!bell && !oneWake) {   // DRAFT_6 job_account alone: the exe loop BE2EBE..BE2F85, only work() is ours (it books its time)
        reinterpret_cast<Plain>(base + (0xBD2FE0 - 0x400000))();
        for (;;) {
            invoke(state->signals[index], 2);   // BE2F0C wait start
            invoke(state->signals[index], 3);   // BE2F19 reset start
            if (state->unknown1c) break;        // BE2F1B stop flag
            work(*state);
            invoke(state->workers[index], 1);   // BE2F68 signal done
        }
        invoke(state->workers[index], 1);       // BE2F7B
        reinterpret_cast<Plain>(base + (0xBD3050 - 0x400000))();   // BE2F85
        return;
    }
    Pool* pool = claimPool(state);
    if (!pool) { bellFallback("more than 4 job pools: exe loop"); original(state, nullptr); return; }
    Helper& h = pool->helpers[index];
    if (!h.ring) h.ring = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!h.doneRing) h.doneRing = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (oneWake && !pool->doneRing) { HANDLE e = CreateEventW(nullptr, FALSE, FALSE, nullptr); if (e && InterlockedCompareExchangePointer(&pool->doneRing, e, nullptr)) CloseHandle(e); }
    if (!h.ring || !h.doneRing || (oneWake && !pool->doneRing)) { bellFallback("CreateEvent failed: exe loop"); original(state, nullptr); return; }
    reinterpret_cast<Plain>(base + (0xBD2FE0 - 0x400000))();   // as BE2EBE: register this thread
    Event* const start = static_cast<Event*>(state->signals[index]);
    Event* const done = static_cast<Event*>(state->workers[index]);
    LONG seen = h.go;
    InterlockedExchange(&h.done, seen);
    InterlockedExchange(&h.ours, 1);
    InterlockedIncrement(&bellStats.helpersIn);
    if (oneWake) {   // DRAFT_4
        oneWakeLoop(state, pool, h, index, start, done);
        InterlockedExchange(&h.ours, 0);
        InterlockedIncrement(&bellStats.helpersOut);
        reinterpret_cast<Plain>(base + (0xBD3050 - 0x400000))();   // as BE2F85
        return;
    }
    const HANDLE waits[2] = {h.ring, start->handle};
    for (;;) {
        bool exe = false;
        const unsigned long long spin = bellSpinTicks;
        if (spin && h.go == seen) {
            const unsigned long long t0 = __rdtsc();
            while (h.go == seen && __rdtsc() - t0 < spin) _mm_pause();
        }
        while (h.go == seen) {
            InterlockedExchange(&h.sleeping, 1);   // full fence, then check go again (Dekker with run())
            if (h.go != seen) { InterlockedExchange(&h.sleeping, 0); break; }
            const DWORD r = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
            InterlockedExchange(&h.sleeping, 0);
            if (r == WAIT_OBJECT_0 + 1) { exe = true; break; }   // the exe protocol: run() did not know this helper yet
            if (r != WAIT_OBJECT_0) Sleep(1);                      // WAIT_FAILED: never seen; no busy loop
        }
        if (exe) {   // exactly the exe loop body: BE2F0E reset start, BE2F1B stop flag, work, BE2F68 signal done
            ResetEvent(start->handle);
            if (state->unknown1c) { SetEvent(done->handle); break; }
            work(*state);
            SetEvent(done->handle);
            continue;
        }
        seen = h.go;
        if (state->unknown1c) { SetEvent(done->handle); helperDone(h, seen); break; }   // StopWorkers (BE2F70: signal done, leave)
        work(*state);
        helperDone(h, seen);
    }
    InterlockedExchange(&h.ours, 0);
    InterlockedIncrement(&bellStats.helpersOut);
    reinterpret_cast<Plain>(base + (0xBD3050 - 0x400000))();   // as BE2F85: unregister this thread
}

static void workTimed(Header& state, LONG size, bool alone) { // the same, and learns what an entry costs (one reading per entry in short lists, per run of equal jobs in long ones)
    auto* entries = reinterpret_cast<Entry*>(&state + 1);
    const bool each = size <= 16;
    void* job = nullptr; LONG done = 0, taken = 0;
    unsigned long long last = __rdtsc();
    const unsigned long long t0 = last;
    for (;;) {
        LONG index = InterlockedDecrement(&state.pending);
        if (index < 0) break;
        Entry& entry = entries[index];
        void* const target = entry.target;
        if (done && (each || target != job)) {
            const unsigned long long now = __rdtsc();
            learn(job, static_cast<float>(now - last) / static_cast<float>(done), alone || each);
            last = now; done = 0;
        }
        job = target; ++done; ++taken;
        invoke(target, 0, entry.argument);
        entry = {};
    }
    if (done) learn(job, static_cast<float>(__rdtsc() - last) / static_cast<float>(done), alone || each);
    InterlockedIncrement(&state.pending);
    if (jobAccount) accAdd(state, __rdtsc() - t0, taken);
}


// ---- DRAFT_6 job_account: tables (plain adds under a tiny lock: lists from a second thread are rare)
struct AccRow { unsigned long long wall, work, mainWork; long long slack; LONG lists, entries, threads, woken; };   // slack: per list wall - work / threads
struct AccFn { uint32_t fn; AccRow r; };
static AccRow accSize[6], accStep, accAll;
static AccFn accFn[64];
static LONG accFnFull, accSteps, accLost;
static volatile LONG accLock;
static void rowAdd(AccRow& r, unsigned long long wall, unsigned long long w, unsigned long long m, LONG entries, LONG threads, LONG woken) {
    r.wall += wall; r.work += w; r.mainWork += m; ++r.lists;
    r.slack += static_cast<long long>(wall) - (threads > 0 ? static_cast<long long>(w / static_cast<unsigned long long>(threads)) : 0); r.entries += entries; r.threads += threads; r.woken += woken;
}
static uint32_t jobFn(const Header& state, LONG size) {   // exe VA of vtable slot 0 of the first entry taken (the last one); 0 = none / not in the exe
    if (size <= 0) return 0;
    const Entry& e = reinterpret_cast<const Entry*>(&state + 1)[size - 1];
    if (!e.target) return 0;
    const uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    const uintptr_t vt = *static_cast<const uintptr_t*>(e.target);
    if (vt < base || vt >= base + 0x1000000) return 0;   // the exe image (vtables in .rdata)
    const uintptr_t fn = *reinterpret_cast<const uintptr_t*>(vt);
    return static_cast<uint32_t>(fn - base + 0x400000);
}
static void accBook(uint32_t fn, LONG size, unsigned long long wall, unsigned long long mainWork, LONG woken, ListAcc* a, bool inStep, bool stepBegins) {
    const unsigned long long w = a ? static_cast<unsigned long long>(a->work) : mainWork;
    const LONG threads = a ? a->threads : (size > 0);
    if (size <= 0) mainWork = 0;
    while (InterlockedExchange(&accLock, 1)) _mm_pause();
    rowAdd(accAll, wall, w, mainWork, size, threads, woken);
    rowAdd(accSize[size <= 1 ? (size > 0) : size <= 4 ? 2 : size <= 16 ? 3 : size <= 64 ? 4 : 5], wall, w, mainWork, size, threads, woken);
    if (inStep) { rowAdd(accStep, wall, w, mainWork, size, threads, woken); if (stepBegins) ++accSteps; }
    unsigned h = (fn >> 4 ^ fn >> 12) & 63; LONG k = 0;
    while (k < 64 && accFn[h].fn && accFn[h].fn != fn) { h = (h + 1) & 63; ++k; }
    if (k < 64) { accFn[h].fn = fn; rowAdd(accFn[h].r, wall, w, mainWork, size, threads, woken); } else ++accFnFull;
    if (!a) ++accLost;
    InterlockedExchange(&accLock, 0);
}
static void accLine(void (*log)(const char*, ...), const char* what, const AccRow& r, double tpm, double perFrom) {   // tpm = ticks per ms
    if (!r.lists) return;
    const double wall = r.wall / tpm, w = r.work / tpm, m = r.mainWork / tpm, l = r.lists;
    log("rendercore job work %s: lists %ld (%.1f per %s), entries %ld (%.0f per list) | wall %.1f ms = %.1f us per list | work %.1f ms (game thread %.1f, helpers %.1f) = %.1f us per list"
        " | work / wall %.2f, threads with entries %.2f per list, helpers woken %.2f per list | wall - work / threads (wait + wake cost) %.1f us per list",
        what, r.lists, perFrom > 0 ? l / perFrom : 0.0, perFrom > 0 ? "step" : "-", r.entries, r.entries / l, wall, wall * 1000.0 / l, w, m, w - m, w * 1000.0 / l,
        wall > 0 ? w / wall : 0.0, r.threads / l, r.woken / l, r.slack / tpm * 1000.0 / l);
}
void accountReport(void (*log)(const char*, ...)) {
    if (!jobAccount) return;
    const double tpm = static_cast<double>(ticksPerUs()) * 1000.0;
    if (tpm <= 0.0) return;
    AccRow size[6], step, all; AccFn fns[64]; LONG steps, full, lost;
    while (InterlockedExchange(&accLock, 1)) _mm_pause();
    memcpy(size, accSize, sizeof size); step = accStep; all = accAll; memcpy(fns, accFn, sizeof fns); steps = accSteps; full = accFnFull; lost = accLost;
    InterlockedExchange(&accLock, 0);
    log("rendercore job work: job_account=1, %ld fixed steps, lists without a pool slot %ld, job functions past the table %ld (CHUA THU)", steps, lost, full);
    accLine(log, "all", all, tpm, 0.0);
    accLine(log, "in fixed steps", step, tpm, steps);
    if (steps) log("rendercore job work per fixed step: wall in lists %.2f ms, work %.2f ms (game thread %.2f) -> threads busy on average %.2f",
        step.wall / tpm / steps, step.work / tpm / steps, step.mainWork / tpm / steps, step.wall ? static_cast<double>(step.work) / step.wall : 0.0);
    static const char* const kSize[6] = {"size 0", "size 1", "size 2-4", "size 5-16", "size 17-64", "size more"};
    for (int i = 0; i < 6; ++i) accLine(log, kSize[i], size[i], tpm, steps);
    for (int t = 0; t < 12; ++t) {   // job functions by wall time
        int best = -1;
        for (int i = 0; i < 64; ++i) if (fns[i].r.lists && (best < 0 || fns[i].r.wall > fns[best].r.wall)) best = i;
        if (best < 0) break;
        char what[40]; sprintf_s(what, "fn %08X #%d", fns[best].fn, t + 1);
        accLine(log, what, fns[best].r, tpm, steps);
        fns[best].r.lists = 0;
    }
}

// ---- DRAFT_4 one_wake: game thread side (dispatch.h). wake = helpers the old rules chose (all / wake_cap / smart_wake).
static LONG oneWakeRun(Header& state, Pool& pool, LONG wake, LONG size, unsigned long long& exeMask, LONG& wantOut) {
    const bool stop = state.unknown1c != 0;
    LONG want = stop ? state.count : (wake < size - 1 ? wake : (size > 1 ? size - 1 : 0));   // never more helpers than entries - 1 (the game thread works too)
    if (want > 64) want = 64;
    LONG ours = 0; bool all = true; unsigned long long member = 0;
    for (LONG i = 0; i < want; ++i) { if (pool.helpers[i].ours) { ++ours; member |= 1ull << i; } else all = false; }
    exeMask = 0; wantOut = want;
    if (!all) oneStats.mixed = oneStats.mixed + 1;
    pool.expect = ours; pool.doneCount = 0;
    for (LONG i = 0; i < want; ++i)
        if (!(member >> i & 1)) { exeMask |= 1ull << i; invoke(state.workers[i], 3); invoke(state.signals[i], 1); bellStats.exeProtocol = bellStats.exeProtocol + 1; }
    for (LONG i = 0; i < state.count; ++i)   // helpers not yet in the loop (created suspended): start them, so that they join; running ones need nothing
        if (i >= 64 || !pool.helpers[i].ours) resume(state, i);
    const bool claim = oneWakeClaim && !stop && all;   // DRAFT_5: done = every entry claimed + nobody inside (no wait for helpers that wake late)
    if (claim) { pool.closed = 0; oneStats.claimLists = oneStats.claimLists + 1; }   // published by the ticket exchange below
    unsigned long sequence = static_cast<unsigned long>(pool.ticket) >> 9;
    LONG ticket;
    for (;;) {
        ++sequence;
        ticket = static_cast<LONG>((sequence & 0x7FFFFFul) << 9 | (claim ? 0x100ul : 0ul) | (all ? 0x80ul : 0ul) | static_cast<unsigned long>(want));
        bool clash = false;
        for (LONG i = 0; i < want; ++i) clash |= pool.helpers[i].seenTicket == ticket;
        if (!clash) break;
    }
    for (LONG i = 0; i < want; ++i) if (member >> i & 1) pool.helpers[i].assigned = ticket;
    InterlockedExchange(&pool.ticket, ticket);   // full fence, then read the sleeping flags (Dekker with oneWakeLoop)
    const LONG rings0 = oneStats.mainRings;
    if (all) { if (want > 0) ringIfAsleep(pool.helpers[0], oneStats.mainRings); }
    else for (LONG i = 0; i < want; ++i) if (member >> i & 1) ringIfAsleep(pool.helpers[i], oneStats.mainRings);
    oneStats.lists = oneStats.lists + 1;
    return oneStats.mainRings - rings0;
}
static void oneWakeWait(Header& state, Pool& pool, LONG want, unsigned long long exeMask) {
    if (pool.ticket & 0x100) {   // DRAFT_5 claim list: my work() ended = every entry is claimed; close (full fence), then wait only for helpers inside
        InterlockedExchange(&pool.closed, 1);
        if (pool.inside == 0) { oneStats.claimFree = oneStats.claimFree + 1; return; }
        const unsigned long long spin = bellWaitTicks, t0 = __rdtsc();
        while (pool.inside != 0 && __rdtsc() - t0 < spin) _mm_pause();
        if (pool.inside == 0) { oneStats.mainSpinHits = oneStats.mainSpinHits + 1; return; }
        while (pool.inside != 0) {
            InterlockedExchange(&pool.mainWaiting, 1);
            if (pool.inside != 0) { WaitForSingleObject(pool.doneRing, INFINITE); oneStats.mainSleeps = oneStats.mainSleeps + 1; }
            InterlockedExchange(&pool.mainWaiting, 0);
        }
        return;
    }
    const LONG expect = pool.expect;
    if (pool.doneCount != expect) {
        const unsigned long long spin = bellWaitTicks, t0 = __rdtsc();
        while (pool.doneCount != expect && __rdtsc() - t0 < spin) _mm_pause();
        if (pool.doneCount == expect) oneStats.mainSpinHits = oneStats.mainSpinHits + 1;
        while (pool.doneCount != expect) {
            InterlockedExchange(&pool.mainWaiting, 1);
            if (pool.doneCount != expect) { WaitForSingleObject(pool.doneRing, INFINITE); oneStats.mainSleeps = oneStats.mainSleeps + 1; }
            InterlockedExchange(&pool.mainWaiting, 0);
        }
    } else oneStats.mainSpinHits = oneStats.mainSpinHits + 1;
    for (LONG i = 0; i < want; ++i)
        if (exeMask >> i & 1) invoke(state.workers[i], 2);   // helpers given the exe protocol answer on the exe done event (also if they joined meanwhile)
}

static void check(Header& state) { // smart_wake=2: is the pool as the exe leaves it between two lists?
    bool bad = state.pending != 0;
    for (LONG i = 0; i < state.count; ++i) {
        bad |= WaitForSingleObject(static_cast<Event*>(state.workers[i])->handle, 0) != WAIT_OBJECT_0;
        bad |= WaitForSingleObject(static_cast<Event*>(state.signals[i])->handle, 0) != WAIT_TIMEOUT;
    }
    if (bad) smartBad = smartBad + 1;
}

void run(Header& state, unsigned char threaded, volatile LONG& globalCounter) {
    InterlockedIncrement(&globalCounter); // BF2CE0
    const LONG size = state.pending;
    const bool direct = threaded && inlineLimit > 0 && size <= inlineLimit && !state.unknown1c;   // DRAFT_5: never the stop list (StopWorkers BE2DCC
    // sets the flag, dispatches an empty list, then waits INFINITE for the helper threads to end; worked off directly, no helper saw the flag and the
    // quit hung until the test lane killed the game: A107 inline_jobs=4, 'auto: cmd quit' 05:04:54, no exit summaries after 60 s)
    ++stats.lists; stats.entries += size; stats.direct += direct; ++stats.bySize[size <= 1 ? (size > 0) : size <= 4 ? 2 : size <= 16 ? 3 : size <= 64 ? 4 : 5];
    const unsigned long long start = __rdtsc();
    state.active = 1;
    ListAcc* acc = nullptr; uint32_t accFnVa = 0; bool accInStep = false, accStepBegins = false;   // DRAFT_6 job_account
    if (jobAccount) {
        acc = accClaim(&state);
        if (acc) { acc->work = 0; acc->threads = 0; }   // helpers are woken below: they only add after this
        accFnVa = jobFn(state, size);
        static bool lastIn;
        accInStep = stepFlag && *stepFlag; accStepBegins = accInStep && !lastIn; lastIn = accInStep;
    }
    if (direct) {   // nobody is woken, so there is nothing to reset and nobody to wait for: the "start" and "done" events keep their state
        work(state);
        state.active = 0;
        InterlockedDecrement(&globalCounter);
        stats.directTicks += __rdtsc() - start;
        if (jobAccount) { const unsigned long long wall = __rdtsc() - start; accBook(accFnVa, size, wall, acc ? static_cast<unsigned long long>(acc->work) : wall, 0, acc, accInStep, accStepBegins); }
        return;
    }
    const bool smart = smartWake && !state.unknown1c;   // never while the pool is being stopped
    LONG wake = state.count;   // helpers woken and waited for; the exe: all of them
    Pool* bp = nullptr; Pool* bpOne = nullptr; unsigned long long fast = 0; LONG generation[64];   // simcost_1412 bell: helpers started without the exe events
    if (smart) wake = threaded ? helpersFor(reinterpret_cast<Entry*>(&state + 1), size, state.count, ticksPerUs()) : 0;
    else if (threaded && wakeCap > 0 && !state.unknown1c && size - 1 < wake) wake = size > 0 ? size - 1 : 0;
    if (threaded && oneWake) {   // spin limits once the TSC rate is known; the game thread's priority for the helpers
        if (mainPriority == THREAD_PRIORITY_ERROR_RETURN) mainPriority = GetThreadPriority(GetCurrentThread());
        if (!bellSpinTicks) {
            const float t = ticksPerUs();
            if (t > 0.0f) {
                bellWaitTicks = static_cast<unsigned long long>(bellWaitUs * t); stepSpinTicks = static_cast<unsigned long long>(stepSpinUs * t);
                bellSpinTicks = static_cast<unsigned long long>(bellSpinUs * t) | 1;
            }
        }
        bpOne = state.count <= 64 ? findPool(&state) : nullptr;
    }
    if (bpOne) {   // DRAFT_4 one_wake: one ticket, at most one SetEvent on this thread
        const bool inStep = stepFlag && *stepFlag;
        static bool lastInStep;
        if (inStep && !lastInStep) oneStats.steps = oneStats.steps + 1;
        lastInStep = inStep;
        unsigned long long exeMask; LONG want;
        const LONG rings = oneWakeRun(state, *bpOne, wake, size, exeMask, want);
        if (inStep) { oneStats.stepLists = oneStats.stepLists + 1; oneStats.stepMainRings = oneStats.stepMainRings + rings; }
        wakesSkipped = wakesSkipped + (state.count - want); wakesDone = wakesDone + want;
        const unsigned long long m0 = __rdtsc();
        if (smart) workTimed(state, size, want == 0); else work(state);
        const unsigned long long mainWork = __rdtsc() - m0;   // game thread inside work()
        oneWakeWait(state, *bpOne, want, exeMask);
        state.active = 0;
        InterlockedDecrement(&globalCounter); // BF2CF0
        stats.threadedTicks += __rdtsc() - start;
        if (jobAccount) accBook(accFnVa, size, __rdtsc() - start, mainWork, want, acc, accInStep, accStepBegins);
        return;
    }
    if (threaded) {
        wakesSkipped = wakesSkipped + (state.count - wake); wakesDone = wakesDone + wake;
        const unsigned long long before = __rdtsc();
        if (bell && !bellSpinTicks) {   // simcost_1412 bell: spin limits once the TSC rate is known
            const float t = ticksPerUs();
            if (t > 0.0f) { bellWaitTicks = static_cast<unsigned long long>(bellWaitUs * t); bellSpinTicks = static_cast<unsigned long long>(bellSpinUs * t) | 1; }
        }
        bp = bell ? findPool(&state) : nullptr;
        if (!bp) prepare(state, wake);
        else for (LONG i = 0; i < wake; ++i) {
            Helper* h = i < 64 && bp->helpers[i].ours ? &bp->helpers[i] : nullptr;
            if (!h) { invoke(state.workers[i], 3); invoke(state.signals[i], 1); bellStats.exeProtocol = bellStats.exeProtocol + 1; continue; }
            generation[i] = InterlockedIncrement(&h->go);   // full fence, then read sleeping (Dekker with workerMain)
            fast |= 1ull << i;
            if (h->sleeping) { SetEvent(h->ring); bellStats.rung = bellStats.rung + 1; }
            else bellStats.skipped = bellStats.skipped + 1;
        }
        for (LONG i = 0; i < (smart ? wake : state.count); ++i)
            if (i >= 64 || !(fast >> i & 1)) resume(state, i);   // a helper in workerMain runs: no ResumeThread
        if (smart && wake > 0) {
            const float each = static_cast<float>(__rdtsc() - before) / static_cast<float>(wake);
            wakeTicks = wakeTicks > 0.0f ? wakeTicks + ((each < 4.0f * wakeTicks ? each : 4.0f * wakeTicks) - wakeTicks) * 0.03125f : each;
        }
    } else if (!smart) {
        for (LONG i = 0; i < state.count; ++i)
            invoke(state.workers[i], 1);
    }
    const unsigned long long m0 = __rdtsc();
    if (smart) workTimed(state, size, wake == 0); else work(state);
    const unsigned long long mainWork = __rdtsc() - m0;
    if (state.count > 0)   // BE2FA0, second half
        for (LONG i = 0; i < wake; ++i) {
            if (i < 64 && (fast >> i & 1)) waitDone(bp->helpers[i], generation[i]);
            else invoke(state.workers[i], 2);
        }
    if (smartWake == 2 && smart) check(state);
    state.active = 0;
    InterlockedDecrement(&globalCounter); // BF2CF0
    stats.threadedTicks += __rdtsc() - start;
    if (jobAccount) accBook(accFnVa, size, __rdtsc() - start, mainWork, threaded ? wake : 0, acc, accInStep, accStepBegins);
}
}
