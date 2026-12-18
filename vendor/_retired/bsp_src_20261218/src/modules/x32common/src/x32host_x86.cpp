// x32host_x86.cpp - hybrid (x86, in the game process) bridge for the lifted UI/menu functions. CHƯA THỬ (not run in game).
// Not linked by default (replace=0): L adds it to the hybrid DLL together with lift/ui_*.cpp + src/x32rt.cpp when a
// function is switched on. Two directions:
//   exe -> lifted: x32_enter (naked) - the hook stub at the exe VA is `push VA; jmp x32_enter` (6+5 bytes).
//       The guest keeps using the REAL stack (c.esp = esp at the hook = return address of the exe caller, args above);
//       the C++ of the lifted function runs on a private per-thread stack, so the two never overlap.
//       x87: c.cw = the caller's fnstcw (rule 11/12: precision follows the caller, like guns::PcScope); values the
//       lifted function leaves on its virtual x87 stack (float return) are loaded onto the real FPU before returning.
//   lifted -> exe: x32::g_ext = host_ext - runs the exe function on the real (guest) stack with the Cpu registers,
//       stores the registers back; values the callee leaves on the real FPU (float return) go onto c.st.
// Build: x86, /arch:SSE2 (default) so the C++ double math of the lift never depends on the real x87 control word.
// GAP #8 (claude2 d1, 12/12, CHUA THU in game) - TEB stack bounds, fiber style: NtTib StackBase / StackLimit (fs:[4] / fs:[8])
//   always describe the stack esp is on. x32_enter_common saves the caller's pair under the Cpu and sets the private block
//   [base, base + PRIV_STACK); x32_ext puts the caller's pair back while the exe callee runs on the guest (real) stack and
//   ext_back sets the private pair again; the return restores the caller's pair. Nesting = one save area per Cpu (LIFO on the
//   private stack), threads = one TEB + one Tls each. No lock, no system call on the hot path.
//   Why not one window covering both stacks: x86 RtlUnwind (SysWOW64 ntdll, read 12/12) raises STATUS_BAD_STACK when a
//   record's HANDLER lies inside [StackLimit, StackBase): a window spanning the real stack .. the private block contains the
//   exe / DLL code between them, so every handler would be "on the stack" (measured: C0000028).
//   DeallocationStack (fs:[0xE0C]) is NOT changed: the kernel grows a stack on a guard-page hit only when
//   DeallocationStack <= address < StackBase, then lowers StackLimit. Keeping the real value (+ a private block ABOVE the
//   thread stacks: MEM_TOP_DOWN) keeps a guest-frame write that hits the real guard page while the private pair is active a
//   normal growth (else STATUS_GUARD_PAGE_VIOLATION). The private block is fully committed and has no PAGE_GUARD page, so it
//   never needs that logic. A StackLimit the kernel lowered meanwhile is carried into the saved caller pair (never restore a
//   stale, higher limit). Entry also probes 16 KB of the real stack under the guest esp while the real pair is still active.
//   Not covered (see REPORT): an exe callee's exception caught by a handler registered on the private stack (the private record
//   is outside the real pair), and a fault in lifted C++ caught by an exe frame on the real stack (RtlUnwind order).
#if defined(_M_IX86)
#include "x32lift.h"
#include "slot_watch.h"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
namespace ultra { void Log(const char* fmt, ...); void LogSync(); }   // L 12/12: global ultra:: (not x32::ultra)
namespace x32 {
extern void (*g_pres_log)(u32, u32, const u32*, const Cpu&);
extern void (*g_slot_arm)(u32);
struct Tls {
    u8* stack;          // +0  private stack base
    u32 priv_esp;       // +4  private esp while an exe callee runs
    Cpu* c;             // +8
    u32 target;         // +C
    u32 top0;           // +10 FPU TOP before the exe callee
    u32 ret_eax, ret_ecx, ret_edx;   // +14
    double fv[8];       // +20 values the exe callee left on the FPU
    u32 nf;             // +60
    u8* next;           // +64 where the next x32_enter puts its Cpu (top of the free private stack)
    u32 cw0;            // +68 host x87 control word while an exe callee runs with the guest's (DX11 12/12)
};
extern "C" volatile long x32_fpu_not_empty = 0;   // DX11 12/12: real FPU not empty when x32_ext loads the guest stack
// o_port_entry_cost x32 step a (12/12, CHUA THU): [hook] lift_checks for the x32 host, written ONCE by the installers that use
// x32_enter (phy_lift_install, ui_menu_install) before their HookJmp. 1 (initial) = today's behaviour exactly.
extern "C" volatile int x32_lift_checks = 1;
// L 12/12 (A19i sweep F1: IJN02 2/2 wrote below the private stack): 256 KB was too small for the ShipAi exe<->lift recursion
// (0x9DE5B0 -> 0x9DC2E0 -> ...), and nothing bounded it: a nested Cpu / lifted frame below the block landed in whatever
// memory lay there (a free page = AV; a committed allocation = SILENT corruption). Now: 2 MB committed, a 64 KB reserved,
// never-committed guard right below it (any touch, incl. __chkstk probes, faults at once), and x32_enter_common refuses an
// entry with less than X32_ROOM bytes left (exception X32_STACK_EXHAUSTED, logged by the crash logger with its code).
static const u32 PRIV_STACK = 2 * 1024 * 1024;
static const u32 PRIV_GUARD = 64 * 1024;
static const u32 X32_ROOM = 64 * 1024;
#define X32_STACK_EXHAUSTED 0xE0503258u   // 'X32S'
extern "C" __declspec(noreturn) void __cdecl x32_stack_exhausted() {
    RaiseException(X32_STACK_EXHAUSTED, EXCEPTION_NONCONTINUABLE, 0, nullptr);
    for (;;) {}
}
// GAP #8: x32_enter_common / x32_ext use these as literals (inline asm reads a C name as memory)
static_assert(PRIV_STACK == 0x200000u, "asm literal 0x200000");
#define X32_TEB_MAGIC 0x58544542u   // 'BETX' at Cpu-0x10: this Cpu was set up by x32_enter_common (its save area is valid)
static DWORD g_tls = TLS_OUT_OF_INDEXES;
extern "C" volatile long x32_teb_below = 0;   // GAP #8: private blocks below their thread's stack (guard growth, see top)
// step b (o_port_entry_cost x32, CHUA THU): lift_checks=0 reads the thread's Tls* from a thread_local (fs:[2Ch] TLS array,
// 3 loads, no call). TlsGetValue is a call into kernelbase on every x32_enter / x32_ext / ext_back AND clears the thread's
// LastError (documented: "calls SetLastError to clear"), i.e. an exe callee's GetLastError value did not survive ext_back.
// The thread_local only caches what the slow path below returns (same Tls object, same thread); lift_checks=1 = today.
static thread_local Tls* t_x32_tls_fast = nullptr;
extern "C" Tls* __cdecl x32_tls() {   // only clobbers eax ecx edx
    if (!x32_lift_checks) { if (Tls* f = t_x32_tls_fast) return f; }
    if (g_tls == TLS_OUT_OF_INDEXES) g_tls = TlsAlloc();
    Tls* t = (Tls*)TlsGetValue(g_tls);
    if (!t) {
        t = (Tls*)VirtualAlloc(nullptr, sizeof(Tls), MEM_COMMIT, PAGE_READWRITE);
        if (!t) return nullptr;
        // GAP #8: MEM_TOP_DOWN = above the thread stacks (they are reserved bottom-up), see the note at the top
        u8* r = (u8*)VirtualAlloc(nullptr, PRIV_GUARD + PRIV_STACK, MEM_RESERVE | MEM_TOP_DOWN, PAGE_NOACCESS);   // guard stays reserved only
        if (r && (u32)(uintptr_t)r < __readfsdword(4)) _InterlockedIncrement(&x32_teb_below);
        t->stack = r && VirtualAlloc(r + PRIV_GUARD, PRIV_STACK, MEM_COMMIT, PAGE_READWRITE) ? r + PRIV_GUARD : nullptr;
        if (!t->stack || !TlsSetValue(g_tls, t)) {
            if (r) VirtualFree(r, 0, MEM_RELEASE);
            VirtualFree(t, 0, MEM_RELEASE);
            return nullptr;
        }
        t->next = t->stack + PRIV_STACK - 0x200;

    }
    if (!x32_lift_checks) t_x32_tls_fast = t;   // step b
    return t;
}
// ---------------- exe -> lifted
// L 12/12 (IJN01/IJN02/USN01-jet: a ShipAi list slot held x32_ext's ext_back): which lifted function runs on this thread
static thread_local u32 t_x32_va, t_x32_esp0;   // running lifted fn + its guest esp at entry (= &exe return address)
extern "C" void __stdcall x32_enter_c(Cpu* c, u32 va) {
    c->user = (void*)(uintptr_t)m32(c->esp);   // return address of the exe caller
    c->top = 0;
    const u32 outer = t_x32_va, outer_esp = t_x32_esp0; t_x32_va = va; t_x32_esp0 = c->esp;
    const u32 b0 = c->ebx, p0 = c->ebp, s0 = c->esi, d0 = c->edi;
    find(va)(*c);                              // RET(n): c.esp = esp_at_hook + 4 + n
    if (g_pres_chk) pres_chk((u32)(uintptr_t)c->user, va, b0, p0, s0, d0, *c);   // what the exe caller gets back
    t_x32_va = outer; t_x32_esp0 = outer_esp;
}
// A guarded UI stub supplies its compiled function directly, outside find().
extern "C" void __stdcall x32_run_ui(Cpu* c, Fn fn) {
    c->user = reinterpret_cast<void*>(static_cast<uintptr_t>(m32(c->esp)));
    c->top = 0;
    const u32 outer = t_x32_va, outer_esp = t_x32_esp0; t_x32_va = 0x00001001u; t_x32_esp0 = c->esp;   // 1001 = a UI stub
    fn(*c);
    t_x32_va = outer; t_x32_esp0 = outer_esp;
}
extern "C" int __cdecl x32_ui_room() {
    Tls* t = x32_tls();
    return t && t->stack && t->next >= t->stack + 65536;
}
extern "C" void x32_enter_common();
extern "C" __declspec(naked) void x32_enter_ui() {
    __asm push offset x32_run_ui
    __asm jmp x32_enter_common
}
extern "C" __declspec(naked) void x32_enter() {
    __asm push offset x32_enter_c
    __asm jmp x32_enter_common
}
// step b (o_port_entry_cost x32, CHUA THU): O(1) dispatch. The stub pushes the address of its table row {va, fn} instead of
// the VA, so no find() (a binary search over every registered table) per entry. Same function as find(va) returns: the
// installer hooks a VA only when find(va) was null before its own table had it, and tables registered later come after
// it in find()'s order (phy_lift_install.cpp). Everything else is x32_enter_c line by line.
extern "C" void __stdcall x32_enter_d(Cpu* c, const Entry* e) {
    const u32 va = e->va;
    c->user = (void*)(uintptr_t)m32(c->esp);   // return address of the exe caller
    c->top = 0;
    const u32 outer = t_x32_va, outer_esp = t_x32_esp0; t_x32_va = va; t_x32_esp0 = c->esp;
    const u32 b0 = c->ebx, p0 = c->ebp, s0 = c->esi, d0 = c->edi;
    e->fn(*c);                                 // RET(n): c.esp = esp_at_hook + 4 + n
    if (g_pres_chk) pres_chk((u32)(uintptr_t)c->user, va, b0, p0, s0, d0, *c);
    t_x32_va = outer; t_x32_esp0 = outer_esp;
}
extern "C" __declspec(naked) void x32_enter_direct() {   // stub: push <const Entry*>; jmp x32_enter_direct
    __asm push offset x32_enter_d
    __asm jmp x32_enter_common
}
extern "C" __declspec(naked) void x32_no_room() {   // jumped to from x32_enter_common with eax/ecx/edx still pushed
    __asm call x32_stack_exhausted
}
extern "C" __declspec(naked) void x32_enter_common() {
    // [esp] = dispatcher, [esp+4] = VA or function, [esp+8] = exe return address.
    // The Cpu lives on the private stack at Tls::next (nested entries through x32_ext move next down).
    __asm {
        push eax
        push ecx
        push edx
        call x32_tls
        test eax, eax                          // L 12/12: no Tls (allocation failed) -> refuse, never deref null
        jz x32_no_room
        mov edx, eax                           // GAP #8: edx = Tls* (the guest edx is already saved at [esp])
        mov ecx, [eax]                         // private stack base
        add ecx, 0x10000                       // X32_ROOM (literal: inline asm would read a C name as memory)
        mov eax, [eax + 0x64]                  // Tls::next = Cpu*
        cmp eax, ecx                           // L 12/12: room for this Cpu + the lifted frames below it
        jb x32_no_room
        pop dword ptr [eax + 0x08]
        pop dword ptr [eax + 0x04]
        pop dword ptr [eax + 0x00]
        mov [eax + 0x0C], ebx
        lea ecx, [esp + 8]
        mov [eax + 0x10], ecx                  // c.esp -> return address of the exe caller
        mov [eax + 0x14], ebp
        mov [eax + 0x18], esi
        mov [eax + 0x1C], edi
        fnstcw word ptr [eax + 0x24]           // c.cw = caller's control word
        // GAP #8: probe 16 KB of the real stack under the guest esp while the real pair is active (guest frames grow there)
        mov ecx, [esp - 0x1000]
        mov ecx, [esp - 0x2000]
        mov ecx, [esp - 0x3000]
        mov ecx, [esp - 0x4000]
        // GAP #8: save area = the 16 free bytes under the Cpu (esp starts at Cpu - 0x10):
        // [Cpu-4] caller StackBase, [Cpu-8] caller StackLimit, [Cpu-0xC] private base (= StackLimit set here), [Cpu-0x10] magic
        mov ecx, dword ptr fs:[4]
        mov [eax - 4], ecx
        mov ecx, dword ptr fs:[8]
        mov [eax - 8], ecx
        mov ecx, [edx]                         // private base = lowest committed byte (the guard below is reserved only)
        mov [eax - 0x0C], ecx
        mov dword ptr [eax - 0x10], 0x58544542 // X32_TEB_MAGIC
        mov dword ptr fs:[8], ecx
        add ecx, 0x200000                      // private top = base + PRIV_STACK
        mov dword ptr fs:[4], ecx
        mov edi, [esp + 4]                     // VA or UI function
        mov ebp, [esp]                         // dispatcher
        mov esi, eax                           // esi = Cpu* (callee-saved through the C call)
        lea esp, [eax - 0x10]                  // private stack below the Cpu
        push edi
        push esi
        call ebp
        // virtual x87 stack -> real FPU, deepest value first, so ST0 ends equal to c.ST(0)
        mov ecx, [esi + 0x20]                  // c.top
        neg ecx
        and ecx, 7                             // depth = (0 - top) & 7
        jz fpu_done
    fpu_loop:
        mov eax, [esi + 0x20]
        add eax, ecx
        dec eax
        and eax, 7
        fld qword ptr [esi + 0x28 + eax * 8]
        dec ecx
        jnz fpu_loop
    fpu_done:
        // GAP #8: caller's pair back. If the kernel lowered StackLimit while the private pair was active (a guest-frame
        // write hit the real guard page), that value is the real stack's new limit: keep it, never the stale saved one.
        mov ecx, dword ptr fs:[8]
        cmp ecx, [esi - 0x0C]
        je teb_exit_lim
        cmp ecx, [esi - 8]
        jae teb_exit_lim
        mov [esi - 8], ecx
    teb_exit_lim:
        mov ecx, [esi - 4]
        mov dword ptr fs:[4], ecx
        mov ecx, [esi - 8]
        mov dword ptr fs:[8], ecx
        mov dword ptr [esi - 0x10], 0          // save area closed
        mov edx, [esi + 0x10]                  // final guest esp (after ret N)
        mov eax, [esi + 0xE8]                  // c.user = return address
        mov [edx - 4], eax                     // return through the slot under the final esp
        mov eax, [esi + 0x00]
        mov ecx, [esi + 0x04]
        mov ebx, [esi + 0x0C]
        mov ebp, [esi + 0x14]
        mov edi, [esi + 0x1C]
        mov edx, [esi + 0x10]
        sub edx, 4
        push dword ptr [esi + 0x08]            // edx value
        push dword ptr [esi + 0x18]            // esi value
        pop esi
        xchg edx, [esp]                        // edx = its value, [esp] = final esp - 4
        pop esp                                // esp -> slot holding the return address
        ret                                    // pops it: esp = final guest esp
    }
}
// ---------------- step c (o_port_entry_cost x32, CHUA THU): LEAF functions without the private stack
// Used only with lift_checks=0 and only for the VAs of the generated leaf tables (bench/x32/leaf_scan.py: the lifted C++ makes
// no call / tail call / fs: access, the lifter's meta has no call and esp_bad=0, the exe bytes have no call, no indirect jump,
// no fs:, no esp write but push / pop / sub|add|and esp,imm / mov esp,ebp; frame = upper bound of the bytes written below the
// entry esp, <= x32_leaf_frame_max, checked by the installer). Such a function never reaches x32_ext, so nothing ever runs
// on the guest stack below it: its C++ (Cpu + lifted frame + dispatcher) can live on the REAL stack X32_LEAF_GAP bytes under
// the guest esp. No Tls, no private block, no TEB StackBase/StackLimit swap (the real pair stays right: esp never leaves the
// real stack). Same 16 KB probe as x32_enter_common (same pages, same order). Return: identical to x32_enter_common.
// Layout (g = guest esp = &exe return address): [g - S, g) guest frame (S <= 0xC0), Cpu at (g - 0x220) & ~15 (0x120 bytes,
// ends at or below g - 0x100), save area / C++ frames below the Cpu.
extern "C" const unsigned x32_leaf_frame_max = 0xC0;   // X32_LEAF_GAP (0x100, asm literal below) - 0x40
extern "C" __declspec(naked) void x32_enter_leaf_common() {
    // [esp] = dispatcher, [esp+4] = const Entry* or UI function, [esp+8] = exe return address
    __asm {
        push eax
        push ecx
        push edx                               // [esp+0Ch] dispatcher, [esp+10h] arg, [esp+14h] return (g = esp + 14h)
        mov ecx, [esp + 0x0C - 0x1000]         // the probe of x32_enter_common (it runs at g - 8 = esp + 0Ch here)
        mov ecx, [esp + 0x0C - 0x2000]
        mov ecx, [esp + 0x0C - 0x3000]
        mov ecx, [esp + 0x0C - 0x4000]
        mov ecx, esp                           // ecx = the three saved registers + dispatcher + arg
        lea esp, [esp + 0x14 - 0x100 - 0x120]  // g - X32_LEAF_GAP - sizeof Cpu area
        and esp, 0xFFFFFFF0                    // esp = Cpu* (everything written below is above esp)
        mov eax, [ecx + 8]
        mov [esp + 0x00], eax                  // c.eax
        mov eax, [ecx + 4]
        mov [esp + 0x04], eax                  // c.ecx
        mov eax, [ecx]
        mov [esp + 0x08], eax                  // c.edx
        mov [esp + 0x0C], ebx
        lea eax, [ecx + 0x14]
        mov [esp + 0x10], eax                  // c.esp -> return address of the exe caller
        mov [esp + 0x14], ebp
        mov [esp + 0x18], esi
        mov [esp + 0x1C], edi
        fnstcw word ptr [esp + 0x24]           // c.cw = caller's control word
        mov edi, [ecx + 0x10]                  // Entry* or UI function
        mov ebp, [ecx + 0x0C]                  // dispatcher
        mov esi, esp                           // esi = Cpu*
        sub esp, 0x10                          // the 16 bytes under the Cpu, as in x32_enter_common
        mov dword ptr [esi - 0x10], 0          // no X32_TEB_MAGIC: x32_ext would never swap the TEB pair for this Cpu
        push edi
        push esi
        call ebp
        // virtual x87 stack -> real FPU, deepest value first (as x32_enter_common)
        mov ecx, [esi + 0x20]
        neg ecx
        and ecx, 7
        jz leaf_fpu_done
    leaf_fpu_loop:
        mov eax, [esi + 0x20]
        add eax, ecx
        dec eax
        and eax, 7
        fld qword ptr [esi + 0x28 + eax * 8]
        dec ecx
        jnz leaf_fpu_loop
    leaf_fpu_done:
        mov edx, [esi + 0x10]                  // final guest esp (after ret N)
        mov eax, [esi + 0xE8]                  // c.user = return address
        mov [edx - 4], eax
        mov eax, [esi + 0x00]
        mov ecx, [esi + 0x04]
        mov ebx, [esi + 0x0C]
        mov ebp, [esi + 0x14]
        mov edi, [esi + 0x1C]
        mov edx, [esi + 0x10]
        sub edx, 4
        push dword ptr [esi + 0x08]            // edx value
        push dword ptr [esi + 0x18]            // esi value
        pop esi
        xchg edx, [esp]
        pop esp
        ret
    }
}
extern "C" __declspec(naked) void x32_enter_leaf_direct() {   // stub: push <const Entry*>; jmp x32_enter_leaf_direct
    __asm push offset x32_enter_d
    __asm jmp x32_enter_leaf_common
}
extern "C" __declspec(naked) void x32_enter_ui_leaf() {       // ui_menu GateLeaf: [esp] = compiled function
    __asm push offset x32_run_ui
    __asm jmp x32_enter_leaf_common
}
static_assert(sizeof(Cpu) <= 0x120, "leaf Cpu area");
// ---------------- lifted -> exe
extern "C" void __cdecl x32_ext_after(Tls* t) {
    Cpu& c = *t->c;
    c.eax = t->ret_eax; c.ecx = t->ret_ecx; c.edx = t->ret_edx;
    for (u32 i = t->nf; i-- > 0;) { c.top = (c.top - 1) & 7; c.st[c.top & 7] = t->fv[i]; }
}
// __stdcall (Cpu* c, u32 target): CALLD/CALLI pushed the lifted return site at c.esp; the real call reuses that slot.
extern "C" __declspec(naked) void __stdcall x32_ext(Cpu* c, u32 target) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        call x32_tls
        mov ebx, eax                           // ebx = Tls*
        mov esi, [esp + 20]                    // Cpu*
        mov eax, [esp + 24]
        // A hooked exe callee may re-enter this bridge on the same thread.
        push dword ptr [ebx + 4]
        push dword ptr [ebx + 8]
        push dword ptr [ebx + 0x10]
        push dword ptr [ebx + 0x68]            // nested: this call's saved host CW slot
        mov [ebx + 8], esi
        mov [ebx + 0xC], eax                   // target
        mov [ebx + 4], esp                     // private esp
        push dword ptr [ebx + 0x64]            // old next (restored after the call)
        mov [ebx + 4], esp
        lea eax, [esp - 0x200]
        mov [ebx + 0x64], eax                  // nested x32_enter: Cpu below this frame
        fnstsw ax
        shr eax, 11
        and eax, 7
        mov [ebx + 0x10], eax                  // FPU TOP before
        test eax, eax                          // DX11 12/12: the host leaves the x87 stack empty here
        jz ext_fpu_empty
        lock inc dword ptr [x32_fpu_not_empty]
    ext_fpu_empty:
        fnstcw word ptr [ebx + 0x68]           // host CW; the exe callee runs with the guest's (c.cw: caller's
        cmp dword ptr [x32_lift_checks], 0     // step b: lift_checks=0 skips fldcw when the CW is already the guest's
        jne ext_cw_load                        // (loading an equal CW changes nothing: same PC / RC / masks)
        mov ax, word ptr [ebx + 0x68]
        cmp ax, word ptr [esi + 0x24]
        jne ext_cw_load
        and ax, 003Fh                 // Keep FLDCW's pending-exception check when exceptions are unmasked.
        cmp ax, 003Fh
        je ext_cw_same
    ext_cw_load:
        fldcw word ptr [esi + 0x24]            // precision + any lifted fldcw), restored after ext_back
    ext_cw_same:
        // L 12/12 (b0/b3 crash: ShipAi_ObstacleNodeChoosePassingSide -> _CIatan2 got an EMPTY FPU -> NaN -> wild index):
        // the guest's x87 stack lives in c.st; in the exe it is on the real FPU at this call, and x87-argument callees
        // (_CIatan2 / _CIsqrt / _CIfmod / _CIpow / ftol, 134 sites) read it there. Load it, deepest first, and empty the
        // virtual stack: after the call ext_back + x32_ext_after take EVERYTHING on the real FPU back (exact depth).
        mov ecx, [esi + 0x20]                  // c.top
        neg ecx
        and ecx, 7                             // depth = (0 - top) & 7
        jz ext_fpu_done
    ext_fpu_loop:
        mov eax, [esi + 0x20]
        add eax, ecx
        dec eax
        and eax, 7
        fld qword ptr [esi + 0x28 + eax * 8]
        dec ecx
        jnz ext_fpu_loop
    ext_fpu_done:
        mov dword ptr [esi + 0x20], 0          // virtual x87 stack now empty: the real FPU holds it
        // GAP #8: the exe callee runs on the guest stack -> the caller's (real) pair of this Cpu's entry. Only a Cpu made by
        // x32_enter_common has the save area; anything else keeps the current pair.
        cmp dword ptr [esi - 0x10], 0x58544542 // X32_TEB_MAGIC
        jne ext_teb_done
        mov eax, dword ptr fs:[8]              // kernel lowered StackLimit meanwhile (real guard hit)? carry it over
        cmp eax, [esi - 0x0C]
        je ext_teb_lim
        cmp eax, [esi - 8]
        jae ext_teb_lim
        mov [esi - 8], eax
    ext_teb_lim:
        mov eax, [esi - 4]
        mov dword ptr fs:[4], eax
        mov eax, [esi - 8]
        mov dword ptr fs:[8], eax
    ext_teb_done:
        mov edx, [esi + 0x10]                  // guest esp (-> return site slot)
        mov dword ptr [edx], offset ext_back   // real return address in the slot
        mov eax, [ebx + 0xC]
        mov [edx - 8], eax                     // target just under the stack (free memory), read once below
        mov eax, [esi + 0x00]
        mov ecx, [esi + 0x04]
        mov ebx, [esi + 0x0C]
        mov ebp, [esi + 0x14]
        mov edi, [esi + 0x1C]
        mov esp, edx
        mov edx, [esi + 0x08]
        mov esi, [esi + 0x18]
        // step b (o_port_entry_cost x32, CHUA THU): lift_checks=0 enters the exe callee with CALL instead of JMP. Same memory
        // and registers: the call writes the address of ext_back (the next instruction) into the slot, exactly the value
        // stored above. With JMP the callee's RET has no return-stack-buffer entry: it and every later RET up the C++
        // chain (x32_ext, host_ext, x32::call, the lifted fn, x32_enter_*) are mispredicted.
        cmp dword ptr [x32_lift_checks], 0
        jne ext_jmp
        lea esp, [esp + 4]                     // the call pushes into the slot (esp - 4 = guest esp)
        call dword ptr [esp - 0x0C]            // [guest esp - 8] = target
    ext_back:                                  // the exe callee returned: esp = guest esp after its ret N
        push eax
        push ecx
        push edx
        call x32_tls                           // eax = Tls*
        pop dword ptr [eax + 0x1C]             // edx
        pop dword ptr [eax + 0x18]             // ecx
        pop dword ptr [eax + 0x14]             // eax
        mov ecx, [eax + 8]                     // Cpu*
        mov [ecx + 0x0C], ebx
        mov [ecx + 0x10], esp
        mov [ecx + 0x14], ebp
        mov [ecx + 0x18], esi
        mov [ecx + 0x1C], edi
        mov ebx, eax
        // GAP #8: back to the private pair (the exe callee may have grown the real stack: keep its new limit for the return)
        cmp dword ptr [ecx - 0x10], 0x58544542 // X32_TEB_MAGIC
        jne back_teb_done
        mov eax, dword ptr fs:[8]
        cmp eax, [ecx - 8]
        jae back_teb_lim
        mov [ecx - 8], eax
    back_teb_lim:
        mov eax, [ecx - 0x0C]
        mov dword ptr fs:[8], eax
        add eax, 0x200000
        mov dword ptr fs:[4], eax
    back_teb_done:
        mov esp, [ebx + 4]                     // back to the private stack
        // FPU values left by the callee: depth = (top0 - top) & 7, ST0 first into fv[0]
        fnstsw ax
        shr eax, 11
        and eax, 7
        mov ecx, [ebx + 0x10]
        sub ecx, eax
        and ecx, 7
        mov [ebx + 0x60], ecx
        xor edx, edx
        test ecx, ecx
        jz ext_nf
    ext_fl:
        fstp qword ptr [ebx + 0x20 + edx * 8]
        inc edx
        cmp edx, ecx
        jb ext_fl
    ext_nf:
        mov ecx, [ebx + 8]                     // Cpu*
        fnstcw word ptr [ecx + 0x24]           // the guest keeps the CW the exe callee left
        cmp dword ptr [x32_lift_checks], 0     // step b: same skip as above
        jne back_cw_load
        mov ax, word ptr [ecx + 0x24]
        cmp ax, word ptr [ebx + 0x68]
        jne back_cw_load
        and ax, 003Fh                 // Keep FLDCW's pending-exception check when exceptions are unmasked.
        cmp ax, 003Fh
        je back_cw_same
    back_cw_load:
        fldcw word ptr [ebx + 0x68]            // host CW back
    back_cw_same:
        pop dword ptr [ebx + 0x64]             // next back
        push ebx
        call x32_ext_after
        add esp, 4
        pop dword ptr [ebx + 0x68]
        pop dword ptr [ebx + 0x10]
        pop dword ptr [ebx + 8]
        pop dword ptr [ebx + 4]
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret 8
    ext_jmp:                                   // lift_checks=1: today's JMP
        jmp dword ptr [esp - 8]
    }
}
// L 12/12: x32_ext writes ext_back at [c.esp] and the target at [c.esp-8], then runs the exe callee with esp = c.esp. Inside one
// lifted function the guest esp stays near its entry value (frame + pushed args below, at most a few arg slots above). Works for
// any stack (the real one, or a private lift stack of render_rest / effect / model_anim that calls into the x32 lift). Anything
// else would write ext_back into whatever c.esp points at (the ShipAi list slot): log who and stop instead.
#define X32_BAD_GUEST_ESP 0xE0503259u   // 'X32Y'
static void host_ext(Cpu& c, u32 target) {
    const u32 e0 = t_x32_esp0;
    if (e0 && (c.esp > e0 + 0x100u || c.esp + 0x100000u < e0)) {
        ::ultra::Log("CRASH x32 guest esp %08X outside [entry esp %08X - 1 MB, +100h]: lifted fn %08X calls exe %08X (exe caller return %08X, ebp %08X, thread stack %08X-%08X)",
                   c.esp, e0, t_x32_va, target, (u32)(uintptr_t)c.user, c.ebp, __readfsdword(8), __readfsdword(4));
        ::ultra::LogSync();
        RaiseException(X32_BAD_GUEST_ESP, EXCEPTION_NONCONTINUABLE, 0, nullptr);
    }
    c.esp += 0;   // site slot stays: x32_ext writes the real return address into it
    x32_ext(&c, target);
}
// layout guards for the asm above
static_assert(offsetof(Cpu, esp) == 0x10 && offsetof(Cpu, top) == 0x20 && offsetof(Cpu, cw) == 0x24, "Cpu layout");
static_assert(offsetof(Cpu, st) == 0x28 && offsetof(Cpu, user) == 0xE8 && sizeof(Cpu) <= 0x120, "Cpu layout");
static_assert(offsetof(Tls, cw0) == 0x68 && offsetof(Tls, next) == 0x64 && offsetof(Tls, fv) == 0x20 && offsetof(Tls, nf) == 0x60 && offsetof(Tls, ret_eax) == 0x14, "Tls layout");
// L 12/12 [x32] preserve_check: one line per distinct (site, target), at most 64. Never changes a register.
static void pres_log(u32 site, u32 target, const u32* was, const Cpu& c) {
    static volatile LONG n; static u32 seen[64][2];
    const LONG have = n < 64 ? n : 64;
    for (LONG i = 0; i < have; ++i) if (seen[i][0] == site && seen[i][1] == target) return;
    const LONG k = InterlockedIncrement(&n) - 1;
    if (k >= 64) return;
    seen[k][0] = site; seen[k][1] = target;
    ::ultra::Log("x32 PRESERVE: call at %08X to %08X changed ebx %08X->%08X ebp %08X->%08X esi %08X->%08X edi %08X->%08X (lifted fn %08X, esp %08X, %s)",
                 site, target, was[0], c.ebx, was[1], c.ebp, was[2], c.esi, was[3], c.edi, t_x32_va, c.esp, find(target) ? "lifted" : "exe");
    ::ultra::LogSync();
}
static void slot_log(const char* s) { ::ultra::Log("%s", s); ::ultra::LogSync(); }
bool host_slot_watch() {   // [x32] slot_watch=1
    HMODULE h = nullptr;
    if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)&x32_ext, &h)) return false;
    const u8* b = (const u8*)h; const u32 size = ((const IMAGE_NT_HEADERS*)(b + ((const IMAGE_DOS_HEADER*)b)->e_lfanew))->OptionalHeader.SizeOfImage;
    if (!slotwatch::start(slot_log, (uintptr_t)b, (uintptr_t)b + size)) return false;
    g_slot_arm = slotwatch::arm; g_pres_chk |= 2;
    return slotwatch::selftest();
}
void host_preserve_check(int on) { g_pres_log = pres_log; g_pres_chk |= on; }
// call once at DLL attach before switching any function on
void host_install() { if (g_tls == TLS_OUT_OF_INDEXES) g_tls = TlsAlloc(); g_ext = host_ext; }
}
#endif
