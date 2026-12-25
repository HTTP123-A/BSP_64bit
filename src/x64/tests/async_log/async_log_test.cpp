// async_log_test.cpp - one case of runtime/async_log.h in a process of its own; run.py starts it, reads the files afterwards and judges.
//   async_log_test <case> <file> [words]        words: slow = every write takes 300 ms, hang = the writer thread never comes back from a write, plant = the fault the case must show
#include ALOG_H
#include <atomic>
#include <chrono>
#include <exception>
#include <string>
#include <thread>
#include <vector>
#ifdef _WIN32
#include <process.h>
#include <intrin.h>
#else
#include <signal.h>
#include <sys/mman.h>
#include <sys/resource.h>
#endif
using namespace x32;
static thread_local bool t_frame, t_victim; static thread_local bool t_ender;   // a game thread; stopped in put; the thread that ends the program
static std::atomic<int> g_onFrame, g_slowMs; static std::atomic<bool> g_hang, g_plant, g_writerFaults, g_lap, g_stuck; static std::atomic<int> g_back, g_in; static std::atomic<bool> g_wake;
static thread_local uint32_t t_ms;                                         // how long a write of this thread takes, before g_slowMs
static void fault();
static std::atomic<bool> g_again;                                         // the next write of the thread that ends the program faults too
static void slow(uint32_t k) {                                              // stands in for the disk
    if (t_ender && g_again.exchange(false)) fault();
    if (g_writerFaults && !t_ender) { t_ender = true; fault(); }
    if (t_frame) ++g_onFrame; if (g_hang && !t_ender) for (;;) alog::nap(1000);
    if (!k) ++g_in;
    if (g_lap) {                                                           // a write that lasts until the ring turned one and a half times
        if (!t_ender && !k) { g_stuck = true; const uint64_t h = alog::g.head.load(); while (g_lap && alog::g.head.load() < h + alog::kSlots * 3 / 2) alog::nap(1); g_stuck = false; ++g_back; }
        return;
    }
    if (t_ms || g_slowMs) alog::nap(t_ms ? t_ms : static_cast<uint32_t>(g_slowMs.load()));
}
static double ms() { return static_cast<double>(alog::now_us()) / 1000; }
static FILE* open(const std::string& f) { FILE* o = fopen(f.c_str(), "wb"); if (!o) { printf("cannot write %s\n", f.c_str()); exit(90); } return o; }
static void say(const std::string& s) { fputs((s + "\n").c_str(), stderr); fflush(stderr); }   // to run.py; stdout belongs to the console sink
[[noreturn]] static void leave(int code) {
#ifdef _WIN32
    ExitProcess(static_cast<UINT>(code));
#else
    _exit(code);
#endif
}
static void lines(uint32_t to, int from, int n) { for (int i = from; i < from + n; ++i) alog::print(to, "line %06d", i); }

