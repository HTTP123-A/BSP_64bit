/* fake_sdl.c - a stand-in for libSDL2-2.0.so.0 (run.py): a window on the second of two monitors (60 Hz and 144 Hz), Scroll Lock held.
   -DSDL_NEW: SDL 2.26 and later; without it what Ubuntu 22.04 (2.0.20) offers; -DSDL_PLAIN: not even the Vulkan call. The three sizes differ, so the test sees which one was asked. */
#include <stdint.h>
#include <stdlib.h>
struct Mode { uint32_t format; int w, h, refresh_rate; void* data; };
static uint8_t keys[512]; int window = 7;
#ifdef SDL_NEW
void SDL_GetWindowSizeInPixels(void* w, int* x, int* y) { (void)w; *x = 2560; *y = 1440; }
#endif
#ifndef SDL_PLAIN
void SDL_Vulkan_GetDrawableSize(void* w, int* x, int* y) { (void)w; *x = 1920; *y = 1080; }
#endif
void SDL_GetWindowSize(void* w, int* x, int* y) { (void)w; *x = 1280; *y = 720; }
int SDL_GetWindowDisplayIndex(void* w) { return w == &window ? 1 : -1; }
/* FAKE_SIDE set: the second monitor stands upright, 2400 x 3840, a size no other monitor has */
int SDL_GetCurrentDisplayMode(int d, struct Mode* m) { struct Mode v = {0, d ? 2560 : 1920, d ? 1440 : 1080, d ? 144 : 60, 0}; if (d && getenv("FAKE_SIDE")) v.w = 2400, v.h = 3840; if (d < 0 || d > 1) return -1; *m = v; return 0; }
int SDL_GetNumDisplayModes(int d) { return d ? 3 : 1; }
int SDL_GetDisplayMode(int d, int i, struct Mode* m) { static const int hz[3] = {144, 120, 60}; if (SDL_GetCurrentDisplayMode(d, m)) return -1; if (d) m->refresh_rate = hz[i]; return 0; }
const uint8_t* SDL_GetKeyboardState(int* n) { *n = 512; keys[71] = 1; return keys; }
void* SDL_GetKeyboardFocus(void) { return &window; }
/* what DXVK-native's SDL2 side looks up before it makes a device (no swap chain is made here) */
int SDL_GetNumVideoDisplays(void) { return 2; }
int SDL_GetDesktopDisplayMode(int d, struct Mode* m) { return SDL_GetCurrentDisplayMode(d, m); }
void* SDL_GetClosestDisplayMode(int d, const struct Mode* want, struct Mode* m) { (void)want; return SDL_GetCurrentDisplayMode(d, m) ? 0 : m; }
int SDL_GetDisplayBounds(int d, int* r) { r[0] = d ? 1920 : 0; r[1] = 0; r[2] = d ? 2560 : 1920; r[3] = d ? 1440 : 1080; return 0; }
const char* SDL_GetError(void) { return "fake"; }
int SDL_SetWindowDisplayMode(void* w, const struct Mode* m) { (void)w; (void)m; return 0; }
int SDL_SetWindowFullscreen(void* w, uint32_t f) { (void)w; (void)f; return 0; }
uint32_t SDL_GetWindowFlags(void* w) { (void)w; return 0; }
void SDL_SetWindowSize(void* w, int x, int y) { (void)w; (void)x; (void)y; }
int SDL_Vulkan_CreateSurface(void* w, void* i, uint64_t* s) { (void)w; (void)i; (void)s; return 0; }
int SDL_Vulkan_LoadLibrary(const char* p) { (void)p; return 0; }
int SDL_Vulkan_GetInstanceExtensions(void* w, unsigned* n, const char** names) { (void)w; if (names && *n) names[0] = "VK_KHR_surface"; *n = 1; return 1; }
