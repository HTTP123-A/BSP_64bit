// lowstack.h - host stack below 4 GB (our C++ hands addresses of its locals to translated code as u32). See lowstack.asm. Include <windows.h> first.
#pragma once
extern "C" unsigned long long run_on_stack(void* base, unsigned long long size, unsigned long long (*fn)(void*), void* arg);
// mem = committed read/write pages, at least 256 KB. Sets the guard page: an overflow then raises EXCEPTION_STACK_OVERFLOW and 64 KB stay for the handlers.
// A stack region can be used again after an overflow only when this is called again.
// The caller may be another thread than the one that gets the stack: its own StackLimit (TEB+10h) must not move. It did on one PC (14 Dec 2026, right after the guard page was set: __chkstk then
// probed into the guard page), so it is put back here and counted.
inline volatile LONG low_stack_moved; inline volatile unsigned long long low_stack_moved_to;
#if defined(_WIN32)
inline bool low_stack(void* mem, unsigned long long size) {
    DWORD o; char* p = (char*)mem; const unsigned long long limit = __readgsqword(0x10);
    const bool ok = size >= 0x40000 && VirtualProtect(p, 0x10000, PAGE_READWRITE, &o) && VirtualProtect(p + 0x10000, 0x1000, PAGE_READWRITE | PAGE_GUARD, &o);
    const unsigned long long now = __readgsqword(0x10); if (now != limit) { __writegsqword(0x10, limit); low_stack_moved_to = now; InterlockedIncrement(&low_stack_moved); }
    return ok;
}
#else
// Linux boot (clean/linux/boot/lowstack_linux.S): no TEB stack bounds; the guard page is a PROT_NONE page 64 KB above the bottom, the same place
// as on Windows; eh/ on Linux turns a fault there into EXCEPTION_STACK_OVERFLOW (handled on the signal stack).
inline bool low_stack(void* mem, unsigned long long size) {
    char* p = (char*)mem; DWORD o;                                       // VirtualProtect, not mprotect: the page table of windows.h must see it
    return size >= 0x40000 && VirtualProtect(p, 0x10000, PAGE_READWRITE, &o) && VirtualProtect(p + 0x10000, 0x1000, PAGE_NOACCESS, &o);
}
#endif
