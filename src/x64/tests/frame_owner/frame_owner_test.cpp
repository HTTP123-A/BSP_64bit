// frame_owner_test.cpp - one case of run.py: the accounting behind the "hitch:" line (runtime/frame_scope.h, frame_owner.h, hitch_line.h, import_parts.h). Prints what it found, exit 0 = holds.
// OWNER_DIR: the folder of the headers (a planted copy, or runtime/).
#define FROM_(x) #x
#define FROM(x) FROM_(x)
#include FROM(OWNER_DIR/hitch_line.h)
#include FROM(OWNER_DIR/import_parts.h)
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#ifndef _WIN32
#include <sys/mman.h>
#endif
using namespace x32; using namespace x32::whose;
static int g_bad;
#define HOLDS(what, ...) do { if (!(what)) { ++g_bad; printf("NOT: %s: ", #what); printf(__VA_ARGS__); printf("\n"); } } while (0)
static double wall() { return static_cast<double>(clock_us()) / 1000; }
static double busy(double ms) { const double t = wall(); double d; while ((d = wall() - t) < ms) {} return d; }   // -> what it really took: on a loaded machine far more, so the cases compare with that
static double part(const Record& r, int k) { return static_cast<double>(r.part_ns[k]) * 1e-6; }
static double sum(const Record& r) { double s = 0; for (int k = 0; k < kParts; ++k) s += part(r, k); return s; }
static bool about(double is, double want) { return is >= want - 0.5 && is <= want + 1.5; }
static Record get(uint32_t frame) { Record r{}; if (!record_of(frame, r)) { ++g_bad; printf("NOT: no record of frame %u\n", frame); } return r; }
static void warm() { adopt(); busy(20); frame_done(0, Play); }              // the ticks of the clock are measured over the session
static std::string text_of(const Picture& p, const Record& r) { char b[1200]; hitch_text(b, sizeof b, p, &r, blame(p, &r)); return b; }

