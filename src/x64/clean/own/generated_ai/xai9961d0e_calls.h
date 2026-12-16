// xai9961d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9961d0e_types.h"

namespace game::xai9961d0e {
constexpr u32 kTable_BotCondition = 0xD05840;   // table of functions
constexpr u32 kTable_BotConditionTurnTo = 0xD1EA40;   // table of functions
constexpr u32 kText_angle = 0xD1EA98;   // "angle"
constexpr u32 kText_decorated = 0xD1EA1C;   // "decorated"
constexpr u32 kText_heading = 0xCFE758;   // "heading"
constexpr u32 kText_pos = 0xCF8FA4;   // "pos"
constexpr u32 kText_simpletimed = 0xD1EA10;   // "simpletimed"
constexpr u32 kText_timeLeft = 0xCE7318;   // "timeLeft"
constexpr u32 kText_timed = 0xD1EA28;   // "timed"
constexpr u32 kText_turnAway = 0xD1EA7C;   // "turnAway"
constexpr u32 kText_turnToHdg = 0xD1EA68;   // "turnToHdg"
constexpr u32 kText_type = 0xCE4AD0;   // "type"
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 BotCondition_CreateFromArchive(Word self) { return callVia<s32>(k3_009968D0, 0x9968D0, self); }
inline s32 BotTargetCondition_Save(Word self, Word a1) { return callVia<s32>(k3_00996CA0, 0x996CA0, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 ArchiveReaderRef_Destroy(Word self) { return callVia<s32>(k3_00410630, 0x410630, self); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloat(0x419260, self); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 BotCondition_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_007B5C70, 0x7B5C70, self, {a1}); }
}
}
