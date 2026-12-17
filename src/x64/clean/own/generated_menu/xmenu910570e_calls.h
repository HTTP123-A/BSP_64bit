// xmenu910570e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu910570e_types.h"

namespace game::xmenu910570e {
constexpr u32 kText_Counter_RUA_MU = game::exe::var::text::Counter_RUA_MU;   // "Counter_RUA_MU"
constexpr u32 kText_GA_SL = game::exe::var::text::GA_SL;   // "GA_SL"
constexpr u32 kText_RUA_MU = game::exe::var::text::RUA_MU;   // "RUA_MU"
inline s32* const table_E0CF24 = &global<s32>(game::exe::var::data::data_E0CF24);
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
inline s32& g_E19900 = global<s32>(game::exe::var::mission::awards);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 GlobalConfig_GetSingleton(Word self) { return callVia<s32>(k3_00432650, game::exe::fn::score::settings, self); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline Object_20* function_4C8B80(Word self, Word a1, Word a2) { return callVia<Object_20*>(k3_004C8B80, game::exe::fn::shared::fn_4C8B80, self, {a1, a2}); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return callVia<s32*>(k3_005070C0, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, self, {a1}); }
inline Object_18* AwardTable_FindRecord(Word self, Word a1) { return callVia<Object_18*>(k3_0050FC30, game::exe::fn::mission::findAward, self, {a1}); }
inline Object_7* function_582840() { return callVia<Object_7*>(k3_00582840, game::exe::fn::other::fn_582840, 0); }
inline s32 STL_MissionFloatTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0058AE10, game::exe::fn::script::STL_MissionFloatTree_EraseRange_0058ae10, self, {a1, a2, a3, a4, a5}); }
inline s32 function_58D540(Word self, Word a1) { return callVia<s32>(k3_0058D540, game::exe::fn::other::fn_58D540, self, {a1}); }
inline float* function_90E740(Word self, Word a1) { return callVia<float*>(k3_0090E740, game::exe::fn::score::ofKind, self, {a1}); }
inline s32 MissionScoring_GrantAward(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0090EDE0, game::exe::fn::mission::grantAward, self, {a1, a2, a3, a4}); }
inline Object_8* function_9116A0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_8*>(k3_009116A0, game::exe::fn::other::fn_9116A0, self, {a1, a2, a3, a4}); }
inline u32 function_9119E0(Word self, Word a1) { return callVia<u32>(k3_009119E0, game::exe::fn::menu::fn_9119E0, self, {a1}); }
inline s32 function_947FD0(Word self, Word a1) { return callVia<s32>(k3_00947FD0, game::exe::fn::other::fn_947FD0, self, {a1}); }
inline s32 spawn_manager_send_spawn_request(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_0094C830, game::exe::fn::other::spawn_manager_send_spawn_request_0094c830, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 scene_text_writer_write_indent(Word self) { return callVia<s32>(k3_0094FDC0, game::exe::fn::hud::scene_text_writer_write_indent_0094fdc0, self); }
}
}
