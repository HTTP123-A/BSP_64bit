// xai9009d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9009d0e_types.h"

namespace game::xai9009d0e {
constexpr u32 kTable_LuaBinding = 0xD035B8;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(0xE188A8);
inline Ref<Object_1>& g_F89998 = global<Ref<Object_1>>(0xF89998);
inline s32& g_F8999C = global<s32>(0xF8999C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline Object_21* function_C31DC0(Word self) { return callVia<Object_21*>(k3_00C31DC0, 0xC31DC0, self); }
inline s32 function_C48020(Word self, Word edi_, Word a1) { return callWith<s32>(0xC48020, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_1* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_1*>(k3_00411700, 0x411700, self, {a1}); }
inline s32 construct_borrowed_cstring_key(Word self, Word a1) { return callVia<s32>(k3_00438F80, 0x438F80, self, {a1}); }
inline s32 destroy_cstring_key(Word self) { return callVia<s32>(k3_00439000, 0x439000, self); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, 0x521EA0, self); }
inline s32 GunBot_SetFireTarget(Word self, Word a1) { return callVia<s32>(k3_006DF170, 0x6DF170, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, 0x76A9F0, self, {a1, a2}); }
inline Object_1* function_8FC4D0(Word self) { return call<Object_1*>(0x8FC4D0, self); }
inline Object_1* function_8FC4F0(Word self) { return call<Object_1*>(0x8FC4F0, self); }
inline s32 function_8FDE80(Word self, Word a1) { return call<s32>(0x8FDE80, self, {a1}); }
inline s32 function_8FDED0(Word self, Word a1) { return call<s32>(0x8FDED0, self, {a1}); }
inline s32 function_8FE0B0(Word self) { return call<s32>(0x8FE0B0, self); }
inline s32 function_9009D0(Word self, Word a1) { return callVia<s32>(k3_009009D0, 0x9009D0, self, {a1}); }
inline s32 STL_robot_registry_find(Word self, Word a1, Word a2) { return call<s32>(0x900A30, self, {a1, a2}); }
inline s32 torpedo_bot_target_size(Word self) { return call<s32>(0x903420, self); }
inline s32 MissionScoreRecord_EvaluateBadgeCounters(Word self) { return call<s32>(0x911E80, self); }
inline s32 MissionScoreRecord_EvaluateAchievementCounters(Word self) { return call<s32>(0x912A60, self); }
inline s32 MissionScoreRecord_RecomputeCategoryTotals(Word self) { return call<s32>(0x914390, self); }
}
}
