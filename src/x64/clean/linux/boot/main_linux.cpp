// main_linux.cpp - the Linux boot (here, not in boot/: build.py compiles every boot/*.cpp into boot.exe) (plan L1, docs/proposals/linux_native_plan.md): boot/main.cpp's order of work in a native Linux program.
//   bsp_boot            env: G64_BASE (game folder), G64_OVERLAY (writes), G64_GUEST (bsp_guest.exe; default next to the program), G64_ARGS (the game's command line, e.g. "skipLogos"),
//                       G64_LIMIT (seconds, the run ends by itself), G64_STOP=<hex VA> (end the run when the guest enters that function),
//                       G64_IMPORT_ORDER=1 (log the first call of every import), G64_IMPORT_SURVEY=1 (an import without a shim returns 0 instead of stopping)
// Today it runs the exe's own code only (no C++ rows: clean/replace.cpp is not linked, every function is the translation) with the imports
// that have a Linux shim. The first import without one stops the run and names itself: "STOP: import without shim: <dll>!<name>, called
// from <VA>" - that line is the M1 progress meter (plan §1). Not here yet: paths_init (L3), the renderer ring (L4), sound (L6), the launcher.
#include "../../../runtime/guest.h"
#include "../../../runtime/quit.h"
#include "../../../runtime/async_log.h"
#include "../../lowstack.h"
#if defined(BOOT_ROWS)
#include "../../own/shared/handles.h"
#endif
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <csignal>
#include <chrono>
#include <atomic>
#include <ucontext.h>
#include <pthread.h>
#include <thread>
#include <sys/mman.h>
#include <string>
namespace x32 {
void load_image(const char* path); void bind_imports(); int patches_gate(bool); void patches_args(const char*); void boot_marks(); void boot_stop(u32);
void paths_init(const wchar_t* base, const wchar_t* overlay); void boot_report(const char* why); const std::string& home(); void host_stacks_report(); extern std::string g_args; extern void (*g_exit)(u32);
extern std::string g_exe_path;                                            // imports/imp_kernel32.cpp (L2) owns g_args, g_exit, g_exe_path
#if defined(BOOT_ROWS)
void replace_install();                                                  // clean/replace.cpp (rows.a): the player's C++ rows by replace.ini
void engine_log();                                                       // boot/engine_log.cpp (rows.a): Lua's print -> engine.log, as on Windows
__attribute__((weak)) bool sound_stop(u32 ms);                           // imports/imp_fmod.cpp
namespace gfx { __attribute__((weak)) void report(); }                   // d3d9/facade.cpp: the counts of the drawing calls at the end of the log
#else
bool rep_on(const char*, u32) { return false; }                         // without rows.a: no row is on
#endif
extern int (*g_import_words)(const char* key, bool& is_cdecl);              // runtime/rt.cpp: G64_IMPORT_SURVEY
__attribute__((weak)) void test_load_linux(); __attribute__((weak)) void test_after();   // test_linux.cpp (linux_m5, M5/M6): G64_TEST mission driver
}
#include <cstring>
namespace {
struct Words { const char* key; int words; bool is_cdecl; };
const Words kWords[] = {
#include "import_args.inc"
};
int import_words(const char* key, bool& cd) { for (const Words& w : kWords) if (!std::strcmp(w.key, key)) { cd = w.is_cdecl; return w.words; } return -1; }
}
using namespace x32;
// G64_SAMPLE: capture the interrupted x86-64 PC only. The sampler owns all I/O.
static std::atomic<uintptr_t> sample_pc{0};
static_assert(std::atomic<uintptr_t>::is_always_lock_free);
static void sample_sig(int, siginfo_t*, void* context) {
    sample_pc.store(static_cast<ucontext_t*>(context)->uc_mcontext.gregs[REG_RIP], std::memory_order_relaxed);
}
static void sample_start() {
    const char* s = std::getenv("G64_SAMPLE");
    if (!s || !*s) return;
    const int sec = std::atoi(s);
    struct sigaction action{};
    action.sa_sigaction = sample_sig;
    action.sa_flags = SA_SIGINFO | SA_RESTART;
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGUSR2, &action, nullptr)) return;
    std::thread([sec, mainThread = pthread_self()] {
        for (;;) {
            std::this_thread::sleep_for(std::chrono::seconds(sec > 0 ? sec : 2));
            sample_pc.store(0);  // discard late samples from the previous interval
            if (pthread_kill(mainThread, SIGUSR2)) return;
            for (int i = 0; i < 100; ++i) {
                if (auto pc = sample_pc.exchange(0)) {
                    std::fprintf(stderr, "SAMPLE %lx\n", static_cast<unsigned long>(pc));
                    break;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        }
    }).detach();
}
// KUSER_SHARED_DATA at 0x7FFE0000, as Windows maps it into every process: the exe reads it directly (patch CACHEGUARD at 00CE1C00 takes
// InterruptTime at 0x7FFE0008 as its clock). The page is a segment of this program (boot.mk --section-start): the kernel maps it before it places the
// heap. An mmap here came too late: the heap lies at a random place in the 1 GB above the program, about 1 start in 900 on this page (sweep146, USDA).
// So it is there before the guest memory is reserved (the reservation leaves it out). kuser_page_check.py looks at every linked program. Kept up to date
// every millisecond by a thread: InterruptTime (+0x08, 100 ns since start), SystemTime (+0x14, 100 ns since 1601, UTC), TickCount (+0x320, ms
// in the KSYSTEM_TIME form), the Windows version words (6.2, as GetVersionExA says).
alignas(0x1000) __attribute__((section(".kuser_page"), used)) unsigned char g_kuser_page[0x1000] = {};
static void kuser_start() {
    volatile unsigned char* const b = g_kuser_page;
    if (reinterpret_cast<uintptr_t>(b) != 0x7FFE0000) { glog("KUSER_SHARED_DATA: linked at %p, not at 7FFE0000 (boot.mk --section-start)", (const void*)g_kuser_page); std::abort(); }
    auto w32 = [b](unsigned o, uint32_t v) { *reinterpret_cast<volatile uint32_t*>(b + o) = v; };
    auto ktime = [w32](unsigned o, uint64_t t) { w32(o + 8, uint32_t(t >> 32)); w32(o, uint32_t(t)); w32(o + 4, uint32_t(t >> 32)); };   // High2Time, LowPart, High1Time (the reader checks High1 == High2)
    w32(0x04, 0x0FA00000);                                               // TickCountMultiplier
    w32(0x26C, 6); w32(0x270, 2); w32(0x260, 9200);                      // NtMajorVersion, NtMinorVersion, NtBuildNumber
    const auto t0 = std::chrono::steady_clock::now();
    auto tick = [=] {
        const uint64_t up = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - t0).count() / 100;
        const uint64_t sys = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now().time_since_epoch()).count() / 100 + 116444736000000000ull;
        ktime(0x08, up); ktime(0x14, sys); ktime(0x320, up / 10000); w32(0x00, uint32_t(up / 10000));   // +0: TickCountLowDeprecated
    };
    tick(); std::thread([tick] { for (;;) { std::this_thread::sleep_for(std::chrono::milliseconds(1)); tick(); } }).detach();
}
#if defined(BOOT_ROWS)
static void on_exit_(u32 code) { glog("the game ends with code %u", code); if (gfx::report) gfx::report(); }
#else
static void on_exit_(u32 code) { glog("the game ends with code %u", code); }
#endif
static u64 guest_main(void*) {
    Cpu* c = attach("main", 0x400000); const u32 entry = 0x400000 + m32(0x400000 + m32(0x40003C) + 40); glog("entry %08X", entry);
    u32 r = 0; try { if (core_fn(entry)) r = gcall(*c, entry); else gstop(c, "entry %08X has no translation", entry); } catch (const Resume& e) { gstop(c, "landing %08X: its function is not on the stack", e.va); }
    glog("entry returned %u", r); return r;
}
// lxcache 23.12: G64_SHADER_CHECK=<analysis folder>: no game, no window: every shader the renderer of this program can ask for is looked up in the
// shader cache (BSP_SHADER_CACHE_DIR; renderer/src/host_dx11/shader_sweep.inl). Log: G64_SHADER_CHECK_LOG (absolute path); BSP_SHADER_NEED = the list.
// Exit 0 = complete, 1 = a shader is missing (named), 3 = this program has no renderer. The package step runs it (tools/linux_pkg/pack.py).
extern "C" __attribute__((weak)) int r4_shader_dump(const wchar_t* analysis, const wchar_t* log);
static int shader_check(const char* analysis) {
    auto w = [](const char* s) { std::wstring r; while (s && *s) r += (wchar_t)(unsigned char)*s++; return r; };
    if (!r4_shader_dump) { printf("SHADER SWEEP FAIL: no renderer in this program\n"); return 3; }
    const char* log = std::getenv("G64_SHADER_CHECK_LOG"); return r4_shader_dump(w(analysis).c_str(), log && *log ? w(log).c_str() : nullptr) ? 1 : 0;
}
int main() {
   if (const char* a = std::getenv("G64_SHADER_CHECK"); a && *a) { const int r = shader_check(a); alog::flush(); fflush(nullptr); _exit(r); }
    glog("boot (Linux)");
#if defined(BOOT_ROWS)
    // boot/main.cpp: a fault of the owner memory ends the run with a STOP line that names it, profiles and saves closed first (gstop). Without this
    // ownerStop wrote to stderr and aborted: nothing in guest64.log, nothing for the player (lxparity 24.12; tests/lx_boot)
    game::ownerSink() = [](const char* text, bool fatal) { if (fatal) gstop(nullptr, "%s", text); glog("%s", text); };
    game::ownerHeapStart();
#endif
    sample_start(); kuser_start();
    {   // the Windows environment words the game reads (GetEnvironmentStrings / _dupenv_s give the guest this process's environment): NUMBER_OF_PROCESSORS
        // (FrameJobPool_ReadProcessorEnvironment: atoi of a missing value = CRT invalid parameter C000000D), at most 14 here (big: <= 14 threads)
        const long n = sysconf(_SC_NPROCESSORS_ONLN); const std::string np = std::to_string(n < 1 ? 1 : n > 14 ? 14 : n);
        setenv("NUMBER_OF_PROCESSORS", np.c_str(), 0); setenv("OS", "Windows_NT", 0); setenv("PROCESSOR_ARCHITECTURE", "x86", 0); setenv("SystemRoot", "C:\\Windows", 0); setenv("windir", "C:\\Windows", 0);
        if (!std::getenv("USERNAME")) setenv("USERNAME", std::getenv("USER") ? std::getenv("USER") : "player", 0);
    }
    const char* lim = std::getenv("G64_LIMIT"); quit_watch(lim ? (u32)std::atoi(lim) : 0, boot_report);
    quit_add("memory report", gpages_report); quit_add("stack report", host_stacks_report);
#if defined(BOOT_ROWS)
    if (sound_stop) quit_add("sound and films", [] { sound_stop(1500); });   // the device is closed in order: no crackle at the end
#endif
    g_import_words = import_words; load_image(""); bind_imports(); patches_gate(false);
    const char* args = std::getenv("G64_ARGS"); g_args = args ? args : ""; patches_args(g_args.c_str());
    if (const char* s = std::getenv("G64_STOP")) boot_stop((u32)std::strtoul(s, nullptr, 16));
#if defined(BOOT_ROWS)
    engine_log();
#endif
    if (test_load_linux) test_load_linux();
#if defined(BOOT_ROWS)
    replace_install();
#endif
    boot_marks();
    if (test_after) test_after();
    {   // L3: G64_BASE = the game folder (read only, ext4, any case), G64_OVERLAY = where writes go (default ~/.local/share/bsp)
        const char* b = std::getenv("G64_BASE"); const char* o = std::getenv("G64_OVERLAY"); if (!b || !*b) gstop(nullptr, "G64_BASE (the game folder) is not set");
        auto w = [](const char* s) { std::wstring r; while (s && *s) r += (wchar_t)(unsigned char)*s++; return r; };   // UTF-8 bytes as wide, as paths_init takes them
        paths_init(w(b).c_str(), w(o).c_str());
    }
    g_exit = on_exit_;
    const u32 size = 0x1000000, st = gpages(size); if (!st || !low_stack(gp(st), size)) gstop(nullptr, "no low stack for the guest");
    const u32 r = (u32)run_low(gp(st), size, guest_main, nullptr); quit_all(r, "the game's entry point returned");
}
