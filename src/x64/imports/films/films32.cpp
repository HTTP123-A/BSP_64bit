// films32.cpp - 32-bit helper for the films: loads the game's own binkw32.dll and does the calls imp_films.cpp sends. Built by build_films.py. films32.exe <section> <go event> <done event> <parent process> (inherited handles). No window.
// Sound: waveOut, not DirectSound: a DirectSound buffer goes silent when its window is not in front, and this process has none.
#include <windows.h>
#include <cstdlib>
#include <cstring>
#include <type_traits>
#include "films_ipc.h"
using namespace films;
#define F(ret, name, ...) ret(__stdcall* name)(__VA_ARGS__)
int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    if (__argc < 5) return 1; HANDLE h[4]; for (int i = 0; i < 4; ++i) h[i] = (HANDLE)(uintptr_t)wcstoul(__wargv[i + 1], nullptr, 16);
    Block* b = (Block*)MapViewOfFile(h[0], FILE_MAP_ALL_ACCESS, 0, 0, 0); if (!b) return 2; HMODULE d = LoadLibraryExW(b->dll, nullptr, LOAD_WITH_ALTERED_SEARCH_PATH); bool ok = d != nullptr; const DWORD err = GetLastError();
    auto get = [&](auto& f, const char* n) { f = (std::remove_reference_t<decltype(f)>)(d ? GetProcAddress(d, n) : nullptr); if (!f) ok = false; };
    F(Film*, open, HANDLE, uint32_t); F(void, close, Film*); F(int, frame, Film*); F(int, copy, Film*, void*, int, uint32_t, uint32_t, uint32_t, uint32_t); F(void, next, Film*); F(int, wait, Film*); F(void, go, Film*, uint32_t, int); F(void, real, Film*, void*, uint32_t); F(int, pause, Film*, int); F(void, volume, Film*, uint32_t, int); F(void, track, uint32_t, void*); F(int, sys, void*, uint32_t);
    get(open, "_BinkOpen@8"); get(close, "_BinkClose@4"); get(frame, "_BinkDoFrame@4"); get(copy, "_BinkCopyToBuffer@28"); get(next, "_BinkNextFrame@4"); get(wait, "_BinkWait@4"); get(go, "_BinkGoto@12"); get(real, "_BinkGetRealtime@12"); get(pause, "_BinkPause@8"); get(volume, "_BinkSetVolume@12"); get(track, "_BinkSetSoundTrack@8"); get(sys, "_BinkSetSoundSystem@8");
    bool sounds = false; const HANDLE w[2] = {h[1], h[3]}; struct { Film* f; HANDLE file; } list[64] = {};
    for (;;) {
        if (WaitForMultipleObjects(2, w, FALSE, INFINITE) != WAIT_OBJECT_0) return 0;   // the parent ended
        Film* f = (Film*)(uintptr_t)b->film; b->ret = 0;
        if (b->op == HELLO) { b->ret = ok; b->a[0] = d ? 0 : err; } else if (ok) switch (b->op) {
        case OPEN: {
            if (b->tracks && !sounds) { sounds = true; if (void* p = (void*)GetProcAddress(d, "_BinkOpenWaveOut@4")) sys(p, 0); }
            track(b->tracks, b->track); HANDLE file = (HANDLE)(uintptr_t)b->file; f = open(file, b->flags | 0x800000 /* a file handle instead of a name */); if (!f) CloseHandle(file); else for (auto& x : list) if (!x.f) { x = {f, file}; break; } b->ret = (uint32_t)(uintptr_t)f; break; }
        case CLOSE: close(f); for (auto& x : list) if (x.f == f) { CloseHandle(x.file); x = {}; } f = nullptr; break;
        case DOFRAME: b->ret = frame(f); break;
        case COPY: b->ret = copy(f, b->px, (int)b->a[0], b->a[1], b->a[2], b->a[3], b->a[4]); break;
        case NEXT: next(f); break;
        case WAIT: b->ret = wait(f); break;
        case GOTO: go(f, b->a[0], (int)b->a[1]); break;
        case REALTIME: real(f, b->real, b->a[0]); break;
        case PAUSE: b->ret = pause(f, (int)b->a[0]); break;
        case VOLUME: volume(f, b->a[0], (int)b->a[1]); break;
        }
        if (f) b->head = *f; SetEvent(h[2]);
    }
}
