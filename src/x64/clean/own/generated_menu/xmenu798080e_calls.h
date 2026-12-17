// xmenu798080e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu798080e_types.h"

namespace game::xmenu798080e {
constexpr u32 kTable_HudMovieCamera = game::exe::var::rdata::rdata_D04750;   // table of functions
constexpr u32 kTable_HudMovieCamera_ = game::exe::var::rdata::rdata_D04738;   // table of functions
constexpr u32 kTable_HudMovieCamera__ = game::exe::var::rdata::rdata_D04730;   // table of functions
constexpr u32 kTable_HudMovieCamera___ = game::exe::var::rdata::rdata_D04718;   // table of functions
constexpr u32 kTable_MovieCameraKeyframe = game::exe::var::rdata::rdata_D046E0;   // table of functions
constexpr u32 kTable_MovieCameraTrack = game::exe::var::rdata::rdata_D04714;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = game::exe::vtable::EntityWatcherB;   // table of functions
constexpr u32 kText_at = game::exe::var::text::at;   // "at"
constexpr u32 kText_moviecamera_log = game::exe::var::text::moviecamera_log;   // "moviecamera.log"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D046B8;   // "********\n"
inline u8& g_F871BA = global<u8>(game::exe::var::data::data_F871BA);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 RandomThreads_Seed(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BD2FD0, game::exe::fn::other::BSP_RandomThreads_Seed, self, edx_); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF8081(Word a1) { return call<s32>(game::exe::fn::mission::closeFile, 0, {a1}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(game::exe::fn::mission::openFile, 0, {a1, a2}); }
inline s32 function_BFB08B(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::mission::writeToFile, 0, {a1, a2, a3, a4}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline Object_21* GameTuning_GetSingleton(Word self) { return callVia<Object_21*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 CameraMover_ConstructBase(Word self) { return callVia<s32>(k3_00432750, game::exe::fn::camera::BSP_CameraMover_ConstructBase, self); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, game::exe::fn::mission::endLink, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 function_7967E0() { return callVia<s32>(k3_007967E0, game::exe::fn::other::fn_7967E0, 0); }
inline s32 function_796800(Word self) { return callVia<s32>(k3_00796800, game::exe::fn::other::fn_796800, self); }
inline s32 MovieCameraTrack_FirstActiveKeyEntity(Word self) { return callVia<s32>(k3_00797D20, game::exe::fn::camera::MovieCameraTrack_FirstActiveKeyEntity, self); }
inline s32 MovieCameraTrack_ForwardToKeyModifiers(Word self, Word a1) { return callVia<s32>(k3_00797E40, game::exe::fn::camera::MovieCameraTrack_ForwardToKeyModifiers, self, {a1}); }
inline s32 MovieCameraTrack_TickActiveKeys(Word self, Word a1) { return callVia<s32>(k3_00797ED0, game::exe::fn::camera::MovieCameraTrack_TickActiveKeys, self, {a1}); }
inline s32 MovieCameraTrack_GetKeyTimeSpan(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00797F50, game::exe::fn::camera::MovieCameraTrack_GetKeyTimeSpan, self, {a1, a2, a3}); }
}
}
