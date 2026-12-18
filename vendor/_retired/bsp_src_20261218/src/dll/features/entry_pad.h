// entry_pad.h - finish8: the game pad answered from BSP.exe (started by BSP.exe: the only way, no switch). CHUA THU in game.
#pragma once
namespace ultra::entrypad {
void Install();    // main.cpp, after entry::Attach (BSP.exe set padReady before the worker started)
void Report();     // BSPCHECK line (every 60 s from the hooks, and when the process quits)
}
