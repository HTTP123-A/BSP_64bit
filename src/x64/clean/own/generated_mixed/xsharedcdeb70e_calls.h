// xsharedcdeb70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcdeb70e_types.h"

namespace game::xsharedcdeb70e {
constexpr u32 kImport_DeleteCriticalSection = game::exe::var::scene::endLock;   // import
inline s32& g_CE2210 = global<s32>(game::exe::var::imports::leaveCriticalSection);
inline s32& g_F8769C = global<s32>(game::exe::var::data::data_F8769C);
inline s32& g_F8895C = global<s32>(game::exe::var::mission::screenSizes);
inline s32& g_F88960 = global<s32>(game::exe::var::data::data_F88960);
inline s32& g_F88964 = global<s32>(game::exe::var::data::data_F88964);
inline s32& g_F88968 = global<s32>(game::exe::var::mission::antialiasList);
inline s32& g_F88974 = global<s32>(game::exe::var::mission::languages);
inline Ref<s32>& g_F89998 = global<Ref<s32>>(game::exe::var::data::data_F89998);
inline s32& g_F8999C = global<s32>(game::exe::var::data::data_F8999C);
inline s32& g_F899C4 = global<s32>(game::exe::var::data::queueHead);
inline s32& g_F8A0A0 = global<s32>(game::exe::var::data::data_F8A0A0);
inline s32& g_F8A0A4 = global<s32>(game::exe::var::data::data_F8A0A4);
inline s32& g_F8A0A8 = global<s32>(game::exe::var::data::data_F8A0A8);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeDwordVector_Resize(Word self, Word a1) { return callVia<s32>(k3_0086A430, game::exe::fn::other::BSP_NativeDwordVector_Resize_0086A430, self, {a1}); }
inline s32 IntPairVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_008D4750, game::exe::fn::other::BSP_IntPairVector_Reserve, self, {a1}); }
inline s32 LanguageEntryVector_Resize(Word self, Word a1) { return callVia<s32>(k3_008D5AA0, game::exe::fn::other::BSP_LanguageEntryVector_Resize, self, {a1}); }
inline s32 function_901300(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00901300, game::exe::fn::other::fn_901300, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_PodList_Destruct(Word self) { return callVia<s32>(k3_00924A70, game::exe::fn::stl::podListDestruct, self); }
inline s32 HitRecordListClear(Word self) { return callVia<s32>(k3_00925BD0, game::exe::fn::other::BSP_HitRecordListClear, self); }
inline s32 EntityList_Clear(Word self) { return callVia<s32>(k3_00928330, game::exe::fn::other::BSP_EntityList_Clear, self); }
inline s32 traffic_record_vector_destroy(Word self) { return callVia<s32>(k3_00951450, game::exe::fn::other::traffic_record_vector_destroy_00951450, self); }
}
}
