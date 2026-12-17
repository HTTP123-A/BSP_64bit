// tlhelp32.h for the Linux test host (see windows.h here): no process list (the CPU64 report of dll/settings.cpp finds no children)
#pragma once
#include <windows.h>
struct PROCESSENTRY32 { DWORD dwSize, cntUsage, th32ProcessID; ULONG_PTR th32DefaultHeapID; DWORD th32ModuleID, cntThreads, th32ParentProcessID; LONG pcPriClassBase; DWORD dwFlags; char szExeFile[MAX_PATH]; };
#define TH32CS_SNAPPROCESS 2
inline HANDLE CreateToolhelp32Snapshot(DWORD, DWORD) { return INVALID_HANDLE_VALUE; }
inline BOOL Process32First(HANDLE, PROCESSENTRY32*) { return FALSE; }
inline BOOL Process32Next(HANDLE, PROCESSENTRY32*) { return FALSE; }
