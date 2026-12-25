// win_shim_impl.cpp (linux_native R3) - the out-of-line parts of win_shim.h
#include "win_shim.h"
#include <atomic>
#include <dlfcn.h>
// HWND on DXVK-native is an SDL_Window*. SDL2 is loaded by whoever made the window (bsp_native through dlopen); look it up there.
BOOL GetClientRect(HWND w, RECT* r) {
    *r = {0, 0, 0, 0}; if (!w) return FALSE;
    // SDL_GetWindowSizeInPixels came with SDL 2.26. Ubuntu 22.04 has 2.0.20: there the rect stayed 0 x 0, so the present pass drew into a 1 x 1 viewport with
    // an empty scissor (black picture) and a resize was never seen (lxparity 24.12). The Vulkan call gives the same pixels since 2.0.6; the plain size is
    // right wherever a point is a pixel. Not kept when nothing was found: SDL2 may be loaded later.
    using Fn = void (*)(void*, int*, int*); static std::atomic<Fn> known{nullptr}; Fn fn = known.load();
    if (!fn) {
        for (const char* name : {"SDL_GetWindowSizeInPixels", "SDL_Vulkan_GetDrawableSize", "SDL_GetWindowSize"}) if ((fn = (Fn)dlsym(RTLD_DEFAULT, name))) break;
        if (!fn) { winshim::absent("GetClientRect without SDL2"); return FALSE; }
        known = fn;
    }
    int x = 0, y = 0; fn(w, &x, &y); r->right = x; r->bottom = y; return TRUE;
}
// Scroll Lock shows / hides the performance panel, as on Windows. SDL keeps the key table for the life of the program; the game's own event loop fills it.
SHORT GetAsyncKeyState(int vk) {
    if (vk != VK_SCROLL) return 0; constexpr int kScanScrollLock = 71;   // SDL_SCANCODE_SCROLLLOCK
    using Fn = const uint8_t* (*)(int*); static std::atomic<Fn> known{nullptr}; if (!known.load()) known = (Fn)dlsym(RTLD_DEFAULT, "SDL_GetKeyboardState");
    if (!known.load()) return 0; int n = 0; const uint8_t* k = known.load()(&n); return k && n > kScanScrollLock && k[kScanScrollLock] ? (SHORT)0x8000 : (SHORT)0;
}
HWND GetForegroundWindow() {
    using Fn = void* (*)(); static std::atomic<Fn> known{nullptr}; if (!known.load()) known = (Fn)dlsym(RTLD_DEFAULT, "SDL_GetKeyboardFocus");
    return known.load() ? (HWND)known.load()() : nullptr;
}
// the numbers of the performance panel
BOOL GetSystemTimes(FILETIME* idle, FILETIME* kernel, FILETIME* user) {
    FILE* f = fopen("/proc/stat", "r"); if (!f) return FALSE;
    unsigned long long u = 0, n = 0, s = 0, i = 0, io = 0, irq = 0, soft = 0, steal = 0;
    const int k = fscanf(f, "cpu %llu %llu %llu %llu %llu %llu %llu %llu", &u, &n, &s, &i, &io, &irq, &soft, &steal); fclose(f); if (k < 4) return FALSE;
    static const unsigned long long unit = 10000000ull / (unsigned long long)std::max<int64_t>(1, sysconf(_SC_CLK_TCK));   // 100 ns
    const auto put = [](FILETIME* o, unsigned long long v) { if (o) *o = {(DWORD)(v * unit), (DWORD)(v * unit >> 32)}; };
    put(idle, i + io); put(kernel, s + irq + soft + steal + i + io); put(user, u + n); return TRUE;
}
BOOL QueryProcessCycleTime(HANDLE p, ULONG64* out) {   // processor time since the last call, turned into ticks with the tick rate of that same stretch
    if (p != GetCurrentProcess() || !out) return FALSE;
    static std::mutex m; static ULONG64 sum = 0, tsc0 = 0; static double wall0 = 0, cpu0 = 0; std::lock_guard<std::mutex> l(m);
    timespec c, w; if (clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &c) || clock_gettime(CLOCK_MONOTONIC, &w)) return FALSE;
    const ULONG64 tsc = __rdtsc(); const double wall = w.tv_sec + w.tv_nsec * 1e-9, cpu = c.tv_sec + c.tv_nsec * 1e-9;
    if (tsc0 && wall > wall0 && tsc > tsc0 && cpu > cpu0) sum += (ULONG64)((cpu - cpu0) * ((double)(tsc - tsc0) / (wall - wall0)));
    tsc0 = tsc; wall0 = wall; cpu0 = cpu; *out = sum; return TRUE;
}
static double nvidiaBusy(const std::string& name) {   // the driver's own library, found at run time; the card of that name, else the only one
    struct Rates { unsigned gpu, memory; };
    static int (*rates)(void*, Rates*); static int (*nameOf)(void*, char*, unsigned); static const std::vector<void*> cards = [] {
        std::vector<void*> v; void* lib = dlopen("libnvidia-ml.so.1", RTLD_NOW | RTLD_LOCAL); if (!lib) return v;
        const auto init = (int (*)())dlsym(lib, "nvmlInit_v2"); const auto count = (int (*)(unsigned*))dlsym(lib, "nvmlDeviceGetCount_v2"); const auto at = (int (*)(unsigned, void**))dlsym(lib, "nvmlDeviceGetHandleByIndex_v2");
        rates = (int (*)(void*, Rates*))dlsym(lib, "nvmlDeviceGetUtilizationRates"); nameOf = (int (*)(void*, char*, unsigned))dlsym(lib, "nvmlDeviceGetName"); unsigned n = 0;
        if (!init || !count || !at || !rates || !nameOf || init() || count(&n)) return v; for (unsigned i = 0; i < n; i++) if (void* d = nullptr; !at(i, &d)) v.push_back(d); return v;
    }();
    void* card = cards.size() == 1 ? cards[0] : nullptr; for (void* d : cards) { char b[128] = {}; if (!card && !nameOf(d, b, sizeof b) && name == b) card = d; }
    Rates r{}; return card && !rates(card, &r) ? (double)r.gpu : -1;
}
double winshim::gpuBusy(const WCHAR* wname, unsigned device, const char* drm) {
    const std::string name = narrow(wname); if (name.find("NVIDIA") != std::string::npos) return nvidiaBusy(name);   // DXVK gives NVIDIA cards an AMD number, the name stays
    double only = -1; int n = 0;
    for (int i = 0; i < 16; i++) {   // amdgpu: a file per card
        const std::string dir = std::string(drm) + "/card" + std::to_string(i) + "/device/"; unsigned id = 0, busy = 0;
        FILE* f = fopen((dir + "gpu_busy_percent").c_str(), "r"); if (!f) continue; const bool ok = fscanf(f, "%u", &busy) == 1; fclose(f); if (!ok) continue;
        if (FILE* d = fopen((dir + "device").c_str(), "r")) { if (fscanf(d, "%x", &id) != 1) id = 0; fclose(d); }
        if (id == device) return busy; only = busy; n++;
    }
    return n == 1 && name.find("AMD") != std::string::npos ? only : -1;
}
BOOL GetProcessMemoryInfo(HANDLE p, PROCESS_MEMORY_COUNTERS* c, DWORD size) {
    if (p != GetCurrentProcess() || !c || size < sizeof *c) return FALSE; FILE* f = fopen("/proc/self/statm", "r"); if (!f) return FALSE;
    unsigned long long total = 0, rss = 0, shared = 0; const int k = fscanf(f, "%llu %llu %llu", &total, &rss, &shared); fclose(f); if (k != 3) return FALSE;
    const SIZE_T page = (SIZE_T)sysconf(_SC_PAGESIZE), own = (SIZE_T)(rss > shared ? rss - shared : 0) * page;   // no "committed" count here: what the process alone holds
    memset(c, 0, size); c->cb = size; c->WorkingSetSize = (SIZE_T)rss * page; c->PagefileUsage = own;
    if (size >= sizeof(PROCESS_MEMORY_COUNTERS_EX)) ((PROCESS_MEMORY_COUNTERS_EX*)c)->PrivateUsage = own; return TRUE;
}
// named mappings of this process (see win_shim.h)
#include <map>
#include <sys/mman.h>
namespace { struct Mapping { void* p; size_t n; }; std::mutex g_mapLock; std::map<std::string, Mapping*>& maps() { static std::map<std::string, Mapping*> m; return m; } }
HANDLE CreateFileMappingA(HANDLE file, void*, DWORD, DWORD hi, DWORD lo, const char* name) {
    if (file != INVALID_HANDLE_VALUE) { winshim::absent("CreateFileMappingA of a file"); return nullptr; }
    const size_t n = (size_t)hi << 32 | lo; std::lock_guard<std::mutex> l(g_mapLock); if (name) { auto f = maps().find(name); if (f != maps().end()) return (HANDLE)f->second; }
    void* p = mmap(nullptr, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); if (p == MAP_FAILED) return nullptr;
    auto* m = new Mapping{p, n}; maps()[name ? std::string(name) : "#" + std::to_string((uintptr_t)m)] = m; return (HANDLE)m;
}
HANDLE OpenFileMappingA(DWORD, BOOL, const char* name) {
    std::lock_guard<std::mutex> l(g_mapLock); auto f = name ? maps().find(name) : maps().end(); if (f != maps().end()) return (HANDLE)f->second;
    if (name && strncmp(name, "Local\\bsp_fp_", 13)) winshim::absent("OpenFileMappingA (shared memory of another process)"); return nullptr;   // bsp_fp_: asked every frame until it exists
}
LPVOID MapViewOfFile(HANDLE h, DWORD, DWORD, DWORD lo, SIZE_T) {
    if (!h) return nullptr; std::lock_guard<std::mutex> l(g_mapLock); for (auto& [k, m] : maps()) if ((HANDLE)m == h) return (uint8_t*)m->p + lo; return nullptr;
}
// named events of this process (win_shim.h CreateEventW): one object per name, made with the state of whoever asks first, never deleted.
// bsp_named_event / bsp_named_event_op: the same objects for code built without win_shim.h (the game's C++ rows: clean/own/menu/options/
// perf_overlay_option.cpp, which declares them weak and keeps its own flag in a program without the renderer).
namespace { std::mutex g_eventLock; std::map<std::string, winshim::Event*>& events() { static std::map<std::string, winshim::Event*> m; return m; } }
static winshim::Event* namedEventA(const std::string& name, BOOL manual, BOOL initial) {
    std::lock_guard<std::mutex> l(g_eventLock); winshim::Event*& e = events()[name];
    if (!e) { e = new winshim::Event; e->magic = 0; e->manual = manual; e->set = initial; }   // magic 0: CloseHandle leaves it (other holders keep using it)
    return e;
}
winshim::Event* winshim::namedEvent(const LPCWSTR name, BOOL manual, BOOL initial) { return namedEventA(winshim::narrow(name), manual, initial); }
extern "C" __attribute__((visibility("default"))) void* bsp_named_event(const char* name, int manualReset, int initialState) {
    return name && *name ? namedEventA(name, manualReset ? TRUE : FALSE, initialState ? TRUE : FALSE) : nullptr;
}
extern "C" __attribute__((visibility("default"))) int bsp_named_event_op(void* event, int op) {
    if (!event) return 0;
    if (op == 1) return SetEvent((HANDLE)event) ? 1 : 0;
    if (op == 2) return ResetEvent((HANDLE)event) ? 1 : 0;
    auto* e = (winshim::Event*)event; std::lock_guard<std::mutex> l(e->m); return e->set ? 1 : 0;   // a look, without taking an auto-reset event
}
