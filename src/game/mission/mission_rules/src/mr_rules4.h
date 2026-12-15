// mr_rules4.h - mission_rules port turn 4 (port_mission_rules_1211 luot 4, claude3 11/12/2026). CHUA THU trong game.
// Parts written in parallel (each one compiles alone with build_part.ps1 -Part X): hit (988510, 974C70), solve (94A140),
// handle (94B600, 94BFF0), msg (704590, 703FF0, 705E00), spawn (948CC0, 9480B0, 941350).
#pragma once
#include "mr_rules4_hit.h"
#include "mr_rules4_solve.h"
#include "mr_rules4_handle.h"
#include "mr_rules4_msg.h"
#include "mr_rules4_spawn.h"
// luot 5: 8 parts (mr_rules5.h). A turn-5 part build (build_part.ps1 -Turn 5) defines MR_PART5 and includes only its own header.
#ifndef MR_PART5
#include "mr_rules5.h"
#endif
