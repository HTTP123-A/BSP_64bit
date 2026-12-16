// xmenu638b20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu638b20e_types.h"

namespace game::xmenu638b20e {
constexpr u32 kTable_HudBefogoMarker = 0xCF577C;   // table of functions
constexpr u32 kTable_HudColourIconSet = 0xCF575C;   // table of functions
constexpr u32 kTable_HudNameMarker = 0xCF5778;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_GUI_markers = 0xCF58F0;   // "GUI_markers"
constexpr u32 kText_NameMarker_Text = 0xCF58DC;   // "NameMarker_Text"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(0xE188A8);
inline Ref<EntityPose>& g_E188D8 = global<Ref<EntityPose>>(0xE188D8);
inline float& g_E197C8 = global<float>(0xE197C8);
inline float& g_E197D0 = global<float>(0xE197D0);
inline float& g_E197D8 = global<float>(0xE197D8);
inline Ref<Object_4>& g_109CF04 = global<Ref<Object_4>>(0x109CF04);
namespace exe {
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline Object_15* GuiWidget_CloneSubtree(Word self, Word a1) { return call<Object_15*>(0xAAB4C0, self, {a1}); }
inline s32 Camera_GetViewMatrix(Word self) { return call<s32>(0xB6FCB0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline UnitInstance* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<UnitInstance*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline UnitInstance* Game_GetControlledVehicle() { return call<UnitInstance*>(0x4B4B00, 0); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, 0x927F30, self, {a1}); }
}
}
