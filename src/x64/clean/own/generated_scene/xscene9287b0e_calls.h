// xscene9287b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene9287b0e_types.h"

namespace game::xscene9287b0e {
constexpr u32 kTable_GameEntity = 0xD192E0;   // table of functions
constexpr u32 kTable_GameEntity_ = 0xD192C8;   // table of functions
constexpr u32 kTable_GameEntity__ = 0xD192C0;   // table of functions
constexpr u32 kTable_GameEntity___ = 0xD192BC;   // table of functions
constexpr u32 kTable_LuaReader = 0xCE44FC;   // table of functions
constexpr u32 kTable_Simple3dScene = 0xD19724;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_MapLights = 0xD1972C;   // "MapLights"
constexpr u32 kText_SceneHandlerCamera = 0xD19738;   // "SceneHandlerCamera"
constexpr u32 kText_Simple3dSceneHandler = 0xD1974C;   // "Simple3dSceneHandler"
constexpr u32 kText_TestDirectionalLight = 0xCE7694;   // "TestDirectionalLight"
constexpr u32 kText_gameEntity = 0xD192B0;   // "_gameEntity"
constexpr u32 kText_roleAvailable = 0xD19288;   // "roleAvailable"
constexpr u32 kText_thinkFunction = 0xD192A0;   // "thinkFunction"
constexpr u32 kText_timing = 0xD19298;   // "timing"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline float* const table_E0CF40 = &global<float>(0xE0CF40);
inline Ref<Object_19>& g_E188A8 = global<Ref<Object_19>>(0xE188A8);
inline s32& g_F89A10 = global<s32>(0xF89A10);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 SpatialIndex_DetachNode(Word self, Word a1) { return callVia<s32>(k3_0098A500, 0x98A500, self, {a1}); }
inline Object_31* Viewport_Construct(Word self) { return callVia<Object_31*>(k3_00B1F850, 0xB1F850, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline s32 Camera_SetRenderModeAndMask(Word self, Word a1) { return call<s32>(0xB6FDF0, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, 0xB6FE10, self, {a1}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, 0xB6FE50, self, {a1}); }
inline Camera* CameraPool_AllocateStaticRawSlot() { return call<Camera*>(0xB71930, 0); }
inline Scene* Camera_SetSystemFogOwner(Word self, Word a1) { return call<Scene*>(0xB71940, self, {a1}); }
inline s32 Camera_SetViewport(Word self, Word a1) { return call<s32>(0xB71990, self, {a1}); }
inline Node* Camera_Construct(Word self, Word a1) { return call<Node*>(0xB71A80, self, {a1}); }
inline s32 NativeScene_Release(Word self) { return call<s32>(0xB72250, self); }
inline s32 Scene_SetSceneResource(Word self, Word a1) { return call<s32>(0xB723F0, self, {a1}); }
inline Scene* NativeScene_Construct(Word self, Word a1) { return call<Scene*>(0xB724E0, self, {a1}); }
inline s32 DirectionalLightPool_AllocateStaticSlot() { return call<s32>(0xB7BD40, 0); }
inline Lighting* AmbientLight_Construct(Word self) { return callVia<Lighting*>(k3_00B7C290, 0xB7C290, self); }
inline Node* DirectionalLight_Construct(Word self, Word a1) { return callVia<Node*>(k3_00B7C6B0, 0xB7C6B0, self, {a1}); }
inline s32 SceneResource_SetAmbientLight(Word self, Word a1) { return callVia<s32>(k3_00B825D0, 0xB825D0, self, {a1}); }
inline SceneResource* SceneResource_Construct(Word self, Word a1) { return callVia<SceneResource*>(k3_00B83C50, 0xB83C50, self, {a1}); }
inline s32 SystemFogOwner_SetScalar68(Word self, Word a1) { return callVia<s32>(k3_00B84D00, 0xB84D00, self, {a1}); }
inline s32 SystemFogOwner_SetScalar78(Word self, Word a1) { return callVia<s32>(k3_00B84D40, 0xB84D40, self, {a1}); }
inline SystemFogOwner* SystemFogOwner_Construct(Word self) { return callVia<SystemFogOwner*>(k3_00B84E50, 0xB84E50, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return call<bool>(0xBD5EB0, self, {a1, a2}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xBD68D0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 Dyn_Transform_Expand3x4To4x4(Word self, Word a1) { return callVia<s32>(k3_00C33650, 0xC33650, self, {a1}); }
inline s32 function_C336C0(Word self, Word a1) { return callVia<s32>(k3_00C336C0, 0xC336C0, self, {a1}); }
inline s32 DYN_QueueBodyRelease_Provisional(Word self, Word a1) { return call<s32>(0xC34F70, self, {a1}); }
inline Dyn* function_C43EA0(Word self, Word a1, Word a2) { return callVia<Dyn*>(k3_00C43EA0, 0xC43EA0, self, {a1, a2}); }
inline s32 function_C56CF0(Word self, Word a1) { return callVia<s32>(k3_00C56CF0, 0xC56CF0, self, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloat(0x412E20, 0, {a1}); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegisters<Vec3*>(0x419510, self, edx_); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D0D0, 0x42D0D0, self, edx_, {a1, a2}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return call<SpatialIndex*>(0x42E630, self); }
inline s32 LuaObjectVector_Tidy(Word self) { return call<s32>(0x441210, self); }
inline s32 UnitList_EraseNode(Word self, Word a1) { return callVia<s32>(k3_004837D0, 0x4837D0, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return call<s32>(0x484540, self, {a1}); }
inline s32 Lighting_ApplyConfiguration(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x4BACD0, self, edx_, {a1}); }
inline s32 Entity_SetWorldPoseMatrix(Word self, Word a1) { return call<s32>(0x741E90, self, {a1}); }
inline s32 Entity_SetThinkScriptName(Word self, Word a1) { return callVia<s32>(k3_0088A330, 0x88A330, self, {a1}); }
inline s32 function_923860() { return call<s32>(0x923860, 0); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline s32 Entity_DestructBase(Word self) { return call<s32>(0x925780, self); }
inline s32 SceneNode_AttachToParents(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x9258F0, self, {a1, a2, a3}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
inline s32 SEntity_MirrorIdentityToThisTable(Word self) { return call<s32>(0x928100, self); }
inline s32 MissionEntity_RegisterLuaScript(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0x9290A0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 EntityDetachAndKill(Word self) { return callVia<s32>(k3_00929D70, 0x929D70, self); }
inline s32 EntityIdTable_Release(Word self, Word a1) { return callVia<s32>(k3_009516D0, 0x9516D0, self, {a1}); }
}
}
