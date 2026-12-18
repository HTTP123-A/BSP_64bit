// listener_fix.cpp (L 13/12): Lua RemoveListener(kind, name) ended the game without a message (exit code 0xC000000D) when no such listener exists any more
// (LG, TRN9, several ships dying at once; found by crt_param.cpp). 0x980D30 ListenerManager::Remove looks the name up, then deletes the result without a check:
//   980D9B 85 ED            test ebp, ebp          (container of the iterator)
//   980D9D 75 05 E8 ..      jne / call _invalid_parameter
//   980DA4 8B 7C 24 14      mov edi, [esp+14h]     (node)
//   980DA8 3B 7D 04 ..      cmp edi, [ebp+4] (= end) / jne / call _invalid_parameter
//   980DB2                  delete the listener, erase the node
//   980DD6                  common exit
// Fix: not found -> common exit, nothing is removed; everything else as before. [fix] remove_listener=0 = the exe's own behaviour.
#include "../ultra.h"
#include <windows.h>
#include <cstdint>

namespace ultra::listenerfix {
namespace {
const uintptr_t g_found = 0x980DB2, g_exit = 0x980DD6;
volatile LONG g_missing;
void __cdecl Missing() {
    const LONG n = InterlockedIncrement(&g_missing);
    if (n <= 5 || n % 1000 == 0) Log("listener fix: RemoveListener for a listener that doesn't exist (%ld so far): ignored, the original game would have closed", n);
}
__declspec(naked) void Stub() {
    __asm {
        mov edi, [esp + 14h]
        test ebp, ebp
        jz gone
        cmp edi, [ebp + 4]
        je gone
        jmp dword ptr [g_found]
    gone:
        pushad
        cld
        call Missing
        popad
        jmp dword ptr [g_exit]
    }
}
}  // namespace
void Install() {
    if (!IniInt("fix", "remove_listener", 1)) return;
    static const uint8_t orig[9] = {0x85, 0xED, 0x75, 0x05, 0xE8, 0x6F, 0x59, 0x27, 0x00};
    HookJmp("listener fix: RemoveListener", 0x980D9B, orig, sizeof orig, reinterpret_cast<const void*>(&Stub));
}
}
