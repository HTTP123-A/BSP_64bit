// xshared4f13e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4f13e0e_types.h"

namespace game::xshared4f13e0e {
inline Ref<Object_7>& g_E198AC = global<Ref<Object_7>>(game::exe::var::menus::main);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline bool STL_NativeStringVector_Buy(Word self, Word a1) { return callVia<bool>(k3_00432090, game::exe::fn::other::STL_NativeStringVector_Buy_00432090, self, {a1}); }
inline s32 STL_NativeStringRange_DestroyDispatch(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::STL_NativeStringRange_DestroyDispatch_00432360, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline bool function_441B20(Word self, Word a1) { return callVia<bool>(k3_00441B20, game::exe::fn::script::fn_441B20, self, {a1}); }
inline s32 NativeDword_MoveRange(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00467D90, game::exe::fn::other::BSP_NativeDword_MoveRange_00467D90, 0, {a1, a2, a3}); }
inline s32 STL_CheckedDwordVector_Clear(Word self) { return callVia<s32>(k3_00468AF0, game::exe::fn::other::STL_CheckedDwordVector_Clear_00468AF0, self); }
inline s32 STL_NativeStringRange_AssignDispatch(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048F400, game::exe::fn::other::STL_NativeStringRange_AssignDispatch_0048f400, 0, {a1, a2, a3}); }
inline s32 STL_CheckedNativeStringVector_Clear(Word self) { return callVia<s32>(k3_00498FF0, game::exe::fn::other::STL_CheckedNativeStringVector_Clear_00498ff0, self); }
inline s32 SpawnPoint_Destruct(Word self) { return callVia<s32>(k3_004F19A0, game::exe::fn::other::BSP_SpawnPoint_Destruct, self); }
inline s32 function_4F54A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F54A0, game::exe::fn::other::fn_4F54A0, 0, {a1, a2, a3}); }
inline s32 STL_TagDispatch(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00505AD0, game::exe::fn::other::STL_TagDispatch_00505ad0, self, {a1, a2, a3}); }
inline s32 TacticalLibraryPreview_OnModelLoaded(Word self, Word a1, Word a2) { return callVia<s32>(k3_005072C0, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded, self, {a1, a2}); }
inline s32 ShipCamera_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_005193B0, game::exe::fn::ships::BSP_ShipCamera_ScalarDeletingDtor, self, {a1}); }
inline s32 Landscape_Destruct(Word self) { return callVia<s32>(k3_008828E0, game::exe::fn::ocean::BSP_Landscape_Destruct, self); }
}
}
