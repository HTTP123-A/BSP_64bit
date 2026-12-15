// port_ai_1211: registry of the AI cluster ports (fid -> template instance on AiReplayMem).
#pragma once
#include "ai_adapter.h"
#include "ports_ai_core.h"
#include "ports_ai_b2.h"
#include "ports_ai_b3.h"
#include "ports_ai_b4.h"
#include "ports_ai_b5.h"
#include "ports_ai_b6.h"
#include "ports_ai_b9.h"   // lượt 3: b9+ (includes b8)
#include "ports_ai_b8.h"   // lượt 2: b7 (A1E250) + b8 (CaptureThink A29FD0)
#include "ports_ai_b10.h"  // lượt 4A: b10 (DefendThink A28A60, TargetWeight A08460)
#include "ports_ai_b11.h"  // lượt 4B: b11 (nhỏ: bot/observer/misc)
#include "ports_ai_b12.h"  // lượt 4B: b12 (AvoidZone)
#include "ports_ai_b13.h"  // lượt 4B: b13 (HUD/camera)
#ifndef AI_SKIP_B14
#include "ports_ai_b14.h"  // lượt 5
#endif
#ifndef AI_SKIP_B15
#include "ports_ai_b15.h"  // lượt 5
#endif
#ifndef AI_SKIP_B16
#include "ports_ai_b16.h"  // lượt 5
#endif
#ifndef AI_SKIP_B17
#include "ports_ai_b17.h"  // lượt 5
#endif
#ifndef AI_SKIP_B18
#include "ports_ai_b18.h"  // lượt 5
#endif
namespace aip {
enum RetKind { RK_VOID, RK_AL, RK_EAX, RK_ST0 };
struct PortEntry { uint32_t fid; const char* name; RetKind kind; uint32_t (*fn)(AiReplayMem&, uint32_t, const uint32_t*); };
#define AIP(fid, name, kind, f) {fid, name, kind, &f<AiReplayMem>},
static const PortEntry PORTS[] = {
#include "ports_ai_list.inc"
#include "ports_ai_b2.inc"
#include "ports_ai_b3.inc"
#include "ports_ai_b4.inc"
#include "ports_ai_b5.inc"
#include "ports_ai_b6.inc"
#include "ports_ai_b7.inc"
#include "ports_ai_b8.inc"
#include "ports_ai_b9.inc"
#include "ports_ai_b10.inc"
#include "ports_ai_b11.inc"
#include "ports_ai_b12.inc"
#include "ports_ai_b13.inc"
#ifndef AI_SKIP_B14
#include "ports_ai_b14.inc"
#endif
#ifndef AI_SKIP_B15
#include "ports_ai_b15.inc"
#endif
#ifndef AI_SKIP_B16
#include "ports_ai_b16.inc"
#endif
#ifndef AI_SKIP_B17
#include "ports_ai_b17.inc"
#endif
#ifndef AI_SKIP_B18
#include "ports_ai_b18.inc"
#endif
};
#undef AIP
inline const PortEntry* find_port(uint32_t fid) {
    for (auto& p : PORTS) if (p.fid == fid) return &p;
    return nullptr;
}
}  // namespace aip
