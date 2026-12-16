// xscript889940e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript889940e_types.h"

namespace game::xscript889940e {
constexpr u32 kTable_SessionMessage = 0xD03360;   // table of functions
constexpr u32 kText_ID = 0xCE59B4;   // "ID"
constexpr u32 kText_Ptr = 0xCFAD08;   // "Ptr"
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline Object_5* LuaObject_ToUserdata(Word self) { return call<Object_5*>(0xB662D0, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline Object_5* LuaObject_Destruct(Word self, Word eax_) { return callWith<Object_5*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 LuaObject_GetByLiteral(Word self, Word a1, Word a2) { return call<s32>(0xB67910, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, 0x438E40, self); }
inline s32 TMPL_PtrArray_Reserve(Word self, Word a1) { return call<s32>(0x529760, self, {a1}); }
inline s32 MissionLuaVariant_AdvancePair(Word self) { return call<s32>(0x6EDA20, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline Object_5* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<Object_5*>(k3_00888760, 0x888760, self, edx_); }
inline Object_5* ObjectHandle_FromLuaTable(Word self) { return callVia<Object_5*>(k3_00888AA0, 0x888AA0, self); }
inline s32 EntityList_PushBackEntity(Word self, Word a1) { return call<s32>(0x88A240, self, {a1}); }
inline s32 variant_map_walk(Word self) { return callVia<s32>(k3_0088B120, 0x88B120, self); }
inline s32 variant_walk(Word self) { return callVia<s32>(k3_0088B190, 0x88B190, self); }
}
}
