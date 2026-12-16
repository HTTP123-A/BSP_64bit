// xscene696340e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene696340e_types.h"

namespace game::xscene696340e {
constexpr u32 kFunction_ObserverEndpoint_InvokeCallbackSlot08 = 0x693560;
constexpr u32 kTable_MissionEntityNameMap = 0xCF82BC;   // table of functions
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_19>& g_F89A54 = global<Ref<Object_19>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_18>& g_F89AA8 = global<Ref<Object_18>>(0xF89AA8);
namespace exe {
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 LuaObject_SetLightUserdataAtIndex(Word self, Word a1, Word a2) { return call<s32>(0xB66620, self, {a1, a2}); }
inline SizedStoragePool* LuaObject_SetLightUserdata(Word self, Word a1, Word a2) { return call<SizedStoragePool*>(0xB67530, self, {a1, a2}); }
inline SizedStoragePool* LuaObject_Destruct(Word self, Word eax_) { return callWith<SizedStoragePool*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return call<s32>(0xB68100, self, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<SizedStoragePool*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x469840, self, {a1, a2, a3}); }
inline s32 LandingTroopManager_RemoveShip(Word self, Word a1, Word a2) { return callVia<s32>(k3_00491E70, 0x491E70, self, {a1, a2}); }
inline Object_22* STL_WarningTree28_AllocateBlankNode() { return call<Object_22*>(0x5826B0, 0); }
inline s32 STL_NativeStringIntTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x58D860, self, {a1, a2, a3, a4, a5}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 ObserverEdges_DispatchSchedule(Word self, Word edx_) { return callRegisters<s32>(0x695F90, self, edx_); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline EntityPose* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<EntityPose*>(k3_00925A90, 0x925A90, self, {a1}); }
}
}
