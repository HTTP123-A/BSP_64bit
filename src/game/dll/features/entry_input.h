// entry_input.h - the game's DirectInput devices answered from BSP.exe's input ring (entry_ipc.h). x64_s2s3_1312. CHUA THU in game.
// Nothing to install: dinput8.dll (our proxy) calls the export UltraWrapDI8 right after the real DirectInput8Create.
// Started by BSP.exe (always s2): always wrapped (finish8 REMOVE_OLD: no [entry] input switch, no fallback to the real keyboard / mouse;
// inputReady 0 = an ERROR line, keys and mouse idle). bsp_hybrid.exe started directly: the pointer stays as it is.
#pragma once
namespace ultra::entryinput {
void Report();                        // BSPCHECK line with the totals so far; called when the process quits. Takes no lock it would wait for
bool KeyDown(unsigned char dik);      // the player holds this key now (DIK_*); false when not wrapped or BSP.exe is not in front. Uses up nothing
}
