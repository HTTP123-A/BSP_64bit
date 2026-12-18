// stk_registry.h (L 13/12) - the private stacks of this thread, for code that must know which of them are dead.
// Translated functions (run_lift of each *_lift module, dcall bodies) keep their guest frames on a private stack, one per module and thread.
// A Lua error leaves such frames by longjmp; the module takes its stack back only at its NEXT call (DropDead). Code that runs right after the
// error (lua_unwind.cpp) asks here from which address on each private stack is dead.
// Every frame has a record at the BOTTOM of its block: {prev, real ESP at entry, top before, ...}; frames entered later lie higher in the block
// and have a lower real ESP. The modules register their stack once, right after they allocate it.
#pragma once
#if defined(_M_IX86)
#include <intrin.h>
#include <cstdint>

namespace stkreg {
typedef uint32_t u32;
struct Stack { u32 base, size; const u32* rec; const u32* top; u32 sbaseAt; };   // rec = &t_rec, top = &t_top, sbaseAt = offset of the record's stack base
struct List { int n; Stack s[24]; };
inline __declspec(thread) List t_list = {};

inline void Add(const void* base, u32 size, const void* recPtr, const u32* top, u32 sbaseAt) {
    List& l = t_list;
    if (!base || l.n >= 24) return;   // 24 > number of modules with a private stack (13)
    l.s[l.n++] = Stack{reinterpret_cast<u32>(base), size, static_cast<const u32*>(recPtr), top, sbaseAt};
}
// first dead address of a private stack, seen from a live frame at real ESP `here`: frames with a lower real ESP on the same stack are gone
inline u32 DeadFrom(const Stack& s, u32 here) {
    u32 dead = s.base + *s.top;
    const u32 sb = static_cast<u32>(__readfsdword(4));
    for (u32 r = *s.rec; r; r = *reinterpret_cast<const u32*>(r)) {
        const u32* f = reinterpret_cast<const u32*>(r);
        if (*reinterpret_cast<const u32*>(r + s.sbaseAt) != sb || f[1] > here) break;
        dead = r;
    }
    return dead;
}
}  // namespace stkreg
#endif
