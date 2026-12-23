// dxvk_probe.cpp - step R1: Direct3D 11 through DXVK-native in our own process (no Wine). Two passes:
//   offscreen : device without a window, clear a render target (no shaders yet: they come with R2),
//               copy to a staging texture, map, check the colour -> works on any Vulkan device (A40 headless, lavapipe)
//   window    : an SDL2 window (HWND = SDL_Window* in DXVK-native), swap chain, clear, Present N frames (Xvfb + lavapipe)
// Prints "dxvk_probe: offscreen ... PASS|FAIL" and "dxvk_probe: window ... PASS|FAIL|SKIP". Build (native.mk dxvk_probe target):
//   g++ -std=c++17 dxvk_probe.cpp -I<dxvk-native>/include/dxvk -I<sdl2 include> -L<dxvk-native lib> -ldxvk_d3d11 -ldxvk_dxgi -lSDL2
// env: PROBE_WINDOW=0 skips the window pass; DXVK_WSI_DRIVER=SDL2 is set by the program.
#include <SDL2/SDL.h>
#include <SDL2/SDL_vulkan.h>
#include <d3d11.h>
#include <dxgi.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
const float kColor[4] = {0.25f, 0.5f, 0.75f, 1.0f};   // expected bytes R 64 G 128 B 191 (UNORM rounding)
bool near(int a, int b) { return a - b <= 1 && b - a <= 1; }

bool offscreen() {
    ID3D11Device* dev = nullptr; ID3D11DeviceContext* ctx = nullptr; D3D_FEATURE_LEVEL got{};
    HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &dev, &got, &ctx);
    if (FAILED(hr)) { std::printf("dxvk_probe: offscreen D3D11CreateDevice failed %08x FAIL\n", static_cast<unsigned>(hr)); return false; }
    IDXGIDevice* dx = nullptr; IDXGIAdapter* ad = nullptr; DXGI_ADAPTER_DESC desc{};
    if (SUCCEEDED(dev->QueryInterface(__uuidof(IDXGIDevice), reinterpret_cast<void**>(&dx))) && SUCCEEDED(dx->GetAdapter(&ad))) ad->GetDesc(&desc);
    char name[128] = {}; for (int i = 0; i < 127 && desc.Description[i]; ++i) name[i] = static_cast<char>(desc.Description[i]);
    D3D11_TEXTURE2D_DESC td{}; td.Width = 64; td.Height = 64; td.MipLevels = 1; td.ArraySize = 1; td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    td.SampleDesc.Count = 1; td.Usage = D3D11_USAGE_DEFAULT; td.BindFlags = D3D11_BIND_RENDER_TARGET;
    ID3D11Texture2D* rt = nullptr; ID3D11Texture2D* st = nullptr; ID3D11RenderTargetView* rtv = nullptr;
    dev->CreateTexture2D(&td, nullptr, &rt); dev->CreateRenderTargetView(rt, nullptr, &rtv);
    td.Usage = D3D11_USAGE_STAGING; td.BindFlags = 0; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ; dev->CreateTexture2D(&td, nullptr, &st);
    ctx->ClearRenderTargetView(rtv, kColor); ctx->CopyResource(st, rt);
    D3D11_MAPPED_SUBRESOURCE m{}; bool ok = false; int r = -1, g = -1, b = -1;
    if (SUCCEEDED(ctx->Map(st, 0, D3D11_MAP_READ, 0, &m))) {
        const unsigned char* p = static_cast<const unsigned char*>(m.pData) + 33 * m.RowPitch + 17 * 4; r = p[0]; g = p[1]; b = p[2];
        ok = near(r, 64) && near(g, 128) && near(b, 191); ctx->Unmap(st, 0);
    }
    std::printf("dxvk_probe: offscreen on %s, feature level %x, pixel %d %d %d %s\n", name, static_cast<unsigned>(got), r, g, b, ok ? "PASS" : "FAIL");
    st->Release(); rtv->Release(); rt->Release(); if (ad) ad->Release(); if (dx) dx->Release(); ctx->Release(); dev->Release();
    return ok;
}

int window() {   // 1 pass, 0 fail, -1 skip
    if (!SDL_WasInit(SDL_INIT_VIDEO) || std::strcmp(SDL_GetCurrentVideoDriver(), "offscreen") == 0) { std::printf("dxvk_probe: window SKIP (no display)\n"); return -1; }
    SDL_Window* w = SDL_CreateWindow("dxvk_probe", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 640, 360, SDL_WINDOW_VULKAN | SDL_WINDOW_SHOWN);
    if (!w) { std::printf("dxvk_probe: window SKIP (SDL_CreateWindow: %s)\n", SDL_GetError()); return -1; }
    DXGI_SWAP_CHAIN_DESC sd{}; sd.BufferDesc.Width = 640; sd.BufferDesc.Height = 360; sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.SampleDesc.Count = 1; sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; sd.BufferCount = 2; sd.OutputWindow = reinterpret_cast<HWND>(w);
    sd.Windowed = TRUE; sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    IDXGISwapChain* sc = nullptr; ID3D11Device* dev = nullptr; ID3D11DeviceContext* ctx = nullptr;
    HRESULT hr = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &sd, &sc, &dev, nullptr, &ctx);
    if (FAILED(hr)) { std::printf("dxvk_probe: window D3D11CreateDeviceAndSwapChain failed %08x FAIL\n", static_cast<unsigned>(hr)); SDL_DestroyWindow(w); return 0; }
    ID3D11Texture2D* bb = nullptr; ID3D11RenderTargetView* rtv = nullptr; sc->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&bb));
    dev->CreateRenderTargetView(bb, nullptr, &rtv);
    int presented = 0;
    for (int f = 0; f < 60; ++f) {
        SDL_Event e; while (SDL_PollEvent(&e)) {}
        float c[4] = {kColor[0], kColor[1], f / 60.0f, 1}; ctx->OMSetRenderTargets(1, &rtv, nullptr); ctx->ClearRenderTargetView(rtv, c);
        if (SUCCEEDED(sc->Present(1, 0))) ++presented;
    }
    std::printf("dxvk_probe: window sdl2 %s, %d of 60 frames presented %s\n", SDL_GetCurrentVideoDriver(), presented, presented == 60 ? "PASS" : "FAIL");
    rtv->Release(); bb->Release(); sc->Release(); ctx->Release(); dev->Release(); SDL_DestroyWindow(w);
    return presented == 60 ? 1 : 0;
}
}  // namespace

int main() {
    setenv("DXVK_WSI_DRIVER", "SDL2", 0);
    // DXVK-native's SDL2 WSI asks SDL for the Vulkan loader and the instance extensions: SDL's video must be up before the first device
    // (without it DXVK 3.2.1 crashed in its WSI start, big 21.12). Without a display: SDL's "offscreen" video driver.
    if (SDL_Init(SDL_INIT_VIDEO) != 0) { setenv("SDL_VIDEODRIVER", "offscreen", 1); if (SDL_Init(SDL_INIT_VIDEO) != 0) std::printf("dxvk_probe: no SDL video (%s)\n", SDL_GetError()); }
    std::printf("dxvk_probe: SDL video driver %s\n", SDL_GetCurrentVideoDriver() ? SDL_GetCurrentVideoDriver() : "none");
    const bool a = offscreen();
    const char* pw = std::getenv("PROBE_WINDOW");
    const int b = pw && std::strcmp(pw, "0") == 0 ? -1 : window();
    std::printf("DXVK PROBE %s\n", a && b != 0 ? "PASS" : "FAIL");
    return a && b != 0 ? 0 : 1;
}
