// xcamera_and_input5cb9f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input5cb9f0e_types.h"

namespace game::xcamera_and_input5cb9f0e {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_E188D8 = global<s32>(game::exe::var::playerObject);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(game::exe::var::view);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_5* operator_new(Word a1) { return call<Object_5*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline Object_8* InputManager_GetSingleton(Word self) { return callVia<Object_8*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 Game_RecordActionDeadlines(Word self) { return callVia<s32>(k3_004D8CD0, game::exe::fn::other::BSP_Game_RecordActionDeadlines, self); }
inline s32 HudMovieScreen_EnsureMovCam(Word self) { return callVia<s32>(k3_005CC000, game::exe::fn::hud::BSP_HudMovieScreen_EnsureMovCam, self); }
inline VehicleCameraRow* VehicleCameraRow_CopyConstruct(Word self, Word a1) { return callVia<VehicleCameraRow*>(k3_005CD070, game::exe::fn::camera::BSP_VehicleCameraRow_CopyConstruct, self, {a1}); }
inline s32 VehicleCameraArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_005CD260, game::exe::fn::camera::BSP_VehicleCameraArray_ReserveCapacity, self, {a1}); }
inline s32 VehicleCameraArray_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::camera::BSP_VehicleCameraArray_Resize, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 VehicleCameraLimits_Initialize(Word self) { return callVia<s32>(k3_0078E230, game::exe::fn::camera::BSP_VehicleCameraLimits_Initialize, self); }
inline s32 MovCam_SetTarget(Word self, Word a1) { return callVia<s32>(k3_007A6910, game::exe::fn::ai::BSP_MovCam_SetTarget, self, {a1}); }
}
}
