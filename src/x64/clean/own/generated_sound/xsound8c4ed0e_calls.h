// xsound8c4ed0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound8c4ed0e_types.h"

namespace game::xsound8c4ed0e {
constexpr u32 kText_luaMW_MusicFade_failed = 0xD151FC;   // "luaMW_MusicFade failed:"
constexpr u32 kText_luaMW_Music_Control_Suspend_failed = 0xD14F8C;   // "luaMW_Music_Control_Suspend failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline s32& g_F88718 = global<s32>(0xF88718);
inline u8& g_F8871C = global<u8>(0xF8871C);
inline s32& g_F887B8 = global<s32>(0xF887B8);
inline u8& g_F887BC = global<u8>(0xF887BC);
inline Ref<StreamedDialogManager>& g_F8BBCC = global<Ref<StreamedDialogManager>>(0xF8BBCC);
namespace exe {
inline s32 StreamedDialogManager_SetChannelByte4E(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A77840, 0xA77840, self, {a1, a2}); }
inline s32 StreamedDialogManager_SetTargetLevel(Word self, Word a1) { return callVia<s32>(k3_00A77860, 0xA77860, self, {a1}); }
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
