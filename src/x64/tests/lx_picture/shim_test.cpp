// shim_test.cpp - what the renderer asks of Windows and gets from renderer/linux on Linux (run.py): window size, Scroll Lock, the numbers and letters of the
// performance panel, PNG files. Commands: size | keys | counters | png <file> <w> <h> | busy <adapter name> <pci device> <folder like /sys/class/drm> | font <line height> | panel [<file.png>]
#include "win_shim.h"
#include <dlfcn.h>
#include <cmath>
#define PERFOV_IMPL
#include "shared/perf_overlay.h"
static int say(bool ok, const char* what) { std::printf("%s %s\n", ok ? "ok" : "BAD", what); return ok ? 0 : 1; }
static std::vector<uint8_t> picture(uint32_t w, uint32_t h) {   // sky, sea with noise: about what a battle looks like to a packer
    std::vector<uint8_t> p((size_t)w * h * 4); uint32_t r = 1;
    for (uint32_t y = 0; y < h; y++) for (uint32_t x = 0; x < w; x++) {
        r = r * 1664525u + 1013904223u; const int noise = y > h / 2 ? (int)(r >> 28) : 0; uint8_t* q = &p[((size_t)y * w + x) * 4];
        q[0] = (uint8_t)(200 - y * 100 / h + noise); q[1] = (uint8_t)(120 + x * 40 / w + noise); q[2] = (uint8_t)(60 + y * 60 / h + noise); q[3] = 255;
    }
    return p;
}
// the panel drawn by the real Direct3D 11 (DXVK-native, any Vulkan device, no window) into a 1920 x 1080 picture: how many bright pixels its letters leave
static int draw(perfov::Overlay& o, ID3D11Device* dev, ID3D11DeviceContext* ctx, const char* file) {
    const UINT W = 1920, H = 1080; D3D11_TEXTURE2D_DESC d{}; d.Width = W; d.Height = H; d.MipLevels = d.ArraySize = 1; d.Format = DXGI_FORMAT_B8G8R8A8_UNORM; d.SampleDesc.Count = 1; d.BindFlags = D3D11_BIND_RENDER_TARGET;
    ID3D11Texture2D *t = nullptr, *s = nullptr; ID3D11RenderTargetView* v = nullptr; if (FAILED(dev->CreateTexture2D(&d, nullptr, &t)) || FAILED(dev->CreateRenderTargetView(t, nullptr, &v))) return say(false, "render target");
    d.BindFlags = 0; d.Usage = D3D11_USAGE_STAGING; d.CPUAccessFlags = D3D11_CPU_ACCESS_READ; if (FAILED(dev->CreateTexture2D(&d, nullptr, &s))) return say(false, "staging");
    const float sea[4] = {0.35f, 0.25f, 0.10f, 1}; for (int i = 0; i < 60; i++) { ctx->ClearRenderTargetView(v, sea); o.OnPresent(ctx, v, W, H); ctx->Flush(); Sleep(20); }
    ctx->CopyResource(s, t); D3D11_MAPPED_SUBRESOURCE m; if (FAILED(ctx->Map(s, 0, D3D11_MAP_READ, 0, &m))) return say(false, "map");
    std::vector<uint8_t> p((size_t)W * H * 4); for (UINT y = 0; y < H; y++) memcpy(&p[(size_t)y * W * 4], (uint8_t*)m.pData + (size_t)y * m.RowPitch, W * 4); ctx->Unmap(s, 0);
    int bright = 0, low = 0; for (UINT y = 0; y < H; y++) for (UINT x = 0; x < W; x++) if (p[((size_t)y * W + x) * 4 + 1] > 150) { bright++; low = std::max(low, (int)y); }
    if (file) bsppng::writeBGRA(file, W, H, p.data()); for (auto& l : o.Lines()) std::printf("line \"%s\"\n", l.c_str()); std::printf("bright %d lowest row %d\n", bright, low);
    return say(bright > 300 && low < 60, "letters at the top of the picture");
}
int main(int n, char** a) {
    const std::string c = n > 1 ? a[1] : ""; int bad = 0;
    if (c == "size" || c == "keys") {
        RECT r{}; const bool early = GetClientRect((HWND)&r, &r) != 0; bad += say(!early && GetAsyncKeyState(VK_SCROLL) == 0 && !GetForegroundWindow(), "no SDL2 yet: no answer");
        void* sdl = dlopen("libSDL2-2.0.so.0", RTLD_NOW | RTLD_GLOBAL); void* win = sdl ? dlsym(sdl, "window") : nullptr; if (!sdl) return say(false, "no SDL library"), 1;
        if (c == "size") { const bool ok = GetClientRect((HWND)win, &r) != 0; std::printf("size %d %ld %ld\n", ok, (long)r.right, (long)r.bottom); return bad; }
        DWORD pid = 0; GetWindowThreadProcessId(GetForegroundWindow(), &pid);
        bad += say((GetAsyncKeyState(VK_SCROLL) & 0x8000) != 0, "Scroll Lock is seen"); bad += say(GetAsyncKeyState(VK_SCROLL + 1) == 0, "another key is not"); bad += say(pid == GetCurrentProcessId(), "our window is in front");
        return bad;
    }
    if (c == "busy" && n > 4) { const std::string s = a[2]; std::printf("busy %.0f\n", winshim::gpuBusy(std::wstring(s.begin(), s.end()).c_str(), (unsigned)strtoul(a[3], nullptr, 16), a[4])); return 0; }
    if (c == "png" && n > 4) { const uint32_t w = (uint32_t)atoi(a[3]), h = (uint32_t)atoi(a[4]); const auto p = picture(w, h); const auto t = winshim::nowNs(); const bool ok = bsppng::writeBGRA(a[2], w, h, p.data());
        std::printf("png %d %.0f ms\n", ok, (winshim::nowNs() - t) / 1e6); FILE* f = fopen((std::string(a[2]) + ".raw").c_str(), "wb"); fwrite(p.data(), 1, p.size(), f); fclose(f); return !ok; }
    if (c == "font" && n > 2) {
        const auto f = perfovfont::make(atoi(a[2])); std::printf("cell %d %d\n", f.cw, f.ch); int empty = 0, same = 0; std::vector<std::vector<uint8_t>> all;
        for (int g = 0; g < 95; g++) { std::vector<uint8_t> v; int on = 0; for (int y = 0; y < f.cellH; y++) for (int x = 0; x < f.cellW; x++) { const uint8_t p = f.px[(size_t)((g / 16) * f.cellH + y) * f.w + (g % 16) * f.cellW + x]; v.push_back(p); on += p != 0; }
            empty += g && !on; for (auto& o : all) same += o == v; all.push_back(v); }
        bad += say(!empty && !same, "95 letters, none empty, none twice"); return bad;
    }
    if (c == "panel") {
        void* lib = dlopen("libdxvk_d3d11.so.0", RTLD_NOW); if (!lib) { std::printf("SKIP %s\n", dlerror()); return 0; }
        const auto make = (PFN_D3D11_CREATE_DEVICE)dlsym(lib, "D3D11CreateDevice"); ID3D11Device* dev = nullptr; ID3D11DeviceContext* ctx = nullptr;
        if (!make || FAILED(make(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &dev, nullptr, &ctx))) { std::printf("SKIP no Direct3D 11 device\n"); return 0; }
        perfov::Overlay o; perfov::Config k; k.overlay = 1; k.compact = 1; k.key = 0; k.keepState = 0; k.gpuTs = 0; o.SetTitle("test"); o.Init(dev, k); o.SetVisible(true); bad = draw(o, dev, ctx, n > 2 ? a[2] : nullptr);
        std::fflush(stdout); _exit(bad);   // the panel's thread and DXVK's are not wound down here
    }
    if (c == "counters") {
        perfov::Overlay o; perfov::Config k; k.overlay = 1; k.compact = 1; k.key = 0; k.keepState = 0; if (!o.Init(nullptr, k)) std::printf("Init(null) false\n"); o.SetVisible(true);
        std::atomic<bool> stop{false}; std::thread busy([&] { volatile double x = 1; while (!stop) x = std::sqrt(x + 1); });   // one processor busy: the panel must show it
        for (int i = 0; i < 3; i++) { Sleep(600); o.TestRefreshNow(); }
        const auto s = o.Sample(); stop = true; busy.join(); for (auto& l : o.Lines()) std::printf("line \"%s\"\n", l.c_str());
        const double one = 100.0 / std::max(1u, std::thread::hardware_concurrency()); std::printf("pc %.1f game %.2f (one processor %.2f) memory %.1f MB\n", s.pcPct, s.proc[0].cpuPct, one, s.proc[0].privMB);
        bad += say(s.pcPct > 0.1 * one && s.pcPct <= 100, "processor, whole PC"); bad += say(s.proc[0].cpuPct > 0.1 * one && s.proc[0].cpuPct < 1.6 * one, "processor, the game"); bad += say(s.proc[0].privMB > 0.1 && s.proc[0].privMB < 4096, "memory of the game");
        return bad;
    }
    return 2;
}
