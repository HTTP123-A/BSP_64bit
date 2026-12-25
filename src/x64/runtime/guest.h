// guest.h - the only header an import shim, the EH/thread code or the boot program needs. "Guest" = the translated 32-bit exe.
// Guest addresses are u32 and valid host pointers at the same time (guest base 0). Rules: INTERFACE.md.
#pragma once
#include "x32lift.h"
#undef R          // macro of the generated code, collides with template parameters
#include <initializer_list>
#include <cstddef>
#include <string>
namespace x32 {
// ---- guest memory (runtime/mem.cpp)
template <class T = void> static inline T* gp(u32 a) { return (T*)(uintptr_t)a; }          // guest address -> host pointer (0 -> null)
u32 ga(const void* p);                          // host pointer -> guest address; stops the program if it is not below 4 GB
u32 gmalloc(u32 n, bool zero = false);          // guest heap: thread-safe, 16-byte aligned; 0 = full
void gfree(u32 p);
u32 gsize(u32 p);                               // size asked for
u32 grealloc(u32 p, u32 n, bool zero = false);
u32 gpages(u32 bytes, u32 at = 0, bool commit = true, u32 protect = 4);   // page memory below 4 GB (VirtualAlloc granularity); 0 = failed
bool gpages_free(u32 p); int gpages_at(u32 a, u32& base, u32& bytes); void gpages_report(); bool gpages_short();   // short: less than 256 MB left below 2 GB. Give back with gpages_free, never with VirtualFree: it is a piece of one reservation
u32 gstr(const char* s); u32 gwstr(const wchar_t* s);                      // copy into the guest heap

// ---- handles. Kernel handles, HWND, HDC, HICON...: Windows keeps them inside 32 bits. HMODULE, SOCKET from 64-bit code, COM pointers: objects table
static inline u32 h32(const void* h) { return (u32)(uintptr_t)h; }
template <class H = void*> static inline H h64(u32 h) { return (H)(intptr_t)(s32)h; }        // sign-extended: INVALID_HANDLE_VALUE survives
u32 obj_new(const char* type, void* host);      // 64-bit host pointer -> guest token 0xE0000000+n (never dereferenced by the guest)
void* obj_get(u32 token, const char* type);     // null when wrong type / freed
void obj_del(u32 token);

// ---- calls into guest code (callbacks). c = the Cpu of THIS thread. Pushes st (first = [esp+4]), runs, puts esp back (stdcall and cdecl callee). Returns eax
u32 gcall(Cpu& c, u32 va, std::initializer_list<u32> st = {}, u32 ecx = 0, u32 edx = 0);
Cpu* cur();                                     // Cpu of this thread; null on a thread the guest never saw
Cpu* attach(const char* name, u32 stack = 0x100000);   // makes Cpu + guest stack + guest TEB for a host thread (eh/threads.cpp)
void detach();

// ---- import shims. One function per import, in imports/imp_<dll>.cpp
struct Imp { const char* dll; const char* name; void (*fn)(Cpu&); Imp* next; Imp(const char* d, const char* n, void (*f)(Cpu&)); };
// IMP(kernel32, GetTickCount, 0) { RET32(GetTickCount()); }     n = number of 32-bit stack words, callee pops them (stdcall)
// IMPC(dll, name)            { ... }                            cdecl: caller pops
// IMPO(xlive, 5000, 3)       { ... }                            by ordinal "#5000"
// IMPN(fmodex, tag, "?init@System@FMOD@@...", 4) { ... }        name that is no C identifier
#define IMP_(dll, tag, str, n) static void s_##dll##_##tag(x32::Cpu& c); \
    static void p_##dll##_##tag(x32::Cpu& c) { const x32::u32 sp_ = c.esp; s_##dll##_##tag(c); c.esp = sp_ + 4u + 4u * (n); } \
    static x32::Imp i_##dll##_##tag(#dll, str, p_##dll##_##tag); static void s_##dll##_##tag(x32::Cpu& c)
#define IMP(dll, name, n) IMP_(dll, name, #name, n)
#define IMPC(dll, name) IMP_(dll, name, #name, 0)
#define IMPO(dll, ord, n) IMP_(dll, o##ord, "#" #ord, n)
#define IMPN(dll, tag, str, n) IMP_(dll, tag, str, n)
#define A(i) (x32::m32(c.esp + 4u + 4u * (i)))                       // i-th stack argument (read/write)
#define AP(T, i) (x32::gp<T>(A(i)))                                  // as pointer into guest memory
#define AF(i) (x32::mf(c.esp + 4u + 4u * (i)))                       // float argument
#define RET32(v) do { c.eax = (x32::u32)(v); return; } while (0)
#define RET64(v) do { const x32::u64 r_ = (x32::u64)(v); c.eax = (x32::u32)r_; c.edx = (x32::u32)(r_ >> 32); return; } while (0)
u32 import_address(const char* dll, const char* name);               // guest function pointer of a shim (GetProcAddress); 0 = none
u32 host_fn(const char* name, void (*fn)(Cpu&));                     // guest function pointer for any host function (vtables, callbacks)
bool set_fn(u32 va, void (*fn)(Cpu&), const char* who);              // replace an exe function by host code; false = already replaced (logged)
Fn wrap_fn(u32 va, Fn fn);                                           // puts fn round what runs now and returns that; null = no such function
Fn core_fn(u32 va);                                                  // the translated function itself, whatever replaces it now (wrappers, switch off)
void set_err(u32 e); u32 get_err();

// ---- leaving a function from the middle (C++ catch, __except, longjmp). Landing points: eh/resume.tsv (found by ebp) and the calls of _setjmp3 (by esp)
// call(c, va) / TAILI with va = a landing point does this by itself, so the exe's own longjmp, _JumpToContinuation and __except_handler3 work as translated.
struct Resume { u32 va, owner, frame; };                             // thrown by the host: unwinds host frames of translated code up to the owner's frame
[[noreturn]] void resume_at(Cpu& c, u32 va);                         // c holds esp / ebp / registers as the machine code had them at the jump

extern volatile u64 g_vtime;                              // 0 = real time; else the time all clocks of the guest show, in 100 ns (boot/autostart.cpp, fixed=1: 50 ms per frame, so runs can be compared)
// ---- files (runtime/paths.cpp): EVERY shim that opens, deletes, renames, lists or creates a file goes through path_map. write = any access that can change something
std::wstring path_map(const std::wstring& guest, bool write); std::wstring path_map(const char* guest, bool write);
const std::wstring& game_dir(); const std::wstring& overlay_dir();    // base folder (read only) and the folder that takes all writes; directory lists = both merged
std::wstring path_full(const std::wstring& guest); std::wstring guest_cwd(); void guest_chdir(const std::wstring& dir);   // the guest's current folder is a variable; the process never enters the game folder
const wchar_t* writable(const std::wstring& p);           // for every real call that changes the disk: stops the run when the path lies in the game folder
std::wstring path_rel(const std::wstring& guest);                     // path relative to the game folder
bool path_deleted(const std::wstring& guest); void path_delete(const std::wstring& guest);   // "the guest deleted this file / folder of the game folder": marker overlay\<path>.g64deleted; the original stays
void paths_init(const wchar_t* base, const wchar_t* overlay);

// ---- log / stop
void glog(const char* fmt, ...);                                     // boot/guest64.log
extern __declspec(thread) u64 t_fault_ip; std::string fault_place();  // the place in the program of the last guest fault of this thread, with its callers
[[noreturn]] void gstop(Cpu* c, const char* fmt, ...);               // log + guest stack + host stack + end of process
extern volatile xlong32 g_saves_off;                                  // 16/12: set at a guest fault or a STOP: no profile / save file is written after it (imp_kernel32_file.cpp)
void saves_off(const char* why);
}
