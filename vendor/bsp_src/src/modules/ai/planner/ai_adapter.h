// port_ai_1211: adapter additions needed by the AI ports on top of a3::ReplayMem.
//   callrf(fn, ecx, edx, {args}) : fastcall-style callee returning ST0 (harness logs EDX after the stack args).
// A native / GameMem adapter must provide the same member. CHƯA THỬ trong game.
#pragma once
#include "../a3_tasks/a3mem.h"
#include <vector>
namespace aip {
struct AiReplayMem : a3::ReplayMem {
    float callrf(uint32_t fn, uint32_t ecx, uint32_t edx, std::initializer_list<uint32_t> args) {
        std::vector<uint32_t> v(args);
        v.push_back(edx);
        const a3::LogCall* e = take(fn, ecx, v, false);
        return e ? a3::bitsf(e->st0) : 0.0f;
    }
};
}  // namespace aip
