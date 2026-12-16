// xsharedcd6ff0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd6ff0e_types.h"

namespace game::xsharedcd6ff0e {
constexpr u32 kFunction_CE0A00 = 0xCE0A00;
constexpr u32 kFunction_CE0A20 = 0xCE0A20;
constexpr u32 kFunction_CE0A30 = 0xCE0A30;
constexpr u32 kFunction_CE0A50 = 0xCE0A50;
constexpr u32 kFunction_CE0A70 = 0xCE0A70;
constexpr u32 kTable_CommandClass = 0xCFB378;   // table of functions
constexpr u32 kTable_RainDescriptor = 0xD0D3AC;   // table of functions
constexpr u32 kText_cGuiElement = 0xD5C124;   // "cGuiElement"
constexpr u32 kText_cGuiMovie = 0xD5C250;   // "cGuiMovie"
inline s32& g_E08EF8 = global<s32>(0xE08EF8);
inline Ref<Object_3>& g_E19A70 = global<Ref<Object_3>>(0xE19A70);
inline String& g_F87448 = global<String>(0xF87448);
inline String& g_F8752C = global<String>(0xF8752C);
inline s32& g_F875C0 = global<s32>(0xF875C0);
inline s32& g_F875C4 = global<s32>(0xF875C4);
inline Ref<SizedStoragePool>& g_F875C8 = global<Ref<SizedStoragePool>>(0xF875C8);
inline u8& g_F8BC80 = global<u8>(0xF8BC80);
inline s32& g_F8BC88 = global<s32>(0xF8BC88);
inline Ref<TypeId>& g_F8BC8C = global<Ref<TypeId>>(0xF8BC8C);
inline s32& g_F8BC90 = global<s32>(0xF8BC90);
inline u8& g_F8BD48 = global<u8>(0xF8BD48);
inline s32& g_F8BD84 = global<s32>(0xF8BD84);
inline s32& g_F8BD88 = global<s32>(0xF8BD88);
inline Ref<TypeId>& g_F8BD8C = global<Ref<TypeId>>(0xF8BD8C);
inline s32& g_F8BD90 = global<s32>(0xF8BD90);
inline Ref<TypeId>& g_109DB84 = global<Ref<TypeId>>(0x109DB84);
namespace exe {
inline s32 GuiWidgetD5BBF8Pool_Construct(Word self) { return call<s32>(0xA9B4A0, self); }
inline s32 GuiWidgetPool_Construct(Word self) { return call<s32>(0xAA79A0, self); }
inline s32 GuiElement_TypeIdInit(Word self) { return call<s32>(0xAA8200, self); }
inline s32 GuiButtonPool_Construct(Word self) { return call<s32>(0xAABE00, self); }
inline s32 GuiMoviePool_Construct(Word self) { return call<s32>(0xAAD5F0, self); }
inline s32 GuiIconPool_Construct(Word self) { return call<s32>(0xAB2850, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, 0xBEA780, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline s32 EnumNodePool_Destroy14h(Word self) { return call<s32>(0x410A60, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline Object_3* TMPL_DList_EraseNode(Word self, Word a1) { return call<Object_3*>(0x522B70, self, {a1}); }
inline Object_1* TypeId_GetCounterSingleton(Word self) { return callVia<Object_1*>(k3_006FAC20, 0x6FAC20, self); }
}
}
