// xsharedcd9030_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd9030_lc3_types.h"

namespace game::xsharedcd9030_lc3 {
constexpr u32 kImport_DeleteCriticalSection = game::exe::var::scene::endLock;   // import
constexpr u32 kText_cFileX86 = game::exe::var::text::cFileX86;   // "cFileX86"
inline s32& g_109DB58 = global<s32>(game::exe::var::data::data_109DB58);
inline Ref<TypeId>& g_109DB5C = global<Ref<TypeId>>(game::exe::var::data::data_109DB5C);
inline u8& g_109DC2C = global<u8>(game::exe::var::data::data_109DC2C);
inline s32& g_109DC30 = global<s32>(game::exe::var::data::data_109DC30);
inline s32& g_109DC34 = global<s32>(game::exe::var::data::data_109DC34);
inline Ref<TypeId>& g_109DC38 = global<Ref<TypeId>>(game::exe::var::data::data_109DC38);
inline s32& g_109DC3C = global<s32>(game::exe::var::data::data_109DC3C);
namespace exe {
inline s32 FileType_InitializeDescriptor(Word self) { return callVia<s32>(k3_00BE4530, game::exe::fn::script::BSP_FileType_InitializeDescriptor, self); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
