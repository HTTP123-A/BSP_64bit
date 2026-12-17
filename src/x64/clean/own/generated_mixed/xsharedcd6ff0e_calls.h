// xsharedcd6ff0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd6ff0e_types.h"

namespace game::xsharedcd6ff0e {
constexpr u32 kFunction_CE0A00 = game::exe::fn::shared::fn_CE0A00;
constexpr u32 kFunction_CE0A20 = game::exe::fn::shared::fn_CE0A20;
constexpr u32 kFunction_CE0A30 = game::exe::fn::shared::fn_CE0A30;
constexpr u32 kFunction_CE0A50 = game::exe::fn::shared::fn_CE0A50;
constexpr u32 kFunction_CE0A70 = game::exe::fn::shared::fn_CE0A70;
constexpr u32 kTable_CommandClass = game::exe::var::rdata::rdata_CFB378;   // table of functions
constexpr u32 kTable_RainDescriptor = game::exe::var::rdata::rdata_D0D3AC;   // table of functions
constexpr u32 kText_cGuiElement = game::exe::var::text::cGuiElement;   // "cGuiElement"
constexpr u32 kText_cGuiMovie = game::exe::var::text::cGuiMovie;   // "cGuiMovie"
inline s32& g_E08EF8 = global<s32>(game::exe::var::orders);
inline Ref<Object_3>& g_E19A70 = global<Ref<Object_3>>(game::exe::var::data::data_E19A70);
inline String& g_F87448 = global<String>(game::exe::var::data::data_F87448);
inline String& g_F8752C = global<String>(game::exe::var::data::data_F8752C);
inline s32& g_F875C0 = global<s32>(game::exe::var::data::data_F875C0);
inline s32& g_F875C4 = global<s32>(game::exe::var::data::data_F875C4);
inline Ref<SizedStoragePool>& g_F875C8 = global<Ref<SizedStoragePool>>(game::exe::var::data::data_F875C8);
inline u8& g_F8BC80 = global<u8>(game::exe::var::data::typeInfoMade);
inline s32& g_F8BC88 = global<s32>(game::exe::var::menu::nameBaseClassValue);
inline Ref<TypeId>& g_F8BC8C = global<Ref<TypeId>>(game::exe::var::menu::nameClassValue);
inline s32& g_F8BC90 = global<s32>(game::exe::var::data::data_F8BC90);
inline u8& g_F8BD48 = global<u8>(game::exe::var::data::data_F8BD48);
inline s32& g_F8BD84 = global<s32>(game::exe::var::data::data_F8BD84);
inline s32& g_F8BD88 = global<s32>(game::exe::var::data::data_F8BD88);
inline Ref<TypeId>& g_F8BD8C = global<Ref<TypeId>>(game::exe::var::data::data_F8BD8C);
inline s32& g_F8BD90 = global<s32>(game::exe::var::data::data_F8BD90);
inline Ref<TypeId>& g_109DB84 = global<Ref<TypeId>>(game::exe::var::scene::rootTypeId);
namespace exe {
inline s32 GuiWidgetD5BBF8Pool_Construct(Word self) { return callVia<s32>(k3_00A9B4A0, game::exe::fn::hud::BSP_GuiWidgetD5BBF8Pool_Construct, self); }
inline s32 GuiWidgetPool_Construct(Word self) { return callVia<s32>(k3_00AA79A0, game::exe::fn::hud::BSP_GuiWidgetPool_Construct, self); }
inline s32 GuiElement_TypeIdInit(Word self) { return callVia<s32>(k3_00AA8200, game::exe::fn::guiElement::typeIdInit, self); }
inline s32 GuiButtonPool_Construct(Word self) { return callVia<s32>(k3_00AABE00, game::exe::fn::hud::BSP_GuiButtonPool_Construct, self); }
inline s32 GuiMoviePool_Construct(Word self) { return callVia<s32>(k3_00AAD5F0, game::exe::fn::hud::BSP_GuiMoviePool_Construct, self); }
inline s32 GuiIconPool_Construct(Word self) { return callVia<s32>(k3_00AB2850, game::exe::fn::hud::BSP_GuiIconPool_Construct, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, game::exe::fn::scene::rootType, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline s32 EnumNodePool_Destroy14h(Word self) { return callVia<s32>(k3_00410A60, game::exe::fn::enumNodePool::destroy14h, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline Object_3* TMPL_DList_EraseNode(Word self, Word a1) { return callVia<Object_3*>(k3_00522B70, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, self, {a1}); }
inline Object_1* TypeId_GetCounterSingleton(Word self) { return callVia<Object_1*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
