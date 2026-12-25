// frames.cpp - the frame of a function of the exe with a __try or a __finally in it. Visual C++ lets every such function begin with a call of C07C00
// (__SEH_prolog4) and end with one of C07C45 (__SEH_epilog4). Both work on the registers and the stack of the function that calls them, and leave them
// changed on purpose: this is the one place of the library where ebp, esp, ebx, esi and edi are the subject itself.
//
// The stack of such a function while it runs, from high addresses to low ones:
//     its arguments
//     its return address
//     ebp of its caller            <- ebp          before: the number of bytes for the locals, pushed by the function
//     ProtectedFrame                               its two upper words before: the address of the __try ranges, the return address of C07C00
//     the other locals
//     SavedRegisters               <- esp
// The frames of a thread are a list, the newest first; an exception asks them one after another (_except_handler4, exceptions.cpp).
#include "own/runtime_library/library.h"

namespace runtime_library {
namespace {
struct SavedRegisters { u32 check, edi, esi, ebx; };              // check: the cookie mixed with ebp; nothing in the exe looks at it again

u32& newestFrame() { return onStack<u32>(x32::g_fs); }            // fs:[0]; it points to ProtectedFrame::next

// base: the new ebp. localBytes: what the function wants below ProtectedFrame::next, the 8 bytes of savedStack and exceptionPointers included
void lay(Cpu& c, u32 base, u32 localBytes, u32 ranges) {
    const u32 cookie = *state::securityCookie, link = base - static_cast<u32>(sizeof(ProtectedFrame) - offsetof(ProtectedFrame, next));
    const u32 stack = link - localBytes - static_cast<u32>(sizeof(SavedRegisters));
    onStack<u32>(base) = c.ebp;
    onStack<SavedRegisters>(stack) = {cookie ^ base, c.edi, c.esi, c.ebx};
    ProtectedFrame& frame = frameBelow<ProtectedFrame>(base);
    frame.savedStack = stack;                                     // where a handler goes on
    frame.next = newestFrame();
    frame.handler = fn::crt::handleFrameException;
    frame.ranges = ranges ^ cookie;
    frame.level = kOutside;
    newestFrame() = link;
    c.ebp = base;
    c.esp = stack;
}
void take(Cpu& c, const SavedRegisters saved) {
    const u32 base = c.ebp;
    newestFrame() = frameBelow<ProtectedFrame>(base).next;
    c.edi = saved.edi;
    c.esi = saved.esi;
    c.ebx = saved.ebx;
    c.ebp = onStack<u32>(base);
    c.esp = base + 4;                                             // the return address of the function
}

// C07C00
// __SEH_prolog4(ranges, localBytes): comes back with the frame laid and its two arguments gone; eax = the new entry of the list
void layFrameOfCaller(Cpu& c) {
    struct Call { u32 back, ranges, localBytes; };
    const Call call = onStack<Call>(c.esp);
    lay(c, c.esp + static_cast<u32>(offsetof(Call, localBytes)), call.localBytes, call.ranges);
    c.eax = newestFrame();
}

// C07C45
// __SEH_epilog4: the frame is gone, the function has only to return. eax, its result, stays
void takeFrameOfCaller(Cpu& c) {
    struct Call { u32 back; SavedRegisters saved; };
    const Call call = onStack<Call>(c.esp);
    take(c, call.saved);
    c.ecx = call.back;                                            // the exe takes its return address along in ecx
}

x32::Rep rows[] = {
    {0xC07C00, "runtime_frames", "layFrameOfCaller", layFrameOfCaller},
    {0xC07C45, "runtime_frames", "takeFrameOfCaller", takeFrameOfCaller},
};
const bool installed = install(rows);
}  // namespace

// the same for our own functions that need a frame of the exe; esp must stand where the function has just been entered or called something
u32 layFrame(u32 localBytes, u32 ranges) {
    Cpu& c = cpu();
    lay(c, c.esp - 4, localBytes, ranges);
    return c.ebp;
}
void takeFrame() {
    Cpu& c = cpu();
    take(c, onStack<SavedRegisters>(c.esp));
}
}  // namespace runtime_library
