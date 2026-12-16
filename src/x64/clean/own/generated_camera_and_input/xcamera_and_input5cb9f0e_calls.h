// xcamera_and_input5cb9f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input5cb9f0e_types.h"

namespace game::xcamera_and_input5cb9f0e {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_E188D8 = global<s32>(0xE188D8);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(0xE198C4);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_5* operator_new(Word a1) { return call<Object_5*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline Object_8* InputManager_GetSingleton(Word self) { return call<Object_8*>(0x4BEC00, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 Game_RecordActionDeadlines(Word self) { return call<s32>(0x4D8CD0, self); }
inline s32 HudMovieScreen_EnsureMovCam(Word self) { return call<s32>(0x5CC000, self); }
inline VehicleCameraRow* VehicleCameraRow_CopyConstruct(Word self, Word a1) { return call<VehicleCameraRow*>(0x5CD070, self, {a1}); }
inline s32 VehicleCameraArray_ReserveCapacity(Word self, Word a1) { return call<s32>(0x5CD260, self, {a1}); }
inline s32 VehicleCameraArray_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(0x5CD640, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 VehicleCameraLimits_Initialize(Word self) { return callVia<s32>(k3_0078E230, 0x78E230, self); }
inline s32 MovCam_SetTarget(Word self, Word a1) { return callVia<s32>(k3_007A6910, 0x7A6910, self, {a1}); }
}
}
