// xai9d4e30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9d4e30e_types.h"

namespace game::xai9d4e30e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D034DC;   // table of functions
constexpr u32 kTable_ShipAiObserverMember = game::exe::var::rdata::rdata_D21510;   // table of functions
constexpr u32 kTable_ShipAiPathNode = game::exe::var::rdata::rdata_D214F8;   // table of functions
constexpr u32 kTable_ShipAiPathNode_ = game::exe::vtable::ShipAiPathNode;   // table of functions
constexpr u32 kText_SubAttackDistMultiplier = game::exe::var::text::SubAttackDistMultiplier;   // "SubAttackDistMultiplier"
constexpr u32 kText_TorpedoObservation = game::exe::var::text::TorpedoObservation;   // "TorpedoObservation"
constexpr u32 kText_TorpedoObservationSubAddon = game::exe::var::text::TorpedoObservationSubAddon;   // "TorpedoObservationSubAddon"
constexpr u32 kText_TorpedoPredict = game::exe::var::text::TorpedoPredict;   // "TorpedoPredict"
constexpr u32 kText_TorpedoPredictReferenceLength = game::exe::var::text::TorpedoPredictReferenceLength;   // "TorpedoPredictReferenceLength"
constexpr u32 kText_TorpedoSpdErr = game::exe::var::text::TorpedoSpdErr;   // "TorpedoSpdErr"
inline float& g_F8A68C = global<float>(game::exe::var::data::data_F8A68C);
inline float& g_F8A690 = global<float>(game::exe::var::data::data_F8A690);
inline float& g_F8A694 = global<float>(game::exe::var::data::data_F8A694);
inline float& g_F8A698 = global<float>(game::exe::var::data::data_F8A698);
inline u8& g_F8A69C = global<u8>(game::exe::var::data::data_F8A69C);
inline float& g_F8A6A0 = global<float>(game::exe::var::data::data_F8A6A0);
inline float& g_F8A6A4 = global<float>(game::exe::var::data::data_F8A6A4);
inline float& g_F8A6A8 = global<float>(game::exe::var::data::data_F8A6A8);
inline float& g_F8A6AC = global<float>(game::exe::var::data::data_F8A6AC);
inline u32& g_F8A6B0 = global<u32>(game::exe::var::data::data_F8A6B0);
inline float& g_F8A6B4 = global<float>(game::exe::var::data::data_F8A6B4);
inline float& g_F8A6B8 = global<float>(game::exe::var::data::data_F8A6B8);
inline float& g_F8A6BC = global<float>(game::exe::var::data::data_F8A6BC);
inline float& g_F8A6C0 = global<float>(game::exe::var::data::data_F8A6C0);
inline u8& g_F8A6C4 = global<u8>(game::exe::var::data::data_F8A6C4);
namespace exe {
inline s32 BotTaskTorpedo_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009D3050, game::exe::fn::weapons::BSP_BotTaskTorpedo_Construct, self, {a1, a2}); }
inline s32 ShipAiPathNode_ObserverDestructBody(Word self) { return callVia<s32>(k3_009D5EB0, game::exe::fn::ships::BSP_ShipAiPathNode_ObserverDestructBody, self); }
inline s32 ShipAiDebug_DrawPathTree(Word self) { return callVia<s32>(k3_009D98C0, game::exe::fn::render::BSP_ShipAiDebug_DrawPathTree, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, game::exe::fn::render::BSP_DebugDraw_LineRgbaFloats, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 DebugDraw_LineRgbaFloatsOneColour(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0085FB30, game::exe::fn::render::BSP_DebugDraw_LineRgbaFloatsOneColour, self, edx_, {a1, a2, a3, a4}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00860BE0, game::exe::fn::render::BSP_DebugDraw_WireSphereMarker, self, edx_, {a1, a2, a3}); }
}
}
