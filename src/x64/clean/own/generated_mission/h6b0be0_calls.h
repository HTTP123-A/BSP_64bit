#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6b0be0_types.h"

namespace game::h6b0be0 {
constexpr u32 kText_done = 0xCF82EC;         // "_R_": the mark of a table that was decoded
namespace exe {
inline void DecodeTableByStringKey(const StringCall* call) { callPlaced(0x6B0020, {}, {}, call); }
inline void DecodeTableByNumberKey(const NumberCall* call) { callPlaced(0x6B0BE0, {}, {}, call); }
inline void DecodeSlotByStringKey(const StringCall* call) { callPlaced(0x6AEA00, {}, {}, call); }
inline void DecodeSlotByNumberKey(const NumberCall* call) { callPlaced(0x6AF120, {}, {}, call); }
inline void LuaObject_Construct(Word self) { callVia<u32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsNumber(Word self) { return call<bool>(0xB66050, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline u32 LuaObject_GetString(Word self) { return call<u32>(0xB662B0, self); }
inline bool LuaObject_IsUnbound(Word self, Word key) { return callVia<bool>(k3_00B66420, 0xB66420, self, {key}); }
inline void LuaObject_CopyConstruct(Word self, Word other) { call(0xB66FA0, self, {other}); }
inline void LuaObject_IterateFirst(Word self, Word key, Word value) { callVia<u32>(k3_00B67080, 0xB67080, self, {key, value}); }
inline void LuaObject_IterateNext(Word self, Word key, Word value) { call(0xB67190, self, {key, value}); }
inline void LuaObject_SetBoolean(Word self, Word name, Word value) { callVia<u32>(k3_00B673A0, 0xB673A0, self, {name, value}); }
inline void LuaObject_Destruct(Word self) { call(0xB67700, self); }
inline void LuaObject_GetByIndex(Word self, Word result, Word index) { call(0xB67720, self, {result, index}); }
inline LuaObject* LuaObject_GetByName(Word self, Word result, Word name) { return call<LuaObject*>(0xB67800, self, {result, name}); }
inline void free(Word block) { call(0xBF65AC, 0, {block}); }
inline void NativeString_Assign(Word self, Word text) { callVia<u32>(k3_0041E870, 0x41E870, self, {text}); }
inline void VectorFloat_PushBack(Word self, Word element) { callVia<u32>(k3_0045AFD0, 0x45AFD0, self, {element}); }
inline void VectorString_PushBack(Word self, Word element) { call(0x450540, self, {element}); }
}
}
