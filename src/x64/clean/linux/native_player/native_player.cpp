// native_player.cpp - the native Linux player, first part: platform (SDL2 window + input, or headless), renderer backend (Vulkan or null) and
// the frame hook of the Linux host. bsp_native = the Linux host's objects (the player's C++ rows, linux_sim.mk) + this file + render_vulkan.cpp:
//   ./bsp_native serve     (SNAP=<snapshot> SERVE_FRAMES=n ... as ./sim serve; under Xvfb: xvfb-run -a ./bsp_native serve)
// A thread of its own owns the window and the card from the first frame on (see "booting" below); the host's serve loop hands it every frame (bsp_native_frame, called by
// bsp_linux_sim.cpp serveFrames) and waits until it is shown (NATIVE_SYNC=0: does not wait, frames may be dropped).
// env: NATIVE_VIDEO=sdl|headless (default sdl, falls back to headless), NATIVE_RENDER=vulkan|null (default vulkan, falls back to null),
//      NATIVE_W/NATIVE_H (1280x720), NATIVE_GPU=<device name part>, NATIVE_PPM=<file> (the first frame as the card holds it; default
//      native_first_frame.ppm), NATIVE_PLANT=blank (a fault put in on purpose: the game's state does not reach the picture; the check must FAIL).
// Log lines start with "native:"; the check (native_check.sh) reads "native: boot", "native: first frame", "native: end".
#include "native.h"
#include "native_input.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <sys/mman.h>
#include <unistd.h>
#include <memory>
#include <mutex>
#include <thread>
#include <type_traits>

