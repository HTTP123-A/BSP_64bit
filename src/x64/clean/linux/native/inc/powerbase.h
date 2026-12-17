// powerbase.h for the Linux test host (see windows.h here): no power information (the CPU64 report of dll/settings.cpp prints no clock)
#pragma once
#include <windows.h>
enum POWER_INFORMATION_LEVEL { ProcessorInformation = 11 };
inline NTSTATUS CallNtPowerInformation(POWER_INFORMATION_LEVEL, void*, ULONG, void*, ULONG) { return 1; }
