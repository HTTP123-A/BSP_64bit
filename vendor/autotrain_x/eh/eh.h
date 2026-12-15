// eh.h - shared by eh/*.cpp. Guest SEH like ntdll (x86): records, contexts and registrations lie on the guest stack, fs:[0] is the chain.
#pragma once
#include "../runtime/guest.h"
namespace x32 {
extern __declspec(thread) u32 g_fs;
struct G_Rec { u32 code, flags, rec, addr, n, info[15]; };                       // EXCEPTION_RECORD32, 80 bytes
struct G_Ctx { u32 flags, dr[6], fc[7]; u8 fp[80]; u32 cr0, gs, fs, es, ds, edi, esi, ebx, edx, ecx, eax, ebp, eip, cs, efl, esp, ss; u8 ext[512]; };   // CONTEXT32
static_assert(sizeof(G_Rec) == 80 && sizeof(G_Ctx) == 0x2CC && offsetof(G_Ctx, edi) == 0x9C && offsetof(G_Ctx, eip) == 0xB8);
enum : u32 { XF_NONCONT = 1, XF_UNWINDING = 2, XF_EXIT = 4, XF_STACK = 8, XF_NESTED = 16 };
void ctx_fill(Cpu& c, G_Ctx* x, u32 eip, u32 esp);
bool dispatch(Cpu& c, u32 rec, u32 ctx);                                         // RtlDispatchException: true = continue execution. A handler that catches never returns here
void raise_status(Cpu& c, u32 code, u32 rec);                                    // status raised by the dispatcher itself (not continuable)
void unhandled(Cpu& c, u32 rec, u32 ctx);                                        // end of the chain: top level filter, then stop. Returns only for "continue"
void faults_on();                                                                // once: CPU faults of translated code -> guest exceptions
struct ThreadExit { u32 code; };
struct GThread { Cpu* c; u32 stack, size, teb, tid; const char* name; int nest; bool own; GThread *next, *prev; };   // stack = lowest address (guard), size incl. guard
extern __declspec(thread) GThread* t_me;
extern __declspec(thread) int t_host_try;                                        // > 0: this thread runs host code with its own __try: leave faults alone
struct HostTry { HostTry() { ++t_host_try; } ~HostTry() { --t_host_try; } };
static const u32 GUARD = 0x10000;                                                // lowest 64 KB of a guest stack: 4 KB never usable, 60 KB opened on overflow
void each_thread(void (*f)(GThread*, void*), void* p);                           // under the thread list lock
void tls_thread_init(u32 teb); void tls_thread_start(Cpu& c, bool first); void tls_thread_end(Cpu& c);
}
