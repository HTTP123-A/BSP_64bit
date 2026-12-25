// vq_test_native.cpp - the part of vq_test built with clean/linux/native/inc/windows.h, as the game's rows and modules are
#include <windows.h>
bool nativeProtect(void* p, size_t n, bool open) { DWORD old; return VirtualProtect(p, n, open ? PAGE_READWRITE : PAGE_NOACCESS, &old); }
