#pragma once
// Both runners provide kImage and the host stack bounds before including this file.
#if defined(_WIN32)
extern "C" u8 guest_space[];                                               // runtime/space.asm: this program owns the addresses of the game's image
static bool take(u32 at, u32 bytes) {
    if (at == kImage) { DWORD old; return reinterpret_cast<uintptr_t>(guest_space) <= at && VirtualProtect(reinterpret_cast<void*>(uintptr_t(at)), bytes, PAGE_READWRITE, &old); }
    return VirtualAlloc(reinterpret_cast<void*>(uintptr_t(at)), bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) != nullptr;
}
static void limits() { ULONG_PTR a, b; GetCurrentThreadStackLimits(&a, &b); g_hostLow = a; g_hostHigh = b; }
#else
static bool take(u32 at, u32 bytes) { return mmap(reinterpret_cast<void*>(uintptr_t(at)), bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != MAP_FAILED; }
static void limits() {}
#endif
