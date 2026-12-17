// xscript555060e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript555060e_types.h"

namespace game::xscript555060e {
constexpr u32 kText_allunitsid = game::exe::var::text::allunitsid;   // "allunitsid"
constexpr u32 kText_allunitslockhint = game::exe::var::text::allunitslockhint;   // "allunitslockhint"
constexpr u32 kText_allunitslockid = game::exe::var::text::allunitslockid;   // "allunitslockid"
constexpr u32 kText_allunitslocknum = game::exe::var::text::allunitslocknum;   // "allunitslocknum"
constexpr u32 kText_allunitsnum = game::exe::var::text::allunitsnum;   // "allunitsnum"
constexpr u32 kText_briefingGuiLayer = game::exe::var::text::briefingGuiLayer;   // "briefingGuiLayer"
constexpr u32 kText_changeables = game::exe::var::text::changeables;   // "changeables"
constexpr u32 kText_hiddenHints = game::exe::var::text::hiddenHints;   // "hiddenHints"
constexpr u32 kText_hiddenObjectives = game::exe::var::text::hiddenObjectives;   // "hiddenObjectives"
constexpr u32 kText_hints = game::exe::var::text::hints;   // "hints"
constexpr u32 kText_loadingBackgrounds = game::exe::var::text::loadingBackgrounds;   // "loadingBackgrounds"
constexpr u32 kText_multiunitsidCompetitive = game::exe::var::text::multiunitsidCompetitive;   // "multiunitsidCompetitive"
constexpr u32 kText_multiunitsidDuel = game::exe::var::text::multiunitsidDuel;   // "multiunitsidDuel"
constexpr u32 kText_multiunitsidEscort = game::exe::var::text::multiunitsidEscort;   // "multiunitsidEscort"
constexpr u32 kText_multiunitsidIC1v1 = game::exe::var::text::multiunitsidIC1v1;   // "multiunitsidIC1v1"
constexpr u32 kText_multiunitsidIC2v2 = game::exe::var::text::multiunitsidIC2v2;   // "multiunitsidIC2v2"
constexpr u32 kText_multiunitsidIC3v3 = game::exe::var::text::multiunitsidIC3v3;   // "multiunitsidIC3v3"
constexpr u32 kText_multiunitsidIC4v4 = game::exe::var::text::multiunitsidIC4v4;   // "multiunitsidIC4v4"
constexpr u32 kText_multiunitsidSiege = game::exe::var::text::multiunitsidSiege;   // "multiunitsidSiege"
constexpr u32 kText_primaryObjectives = game::exe::var::text::primaryObjectives;   // "primaryObjectives"
constexpr u32 kText_secondaryObjectives = game::exe::var::text::secondaryObjectives;   // "secondaryObjectives"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_4F02E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004F02E0, game::exe::fn::other::fn_4F02E0, self, {a1, a2, a3, a4, a5}); }
inline Object_2* function_5536A0(Word self) { return callVia<Object_2*>(k3_005536A0, game::exe::fn::other::fn_5536A0, self); }
inline Object_2* function_555060(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_2*>(k3_00555060, game::exe::fn::script::fn_555060, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_556D50() { return callVia<s32>(k3_00556D50, game::exe::fn::camera_and_input::fn_556D50, 0); }
inline s32 function_5765A0(Word self, Word a1) { return callVia<s32>(k3_005765A0, game::exe::fn::script::fn_5765A0, self, {a1}); }
inline s32 MissionTree_ReadStringVector(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005C5860, game::exe::fn::script::BSP_MissionTree_ReadStringVector, self, {a1, a2, a3}); }
inline s32 MissionRecord_Assign_Provisional(Word self, Word a1) { return callVia<s32>(k3_005C7B80, game::exe::fn::script::BSP_MissionRecord_Assign_Provisional, self, {a1}); }
}
}
