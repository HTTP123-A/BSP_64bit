// xphysics401c20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysics401c20e_types.h"

namespace game::xphysics401c20e {
constexpr u32 kImport_DeleteCriticalSection = 0xCE2214;   // import
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_InitializeCriticalSection = 0xCE220C;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_allocator_list_elem_Mit = 0xD7A0C0;   // table of functions
constexpr u32 kText__0 = 0xD7A1EC;   // "0~@"
inline s32& g_CE2210 = global<s32>(0xCE2210);
inline Ref<Object_9>& g_E188B4 = global<Ref<Object_9>>(0xE188B4);
inline s32& g_109ECF0 = global<s32>(0x109ECF0);
inline Ref<Object_10>& g_109ECF4 = global<Ref<Object_10>>(0x109ECF4);
inline Ref<Object_9>& g_109ECF8 = global<Ref<Object_9>>(0x109ECF8);
inline s32& g_109ED14 = global<s32>(0x109ED14);
inline Ref<Ref<Object_11>>& g_109ED18 = global<Ref<Ref<Object_11>>>(0x109ED18);
inline s32& g_109ED1C = global<s32>(0x109ED1C);
inline s32& g_109ED20 = global<s32>(0x109ED20);
inline s32& g_109ED24 = global<s32>(0x109ED24);
namespace exe {
inline Ref<Object_11>* operator_new(Word a1) { return call<Ref<Object_11>*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 DYN_TaskManager_Destroy(Word a1) { return call<s32>(0xC40FF0, 0, {a1}); }
inline s32 Dyn_CollisionSystem_IntersectPairRange(Word eax_, Word a1) { return callWith<s32>(0xC44090, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 Mit_PoolAllocator_532_128_PageConstruct(Word eax_, Word edi_) { return callWith<s32>(0x4085F0, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
}
}
