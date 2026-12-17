// xsharedcd8480_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8480_lc4_types.h"

namespace game::xsharedcd8480_lc4 {
constexpr u32 kText_cGroup = game::exe::var::text::cGroup;   // "cGroup"
constexpr u32 kText_cSkined3dObject = game::exe::var::scene::textCSkined3dObject;   // "cSkined3dObject"
inline s32& g_108FF90 = global<s32>(game::exe::var::describeType::base);
inline Ref<TypeId>& g_108FF94 = global<Ref<TypeId>>(game::exe::var::data::data_108FF94);
inline s32& g_1090034 = global<s32>(game::exe::var::describeType::base2);
inline Ref<TypeId>& g_1090038 = global<Ref<TypeId>>(game::exe::var::data::data_1090038);
inline s32& g_109003C = global<s32>(game::exe::var::data::data_109003C);
inline u8& g_10902E1 = global<u8>(game::exe::var::data::data_10902E1);
inline s32& g_109032C = global<s32>(game::exe::var::scene::applyRatioValue);
inline s32& g_1090330 = global<s32>(game::exe::var::data::data_1090330);
inline Ref<TypeId>& g_1090334 = global<Ref<TypeId>>(game::exe::var::data::data_1090334);
inline s32& g_1090338 = global<s32>(game::exe::var::data::data_1090338);
inline u8& g_1090340 = global<u8>(game::exe::var::describeType::made3);
inline s32& g_1090344 = global<s32>(game::exe::var::data::data_1090344);
inline s32& g_1090348 = global<s32>(game::exe::var::data::data_1090348);
inline Ref<TypeId>& g_109034C = global<Ref<TypeId>>(game::exe::var::data::data_109034C);
inline s32& g_1090350 = global<s32>(game::exe::var::data::data_1090350);
inline s32& g_1090354 = global<s32>(game::exe::var::data::data_1090354);
namespace exe {
inline s32 TypeInfo_Initialize3dNode(Word self) { return callVia<s32>(k3_00B6F110, game::exe::fn::typeInfo::initialize3dNode, self); }
inline s32 TypeInfo_Initialize3dObject(Word self) { return callVia<s32>(k3_00B74F90, game::exe::fn::typeInfo::initialize3dObject, self); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
