// xnetwork783150e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork783150e_types.h"

namespace game::xnetwork783150e {
constexpr u32 kImport_DeleteCriticalSection = game::exe::var::scene::endLock;   // import
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kText_Cx = game::exe::var::text::Cx;   // " Cx"
constexpr u32 kText_P1x = game::exe::var::text::P1x;   // "P1x"
constexpr u32 kText_p9x = game::exe::var::text::p9x;   // "p9x"
inline s32& g_CE2210 = global<s32>(game::exe::var::imports::leaveCriticalSection);
inline Ref<Object_24>& g_E188A8 = global<Ref<Object_24>>(game::exe::var::theGame);
inline u16& g_F871B0 = global<u16>(game::exe::var::data::data_F871B0);
inline float& g_F876A8 = global<float>(game::exe::var::clockA8);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
inline Ref<Object_28>& g_1090AB0 = global<Ref<Object_28>>(game::exe::var::timer);
namespace exe {
inline Object_14* CriticalSection_Create() { return callVia<Object_14*>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline Vec3* operator_new(Word a1) { return call<Vec3*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 BitCursor_Rewind(Word self, Word a1) { return callVia<s32>(k3_00428B80, game::exe::fn::other::BSP_BitCursor_Rewind, self, {a1}); }
inline s32 BitCursor_CopyAbsoluteMsbSlice(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00428EC0, game::exe::fn::other::BSP_BitCursor_CopyAbsoluteMsbSlice, self, {a1, a2, a3}); }
inline s32 BitCursor_WriteSignedWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429030, game::exe::fn::other::BSP_BitCursor_WriteSignedWordBits, self, {a1, a2}); }
inline s32 BitCursor_AppendMsbPackedBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429540, game::exe::fn::other::BSP_BitCursor_AppendMsbPackedBits, self, {a1, a2}); }
inline s32 SessionTargetHistory_Initialize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00782F40, game::exe::fn::ai::BSP_SessionTargetHistory_Initialize, self, {a1, a2}); }
inline s32 SessionTransportBuffers_Construct(Word self) { return callVia<s32>(k3_00783080, game::exe::fn::network::BSP_SessionTransportBuffers_Construct, self); }
inline s32 SessionTargetHistory_AppendSigned(Word self, Word a1) { return callVia<s32>(k3_007831E0, game::exe::fn::ai::BSP_SessionTargetHistory_AppendSigned, self, {a1}); }
inline s32 SessionTargetHistory_Reset(Word self, Word a1) { return callVia<s32>(k3_00783230, game::exe::fn::ai::BSP_SessionTargetHistory_Reset, self, {a1}); }
inline s32 SessionTransport_SerializeMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_00783C80, game::exe::fn::network::BSP_SessionTransport_SerializeMessage, self, {a1, a2}); }
inline s32 function_786CA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00786CA0, game::exe::fn::network::fn_786CA0, 0, {a1, a2, a3}); }
}
}
