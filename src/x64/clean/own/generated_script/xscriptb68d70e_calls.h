// xscriptb68d70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscriptb68d70e_types.h"

namespace game::xscriptb68d70e {

namespace exe {
inline s32 function_A675A0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A675A0, game::exe::fn::other::fn_A675A0, self, edx_); }
inline s32 LuaStateOwner_ReleaseTrackedObject(Word self, Word esi_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::script::BSP_LuaStateOwner_ReleaseTrackedObject, {{&Cpu::ecx, self}, {&Cpu::esi, esi_}}, {a1, a2, a3}); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B68100, game::exe::fn::units::valueAtString, self, {a1, a2}); }
inline s32 function_B68130(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B68130, game::exe::fn::script::fn_B68130, self, edx_); }
inline s32 function_B68220(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00B68220, game::exe::fn::script::fn_B68220, self, edx_, {a1, a2, a3}); }
inline s32 function_B69380(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B69380, game::exe::fn::script::fn_B69380, self, edx_, {a1}); }
inline s32 function_B69420(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00B69420, game::exe::fn::script::fn_B69420, self, edx_, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline LuaObject* function_BF8417(Word a1) { return callVia<LuaObject*>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline s32 strcspn(Word a1, Word a2) { return callVia<s32>(k3_00BF9A50, game::exe::fn::other::strcspn, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
}
}
