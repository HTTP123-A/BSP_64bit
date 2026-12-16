// xcamera_and_input4d3740e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input4d3740e_types.h"

namespace game::xcamera_and_input4d3740e {
constexpr u32 kTable_CameraPath = 0xCE8370;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kText_PfN = 0xCE84E8;   // "PfN"
constexpr u32 kText_PiN = 0xCE8390;   // "PiN"
constexpr u32 kText_fN = 0xCE8378;   // "@fN"
constexpr u32 kText_pYN = 0xCE836C;   // "pYN"
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(0xE188A8);
inline u8& g_E192A9 = global<u8>(0xE192A9);
namespace exe {
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline CameraPath* operator_new(Word a1) { return call<CameraPath*>(0xBF55BE, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_13* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_13*>(k3_004837D0, 0x4837D0, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return call<s32>(0x484540, self, {a1}); }
inline Object_3* InputManager_GetSingleton(Word self) { return call<Object_3*>(0x4BEC00, self); }
inline s32 function_4C2E30(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C2E30, 0x4C2E30, 0, {a1, a2, a3}); }
inline s32 function_4C5530(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4C5530, self, {a1, a2, a3}); }
inline s32 function_4CB1E0(Word self) { return callVia<s32>(k3_004CB1E0, 0x4CB1E0, self); }
inline bool function_4D1630(Word self, Word a1) { return callVia<bool>(k3_004D1630, 0x4D1630, self, {a1}); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4D49B0, self, edx_, {a1, a2}); }
inline float* function_4D6900(Word self, Word a1) { return callVia<float*>(k3_004D6900, 0x4D6900, self, {a1}); }
inline CameraPath* CameraPath_Construct(Word self, Word a1) { return callVia<CameraPath*>(k3_004E5850, 0x4E5850, self, {a1}); }
inline s32 FreeCamera_SetMatrix(Word self) { return callVia<s32>(k3_0053D700, 0x53D700, self); }
inline s32 EntityNetworkId_FromNameStub(Word a1, Word a2) { return callVia<s32>(k3_006AF3D0, 0x6AF3D0, 0, {a1, a2}); }
inline s32 PathComponent_Destruct(Word self) { return call<s32>(0x7B1BE0, self); }
inline s32 CameraPathComponent_Construct(Word self, Word a1) { return callVia<s32>(k3_007B28F0, 0x7B28F0, self, {a1}); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return call<s32>(0x928560, self); }
inline s32 game_entity_unlink_from_parent_list(Word self) { return call<s32>(0x928570, self); }
inline s32 GameEntity_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00928630, 0x928630, self, {a1, a2}); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(0x9287B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
