// xsharedc486c7e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedc486c7e_types.h"

namespace game::xsharedc486c7e {
constexpr u32 kFunction_CDEB70 = game::exe::fn::shared::fn_CDEB70;
constexpr u32 kFunction_CDF2C0 = game::exe::fn::shared::fn_CDF2C0;
constexpr u32 kFunction_CG_command_type_dtor = game::exe::fn::other::CG_command_type_dtor_00cdc6a0;
constexpr u32 kFunction_GameSettings_DestroyStatic = game::exe::fn::other::BSP_GameSettings_DestroyStatic;
constexpr u32 kFunction_GameSettings_ShutdownAntialias = game::exe::fn::app::BSP_GameSettings_ShutdownAntialias;
constexpr u32 kFunction_GameSettings_ShutdownResolutions = game::exe::fn::app::BSP_GameSettings_ShutdownResolutions;
constexpr u32 kFunction_PropertyRecordPool_AtExit = game::exe::fn::other::BSP_PropertyRecordPool_AtExit;
constexpr u32 kImport_InitializeCriticalSection = game::exe::var::scene::startLock;   // import
constexpr u32 kTable_CommandClass = game::exe::var::rdata::rdata_CFB3A4;   // table of functions
constexpr u32 kText_MAux = game::exe::var::text::MAux;   // "MAux"
inline s32& g_E08EF8 = global<s32>(game::exe::var::orders);
inline s32& g_E08EFC = global<s32>(game::exe::var::data::data_E08EFC);
inline s32& g_E19A68 = global<s32>(game::exe::var::data::data_E19A68);
inline u8& g_E19B51 = global<u8>(game::exe::var::data::data_E19B51);
inline s32& g_E19B64 = global<s32>(game::exe::var::data::data_E19B64);
inline s32& g_E19B68 = global<s32>(game::exe::var::data::data_E19B68);
inline Ref<TypeId>& g_E19B6C = global<Ref<TypeId>>(game::exe::var::data::data_E19B6C);
inline s32& g_E19B70 = global<s32>(game::exe::var::data::data_E19B70);
inline s32& g_F8769C = global<s32>(game::exe::var::data::data_F8769C);
inline s32& g_F876C4 = global<s32>(game::exe::var::data::data_F876C4);
inline s32& g_F876C8 = global<s32>(game::exe::var::data::data_F876C8);
inline s32& g_F876F8 = global<s32>(game::exe::var::data::data_F876F8);
inline s32& g_F876FC = global<s32>(game::exe::var::data::data_F876FC);
inline s32& g_F8772C = global<s32>(game::exe::var::data::data_F8772C);
inline s32& g_F87730 = global<s32>(game::exe::var::data::data_F87730);
inline s32& g_F87760 = global<s32>(game::exe::var::data::data_F87760);
inline s32& g_F87764 = global<s32>(game::exe::var::data::data_F87764);
inline s32& g_F87794 = global<s32>(game::exe::var::data::data_F87794);
inline s32& g_F87798 = global<s32>(game::exe::var::data::data_F87798);
inline s32& g_F877C8 = global<s32>(game::exe::var::data::data_F877C8);
inline s32& g_F877CC = global<s32>(game::exe::var::data::data_F877CC);
inline s32& g_F877FC = global<s32>(game::exe::var::data::data_F877FC);
inline s32& g_F87800 = global<s32>(game::exe::var::data::data_F87800);
inline s32& g_F87830 = global<s32>(game::exe::var::data::data_F87830);
inline s32& g_F87834 = global<s32>(game::exe::var::data::data_F87834);
inline s32& g_F87864 = global<s32>(game::exe::var::data::data_F87864);
inline s32& g_F87868 = global<s32>(game::exe::var::data::data_F87868);
inline s32& g_F87898 = global<s32>(game::exe::var::data::data_F87898);
inline s32& g_F8789C = global<s32>(game::exe::var::data::data_F8789C);
inline float& g_F878F0 = global<float>(game::exe::var::data::data_F878F0);
inline float& g_F878F4 = global<float>(game::exe::var::data::data_F878F4);
inline float& g_F878F8 = global<float>(game::exe::var::data::data_F878F8);
inline Ref<Object_9>& g_F89998 = global<Ref<Object_9>>(game::exe::var::data::data_F89998);
inline s32& g_F8999C = global<s32>(game::exe::var::data::data_F8999C);
inline s32& g_1090210 = global<s32>(game::exe::var::data::sceneResourceType);
inline Ref<TypeId>& g_1090214 = global<Ref<TypeId>>(game::exe::var::data::sceneResourceTypeHigh);
namespace exe {
inline s32 InitializeSceneResource(Word self) { return callVia<s32>(k3_00B869C0, game::exe::fn::files::BSP_InitializeSceneResource_00b869c0, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline float Math_AbsFloat(Word a1) { return callFloatVia(k3_00401170, game::exe::fn::other::BSP_Math_AbsFloat, 0, {a1}); }
inline s32 EnumNodePool_Construct14h(Word self) { return callVia<s32>(k3_00411050, game::exe::fn::scene::startNamePool, self); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline s32 CommandList_Append(Word self, Word a1) { return callVia<s32>(k3_006F7D40, game::exe::fn::other::BSP_CommandList_Append, self, {a1}); }
inline Object_7* TypeId_GetCounterSingleton(Word self) { return callVia<Object_7*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
inline s32 GameSettings_Construct(Word self) { return callVia<s32>(k3_008D7710, game::exe::fn::other::BSP_GameSettings_Construct, self); }
inline Object_9* function_8FDFD0() { return callVia<Object_9*>(k3_008FDFD0, game::exe::fn::other::fn_8FDFD0, 0); }
}
}
