// xscript980e00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript980e00e_types.h"

namespace game::xscript980e00e {
constexpr u32 kTable_AiCommand = 0xD22990;   // table of functions
constexpr u32 kTable_AiCommand_ = 0xD229E0;   // table of functions
constexpr u32 kTable_AiCommand__ = 0xD22A60;   // table of functions
constexpr u32 kTable_AiCommand___ = 0xD22A38;   // table of functions
constexpr u32 kTable_AiCommand____ = 0xD22ABC;   // table of functions
constexpr u32 kText_commandType = 0xD22A88;   // "commandType"
constexpr u32 kText_target = 0xCFD964;   // "target"
constexpr u32 kText_targetPos = 0xD22C78;   // "targetPos"
inline Ref<u8>& g_E0E308 = global<Ref<u8>>(0xE0E308);
inline s32& g_E0E30C = global<s32>(0xE0E30C);
inline s32& g_E0E314 = global<s32>(0xE0E314);
inline s32& g_E0E318 = global<s32>(0xE0E318);
inline s32& g_E0E31C = global<s32>(0xE0E31C);
inline s32& g_E0E324 = global<s32>(0xE0E324);
inline s32& g_E0E328 = global<s32>(0xE0E328);
inline s32& g_E0E32C = global<s32>(0xE0E32C);
inline s32& g_E0E334 = global<s32>(0xE0E334);
inline s32& g_E0E33C = global<s32>(0xE0E33C);
namespace exe {
inline s32 AiGroup_FromLuaEntityArgument_placed(const void* arguments) { return callPlaced<s32>(0xA37250, {}, {}, arguments); }
inline AiCommand* AiCommand_CautiousMove_Construct(Word self, Word a1, Word a2) { return callVia<AiCommand*>(k3_00A102D0, 0xA102D0, self, {a1, a2}); }
inline AiCommand* AiCommand_RegroupingMove_Construct(Word self, Word a1, Word a2) { return callVia<AiCommand*>(k3_00A10370, 0xA10370, self, {a1, a2}); }
inline AiCommand* AiCommand_MoveToAttack_Construct(Word self, Word a1, Word a2) { return callVia<AiCommand*>(k3_00A10890, 0xA10890, self, {a1, a2}); }
inline AiCommand* AiCommand_CautiousAttack_Construct(Word self, Word a1, Word a2) { return callVia<AiCommand*>(k3_00A109B0, 0xA109B0, self, {a1, a2}); }
inline AiCommand* AiCommand_CloseAttack_Construct(Word self, Word a1, Word a2) { return callVia<AiCommand*>(k3_00A10AE0, 0xA10AE0, self, {a1, a2}); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline AiCommand* LuaObject_Destruct(Word self, Word eax_) { return callWith<AiCommand*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline AiCommand* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<AiCommand*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline AiCommand* NativeString_DestroyStorage(Word self) { return callVia<AiCommand*>(k3_0041DD20, 0x41DD20, self); }
inline AiCommand* NativeString_Assign(Word self, Word a1) { return callVia<AiCommand*>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline AiCommand* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<AiCommand*>(k3_00888760, 0x888760, self, edx_); }
inline Object_2* function_96D6F0(Word self, Word a1, Word a2) { return call<Object_2*>(0x96D6F0, self, {a1, a2}); }
inline Object_1* WarningManager_ChannelIndex(Word self, Word a1) { return call<Object_1*>(0x980150, self, {a1}); }
}
}
