// xscenecd8550_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenecd8550_lc3_types.h"

namespace game::xscenecd8550_lc3 {
constexpr u32 kFunction_MatrixIndexedModelPool_DestroyStatic = game::exe::fn::models::BSP_MatrixIndexedModelPool_DestroyStatic;
constexpr u32 kText_cMatrixIndexed3dObject = game::exe::var::scene::textCMatrixIndexed3dObject;   // "cMatrixIndexed3dObject"
inline s32& g_1090034 = global<s32>(game::exe::var::describeType::base2);
inline Ref<TypeId>& g_1090038 = global<Ref<TypeId>>(game::exe::var::data::data_1090038);
inline s32& g_109003C = global<s32>(game::exe::var::data::data_109003C);
inline u8& g_1090341 = global<u8>(game::exe::var::describeType::made4);
inline s32& g_10903C8 = global<s32>(game::exe::var::render::ambientNameOfRoom);
inline s32& g_10903CC = global<s32>(game::exe::var::data::data_10903CC);
inline Ref<TypeId>& g_10903D0 = global<Ref<TypeId>>(game::exe::var::data::data_10903D0);
inline s32& g_10903D4 = global<s32>(game::exe::var::data::data_10903D4);
inline s32& g_10903D8 = global<s32>(game::exe::var::data::data_10903D8);
namespace exe {
inline s32 TypeInfo_Initialize3dObject(Word self) { return callVia<s32>(k3_00B74F90, game::exe::fn::typeInfo::initialize3dObject, self); }
inline s32 Mit_PoolAllocator_400_32_Construct(Word self) { return callVia<s32>(k3_00B90940, game::exe::fn::other::Mit_PoolAllocator_400_32_Construct, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
