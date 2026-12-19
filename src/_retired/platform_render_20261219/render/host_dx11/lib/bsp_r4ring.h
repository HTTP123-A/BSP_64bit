// bsp_r4ring.h - the DX11 renderer process bsp_r4host.exe as a library: the same source (bsp_r4host.cpp built with
// BSP_R4_RINGLIB), run by one thread of BSP.exe (mode s2). x64_s2s3_1312. CHUA THU in game.
// Once per process (the renderer keeps its state in statics). The caller has created the ring, its events and the read-back
// mapping, and has limited DLL loading to System32 (d3d11.dll and D3DCOMPILER_47.dll are delay-loaded).
#pragma once
#include <windows.h>
#include <stdint.h>
namespace bsp_r4ring {
struct Args {
    uint32_t gamePid = 0;
    HWND window = nullptr;               // BSP.exe's top-level window; nullptr = child window inside the game's window, as bsp_r4host.exe does
    const wchar_t* analysis = nullptr;   // shader folder; nullptr = searched next to the program, as bsp_r4host.exe does
    const char* extra = "";              // the options the DLL gives bsp_r4host.exe (--trace, --gpuprof, --v "...")
};
int Run(const Args& a);                  // returns when the game has ended, after Stop(), or on an error (0 = normal end)
void Stop();                             // from any thread: Run() leaves after the record it is working on
}
