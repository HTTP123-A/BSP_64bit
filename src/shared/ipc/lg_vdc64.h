// lg_vdc64.h - LOGIC64 VDC64 (logic-64, 09/12/2026): B10 DeviceClass planner (vdr::BuildPlan) on the 64-bit worker.
// CHUA THU trong game.
//
// [vdclass] replace=1 remote64=1 (b10\vehicle_device\replace\vdclass_replace.cpp + vdc_r64.cpp): at 0x443090 the DLL
// serialises DeviceClass[id] from the live Lua heap as before (vdr::SerializeRow, 32-bit memory stays in the DLL), posts
// the row bytes, the worker runs vdr::BuildPlan (header-only port, x64 build) and answers verdict + plan bytes; the DLL
// executes the plan with the exe's helpers as before. Precision: the only float op is X87Div; vd_classes.h has the x64
// path (g_x87Pc24 per thread), set from the caller's control word (PC24 device thread / PC53 workers).
//
// Ops (0x364..0x367, lg_ipc.h): OP_VDC_REQ 0x364 adapter -> worker (VdcReq + row bytes), OP_VDC_PLAN 0x365 worker ->
// adapter (VdcPlanHdr + why + plan). Fixed-width packed records, no pointers.
#pragma once
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include "lg_ipc.h"

namespace lg {

enum : uint16_t { OP_VDC_REQ = 0x364, OP_VDC_PLAN = 0x365 };
enum VdcVerdict : uint32_t { VDC_OK = 0, VDC_NULL = 1, VDC_FALLBACK = 2, VDC_EXCEPTION = 3, VDC_BADREQ = 4 };

#pragma pack(push, 1)
struct VdcReq { uint32_t seq; int32_t id; uint8_t retain, pc24; uint16_t _pad; uint32_t rowLen; };
static_assert(offsetof(VdcReq, seq) == 0, "VdcReq.seq");
static_assert(offsetof(VdcReq, id) == 4, "VdcReq.id");
static_assert(offsetof(VdcReq, retain) == 8, "VdcReq.retain");
static_assert(offsetof(VdcReq, pc24) == 9, "VdcReq.pc24");
static_assert(offsetof(VdcReq, _pad) == 10, "VdcReq._pad");
static_assert(offsetof(VdcReq, rowLen) == 12, "VdcReq.rowLen");
struct VdcPlanHdr { uint32_t seq, verdict; int32_t typeIndex; uint32_t whyLen, planLen, us; };
static_assert(offsetof(VdcPlanHdr, seq) == 0, "VdcPlanHdr.seq");
static_assert(offsetof(VdcPlanHdr, verdict) == 4, "VdcPlanHdr.verdict");
static_assert(offsetof(VdcPlanHdr, typeIndex) == 8, "VdcPlanHdr.typeIndex");
static_assert(offsetof(VdcPlanHdr, whyLen) == 12, "VdcPlanHdr.whyLen");
static_assert(offsetof(VdcPlanHdr, planLen) == 16, "VdcPlanHdr.planLen");
static_assert(offsetof(VdcPlanHdr, us) == 20, "VdcPlanHdr.us");
#pragma pack(pop)
static_assert(sizeof(VdcReq) == 16 && sizeof(VdcPlanHdr) == 24, "lg_vdc64 records");

}  // namespace lg
