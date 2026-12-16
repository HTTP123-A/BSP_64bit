// xmenu506660e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu506660e_types.h"

namespace game::xmenu506660e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = 0x415270;
constexpr u32 kFunction_NativeString_DestroyStorage = 0x41DD20;
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_BriefingScreen_ = 0xCEB110;   // table of functions
constexpr u32 kTable_TacticalLibraryScreen = 0xCEB9B4;   // table of functions
constexpr u32 kTable_TacticalLibraryScreen_ = 0xCEB9B0;   // table of functions
constexpr u32 kTable_TacticalLibraryScreen__ = 0xCEB99C;   // table of functions
constexpr u32 kTable_TacticalLibraryScreen___ = 0xCEB97C;   // table of functions
constexpr u32 kText_ColourRemap_tga = 0xCEB588;   // "ColourRemap.tga"
constexpr u32 kText_MenuItem_Text = 0xCEB474;   // "MenuItem_Text"
constexpr u32 kText_white_tga = 0xCE77A4;   // "white.tga"
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(0xE188A8);
inline Ref<RenderResources>& g_F8D39C = global<Ref<RenderResources>>(0xF8D39C);
inline Ref<LuaGlobals>& g_F8D434 = global<Ref<LuaGlobals>>(0xF8D434);
namespace exe {
inline GuiWidget* STL_inst(Word self, Word a1) { return call<GuiWidget*>(0xA9BE00, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return call<s32>(0xA9CF30, self, {a1, a2}); }
inline s32 GuiListbox_ScrollToItem(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D360, 0xA9D360, self, {a1, a2, a3}); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 RenderResources_SetRemapTexture0(Word self, Word a1) { return call<s32>(0xB0FD70, self, {a1}); }
inline s32 RenderResources_SetRemapTexture1(Word self, Word a1) { return call<s32>(0xB0FDC0, self, {a1}); }
inline s32 RenderResources_SetRemapTexture2(Word self, Word a1) { return call<s32>(0xB0FE10, self, {a1}); }
inline s32 RenderResources_SetRemapTexture3(Word self, Word a1) { return call<s32>(0xB0FE60, self, {a1}); }
inline s32 LuaGlobals_SetFieldsNamedByStringEntries(Word self, Word a1) { return callVia<s32>(k3_00B1BD20, 0xB1BD20, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline s32* function_4870F0() { return call<s32*>(0x4870F0, 0); }
inline Object_17* STL_CaseInsensitiveStringIntMap_LowerBound(Word self, Word a1) { return call<Object_17*>(0x4BF370, self, {a1}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x4F6210, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 function_4F92E0(Word self) { return call<s32>(0x4F92E0, self); }
inline s32 function_4F9BB0(Word self) { return callVia<s32>(k3_004F9BB0, 0x4F9BB0, self); }
inline s32 TacticalLibraryEntry_Destruct(Word self) { return callVia<s32>(k3_004FD1D0, 0x4FD1D0, self); }
inline s32 TacticalLibraryScreen_FillOrderOfBattleRow(Word self, Word a1) { return callVia<s32>(k3_00500A90, 0x500A90, self, {a1}); }
inline s32 TMPL_Rec6C_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00501A50, 0x501A50, self, {a1}); }
inline s32 function_504A20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00504A20, 0x504A20, 0, {a1, a2, a3}); }
inline s32 function_504B40(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x504B40, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_504F80() { return callVia<s32>(k3_00504F80, 0x504F80, 0); }
inline s32 function_505170(Word a1, Word a2, Word a3) { return call<s32>(0x505170, 0, {a1, a2, a3}); }
inline s32 TMPL_Rec2C_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_005052B0, 0x5052B0, self, edx_, {a1, a2}); }
inline s32 function_505AA0(Word a1, Word a2) { return callVia<s32>(k3_00505AA0, 0x505AA0, 0, {a1, a2}); }
inline s32 function_505EB0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00505EB0, 0x505EB0, self, {a1, a2, a3}); }
inline s32 function_505FC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x505FC0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 TMPL_Rec2C_Assign(Word self, Word a1) { return callVia<s32>(k3_00506140, 0x506140, self, {a1}); }
inline s32 function_506ED0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x506ED0, self, {a1, a2, a3}); }
inline s32 TMPL_Copy_N2C(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00506F00, 0x506F00, 0, {a1, a2, a3}); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return call<s32*>(0x5070C0, self, {a1}); }
inline Object_8* function_5071B0(Word self, Word a1) { return callVia<Object_8*>(k3_005071B0, 0x5071B0, self, {a1}); }
inline s32 TMPL_Rec6CVector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00509390, 0x509390, self, {a1, a2, a3, a4}); }
inline AwardRecord* AwardRecord_CopyStringVectorPair(Word self, Word a1) { return callVia<AwardRecord*>(k3_00509830, 0x509830, self, {a1}); }
inline s32 GuiScroller_Construct(Word self) { return callVia<s32>(k3_00683610, 0x683610, self); }
inline s32 Simple3dScene_Construct(Word self) { return callVia<s32>(k3_0093CB10, 0x93CB10, self); }
}
}
