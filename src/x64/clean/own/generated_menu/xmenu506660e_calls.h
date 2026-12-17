// xmenu506660e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu506660e_types.h"

namespace game::xmenu506660e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = game::exe::fn::app::BSP_NativeStringHeader_InitializeEmpty;
constexpr u32 kFunction_NativeString_DestroyStorage = game::exe::fn::other::BSP_NativeString_DestroyStorage;
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_BriefingScreen_ = game::exe::vtable::WidgetListener;   // table of functions
constexpr u32 kTable_TacticalLibraryScreen = game::exe::var::rdata::tacticalLibraryScreenVtableCEB9B4;   // table of functions
constexpr u32 kTable_TacticalLibraryScreen_ = game::exe::var::rdata::librarySceneVtable;   // table of functions
constexpr u32 kTable_TacticalLibraryScreen__ = game::exe::var::rdata::tacticalLibraryScreenVtableCEB99C;   // table of functions
constexpr u32 kTable_TacticalLibraryScreen___ = game::exe::var::rdata::tacticalLibraryScreenVtableCEB97C;   // table of functions
constexpr u32 kText_ColourRemap_tga = game::exe::var::text::ColourRemap_tga;   // "ColourRemap.tga"
constexpr u32 kText_MenuItem_Text = game::exe::var::text::MenuItem_Text;   // "MenuItem_Text"
constexpr u32 kText_white_tga = game::exe::var::text::white_tga;   // "white.tga"
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(game::exe::var::theGame);
inline Ref<RenderResources>& g_F8D39C = global<Ref<RenderResources>>(game::exe::var::ship::updateSubmarine);
inline Ref<LuaGlobals>& g_F8D434 = global<Ref<LuaGlobals>>(game::exe::var::data::data_F8D434);
namespace exe {
inline GuiWidget* STL_inst(Word self, Word a1) { return callVia<GuiWidget*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CF30, game::exe::fn::render::BSP_GuiListbox_ResetHighlight, self, {a1, a2}); }
inline s32 GuiListbox_ScrollToItem(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D360, game::exe::fn::hud::BSP_GuiListbox_ScrollToItem, self, {a1, a2, a3}); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 RenderResources_SetRemapTexture0(Word self, Word a1) { return callVia<s32>(k3_00B0FD70, game::exe::fn::render::BSP_RenderResources_SetRemapTexture0, self, {a1}); }
inline s32 RenderResources_SetRemapTexture1(Word self, Word a1) { return callVia<s32>(k3_00B0FDC0, game::exe::fn::render::BSP_RenderResources_SetRemapTexture1, self, {a1}); }
inline s32 RenderResources_SetRemapTexture2(Word self, Word a1) { return callVia<s32>(k3_00B0FE10, game::exe::fn::render::BSP_RenderResources_SetRemapTexture2, self, {a1}); }
inline s32 RenderResources_SetRemapTexture3(Word self, Word a1) { return callVia<s32>(k3_00B0FE60, game::exe::fn::render::BSP_RenderResources_SetRemapTexture3, self, {a1}); }
inline s32 LuaGlobals_SetFieldsNamedByStringEntries(Word self, Word a1) { return callVia<s32>(k3_00B1BD20, game::exe::fn::script::BSP_LuaGlobals_SetFieldsNamedByStringEntries, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline s32* function_4870F0() { return callVia<s32*>(k3_004870F0, game::exe::fn::other::makeRowListHead, 0); }
inline Object_17* STL_CaseInsensitiveStringIntMap_LowerBound(Word self, Word a1) { return callVia<Object_17*>(k3_004BF370, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_LowerBound, self, {a1}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004F6210, game::exe::fn::other::STL_CheckedDwordVector_CopyConstruct_004F6210, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 function_4F92E0(Word self) { return callVia<s32>(k3_004F92E0, game::exe::fn::other::fn_4F92E0, self); }
inline s32 function_4F9BB0(Word self) { return callVia<s32>(k3_004F9BB0, game::exe::fn::menu::fn_4F9BB0, self); }
inline s32 TacticalLibraryEntry_Destruct(Word self) { return callVia<s32>(k3_004FD1D0, game::exe::fn::other::BSP_TacticalLibraryEntry_Destruct, self); }
inline s32 TacticalLibraryScreen_FillOrderOfBattleRow(Word self, Word a1) { return callVia<s32>(k3_00500A90, game::exe::fn::other::BSP_TacticalLibraryScreen_FillOrderOfBattleRow, self, {a1}); }
inline s32 TMPL_Rec6C_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00501A50, game::exe::fn::other::TMPL_Rec6C_CopyConstruct_00501a50, self, {a1}); }
inline s32 function_504A20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00504A20, game::exe::fn::menu::fn_504A20, 0, {a1, a2, a3}); }
inline s32 function_504B40(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00504B40, game::exe::fn::other::fn_504B40, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_504F80() { return callVia<s32>(k3_00504F80, game::exe::fn::menu::fn_504F80, 0); }
inline s32 function_505170(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00505170, game::exe::fn::other::fn_505170, 0, {a1, a2, a3}); }
inline s32 TMPL_Rec2C_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_005052B0, game::exe::fn::other::TMPL_Rec2C_DestroyRange_005052b0, self, edx_, {a1, a2}); }
inline s32 function_505AA0(Word a1, Word a2) { return callVia<s32>(k3_00505AA0, game::exe::fn::menu::fn_505AA0, 0, {a1, a2}); }
inline s32 function_505EB0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00505EB0, game::exe::fn::menu::fn_505EB0, self, {a1, a2, a3}); }
inline s32 function_505FC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00505FC0, game::exe::fn::other::fn_505FC0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 TMPL_Rec2C_Assign(Word self, Word a1) { return callVia<s32>(k3_00506140, game::exe::fn::other::TMPL_Rec2C_Assign_00506140, self, {a1}); }
inline s32 function_506ED0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00506ED0, game::exe::fn::other::fn_506ED0, self, {a1, a2, a3}); }
inline s32 TMPL_Copy_N2C(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00506F00, game::exe::fn::other::TMPL_Copy_N2C_00506f00, 0, {a1, a2, a3}); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return callVia<s32*>(k3_005070C0, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, self, {a1}); }
inline Object_8* function_5071B0(Word self, Word a1) { return callVia<Object_8*>(k3_005071B0, game::exe::fn::menu::fn_5071B0, self, {a1}); }
inline s32 TMPL_Rec6CVector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00509390, game::exe::fn::other::TMPL_Rec6CVector_InsertN_00509390, self, {a1, a2, a3, a4}); }
inline AwardRecord* AwardRecord_CopyStringVectorPair(Word self, Word a1) { return callVia<AwardRecord*>(k3_00509830, game::exe::fn::other::BSP_AwardRecord_CopyStringVectorPair, self, {a1}); }
inline s32 GuiScroller_Construct(Word self) { return callVia<s32>(k3_00683610, game::exe::fn::menu::constructScroller, self); }
inline s32 Simple3dScene_Construct(Word self) { return callVia<s32>(k3_0093CB10, game::exe::fn::other::BSP_Simple3dScene_Construct, self); }
}
}
