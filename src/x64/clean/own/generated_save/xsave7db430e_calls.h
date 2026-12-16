// xsave7db430e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave7db430e_types.h"

namespace game::xsave7db430e {
constexpr u32 kText_Om = 0xD06860;   // "Om"
constexpr u32 kText_RPM = 0xD06C4C;   // "RPM"
constexpr u32 kText_Turbo = 0xD06858;   // "Turbo"
constexpr u32 kText_animFrame = 0xD06B64;   // "animFrame"
constexpr u32 kText_baydoor = 0xD06B4C;   // "baydoor"
constexpr u32 kText_currentValue = 0xD06BCC;   // "currentValue"
constexpr u32 kText_curst = 0xD06B3C;   // "curst"
constexpr u32 kText_deadmeatSound = 0xD06C1C;   // "deadmeatSound"
constexpr u32 kText_engines = 0xD06BFC;   // "engines"
constexpr u32 kText_fallSound = 0xD06C04;   // "fallSound"
constexpr u32 kText_flying = 0xCF9364;   // "flying"
constexpr u32 kText_gears = 0xD06B5C;   // "gears"
constexpr u32 kText_pitch = 0xD059AC;   // "pitch"
constexpr u32 kText_rate = 0xD06BC4;   // "rate"
constexpr u32 kText_running = 0xD06C50;   // "running"
constexpr u32 kText_runningSound = 0xD06C2C;   // "runningSound"
constexpr u32 kText_startStopTimer = 0xD06C3C;   // "startStopTimer"
constexpr u32 kText_targetValue = 0xD06BB8;   // "targetValue"
constexpr u32 kText_targst = 0xD06B44;   // "targst"
constexpr u32 kText_timeOut = 0xD06BEC;   // "timeOut"
constexpr u32 kText_timer = 0xD06BE4;   // "timer"
constexpr u32 kText_value = 0xD06BF4;   // "value"
constexpr u32 kText_volume = 0xD06BDC;   // "volume"
constexpr u32 kText_windSound = 0xD06C10;   // "windSound"
constexpr u32 kText_wings = 0xD06B54;   // "wings"
namespace exe {
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD4FE0, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD5010, self, {a1, a2, a3}); }
inline s32 ArchiveReaderRef_Destroy(Word self) { return callVia<s32>(k3_00410630, 0x410630, self); }
inline s32 ArchiveWriterRef_Destroy(Word self) { return callVia<s32>(k3_004107B0, 0x4107B0, self); }
inline s32 PlaneFlightController_RefreshBodyFrame(Word self) { return callVia<s32>(k3_007D9C10, 0x7D9C10, self); }
inline s32 PlaneFlightController_BodyToWorldVelocity(Word self) { return callVia<s32>(k3_007D9C80, 0x7D9C80, self); }
inline s32 ActuatorChannel_LoadFromArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007DE880, 0x7DE880, self, {a1, a2, a3}); }
inline s32 ActuatorChannel_SaveToArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007DE900, 0x7DE900, self, {a1, a2, a3}); }
inline s32 ActuatorBlock_PushPartAnimFrame(Word self) { return call<s32>(0x7DE9A0, self); }
inline s32 PlaneLerpValue_LoadFromArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007E0740, 0x7E0740, self, {a1, a2, a3}); }
inline s32 PlaneLerpValue_SaveToArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007E07E0, 0x7E07E0, self, {a1, a2, a3}); }
inline s32 PlaneLerpPair_LoadFromArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007E08B0, 0x7E08B0, self, {a1, a2, a3}); }
inline s32 PlaneTimedFlag_LoadFromArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007E0A10, 0x7E0A10, self, {a1, a2, a3}); }
}
}
