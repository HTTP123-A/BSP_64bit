// hl_groups.h - group headers of the hard_lift port. Each group lives in src/<g>/<g>.h (namespace hl::<g>) and
// src/<g>/disp.inc (harness dispatch rows). A group build defines HL_G_<g> only (build.ps1 -Group <g>);
// the merged build defines HL_GROUP_ALL.
#pragma once
#include "hl_core.h"


#if defined(HL_GROUP_ALL) || defined(HL_G_ai_zone)
#include "ai_zone/ai_zone.h"
#endif
#if defined(HL_GROUP_ALL) || defined(HL_G_ai_misc)
#include "ai_misc/ai_misc.h"
#endif
#if defined(HL_GROUP_ALL) || defined(HL_G_ai_sq)
#include "ai_sq/ai_sq.h"
#endif
#if defined(HL_GROUP_ALL) || defined(HL_G_ai_lua)
#include "ai_lua/ai_lua.h"
#endif
#if defined(HL_GROUP_ALL) || defined(HL_G_dyn_a)
#include "dyn_a/dyn_a.h"
#endif
#if defined(HL_GROUP_ALL) || defined(HL_G_dyn_b)
#include "dyn_b/dyn_b.h"
#endif
#if defined(HL_GROUP_ALL) || defined(HL_G_plat)
#include "plat/plat.h"
#endif
#if defined(HL_GROUP_ALL) || defined(HL_G_net)
#include "net/net.h"
#endif
#if defined(HL_GROUP_ALL) || defined(HL_G_unit)
#include "unit/unit.h"
#endif
#if defined(HL_GROUP_ALL) || defined(HL_G_app)
#include "app/app.h"
#endif
#if defined(HL_GROUP_ALL) || defined(HL_G_mission)
#include "mission/mission.h"
#endif
#if defined(HL_GROUP_ALL) || defined(HL_G_seh)
#include "seh/seh.h"
#endif
