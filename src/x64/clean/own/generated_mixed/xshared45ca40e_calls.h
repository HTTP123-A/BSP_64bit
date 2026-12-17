// xshared45ca40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared45ca40e_types.h"

namespace game::xshared45ca40e {
constexpr u32 kImport_CloseHandle = game::exe::var::imports::closeHandle;   // import
constexpr u32 kTable_Win32FileWriter = game::exe::var::rdata::rdata_CE4E04;   // table of functions
constexpr u32 kTable_Win32FileWriter_ = game::exe::var::rdata::rdata_CE4DFC;   // table of functions
constexpr u32 kText__0AG = game::exe::var::text::n0AG;   // "0AG"
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline s32 CloudEntity_Destruct(Word self) { return callVia<s32>(k3_00475990, game::exe::fn::ocean::BSP_CloudEntity_Destruct, self); }
inline Object_13* function_47AEC0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_13*>(k3_0047AEC0, game::exe::fn::other::fn_47AEC0, self, {a1, a2, a3, a4}); }
inline s32 NamedClassBase_Destroy(Word self) { return callVia<s32>(k3_00489E80, game::exe::fn::other::NamedClassBase_Destroy_00489E80, self); }
inline s32 ClassEntity37_SEntityInitBase(Word self) { return callVia<s32>(k3_0048DBD0, game::exe::fn::app::BSP_ClassEntity37_SEntityInitBase, self); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
}
}
