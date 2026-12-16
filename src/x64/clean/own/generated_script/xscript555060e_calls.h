// xscript555060e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript555060e_types.h"

namespace game::xscript555060e {
constexpr u32 kText_allunitsid = 0xCF155C;   // "allunitsid"
constexpr u32 kText_allunitslockhint = 0xCF151C;   // "allunitslockhint"
constexpr u32 kText_allunitslockid = 0xCF1540;   // "allunitslockid"
constexpr u32 kText_allunitslocknum = 0xCF1530;   // "allunitslocknum"
constexpr u32 kText_allunitsnum = 0xCF1550;   // "allunitsnum"
constexpr u32 kText_briefingGuiLayer = 0xCF15CC;   // "briefingGuiLayer"
constexpr u32 kText_changeables = 0xCF1510;   // "changeables"
constexpr u32 kText_hiddenHints = 0xCF1584;   // "hiddenHints"
constexpr u32 kText_hiddenObjectives = 0xCF1590;   // "hiddenObjectives"
constexpr u32 kText_hints = 0xCF1568;   // "hints"
constexpr u32 kText_loadingBackgrounds = 0xCF1570;   // "loadingBackgrounds"
constexpr u32 kText_multiunitsidCompetitive = 0xCF146C;   // "multiunitsidCompetitive"
constexpr u32 kText_multiunitsidDuel = 0xCF14AC;   // "multiunitsidDuel"
constexpr u32 kText_multiunitsidEscort = 0xCF1484;   // "multiunitsidEscort"
constexpr u32 kText_multiunitsidIC1v1 = 0xCF14FC;   // "multiunitsidIC1v1"
constexpr u32 kText_multiunitsidIC2v2 = 0xCF14E8;   // "multiunitsidIC2v2"
constexpr u32 kText_multiunitsidIC3v3 = 0xCF14D4;   // "multiunitsidIC3v3"
constexpr u32 kText_multiunitsidIC4v4 = 0xCF14C0;   // "multiunitsidIC4v4"
constexpr u32 kText_multiunitsidSiege = 0xCF1498;   // "multiunitsidSiege"
constexpr u32 kText_primaryObjectives = 0xCF15B8;   // "primaryObjectives"
constexpr u32 kText_secondaryObjectives = 0xCF15A4;   // "secondaryObjectives"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_4F02E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4F02E0, self, {a1, a2, a3, a4, a5}); }
inline Object_2* function_5536A0(Word self) { return call<Object_2*>(0x5536A0, self); }
inline Object_2* function_555060(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_2*>(k3_00555060, 0x555060, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_556D50() { return callVia<s32>(k3_00556D50, 0x556D50, 0); }
inline s32 function_5765A0(Word self, Word a1) { return callVia<s32>(k3_005765A0, 0x5765A0, self, {a1}); }
inline s32 MissionTree_ReadStringVector(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005C5860, 0x5C5860, self, {a1, a2, a3}); }
inline s32 MissionRecord_Assign_Provisional(Word self, Word a1) { return call<s32>(0x5C7B80, self, {a1}); }
}
}
