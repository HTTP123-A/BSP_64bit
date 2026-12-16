// xrender860be0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender860be0e_types.h"

namespace game::xrender860be0e {
constexpr u32 kTable_KillSubscription = 0xD1B674;   // table of functions
constexpr u32 kTable_KillSubscription_ = 0xD1AF88;   // table of functions
constexpr u32 kTable_SurrenderSubscription = 0xD1B6BC;   // table of functions
constexpr u32 kText_Zaszlok_tga = 0xCFD4FC;   // "Zaszlok.tga"
constexpr u32 kText_australia_tga = 0xD0A054;   // "australia.tga"
constexpr u32 kText_australianflag_tga = 0xD0A004;   // "australianflag.tga"
constexpr u32 kText_cBasic___ShoreH_DirtH_SimpleDist_SimpleF = 0xD0E608;   // "cBasic___ShoreH_DirtH_SimpleDist_SimpleFog"
constexpr u32 kText_cGround___slope_UV_maskUV = 0xD0E5C0;   // "cGround___slope_UV_maskUV"
constexpr u32 kText_cHnoise___Div_Max = 0xD0E5DC;   // "cHnoise___Div_Max"
constexpr u32 kText_cSnoise___Div_Max_UV = 0xD0E5F0;   // "cSnoise___Div_Max_UV"
constexpr u32 kText_cStaticShot_Size_OffsetX_OffsetY = 0xD0E634;   // "cStaticShot_Size_OffsetX_OffsetY"
constexpr u32 kText_cUWColor0 = 0xD0E5A4;   // "cUWColor0"
constexpr u32 kText_cUWColor1 = 0xD0E598;   // "cUWColor1"
constexpr u32 kText_cUW___slope_UV = 0xD0E5B0;   // "cUW___slope_UV"
constexpr u32 kText_callback = 0xCE49C0;   // "callback"
constexpr u32 kText_dutchflag_tga = 0xD0A018;   // "dutchflag.tga"
constexpr u32 kText_englishflag_tga = 0xD0A028;   // "englishflag.tga"
constexpr u32 kText_japanflag_tga = 0xD0A044;   // "japanflag.tga"
constexpr u32 kText_newzealandflag_tga = 0xD09FF0;   // "newzealandflag.tga"
constexpr u32 kText_party = 0xD14754;   // "party"
constexpr u32 kText_usaflag_tga = 0xD0A038;   // "usaflag.tga"
inline s32& g_F8D39C = global<s32>(0xF8D39C);
namespace exe {
inline s32 function_B0D0D0(Word self) { return callVia<s32>(k3_00B0D0D0, 0xB0D0D0, self); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AA0, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB18AC0, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloat3Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AE0, self, {a1, a2}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B00, self, {a1, a2}); }
inline s32 RenderCommandQueue_SubmitScene(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB1F4D0, self, {a1, a2, a3, a4, a5}); }
inline s32 MeshObject_GetCount58(Word self) { return call<s32>(0xB72B40, self); }
inline Object_6* MeshObject_GetElement(Word self, Word a1) { return call<Object_6*>(0xB732C0, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return call<s32>(0xB74310, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline s32 GeneratedModel_HasGeometry(Word self) { return call<s32>(0xB74650, self); }
inline Object_9* operator_new(Word a1) { return call<Object_9*>(0xBF55BE, 0, {a1}); }
inline s32 function_BF5993(Word self, Word a1) { return call<s32>(0xBF5993, self, {a1}); }
inline s32 function_BF59B4(Word self) { return call<s32>(0xBF59B4, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return call<RenderCommandQueue*>(0x4C11F0, self); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, 0x85F990, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 DebugDraw_ArcAroundAxis(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_00860AD0, 0x860AD0, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 Landscape_BindTerrainMaterialParams(Word self) { return call<s32>(0x881600, self); }
inline s32 IntPairVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_008D4750, 0x8D4750, self, {a1}); }
inline Object_19* function_96BA50() { return call<Object_19*>(0x96BA50, 0); }
inline s32 ArchiveWriter_SaveIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096E460, 0x96E460, self, edx_, {a1, a2}); }
inline s32 function_971910(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x971910, self, {a1, a2, a3, a4, a5}); }
inline s32 ArchiveReader_LoadIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x9722D0, self, edx_, {a1, a2}); }
}
}
