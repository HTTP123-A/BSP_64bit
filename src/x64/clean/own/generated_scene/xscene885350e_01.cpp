// xscene885350e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene885350e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene885350e {
namespace {
// 885350
void VfsFileBlockScope_Destruct(VfsFileBlockScope* self) {
    self->vptr = kTable_MissionLuaHost;
    if (g_109CEEC->field_14 > self->savedDepth) {
        String string{};
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        exe::VFS_LeaveFileBlock(g_109CEEC, &string);
        string.destroy();
    }
}

// 886280
Object_5* Vfs_EnumerateResourceList(Vfs* self, Object_5* object, String* string, s32 arg3, s32 arg4) {
    object->field_4 = exe::PooledStringList_AllocateSentinel();
    object->field_8 = 0;
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    string2.assign(*string);
    exe::Path_NormalizeResourceName(&string2, string);
    exe::VFS_EnumerateResources(self, &string2, arg3, arg4, object);
    string2.destroy();
    return object;
}

// 88B5A0
Object_6* named_pair_copy(Object_6* self, Object_7* object) {
    self->field_0 = object->field_0;
    auto* string = &self->field_8;
    auto* string2 = &object->field_8;
    self->field_4 = object->field_4;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_10 = object->field_10;
    return self;
}

// 8D43C0
MemoryBacking* MemoryBacking_Construct(MemoryBacking* self, s32 arg1) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_0 = kTable_MemoryBacking;
    s32 value{};
    if (arg1 <= 0) {
        self->field_C = 0;
        value = 1;
    }
    else {
        self->field_C = arg1;
        value = arg1;
    }
    self->field_8 = exe::operator_new(value);
    ++g_109DB98;
    g_109DB9C += arg1;
    return self;
}

// 8D76C0
void GameSettings_CollectLanguageNames(s32 arg1) {
    exe::NativeStringVector_Resize(arg1, 0);
    const s32 value = 0;
    for (s32 i = 0; i < g_F88978; ++i) exe::NativeStringVector_Append(arg1, g_F88974.get() + i);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_VfsFileBlockScope_Destruct), "auto_scene", "VfsFileBlockScope_Destruct", GAME_MEMBER(VfsFileBlockScope_Destruct)},
    {EXE_ROW(fn::mission::listFiles), "auto_scene", "Vfs_EnumerateResourceList", GAME_MEMBER(Vfs_EnumerateResourceList)},
    {EXE_ROW(fn::other::named_pair_copy_0088b5a0), "auto_scene", "named_pair_copy", GAME_MEMBER(named_pair_copy)},
    {EXE_ROW(fn::other::BSP_MemoryBacking_Construct), "auto_scene", "MemoryBacking_Construct", GAME_MEMBER(MemoryBacking_Construct)},
    {EXE_ROW(fn::other::BSP_GameSettings_CollectLanguageNames), "auto_scene", "GameSettings_CollectLanguageNames", GAME_STDCALL(GameSettings_CollectLanguageNames)},
};
extern "C" const x32::Fn k3a_00886280 = GAME_MEMBER(Vfs_EnumerateResourceList); extern "C" void k3_00886280(x32::Cpu& c) { k3a_00886280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088B5A0 = GAME_MEMBER(named_pair_copy); extern "C" void k3_0088B5A0(x32::Cpu& c) { k3a_0088B5A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D43C0 = GAME_MEMBER(MemoryBacking_Construct); extern "C" void k3_008D43C0(x32::Cpu& c) { k3a_008D43C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D76C0 = GAME_STDCALL(GameSettings_CollectLanguageNames); extern "C" void k3_008D76C0(x32::Cpu& c) { k3a_008D76C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
