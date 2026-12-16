// xscene8f3610e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f3610e_types.h"

namespace game::xscene8f3610e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_ScenePropertyBag = 0xD16504;   // table of functions
constexpr u32 kTable_ScenePropertyBag_ = 0xD162C4;   // table of functions
constexpr u32 kText__0gN = 0xCE89D4;   // "0gN"
inline s32& g_E1759C = global<s32>(0xE1759C);
inline Ref<Ref<Object_13>>& g_E175A0 = global<Ref<Ref<Object_13>>>(0xE175A0);
inline u32& g_E175AC = global<u32>(0xE175AC);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, 0x438E40, self); }
inline bool ScenePropertyBag_IteratorNext(Word self) { return call<bool>(0x47E480, self); }
inline s32 ScenePropertyBag_IteratorBegin(Word self) { return call<s32>(0x480690, self); }
inline s32 EnumSymbol_ReadWord(Word self, Word ebx_, Word a1) { return callWith<s32>(0x48E840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_3* SceneProperty_ConstructType11RawStorage(Word self, Word a1, Word a2, Word a3) { return call<Object_3*>(0x8EF460, self, {a1, a2, a3}); }
inline s32 ScenePropertyBag_Insert(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x8F33F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 ScenePropertyBag_AddFloatArrayProperty(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x8F3510, self, {a1, a2, a3, a4}); }
inline Object_3* SceneProperty_Clone(Word self) { return call<Object_3*>(0x8F4F60, self); }
}
}
