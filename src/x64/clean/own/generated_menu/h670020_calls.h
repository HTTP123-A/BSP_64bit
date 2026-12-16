#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h670020_types.h"

namespace game::h670020 {
constexpr u32 kText_InferiorFailure = 0xCF0B74;   // "InferiorFailure"
inline Ref<Object_31>& g_E188A8 = global<Ref<Object_31>>(0xE188A8);
namespace exe {
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return call<s32>(0xAA7D00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 GuiIcon_AddState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AB64C0, 0xAB64C0, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiWidget_SetQuadFloats(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xABE6E0, self, {a1, a2, a3, a4}); }
inline u32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<u32>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, 0x4BCB80, self, {a1, a2}); }
inline s32 function_4E79F0() { return call<s32>(0x4E79F0, 0); }
inline s32 function_4E8150(Word self) { return call<s32>(0x4E8150, self); }
inline s32 function_5A0B80(Word self) { return call<s32>(0x5A0B80, self); }
inline s32 function_5AAAF0(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, 0x5AAAF0, self, {a1}); }
inline Object_20* STL_IntMap_Find(Word self, Word a1, Word a2) { return call<Object_20*>(0x614060, self, {a1, a2}); }
inline s32* STL_Map_Subscript(Word self, Word a1) { return call<s32*>(0x6171B0, self, {a1}); }
inline s32 function_654650(Word self) { return call<s32>(0x654650, self); }
inline s32 HudSupportManagerScreen_WorldToMap(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00658580, 0x658580, self, {a1, a2, a3, a4}); }
inline s32 HudSupportManager_SyncCursorIterators(Word self) { return call<s32>(0x65A2B0, self); }
inline s32 HudSupportManagerScreen_UpdateSlotStrip(Word self) { return call<s32>(0x65A550, self); }
inline s32 function_664AF0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x664AF0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 HudSupportManagerScreen_RefreshSiteIcons(Word self) { return call<s32>(0x66FB00, self); }
inline float UnitInstance_GetHealth(Word self) { return callFloat(0x923BE0, self); }
}
}
