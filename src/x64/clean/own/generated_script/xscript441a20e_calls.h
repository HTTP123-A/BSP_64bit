// xscript441a20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript441a20e_types.h"

namespace game::xscript441a20e {
constexpr u32 kTable_LuaReader = game::exe::vtable::LuaReader;   // table of functions
constexpr u32 kTable_LuaReader_ = game::exe::var::rdata::rdata_CE374C;   // table of functions
constexpr u32 kText_device = game::exe::var::text::device;   // "_device"
constexpr u32 kText_platform = game::exe::var::text::platform_CE4460;   // "platform"
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline bool LuaObject_IsFunction(Word self) { return callVia<bool>(k3_00B66200, game::exe::fn::script::BSP_LuaObject_IsFunction, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, game::exe::fn::other::BSP_Math_ClampInPlace, self, edx_, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_43F1C0(Word self) { return callVia<s32>(k3_0043F1C0, game::exe::fn::other::fn_43F1C0, self); }
inline s32 function_43F640(Word self) { return callVia<s32>(k3_0043F640, game::exe::fn::other::fn_43F640, self); }
inline s32 function_43F6A0(Word self) { return callVia<s32>(k3_0043F6A0, game::exe::fn::other::fn_43F6A0, self); }
inline s32 STL_LuaObjectRange_Fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0043FE70, game::exe::fn::script::STL_LuaObjectRange_Fill_0043FE70, 0, {a1, a2, a3}); }
inline s32 function_440230(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00440230, game::exe::fn::other::fn_440230, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_440550(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00440550, game::exe::fn::other::fn_440550, 0, {a1, a2, a3}); }
inline s32 function_440CF0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00440CF0, game::exe::fn::script::fn_440CF0, self, {a1, a2, a3}); }
inline s32 STL_LuaObjectRange_Destroy(Word a1, Word a2) { return callVia<s32>(k3_00440D30, game::exe::fn::script::STL_LuaObjectRange_Destroy_00440D30, 0, {a1, a2}); }
inline s32 LuaObjectVector_Tidy(Word self) { return callVia<s32>(k3_00441210, game::exe::fn::script::BSP_LuaObjectVector_Tidy, self); }
inline s32 function_441260(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00441260, game::exe::fn::other::fn_441260, self, {a1, a2, a3}); }
inline s32 function_4413D0() { return callVia<s32>(k3_004413D0, game::exe::fn::script::fn_4413D0, 0); }
inline s32 function_441440() { return callVia<s32>(k3_00441440, game::exe::fn::menu::fn_441440, 0); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline s32 function_448C10(Word self) { return callVia<s32>(k3_00448C10, game::exe::fn::other::fn_448C10, self); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 ShakeChannel_ShiftAndRedrawKeys(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00454A50, game::exe::fn::render::BSP_ShakeChannel_ShiftAndRedrawKeys, self, {a1, a2, a3}); }
inline Vec3* ShakeChannel_Evaluate(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_00454EF0, game::exe::fn::script::BSP_ShakeChannel_Evaluate, self, {a1, a2}); }
inline s32 MissionEntity_AttachLuaSelfWithResourceUsage(Word self) { return callVia<s32>(k3_0077E830, game::exe::fn::script::BSP_MissionEntity_AttachLuaSelfWithResourceUsage, self); }
inline s32 MissionLuaHost_CallNamedForced(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887B30, game::exe::fn::script::BSP_MissionLuaHost_CallNamedForced, self, {a1, a2, a3, a4, a5}); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
}
}
