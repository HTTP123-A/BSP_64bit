// xscriptbdef80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptbdef80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscriptbdef80e {
namespace {
// BDEF80
void VfsManager_RegisterLuaScriptSuffix(VfsManager* self, String* suffix) {
    exe::NativeStringVector_Append(&self->field_48, suffix);
}

// BDEF90
// to polish: 4 places without a name, block left with break
void VfsManager_AppendLuaScriptOverrides(VfsManager* self, String* string, Ref<String>* to) {
    s32 value{};
    do {
        const s32 reverseFindAnyByte = exe::NativeString_ReverseFindAnyByte(string, s32(game::exe::var::rdata::rdata_CE7898), 0x7fffffff);
        s32 value2 = reverseFindAnyByte != -1 ? reverseFindAnyByte : 0;
        auto* characters = string->characters.get();
        if (!characters) {
            value = -1;
        }
        else {
            const s32 length2 = string->length;
            if (length2 == 0) {
                value = -1;
            }
            else {
                if (value2 >= 0) {
                    if (u32(value2) > u32(length2)) {
                        value = -1;
                        break;
                    }
                }
                else {
                    value2 = 0;
                }
                value = exe::strcspn(characters + value2, s32(game::exe::var::strings::dot)) + value2;
                if (value == string->length) value = -1;
            }
        }
    } while (false);
    String string2{};
    String string3{};
    struct { String part; u8 rest[20]; } string5_{};
    String& string5 = string5_.part;
    do {
        string2.length = 0;
        string2.characters.address = 0;
        string3.length = 0;
        string3.characters.address = 0;
        char* characters2{};
        char* characters3{};
        s32 length3{};
        if (value == -1) {
            if (&string2 == string) break;
            exe::NativeString_Resize(&string2, string->length, 1);
            if (string->length == 0) break;
            length3 = string2.length;
            characters3 = string->characters.get();
            characters2 = string2.characters.get();
        }
        else {
            auto* substring = exe::NativeString_Substring(string, &string5, 0, value);
            string2.assign(*substring);
            string5.destroy();
            auto* characters4 = string->characters.get();
            if (!characters4) characters4 = pointer<char>(game::exe::var::data::data_109CEF0);
            characters3 = characters4 + value;
            s32 value3{};
            if (!characters3) {
                value3 = 0;
            }
            else {
                value3 = s32(std::strlen(as<char>(characters3)));
            }
            exe::NativeString_Resize(&string3, value3, 0);
            characters2 = string3.characters.get();
            if (!characters2) break;
            length3 = string3.length;
        }
        std::memcpy(characters2, characters3, u32(length3));
    } while (false);
    auto* child_48 = self->field_48.get();
    auto* string6 = self->field_48.get() + self->field_4C;
    u32 value4 = 0x1000000u;
    String string4{};
    for (; child_48 != string6; ++child_48) {
        string4.length = 0;
        string4.characters.address = 0;
        exe::NativeString_Resize(&string4, 1, 1);
        auto* characters5 = string4.characters.get();
        const s32 length4 = string4.length;
        if (characters5) std::memcpy(characters5, pointer<void>(game::exe::var::rdata::rdata_CE7890), u32(length4 + 1));
        exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(&string2, advance(&string5, 16), &string4), advance(&string5, 8), child_48), &string5, &string3);
        advance(&string5, 8)->destroy();
        advance(&string5, 16)->destroy();
        if (characters5) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters5, length4 + 1, 1);
        }
        if (callVirtual<bool>(self, 2, {&string5})) {
            exe::NativeStringVector_Append(to, &string5);
            if (value4 >> 24 != 0u) {
                const s32 dataOrEmpty = exe::NativeString_DataOrEmpty(string);
                exe::function_4254B0(dataOrEmpty, kText_Content_file_name_for_s, dataOrEmpty);
                value4 &= 0xFFFFFFu;
            }
            auto* characters6 = string5.characters.get();
            if (!characters6) characters6 = pointer<char>(game::exe::var::data::data_109CEF0);
            exe::function_4254B0(characters6, kText_s, characters6);
        }
        string5.destroy();
    }
    string3.destroy();
    string2.destroy();
}

// BE4530
void FileType_InitializeDescriptor(FileType* self) {
    if (g_109DB54 != 0) return;
    g_109DB54 = 1;
    self->field_8 = kText_cFile;
    exe::TypeInfo_InitializeRoot(game::exe::var::scene::rootTypeId);
    self->field_4 = g_109DB84;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    self->field_0 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_VfsManager_RegisterLuaScriptSuffix), "auto_script", "VfsManager_RegisterLuaScriptSuffix", GAME_MEMBER(VfsManager_RegisterLuaScriptSuffix)},
    {EXE_ROW(fn::script::BSP_VfsManager_AppendLuaScriptOverrides), "auto_script", "VfsManager_AppendLuaScriptOverrides", GAME_MEMBER(VfsManager_AppendLuaScriptOverrides)},
    {EXE_ROW(fn::script::BSP_FileType_InitializeDescriptor), "auto_script", "FileType_InitializeDescriptor", GAME_MEMBER(FileType_InitializeDescriptor)},
};
extern "C" const x32::Fn k3a_00BDEF90 = GAME_MEMBER(VfsManager_AppendLuaScriptOverrides); extern "C" void k3_00BDEF90(x32::Cpu& c) { k3a_00BDEF90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDEF80 = GAME_MEMBER(VfsManager_RegisterLuaScriptSuffix); extern "C" void k3_00BDEF80(x32::Cpu& c) { k3a_00BDEF80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE4530 = GAME_MEMBER(FileType_InitializeDescriptor); extern "C" void k3_00BE4530(x32::Cpu& c) { k3a_00BE4530(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
