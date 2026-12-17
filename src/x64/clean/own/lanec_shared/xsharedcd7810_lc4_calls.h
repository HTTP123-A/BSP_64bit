// xsharedcd7810_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd7810_lc4_types.h"

namespace game::xsharedcd7810_lc4 {
constexpr u32 kFunction_CE0B80 = game::exe::fn::shared::fn_CE0B80;
constexpr u32 kText_MwParticleSystem = game::exe::var::text::MwParticleSystem;   // "MwParticleSystem"
inline s32& g_F8C284 = global<s32>(game::exe::var::data::data_F8C284);
inline u8& g_F8D2CC = global<u8>(game::exe::var::data::data_F8D2CC);
inline s32& g_F8D308 = global<s32>(game::exe::var::effects::modelTypes);
inline s32& g_F8D30C = global<s32>(game::exe::var::data::data_F8D30C);
inline Ref<TypeId>& g_F8D310 = global<Ref<TypeId>>(game::exe::var::data::data_F8D310);
inline s32& g_F8D314 = global<s32>(game::exe::var::data::data_F8D314);
inline s32& g_F8D318 = global<s32>(game::exe::var::data::data_F8D318);
inline s32& g_1090034 = global<s32>(game::exe::var::describeType::base2);
inline Ref<TypeId>& g_1090038 = global<Ref<TypeId>>(game::exe::var::data::data_1090038);
inline s32& g_109003C = global<s32>(game::exe::var::data::data_109003C);
namespace exe {
inline s32 TypeInfo_Initialize3dObject(Word self) { return callVia<s32>(k3_00B74F90, game::exe::fn::typeInfo::initialize3dObject, self); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
