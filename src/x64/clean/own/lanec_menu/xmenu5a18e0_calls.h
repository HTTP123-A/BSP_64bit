// xmenu5a18e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5a18e0_types.h"

namespace game::xmenu5a18e0 {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<FrontEndManager>& g_E198AC = global<Ref<FrontEndManager>>(game::exe::var::menus::main);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Game_RequestMissionStart() { return callVia<s32>(k3_00439020, game::exe::fn::script::BSP_Game_RequestMissionStart, 0); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 Game_ClearPendingMissionName(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::script::BSP_Game_ClearPendingMissionName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 Game_SetPendingScene(Word self, Word a1, Word a2) { return callVia<s32>(k3_004E2770, game::exe::fn::other::BSP_Game_SetPendingScene, self, {a1, a2}); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, game::exe::fn::other::BSP_StringVector_Assign, self, {a1}); }
inline s32 BriefingScreen_SetMissionData(Word self, Word a1, Word a2) { return callVia<s32>(k3_0051DCE0, game::exe::fn::script::BSP_BriefingScreen_SetMissionData, self, {a1, a2}); }
inline s32 LoadingScreen_SetMissionText(Word self) { return callVia<s32>(k3_0057D060, game::exe::fn::script::BSP_LoadingScreen_SetMissionText, self); }
inline String* MissionTreeScreen_GetSelectedMission(Word self) { return callVia<String*>(k3_005C3870, game::exe::fn::script::BSP_MissionTreeScreen_GetSelectedMission, self); }
inline s32 MissionStats_ResetForMission(Word self) { return callVia<s32>(k3_00626930, game::exe::fn::script::BSP_MissionStats_ResetForMission, self); }
inline s32 VehicleCameraLimits_Initialize(Word self) { return callVia<s32>(k3_0078E230, game::exe::fn::camera::BSP_VehicleCameraLimits_Initialize, self); }
}
}
