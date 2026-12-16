// xmenu50a380e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu50a380e_types.h"

namespace game::xmenu50a380e {
constexpr u32 kFunction_509FB0 = 0x509FB0;
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_Description = 0xCEBB4C;   // "Description"
constexpr u32 kText_ERROR_MPAK_files_not_found_for_class_d = 0xCEBA3C;   // "ERROR:MPAK files not found for class %d!!!"
constexpr u32 kText_GUITextureBackGround = 0xCEBAC8;   // "GUITextureBackGround"
constexpr u32 kText_GUITextureForeGround = 0xCEBAB0;   // "GUITextureForeGround"
constexpr u32 kText_GroupName = 0xCE55C0;   // "GroupName"
constexpr u32 kText_Index = 0xCE55B4;   // "Index"
constexpr u32 kText_LuaCommand = 0xCEBB58;   // "LuaCommand"
constexpr u32 kText_Mesh = 0xCE5FD0;   // "Mesh"
constexpr u32 kText_Movie = 0xCEBB64;   // "Movie"
constexpr u32 kText_Name = 0xCE8ED0;   // "Name"
constexpr u32 kText_PowerupClasses = 0xCEBAE0;   // "PowerupClasses"
constexpr u32 kText_Race = 0xCE8EE0;   // "Race"
constexpr u32 kText_Rotor_clear = 0xCEB9F8;   // "Rotor clear!"
constexpr u32 kText_Rotor_d_0x_x = 0xCEB598;   // "Rotor %d=0x%x"
constexpr u32 kText_Scripts_datatables_PowerUpLib_lua = 0xCEBAF0;   // "Scripts\datatables\PowerUpLib.lua"
constexpr u32 kText_Scripts_datatables_TutorialLib_lua = 0xCEBB78;   // "Scripts\datatables\TutorialLib.lua"
constexpr u32 kText_ShowSelectedVehicle = 0xCEBA8C;   // "+ShowSelectedVehicle"
constexpr u32 kText_TutorialLib = 0xCEBB6C;   // "TutorialLib"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_Unlock = 0xCEB9E8;   // "Unlock"
constexpr u32 kText_UnlockID = 0xCEB9DC;   // "UnlockID"
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
constexpr u32 kText_description = 0xCEBAA4;   // "description"
constexpr u32 kText_fe_movies = 0xCEBB40;   // "fe/movies/"
constexpr u32 kText_giachievement_model_load_temp = 0xCEBA1C;   // "giachievement_model_load_temp"
constexpr u32 kText_mpak = 0xCEBA84;   // ".mpak"
constexpr u32 kText_mpak_Class = 0xCEBA68;   // "mpak/Class_"
constexpr u32 kText_mpak_Class_own = 0xCEBA74;   // "mpak/Class_own_"
constexpr u32 kText_name = 0xCE49B8;   // "name"
constexpr u32 kText_pak_search_over = 0xCEBA08;   // "+pak search over"
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LuaObject_ReadStringField_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x4FDF20, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadStringField_placed_4FDFD0(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x4FDFD0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadStringField_placed_4FE080(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x4FE080, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadStringField_placed_4FE130(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x4FE130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 function_A9CA00(Word self) { return call<s32>(0xA9CA00, self); }
inline Object_6* GUI_ResolveTextureAndAtlasUV(Word a1, Word a2, Word a3, Word a4) { return call<Object_6*>(0xAA2660, 0, {a1, a2, a3, a4}); }
inline s32 Renderer_SetOptionalSynchronization(Word a1) { return callVia<s32>(k3_00B33AA0, 0xB33AA0, 0, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline u8 LuaObject_IsNil(Word self) { return call<u8>(0xB65FB0, self); }
inline u8 LuaObject_IsBoolean(Word self) { return call<u8>(0xB66000, self); }
inline u8 LuaObject_IsString(Word self) { return call<u8>(0xB660A0, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline u8 LuaObject_GetBoolean(Word self) { return call<u8>(0xB66250, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<s32>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline StringBuilder* StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<StringBuilder*>(0xBD1A60, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline StringBuilder* StringBuilder_AppendInt(Word self, Word a1) { return callVia<StringBuilder*>(k3_00BD1BB0, 0xBD1BB0, self, {a1}); }
inline u8 VFS_ResolveExistingName(Word self, Word a1) { return call<u8>(0xBDF4C0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline s32 function_415450(Word self) { return callVia<s32>(k3_00415450, 0x415450, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline u8 NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<u8>(k3_00425850, 0x425850, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, 0x425F80, self); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, 0x426500, self); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x441F30, self, {a1, a2, a3, a4}); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 GuiManager_GetOrCreate(Word self) { return call<s32>(0x4C12B0, self); }
inline Object_42* function_4F9360(Word self, Word a1) { return callVia<Object_42*>(k3_004F9360, 0x4F9360, self, {a1}); }
inline TacticalLibraryEntry* TacticalLibrary_FindEntryById(Word self, Word a1) { return callVia<TacticalLibraryEntry*>(k3_004FB090, 0x4FB090, self, {a1}); }
inline s32 STL_CheckedDwordVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4FCBE0, self, {a1, a2, a3, a4, a5}); }
inline Object_14* TacticalLibraryPreviewModel_Construct(Word self) { return call<Object_14*>(0x4FCFC0, self); }
inline s32 TacticalLibraryEntry_Destruct(Word self) { return callVia<s32>(k3_004FD1D0, 0x4FD1D0, self); }
inline LoadingQueue* LoadingQueue_GetInstance(Word self) { return call<LoadingQueue*>(0x4FDE20, self); }
inline s32 TMPL_RefPtrArray_Resize(Word self, Word a1) { return call<s32>(0x504960, self, {a1}); }
inline s32 LoadingQueue_SubmitWork(Word self, Word a1, Word a2) { return callVia<s32>(k3_00504D20, 0x504D20, self, {a1, a2}); }
inline s32 EnqueueNativeLoadingJob(Word self, Word a1) { return callVia<s32>(k3_005055C0, 0x5055C0, self, {a1}); }
inline s32 function_505DE0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00505DE0, 0x505DE0, self, {a1, a2, a3, a4, a5}); }
inline s32 LoadingQueue_StopAndWait(Word self) { return call<s32>(0x5092E0, self); }
inline s32 function_5096E0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x5096E0, self, edx_, {a1, a2, a3, a4}); }
inline s32 AwardRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0050A210, 0x50A210, self, {a1}); }
inline s32 TacticalLibraryPreview_ClearRotors(Word self, Word ebx_) { return callWith<s32>(0x50A950, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_50AD00(Word self, Word a1) { return call<s32>(0x50AD00, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
inline u8 Profile_IsUnlockSatisfied(Word self, Word a1) { return callVia<u8>(k3_007FC4C0, 0x7FC4C0, self, {a1}); }
}
}
