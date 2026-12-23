// k32_posix.h - kernel32 & co. of the guest on Linux (plan L2), on top of the Linux boot's windows.h (clean/linux/boot/inc: memory, last error,
// ids, time, SRW locks) and compat_gcc.h (MSVC words). Only what those two lack is here. Kernel objects (events, semaphores, mutexes, threads)
// live in L1's kobj table (clean/linux/boot/kobj.h). LONG is 32 bits as on Windows (guest structs keep their size).
#pragma once
#include <windows.h>
#include <chrono>
#include <cstdarg>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <strings.h>
#include <thread>
#include <unistd.h>
#include "../../runtime/quit.h"
#ifndef __stdcall
#define __stdcall
#endif
#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((void*)-1)
#endif
using USHORT=WORD; using DWORD_PTR=uintptr_t; using HRESULT=LONG; using GuestWide=char16_t;
using HWND=void*; using PVOID=void*; using HKEY=void*; using LSTATUS=LONG; using GEOID=int; using GEOCLASS=int; using LANGID=WORD;
#ifndef CP_ACP
#define CP_ACP 0u
#endif
#ifndef CP_UTF8
#define CP_UTF8 65001u
#endif
#ifndef ERROR_BAD_ARGUMENTS
#define ERROR_BAD_ARGUMENTS 160u
#endif
#ifndef ERROR_FILE_NOT_FOUND
#define ERROR_FILE_NOT_FOUND 2u
#endif
#ifndef ERROR_ACCESS_DENIED
#define ERROR_ACCESS_DENIED 5u
#endif
#ifndef ERROR_INVALID_HANDLE
#define ERROR_INVALID_HANDLE 6u
#endif
#ifndef ERROR_NOT_ENOUGH_MEMORY
#define ERROR_NOT_ENOUGH_MEMORY 8u
#endif
#ifndef ERROR_OUTOFMEMORY
#define ERROR_OUTOFMEMORY 14u
#endif
#ifndef ERROR_NO_MORE_FILES
#define ERROR_NO_MORE_FILES 18u
#endif
#ifndef ERROR_BAD_LENGTH
#define ERROR_BAD_LENGTH 24u
#endif
#ifndef ERROR_INVALID_PARAMETER
#define ERROR_INVALID_PARAMETER 87u
#endif
#ifndef ERROR_INSUFFICIENT_BUFFER
#define ERROR_INSUFFICIENT_BUFFER 122u
#endif
#ifndef ERROR_MOD_NOT_FOUND
#define ERROR_MOD_NOT_FOUND 126u
#endif
#ifndef ERROR_PROC_NOT_FOUND
#define ERROR_PROC_NOT_FOUND 127u
#endif
#ifndef ERROR_MORE_DATA
#define ERROR_MORE_DATA 234u
#endif
#ifndef ERROR_IO_INCOMPLETE
#define ERROR_IO_INCOMPLETE 996u
#endif
#ifndef ERROR_IO_PENDING
#define ERROR_IO_PENDING 997u
#endif
#ifndef ERROR_NOT_FOUND
#define ERROR_NOT_FOUND 1168u
#endif
#ifndef ERROR_CANCELLED
#define ERROR_CANCELLED 1223u
#endif
#ifndef ERROR_UNKNOWN_REVISION
#define ERROR_UNKNOWN_REVISION 1305u
#endif
#ifndef ERROR_NO_SUCH_USER
#define ERROR_NO_SUCH_USER 1317u
#endif
#ifndef ERROR_FUNCTION_FAILED
#define ERROR_FUNCTION_FAILED 1627u
#endif
#ifndef MEM_COMMIT
#define MEM_COMMIT 4096u
#endif
#ifndef MEM_RELEASE
#define MEM_RELEASE 32768u
#endif
#ifndef MEM_FREE
#define MEM_FREE 65536u
#endif
#ifndef MEM_TOP_DOWN
#define MEM_TOP_DOWN 0x100000u
#endif
#ifndef MEM_IMAGE
#define MEM_IMAGE 0x1000000u
#endif
#ifndef PAGE_NOACCESS
#define PAGE_NOACCESS 1u
#endif
#ifndef PAGE_READONLY
#define PAGE_READONLY 2u
#endif
#ifndef PAGE_READWRITE
#define PAGE_READWRITE 4u
#endif
#ifndef PAGE_EXECUTE_READ
#define PAGE_EXECUTE_READ 32u
#endif
#ifndef PAGE_EXECUTE_READWRITE
#define PAGE_EXECUTE_READWRITE 64u
#endif
#ifndef PAGE_EXECUTE_WRITECOPY
#define PAGE_EXECUTE_WRITECOPY 128u
#endif
#ifndef FORMAT_MESSAGE_ALLOCATE_BUFFER
#define FORMAT_MESSAGE_ALLOCATE_BUFFER 256u
#endif
#ifndef FORMAT_MESSAGE_IGNORE_INSERTS
#define FORMAT_MESSAGE_IGNORE_INSERTS 512u
#endif
#ifndef FORMAT_MESSAGE_FROM_STRING
#define FORMAT_MESSAGE_FROM_STRING 1024u
#endif
#ifndef FORMAT_MESSAGE_FROM_HMODULE
#define FORMAT_MESSAGE_FROM_HMODULE 2048u
#endif
#ifndef FORMAT_MESSAGE_FROM_SYSTEM
#define FORMAT_MESSAGE_FROM_SYSTEM 4096u
#endif
#ifndef FORMAT_MESSAGE_ARGUMENT_ARRAY
#define FORMAT_MESSAGE_ARGUMENT_ARRAY 8192u
#endif
#ifndef S_OK
#define S_OK 0u
#endif
#ifndef S_FALSE
#define S_FALSE 1u
#endif
#ifndef E_FAIL
#define E_FAIL 0x80004005u
#endif
#ifndef E_POINTER
#define E_POINTER 0x80004003u
#endif
#ifndef REGDB_E_CLASSNOTREG
#define REGDB_E_CLASSNOTREG 0x80040154u
#endif
#ifndef SE_ERR_FNF
#define SE_ERR_FNF 2u
#endif
#ifndef SE_DACL_PRESENT
#define SE_DACL_PRESENT 4u
#endif
#ifndef SE_DACL_DEFAULTED
#define SE_DACL_DEFAULTED 8u
#endif
#ifndef REG_CREATED_NEW_KEY
#define REG_CREATED_NEW_KEY 1u
#endif
#ifndef REG_OPENED_EXISTING_KEY
#define REG_OPENED_EXISTING_KEY 2u
#endif
#ifndef BCRYPT_USE_SYSTEM_PREFERRED_RNG
#define BCRYPT_USE_SYSTEM_PREFERRED_RNG 2u
#endif
struct SECURITY_ATTRIBUTES { DWORD size; void* sd; BOOL inherit; };
struct GUID { DWORD Data1; WORD Data2,Data3; BYTE tail[8]; };
struct FILETIME { DWORD lo,hi; };
struct SYSTEMTIME { WORD year,month,weekday,day,hour,minute,second,ms; };
struct MEMORYSTATUSEX {
    DWORD size,dwMemoryLoad;
    uint64_t ullTotalPhys,ullAvailPhys,ullTotalPageFile,ullAvailPageFile,ullTotalVirtual,ullAvailVirtual;
};
struct OSVERSIONINFOA { DWORD size,major,minor,build,platform; char text[128]; };
struct CPINFO { UINT MaxCharSize; BYTE DefaultChar[2],LeadByte[12]; };
inline int failure(DWORD e) { SetLastError(e); return 0; }
// 32-bit atomics on guest words (compat_gcc.h / windows.h have the host's long forms)
#ifndef BSP_INT32_INTERLOCKED   // compat_gcc.h has the same int32_t forms
inline LONG _InterlockedIncrement(volatile LONG* p) { return __atomic_add_fetch(p,1,__ATOMIC_SEQ_CST); }
#endif
#ifndef BSP_WIN_INTERLOCKED     // the boot's windows.h has it
inline LONG InterlockedIncrement(volatile LONG* p) { return _InterlockedIncrement(p); }
#endif
#ifndef BSP_INT32_INTERLOCKED
inline LONG _InterlockedDecrement(volatile LONG* p) { return __atomic_sub_fetch(p,1,__ATOMIC_SEQ_CST); }
inline LONG _InterlockedExchange(volatile LONG* p,LONG v) { return __atomic_exchange_n(p,v,__ATOMIC_SEQ_CST); }
inline LONG _InterlockedExchangeAdd(volatile LONG* p,LONG v) { return __atomic_fetch_add(p,v,__ATOMIC_SEQ_CST); }
inline LONG _InterlockedCompareExchange(volatile LONG* p,LONG v,LONG old) {
    __atomic_compare_exchange_n(p,&old,v,false,__ATOMIC_SEQ_CST,__ATOMIC_SEQ_CST);
    return old;
}
#endif
void WaitOnAddress(volatile LONG*,LONG*,DWORD,DWORD);
void WakeByAddressSingle(void*);
HANDLE CreateEventW(SECURITY_ATTRIBUTES*,BOOL,BOOL,const GuestWide*);
HANDLE CreateSemaphoreA(SECURITY_ATTRIBUTES*,LONG,LONG,const char*);
BOOL ReleaseSemaphore(HANDLE,LONG,LONG*);
HANDLE process_token();
bool valid_token(HANDLE);
BOOL SetEvent(HANDLE);
BOOL ResetEvent(HANDLE);
BOOL CloseHandle(HANDLE);
DWORD WaitForSingleObject(HANDLE,DWORD);
HANDLE OpenProcess(DWORD,BOOL,DWORD);
DWORD GetProcessId(HANDLE);
BOOL GetExitCodeProcess(HANDLE,DWORD*);
BOOL GetProcessTimes(HANDLE,FILETIME*,FILETIME*,FILETIME*,FILETIME*);
BOOL IsProcessorFeaturePresent(DWORD);
void GlobalMemoryStatusEx(MEMORYSTATUSEX*);
BOOL GetVersionExA(OSVERSIONINFOA*);
inline DWORD GetFileType(HANDLE h) { return x32::obj_get(x32::h32(h), "file") ? 1u : failure(6); }   // FILE_TYPE_DISK for L3's file tokens
inline BOOL GetConsoleMode(HANDLE,DWORD*) { return failure(6); }
inline DWORD GetConsoleCP() { return 0; }
inline DWORD GetConsoleOutputCP() { return 0; }
inline BOOL WriteConsoleA(HANDLE,void*,DWORD,DWORD*,void*) { return failure(6); }
inline BOOL WriteConsoleW(HANDLE,void*,DWORD,DWORD*,void*) { return failure(6); }
inline void LocalFree(void* p) { free(p); }
DWORD FormatMessageA(DWORD,const void*,DWORD,DWORD,char*,DWORD,va_list*);
char* GetEnvironmentStringsA();
GuestWide* GetEnvironmentStringsW();
inline void FreeEnvironmentStringsA(char* p) { delete[] p; }
inline void FreeEnvironmentStringsW(GuestWide* p) { delete[] p; }
BOOL SetEnvironmentVariableA(const char*,const char*);
DWORD GetCurrentDirectoryW(DWORD,wchar_t*);
inline UINT GetACP() { return 1252; }
inline UINT GetOEMCP() { return 437; }
inline DWORD GetUserDefaultLCID() { return 0x409; }
inline WORD GetUserDefaultLangID() { return 0x409; }
BOOL IsValidCodePage(UINT);
BOOL GetCPInfo(UINT,CPINFO*);
int MultiByteToWideChar(UINT,DWORD,const char*,int,GuestWide*,int);
int WideCharToMultiByte(UINT,DWORD,const GuestWide*,int,char*,int,const char*,BOOL*);
int WideCharToMultiByte(UINT,DWORD,const wchar_t*,int,char*,int,const char*,BOOL*);
template<class T> int map_string(DWORD,DWORD,const T*,int,T*,int);
template<class T> int compare_string(DWORD,DWORD,const T*,int,const T*,int);
template<class T> int locale_info(DWORD,DWORD,T*,int);
inline int LCMapStringA(DWORD l,DWORD f,const char* s,int n,char* d,int cap) {
    return map_string(l,f,s,n,d,cap);
}
inline int CompareStringA(DWORD l,DWORD f,const char* a,int n,const char* b,int m) {
    return compare_string(l,f,a,n,b,m);
}
inline int GetLocaleInfoA(DWORD l,DWORD f,char* d,int n) { return locale_info(l,f,d,n); }
inline int LCMapStringW(DWORD l,DWORD f,const GuestWide* s,int n,GuestWide* d,int cap) {
    return map_string(l,f,s,n,d,cap);
}
inline int CompareStringW(DWORD l,DWORD f,const GuestWide* a,int n,const GuestWide* b,int m) {
    return compare_string(l,f,a,n,b,m);
}
inline int GetLocaleInfoW(DWORD l,DWORD f,GuestWide* d,int n) { return locale_info(l,f,d,n); }
BOOL GetStringTypeA(DWORD,DWORD,const char*,int,WORD*);
BOOL GetStringTypeW(DWORD,const GuestWide*,int,WORD*);
inline int lstrcmpiA(const char* a,const char* b) { return strcasecmp(a,b); }
void lstrcpynW(GuestWide*,const GuestWide*,int);
BOOL IsValidLocale(DWORD,DWORD);
GEOID GetUserGeoID(GEOCLASS);
int GetGeoInfoA(GEOID,DWORD,char*,int,LANGID);
BOOL EnumSystemLocalesA(BOOL(*)(char*),DWORD);
int GetDateFormatA(DWORD,DWORD,SYSTEMTIME*,const char*,char*,int);
int GetTimeFormatA(DWORD,DWORD,SYSTEMTIME*,const char*,char*,int);
inline WORD _byteswap_ushort(WORD v) { return __builtin_bswap16(v); }
inline UINT timeBeginPeriod(UINT ms) { return ms && ms<=1000000 ? 0 : 97; }
using CRITICAL_SECTION=std::recursive_mutex;
inline void InitializeCriticalSection(CRITICAL_SECTION*) {}
inline void EnterCriticalSection(CRITICAL_SECTION* c) { c->lock(); }
inline void LeaveCriticalSection(CRITICAL_SECTION* c) { c->unlock(); }
using INIT_ONCE=std::once_flag; using PINIT_ONCE=INIT_ONCE*;
#define INIT_ONCE_STATIC_INIT {}
inline void InitOnceExecuteOnce(PINIT_ONCE once,BOOL(*fn)(PINIT_ONCE,PVOID,PVOID*),PVOID arg,PVOID* ctx) {
    std::call_once(*once,fn,once,arg,ctx);
}
template<size_t N> void strcpy_s(char (&out)[N],const char* s) { snprintf(out,N,"%s",s); }
inline void strcpy_s(char* out,size_t n,const char* s) { snprintf(out,n,"%s",s); }
BOOL GetUserNameA(char*,DWORD*);
DWORD GetPrivateProfileStringA(const char*,const char*,const char*,char*,DWORD,const char*);
int GetPrivateProfileIntA(const char*,const char*,int,const char*);
int BCryptGenRandom(void*,BYTE*,DWORD,DWORD);
