// xshared42be90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared42be90e_types.h"

namespace game::xshared42be90e {
constexpr u32 kTable_GlobalConfig = game::exe::var::rdata::rdata_CE3D98;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_F878E4 = global<s32>(game::exe::var::data::data_F878E4);
inline s32& g_F8A0B8 = global<s32>(game::exe::var::data::data_F8A0B8);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline u32 stricmp(Word a1, Word a2) { return callVia<u32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 GlobalConfigVectorFields_Destroy(Word self) { return callVia<s32>(k3_00431210, game::exe::fn::other::BSP_GlobalConfigVectorFields_Destroy, self); }
inline s32 GlobalConfigStringFields_Destroy(Word self) { return callVia<s32>(k3_004312B0, game::exe::fn::other::BSP_GlobalConfigStringFields_Destroy, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 VehicleClassRegistry_ReserveCache(Word self, Word a1) { return callVia<s32>(k3_00436530, game::exe::fn::other::BSP_VehicleClassRegistry_ReserveCache, self, {a1}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 GlobalConfigEffectState_Construct(Word self) { return callVia<s32>(k3_008DBCD0, game::exe::fn::other::BSP_GlobalConfigEffectState_Construct, self); }
inline s32 GlobalConfigEffectState_Destroy(Word self) { return callVia<s32>(k3_008DBDB0, game::exe::fn::other::BSP_GlobalConfigEffectState_Destroy, self); }
}
}
