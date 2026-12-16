// xscript441a20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript441a20e_types.h"

namespace game::xscript441a20e {
constexpr u32 kTable_LuaReader = 0xCE44FC;   // table of functions
constexpr u32 kTable_LuaReader_ = 0xCE374C;   // table of functions
constexpr u32 kText_device = 0xCE446C;   // "_device"
constexpr u32 kText_platform = 0xCE4460;   // "platform"
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline bool LuaObject_IsFunction(Word self) { return call<bool>(0xB66200, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, 0x415690, self, edx_, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_43F1C0(Word self) { return call<s32>(0x43F1C0, self); }
inline s32 function_43F640(Word self) { return call<s32>(0x43F640, self); }
inline s32 function_43F6A0(Word self) { return call<s32>(0x43F6A0, self); }
inline s32 STL_LuaObjectRange_Fill(Word a1, Word a2, Word a3) { return call<s32>(0x43FE70, 0, {a1, a2, a3}); }
inline s32 function_440230(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x440230, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_440550(Word a1, Word a2, Word a3) { return call<s32>(0x440550, 0, {a1, a2, a3}); }
inline s32 function_440CF0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00440CF0, 0x440CF0, self, {a1, a2, a3}); }
inline s32 STL_LuaObjectRange_Destroy(Word a1, Word a2) { return call<s32>(0x440D30, 0, {a1, a2}); }
inline s32 LuaObjectVector_Tidy(Word self) { return call<s32>(0x441210, self); }
inline s32 function_441260(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x441260, self, {a1, a2, a3}); }
inline s32 function_4413D0() { return callVia<s32>(k3_004413D0, 0x4413D0, 0); }
inline s32 function_441440() { return callVia<s32>(k3_00441440, 0x441440, 0); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline s32 function_448C10(Word self) { return call<s32>(0x448C10, self); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 ShakeChannel_ShiftAndRedrawKeys(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00454A50, 0x454A50, self, {a1, a2, a3}); }
inline Vec3* ShakeChannel_Evaluate(Word self, Word a1, Word a2) { return call<Vec3*>(0x454EF0, self, {a1, a2}); }
inline s32 MissionEntity_AttachLuaSelfWithResourceUsage(Word self) { return call<s32>(0x77E830, self); }
inline s32 MissionLuaHost_CallNamedForced(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887B30, 0x887B30, self, {a1, a2, a3, a4, a5}); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x887E50, self, {a1, a2, a3, a4, a5}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
}
}
