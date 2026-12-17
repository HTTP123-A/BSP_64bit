// xcamera_and_input69e860e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input69e860e_types.h"

namespace game::xcamera_and_input69e860e {
constexpr u32 kTable_InputSettings = game::exe::var::rdata::rdata_CF81CC;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_E198E8 = global<s32>(game::exe::var::data::data_E198E8);
namespace exe {
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B65E80, game::exe::fn::mission::closeScripts, self); }
inline s32 LuaStateOwner_Close_B669A0(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00444B10, game::exe::fn::stl::stringScalarTreeEraseRangeN1C, self, {a1, a2, a3, a4, a5}); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, self, {a1}); }
inline u32* function_48E330(Word self) { return callVia<u32*>(k3_0048E330, game::exe::fn::camera_and_input::fn_48E330, self); }
inline Object_25* function_48F930(Word self, Word a1, Word a2) { return callVia<Object_25*>(k3_0048F930, game::exe::fn::shared::fn_48F930, self, {a1, a2}); }
inline s32 function_499680(Word self, Word a1) { return callVia<s32>(k3_00499680, game::exe::fn::other::fn_499680, self, {a1}); }
inline s32 function_4F60E0(Word self, Word a1) { return callVia<s32>(k3_004F60E0, game::exe::fn::shared::fn_4F60E0, self, {a1}); }
inline s32 function_552DB0(Word self) { return callVia<s32>(k3_00552DB0, game::exe::fn::other::fn_552DB0, self); }
inline s32 STL_InputDeviceIterator_Next(Word self) { return callVia<s32>(k3_005540C0, game::exe::fn::camera::STL_InputDeviceIterator_Next_005540C0, self); }
inline s32 STL_StringBitVectorTree_EraseRange_N2C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00559280, game::exe::fn::other::STL_StringBitVectorTree_EraseRange_N2C_00559280, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_StringDescriptorVectorTree_EraseRange_N28(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005599C0, game::exe::fn::script::STL_StringDescriptorVectorTree_EraseRange_N28_00, self, {a1, a2, a3, a4, a5}); }
inline s32 function_55A160(Word self, Word a1) { return callVia<s32>(k3_0055A160, game::exe::fn::other::fn_55A160, self, {a1}); }
inline s32 function_55A890(Word self, Word a1) { return callVia<s32>(k3_0055A890, game::exe::fn::other::fn_55A890, self, {a1}); }
inline Object_21* STL_InputDeviceMap_Index_N9C(Word self, Word a1) { return callVia<Object_21*>(k3_0055C110, game::exe::fn::inputSettings::ofDevice, self, {a1}); }
inline bool InputSettings_SuppressAlternateBinding(Word self) { return callVia<bool>(k3_00699BF0, game::exe::fn::camera::BSP_InputSettings_SuppressAlternateBinding, self); }
inline bool function_69DD80(Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_0069DD80, game::exe::fn::camera_and_input::fn_69DD80, 0, {a1, a2, a3, a4}); }
inline bool InputCodeVector_EqualsOrdered(Word self, Word edx_) { return callRegistersVia<bool>(k3_0069E860, game::exe::fn::camera::BSP_InputCodeVector_EqualsOrdered, self, edx_); }
inline s32 STL_DwordVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0069EEA0, game::exe::fn::other::STL_DwordVectorRange_Destroy_0069EEA0, self, edx_, {a1, a2}); }
inline s32 STL_Tree_EraseRange_IntKey_N18B(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0069FE70, game::exe::fn::other::STL_Tree_EraseRange_IntKey_N18B_0069fe70, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_EraseRange_StrKeyCI_N2C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006A1AA0, game::exe::fn::other::STL_Tree_EraseRange_StrKeyCI_N2C_006a1aa0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6A1CC0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A1CC0, game::exe::fn::camera_and_input::fn_6A1CC0, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN_DwordVector16(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_006A2270, game::exe::fn::app::STL_UninitFillN_DwordVector16_006a2270, self, edx_, {a1, a2, a3, a4}); }
inline Object_2* STL_WordVectorMap_Index_N28(Word self, Word a1) { return callVia<Object_2*>(k3_006A44B0, game::exe::fn::other::STL_WordVectorMap_Index_N28_006A44B0, self, {a1}); }
inline Object_23* STL_DescriptorVectorMap_Index_N28(Word self, Word a1) { return callVia<Object_23*>(k3_006A45C0, game::exe::fn::script::STL_DescriptorVectorMap_Index_N28_006A45C0, self, {a1}); }
inline s32 STL_BitVectorMap_Index_N2C(Word self, Word a1) { return callVia<s32>(k3_006A4CA0, game::exe::fn::other::STL_BitVectorMap_Index_N2C_006A4CA0, self, {a1}); }
inline s32 STL_ControllerNameTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006A6A20, game::exe::fn::other::STL_ControllerNameTree_EraseRange_006A6A20, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_StringVectorGroupRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006A6EE0, game::exe::fn::other::STL_StringVectorGroupRange_Destroy_006A6EE0, self, edx_, {a1, a2}); }
inline s32 STL_InputDeviceTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006A7AA0, game::exe::fn::camera::STL_InputDeviceTree_EraseRange_006A7AA0, self, {a1, a2, a3, a4, a5}); }
}
}
