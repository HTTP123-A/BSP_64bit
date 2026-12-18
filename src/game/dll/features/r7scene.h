// r7scene.h (B1 / R7.3, 09/12, CHUA THU trong game): engine draw window for the R7.3 compact draw encoder.
//
// Hook C01 = the call at 0xB44AF2 (the only call of MaterialPass_ApplyStateAndDraw 0xB43410, ECX = pass, 6 stack args
// entry, override, indexed, ib, baseIndex, baseVertex, RET 18h; MOD\analysis\r7\r7_frame_flow.md section 2). The thunk
// saves every register and the flags, records the arguments in a thread_local window (nesting up to 4), calls the
// previous target with the same ECX / EDX / stack arguments, then closes the window and returns with RET 18h; EAX / EDX
// from the callee are kept. The x87 control word (PC24 / PC53) and MXCSR are not touched (no floating point in here).
// Chaining: when 0xB44AF2 already calls another hook (B2 r7groups, R7.2 r7rec) and [r7] chain=1, that hook becomes the
// next target instead of 0xB43410, so the modules compose (whoever installs last runs first).
//
// Settings (bsp_ultra.ini):
//   [r7]
//   scene=0     ; 1 = R7.3: thunk on C01 + compact engine draws on the r4 ring (needs [r7] shadow=1 and a host with r7s)
//   chain=1     ; accept another hook already on 0xB44AF2 and call it
#pragma once
#include <cstdint>

namespace ultra::r7scene {
struct Ctx {                    // arguments of the current MaterialPass_ApplyStateAndDraw call on this thread
    uint32_t pass;              // ECX (MaterialPass)
    uint32_t entry, override_, indexed, ib, baseIndex, baseVertex;
};
const Ctx* Current();           // innermost open window of this thread, nullptr outside 0xB43410
uint32_t Depth();               // open windows on this thread
// Install on the real exe (address 0xB44AF2, original 0xB43410). Returns true when the thunk is in place.
bool Install();
bool Installed();
// Low level, also used by the self test on a fake call site: put the thunk on `site` (E8 rel32). The previous target
// must be `expect`, or anything when `chain`. Returns false (and leaves the bytes) otherwise.
bool PatchCallSite(uintptr_t site, uintptr_t expect, bool chain);
void* ThunkAddress();
struct Stats { uint32_t enters, leaves, maxDepth, overflows; };
Stats GetStats();
}  // namespace ultra::r7scene
