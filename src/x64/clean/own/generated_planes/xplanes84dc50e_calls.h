// xplanes84dc50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes84dc50e_types.h"

namespace game::xplanes84dc50e {
constexpr u32 kTable_SessionMessage87 = 0xCECCB4;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
inline Ref<World>& g_E188A8 = global<Ref<World>>(0xE188A8);
inline Ref<Object_24>& g_E198C4 = global<Ref<Object_24>>(0xE198C4);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline Ref<PowerUpManager>& g_F88C30 = global<Ref<PowerUpManager>>(0xF88C30);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_22>& g_F89A54 = global<Ref<Object_22>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_22>& g_F89AA8 = global<Ref<Object_22>>(0xF89AA8);
namespace exe {
inline Matrix* Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Matrix*>(0xB63F10, self, edx_, {a1, a2, a3, a4}); }
inline Matrix* Matrix_BuildRotationZ(Word self, Word edx_) { return callRegisters<Matrix*>(0xB64780, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline s32 EntityPose_GetWorldPositionRefreshed(Word self) { return call<s32>(0x427EB0, self); }
inline Vec3* Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Vec3*>(k3_0042D0D0, 0x42D0D0, self, edx_, {a1, a2}); }
inline Object_9* GameTuning_GetSingleton(Word self) { return call<Object_9*>(0x42E740, self); }
inline s32 ScenePropertyValue_ConstructVector3(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467C80, 0x467C80, self, {a1, a2}); }
inline s32 function_4C8B80(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C8B80, 0x4C8B80, self, {a1, a2}); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x4F9B30, self, edx_, {a1}); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return call<s32*>(0x5070C0, self, {a1}); }
inline Object_4* CommandTarget_ResolveObject(Word self) { return callVia<Object_4*>(k3_00521EA0, 0x521EA0, self); }
inline Object_19* STL_Map_Subscript(Word self, Word a1) { return call<Object_19*>(0x617030, self, {a1}); }
inline s32 HudPowerupManagerScreen_RebuildLists(Word self) { return call<s32>(0x61B0F0, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 WeaponDirector_FilledSlotCount(Word self) { return callVia<s32>(k3_0071BE60, 0x71BE60, self); }
inline s32 WeaponDirector_SendClearCommandSlot(Word self, Word a1) { return callVia<s32>(k3_0071D900, 0x71D900, self, {a1}); }
inline bool WeaponDirector_MakeRoomForCommand(Word self, Word a1, Word a2) { return callVia<bool>(k3_0071E550, 0x71E550, self, {a1, a2}); }
inline bool WeaponDirector_BeginCommandBase(Word self, Word a1) { return call<bool>(0x71F600, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage67_Destroy(Word self) { return callVia<s32>(k3_007657D0, 0x7657D0, self); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, 0x76A9F0, self, {a1, a2}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
inline s32 World_ClampPointToMapBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_007EF8F0, 0x7EF8F0, self, {a1, a2}); }
inline s32 Matrix_OrthonormalizeFromRowX(Word self) { return call<s32>(0x85D3D0, self); }
inline s32 SessionMessage67_ConstructFromName(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_008E6ED0, 0x8E6ED0, self, {a1, a2, a3, a4, a5, a6}); }
}
}
