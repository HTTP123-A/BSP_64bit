// xsharedcd8920_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8920_lc4_types.h"

namespace game::xsharedcd8920_lc4 {
constexpr u32 kText_cCloudInstance = game::exe::var::text::cCloudInstance;   // "cCloudInstance"
inline s32& g_1090034 = global<s32>(game::exe::var::describeType::base2);
inline Ref<TypeId>& g_1090038 = global<Ref<TypeId>>(game::exe::var::data::data_1090038);
inline s32& g_109003C = global<s32>(game::exe::var::data::data_109003C);
inline u8& g_109090C = global<u8>(game::exe::var::data::data_109090C);
inline s32& g_1090910 = global<s32>(game::exe::var::data::data_1090910);
inline s32& g_1090914 = global<s32>(game::exe::var::data::data_1090914);
inline Ref<TypeId>& g_1090918 = global<Ref<TypeId>>(game::exe::var::data::data_1090918);
inline s32& g_109091C = global<s32>(game::exe::var::data::data_109091C);
inline s32& g_1090920 = global<s32>(game::exe::var::data::data_1090920);
namespace exe {
inline s32 TypeInfo_Initialize3dObject(Word self) { return callVia<s32>(k3_00B74F90, game::exe::fn::typeInfo::initialize3dObject, self); }
inline s32 Crc32_BuildTable(Word self) { return callVia<s32>(k3_00BB9F40, game::exe::fn::other::BSP_Crc32_BuildTable, self); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
