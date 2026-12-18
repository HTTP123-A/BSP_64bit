// entry_link.h - this DLL's side of the control block shared with BSP.exe (src\entry_x64, entry_ipc.h). x64_s2s3_1312. CHUA THU in game.
// bsp_hybrid.exe started directly (developer path, no BSP.exe): every function here does nothing. Started by BSP.exe: always mode s2
// (finish8 REMOVE_OLD: s1, BSP.exe --legacy and [entry] link=0 are gone; an unusable block ends the game, see Attach).
#pragma once
#include <windows.h>
#include <cstdint>
namespace bspe { struct EntryBlock; }
namespace ultra::entry {
bspe::EntryBlock* Block();     // the attached block or nullptr
void Attach();                 // main.cpp, early: environment variable BSP_ENTRY -> map the block
bool Active();                 // the block is attached
uint32_t Mode();               // 0 = not started by BSP.exe, 2 = s2 (1 = s1, removed: never attached)
void SetWindow(HWND w);        // the exe's main window (first CreateDevice)
void Beat();                   // once per frame, game thread: BSP.exe asks the player about a hang when this stops
void OnCrash(uint32_t code, uint32_t addr, const char* text);   // exception filter: plain stores only, no C runtime, no locks
void Quitting();               // the game calls ExitProcess
// ---- mode s2
bool HostRingOffered();        // BSP.exe made the r4 ring and draws it: attach to it instead of starting bsp_r4host.exe
void OfferPicture(const char* args);   // the options for the renderer (it starts when R4Header.producerState = bspe::kProducerOffer)
bool HostFailed();             // BSP.exe's renderer stopped
uint32_t LauncherPid();
// entry_window.cpp: BSP.exe owns the window, the exe's own one stays hidden
bool OwnHostWindow();
bool HostActive();             // BSP.exe's window is the active one
void GameMode(uint32_t w, uint32_t h, bool fullscreen);   // what the game asked for at CreateDevice / Reset
void InstallWindow();          // called by Attach
void TestAddresses(uintptr_t platform, uintptr_t cursor);   // tests only: where the exe's [0x109CF04] and [0x109DB8E] are
// ---- W1 driven frame (worker32_1312, entry_driven.cpp): BSP.exe sends a tick, the main loop runs one frame and reports it
bool DrivenOffered();          // BSP.exe offers ticks (bsp_entry.ini driven=1)
bool DrivenStart();            // [entry] driven (default 1 = take the offer): opens the events and sets bspe::g_drivenFrame (driven_gate.h)
void DrivenRefuse(const char* why);   // offered but not possible: drivenState = kDrivenRefused, BSP.exe stops ticking
bool DrivenActive();
void DrivenSummary(char* buf, size_t n);   // BSPCHECK fields
void InstallDriven();          // entry_driven_hook.cpp (DLL only): after every installer; finds who owns 0xBEC1A0, hooks it when nobody does
}
