// world_access.h - C1 piece 2: how a 64-bit reader inside BSP.exe reaches the one world mirror (claude2 world64_1412, 14/12/2026).
// CHUA THU in game.
//
// Why a type-erased slot and not a WorldMirror* global: the readers are the logic64 modules (lg_ai64.h, lg_sensor.h, ...). With
// bsp_entry.ini logic=host they run as threads of BSP.exe and can read the mirror; with logic=worker the SAME headers are compiled into
// bsp_logic64.exe, a separate process that has no mirror (the slot stays null there and every reader says "no mirror"). The logic
// library is built without NOMINMAX / WIN32_LEAN_AND_MEAN, so this header must not pull in windows.h (world_mirror.h does).
// No windows.h, no exe address, nothing to link: a reader includes this + host\world64.h and calls wacc::Read.
//
// Lifetime: launcher\main.cpp StartWorld() registers the mirror (WorldMirror::Register) after it started; it is unregistered BEFORE
// WorldMirror::Stop() and the object itself lives until main() returns, after the logic threads were stopped. A reader that got the
// pointer just before Unregister still reads a valid (frozen) world.
#pragma once
#include <atomic>

namespace w64 { struct World; }

namespace wacc {

// visit gets the world under the mirror's shared lock: it must not keep pointers into it after it returns
using Visit = void (*)(const w64::World& w, void* ctx);
struct Access {
    void* owner;                                              // the WorldMirror (opaque here)
    void (*read)(void* owner, Visit visit, void* ctx);        // = WorldMirror::Read with the shared lock
};

inline std::atomic<const Access*>& Slot() { static std::atomic<const Access*> s{nullptr}; return s; }

// true = a mirror exists in this process and visit ran; false = mirror not started, or this is bsp_logic64.exe
inline bool Read(Visit visit, void* ctx) {
    const Access* a = Slot().load(std::memory_order_acquire);
    if (!a) return false;
    a->read(a->owner, visit, ctx);
    return true;
}
inline bool Present() { return Slot().load(std::memory_order_acquire) != nullptr; }

}  // namespace wacc
