# guest64 interface (one page; code: `runtime/guest.h`)

The translated exe runs in one x64 process. Every exe function is `f(Cpu& c)`. Guest address = `u32` = real pointer (guest base 0, all below 4 GB).

**Who owns what** (nobody edits another's files; ask the lead for a runtime change)
| Folder | Owner |
|---|---|
| `runtime/` `lifter/` `patches/` `boot/` `d3d9/` | lead |
| `imports/imp_<dll>.cpp` + `imports/IMPORTS.tsv` (443 rows: set state `done` / `stub`) + `tests/imports/` | helper A |
| `eh/eh.cpp` `eh/threads.cpp` `eh/tls.cpp` `eh/seh.cpp` `eh/gen_resume.py` -> `eh/resume.tsv` + `tests/eh/` | helper B |

**Import shim**
```cpp
#include "../runtime/guest.h"
IMP(kernel32, GetTickCount, 0) { RET32(GetTickCount()); }                       // stdcall, n stack words, popped for you
IMP(kernel32, ReadFile, 5) { RET32(ReadFile(h64(A(0)), AP(void,1), A(2), AP(DWORD,3), nullptr)); }
IMPC(user32, wsprintfA) {...}  IMPO(xlive, 5000, 1) {...}  IMPN(fmodex, sys_close, "?close@System@FMOD@@QAG?AW4FMOD_RESULT@@XZ", 1) {...}
```
- `A(i)` word, `AP(T,i)` pointer, `AF(i)` float. 64-bit values take two words. Result: `RET32` / `RET64`. A float result goes on `c.st` (FPUSH).
- **Structs holding pointers, handles or `size_t` have another layout in x64.** Define `G_xxx` with `u32` fields and convert. Never pass a guest `OVERLAPPED`, `CRITICAL_SECTION`, `WNDCLASS`, `MSG`, `STARTUPINFO`, `WIN32_FIND_DATA` (fine: no pointers) without checking.
- Critical section: own recursive lock inside the 24 guest bytes (helper A); fields stay readable like the 32-bit ones.
- Guest memory: `gmalloc/gfree/gsize/grealloc` (HeapAlloc family), `gpages` (VirtualAlloc, mapped files). Anything the guest keeps a pointer to must come from there.
- Handles: kernel handles, HWND, HDC fit 32 bits: `h32()` / `h64()`. HMODULE, COM and library objects: `obj_new/obj_get/obj_del`. COM objects the guest calls need a guest vtable made of `host_fn()` addresses.
- Last error: after a Win32 call that sets it, `set_err(::GetLastError())`.
- Callback into the guest: `gcall(c, va, {args})` on a guest thread. On a thread made by a library: `attach("name")` first, `detach()` at the end.
- `GetProcAddress` -> `import_address()`; unknown name -> 0 + log line, like an old Windows. A missing import stops the program with its name.
- Policy now: no window shown, no sound, no input. Windows hidden, FMOD/Bink/DirectInput/XInput answer "no device" the way the real DLL does. xlive: port `BSP_Source/src/xlive` (offline).

**Exceptions** (helper B). `fs:[0]` of the guest TEB is the real guest chain. `RaiseException` walks it with `gcall` on the handlers; the exe's own `__CxxFrameHandler3` (translated) finds the catch, calls `RtlUnwind` (shim) and the catch piece. The jump back into the parent function needs no work from you: when translated code jumps to or calls an address of `eh/resume.tsv`, `call()` runs `resume_at(c, va)`: a host C++ exception removes the host frames up to the owner's frame (the nearest one above `c.ebp`) and the function goes on at that label with the registers in `c`. So the exe's own CRT (`_JumpToContinuation`, `__except_handler3`, `longjmp`, `_setjmp3`) stays translated. Format of `eh/resume.tsv`: `function_va<TAB>resume_va;resume_va` (catch continuations, `__except` blocks; `_setjmp3` is found by the lifter). `eh/entries.tsv`: all funclets and handler stubs, they become functions of their own. Faults of the CPU: a vectored handler logs guest and host stack, then stops.

**Threads** (helper B). One `Cpu`, one guest stack (asked size, guard page), one guest TEB (4 KB: +0 chain, +4/+8 stack bounds, +18h self, +24h thread id, +2Ch TLS array, +34h last error, +E10h TLS slots) per thread; `g_fs` is thread-local. Host stack 16 MB reserve. Control word starts 0x27F. Suspend/Resume/priority/affinity on the real handle.

**Rules.** C++20, MSVC x64, no warnings switched to errors. Build only with `build.py` (low priority, few compilers). Every file < 1,500 lines. Own small test for each shim group against the same call from a 32-bit program or the Microsoft documentation. Commit only your own files in this local git; never push. Never start the game; game files only from the copy named in `boot/paths.txt`.

**Two parts.** `game_core/` = the translated exe (generated, never edited, own lib). `clean/` = our C++ that replaces single functions: `REPLACE(va, module, name) {...}`, switches in `clean/replace.ini`. Clean code may keep its own data above 4 GB; only what translated code points to must come from guest memory.
