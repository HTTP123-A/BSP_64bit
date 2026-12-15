// test_shims.cpp - imports only the test program needs (the game exe does not import them)
#include "../../runtime/guest.h"
#include <windows.h>
namespace x32 {
extern const Entry more_table[]; extern const u32 more_table_n; const Entry more_table[1] = {}; const u32 more_table_n = 0;      // second function table of the runtime: not used here
IMP(kernel32, GetExitCodeThread, 2) { RET32(GetExitCodeThread(h64(A(0)), AP(DWORD, 1))); }
IMP(kernel32, VirtualProtect, 4) { RET32(VirtualProtect(AP(void, 0), A(1), A(2), AP(DWORD, 3))); }
}
