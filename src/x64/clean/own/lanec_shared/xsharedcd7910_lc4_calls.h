// xsharedcd7910_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd7910_lc4_types.h"

namespace game::xsharedcd7910_lc4 {
constexpr u32 kText_cShaderDataSource = game::exe::var::text::cShaderDataSource;   // "cShaderDataSource"
inline float& g_E13068 = global<float>(game::exe::var::data::data_E13068);
inline u8& g_F8D424 = global<u8>(game::exe::var::data::data_F8D424);
inline s32& g_F8D428 = global<s32>(game::exe::var::data::sceneTypes);
inline s32& g_F8D42C = global<s32>(game::exe::var::data::data_F8D42C);
inline s32& g_F8D430 = global<s32>(game::exe::var::data::sceneTypesEnd);
inline float& g_108D540 = global<float>(game::exe::var::data::data_108D540);
inline float& g_108D544 = global<float>(game::exe::var::data::data_108D544);
inline float& g_108D548 = global<float>(game::exe::var::data::data_108D548);
inline float& g_108D54C = global<float>(game::exe::var::data::data_108D54C);
inline float& g_108D550 = global<float>(game::exe::var::data::data_108D550);
inline float& g_108D554 = global<float>(game::exe::var::data::data_108D554);
inline float& g_108D558 = global<float>(game::exe::var::data::data_108D558);
inline float& g_108D55C = global<float>(game::exe::var::data::data_108D55C);
inline float& g_108D560 = global<float>(game::exe::var::data::data_108D560);
inline float& g_108D564 = global<float>(game::exe::var::data::data_108D564);
inline float& g_108D568 = global<float>(game::exe::var::data::data_108D568);
inline float& g_108D56C = global<float>(game::exe::var::data::data_108D56C);
inline float& g_108D570 = global<float>(game::exe::var::data::data_108D570);
inline float& g_108D574 = global<float>(game::exe::var::data::data_108D574);
inline float& g_108D578 = global<float>(game::exe::var::data::data_108D578);
inline float& g_108D57C = global<float>(game::exe::var::data::data_108D57C);
inline float& g_108D580 = global<float>(game::exe::var::data::data_108D580);
inline float& g_108D584 = global<float>(game::exe::var::data::data_108D584);
inline float& g_108D588 = global<float>(game::exe::var::data::data_108D588);
inline float& g_108D58C = global<float>(game::exe::var::data::data_108D58C);
inline float& g_108D590 = global<float>(game::exe::var::data::data_108D590);
inline float& g_108D594 = global<float>(game::exe::var::data::data_108D594);
inline float& g_108D598 = global<float>(game::exe::var::data::data_108D598);
inline float& g_108D59C = global<float>(game::exe::var::data::data_108D59C);
inline s32& g_109DB84 = global<s32>(game::exe::var::scene::rootTypeId);
namespace exe {
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, game::exe::fn::scene::rootType, self); }
inline Object_1* TypeId_GetCounterSingleton(Word self) { return callVia<Object_1*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
