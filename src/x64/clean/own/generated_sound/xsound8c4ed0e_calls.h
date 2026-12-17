// xsound8c4ed0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound8c4ed0e_types.h"

namespace game::xsound8c4ed0e {
constexpr u32 kText_luaMW_MusicFade_failed = game::exe::var::text::luaMW_MusicFade_failed;   // "luaMW_MusicFade failed:"
constexpr u32 kText_luaMW_Music_Control_Suspend_failed = game::exe::var::text::luaMW_Music_Control_Suspend_failed;   // "luaMW_Music_Control_Suspend failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline s32& g_F88718 = global<s32>(game::exe::var::data::data_F88718);
inline u8& g_F8871C = global<u8>(game::exe::var::data::data_F8871C);
inline s32& g_F887B8 = global<s32>(game::exe::var::data::data_F887B8);
inline u8& g_F887BC = global<u8>(game::exe::var::data::data_F887BC);
inline Ref<StreamedDialogManager>& g_F8BBCC = global<Ref<StreamedDialogManager>>(game::exe::var::mission::dialogs);
namespace exe {
inline s32 StreamedDialogManager_SetChannelByte4E(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A77840, game::exe::fn::files::BSP_StreamedDialogManager_SetChannelByte4E, self, {a1, a2}); }
inline s32 StreamedDialogManager_SetTargetLevel(Word self, Word a1) { return callVia<s32>(k3_00A77860, game::exe::fn::ai::BSP_StreamedDialogManager_SetTargetLevel, self, {a1}); }
inline bool LuaObject_GetBoolean(Word self) { return callVia<bool>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_ResultCount(Word self) { return callVia<s32>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
