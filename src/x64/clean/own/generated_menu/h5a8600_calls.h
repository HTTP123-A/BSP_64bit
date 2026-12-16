#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5a8600_types.h"

namespace game::h5a8600 {
constexpr u32 kTable_HudMapScreen = 0xCF0134;   // table of functions
constexpr u32 kTable_HudMapScreen_ = 0xCF0130;   // table of functions
constexpr u32 kTable_HudMapScreen__ = 0xCF0118;   // table of functions
constexpr u32 kText_BushGroup = 0xCF00CC;   // "BushGroup"
constexpr u32 kText_Terrain_Visibility_Group = 0xCF00D8;   // "Terrain Visibility Group"
constexpr u32 kText_TreeGroup = 0xCF00C0;   // "TreeGroup"
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(0xE188A8);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline Object_18* Node_GetNameHeader(Word self) { return call<Object_18*>(0xB6D800, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word a1) { return call<s32>(0xB6D890, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline Object_20* operator_new(Word a1) { return call<Object_20*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 function_538360(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x538360, self, {a1, a2, a3, a4, a5}); }
inline s32 PointerArray_Reserve(Word self, Word a1) { return call<s32>(0x59E5E0, self, {a1}); }
inline s32 PointerArray_Resize(Word self, Word a1) { return call<s32>(0x59FCE0, self, {a1}); }
inline s32 function_5A5E40(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5A5E40, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5A6350(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5A6350, self, {a1, a2, a3, a4, a5}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 Simple3dScene_Destruct(Word self) { return call<s32>(0x93CC80, self); }
}
}
