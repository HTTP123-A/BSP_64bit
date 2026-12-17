// xscript980e00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript980e00e_types.h"

namespace game::xscript980e00e {
constexpr u32 kTable_AiCommand = game::exe::vtable::NonControl;   // table of functions
constexpr u32 kTable_AiCommand_ = game::exe::vtable::AiIdle;   // table of functions
constexpr u32 kTable_AiCommand__ = game::exe::vtable::AiRetreat;   // table of functions
constexpr u32 kTable_AiCommand___ = game::exe::vtable::DefendPosition;   // table of functions
constexpr u32 kTable_AiCommand____ = game::exe::vtable::MoveTo;   // table of functions
constexpr u32 kText_commandType = game::exe::var::text::commandType;   // "commandType"
constexpr u32 kText_target = game::exe::var::text::target;   // "target"
constexpr u32 kText_targetPos = game::exe::var::text::targetPos;   // "targetPos"
inline Ref<u8>& g_E0E308 = global<Ref<u8>>(game::exe::var::ai::commandNameValue);
inline s32& g_E0E30C = global<s32>(game::exe::var::data::data_E0E30C);
inline s32& g_E0E314 = global<s32>(game::exe::var::data::data_E0E314);
inline s32& g_E0E318 = global<s32>(game::exe::var::data::data_E0E318);
inline s32& g_E0E31C = global<s32>(game::exe::var::data::data_E0E31C);
inline s32& g_E0E324 = global<s32>(game::exe::var::data::data_E0E324);
inline s32& g_E0E328 = global<s32>(game::exe::var::data::data_E0E328);
inline s32& g_E0E32C = global<s32>(game::exe::var::data::data_E0E32C);
inline s32& g_E0E334 = global<s32>(game::exe::var::data::data_E0E334);
inline s32& g_E0E33C = global<s32>(game::exe::var::data::data_E0E33C);
namespace exe {
inline s32 AiGroup_FromLuaEntityArgument_placed(const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_AiGroup_FromLuaEntityArgument, {}, {}, arguments); }
inline AiCommand* AiCommand_CautiousMove_Construct(Word self, Word a1, Word a2) { return callVia<AiCommand*>(k3_00A102D0, game::exe::fn::other::BSP_AiCommand_CautiousMove_Construct, self, {a1, a2}); }
inline AiCommand* AiCommand_RegroupingMove_Construct(Word self, Word a1, Word a2) { return callVia<AiCommand*>(k3_00A10370, game::exe::fn::other::BSP_AiCommand_RegroupingMove_Construct, self, {a1, a2}); }
inline AiCommand* AiCommand_MoveToAttack_Construct(Word self, Word a1, Word a2) { return callVia<AiCommand*>(k3_00A10890, game::exe::fn::ai::BSP_AiCommand_MoveToAttack_Construct, self, {a1, a2}); }
inline AiCommand* AiCommand_CautiousAttack_Construct(Word self, Word a1, Word a2) { return callVia<AiCommand*>(k3_00A109B0, game::exe::fn::ai::BSP_AiCommand_CautiousAttack_Construct, self, {a1, a2}); }
inline AiCommand* AiCommand_CloseAttack_Construct(Word self, Word a1, Word a2) { return callVia<AiCommand*>(k3_00A10AE0, game::exe::fn::ai::BSP_AiCommand_CloseAttack_Construct, self, {a1, a2}); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline AiCommand* LuaObject_Destruct(Word self, Word eax_) { return callWith<AiCommand*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline AiCommand* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<AiCommand*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline AiCommand* NativeString_DestroyStorage(Word self) { return callVia<AiCommand*>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline AiCommand* NativeString_Assign(Word self, Word a1) { return callVia<AiCommand*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline AiCommand* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<AiCommand*>(k3_00888760, game::exe::fn::script::BSP_LuaObject_ReadVector3, self, edx_); }
inline Object_2* function_96D6F0(Word self, Word a1, Word a2) { return callVia<Object_2*>(k3_0096D6F0, game::exe::fn::mission::fn_96D6F0, self, {a1, a2}); }
inline Object_1* WarningManager_ChannelIndex(Word self, Word a1) { return callVia<Object_1*>(k3_00980150, game::exe::fn::mission::listenersOf, self, {a1}); }
}
}
