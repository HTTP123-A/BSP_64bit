// xmenuad1880e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuad1880e_types.h"

namespace game::xmenuad1880e {
constexpr u32 kText_FPS = game::exe::var::text::FPS;   // "FPS"
constexpr u32 kText_Forward = game::exe::var::text::Forward;   // "Forward"
constexpr u32 kText_Loop = game::exe::var::text::Loop;   // "Loop"
constexpr u32 kText_PlaybyDefault = game::exe::var::text::PlaybyDefault;   // "PlaybyDefault"
inline Ref<Object_25>& g_1090AB0 = global<Ref<Object_25>>(game::exe::var::timer);
namespace exe {
inline s32 STL_GuiIconStateVector_Size(Word self) { return callVia<s32>(k3_00AA1D00, game::exe::fn::hud::STL_GuiIconStateVector_Size, self); }
inline Object_14* GUI_ResolveTextureAndAtlasUV(Word a1, Word a2, Word a3, Word a4) { return callVia<Object_14*>(k3_00AA2660, game::exe::fn::gui::textureOf, 0, {a1, a2, a3, a4}); }
inline s32 GuiWidget_VisitChildPaths(Word self, Word a1) { return callVia<s32>(k3_00AAA0F0, game::exe::fn::hud::BSP_GuiWidget_VisitChildPaths, self, {a1}); }
inline s32 GuiIcon_Update(Word self, Word a1) { return callVia<s32>(k3_00AB1150, game::exe::fn::hud::BSP_GuiIcon_Update, self, {a1}); }
inline s32 GuiIcon_CreateGeometryAndResetPosition_Provisional(Word self) { return callVia<s32>(k3_00AB2540, game::exe::fn::hud::BSP_GuiIcon_CreateGeometryAndResetPosition_Provi, self); }
inline s32 GuiIcon_DescribeProperties(Word self, Word a1) { return callVia<s32>(k3_00AB2B70, game::exe::fn::menu::writeIcon, self, {a1}); }
inline s32 GuiIcon_ReadProperties(Word self, Word a1) { return callVia<s32>(k3_00AB3310, game::exe::fn::menu::readIcon, self, {a1}); }
inline Object_15* GuiFrameBox_TextureNativeSize(Word self, Word edx_) { return callRegistersVia<Object_15*>(k3_00ACEB70, game::exe::fn::guiFrameBox::textureNativeSize, self, edx_); }
inline s32 function_ACEBE0(Word self) { return callVia<s32>(k3_00ACEBE0, game::exe::fn::other::fn_ACEBE0, self); }
inline GuiRecord2C* STL_allocator_allocate(Word self) { return callVia<GuiRecord2C*>(k3_00ACEF10, game::exe::fn::other::STL_allocator_allocate_00acef10, self); }
inline s32 GuiTextureRef_Release(Word self) { return callVia<s32>(k3_00AD0860, game::exe::fn::render::BSP_GuiTextureRef_Release_00ad0860, self); }
inline s32 GuiRecord2C_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AD0C60, game::exe::fn::hud::BSP_GuiRecord2C_CopyConstruct, self, {a1}); }
inline s32 GuiRecord2C_Assign(Word self, Word a1) { return callVia<s32>(k3_00AD0D00, game::exe::fn::hud::BSP_GuiRecord2C_Assign, self, {a1}); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00AD1810, game::exe::fn::other::STL_xlen_throw_00ad1810, 0); }
inline s32 function_AD1880(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AD1880, game::exe::fn::menu::fn_AD1880, 0, {a1, a2, a3}); }
inline GuiRecord2C* function_AD19F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<GuiRecord2C*>(k3_00AD19F0, game::exe::fn::other::fn_AD19F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AD1F00(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00AD1F00, game::exe::fn::other::fn_AD1F00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AD20B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AD20B0, game::exe::fn::other::fn_AD20B0, 0, {a1, a2, a3}); }
inline GuiRecord2C* function_AD2110(Word self, Word a1, Word a2, Word a3) { return callVia<GuiRecord2C*>(k3_00AD2110, game::exe::fn::menu::fn_AD2110, self, {a1, a2, a3}); }
inline s32 function_AD2150(Word a1, Word a2) { return callVia<s32>(k3_00AD2150, game::exe::fn::menu::fn_AD2150, 0, {a1, a2}); }
inline GuiRecord2C* function_AD2200(Word self, Word a1, Word a2, Word a3) { return callVia<GuiRecord2C*>(k3_00AD2200, game::exe::fn::other::fn_AD2200, self, {a1, a2, a3}); }
inline s32 function_AD2330(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AD2330, game::exe::fn::menu::fn_AD2330, self, {a1, a2, a3, a4}); }
inline s32 function_AD29D0(Word self, Word a1) { return callVia<s32>(k3_00AD29D0, game::exe::fn::other::fn_AD29D0, self, {a1}); }
inline String* LogicalTextureBase_GetNameAddress(Word self) { return callVia<String*>(k3_00B33E40, game::exe::fn::render::BSP_LogicalTextureBase_GetNameAddress, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 GuiManager_GetOrCreate(Word self) { return callVia<s32>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
}
}
