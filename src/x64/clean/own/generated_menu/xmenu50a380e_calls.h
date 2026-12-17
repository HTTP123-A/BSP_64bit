// xmenu50a380e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu50a380e_types.h"

namespace game::xmenu50a380e {
constexpr u32 kFunction_509FB0 = game::exe::fn::shared::fn_509FB0;
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_Description = game::exe::var::text::Description;   // "Description"
constexpr u32 kText_ERROR_MPAK_files_not_found_for_class_d = game::exe::var::text::ERROR_MPAK_files_not_found_for_class_d;   // "ERROR:MPAK files not found for class %d!!!"
constexpr u32 kText_GUITextureBackGround = game::exe::var::text::GUITextureBackGround;   // "GUITextureBackGround"
constexpr u32 kText_GUITextureForeGround = game::exe::var::text::GUITextureForeGround;   // "GUITextureForeGround"
constexpr u32 kText_GroupName = game::exe::var::text::GroupName;   // "GroupName"
constexpr u32 kText_Index = game::exe::var::text::Index;   // "Index"
constexpr u32 kText_LuaCommand = game::exe::var::text::LuaCommand;   // "LuaCommand"
constexpr u32 kText_Mesh = game::exe::var::scene::textMesh;   // "Mesh"
constexpr u32 kText_Movie = game::exe::var::text::Movie;   // "Movie"
constexpr u32 kText_Name = game::exe::var::text::Name;   // "Name"
constexpr u32 kText_PowerupClasses = game::exe::var::text::PowerupClasses;   // "PowerupClasses"
constexpr u32 kText_Race = game::exe::var::planes::nameRace;   // "Race"
constexpr u32 kText_Rotor_clear = game::exe::var::text::Rotor_clear;   // "Rotor clear!"
constexpr u32 kText_Rotor_d_0x_x = game::exe::var::text::Rotor_d_0x_x;   // "Rotor %d=0x%x"
constexpr u32 kText_Scripts_datatables_PowerUpLib_lua = game::exe::var::text::Scripts_datatables_PowerUpLib_lua;   // "Scripts\datatables\PowerUpLib.lua"
constexpr u32 kText_Scripts_datatables_TutorialLib_lua = game::exe::var::text::Scripts_datatables_TutorialLib_lua;   // "Scripts\datatables\TutorialLib.lua"
constexpr u32 kText_ShowSelectedVehicle = game::exe::var::text::ShowSelectedVehicle;   // "+ShowSelectedVehicle"
constexpr u32 kText_TutorialLib = game::exe::var::text::TutorialLib;   // "TutorialLib"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_Unlock = game::exe::var::text::Unlock;   // "Unlock"
constexpr u32 kText_UnlockID = game::exe::var::text::UnlockID;   // "UnlockID"
constexpr u32 kText_VehicleClass = game::exe::var::text::VehicleClass;   // "VehicleClass"
constexpr u32 kText_description = game::exe::var::text::description;   // "description"
constexpr u32 kText_fe_movies = game::exe::var::text::fe_movies;   // "fe/movies/"
constexpr u32 kText_giachievement_model_load_temp = game::exe::var::text::giachievement_model_load_temp;   // "giachievement_model_load_temp"
constexpr u32 kText_mpak = game::exe::var::text::mpak;   // ".mpak"
constexpr u32 kText_mpak_Class = game::exe::var::text::mpak_Class;   // "mpak/Class_"
constexpr u32 kText_mpak_Class_own = game::exe::var::text::mpak_Class_own;   // "mpak/Class_own_"
constexpr u32 kText_name = game::exe::var::text::name;   // "name"
constexpr u32 kText_pak_search_over = game::exe::var::text::pak_search_over;   // "+pak search over"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LuaObject_ReadStringField_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_ReadStringField_004fdf20, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadStringField_placed_4FDFD0(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_ReadStringField_004fdfd0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadStringField_placed_4FE080(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_ReadStringField_004fe080, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadStringField_placed_4FE130(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_ReadStringField_004fe130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 function_A9CA00(Word self) { return callVia<s32>(k3_00A9CA00, game::exe::fn::other::fn_A9CA00, self); }
inline Object_6* GUI_ResolveTextureAndAtlasUV(Word a1, Word a2, Word a3, Word a4) { return callVia<Object_6*>(k3_00AA2660, game::exe::fn::gui::textureOf, 0, {a1, a2, a3, a4}); }
inline s32 Renderer_SetOptionalSynchronization(Word a1) { return callVia<s32>(k3_00B33AA0, game::exe::fn::render::BSP_Renderer_SetOptionalSynchronization, 0, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline u8 LuaObject_IsBoolean(Word self) { return callVia<u8>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline u8 LuaObject_IsString(Word self) { return callVia<u8>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline u8 LuaObject_GetBoolean(Word self) { return callVia<u8>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline StringBuilder* StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<StringBuilder*>(game::exe::fn::other::BSP_StringBuilder_AppendCString, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline StringBuilder* StringBuilder_AppendInt(Word self, Word a1) { return callVia<StringBuilder*>(k3_00BD1BB0, game::exe::fn::other::BSP_StringBuilder_AppendInt, self, {a1}); }
inline u8 VFS_ResolveExistingName(Word self, Word a1) { return callVia<u8>(k3_00BDF4C0, game::exe::fn::effects::resolveName, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline s32 function_415450(Word self) { return callVia<s32>(k3_00415450, game::exe::fn::shared::fn_415450, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline u8 NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<u8>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, game::exe::fn::other::BSP_StringBuilder_Destroy, self); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, game::exe::fn::other::BSP_StringBuilder_Construct, self); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00441F30, game::exe::fn::other::fn_441F30, self, {a1, a2, a3, a4}); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 GuiManager_GetOrCreate(Word self) { return callVia<s32>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline Object_42* function_4F9360(Word self, Word a1) { return callVia<Object_42*>(k3_004F9360, game::exe::fn::menu::fn_4F9360, self, {a1}); }
inline TacticalLibraryEntry* TacticalLibrary_FindEntryById(Word self, Word a1) { return callVia<TacticalLibraryEntry*>(k3_004FB090, game::exe::fn::other::BSP_TacticalLibrary_FindEntryById, self, {a1}); }
inline s32 STL_CheckedDwordVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004FCBE0, game::exe::fn::other::STL_CheckedDwordVector_EraseRange_004fcbe0, self, {a1, a2, a3, a4, a5}); }
inline Object_14* TacticalLibraryPreviewModel_Construct(Word self) { return callVia<Object_14*>(k3_004FCFC0, game::exe::fn::models::BSP_TacticalLibraryPreviewModel_Construct, self); }
inline s32 TacticalLibraryEntry_Destruct(Word self) { return callVia<s32>(k3_004FD1D0, game::exe::fn::other::BSP_TacticalLibraryEntry_Destruct, self); }
inline LoadingQueue* LoadingQueue_GetInstance(Word self) { return callVia<LoadingQueue*>(k3_004FDE20, game::exe::fn::other::BSP_LoadingQueue_GetInstance, self); }
inline s32 TMPL_RefPtrArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00504960, game::exe::fn::other::TMPL_RefPtrArray_Resize_00504960, self, {a1}); }
inline s32 LoadingQueue_SubmitWork(Word self, Word a1, Word a2) { return callVia<s32>(k3_00504D20, game::exe::fn::other::BSP_LoadingQueue_SubmitWork, self, {a1, a2}); }
inline s32 EnqueueNativeLoadingJob(Word self, Word a1) { return callVia<s32>(k3_005055C0, game::exe::fn::other::BSP_EnqueueNativeLoadingJob, self, {a1}); }
inline s32 function_505DE0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00505DE0, game::exe::fn::menu::fn_505DE0, self, {a1, a2, a3, a4, a5}); }
inline s32 LoadingQueue_StopAndWait(Word self) { return callVia<s32>(k3_005092E0, game::exe::fn::other::BSP_LoadingQueue_StopAndWait, self); }
inline s32 function_5096E0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_005096E0, game::exe::fn::other::fn_5096E0, self, edx_, {a1, a2, a3, a4}); }
inline s32 AwardRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0050A210, game::exe::fn::other::BSP_AwardRecord_CopyConstruct, self, {a1}); }
inline s32 TacticalLibraryPreview_ClearRotors(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryPreview_ClearRotors, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_50AD00(Word self, Word a1) { return callVia<s32>(k3_0050AD00, game::exe::fn::other::fn_50AD00, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
inline u8 Profile_IsUnlockSatisfied(Word self, Word a1) { return callVia<u8>(k3_007FC4C0, game::exe::fn::profile::isUnlockSatisfied, self, {a1}); }
}
}
