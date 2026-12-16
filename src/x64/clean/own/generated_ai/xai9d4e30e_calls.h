// xai9d4e30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9d4e30e_types.h"

namespace game::xai9d4e30e {
constexpr u32 kTable_SessionMessage = 0xD034DC;   // table of functions
constexpr u32 kTable_ShipAiObserverMember = 0xD21510;   // table of functions
constexpr u32 kTable_ShipAiPathNode = 0xD214F8;   // table of functions
constexpr u32 kTable_ShipAiPathNode_ = 0xD214F4;   // table of functions
constexpr u32 kText_SubAttackDistMultiplier = 0xD214DC;   // "SubAttackDistMultiplier"
constexpr u32 kText_TorpedoObservation = 0xD214B8;   // "TorpedoObservation"
constexpr u32 kText_TorpedoObservationSubAddon = 0xD2149C;   // "TorpedoObservationSubAddon"
constexpr u32 kText_TorpedoPredict = 0xD214CC;   // "TorpedoPredict"
constexpr u32 kText_TorpedoPredictReferenceLength = 0xD2146C;   // "TorpedoPredictReferenceLength"
constexpr u32 kText_TorpedoSpdErr = 0xD2148C;   // "TorpedoSpdErr"
inline float& g_F8A68C = global<float>(0xF8A68C);
inline float& g_F8A690 = global<float>(0xF8A690);
inline float& g_F8A694 = global<float>(0xF8A694);
inline float& g_F8A698 = global<float>(0xF8A698);
inline u8& g_F8A69C = global<u8>(0xF8A69C);
inline float& g_F8A6A0 = global<float>(0xF8A6A0);
inline float& g_F8A6A4 = global<float>(0xF8A6A4);
inline float& g_F8A6A8 = global<float>(0xF8A6A8);
inline float& g_F8A6AC = global<float>(0xF8A6AC);
inline u32& g_F8A6B0 = global<u32>(0xF8A6B0);
inline float& g_F8A6B4 = global<float>(0xF8A6B4);
inline float& g_F8A6B8 = global<float>(0xF8A6B8);
inline float& g_F8A6BC = global<float>(0xF8A6BC);
inline float& g_F8A6C0 = global<float>(0xF8A6C0);
inline u8& g_F8A6C4 = global<u8>(0xF8A6C4);
namespace exe {
inline s32 BotTaskTorpedo_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009D3050, 0x9D3050, self, {a1, a2}); }
inline s32 ShipAiPathNode_ObserverDestructBody(Word self) { return callVia<s32>(k3_009D5EB0, 0x9D5EB0, self); }
inline s32 ShipAiDebug_DrawPathTree(Word self) { return callVia<s32>(k3_009D98C0, 0x9D98C0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, 0x85F990, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 DebugDraw_LineRgbaFloatsOneColour(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0085FB30, 0x85FB30, self, edx_, {a1, a2, a3, a4}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x860BE0, self, edx_, {a1, a2, a3}); }
}
}
