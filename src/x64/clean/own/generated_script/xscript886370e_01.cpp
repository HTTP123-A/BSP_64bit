// xscript886370e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript886370e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript886370e {
namespace {
// 886370
// to polish: 5 places without a name, block left with break
void MissionLua_RunScriptFolder(MissionLua* self, s32 arg1, s32 arg2) {
    Object_3 local{};
    local.field_0.address = 0;
    local.field_4 = 0;
    local.field_8 = 0;
    String string2{};
    string2.construct(pointer<char>(kText_luab));
    String string5{};
    exe::NativeString_Assign(&string5, arg1);
    PooledStringList pooledStringList{};
    exe::Vfs_EnumerateResourceList(g_109CEEC, advance(&pooledStringList, 12), &string5, &string2, arg2);
    string5.destroy();
    string2.destroy();
    String string4{};
    while (pooledStringList.field_14 != 0) {
        exe::PooledStringList_PopFront(advance(&pooledStringList, 12), &string4);
        exe::NativeStringVector_Append(&local, &string4);
        auto* characters = string4.characters.get();
        if (!characters) characters = pointer<char>(game::exe::var::data::data_F87904);
        exe::MissionLuaHost_RunScriptFile(self, 6, characters);
        string4.destroy();
    }
    String string3{};
    string3.construct(pointer<char>(kText_lua));
    exe::NativeString_Assign(&string5, arg1);
    exe::Vfs_EnumerateResourceList(g_109CEEC, &pooledStringList, &string5, &string3, arg2);
    string5.destroy();
    string3.destroy();
    String string{};
    String string6{};
    bool leave{};
    s32 stricmp{};
    s32 value_0{};
    SizedStoragePool* singleton{};
    char* characters2{};
    bool leave2{};
    Object_5* child_02{};
    bool leave3{};
    Object_5* child_0{};
    while (pooledStringList.field_8 != 0) {
        exe::PooledStringList_PopFront(&pooledStringList, &string4);
        string.length = 0;
        string.characters.address = 0;
        exe::NativeString_Resize(&string, string4.length, 1);
        auto* characters3 = string.characters.get();
        s32 length2 = string.length;
        if (string4.length != 0) std::memcpy(characters3, string4.characters.get(), u32(length2));
        auto* substring = exe::NativeString_Substring(&string, &string6, 0, length2 - 3);
        if (&string != substring) {
            exe::NativeString_Resize(&string, substring->length, 1);
            length2 = string.length;
            characters3 = string.characters.get();
            if (substring->length != 0) std::memcpy(characters3, substring->characters.get(), u32(length2));
        }
        string6.destroy();
        string5.length = 0;
        string5.characters.address = 0;
        exe::NativeString_Resize(&string5, 4, 1);
        auto* characters4 = string5.characters.get();
        const s32 length3 = string5.length;
        if (characters4) std::memcpy(characters4, pointer<void>(kText_luab_), u32(length3 + 1));
        if (length3 != 0) {
            exe::NativeString_Resize(&string, length3 + length2, 1);
            characters3 = string.characters.get();
            std::memcpy(characters3 + length2, characters4, u32(length3));
            length2 = string.length;
        }
        if (characters4) {
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters4, length3 + 1, 1);
        }
        do {
            child_0 = local.field_0.get();
            leave = false;
            leave3 = false;
            if (child_0 == advance(child_0, local.field_4 * 8)) {
                characters2 = string4.characters.get();
                if (characters2) {
                    exe::MissionLuaHost_RunScriptFile(self, characters3, characters2);
                    break;
                }
            }
            else {
                child_02 = child_0;
                leave2 = false;
                for (;;) {
                    value_0 = child_0->field_0;
                    if (length2 == value_0) {
                        if (length2 == 0) {
                            stricmp = value_0 != 0 ? -1 : 0;
                        }
                        else if (value_0 == 0) {
                            stricmp = 1;
                        }
                        else {
                            stricmp = exe::stricmp(characters3, child_0->field_4);
                            child_02 = local.field_0.get();
                        }
                        if (stricmp == 0) break;
                    }
                    child_0 = advance(child_0, 8);
                    if (child_0 == advance(child_02, local.field_4 * 8)) {
                        leave2 = true;
                        break;
                    }
                }
                if (!leave2) {
                    if (!characters3) {
                        leave = true;
                        break;
                    }
                    leave3 = true;
                    break;
                }
                characters2 = string4.characters.get();
                if (characters2) {
                    exe::MissionLuaHost_RunScriptFile(self, characters3, characters2);
                    break;
                }
            }
            characters2 = pointer<char>(game::exe::var::data::data_F87904);
            exe::MissionLuaHost_RunScriptFile(self, characters3, characters2);
        } while (false);
        do {
            if (!leave3) {
                if (leave) break;
                if (!characters3) break;
            }
            do {
                singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters3, length2 + 1, 1);
                leave = true;
                if (leave) break;
            } while (characters3);
        } while (false);
        string4.destroy();
    }
    exe::PooledStringList_ClearStorage(&pooledStringList);
    exe::free(pooledStringList.field_4);
    pooledStringList.field_4 = 0;
    exe::PooledStringList_ClearStorage(advance(&pooledStringList, 12));
    exe::free(pooledStringList.field_10);
    pooledStringList.field_10 = 0;
    exe::NativeStringVector_Resize(&local, 0);
    exe::free_BF6989(local.field_0);
}

