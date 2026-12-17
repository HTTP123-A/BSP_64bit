// xweapons6ea240_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6ea240_types.h"

namespace game::xweapons6ea240 {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_FOGALPHA_2f = game::exe::var::text::FOGALPHA_2f;   // "FOGALPHA:%.2f"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_19>& g_E188A8 = global<Ref<Object_19>>(game::exe::var::theGame);
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline Object_14* Geometry_GetVertexStream(Word self, Word a1) { return callVia<Object_14*>(k3_00B73260, game::exe::fn::effects::vertexStream, self, {a1}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<Geometry*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline GameSettings* GameSettings_GetSingleton(Word self) { return callVia<GameSettings*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
template <class... A> s32 DiagnosticPrintf(A... a) { return callVia<s32>(k3_004C7070, game::exe::fn::other::BSP_DiagnosticPrintf, 0, {Word(a)...}); }
inline FogCloudRecord* FogCloudRecord_Assign(Word self, Word a1) { return call<FogCloudRecord*>(game::exe::fn::render::BSP_FogCloudRecord_Assign, self, {a1}); }
inline s32 FogCloudModel_Create(Word a1, Word a2) { return callVia<s32>(k3_006F1440, game::exe::fn::render::BSP_FogCloudModel_Create, 0, {a1, a2}); }
inline s32 function_6F1B90(Word self, Word a1, Word a2) { return callVia<s32>(k3_006F1B90, game::exe::fn::other::fn_6F1B90, self, {a1, a2}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
inline s32 UnitVehicleBase_Destruct(Word self) { return callVia<s32>(k3_0081F3A0, game::exe::fn::unitLife::destructShip, self); }
inline float GameSettings_WeaponHitAccuracy(Word self, Word a1, Word a2, Word a3) { return callFloatVia(k3_008386F0, game::exe::fn::weapons::BSP_GameSettings_WeaponHitAccuracy, self, {a1, a2, a3}); }
}
}
