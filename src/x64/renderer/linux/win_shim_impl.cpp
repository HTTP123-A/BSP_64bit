// win_shim_impl.cpp (linux_native R3) - the out-of-line parts of win_shim.h
#include "win_shim.h"
#include <dlfcn.h>
// HWND on DXVK-native is an SDL_Window*. SDL2 is loaded by whoever made the window (bsp_native through dlopen); look it up there.
BOOL GetClientRect(HWND w, RECT* r) {
    *r = {0, 0, 0, 0}; if (!w) return FALSE;
    using Fn = void (*)(void*, int*, int*);
    static Fn fn = (Fn)dlsym(RTLD_DEFAULT, "SDL_GetWindowSizeInPixels");
    if (!fn) { winshim::absent("GetClientRect without SDL2"); return FALSE; }
    int x = 0, y = 0; fn(w, &x, &y); r->right = x; r->bottom = y; return TRUE;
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
