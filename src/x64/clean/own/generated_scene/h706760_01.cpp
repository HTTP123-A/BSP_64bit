// by hand: fix_scene, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h706760_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h706760 {
namespace {
// 706760
// to polish: block left with break, long
void MessageManager_LoadMessageMap(MessageManager* self, String* name, s32 side) {
    String string{};
    string.construct(pointer<char>(game::exe::var::rdata::rdata_CF828C));
    auto* characters = string.characters.get();
    String string2{};
    String string5{};
    exe::NativeString_ConcatInt(exe::NativeString_Concat(name, &string5, &string), &string2, side);
    string5.destroy();
    if (characters) {
        void* p = pointer<void>(string.length + 1);
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters, p, 1);
    }
    const s32 value_68 = self->field_68;
    void* p2 = &self->field_64;
    struct { String part; u8 rest[4]; } string10_{};
    String& string10 = string10_.part;
    auto* find = exe::NativeStringSet_Find(p2, &string10, &string2);
    ::game::checked::checkIteratorOwner(part<u32>(*find, 0), addressOf(p2));
    if (find->field_4 == value_68) {
        auto* singleton = exe::ProfileHintsOwner_GetSingleton(0);
        String string3{};
        struct { String part; u8 rest[1]; } string4_{};
        String& string4 = string4_.part;
        String string6{};
        String string7{};
        String string8{};
        String string9{};
        if (singleton->field_8 == 2) {
            exe::NativeString_Assign(&string4, exe::GameSettings_GetLanguageName(game::exe::var::settingsObject));
            string10.length = 0;
            string10.characters.address = 0;
            at<s32>(&string10, 8) = 0;
            exe::GameSettings_CollectLanguageNames(&string10);
            auto* characters2 = string10.characters.get();
            struct { FileBlock part; u8 rest[24]; } fileBlock_{};
            FileBlock& fileBlock = fileBlock_.part;
            s32 stricmp{};
            while (characters2) {
                String* string11 = pointer<String>(string10.length + s32(addressOf(characters2)) * 8 - 8);
                string.length = 0;
                string.characters.address = 0;
                char* characters3{};
                if (&string == string11) {
                    characters3 = nullptr;
                }
                else {
                    exe::NativeString_Resize(&string, string11->length, 1);
                    if (string11->length != 0) std::memcpy(string.characters.get(), string11->characters.get(), u32(string.length));
                    characters3 = string.characters.get();
                    characters2 = string10.characters.get();
                }
                if (characters2) {
                    FileBlock* length2 = pointer<FileBlock>(string10.length);
                    char* p3 = pointer<char>(at<s32>(length2, s32(addressOf(characters2)) * 8 + -4));
                    if (p3) {
                        void* p4 = pointer<void>(at<s32>(length2, s32(addressOf(characters2)) * 8 + -8) + 1);
                        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(p3), p3, p4, 1);
                        characters2 = string10.characters.get();
                    }
                    string10.characters.address = addressOf(characters2 - 1);
                }
                auto* p5 = characters3 ? characters3 : pointer<char>(game::exe::var::data::data_E19AC3);
                bool leave = false;
                do {
                    exe::GameSettings_SelectLanguageByName(game::exe::var::settingsObject, 0, p5);
                    if (string.length == 0) {
                        stricmp = string4.length != 0 ? -1 : 0;
                    }
                    else {
                        if (string4.length == 0) break;
                        stricmp = exe::stricmp(characters3, string4.characters);
                    }
                    if (stricmp == 0) {
                        leave = true;
                        break;
                    }
                } while (false);
                if (!leave) {
                    string3.length = 0;
                    string3.characters.address = 0;
                    exe::NativeString_Resize(&string3, 1, 1);
                    auto* characters4 = string3.characters.get();
                    FileBlock* length3 = pointer<FileBlock>(string3.length);
                    if (characters4) std::memcpy(characters4, pointer<void>(game::exe::var::rdata::rdata_CE7890), addressOf(&length3->field_1));
                    exe::FileBlock_Construct(&fileBlock, exe::NativeString_Concat(exe::NativeString_Concat(&string, &string7, &string3), &string6, &string2), 1);
                    string6.destroy();
                    string7.destroy();
                    if (characters4) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters4, &length3->field_1, 1);
                    exe::MessageManager_LoadActorsAndMessages(self, 1, exe::MessageMap_BuildPath(&string8, name), s32(game::exe::var::rdata::rdata_CFD2A4), side);
                    string8.destroy();
                    exe::MessageManager_LoadActorsAndMessages(self, 0, exe::MessageMap_BuildPath(&string9, name), s32(game::exe::var::rdata::rdata_CFD2A0), side);
                    string9.destroy();
                    exe::FileBlock_Destroy(&fileBlock);
                    characters3 = string.characters.get();
                }
                if (characters3) {
                    void* p6 = pointer<void>(string.length + 1);
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters3, p6, 1);
                }
                characters2 = string10.characters.get();
            }
            auto* characters5 = string4.characters.get();
            auto* p7 = characters5 ? characters5 : pointer<char>(game::exe::var::data::data_E19AC3);
            exe::GameSettings_SelectLanguageByName(game::exe::var::settingsObject, 0, p7);
            exe::NativeStringVector_Resize(&string10, 0);
            exe::free(string10.length);
            if (characters5) {
                void* p8 = pointer<void>(string4.length + 1);
                exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters5, p8, 1);
            }
        }
        exe::NativeString_Assign(&string4, kText_DL_Content_0000062);
        const s32 value = exe::Profile_OwnsContentId(g_E188A8 + 1616, &string4);
        string4.destroy();
        auto* allocate2 = as<FileBlock>(allocate(28u));
        string.length = addressOf(allocate2);
        Object_6* construct{};
        bool yes{};
        if (u8(value) == 0) {
            u32 value2{};
            if (!allocate2) {
                value2 = 0u;
                construct = nullptr;
            }
            else {
                exe::NativeString_Assign(&string4, s32(game::exe::var::rdata::rdata_CE7890));
                construct = exe::FileBlock_Construct(allocate2, exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Assign(&string10, exe::GameSettings_GetLanguageName(game::exe::var::settingsObject)), &string3, &string4), &string6, &string2), 1);
                value2 = 240u;
            }
            if (s8(value2) < 0) {
                auto* characters6 = string6.characters.get();
                value2 &= 0x7Fu;
                if (characters6) {
                    void* p9 = pointer<void>(string6.length + 1);
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters6), characters6, p9, 1);
                }
            }
            if (value2 & 0x40u) {
                auto* characters7 = string3.characters.get();
                value2 &= 0xBFu;
                if (characters7) {
                    void* p10 = pointer<void>(string3.length + 1);
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters7), characters7, p10, 1);
                }
            }
            if (value2 & 0x20u) {
                auto* characters8 = string10.characters.get();
                value2 &= 0xDFu;
                if (characters8) {
                    void* p11 = pointer<void>(string10.length + 1);
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters8), characters8, p11, 1);
                }
            }
            yes = !(value2 & 0x10u);
        }
        else {
            u32 value3{};
            if (!allocate2) {
                value3 = 0u;
                construct = nullptr;
            }
            else {
                exe::NativeString_Assign(&string4, s32(game::exe::var::rdata::rdata_CE7890));
                construct = exe::FileBlock_Construct(allocate2, exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Assign(&string7, kText_englishauthentic), &string8, &string4), &string9, &string2), 1);
                value3 = 15u;
            }
            if (value3 & 8) {
                auto* characters9 = string9.characters.get();
                value3 &= 0xF7u;
                if (characters9) {
                    void* p12 = pointer<void>(string9.length + 1);
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters9), characters9, p12, 1);
                }
            }
            if (value3 & 4) {
                auto* characters10 = string8.characters.get();
                value3 &= 0xFBu;
                if (characters10) {
                    void* p13 = pointer<void>(string8.length + 1);
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters10), characters10, p13, 1);
                }
            }
            if (value3 & 2) {
                auto* characters11 = string7.characters.get();
                value3 &= 0xFDu;
                if (characters11) {
                    void* p14 = pointer<void>(string7.length + 1);
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters11), characters11, p14, 1);
                }
            }
            yes = !(value3 & 1);
        }
        if (!yes) string4.destroy();
        exe::STL_NativeStringSetCI_Insert(&self->field_64, &string4, &string2);
        exe::MessageManager_LoadActorsAndMessages(self, 1, exe::MessageMap_BuildPath(&string4, name), s32(game::exe::var::rdata::rdata_CFD2A4), side);
        string4.destroy();
        if (construct) callVirtual(construct, 1, {1});
    }
    string2.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::messageManager::loadMessageMap), "auto_scene", "MessageManager_LoadMessageMap", GAME_MEMBER(MessageManager_LoadMessageMap)},
};
extern "C" const x32::Fn k3a_00706760 = GAME_MEMBER(MessageManager_LoadMessageMap); extern "C" void k3_00706760(x32::Cpu& c) { k3a_00706760(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