// a line of thread t: its text follows from t and i alone, so run.py knows it too. Long ones begin with <t,i,length>, short ones are one letter
static size_t made(int t, int i, char* b) {
    uint32_t x = static_cast<uint32_t>(t * 7919 + i * 104729 + 1); const auto next = [&] { x = x * 1664525u + 1013904223u; return x >> 8; };
    const uint32_t kind = next() % 20; size_t n = kind == 0 ? 0 : kind < 4 ? 1 + next() % 23 : kind < 17 ? 24 + next() % 260 : kind < 19 ? 24 + next() % 2000 : 24 + next() % 8169;
    if (i % 400 == 7) n = 8192; if (i % 400 == 8) n = 236; if (i % 400 == 9) n = 237; if (i % 400 == 10) n = 472;
    if (n < 24) { memset(b, 'a' + t, n); return n; }
    size_t at = static_cast<size_t>(sprintf(b, "<%d,%d,%d>", t, i, static_cast<int>(n))); while (at < n) { const uint32_t c = next(); b[at++] = c % 40 == 0 ? '\n' : static_cast<char>('A' + c % 26); } return n;
}
static void order(const std::string& f, int count, bool flushes) {
    const uint32_t to = alog::add_file(open(f + ".lf"), "lf", alog::Lf) | alog::add_file(open(f + ".crlf"), "crlf", alog::CrLf) | alog::add_file(open(f + ".raw"), "raw", alog::Raw);
    std::vector<std::thread> all; std::atomic<int> left{8}, refused{0};
    for (int t = 0; t < 8; ++t) all.emplace_back([&, t] { std::vector<char> b(8300);
        for (int i = 0; i < count; ++i) { const size_t n = made(t, i, b.data()); while (alog::g.head.load() - alog::g.tail.load() > alog::kSlots / 2) alog::nap(1); if (!alog::put(to, b.data(), n)) ++refused; } --left; });
    if (flushes) for (int k = 0; k < 2; ++k) all.emplace_back([&] { while (left) { alog::flush(60000); alog::nap(3); } });   // close_file of another file does this in the middle of the game
    for (auto& t : all) t.join();
    say("refused " + std::to_string(refused)); alog::flush(60000);
}
static void full(const std::string& f) {                                   // 4 threads, a slow disk: far more lines than places
    g_slowMs = 5; const uint32_t a = alog::add_file(open(f + ".a"), "a", alog::Lf), b = alog::add_file(open(f + ".b"), "b", alog::CrLf);
    std::vector<std::thread> all; std::atomic<int> no{0}, noB{0}, putB{0};
    for (int t = 0; t < 4; ++t) all.emplace_back([&, t] { std::string s; for (int i = 0; i < 20000; ++i) { char h[40]; const int len = i % 50 ? 40 + i % 100 : 700; sprintf(h, "<%d,%d,%d>", t, i, len); s = h; s.resize(static_cast<size_t>(len), static_cast<char>('A' + i % 26));
        const bool both = i % 3 == 0; putB += both; if (!alog::put(both ? a | b : a, s.data(), s.size())) { ++no; noB += both; } } });
    for (auto& t : all) t.join();
    alog::flush(60000); say("a " + std::to_string(80000) + " " + std::to_string(no) + " b " + std::to_string(putB) + " " + std::to_string(noB) + " broken " + std::to_string(alog::g.broken.load()));
}
static long waits() {                                                      // how often this thread gave its processor away by itself: a thread that blocks does, one that was pushed off by others does not
#ifdef _WIN32
    return 0;
#else
    rusage u; getrusage(RUSAGE_THREAD, &u); return u.ru_nvcsw;
#endif
}
static void block(const std::string& f) {
    FILE* o = open(f); const uint32_t to = alog::add_file(o, "log", alog::Lf); g_slowMs = 300; double most = 0, control = 0; long waited = 0; int n = 0;
    std::thread frame([&] { t_frame = true; static char copy[64][512]; char b[512];
#ifdef _WIN32
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);   // so that what is measured is the call and not the other programs of a full machine
#endif
        const double end = ms() + 2500; while (ms() < end) {
            for (int i = 0; i < 20; ++i, ++n) {
                const size_t len = static_cast<size_t>(sprintf(b, "line %06d", n)); double t = ms(); for (int k = 0; k < 4; ++k) { memcpy(copy[(n + k) & 63], b, sizeof b); } t = ms() - t; if (t > control) control = t;   // the same work without the log
                const long w = waits(); t = ms(); if (g_plant) { alog::g_test_write(0); fprintf(o, "%s\n", b); fflush(o); } else alog::put(to, b, len); t = ms() - t; waited += waits() - w; if (t > most) most = t;
            }
            alog::nap(4);
        } });
    frame.join(); g_slowMs = 0; alog::flush(60000); char s[200]; sprintf(s, "lines %d put_ms %.3f control_ms %.3f waits %ld on_frame %d", n, most, control, waited, g_onFrame.load()); say(s);
}
#ifdef _MSC_VER
#pragma warning(disable : 4717 4702 4297)
#endif
static std::atomic<int> g_zero;
#if defined(__GNUC__)
__attribute__((noinline, optimize("O0")))
#endif
static int deep(int n) { volatile char b[2000]; b[0] = static_cast<char>(n); b[1999] = b[0]; return n < 0 ? 0 : deep(n + 1) + b[1999]; }
static void fault() { *reinterpret_cast<volatile int*>(static_cast<uintptr_t>(64 * g_zero++)) = 1; }   // the first 64 KB are never memory
static void no_handlers() {                                                // the plant: a crash path without flush
#ifdef _WIN32
    SetUnhandledExceptionFilter(nullptr); std::signal(SIGABRT, SIG_DFL);
#else
    for (const int s : {SIGABRT, SIGSEGV, SIGBUS, SIGFPE, SIGILL}) signal(s, SIG_DFL);
#endif
}
static char* page_pair(bool readable);
static void crash(const std::string& f, const std::string& how) {
    const uint32_t to = alog::add_file(open(f), "log", alog::Lf); if (g_plant) no_handlers();
    lines(to, 0, 500); alog::nap(60);                                      // the writer is in its slow or endless write now
    if (how == "writer") { g_writerFaults = true; lines(to, 500, 500); for (;;) alog::nap(1000); }
    const auto die = [&] { t_ender = true; if (how == "again") { g_again = true; fault(); } if (how == "null" || how == "many") fault(); if (how == "abort") abort(); if (how == "terminate") std::terminate(); if (how == "throw") throw 1;
#ifdef _WIN32
        if (how == "stack") { ULONG g = 0x10000; SetThreadStackGuarantee(&g); deep(0); }   // as eh/threads.cpp does for every game thread
        if (how == "fastfail") { alog::nap(300); __fastfail(7); }
#else
        if (how == "stack") { static char alt[16384]; stack_t s{}; s.ss_sp = alt; s.ss_size = sizeof alt; sigaltstack(&s, nullptr); deep(0); }
#endif
        if (how == "put") alog::put(to, page_pair(false), 3000); };        // the text cannot be read: the fault is in the middle of put
    if (how == "many") { std::vector<std::thread> all; std::atomic<int> k{0}; for (int t = 0; t < 8; ++t) all.emplace_back([&] { const int me = k++; while (k < 8) {} alog::print(to, "thread %d", me); die(); }); lines(to, 500, 0); for (auto& t : all) t.join(); }
    lines(to, 500, 500); if (how == "stack") std::thread(die).join(); die();
}
static void stop(const std::string& f, bool two, bool first) {
    const uint32_t to = alog::add_file(open(f), "log", alog::Lf); lines(to, 0, 500); alog::nap(60); lines(to, 500, 500);
    if (first) {                                                           // the first one stands in a write for 600 ms, the second overtakes it after 60 ms and needs longer than that for the rest; whoever is back first ends the program
        g_hang = true; lines(to, 1000, 8000); std::vector<std::thread> all;
        for (int t = 0; t < 2; ++t) all.emplace_back([&, t] { t_ender = true; t_ms = t ? 41 : 600; if (t) alog::nap(30); alog::flush(60); leave(3); });
        for (auto& t : all) t.join();
    }
    if (two) {                                                             // two threads end the program at once, both overtake a stuck write
        g_hang = true; std::vector<std::thread> all; std::atomic<int> k{0};
        for (int t = 0; t < 2; ++t) all.emplace_back([&, t] { t_ender = true; t_ms = t ? 40 : 600; ++k; while (k < 2) {} if (t) alog::nap(40);   // the first one hangs with a full buffer while the second writes everything
             alog::print(to, "thread %d", t); alog::flush(60); }); for (auto& t : all) t.join(); leave(3);
    }
    std::thread([&] { t_ender = true; alog::print(to, "STOP: planted"); if (!g_plant) alog::flush(); leave(3); }).join();
}
static void takeover(const std::string& f) {                               // the game goes on after a flush that overtook a stuck write (close_file of another file), and the stuck one comes back
    const uint32_t to = alog::add_file(open(f + ".a"), "a", alog::Lf) | alog::add_file(open(f + ".b"), "b", alog::Lf); g_lap = true; int n = 0; const std::string x(700, 'x');   // lines of one to three slots: a batch of used slots begins and ends in the middle of one
    std::vector<std::thread> all; for (int k = 0; k < 2; ++k) all.emplace_back([&, k] { t_ender = true; while (g_lap) { if (g_stuck) alog::flush(static_cast<uint32_t>(5 + 7 * k)); alog::nap(3); } });
    for (const double end = ms() + 20000; g_back < 10 && ms() < end; alog::nap(1)) for (int i = 0; i < (g_stuck ? 1000 : 200) && alog::g.head.load() - alog::g.tail.load() < alog::kSlots / 2; ++i, ++n) alog::print(to, "line %06d%.*s", n, n * 37 % 700, x.c_str());
    say("lines " + std::to_string(n) + " back " + std::to_string(g_back)); g_lap = false; for (auto& t : all) t.join(); alog::flush(60000); alog::nap(100);
}
static double wall() { return std::chrono::duration<double, std::milli>(std::chrono::system_clock::now().time_since_epoch()).count(); }
static void hang(const std::string& f, bool live) {                        // the frame thread spins for ever; run.py kills the process
    const uint32_t to = alog::add_file(open(f), "log", alog::Lf);
    std::thread([&] { t_frame = true; lines(to, 0, 1000); say("ready"); double t = 0; volatile unsigned spin = 0; for (;;) { spin = spin + 1; if (live) if (const double w = wall(); w - t > 2) { t = w; alog::print(to, "at %.1f", w); } } }).join();
}
// two pages: the first cannot be read before g_wake (a thread that reads it stops there), the second can
static char* g_pages; constexpr size_t kPage = 65536;
static void unlock() {
#ifdef _WIN32
    DWORD o; VirtualProtect(g_pages, kPage, PAGE_READWRITE, &o);
#else
    mprotect(g_pages, kPage, PROT_READ | PROT_WRITE);
#endif
}
static char* page_pair(bool) {
#ifdef _WIN32
    g_pages = static_cast<char*>(VirtualAlloc(nullptr, 2 * kPage, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)); memset(g_pages, 'x', 2 * kPage); DWORD o; VirtualProtect(g_pages, kPage, PAGE_NOACCESS, &o);
#else
    g_pages = static_cast<char*>(mmap(nullptr, 2 * kPage, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0)); memset(g_pages, 'x', 2 * kPage); mprotect(g_pages, kPage, PROT_NONE);
#endif
    return g_pages;
}
static std::atomic<int> g_stopped;
static void stopped_here() { ++g_stopped; while (!g_wake) alog::nap(5); }
#ifdef _WIN32
static LONG CALLBACK on_fault(EXCEPTION_POINTERS* p) { if (!t_victim || p->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH; stopped_here(); return EXCEPTION_CONTINUE_EXECUTION; }
#else
static void on_fault(int s, siginfo_t*, void*) { if (!t_victim) { signal(s, SIG_DFL); return; } stopped_here(); }
#endif
static size_t size_of(const std::string& f, const char* word) { FILE* i = fopen(f.c_str(), "rb"); std::string s; char b[4096]; size_t n; while (i && (n = fread(b, 1, sizeof b, i)) > 0) s.append(b, n); if (i) fclose(i); return s.find(word); }
static void stuck(const std::string& f, bool wake) {                       // no hook in async_log.h needed: the text of the line lies in memory that cannot be read, the fault handler does not come back
#ifdef _WIN32
    AddVectoredExceptionHandler(1, on_fault);
#else
    struct sigaction a{}; a.sa_sigaction = on_fault; a.sa_flags = SA_SIGINFO; sigaction(SIGSEGV, &a, nullptr);
#endif
    char* const p = page_pair(true); const uint32_t to = alog::add_file(open(f), "log", alog::Lf); lines(to, 0, 200); std::atomic<int> refused{0}, back{0};
    const auto victim = [&](const char* text, size_t n) { std::thread([&, text, n] { t_victim = true; if (!alog::put(to, text, n)) ++refused; ++back; }).detach(); };
    victim(p, 8192); while (g_stopped < 1) alog::nap(1);                   // not one part of its 35 is ready
    if (wake) { victim(p + kPage - 1000, 4000); while (g_stopped < 2) alog::nap(1); }   // its last parts are ready, the first ones not
    const double t0 = ms(); lines(to, 200, 200); alog::put(to, "MARK", 4); double t = 0; while (size_of(f, "MARK") == std::string::npos && (t = ms() - t0) < 4000) alog::nap(10);
    if (wake) { g_wake = true; unlock(); while (back < 2) alog::nap(1); }
    for (int i = 0; i < 40000; ++i) { while (alog::g.head.load() - alog::g.tail.load() > alog::kSlots / 2) alog::nap(1); alog::print(to, "line %06d", 400 + i); }   // twice around the ring
    alog::flush(60000); char s[120]; sprintf(s, "delay_ms %.0f refused %d broken %llu", t, refused.load(), static_cast<unsigned long long>(alog::g.broken.load())); say(s); leave(0);
}
static void pipe(const std::string& f) {                                   // the console hangs (nobody reads the pipe): the file must be whole and the end must come
    const uint32_t to = alog::add_file(open(f), "log", alog::Lf) | alog::console(); say("ready");
    for (int i = 0; i < 40000; ++i) { for (int k = 0; k < 400 && alog::g.head.load() - alog::g.tail.load() > alog::kSlots / 2; ++k) alog::nap(5); alog::print(to, "line %06d", i); }
    while (alog::g.tail.load() < alog::g.head.load()) alog::nap(5);
    g_slowMs = 300; const int in = g_in; alog::print(to, "line %06d", 40000); while (g_in == in) alog::nap(1);    // the writer is in a slow write: the last line is written by flush itself
    lines(to, 40001, 999);                                                 // more than a page: a few characters still fit into a full pipe
    const double t = ms(); alog::print(to, "STOP: planted"); alog::flush(); char s[80]; sprintf(s, "end_ms %.0f dropped %llu", ms() - t, static_cast<unsigned long long>(alog::g.dropped.load())); say(s); leave(3);
}
// a line of a static object, before main and before every other object of the program: nothing may clear the ring after it
// as much static thread memory as the game has: the writer thread must start all the same (25.12: it did not, on Linux, and the logs stayed empty)
static thread_local char t_big[420000];
// a file opened again and again under one name, as the renderer does after each reset: more often than there are places
static void reopen(const std::string& f) {
    for (int i = 0; i < 40; ++i) { FILE* o = fopen(f.c_str(), i ? "ab" : "wb"); const uint32_t to = alog::add_file(o, "log", alog::Lf); lines(to, i, 1); if (i % 2) { alog::close_file(to); fclose(o); } }
    alog::flush();
}
struct Early { Early() { if (const char* f = std::getenv("ALOG_EARLY")) { const uint32_t to = alog::add_file(open(f), "early", alog::Lf); lines(to, 0, 20); } } };
#ifdef _WIN32
#pragma warning(disable : 4073)
#pragma init_seg(lib)
static Early g_early;
#else
static Early g_early __attribute__((init_priority(101)));
#endif
int main(int c, char** v) {
#ifdef _WIN32
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
#else
    const rlimit none{0, 0}; setrlimit(RLIMIT_CORE, &none);
#endif
    if (c < 3) return 91;
    const std::string k = v[1], f = v[2]; std::string how; for (int i = 3; i < c; ++i) { const std::string w = v[i]; if (w == "slow") g_slowMs = 300; else if (w == "hang") g_hang = true; else if (w == "plant") g_plant = true; else how = w; }
    if (k == "early") return 0;                                            // its line was put before main
    std::memset(t_big, 1, sizeof t_big); if (k == "reopen") { reopen(f); return 0; }
    alog::g_test_write = slow;
    if (k == "edge") {                                                     // one place is free and a line needs two: refused as a whole, the last place is still good. Then a line that is too long: cut
        const uint32_t to = alog::add_file(open(f), "log", alog::Lf); for (uint32_t free = 0; !alog::g.owner.compare_exchange_strong(free, 42u); free = 0) {}
        lines(to, 0, alog::kSlots - 1); const std::string two(alog::kText + 1, 'x'), huge(alog::kMaxLine + 1, 'x'); if (alog::put(to, two.data(), two.size())) return 96;
        lines(to, alog::kSlots - 1, 1); alog::g.owner = 0; alog::flush(); alog::put(to, huge.data(), huge.size()); alog::flush(); return 0;
    }
    if (k == "order") order(f, 800, how == "flushes"); else if (k == "full") full(f); else if (k == "block") block(f); else if (k == "crash") crash(f, how); else if (k == "stop") stop(f, how == "two", how == "first");
    else if (k == "hang") hang(f, how == "live"); else if (k == "stuck") stuck(f, how == "wake"); else if (k == "pipe") pipe(f); else if (k == "takeover") takeover(f);
    else if (k == "normal") { t_ender = true; const uint32_t to = alog::add_file(open(f), "log", alog::Lf) | alog::console(); lines(to, 0, 3000); alog::nap(60); lines(to, 3000, 200); }   // and main returns
    else return 92;
    return 0;
}
