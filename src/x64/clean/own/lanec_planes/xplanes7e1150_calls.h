// xplanes7e1150_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes7e1150_types.h"

namespace game::xplanes7e1150 {
constexpr u32 kFunction_CDDE70 = 0xCDDE70;
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kText_PilotBotSettings = 0xD089E4;   // "PilotBotSettings"
constexpr u32 kText_d = 0xCE3A34;   // "%d"
constexpr u32 kText_dist_2f = 0xD08B44;   // "dist %.2f"
constexpr u32 kText_enablealtrnd = 0xD08958;   // "enablealtrnd"
constexpr u32 kText_from = 0xD08B70;   // " from "
constexpr u32 kText_maxattackalt = 0xD089D4;   // "maxattackalt"
constexpr u32 kText_maxreleasealt = 0xD089B4;   // "maxreleasealt"
constexpr u32 kText_maxtravelalt = 0xD089C4;   // "maxtravelalt"
constexpr u32 kText_newattackalt = 0xD08988;   // "newattackalt"
constexpr u32 kText_newreleasealt = 0xD08978;   // "newreleasealt"
constexpr u32 kText_newtravelalt = 0xD08998;   // "newtravelalt"
constexpr u32 kText_newtravelspd = 0xD08968;   // "newtravelspd"
constexpr u32 kText_pos_x_0f_y_0f_z_0f = 0xD08B50;   // " pos x%.0f y%.0f z%.0f"
constexpr u32 kText_travelspeed = 0xD089A8;   // "travelspeed"
constexpr u32 kText_unit = 0xD08B68;   // " unit "
constexpr u32 kText_x = 0xD08B40;   // "x|"
constexpr u32 kText_x_ = 0xD08B7C;   // " #"
constexpr u32 kText_x__ = 0xD08B78;   // " ("
constexpr u32 kText_x___ = 0xCF3A84;   // " x "
inline String& g_F87448 = global<String>(0xF87448);
inline u8& g_F87450 = global<u8>(0xF87450);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
template <class... A> s32 FormatToBuffer32(A... a) { return callVia<s32>(k3_00467310, 0x467310, 0, {Word(a)...}); }
inline s32 STL_String_AppendSubstr(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4C90D0, self, {a1, a2, a3}); }
inline s32 std__operator(Word a1, Word a2, Word a3) { return call<s32>(0x4D0860, 0, {a1, a2, a3}); }
template <class... A> s32 FormatString64(A... a) { return call<s32>(0x4E60E0, 0, {Word(a)...}); }
inline Object_32* CommandTarget_ResolveObject(Word self) { return callVia<Object_32*>(k3_00521EA0, 0x521EA0, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline Vec3* TargetDescriptor_ResolvePosition(Word self, Word a1) { return call<Vec3*>(0x6F7DD0, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
inline s32 STL_String_AppendPtrCount(Word self, Word a1, Word a2) { return call<s32>(0x7B7CC0, self, {a1, a2}); }
inline LegacySboString* BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return call<LegacySboString*>(0x7B7E70, 0, {a1, a2, a3}); }
inline s32 WeaponController_FirstSlotOrdnance(Word self) { return call<s32>(0x7C3F60, self); }
inline Object_2* function_7E1D30(Word self, Word edx_, Word a1) { return callRegisters<Object_2*>(0x7E1D30, self, edx_, {a1}); }
inline Object_2* ObserverSet_Remove(Word self, Word a1) { return call<Object_2*>(0x7E29A0, self, {a1}); }
inline LegacySboString* DebugString_AppendLabel(Word a1, Word a2, Word a3) { return call<LegacySboString*>(0x7F3D40, 0, {a1, a2, a3}); }
inline DebugString* DebugString_FromInt(Word self, Word edx_) { return callRegisters<DebugString*>(0x7F3DF0, self, edx_); }
inline s32 GameEntity_PlaceInWorld(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00928860, 0x928860, self, {a1, a2, a3}); }
}
}