static void nest() {                                                       // step { script { file } load { file } sound }, draw, nothing
    warm(); const double t = wall(); double w[kParts] = {};
    { Scope a(Step); w[Step] += busy(9); { Scope b(Script); w[Script] += busy(5); { Scope c(File); w[File] += busy(7); } w[Script] += busy(2); } { Scope b(Load); w[Load] += busy(4); { Scope c(File); w[File] += busy(6); } } { Scope b(Sound); w[Sound] += busy(3); } w[Step] += busy(1); }
    { Scope a(Draw); w[Draw] += busy(8); }
    w[Rest] += busy(5); const double took = wall() - t; frame_done(1, Play); const Record r = get(1);
    for (int k = 0; k < kParts; ++k) HOLDS(about(part(r, k), w[k]), "%s %.2f ms, wanted %.1f", name_of(k), part(r, k), w[k]);
    HOLDS(sum(r) > took - 0.5 && sum(r) < took + 0.5, "the parts are %.2f ms, the frame took %.2f", sum(r), took);
    HOLDS(r.all_ns * 1e-6 > sum(r) - 0.01 && r.all_ns * 1e-6 < sum(r) + 0.01, "all %.3f, sum %.3f", r.all_ns * 1e-6, sum(r));
    try { Scope a(Step); Scope b(Script); throw 1; } catch (int) {}        // a Lua error leaves many frames at once
    HOLDS(t_meter->now.load() == Rest, "after a throw the part is %s", name_of(t_meter->now.load()));
    { Scope a(Load); frame_done(2, Play); w[0] = busy(5); } frame_done(3, Play); const Record r3 = get(3); HOLDS(about(part(r3, Load), w[0]), "a scope over the end of a frame goes on in the next: load %.2f", part(r3, Load));
    printf("sum %.2f of %.2f ms\n", sum(r), took);
}
static void other_thread() {
    warm(); std::atomic<bool> end{false}; std::vector<std::thread> t;
    for (int i = 0; i < 4; ++i) t.emplace_back([&] { while (!end) { Scope a(File); Wait b(Threads, 0x1234); busy(1); } });
    double due; { Scope a(Step); due = busy(30); } end = true; for (auto& x : t) x.join();
    frame_done(1, Play); const Record r = get(1); HOLDS(part(r, File) == 0 && part(r, Threads) == 0 && r.wait_ns == 0, "file %.2f threads %.2f of other threads", part(r, File), part(r, Threads)); HOLDS(about(part(r, Step), due), "step %.2f", part(r, Step));
    due = wall(); { Scope a(Load); busy(12); std::thread([] { frame_done(2, Loading); }).join(); busy(3); } due = wall() - due;   // the loading screen shows a picture from its own thread
    const Record f = get(2); HOLDS(f.foreign && f.inside == Load && f.all_ns >= 12000000, "foreign %d inside %s %.2f ms", f.foreign, name_of(f.inside), f.all_ns * 1e-6);
    frame_done(3, Play); const Record l = get(3); HOLDS(about(part(l, Load), due) && !l.foreign, "the game's own frame goes on over it: load %.2f", part(l, Load));
    const Blame b = blame({2, 80, 0, 0, 70, 0, ""}, &f); HOLDS(b.owner == Rest, "owner %s", owner_name(b.owner));
    printf("4 other threads left no trace\n");
}
static void phases() {
    warm(); { Scope a(Step); busy(6); } frame_done(1, Loading); { Scope a(Step); busy(6); } frame_done(2, Play); { Scope a(Step); busy(6); } frame_done(3, Play);
    const Record a = get(1), b = get(2), c = get(3);
    HOLDS(a.phase == Loading && part(a, Load) >= 5.7 && part(a, Step) == 0, "a step that ends in the loading: load %.2f step %.2f", part(a, Load), part(a, Step));
    HOLDS(b.phase == Loading && part(b, Load) >= 5.7, "the frame in which the loading ends: %d load %.2f", b.phase, part(b, Load)); HOLDS(c.phase == Play && part(c, Step) >= 5.7, "play: step %.2f", part(c, Step));
}
// A game and a renderer as ring.cpp runs them (queue, lead, record before the hand-over). Long frames at known numbers: the picture that comes late must get the record with that delay.
static void match(int lead) {
    struct Rec_ { uint32_t frame; double work; }; std::mutex mx; std::condition_variable cv; std::vector<Rec_> q; uint32_t queued = 0, done = 0;
    const uint32_t kFrames = 60; struct Seen { uint32_t frame; Blame b; double ms; std::string text; }; std::vector<Seen> seen; std::atomic<bool> ready{false};
    std::thread renderer([&] {
        double last = 0, was = 0; ready = true;
        for (uint32_t n = 0; n < kFrames; ++n) {
            Rec_ r; { std::unique_lock l(mx); cv.wait(l, [&] { return !q.empty(); }); r = q.front(); q.erase(q.begin()); }
            { const InRenderer in; g.shown = r.frame; busy(r.work); const double t = wall(), idle = static_cast<double>(g.outside_us.load()) / 1000;
              if (last > 0 && t - last > 25) { const Picture p{g.shown, t - last, 0, 0, idle - was, 0, ""}; Record rec{}; const bool have = record_of(p.frame, rec); const Blame b = blame(p, have ? &rec : nullptr); seen.push_back({p.frame, b, p.ms, have ? text_of(p, rec) : "none"}); }
              last = t; was = idle; }
            { std::lock_guard l(mx); ++done; } cv.notify_all();
        }
    });
    while (!ready) {} adopt(); busy(5);
    for (uint32_t n = 0; n < kFrames; ++n) {
        { Scope a(Step); busy(4); if (n == 20) { Scope b(File); busy(60); } if (n == 40) { Scope b(Script); busy(60); } }
        frame_done(n, Play); { std::lock_guard l(mx); q.push_back({n, n == 30 ? 60.0 : 1.0}); ++queued; } cv.notify_all();
        const Wait w(Renderer, 0); std::unique_lock l(mx); cv.wait(l, [&] { return static_cast<int>(queued - done) <= lead; });
    }
    renderer.join(); bool file = false, script = false, draws = false;
    for (const Seen& s : seen) { printf("lead %d: %s\n", lead, s.text.c_str()); file |= s.frame == 20 && s.b.owner == File; script |= s.frame == 40 && s.b.owner == Script; draws |= s.frame == 30 && s.b.owner == Draws; }
    HOLDS(file, "frame 20 was late for a file"); HOLDS(script, "frame 40 was late for a script"); HOLDS(draws, "frame 30 was late for the renderer");
}
static void overflow() {
    adopt(); for (uint32_t n = 0; n < 20; ++n) frame_done(n, Play);
    Record r{}; HOLDS(!record_of(11, r), "frame 11 was written over by 19 and is still given"); HOLDS(record_of(12, r) && r.frame == 12, "frame 12"); HOLDS(!record_of(20, r), "frame 20 is not there yet");
    std::atomic<bool> end{false}; std::atomic<uint32_t> at{20}; uint64_t torn = 0, whole = 0;   // a reader that is too slow (6 behind) or too early (the record that is being written) gets nothing, never a mixture
    std::thread reader([&] { Record x{}; for (bool early = false; !end; early = !early) if (const uint32_t n = early ? at.load() + 1 : at.load() - 6; record_of(n, x)) { ++whole; torn += x.frame != n || x.reads != n || x.minor != n; } });
    Record w{}; for (uint32_t n = 20; n < 3000000; ++n) { w.frame = w.reads = w.minor = n; post(w); at.store(n, std::memory_order_relaxed); } end = true; reader.join();
    HOLDS(!torn, "%llu of %llu records torn", static_cast<unsigned long long>(torn), static_cast<unsigned long long>(whole)); printf("%llu records read while they were written over\n", static_cast<unsigned long long>(whole));
}
static void budget() {
    Budget b; Totals t{}; int64_t us = 1000000; uint32_t got = 0, hour[3] = {};
    for (int i = 0; i < 500; ++i, us += 50000) { const bool yes = b.take(us, 60); got += yes; t.count({Step, 50}, Play, 60, yes); } HOLDS(got >= 60 && got <= 66, "a bad half minute: %u lines", got);
    HOLDS(b.take(us, 400), "a frame of 400 ms after it has no line");
    for (int h = 0; h < 3; ++h) for (int i = 0; i < 3600; ++i, us += 1000000) { const bool yes = b.take(us, 60); hour[h] += yes; t.count({File, 50}, Loading, 60, yes); }
    HOLDS(hour[0] > 650 && hour[2] > 650 && hour[2] < 800, "lines in the hours 1 and 3 with a long frame every second: %u, %u", hour[0], hour[2]);
    us += 3600000000LL; got = 0; for (int i = 0; i < 100; ++i) got += b.take(us += 1000, 60); HOLDS(got == 60, "after a quiet hour: %u", got);
    char s[1400]; t.text(s, sizeof s, 50); printf("%s\n", s); uint32_t frames = 0; double ms = 0; for (int k = 0; k < kOwners; ++k) { frames += t.frames[k]; ms += t.ms[k]; }
    HOLDS(frames == 11300 && t.all == 11300 && ms > 677999 && ms < 678001 && strstr(s, "file 10800 (648000 ms), game step 500 (30000 ms)") && strstr(s, "in play 500 (30000 ms), loading 10800"), "%u frames, %.0f ms", frames, ms);
}
static u32 g_answer; static double g_delay, g_took; static u32 g_seen_esp;
static void fake(Cpu& c) { g_seen_esp = c.esp; g_took = busy(g_delay); c.eax = g_answer; }
static void shims() {
#ifdef _WIN32
    auto* low = static_cast<char*>(VirtualAlloc(reinterpret_cast<void*>(uintptr_t(0x20000000)), 65536, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
#else
    auto* low = static_cast<char*>(mmap(reinterpret_cast<void*>(uintptr_t(0x20000000)), 65536, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0));
#endif
    const u32 base = static_cast<u32>(reinterpret_cast<uintptr_t>(low)); static Cpu c{}; c.esp = base + 4096; char* const path = low + 100;
    const auto call_ = [&](Fn f, u32 answer, double ms, u32 a0, u32 a2 = 0) { m32(c.esp) = 0x00737B11; m32(c.esp + 4) = a0; m32(c.esp + 12) = a2; g_answer = answer; g_delay = ms; f(c); HOLDS(c.eax == answer && g_seen_esp == c.esp, "the shim got another esp or eax"); return g_took; };
    const Fn openA = round_import("kernel32", "CreateFileA", fake), openW = round_import("kernel32", "CreateFileW", fake), read = round_import("kernel32", "ReadFile", fake), shut = round_import("kernel32", "CloseHandle", fake),
             wait = round_import("kernel32", "WaitForSingleObject", fake), sound = round_import("fmodex", "?update@System@FMOD@@", fake), peek = round_import("user32", "PeekMessageA", fake);
    HOLDS(round_import("kernel32", "GetTickCount", fake) == fake && openA != fake && openA != openW, "the wrong imports have a thunk");
    strcpy(path, "early.mmod"); std::thread([&] { static Cpu o{}; o.esp = base + 8192; m32(o.esp + 4) = base + 100; g_answer = 0x44; g_delay = 0; openA(o); }).join();   // opened by another thread, read by the game's
    warm(); strcpy(path, "e:\\games\\battlestations pacific\\universe\\a_very_long_folder_name\\models\\x.mmod"); double file = call_(openA, 0x40, 1, base + 100), most;
    { Scope a(Step); Scope b(Load); file += most = call_(read, 1, 8, 0x40, 5000); file += call_(read, 1, 2, 0x44, 100); } const double waited = call_(wait, 0, 6, 0x99), music = call_(sound, 0, 4, 0), looked = call_(peek, 0, 3, 0); frame_done(1, Play); const Record r = get(1);
    HOLDS(r.reads == 2 && r.opens == 1 && r.bytes == 5100, "%u reads %u opens %llu bytes", r.reads, r.opens, static_cast<unsigned long long>(r.bytes)); HOLDS(about(part(r, File), file), "file %.2f", part(r, File)); HOLDS(part(r, Load) < 3, "load %.2f holds the file", part(r, Load));
    HOLDS(strlen(r.read_name) == kName - 1 && strstr(r.read_name, "models\\x.mmod"), "name '%s'", r.read_name); HOLDS(about(r.read_ns * 1e-6, most), "longest read %.2f", r.read_ns * 1e-6);
    HOLDS(about(part(r, Threads), waited) && r.wait_from == 0x00737B11 && r.wait_part == Threads, "wait %.2f from %08X", part(r, Threads), r.wait_from); HOLDS(about(part(r, Sound), music) && about(part(r, Window), looked), "sound %.2f window %.2f", part(r, Sound), part(r, Window));
    printf("%s\n", text_of({1, 60, 0, 0.3, 55, 0, " op7 1.0/304"}, r).c_str());
    call_(read, 1, 3, 0x44, 1); frame_done(2, Play); const Record r2 = get(2); HOLDS(!strcmp(r2.read_name, "early.mmod") && r2.reads == 1 && r2.wait_ns == 0, "frame 2: '%s', %u reads", r2.read_name, r2.reads);
    call_(shut, 1, 0, 0x44); call_(read, 1, 3, 0x44, 1); frame_done(3, Play); HOLDS(!get(3).read_name[0], "a closed file still gives its name: '%s'", get(3).read_name);
    m32(c.esp + 12) = 0; auto* w = gp<char16_t>(base + 100); for (int i = 0; u"wide.dat"[i]; ++i) w[i] = u"wide.dat"[i]; w[8] = 0; call_(openW, 0x50, 3, base + 100); frame_done(4, Play); HOLDS(!strcmp(get(4).read_name, "wide.dat"), "'%s'", get(4).read_name);
}
// G64_HITCH_PLANT as in the game: every part has a scope in every frame, the planted one gets the delay, the line names it
static void plant(const char* what) {
    adopt(); double last = 0; std::string line; uint32_t late = 0, right = 0;
    for (uint32_t n = 0; n < 25; ++n) {
        const uint64_t before = t_meter->planted; { Scope s(Step); busy(.5); for (uint8_t k = Script; k < kParts; ++k) { Scope a(static_cast<Part>(k)); busy(.05); } } frame_done(n, Play); const double t = wall();
        const Record r = get(n); const Picture p{n, last > 0 ? t - last : 1, 0, 0, last > 0 ? t - last : 1, 0, ""}; if (t_meter->planted != before) { ++late; const int o = blame(p, &r).owner; right += p.ms > 50 && o < kParts && !strncmp(what, name_of(o), strlen(name_of(o))); line = text_of(p, r); } last = t;
    }
    printf("%u late: %s\n", late, line.c_str()); HOLDS(late == 2 && right == 2, "planted %s, %u frames of 2 say so", what, right);
}
static void pages() {                                                      // pages:5000:10
    adopt(); uint32_t most = 0; for (uint32_t n = 0; n < 25; ++n) { { Scope s(Step); } frame_done(n, Play); const Record r = get(n); if (n) most = std::max(most, r.minor + r.major * 1000); }
    HOLDS(most >= 4900, "%u page faults seen of 5000 planted", most); printf("%u page faults\n", most);
}
static void cost() {
    const auto per = [](auto f) { double best = 1e9; for (int k = 0; k < 15; ++k) { const double t = wall(); for (int i = 0; i < 20000; ++i) f(); best = std::min(best, (wall() - t) * 1e6 / 20000); } return best; };
    const double off = per([] { Scope a(File); std::atomic_signal_fence(std::memory_order_seq_cst); }); adopt(); static uint32_t n;
    const double on_ = per([] { Scope a(File); std::atomic_signal_fence(std::memory_order_seq_cst); }), wait = per([] { Wait a(Threads, 1); }), frame = per([] { frame_done(n++, Play); });
    uint32_t a, b; static uint32_t a_, b_; const double fault = per([] { faults(a_, b_); }); (void)a; (void)b;
    printf("scope %.1f ns, other thread %.1f ns, wait %.1f ns, end of a frame %.0f ns (page faults %.0f of it)\n", on_, off, wait, frame, fault);
    HOLDS(on_ < 80, "a scope takes %.1f ns", on_); HOLDS(off < 10, "on another thread %.1f ns", off); HOLDS(wait < 120, "a wait %.1f ns", wait); HOLDS(frame < 10000, "the end of a frame %.0f ns", frame);
}
int main(int n, char** a) {
    const std::string w = n > 1 ? a[1] : "";
    if (w == "nest") nest(); else if (w == "thread") other_thread(); else if (w == "phases") phases(); else if (w == "match") match(atoi(a[2])); else if (w == "overflow") overflow(); else if (w == "budget") budget();
    else if (w == "shims") shims(); else if (w == "plant") plant(a[2]); else if (w == "pages") pages(); else if (w == "cost") cost(); else return 9;
    return g_bad ? 1 : 0;
}
