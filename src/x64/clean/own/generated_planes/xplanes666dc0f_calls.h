// xplanes666dc0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes666dc0f_types.h"

namespace game::xplanes666dc0f {
constexpr u32 kText_circle_HL_Icon = 0xCF4DC0;   // "circle_HL_Icon"
constexpr u32 kText_circle_s_Icon = 0xCF698C;   // "circle_s_Icon"
constexpr u32 kText_icon_s_Icon = 0xCF6980;   // "icon_s_Icon"
namespace exe {
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA6750, self, {a1}); }
inline GuiIcon* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiIcon*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 GuiWidget_CloneSubtree(Word self, Word a1) { return call<s32>(0xAAB4C0, self, {a1}); }
inline s32 GuiIcon_AddState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AB64C0, 0xAB64C0, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_10* DeviceClass_ResolveAndActivate(Word self, Word edx_) { return callRegistersVia<Object_10*>(k3_00443490, 0x443490, self, edx_); }
inline Ref<GuiWidget>* function_659070(Word self) { return call<Ref<GuiWidget>*>(0x659070, self); }
inline char* function_659BE0(Word a1, Word a2, Word a3) { return call<char*>(0x659BE0, 0, {a1, a2, a3}); }
inline s32 HudSupportManager_ClearLoadoutIcons(Word self) { return callVia<s32>(k3_0065ABB0, 0x65ABB0, self); }
inline s32 function_662FB0(Word self, Word a1) { return call<s32>(0x662FB0, self, {a1}); }
inline s32 STL_List_PushBack(Word self, Word a1) { return call<s32>(0x665150, self, {a1}); }
inline s32 function_951F10(Word self) { return callVia<s32>(k3_00951F10, 0x951F10, self); }
inline Object_9* class_loadout_record(Word self, Word a1) { return callVia<Object_9*>(k3_009552E0, 0x9552E0, self, {a1}); }
}
}
