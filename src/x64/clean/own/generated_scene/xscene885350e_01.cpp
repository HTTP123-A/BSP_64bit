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

// 8D56C0
// to polish: 3 places without a name
void GameSettings_SelectLanguageByName(GameSettings* self, s32 arg1) {
    String string{};
    exe::NativeString_Assign(&string, arg1);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    if (g_F88978 <= 0) {
        self->width = 0;
    }
    else {
        auto* object_10 = g_F88974.get();
        s32 value = 0;
        s32 value2 = 0;
        bool leave = false;
        for (;;) {
            const s32 value3 = at<s32>(object_10, value);
            if (length2 == value3) {
                s32 stricmp{};
                if (length2 == 0) {
                    stricmp = value3 != 0 ? -1 : 0;
                }
                else if (value3 == 0) {
                    stricmp = 1;
                }
                else {
                    stricmp = exe::stricmp(characters, at<s32>(object_10, value + 4));
                    object_10 = g_F88974.get();
                }
                if (stricmp == 0) break;
            }
            ++value2;
            value += 32;
            if (value2 >= g_F88978) {
                leave = true;
                break;
            }
        }
        if (!leave) {
            self->width = value2;
        }
        else {
            self->width = 0;
        }
    }
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

// 8D76C0
void GameSettings_CollectLanguageNames(s32 arg1) {
    exe::NativeStringVector_Resize(arg1, 0);
    const s32 value = 0;
    for (s32 i = 0; i < g_F88978; ++i) exe::NativeStringVector_Append(arg1, g_F88974.get() + i);
}

// 8D8900
u8 SceneTokenizer_PeekByte(SceneTokenizer* self) {
    if (self->field_808 != 0) return self->field_807;
    const s32 value_834 = self->field_834;
    if (value_834 >= self->field_830) {
        self->field_809 = 1;
        self->field_807 = 0;
        return self->field_807;
    }
    const s32 value = self->field_82C.get()[value_834];
    self->field_834 = value_834 + 1;
    self->field_807 = u8(value);
    self->field_808 = 1;
    if (u8(value) == 10) ++self->field_81C;
    return u8(value);
}

// 8D8960
void SceneTokenizer_ConsumeToken(SceneTokenizer* self) {
    auto* object = as<Object_13>(self->items_5);
    const s32 value = s32(addressOf(&self->field_405) - addressOf(object));
    for (;;) {
        const s32 value_0 = object->items_0[0];
        at<u8>(object, value) = u8(value_0);
        object = advance(object, 1);
        if (u8(value_0) == 0) {
            self->field_805 = u8(value_0);
            return;
        }
    }
}

// 8D8A50
void SceneTokenizer_AdvanceByte(SceneTokenizer* self) {
    self->field_806 = self->field_807;
    self->field_808 = 0;
    exe::SceneTokenizer_PeekByte(self);
}

// 8D8E50
bool SceneTokenizer_PeekBool(SceneTokenizer* self, u8* to) {
    Ref<SceneTokenizer> local{};
    local.address = addressOf(self);
    const s32 sscanf = exe::FID_conflict__sscanf(exe::SceneTokenizer_PeekToken(self), kText_d, &local);
    auto* local2 = local.get();
    if ((sscanf != 1 || local2) && local2 != pointer<SceneTokenizer>(0x1)) {
        *to = 0;
        return local2 == pointer<SceneTokenizer>(0x1);
    }
    *to = 1;
    return local2 == pointer<SceneTokenizer>(0x1);
}

// 8D8F10
u8 SceneTokenizer_NextTokenIsInt(SceneTokenizer* self) {
    Ref<SceneTokenizer> local{};
    local.address = addressOf(self);
    return u8(u8(exe::FID_conflict__sscanf(exe::SceneTokenizer_PeekToken(self), kText_d, &local) != 1 ? -1 : 0) + 1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_VfsFileBlockScope_Destruct), "auto_scene", "VfsFileBlockScope_Destruct", GAME_MEMBER(VfsFileBlockScope_Destruct)},
    {EXE_ROW(fn::mission::listFiles), "auto_scene", "Vfs_EnumerateResourceList", GAME_MEMBER(Vfs_EnumerateResourceList)},
    {EXE_ROW(fn::other::named_pair_copy_0088b5a0), "auto_scene", "named_pair_copy", GAME_MEMBER(named_pair_copy)},
    {EXE_ROW(fn::other::BSP_MemoryBacking_Construct), "auto_scene", "MemoryBacking_Construct", GAME_MEMBER(MemoryBacking_Construct)},
    {EXE_ROW(fn::other::BSP_GameSettings_SelectLanguageByName), "auto_scene", "GameSettings_SelectLanguageByName", GAME_MEMBER(GameSettings_SelectLanguageByName)},
    {EXE_ROW(fn::other::BSP_GameSettings_CollectLanguageNames), "auto_scene", "GameSettings_CollectLanguageNames", GAME_STDCALL(GameSettings_CollectLanguageNames)},
    {EXE_ROW(fn::other::BSP_SceneTokenizer_PeekByte), "auto_scene", "SceneTokenizer_PeekByte", GAME_MEMBER(SceneTokenizer_PeekByte)},
    {EXE_ROW(fn::other::BSP_SceneTokenizer_ConsumeToken), "auto_scene", "SceneTokenizer_ConsumeToken", GAME_MEMBER(SceneTokenizer_ConsumeToken)},
    {EXE_ROW(fn::other::BSP_SceneTokenizer_AdvanceByte), "auto_scene", "SceneTokenizer_AdvanceByte", GAME_MEMBER(SceneTokenizer_AdvanceByte)},
    {EXE_ROW(fn::other::BSP_SceneTokenizer_PeekBool), "auto_scene", "SceneTokenizer_PeekBool", GAME_MEMBER(SceneTokenizer_PeekBool)},
    {EXE_ROW(fn::scene::SceneTokenizer_NextTokenIsInt), "auto_scene", "SceneTokenizer_NextTokenIsInt", GAME_MEMBER(SceneTokenizer_NextTokenIsInt)},
};
extern "C" const x32::Fn k3a_00886280 = GAME_MEMBER(Vfs_EnumerateResourceList); extern "C" void k3_00886280(x32::Cpu& c) { k3a_00886280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088B5A0 = GAME_MEMBER(named_pair_copy); extern "C" void k3_0088B5A0(x32::Cpu& c) { k3a_0088B5A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D43C0 = GAME_MEMBER(MemoryBacking_Construct); extern "C" void k3_008D43C0(x32::Cpu& c) { k3a_008D43C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D56C0 = GAME_MEMBER(GameSettings_SelectLanguageByName); extern "C" void k3_008D56C0(x32::Cpu& c) { k3a_008D56C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D76C0 = GAME_STDCALL(GameSettings_CollectLanguageNames); extern "C" void k3_008D76C0(x32::Cpu& c) { k3a_008D76C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D8A50 = GAME_MEMBER(SceneTokenizer_AdvanceByte); extern "C" void k3_008D8A50(x32::Cpu& c) { k3a_008D8A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D8E50 = GAME_MEMBER(SceneTokenizer_PeekBool); extern "C" void k3_008D8E50(x32::Cpu& c) { k3a_008D8E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D8900 = GAME_MEMBER(SceneTokenizer_PeekByte); extern "C" void k3_008D8900(x32::Cpu& c) { k3a_008D8900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D8960 = GAME_MEMBER(SceneTokenizer_ConsumeToken); extern "C" void k3_008D8960(x32::Cpu& c) { k3a_008D8960(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
