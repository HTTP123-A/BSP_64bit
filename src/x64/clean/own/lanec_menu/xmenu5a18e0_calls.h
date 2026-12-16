// xmenu5a18e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5a18e0_types.h"

namespace game::xmenu5a18e0 {
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<FrontEndManager>& g_E198AC = global<Ref<FrontEndManager>>(0xE198AC);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Game_RequestMissionStart() { return callVia<s32>(k3_00439020, 0x439020, 0); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 Game_ClearPendingMissionName(Word self, Word ebx_) { return callWith<s32>(0x4D2A80, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32 Game_SetPendingScene(Word self, Word a1, Word a2) { return call<s32>(0x4E2770, self, {a1, a2}); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, 0x506C80, self, {a1}); }
inline s32 BriefingScreen_SetMissionData(Word self, Word a1, Word a2) { return callVia<s32>(k3_0051DCE0, 0x51DCE0, self, {a1, a2}); }
inline s32 LoadingScreen_SetMissionText(Word self) { return callVia<s32>(k3_0057D060, 0x57D060, self); }
inline String* MissionTreeScreen_GetSelectedMission(Word self) { return callVia<String*>(k3_005C3870, 0x5C3870, self); }
inline s32 MissionStats_ResetForMission(Word self) { return callVia<s32>(k3_00626930, 0x626930, self); }
inline s32 VehicleCameraLimits_Initialize(Word self) { return callVia<s32>(k3_0078E230, 0x78E230, self); }
}
}
