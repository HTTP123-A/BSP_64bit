// xmenuaa0020e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuaa0020e_types.h"

namespace game::xmenuaa0020e {
constexpr u32 kTable_GuiButton = game::exe::vtable::MenuButton;   // table of functions
constexpr u32 kText_AnimIcon = game::exe::var::text::AnimIcon;   // "AnimIcon"
constexpr u32 kText_Button = game::exe::var::text::Button;   // "Button"
constexpr u32 kText_ClipBox = game::exe::var::text::ClipBox;   // "ClipBox"
constexpr u32 kText_Curve = game::exe::var::text::Curve;   // "Curve"
constexpr u32 kText_FrameBox = game::exe::var::text::FrameBox;   // "FrameBox"
constexpr u32 kText_Grid = game::exe::var::text::Grid;   // "Grid"
constexpr u32 kText_Group = game::exe::var::text::Group;   // "Group"
constexpr u32 kText_Icon = game::exe::var::text::Icon_CE8EC8;   // "Icon"
constexpr u32 kText_Line = game::exe::var::text::Line;   // "Line"
constexpr u32 kText_Listbox = game::exe::var::text::Listbox;   // "Listbox"
constexpr u32 kText_Model = game::exe::var::text::Model;   // "Model"
constexpr u32 kText_Movie = game::exe::var::text::Movie;   // "Movie"
constexpr u32 kText_Progbar = game::exe::var::text::Progbar;   // "Progbar"
constexpr u32 kText_Scrollbar = game::exe::var::text::Scrollbar;   // "Scrollbar"
constexpr u32 kText_Section = game::exe::var::text::Section_D5BDAC;   // "Section"
constexpr u32 kText_Sound = game::exe::var::text::Sound;   // "Sound"
constexpr u32 kText_Text = game::exe::var::text::Text;   // "Text"
constexpr u32 kText_cGuiManager_Deleting_camerastore_0x_x_s = game::exe::var::text::cGuiManager_Deleting_camerastore_0x_x_s;   // "cGuiManager:Deleting camerastore 0x%x/%s"
constexpr u32 kText_cGuiManager_New_camerastore_0x_x_s = game::exe::var::text::cGuiManager_New_camerastore_0x_x_s;   // "cGuiManager:New camerastore 0x%x/%s"
constexpr u32 kText_cGuiManager_Re_use_camera_store_0x_x_s = game::exe::var::text::cGuiManager_Re_use_camera_store_0x_x_s;   // "cGuiManager:Re-use camera store 0x%x/%s"
constexpr u32 kText_cGuiManager_Removing_camerastore_0x_x = game::exe::var::text::cGuiManager_Removing_camerastore_0x_x;   // "cGuiManager:Removing camerastore 0x%x"
constexpr u32 kText_lan = game::exe::var::text::lan;   // ".lan"
constexpr u32 kText_lockit = game::exe::var::text::lockit;   // "lockit/"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<VfsManager>& g_109CEEC = global<Ref<VfsManager>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline WideString* StringMap_InsertOrGet(Word self, Word a1) { return callVia<WideString*>(k3_00A9FC30, game::exe::fn::other::BSP_StringMap_InsertOrGet, self, {a1}); }
inline s32 function_A9FF20(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A9FF20, game::exe::fn::other::fn_A9FF20, self, {a1, a2, a3, a4}); }
inline s32 Localization_ParseTableFile(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AA0020, game::exe::fn::other::BSP_Localization_ParseTableFile, self, {a1, a2, a3, a4}); }
inline s32 GuiManager_RemovePagePointer(Word self, Word a1) { return callVia<s32>(k3_00AA30C0, game::exe::fn::hud::BSP_GuiManager_RemovePagePointer, self, {a1}); }
inline s32 GuiManager_RefreshWidgetLocale(Word self, Word a1) { return callVia<s32>(k3_00AA40A0, game::exe::fn::guiManager::refreshWidgetLocale, self, {a1}); }
inline s32 GuiManager_RefreshLocale(Word self) { return callVia<s32>(k3_00AA4650, game::exe::fn::hud::BSP_GuiManager_RefreshLocale, self); }
inline s32 GuiCameraStoreTree_EraseIterator(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AA46B0, game::exe::fn::camera::BSP_GuiCameraStoreTree_EraseIterator, self, {a1, a2, a3}); }
inline s32 STL_tree_insert(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA4960, game::exe::fn::other::STL_tree_insert_00aa4960, self, {a1, a2}); }
inline s32 STL_sort_loop(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AA4E00, game::exe::fn::other::STL_sort_loop_00aa4e00, self, edx_, {a1, a2}); }
inline s32 function_AA8E40(Word self, Word a1) { return callVia<s32>(k3_00AA8E40, game::exe::fn::other::fn_AA8E40, self, {a1}); }
inline s32 GuiWidget_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AA9520, game::exe::fn::menu::copyWidget, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline Object_24* Node_GetNameHeader(Word self) { return callVia<Object_24*>(k3_00B6D800, game::exe::fn::node::nameOf, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VfsManager_AppendLuaScriptOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BDEF90, game::exe::fn::script::BSP_VfsManager_AppendLuaScriptOverrides, self, {a1, a2}); }
inline bool VFS_ResolveExistingName(Word self, Word a1) { return callVia<bool>(k3_00BDF4C0, game::exe::fn::effects::resolveName, self, {a1}); }
inline Object_13* Stream_ConvertToMemory(Word self) { return callVia<Object_13*>(k3_00BEF750, game::exe::fn::scene::toMemory, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte, self, {a1, a2}); }
inline s32 GuiCameraStoreTree_IncrementIterator(Word self) { return callVia<s32>(k3_004BDA70, game::exe::fn::guiCameraStoreTree::incrementIterator, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, game::exe::fn::menu::resizeWide, self, {a1, a2}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
inline s32 function_4D3B70(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D3B70, game::exe::fn::other::fn_4D3B70, self, {a1, a2, a3, a4}); }
inline s32 function_52EB90(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0052EB90, game::exe::fn::other::fn_52EB90, self, {a1, a2, a3, a4}); }
inline s32 StringMap_Clear(Word self) { return callVia<s32>(k3_0073C240, game::exe::fn::other::BSP_StringMap_Clear, self); }
}
}
