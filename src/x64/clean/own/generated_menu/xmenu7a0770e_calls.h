// xmenu7a0770e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu7a0770e_types.h"

namespace game::xmenu7a0770e {
constexpr u32 kText_camera = 0xD04EC8;   // "camera"
constexpr u32 kText_cameraandtarget = 0xD04F50;   // "cameraandtarget"
constexpr u32 kText_postype = 0xD04ED0;   // "postype"
constexpr u32 kText_target = 0xCFD964;   // "target"
inline Ref<u8>* const table_E0B074 = &global<Ref<u8>>(0xE0B074);
inline Ref<Object_20>& g_E188A8 = global<Ref<Object_20>>(0xE188A8);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_16>& g_F89A54 = global<Ref<Object_16>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_15>& g_F89AA8 = global<Ref<Object_15>>(0xF89AA8);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline u8 LuaObject_IsString(Word self) { return call<u8>(0xB660A0, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline u8 NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<u8>(k3_00425850, 0x425850, self, {a1}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_ReadNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004294F0, 0x4294F0, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_31* function_4C8B80(Word self, Word a1, Word a2) { return callVia<Object_31*>(k3_004C8B80, 0x4C8B80, self, {a1, a2}); }
inline Object_7* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return call<Object_7*>(0x4CE6F0, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return call<s32>(0x4CE780, self, {a1}); }
inline Object_30* RenderAliasList_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<Object_30*>(k3_004D0990, 0x4D0990, self, {a1, a2, a3}); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return call<s32*>(0x5070C0, self, {a1}); }
inline s32 function_5FE8B0(Word self, Word a1) { return callVia<s32>(k3_005FE8B0, 0x5FE8B0, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 Session_BroadcastMovCamNewAddPosition(Word self, Word a1) { return callVia<s32>(k3_0076D6D0, 0x76D6D0, self, {a1}); }
inline Object_17* OrbitInputModifier_Construct(Word self) { return callVia<Object_17*>(k3_0078E790, 0x78E790, self); }
inline Object_7* function_796980(Word a1, Word a2, Word a3) { return call<Object_7*>(0x796980, 0, {a1, a2, a3}); }
inline s32 MovieCameraTrack_PairKeyframe(Word self, Word a1) { return callVia<s32>(k3_00798080, 0x798080, self, {a1}); }
inline MovieCameraKeyframe* MovieCameraKeyframe_Construct(Word self) { return callVia<MovieCameraKeyframe*>(k3_00799B00, 0x799B00, self); }
inline s32 MovieKeyframe_SetModifier(Word self, Word a1) { return callVia<s32>(k3_00799DE0, 0x799DE0, self, {a1}); }
inline s32 function_79DFC0(Word self, Word a1) { return call<s32>(0x79DFC0, self, {a1}); }
inline Object_17* GoAroundModifier_Construct(Word self) { return callVia<Object_17*>(k3_007A0650, 0x7A0650, self); }
inline Object_17* GameCameraModifier_Construct(Word self, Word a1) { return call<Object_17*>(0x7A06D0, self, {a1}); }
inline s32 MovieCameraTrack_Append(Word self, Word a1) { return callVia<s32>(k3_007A0770, 0x7A0770, self, {a1}); }
inline s32 MovieCameraKeyframe_ParseLua(Word self, Word a1, Word a2) { return call<s32>(0x7A0EB0, self, {a1, a2}); }
inline s32 HudMovieCamera_InsertKeyframe(Word self, Word a1) { return callVia<s32>(k3_007A2CD0, 0x7A2CD0, self, {a1}); }
inline s32 HudMovieCamera_AddPosition(Word self, Word ebx_, Word a1) { return callWith<s32>(0x7A42C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Entity_InheritRaceAndActivateThunk(Word self) { return callVia<s32>(k3_009277E0, 0x9277E0, self); }
}
}
