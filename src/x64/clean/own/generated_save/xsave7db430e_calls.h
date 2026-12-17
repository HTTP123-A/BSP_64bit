// xsave7db430e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave7db430e_types.h"

namespace game::xsave7db430e {
constexpr u32 kText_Om = game::exe::var::text::Om;   // "Om"
constexpr u32 kText_RPM = game::exe::var::text::RPM;   // "RPM"
constexpr u32 kText_Turbo = game::exe::var::text::Turbo;   // "Turbo"
constexpr u32 kText_animFrame = game::exe::var::text::animFrame;   // "animFrame"
constexpr u32 kText_baydoor = game::exe::var::text::baydoor;   // "baydoor"
constexpr u32 kText_currentValue = game::exe::var::text::currentValue;   // "currentValue"
constexpr u32 kText_curst = game::exe::var::text::curst;   // "curst"
constexpr u32 kText_deadmeatSound = game::exe::var::text::deadmeatSound;   // "deadmeatSound"
constexpr u32 kText_engines = game::exe::var::text::engines;   // "engines"
constexpr u32 kText_fallSound = game::exe::var::text::fallSound;   // "fallSound"
constexpr u32 kText_flying = game::exe::var::text::flying;   // "flying"
constexpr u32 kText_gears = game::exe::var::text::gears;   // "gears"
constexpr u32 kText_pitch = game::exe::var::text::pitch;   // "pitch"
constexpr u32 kText_rate = game::exe::var::text::rate;   // "rate"
constexpr u32 kText_running = game::exe::var::text::running;   // "running"
constexpr u32 kText_runningSound = game::exe::var::text::runningSound;   // "runningSound"
constexpr u32 kText_startStopTimer = game::exe::var::text::startStopTimer;   // "startStopTimer"
constexpr u32 kText_targetValue = game::exe::var::text::targetValue;   // "targetValue"
constexpr u32 kText_targst = game::exe::var::text::targst;   // "targst"
constexpr u32 kText_timeOut = game::exe::var::text::timeOut;   // "timeOut"
constexpr u32 kText_timer = game::exe::var::text::timer;   // "timer"
constexpr u32 kText_value = game::exe::var::text::value;   // "value"
constexpr u32 kText_volume = game::exe::var::text::volume;   // "volume"
constexpr u32 kText_windSound = game::exe::var::text::windSound;   // "windSound"
constexpr u32 kText_wings = game::exe::var::text::wings;   // "wings"
namespace exe {
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD4FE0, game::exe::fn::files::BSP_ArchiveReaderRef_Open, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD5010, game::exe::fn::files::BSP_ArchiveWriterRef_Open, self, {a1, a2, a3}); }
inline s32 ArchiveReaderRef_Destroy(Word self) { return callVia<s32>(k3_00410630, game::exe::fn::files::BSP_ArchiveReaderRef_Destroy, self); }
inline s32 ArchiveWriterRef_Destroy(Word self) { return callVia<s32>(k3_004107B0, game::exe::fn::files::BSP_ArchiveWriterRef_Destroy, self); }
inline s32 PlaneFlightController_RefreshBodyFrame(Word self) { return callVia<s32>(k3_007D9C10, game::exe::fn::planes::refreshLocal, self); }
inline s32 PlaneFlightController_BodyToWorldVelocity(Word self) { return callVia<s32>(k3_007D9C80, game::exe::fn::planes::toWorldVelocity, self); }
inline s32 ActuatorChannel_LoadFromArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007DE880, game::exe::fn::models::BSP_ActuatorChannel_LoadFromArchive, self, {a1, a2, a3}); }
inline s32 ActuatorChannel_SaveToArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007DE900, game::exe::fn::models::BSP_ActuatorChannel_SaveToArchive, self, {a1, a2, a3}); }
inline s32 ActuatorBlock_PushPartAnimFrame(Word self) { return callVia<s32>(k3_007DE9A0, game::exe::fn::planes::movePartsOfModel, self); }
inline s32 PlaneLerpValue_LoadFromArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007E0740, game::exe::fn::planes::BSP_PlaneLerpValue_LoadFromArchive, self, {a1, a2, a3}); }
inline s32 PlaneLerpValue_SaveToArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007E07E0, game::exe::fn::planes::BSP_PlaneLerpValue_SaveToArchive, self, {a1, a2, a3}); }
inline s32 PlaneLerpPair_LoadFromArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007E08B0, game::exe::fn::planes::BSP_PlaneLerpPair_LoadFromArchive, self, {a1, a2, a3}); }
inline s32 PlaneTimedFlag_LoadFromArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007E0A10, game::exe::fn::planes::BSP_PlaneTimedFlag_LoadFromArchive, self, {a1, a2, a3}); }
}
}
