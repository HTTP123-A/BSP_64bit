// xcamera_and_input69e860e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input69e860e_types.h"

namespace game::xcamera_and_input69e860e {
constexpr u32 kTable_InputSettings = 0xCF81CC;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_E198E8 = global<s32>(0xE198E8);
namespace exe {
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B65E80, 0xB65E80, self); }
inline s32 LuaStateOwner_Close_B669A0(Word self) { return call<s32>(0xB669A0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x444B10, self, {a1, a2, a3, a4, a5}); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, 0x444BE0, self, {a1}); }
inline u32* function_48E330(Word self) { return callVia<u32*>(k3_0048E330, 0x48E330, self); }
inline Object_25* function_48F930(Word self, Word a1, Word a2) { return callVia<Object_25*>(k3_0048F930, 0x48F930, self, {a1, a2}); }
inline s32 function_499680(Word self, Word a1) { return call<s32>(0x499680, self, {a1}); }
inline s32 function_4F60E0(Word self, Word a1) { return callVia<s32>(k3_004F60E0, 0x4F60E0, self, {a1}); }
inline s32 function_552DB0(Word self) { return call<s32>(0x552DB0, self); }
inline s32 STL_InputDeviceIterator_Next(Word self) { return call<s32>(0x5540C0, self); }
inline s32 STL_StringBitVectorTree_EraseRange_N2C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x559280, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_StringDescriptorVectorTree_EraseRange_N28(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5599C0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_55A160(Word self, Word a1) { return call<s32>(0x55A160, self, {a1}); }
inline s32 function_55A890(Word self, Word a1) { return call<s32>(0x55A890, self, {a1}); }
inline Object_21* STL_InputDeviceMap_Index_N9C(Word self, Word a1) { return call<Object_21*>(0x55C110, self, {a1}); }
inline bool InputSettings_SuppressAlternateBinding(Word self) { return callVia<bool>(k3_00699BF0, 0x699BF0, self); }
inline bool function_69DD80(Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_0069DD80, 0x69DD80, 0, {a1, a2, a3, a4}); }
inline bool InputCodeVector_EqualsOrdered(Word self, Word edx_) { return callRegistersVia<bool>(k3_0069E860, 0x69E860, self, edx_); }
inline s32 STL_DwordVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x69EEA0, self, edx_, {a1, a2}); }
inline s32 STL_Tree_EraseRange_IntKey_N18B(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x69FE70, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_EraseRange_StrKeyCI_N2C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6A1AA0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6A1CC0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A1CC0, 0x6A1CC0, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN_DwordVector16(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x6A2270, self, edx_, {a1, a2, a3, a4}); }
inline Object_2* STL_WordVectorMap_Index_N28(Word self, Word a1) { return call<Object_2*>(0x6A44B0, self, {a1}); }
inline Object_23* STL_DescriptorVectorMap_Index_N28(Word self, Word a1) { return call<Object_23*>(0x6A45C0, self, {a1}); }
inline s32 STL_BitVectorMap_Index_N2C(Word self, Word a1) { return call<s32>(0x6A4CA0, self, {a1}); }
inline s32 STL_ControllerNameTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6A6A20, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_StringVectorGroupRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x6A6EE0, self, edx_, {a1, a2}); }
inline s32 STL_InputDeviceTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6A7AA0, self, {a1, a2, a3, a4, a5}); }
}
}