// 886900
void MissionLua_RunGlobalScriptFolders(MissionLua* self, s32 extra) {
    exe::MissionLua_RunScriptFolder(self, extra, kText_Scripts_global, 1);
    exe::MissionLua_RunScriptFolder(self, extra, kText_Scripts_datatables_autoload, 0);
}

// 886920
// to polish: 2 places without a name
void variant_clear(Object_7* self) {
    const s32 value_4 = self->field_4;
    const s32 value = value_4 - 1;
    if (value_4 == 1) {
        auto* child_8 = self->field_8.get();
        if (child_8) {
            child_8->destroy();
            exe::free(child_8);
            self->field_8.address = 0;
        }
    }
    else if (value == 4) {
        auto* child_82 = self->field_8.get();
        if (child_82) {
            auto* characters = child_82->characters.get();
            u32 local[2]{};
            exe::function_6EE960(child_82, local, child_82, at<s32>(characters, 0), child_82, characters);
            exe::free(child_82->characters);
            child_82->characters.address = 0;
            at<s32>(child_82, 8) = 0;
            exe::free(child_82);
            self->field_8.address = 0;
        }
    }
    self->field_4 = -1;
}

// 8869D0
void variant_set_number(Object_8* self, float x1) {
    exe::variant_clear(self);
    self->field_4 = 0;
    self->field_8 = x1;
}

// 886A10
void variant_set_string(Object_9* self, String* string) {
    exe::variant_clear(self);
    self->field_4 = 1;
    auto* allocate2 = as<String>(allocate(8u));
    if (!allocate2) {
        self->field_8.address = 0;
        return;
    }
    allocate2->length = 0;
    allocate2->characters.address = 0;
    allocate2->assign(*string);
    self->field_8.address = addressOf(allocate2);
}

// 886B30
void variant_set_pointer(Object_10* self, s32 arg1) {
    exe::variant_clear(self);
    self->field_4 = 4;
    self->field_8 = arg1;
}

// ---- functions whose arguments come in registers
void enter_886900(Cpu& c) { enterPrivate(c, 0, [&] { return MissionLua_RunGlobalScriptFolders(incoming<MissionLua*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionLua_RunScriptFolder), "auto_script", "MissionLua_RunScriptFolder", GAME_MEMBER(MissionLua_RunScriptFolder)},
    {s32(game::exe::fn::script::BSP_MissionLua_RunGlobalScriptFolders), "auto_script", "MissionLua_RunGlobalScriptFolders", enter_886900},
    {EXE_ROW(fn::other::variant_clear_00886920), "auto_script", "variant_clear", GAME_MEMBER(variant_clear)},
    {EXE_ROW(fn::other::variant_set_number_008869d0), "auto_script", "variant_set_number", GAME_MEMBER(variant_set_number)},
    {EXE_ROW(fn::other::variant_set_string_00886a10), "auto_script", "variant_set_string", GAME_MEMBER(variant_set_string)},
    {EXE_ROW(fn::other::variant_set_pointer_00886b30), "auto_script", "variant_set_pointer", GAME_MEMBER(variant_set_pointer)},
};
extern "C" const x32::Fn k3a_00886920 = GAME_MEMBER(variant_clear); extern "C" void k3_00886920(x32::Cpu& c) { k3a_00886920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008869D0 = GAME_MEMBER(variant_set_number); extern "C" void k3_008869D0(x32::Cpu& c) { k3a_008869D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00886A10 = GAME_MEMBER(variant_set_string); extern "C" void k3_00886A10(x32::Cpu& c) { k3a_00886A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00886B30 = GAME_MEMBER(variant_set_pointer); extern "C" void k3_00886B30(x32::Cpu& c) { k3a_00886B30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00886900 = &::game::xscript886370e::enter_886900; extern "C" void k3_00886900(x32::Cpu& c) { k3a_00886900(c); }   // K3 direct target (batch 6: adapter of this module)
