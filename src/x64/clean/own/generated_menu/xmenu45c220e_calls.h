// xmenu45c220e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu45c220e_types.h"

namespace game::xmenu45c220e {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kText_Action = game::exe::var::text::Action;   // "Action"
constexpr u32 kText_ActivateTime = game::exe::var::text::ActivateTime;   // "ActivateTime"
constexpr u32 kText_Alpha = game::exe::var::text::Alpha;   // "Alpha"
constexpr u32 kText_CameraPosition_01 = game::exe::var::text::CameraPosition_01;   // "CameraPosition 01"
constexpr u32 kText_Comment = game::exe::var::text::Comment;   // "Comment"
constexpr u32 kText_Enum = game::exe::var::text::Enum;   // "Enum"
constexpr u32 kText_InTangent = game::exe::var::text::InTangent;   // "InTangent"
constexpr u32 kText_Num1 = game::exe::var::text::Num1;   // "Num1"
constexpr u32 kText_Num2 = game::exe::var::text::Num2;   // "Num2"
constexpr u32 kText_Num3 = game::exe::var::text::Num3;   // "Num3"
constexpr u32 kText_OffsetX = game::exe::var::text::OffsetX;   // "OffsetX"
constexpr u32 kText_OffsetY = game::exe::var::text::OffsetY;   // "OffsetY"
constexpr u32 kText_OffsetZ = game::exe::var::text::OffsetZ;   // "OffsetZ"
constexpr u32 kText_OutTangent = game::exe::var::text::OutTangent;   // "OutTangent"
constexpr u32 kText_Point = game::exe::var::text::Point;   // "Point"
constexpr u32 kText_PointPos = game::exe::var::text::PointPos;   // "PointPos"
constexpr u32 kText_PointType = game::exe::var::text::PointType;   // "PointType"
constexpr u32 kText_ReferPath = game::exe::var::text::ReferPath;   // "ReferPath"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
inline Ref<Object_14>& g_E18554 = global<Ref<Object_14>>(game::exe::var::data::types);
inline s32& g_E18558 = global<s32>(game::exe::var::data::data_E18558);
inline Ref<Object_11>& g_E198C4 = global<Ref<Object_11>>(game::exe::var::view);
namespace exe {
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline u8 NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<u8>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline s32 MovieTrack_InsertActionSorted(Word self, Word a1) { return callVia<s32>(k3_0045A210, game::exe::fn::other::BSP_MovieTrack_InsertActionSorted, self, {a1}); }
inline s32 MovieEntityTrack_Construct(Word self) { return callVia<s32>(k3_0045B100, game::exe::fn::other::BSP_MovieEntityTrack_Construct, self); }
inline s32 MovieEntityTrack_Destroy(Word self) { return callVia<s32>(k3_0045B220, game::exe::fn::other::BSP_MovieEntityTrack_Destroy, self); }
inline s32 MovieSpline_AddPoint(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14) { return callVia<s32>(k3_0045B420, game::exe::fn::other::BSP_MovieSpline_AddPoint, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14}); }
inline s32 MovieCameraTrack_Construct(Word self) { return callVia<s32>(k3_0045BD00, game::exe::fn::camera::BSP_MovieCameraTrack_Construct, self); }
inline s32 MovieCameraTrack_Destroy(Word self) { return callVia<s32>(k3_0045BE40, game::exe::fn::camera::BSP_MovieCameraTrack_Destroy, self); }
inline s32 EngineMovie_UpdateTracks(Word self) { return callVia<s32>(k3_0045C560, game::exe::fn::planes::BSP_EngineMovie_UpdateTracks, self); }
inline Object_15* MovieAction_Create(Word a1, Word a2, Word a3, Word a4) { return callVia<Object_15*>(k3_0045DE50, game::exe::fn::other::BSP_MovieAction_Create, 0, {a1, a2, a3, a4}); }
inline s32 VoiceManager_BeginSoundFade(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B9760, game::exe::fn::sound::BSP_VoiceManager_BeginSoundFade, self, {a1, a2, a3}); }
inline CString* SceneTokenizer_PeekToken(Word self) { return callVia<CString*>(k3_008D8A70, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return callVia<bool>(k3_008D9930, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, self, {a1}); }
inline s32 SceneTokenizer_ReadToken(Word self) { return callVia<s32>(k3_008D9980, game::exe::fn::other::BSP_SceneTokenizer_ReadToken, self); }
inline Object_16* SceneTokenizer_ReadNonemptyString(Word self, Word a1) { return callVia<Object_16*>(k3_008D99F0, game::exe::fn::other::BSP_SceneTokenizer_ReadNonemptyString, self, {a1}); }
inline s32 SceneTokenizer_ReadInt(Word self, Word a1) { return callVia<s32>(k3_008D9AD0, game::exe::fn::other::BSP_SceneTokenizer_ReadInt, self, {a1}); }
inline float SceneTokenizer_ReadFloat(Word self, Word a1) { return callFloatVia(k3_008D9B40, game::exe::fn::other::BSP_SceneTokenizer_ReadFloat, self, {a1}); }
}
}