namespace native {
uint64_t hashOf(const uint32_t* p, size_t n) {
    uint64_t h = 1469598103934665603ull;
    for (size_t i = 0; i < n; ++i) { h ^= p[i]; h *= 1099511628211ull; }
    return h;
}
namespace {
const char* env(const char* name, const char* otherwise) { const char* v = std::getenv(name); return v && *v ? v : otherwise; }
double msSince(std::chrono::steady_clock::time_point t) { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count(); }

// ---- SDL2 through dlopen: the few calls used, with the ABI of SDL 2.0.x (stable since 2.0.0). No SDL headers needed (big has none).
struct Sdl {
    int (*Init)(uint32_t); const char* (*GetError)(); void* (*CreateWindow)(const char*, int, int, int, int, uint32_t); void (*DestroyWindow)(void*);
    int (*PollEvent)(void*); void (*Quit)(); const char* (*GetCurrentVideoDriver)(); void (*GetVersion)(uint8_t*);
    int (*VulkanGetInstanceExtensions)(void*, unsigned*, const char**); int (*VulkanCreateSurface)(void*, void*, uint64_t*); void (*VulkanGetDrawableSize)(void*, int*, int*);
    int (*InitSubSystem)(uint32_t) = nullptr; void* (*GameControllerOpen)(int) = nullptr; void* (*GameControllerGetJoystick)(void*) = nullptr; int (*JoystickInstanceID)(void*) = nullptr;   // controllers (P2): optional
    bool load(std::string& why) {
        void* lib = dlopen("libSDL2-2.0.so.0", RTLD_NOW | RTLD_LOCAL);
        if (!lib) { why = std::string("no SDL2 (libSDL2-2.0.so.0): ") + dlerror(); return false; }
        bool ok = true;
        const auto get = [&](auto& f, const char* n) { f = reinterpret_cast<std::remove_reference_t<decltype(f)>>(dlsym(lib, n)); if (!f) { ok = false; why += std::string(" missing ") + n; } };
        get(Init, "SDL_Init"); get(GetError, "SDL_GetError"); get(CreateWindow, "SDL_CreateWindow"); get(DestroyWindow, "SDL_DestroyWindow");
        get(PollEvent, "SDL_PollEvent"); get(Quit, "SDL_Quit"); get(GetCurrentVideoDriver, "SDL_GetCurrentVideoDriver"); get(GetVersion, "SDL_GetVersion");
        get(VulkanGetInstanceExtensions, "SDL_Vulkan_GetInstanceExtensions"); get(VulkanCreateSurface, "SDL_Vulkan_CreateSurface"); get(VulkanGetDrawableSize, "SDL_Vulkan_GetDrawableSize");
        const auto opt = [&](auto& f, const char* n) { f = reinterpret_cast<std::remove_reference_t<decltype(f)>>(dlsym(lib, n)); };
        opt(InitSubSystem, "SDL_InitSubSystem"); opt(GameControllerOpen, "SDL_GameControllerOpen"); opt(GameControllerGetJoystick, "SDL_GameControllerGetJoystick"); opt(JoystickInstanceID, "SDL_JoystickInstanceID");
        return ok;
    }
};
constexpr uint32_t kInitVideo = 0x20, kInitGameController = 0x2000, kWindowShown = 0x4, kWindowVulkan = 0x10000000, kPosUndefined = 0x1FFF0000;
constexpr uint32_t kEventQuit = 0x100, kEventKeyDown = 0x300;

class SdlPlatform final : public Platform {
public:
    bool open(int w, int h, std::string& why) {
        if (!sdl.load(why)) return false;
        if (sdl.Init(kInitVideo) != 0) { why = std::string("SDL_Init(video): ") + sdl.GetError(); return false; }
        win = sdl.CreateWindow("Battlestations Pacific (native Linux)", kPosUndefined, kPosUndefined, w, h, kWindowShown | kWindowVulkan);
        if (!win) { why = std::string("SDL_CreateWindow: ") + sdl.GetError(); sdl.Quit(); return false; }
        uint8_t v[3] = {}; sdl.GetVersion(v);
        label = "sdl2 " + std::string(sdl.GetCurrentVideoDriver() ? sdl.GetCurrentVideoDriver() : "?") + " (" + std::to_string(v[0]) + "." + std::to_string(v[1]) + "." + std::to_string(v[2]) + ")";
        width = w; height = h;
        // controllers (P2): SDL_CONTROLLERDEVICEADDED comes for every pad already plugged in; native_input opens it and gives it a slot
        pads = sdl.InitSubSystem && sdl.GameControllerOpen && sdl.InitSubSystem(kInitGameController) == 0;
        if (pads) { padSdl = &sdl; input::setPadOpen(sdl.GameControllerOpen, [](void* c) { return padSdl->JoystickInstanceID(padSdl->GameControllerGetJoystick(c)); }); }
        return true;
    }
    ~SdlPlatform() override { if (win) { sdl.DestroyWindow(win); sdl.Quit(); } }
    const char* name() const override { return label.c_str(); }
    bool window() const override { return true; }
    void size(int& w, int& h) const override { w = width; h = height; if (sdl.VulkanGetDrawableSize) sdl.VulkanGetDrawableSize(win, &w, &h); }
    std::vector<const char*> vulkanExtensions() override {
        unsigned n = 0; sdl.VulkanGetInstanceExtensions(win, &n, nullptr);
        std::vector<const char*> names(n); if (n) sdl.VulkanGetInstanceExtensions(win, &n, names.data());
        return names;
    }
    bool vulkanSurface(void* instance, uint64_t& surface) override { return sdl.VulkanCreateSurface(win, instance, &surface) != 0; }
    bool pump() override {
        alignas(8) uint8_t e[64];
        while (sdl.PollEvent(e)) {
            uint32_t type; std::memcpy(&type, e, 4);
            if (type == kEventQuit) closed = true;
            else if (type == kEventKeyDown) ++pressed;
            input::feedSdlEvent(e);                                       // keyboard, mouse, pads, focus -> the game's DirectInput / XInput answers (native_input.h)
        }
        return !closed;
    }
    int keys() const override { return pressed; }

private:
    Sdl sdl{}; void* win = nullptr; std::string label; int width = 0, height = 0, pressed = 0; bool closed = false, pads = false;
    static inline Sdl* padSdl = nullptr;
};
class Headless final : public Platform {
public:
    Headless(int w, int h) : width(w), height(h) {}
    const char* name() const override { return "headless"; }
    bool window() const override { return false; }
    void size(int& w, int& h) const override { w = width; h = height; }
    std::vector<const char*> vulkanExtensions() override { return {}; }
    bool vulkanSurface(void*, uint64_t&) override { return false; }
    bool pump() override { return true; }
    int keys() const override { return 0; }
private:
    int width, height;
};
class Null final : public Backend {
public:
    const char* name() const override { return "null"; }
    std::string device() const override { return "cpu"; }
    bool start(Platform& p, std::string&) override { p.size(w, h); return true; }
    int width() const override { return w; }
    int height() const override { return h; }
    bool frame(const Picture& pic, std::vector<uint32_t>* readBack, std::string&) override { if (readBack) *readBack = pic.px; return true; }
private:
    int w = 0, h = 0;
};

// ---- the picture of a served frame until the r4 consumer draws the game's own: a chart of the sea seen from above, ships white, planes
// yellow, shots red; the area is fitted to the first frame and kept, so movement shows. A bar at the top grows with the frame number.
constexpr uint32_t kSea = 0xFF1E3A5Fu, kGrid = 0xFF2B4C78u, kShip = 0xFFFFFFFFu, kPlane = 0xFFFFD040u, kShot = 0xFFFF4040u, kBar = 0xFF60C060u;
struct Chart { bool fitted = false; float x0 = 0, z0 = 0, scale = 1; };
void drawChart(Picture& pic, Chart& c, const std::vector<Dot>& dots, int frame) {
    std::fill(pic.px.begin(), pic.px.end(), kSea);
    for (int y = 0; y < pic.h; y += 64) for (int x = 0; x < pic.w; ++x) pic.px[size_t(y) * pic.w + x] = kGrid;
    for (int x = 0; x < pic.w; x += 64) for (int y = 0; y < pic.h; ++y) pic.px[size_t(y) * pic.w + x] = kGrid;
    if (!c.fitted && !dots.empty()) {
        float a = dots[0].x, b = dots[0].x, d = dots[0].z, e = dots[0].z;
        for (const Dot& t : dots) { a = std::min(a, t.x); b = std::max(b, t.x); d = std::min(d, t.z); e = std::max(e, t.z); }
        const float span = std::max({b - a, e - d, 100.0f}) * 1.2f;
        c.scale = std::min(pic.w, pic.h) / span; c.x0 = (a + b) / 2; c.z0 = (d + e) / 2; c.fitted = true;
    }
    for (const Dot& t : dots) {
        const int cx = pic.w / 2 + static_cast<int>((t.x - c.x0) * c.scale), cy = pic.h / 2 - static_cast<int>((t.z - c.z0) * c.scale);
        const int r = t.kind == 1 ? 3 : t.kind == 2 ? 2 : 1; const uint32_t color = t.kind == 1 ? kShip : t.kind == 2 ? kPlane : kShot;
        for (int y = cy - r; y <= cy + r; ++y) for (int x = cx - r; x <= cx + r; ++x)
            if (x >= 0 && y >= 0 && x < pic.w && y < pic.h) pic.px[size_t(y) * pic.w + x] = color;
    }
    const int bar = std::min(pic.w, frame * 4);
    for (int y = 0; y < 6 && y < pic.h; ++y) for (int x = 0; x < bar; ++x) pic.px[size_t(y) * pic.w + x] = kBar;
}
bool writePpm(const char* path, const Picture& pic, const std::vector<uint32_t>& px) {
    FILE* f = std::fopen(path, "wb");
    if (!f) return false;
    std::fprintf(f, "P6\n%d %d\n255\n", pic.w, pic.h);
    std::vector<uint8_t> row(size_t(pic.w) * 3);
    for (int y = 0; y < pic.h; ++y) {
        for (int x = 0; x < pic.w; ++x) { const uint32_t v = px[size_t(y) * pic.w + x]; row[x * 3] = (v >> 16) & 0xFF; row[x * 3 + 1] = (v >> 8) & 0xFF; row[x * 3 + 2] = v & 0xFF; }
        std::fwrite(row.data(), 1, row.size(), f);
    }
    return std::fclose(f) == 0;
}

// ---- the program break must not grow into the guest's addresses. bsp_native is linked at 0x70000000 (no PIE), so glibc's brk heap starts
// right after it, below 4 GB, and grows towards the exe image (0x7C000000). A PROT_NONE guard right after the break stops brk; glibc then
// takes all further heap memory from mmap (high addresses).
void guardBreak() {
    const long page = sysconf(_SC_PAGESIZE);
    const uintptr_t at = (reinterpret_cast<uintptr_t>(sbrk(0)) + page - 1) & ~static_cast<uintptr_t>(page - 1);
    void* g = mmap(reinterpret_cast<void*>(at), 1 << 20, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
    if (g == MAP_FAILED) std::printf("native: no guard after the program break at %#lx (heap may grow into guest memory)\n", static_cast<unsigned long>(at));
}

// ---- the player's thread: boots window and card at program start, then shows what the game hands over
class Player {
public:
    Player() : sync(std::string(env("NATIVE_SYNC", "1")) != "0"), blank(std::string(env("NATIVE_PLANT", "")) == "blank"), t0(std::chrono::steady_clock::now()) {
        guardBreak();
        worker = std::thread([this] { run(); });
        std::unique_lock<std::mutex> l(m); cv.wait(l, [this] { return booted; });
    }
    ~Player() {
        { std::lock_guard<std::mutex> l(m); stop = true; } cv.notify_all();
        if (worker.joinable()) worker.join();
    }
    void hand(int frame, uint64_t digest, const float* xyzk, int count) {
        std::unique_lock<std::mutex> l(m);
        if (!ready || stop) return;
        ++gameFrames;
        next.clear();
        if (!blank) for (int i = 0; i < count; ++i) next.push_back({xyzk[4 * i], xyzk[4 * i + 2], static_cast<int>(xyzk[4 * i + 3])});
        nextFrame = frame; nextDigest = digest; pending = true;
        cv.notify_all();
        if (sync) cv.wait(l, [this] { return !pending || stop || !ready; });
    }

private:
    std::thread worker; std::mutex m; std::condition_variable cv;
    bool booted = false, ready = false, stop = false, pending = false; const bool sync, blank;
    std::vector<Dot> next; int nextFrame = 0, gameFrames = 0; uint64_t nextDigest = 0;
    std::chrono::steady_clock::time_point t0;

    void run() {
        const int w = std::atoi(env("NATIVE_W", "1280")), h = std::atoi(env("NATIVE_H", "720"));
        std::unique_ptr<Platform> platform; std::unique_ptr<Backend> backend; std::string why;
        if (std::string(env("NATIVE_VIDEO", "sdl")) == "sdl") {
            platform.reset(makeSdl(w, h, why));
            if (!platform) std::fprintf(stderr, "native: no window (%s), headless\n", why.c_str());
        }
        if (!platform) platform.reset(makeHeadless(w, h));
        if (std::string(env("NATIVE_RENDER", "vulkan")) == "vulkan") {
            backend.reset(makeVulkan()); why.clear();
            if (!backend->start(*platform, why)) {
                std::fprintf(stderr, "native: Vulkan did not start (%s), null renderer\n", why.c_str());
                backend.reset(); if (platform->window()) platform.reset(makeHeadless(w, h));   // a window nobody draws into helps no one
            }
        }
        if (!backend) { backend.reset(makeNull()); backend->start(*platform, why); }
        Picture pic; pic.size(backend->width(), backend->height());
        std::printf("native: boot %.0f ms: platform %s, renderer %s on %s, %dx%d\n", msSince(t0), platform->name(), backend->name(), backend->device().c_str(), pic.w, pic.h);
        std::fflush(stdout);
        { std::lock_guard<std::mutex> l(m); booted = ready = true; } cv.notify_all();
        Chart chart; int shown = 0, lastFrame = 0, failed = 0; uint64_t lastDigest = 0; double drawMs = 0; bool open = true;
        std::vector<uint32_t> back;
        for (;;) {
            std::vector<Dot> dots; int frame = 0; uint64_t digest = 0;
            {
                std::unique_lock<std::mutex> l(m);
                cv.wait_for(l, std::chrono::milliseconds(16), [this] { return pending || stop; });
                if (!pending && stop) break;
                if (!pending) { l.unlock(); if (open && !platform->pump()) { open = false; std::printf("native: window closed by the user\n"); } continue; }
                // Async producers can post again during drawing. Only synchronous callers wait for completion.
                if (!sync) pending = false;
                dots.swap(next); frame = nextFrame; digest = nextDigest;
            }
            const auto f0 = std::chrono::steady_clock::now();
            drawChart(pic, chart, dots, frame);
            const bool first = shown == 0; std::string err;
            const bool ok = backend->frame(pic, first ? &back : nullptr, err);
            drawMs += msSince(f0);
            if (!ok) { if (++failed <= 3) std::printf("native: frame %d not shown: %s\n", frame, err.c_str()); }
            else if (first) {
                size_t drawn = 0; for (uint32_t v : pic.px) if (v == kShip || v == kPlane || v == kShot) ++drawn;
                const uint64_t ph = hashOf(pic.px.data(), pic.px.size());
                const bool same = back.size() == pic.px.size() && hashOf(back.data(), back.size()) == ph;
                const char* ppm = env("NATIVE_PPM", "native_first_frame.ppm");
                const bool saved = !back.empty() && writePpm(ppm, pic, back);
                std::printf("native: first frame %d at %.0f ms: game digest %016llx, %zu actors, %zu pixels drawn, picture %016llx, read back %s%s%s%s\n", frame, msSince(t0),
                            static_cast<unsigned long long>(digest), dots.size(), drawn, static_cast<unsigned long long>(ph), back.empty() ? "none" : same ? "equal" : "DIFFERENT",
                            err.empty() ? "" : (" (" + err + ")").c_str(), saved ? ", saved " : "", saved ? ppm : "");
                std::fflush(stdout);
            }
            if (ok) ++shown;
            lastFrame = frame; lastDigest = digest;
            if (open && !platform->pump()) { open = false; std::printf("native: window closed by the user\n"); }
            if (sync) { { std::lock_guard<std::mutex> l(m); pending = false; } cv.notify_all(); }
        }
        std::printf("native: end: %d game frames handed, %d shown (%.2f ms a frame to draw and show), last frame %d digest %016llx, %d key presses, %d not shown\n",
                    gameFrames, shown, shown ? drawMs / shown : 0.0, lastFrame, static_cast<unsigned long long>(lastDigest), platform->keys(), failed);
        std::fflush(stdout);
        { std::lock_guard<std::mutex> l(m); ready = false; } cv.notify_all();
        backend.reset(); platform.reset();
    }
};
Player& player() { static Player p; return p; }
// When the window and the card start. Default: at the first frame the game hands over, i.e. after the snapshot is mapped. The NVIDIA driver
// takes memory below 4 GB at start (a40, 21.12: 0x40000000-0x402B2000 with MAP_32BIT, a reservation at 0xE0000000) where the guest's
// regions belong: started first, the snapshot lost 2388 KB and frame 1 faulted (fault 20A at block A6813D). Booting early needs the guest's
// 32-bit space reserved before any driver loads (plan step B1). NATIVE_PLANT=early boots at program start (on the A40 the check must FAIL).
const bool booting = std::string(env("NATIVE_PLANT", "")) == "early" && (player(), true);
}  // namespace
Platform* makeSdl(int w, int h, std::string& why) { auto* p = new SdlPlatform; if (p->open(w, h, why)) return p; delete p; return nullptr; }
Platform* makeHeadless(int w, int h) { return new Headless(w, h); }
Backend* makeNull() { return new Null; }
}  // namespace native

// NATIVE_STUBS=060015A0,06001580,...: names of the oracle's import stubs (the Win32 calls the host still reaches; "serve translated targets"
// lists them by address). A weak reference: np_alone has no oracle.
namespace ori { __attribute__((weak)) const std::string& stub_name(unsigned); }
namespace {
void sayStubNames() {
    const char* list = std::getenv("NATIVE_STUBS");
    if (!list || !ori::stub_name) return;
    for (const char* p = list; *p;) { char* e; const unsigned a = static_cast<unsigned>(std::strtoul(p, &e, 16)); if (e == p) break; std::printf("native: stub %08X = %s\n", a, ori::stub_name(a).c_str()); p = *e == ',' ? e + 1 : e; }
}
}
// the Linux host's frame hook (bsp_linux_sim.cpp serveFrames, a weak reference there): xyzk = x, y, z, kind of each actor
extern "C" void bsp_native_frame(int frame, uint64_t digest, const float* xyzk, int count) { if (frame == 1) sayStubNames(); native::player().hand(frame, digest, xyzk, count); }
