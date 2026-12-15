#pragma once
// rc_mem.h - o_port_entry_cost G2 (12/12/2026, CHUA THU in game): the two views of guest memory used by the render_core
// ports (ApplyStateAndDraw, BindGeometryAndDraw). The logic is written once, as a template on the view:
//  - ViaRuntime: the map / invoke callbacks of Runtime. Module tests (x64 harnesses) and [hook] lift_checks=1 (today's path).
//  - ViaLinear:  guest memory is one linear range, host address = base + guest address (base 0 in the 32-bit game DLL, the
//                harness buffer in the x64 tests). Every field read is then a plain load the compiler can inline; exe calls
//                still go through invoke. Same results as ViaRuntime whenever map(p) == base + p (the game DLL's Map is the
//                identity, render_core_game32.cpp).
// No pointer-size assumption: guest addresses are 32-bit Word, the host address is computed in std::uintptr_t.
#include "apply_state.h"

namespace render_core {
struct ViaRuntime {
    const Runtime* runtime;
    ViaRuntime(const Runtime& source) : runtime(&source) {}   // implicit on purpose: Adapter(Runtime&, plane) keeps working
    unsigned char* map(Word guest) const { return runtime->map(guest); }
    Word invoke(Word target, Word receiver, const Word* args, Word count) const {
        return runtime->invoke(target, receiver, args, count);
    }
};
struct ViaLinear {   // held by value: base and invoke stay in registers / the frame, no reload through a pointer
    std::uintptr_t base;
    Word (*call)(Word target, Word receiver, const Word* args, Word count);
    ViaLinear(const LinearRuntime& source) : base(source.base), call(source.invoke) {}
    unsigned char* map(Word guest) const {
        return reinterpret_cast<unsigned char*>(base + static_cast<std::uintptr_t>(guest));
    }
    Word invoke(Word target, Word receiver, const Word* args, Word count) const {
        return call(target, receiver, args, count);
    }
};
}
