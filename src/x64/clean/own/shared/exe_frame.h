// exe_frame.h - the game's stack as the exe's function has it, for C++ that must hand the game the same stack places.
//
//   ExeFrame frame(12);                   lowers the game's esp by the exe's frame (its pushes and locals) until the end of the
//                                         scope: callees then get their buffers and arguments at the exe's addresses
//   frameWord<float>(-4)                  a word of the exe's frame, by its place relative to the return address (entry esp)
//
// Use it only where the place is seen: a callee is handed the address, or the exe leaves a value in its argument slot.
#pragma once
#include "game.h"

namespace game {
class ExeFrame {
    const u32 saved = cpu().esp;
public:
    explicit ExeFrame(u32 bytes) { cpu().esp -= bytes; }
    ~ExeFrame() { cpu().esp = saved; }
    ExeFrame(const ExeFrame&) = delete;
    ExeFrame& operator=(const ExeFrame&) = delete;
};
// entry = the game's esp when the replacement was entered (the return address); offset in bytes, may be negative
template <class T> T& frameWord(u32 entry, s32 offset) { return *x32::gp<T>(entry + static_cast<u32>(offset)); }
}  // namespace game
