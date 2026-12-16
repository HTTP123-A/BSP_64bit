// xnetwork419930_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork419930_types.h"

namespace game::xnetwork419930 {
constexpr u32 kTable_UnitMessage = 0xD034C8;   // table of functions
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_3>& g_F89A54 = global<Ref<Object_3>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_2>& g_F89AA8 = global<Ref<Object_2>>(0xF89AA8);
namespace exe {
inline Object_27* function_9F5860(Word self) { return call<Object_27*>(0x9F5860, self); }
inline bool AutoTarget_OwnerCanEngageKind(Word a1, Word a2) { return callVia<bool>(k3_009F59F0, 0x9F59F0, 0, {a1, a2}); }
inline s32 function_A32930(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xA32930, self, edx_, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline s32 function_43F640(Word self) { return call<s32>(0x43F640, self); }
inline s32 function_4413D0() { return callVia<s32>(k3_004413D0, 0x4413D0, 0); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x44ADA0, self, edx_, {a1, a2, a3, a4}); }
inline Object_39* STL_ParticipantPairList_AllocateNode(Word a1, Word a2, Word a3) { return call<Object_39*>(0x4C3700, 0, {a1, a2, a3}); }
inline s32 STL_ParticipantPairList_GrowCountChecked(Word self, Word a1) { return call<s32>(0x4CE990, self, {a1}); }
inline s32 STL_ParticipantPairList_InsertCopiesBefore(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4D0D50, self, {a1, a2, a3, a4}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557BC0, self, {a1}); }
inline s32 function_5735B0(Word self, Word a1) { return call<s32>(0x5735B0, self, {a1}); }
inline bool Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<bool>(k3_0071C4F0, 0x71C4F0, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline bool Unit_CommandBlocksAutoAction(Word self, Word a1) { return call<bool>(0x811F50, self, {a1}); }
}
}
