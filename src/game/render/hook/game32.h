#pragma once
#include "../dispatch.h"
#include <cstdint>

// o_port_entry_cost G2 (12/12, CHUA THU): [hook] lift_checks, set once by render_core_install.cpp before any hook is
// installed. 1 (initial value) = today's entries exactly; 0 = fast entries (plain counters, no CW save/restore, inline
// guest memory). Defined in render_core_game32.cpp.
extern "C" volatile int rc32_lift_checks;
extern "C" volatile int rc32_pc_fold;   // frame_cost2_1312 PART_1 [frame_cost] pc_fold

namespace ultra::rendercore {
void __fastcall Dispatch(bsp_dispatch::Header* state, void*, uint32_t mode);
void __fastcall Apply(uint32_t pass, void*, uint32_t packet, uint32_t arg1,
                      uint32_t indexed, uint32_t arg3, uint32_t indexOffset, uint32_t vertexOffset);
void __fastcall Bind(uint32_t pass, void*, uint32_t packet, uint32_t arg);
void __fastcall Frame(uint32_t app, void*);
extern volatile LONG dispatchCalls, applyCalls, bindCalls, runFrameCalls;
extern volatile LONG* dispatchGlobal;   // exe counter base + 0xC9DBE4, set by Install (lift_checks=0 path of Dispatch)
}
