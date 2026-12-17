// xships745a80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships745a80e_types.h"

namespace game::xships745a80e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CFF37C;   // table of functions
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, game::exe::fn::random::bits, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 LandFort_Destruct(Word self) { return callVia<s32>(k3_00745AA0, game::exe::fn::other::BSP_LandFort_Destruct, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Ref<Object_7>* PointEffect_Create(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<Ref<Object_7>*>(k3_008689C0, game::exe::fn::planes::effectOnPart, self, edx_, {a1, a2, a3, a4, a5}); }
}
}
