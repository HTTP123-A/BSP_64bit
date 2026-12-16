// xmenuaa0020e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuaa0020e_types.h"

namespace game::xmenuaa0020e {
constexpr u32 kTable_GuiButton = 0xD5BED0;   // table of functions
constexpr u32 kText_AnimIcon = 0xD5BDCC;   // "AnimIcon"
constexpr u32 kText_Button = 0xD5BDBC;   // "Button"
constexpr u32 kText_ClipBox = 0xD5BDB4;   // "ClipBox"
constexpr u32 kText_Curve = 0xD5BDC4;   // "Curve"
constexpr u32 kText_FrameBox = 0xD5BDA0;   // "FrameBox"
constexpr u32 kText_Grid = 0xD5BDE8;   // "Grid"
constexpr u32 kText_Group = 0xD05680;   // "Group"
constexpr u32 kText_Icon = 0xCE8EC8;   // "Icon"
constexpr u32 kText_Line = 0xD5BDFC;   // "Line"
constexpr u32 kText_Listbox = 0xD5BDD8;   // "Listbox"
constexpr u32 kText_Model = 0xD5BDE0;   // "Model"
constexpr u32 kText_Movie = 0xCEBB64;   // "Movie"
constexpr u32 kText_Progbar = 0xD5BE04;   // "Progbar"
constexpr u32 kText_Scrollbar = 0xD5BDF0;   // "Scrollbar"
constexpr u32 kText_Section = 0xD5BDAC;   // "Section"
constexpr u32 kText_Sound = 0xCEA3FC;   // "Sound"
constexpr u32 kText_Text = 0xCEC778;   // "Text"
constexpr u32 kText_cGuiManager_Deleting_camerastore_0x_x_s = 0xD5BF54;   // "cGuiManager:Deleting camerastore 0x%x/%s"
constexpr u32 kText_cGuiManager_New_camerastore_0x_x_s = 0xD5BFA8;   // "cGuiManager:New camerastore 0x%x/%s"
constexpr u32 kText_cGuiManager_Re_use_camera_store_0x_x_s = 0xD5BE0C;   // "cGuiManager:Re-use camera store 0x%x/%s"
constexpr u32 kText_cGuiManager_Removing_camerastore_0x_x = 0xD5BF80;   // "cGuiManager:Removing camerastore 0x%x"
constexpr u32 kText_lan = 0xD5BCC8;   // ".lan"
constexpr u32 kText_lockit = 0xD5BCD0;   // "lockit/"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<VfsManager>& g_109CEEC = global<Ref<VfsManager>>(0x109CEEC);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline WideString* StringMap_InsertOrGet(Word self, Word a1) { return callVia<WideString*>(k3_00A9FC30, 0xA9FC30, self, {a1}); }
inline s32 function_A9FF20(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA9FF20, self, {a1, a2, a3, a4}); }
inline s32 Localization_ParseTableFile(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xAA0020, self, {a1, a2, a3, a4}); }
inline s32 GuiManager_RemovePagePointer(Word self, Word a1) { return call<s32>(0xAA30C0, self, {a1}); }
inline s32 GuiManager_RefreshWidgetLocale(Word self, Word a1) { return callVia<s32>(k3_00AA40A0, 0xAA40A0, self, {a1}); }
inline s32 GuiManager_RefreshLocale(Word self) { return call<s32>(0xAA4650, self); }
inline s32 GuiCameraStoreTree_EraseIterator(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xAA46B0, self, {a1, a2, a3}); }
inline s32 STL_tree_insert(Word self, Word a1, Word a2) { return call<s32>(0xAA4960, self, {a1, a2}); }
inline s32 STL_sort_loop(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xAA4E00, self, edx_, {a1, a2}); }
inline s32 function_AA8E40(Word self, Word a1) { return call<s32>(0xAA8E40, self, {a1}); }
inline s32 GuiWidget_CopyConstruct(Word self, Word a1) { return call<s32>(0xAA9520, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline Object_24* Node_GetNameHeader(Word self) { return call<Object_24*>(0xB6D800, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VfsManager_AppendLuaScriptOverrides(Word self, Word a1, Word a2) { return call<s32>(0xBDEF90, self, {a1, a2}); }
inline bool VFS_ResolveExistingName(Word self, Word a1) { return call<bool>(0xBDF4C0, self, {a1}); }
inline Object_13* Stream_ConvertToMemory(Word self) { return callVia<Object_13*>(k3_00BEF750, 0xBEF750, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, 0x4BCB80, self, {a1, a2}); }
inline s32 GuiCameraStoreTree_IncrementIterator(Word self) { return call<s32>(0x4BDA70, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, 0x4C53E0, self, {a1, a2}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, 0x4CDC20, self, {a1}); }
inline s32 function_4D3B70(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4D3B70, self, {a1, a2, a3, a4}); }
inline s32 function_52EB90(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x52EB90, self, {a1, a2, a3, a4}); }
inline s32 StringMap_Clear(Word self) { return callVia<s32>(k3_0073C240, 0x73C240, self); }
}
}
