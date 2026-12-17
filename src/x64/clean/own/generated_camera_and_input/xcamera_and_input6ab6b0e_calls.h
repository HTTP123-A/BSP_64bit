// xcamera_and_input6ab6b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input6ab6b0e_types.h"

namespace game::xcamera_and_input6ab6b0e {
constexpr u32 kTable_CameraModifier = game::exe::var::rdata::rdata_D04414;   // table of functions
constexpr u32 kTable_InputSettings = game::exe::var::rdata::rdata_CF81CC;   // table of functions
constexpr u32 kTable_LuaReader = game::exe::vtable::LuaReader;   // table of functions
constexpr u32 kTable_LuaReader_ = game::exe::var::rdata::rdata_CE374C;   // table of functions
constexpr u32 kTable_OrbitInputModifier = game::exe::var::rdata::rdata_D04448;   // table of functions
constexpr u32 kText_ControlPresets = game::exe::var::text::ControlPresets;   // "ControlPresets"
constexpr u32 kText_DefaultPreset = game::exe::var::text::DefaultPreset;   // "DefaultPreset"
inline float& g_F889B4 = global<float>(game::exe::var::settings::debugCameraValue);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B68100, game::exe::fn::units::valueAtString, self, {a1, a2}); }
inline s32 Camera_SetFieldOfView(Word self, Word a1) { return callVia<s32>(k3_00B6FBB0, game::exe::fn::camera::setValue1C4, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 LuaObjectVector_Tidy(Word self) { return callVia<s32>(k3_00441210, game::exe::fn::script::BSP_LuaObjectVector_Tidy, self); }
inline Object_8* STL_inst() { return callVia<Object_8*>(k3_0069D1F0, game::exe::fn::other::STL_inst_0069d1f0, 0); }
inline Object_9* STL_Tree_BuyHeadNode() { return callVia<Object_9*>(k3_0069D240, game::exe::fn::other::STL_Tree_BuyHeadNode_0069d240, 0); }
inline Object_10* STL_Tree_BuyHeadNode_69D290() { return callVia<Object_10*>(k3_0069D290, game::exe::fn::other::STL_Tree_BuyHeadNode_0069d290, 0); }
inline Object_11* STL_Tree_BuyHeadNode_69D320() { return callVia<Object_11*>(k3_0069D320, game::exe::fn::other::STL_Tree_BuyHeadNode_0069d320, 0); }
inline s32 InputSettings_LoadDataTables(Word self) { return callVia<s32>(k3_006A7BE0, game::exe::fn::camera::BSP_InputSettings_LoadDataTables, self); }
inline s32 InputSettings_ReadKeyboardArchive(Word self, Word a1) { return callVia<s32>(k3_006ABA50, game::exe::fn::mission::readKeyboard, self, {a1}); }
inline Object_25* function_7AD070(Word self, Word a1) { return callVia<Object_25*>(k3_007AD070, game::exe::fn::camera_and_input::fn_7AD070, self, {a1}); }
}
}
