// xrender860be0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender860be0e_types.h"

namespace game::xrender860be0e {
constexpr u32 kTable_KillSubscription = game::exe::var::rdata::rdata_D1B674;   // table of functions
constexpr u32 kTable_KillSubscription_ = game::exe::var::rdata::subscriptionVtable;   // table of functions
constexpr u32 kTable_SurrenderSubscription = game::exe::var::rdata::rdata_D1B6BC;   // table of functions
constexpr u32 kText_Zaszlok_tga = game::exe::var::text::Zaszlok_tga;   // "Zaszlok.tga"
constexpr u32 kText_australia_tga = game::exe::var::text::australia_tga;   // "australia.tga"
constexpr u32 kText_australianflag_tga = game::exe::var::text::australianflag_tga;   // "australianflag.tga"
constexpr u32 kText_cBasic___ShoreH_DirtH_SimpleDist_SimpleF = game::exe::var::text::cBasic_ShoreH_DirtH_SimpleDist_SimpleFog;   // "cBasic___ShoreH_DirtH_SimpleDist_SimpleFog"
constexpr u32 kText_cGround___slope_UV_maskUV = game::exe::var::text::cGround_slope_UV_maskUV;   // "cGround___slope_UV_maskUV"
constexpr u32 kText_cHnoise___Div_Max = game::exe::var::text::cHnoise_Div_Max;   // "cHnoise___Div_Max"
constexpr u32 kText_cSnoise___Div_Max_UV = game::exe::var::text::cSnoise_Div_Max_UV;   // "cSnoise___Div_Max_UV"
constexpr u32 kText_cStaticShot_Size_OffsetX_OffsetY = game::exe::var::text::cStaticShot_Size_OffsetX_OffsetY;   // "cStaticShot_Size_OffsetX_OffsetY"
constexpr u32 kText_cUWColor0 = game::exe::var::text::cUWColor0;   // "cUWColor0"
constexpr u32 kText_cUWColor1 = game::exe::var::text::cUWColor1;   // "cUWColor1"
constexpr u32 kText_cUW___slope_UV = game::exe::var::text::cUW_slope_UV;   // "cUW___slope_UV"
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_dutchflag_tga = game::exe::var::text::dutchflag_tga;   // "dutchflag.tga"
constexpr u32 kText_englishflag_tga = game::exe::var::text::englishflag_tga;   // "englishflag.tga"
constexpr u32 kText_japanflag_tga = game::exe::var::text::japanflag_tga;   // "japanflag.tga"
constexpr u32 kText_newzealandflag_tga = game::exe::var::text::newzealandflag_tga;   // "newzealandflag.tga"
constexpr u32 kText_party = game::exe::var::text::party;   // "party"
constexpr u32 kText_usaflag_tga = game::exe::var::text::usaflag_tga;   // "usaflag.tga"
inline s32& g_F8D39C = global<s32>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 function_B0D0D0(Word self) { return callVia<s32>(k3_00B0D0D0, game::exe::fn::other::fn_B0D0D0, self); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18AA0, game::exe::fn::effects::colourOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B18AC0, game::exe::fn::render::floats4, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloat3Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18AE0, game::exe::fn::effects::vectorOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B00, game::exe::fn::material::registerFloat2Parameter, self, {a1, a2}); }
inline s32 RenderCommandQueue_SubmitScene(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B1F4D0, game::exe::fn::render::submitScene, self, {a1, a2, a3, a4, a5}); }
inline s32 MeshObject_GetCount58(Word self) { return callVia<s32>(k3_00B72B40, game::exe::fn::menu::elements, self); }
inline Object_6* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_6*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return callVia<s32>(k3_00B74310, game::exe::fn::render::modelType, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 GeneratedModel_HasGeometry(Word self) { return callVia<s32>(k3_00B74650, game::exe::fn::menu::hasGeometry, self); }
inline Object_9* operator_new(Word a1) { return call<Object_9*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 function_BF5993(Word self, Word a1) { return call<s32>(game::exe::fn::other::fn_BF5993, self, {a1}); }
inline s32 function_BF59B4(Word self) { return call<s32>(game::exe::fn::other::fn_BF59B4, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return callVia<RenderCommandQueue*>(k3_004C11F0, game::exe::fn::render::commandQueue, self); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, game::exe::fn::render::BSP_DebugDraw_LineRgbaFloats, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 DebugDraw_ArcAroundAxis(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_00860AD0, game::exe::fn::render::BSP_DebugDraw_ArcAroundAxis, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 Landscape_BindTerrainMaterialParams(Word self) { return callVia<s32>(k3_00881600, game::exe::fn::render::BSP_Landscape_BindTerrainMaterialParams, self); }
inline s32 IntPairVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_008D4750, game::exe::fn::other::BSP_IntPairVector_Reserve, self, {a1}); }
inline Object_19* function_96BA50() { return callVia<Object_19*>(k3_0096BA50, game::exe::fn::other::fn_96BA50, 0); }
inline s32 ArchiveWriter_SaveIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096E460, game::exe::fn::files::BSP_ArchiveWriter_SaveIntSet, self, edx_, {a1, a2}); }
inline s32 function_971910(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00971910, game::exe::fn::other::fn_971910, self, {a1, a2, a3, a4, a5}); }
inline s32 ArchiveReader_LoadIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009722D0, game::exe::fn::saved::loadNumbers, self, edx_, {a1, a2}); }
}
}
