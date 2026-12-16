// xmenu798080e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu798080e_types.h"

namespace game::xmenu798080e {
constexpr u32 kTable_HudMovieCamera = 0xD04750;   // table of functions
constexpr u32 kTable_HudMovieCamera_ = 0xD04738;   // table of functions
constexpr u32 kTable_HudMovieCamera__ = 0xD04730;   // table of functions
constexpr u32 kTable_HudMovieCamera___ = 0xD04718;   // table of functions
constexpr u32 kTable_MovieCameraKeyframe = 0xD046E0;   // table of functions
constexpr u32 kTable_MovieCameraTrack = 0xD04714;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = 0xCE75CC;   // table of functions
constexpr u32 kText_at = 0xD046D4;   // "at"
constexpr u32 kText_moviecamera_log = 0xD046C4;   // "moviecamera.log"
constexpr u32 kText_x = 0xD046B8;   // "********\n"
inline u8& g_F871BA = global<u8>(0xF871BA);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 RandomThreads_Seed(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BD2FD0, 0xBD2FD0, self, edx_); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF8081(Word a1) { return call<s32>(0xBF8081, 0, {a1}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(0xBF838E, 0, {a1, a2}); }
inline s32 function_BFB08B(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBFB08B, 0, {a1, a2, a3, a4}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline Object_21* GameTuning_GetSingleton(Word self) { return call<Object_21*>(0x42E740, self); }
inline s32 CameraMover_ConstructBase(Word self) { return call<s32>(0x432750, self); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, 0x4B7EF0, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 function_7967E0() { return call<s32>(0x7967E0, 0); }
inline s32 function_796800(Word self) { return call<s32>(0x796800, self); }
inline s32 MovieCameraTrack_FirstActiveKeyEntity(Word self) { return callVia<s32>(k3_00797D20, 0x797D20, self); }
inline s32 MovieCameraTrack_ForwardToKeyModifiers(Word self, Word a1) { return callVia<s32>(k3_00797E40, 0x797E40, self, {a1}); }
inline s32 MovieCameraTrack_TickActiveKeys(Word self, Word a1) { return callVia<s32>(k3_00797ED0, 0x797ED0, self, {a1}); }
inline s32 MovieCameraTrack_GetKeyTimeSpan(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x797F50, self, {a1, a2, a3}); }
}
}
