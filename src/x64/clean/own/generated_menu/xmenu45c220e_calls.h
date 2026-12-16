// xmenu45c220e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu45c220e_types.h"

namespace game::xmenu45c220e {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kText_Action = 0xCE4E6C;   // "Action"
constexpr u32 kText_ActivateTime = 0xCE4E5C;   // "ActivateTime"
constexpr u32 kText_Alpha = 0xCE4E8C;   // "Alpha"
constexpr u32 kText_CameraPosition_01 = 0xCE4DA4;   // "CameraPosition 01"
constexpr u32 kText_Comment = 0xCE4E54;   // "Comment"
constexpr u32 kText_Enum = 0xCE4E40;   // "Enum"
constexpr u32 kText_InTangent = 0xCE4E80;   // "InTangent"
constexpr u32 kText_Num1 = 0xCE4E38;   // "Num1"
constexpr u32 kText_Num2 = 0xCE4E30;   // "Num2"
constexpr u32 kText_Num3 = 0xCE4E28;   // "Num3"
constexpr u32 kText_OffsetX = 0xCE4E20;   // "OffsetX"
constexpr u32 kText_OffsetY = 0xCE4E18;   // "OffsetY"
constexpr u32 kText_OffsetZ = 0xCE4E10;   // "OffsetZ"
constexpr u32 kText_OutTangent = 0xCE4E74;   // "OutTangent"
constexpr u32 kText_Point = 0xCE4EAC;   // "Point"
constexpr u32 kText_PointPos = 0xCE4E94;   // "PointPos"
constexpr u32 kText_PointType = 0xCE4EA0;   // "PointType"
constexpr u32 kText_ReferPath = 0xCE4E48;   // "ReferPath"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
inline Ref<Object_14>& g_E18554 = global<Ref<Object_14>>(0xE18554);
inline s32& g_E18558 = global<s32>(0xE18558);
inline Ref<Object_11>& g_E198C4 = global<Ref<Object_11>>(0xE198C4);
namespace exe {
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline u8 NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<u8>(k3_00435C40, 0x435C40, self, {a1}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline s32 MovieTrack_InsertActionSorted(Word self, Word a1) { return callVia<s32>(k3_0045A210, 0x45A210, self, {a1}); }
inline s32 MovieEntityTrack_Construct(Word self) { return callVia<s32>(k3_0045B100, 0x45B100, self); }
inline s32 MovieEntityTrack_Destroy(Word self) { return callVia<s32>(k3_0045B220, 0x45B220, self); }
inline s32 MovieSpline_AddPoint(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14) { return call<s32>(0x45B420, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14}); }
inline s32 MovieCameraTrack_Construct(Word self) { return callVia<s32>(k3_0045BD00, 0x45BD00, self); }
inline s32 MovieCameraTrack_Destroy(Word self) { return call<s32>(0x45BE40, self); }
inline s32 EngineMovie_UpdateTracks(Word self) { return callVia<s32>(k3_0045C560, 0x45C560, self); }
inline Object_15* MovieAction_Create(Word a1, Word a2, Word a3, Word a4) { return call<Object_15*>(0x45DE50, 0, {a1, a2, a3, a4}); }
inline s32 VoiceManager_BeginSoundFade(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B9760, 0x5B9760, self, {a1, a2, a3}); }
inline CString* SceneTokenizer_PeekToken(Word self) { return call<CString*>(0x8D8A70, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return call<bool>(0x8D9930, self, {a1}); }
inline s32 SceneTokenizer_ReadToken(Word self) { return call<s32>(0x8D9980, self); }
inline Object_16* SceneTokenizer_ReadNonemptyString(Word self, Word a1) { return call<Object_16*>(0x8D99F0, self, {a1}); }
inline s32 SceneTokenizer_ReadInt(Word self, Word a1) { return call<s32>(0x8D9AD0, self, {a1}); }
inline float SceneTokenizer_ReadFloat(Word self, Word a1) { return callFloat(0x8D9B40, self, {a1}); }
}
}
