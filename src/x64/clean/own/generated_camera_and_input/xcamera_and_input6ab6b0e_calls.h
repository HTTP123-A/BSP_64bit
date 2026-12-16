// xcamera_and_input6ab6b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input6ab6b0e_types.h"

namespace game::xcamera_and_input6ab6b0e {
constexpr u32 kTable_CameraModifier = 0xD04414;   // table of functions
constexpr u32 kTable_InputSettings = 0xCF81CC;   // table of functions
constexpr u32 kTable_LuaReader = 0xCE44FC;   // table of functions
constexpr u32 kTable_LuaReader_ = 0xCE374C;   // table of functions
constexpr u32 kTable_OrbitInputModifier = 0xD04448;   // table of functions
constexpr u32 kText_ControlPresets = 0xCEE820;   // "ControlPresets"
constexpr u32 kText_DefaultPreset = 0xCF81E0;   // "DefaultPreset"
inline float& g_F889B4 = global<float>(0xF889B4);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return call<s32>(0xB68100, self, {a1, a2}); }
inline s32 Camera_SetFieldOfView(Word self, Word a1) { return call<s32>(0xB6FBB0, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 LuaObjectVector_Tidy(Word self) { return call<s32>(0x441210, self); }
inline Object_8* STL_inst() { return call<Object_8*>(0x69D1F0, 0); }
inline Object_9* STL_Tree_BuyHeadNode() { return call<Object_9*>(0x69D240, 0); }
inline Object_10* STL_Tree_BuyHeadNode_69D290() { return call<Object_10*>(0x69D290, 0); }
inline Object_11* STL_Tree_BuyHeadNode_69D320() { return call<Object_11*>(0x69D320, 0); }
inline s32 InputSettings_LoadDataTables(Word self) { return call<s32>(0x6A7BE0, self); }
inline s32 InputSettings_ReadKeyboardArchive(Word self, Word a1) { return call<s32>(0x6ABA50, self, {a1}); }
inline Object_25* function_7AD070(Word self, Word a1) { return call<Object_25*>(0x7AD070, self, {a1}); }
}
}
