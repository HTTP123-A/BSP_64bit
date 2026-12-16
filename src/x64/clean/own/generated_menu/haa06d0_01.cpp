// by hand: fix_menu, 15.12.2026; the judge: weak
#include "haa06d0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::haa06d0 {
namespace {
// AA06D0
// to polish: 14 places without a name
void Localization_ReloadTables(Localization* self, void* to) {
    if (self->field_4014 != 0 && u8(addressOf(to)) == 0) return;
    String string2{};
    exe::NativeString_Assign(&string2, kText_lockit);
    const s32 value_4018 = self->field_4018;
    if (value_4018 != 0) {
        char* length2 = pointer<char>(string2.length);
        exe::NativeString_Resize(&string2, length2 + value_4018, 1);
        std::memcpy(string2.characters.get() + s32(addressOf(length2)), pointer<void>(self->field_401C), u32(value_4018));
    }
    String string4{};
    exe::NativeString_Assign(&string4, kText_lan);
    char* length3 = pointer<char>(string4.length);
    auto* characters = string4.characters.get();
    if (length3) {
        char* length4 = pointer<char>(string2.length);
        exe::NativeString_Resize(&string2, length3 + s32(addressOf(length4)), 1);
        std::memcpy(string2.characters.get() + s32(addressOf(length4)), characters, addressOf(length3));
    }
    if (characters) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters, length3 + 1, 1);
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 12) = 0;
    at<s32>(&string, 8) = addressOf(to);
    string.length = 0;
    string.characters.address = 0;
    if (&string != &string2) {
        characters = pointer<char>(string2.length);
        exe::NativeString_Resize(&string, characters, 1);
        if (characters) std::memcpy(string.characters.get(), string2.characters.get(), u32(string.length));
    }
    exe::Localization_ParseTableFile(self, characters, string.length, string.characters, at<s32>(&string, 8), at<s32>(&string, 12));
    char* p = nullptr;
    bool leave = false;
    String string3{};
    String string5{};
    do {
        exe::NativeString_FromInt(&string3, p);
        exe::NativeString_Concat(&string2, &string4, &string3);
        if (!exe::VFS_ResolveExistingName(g_109CEEC, &string4)) {
            leave = true;
            break;
        }
        at<s32>(&string, 12) = 1;
        at<s32>(&string, 8) = addressOf(to);
        auto* concat = exe::NativeString_Concat(&string2, &string5, &string3);
        string.length = 0;
        string.characters.address = 0;
        string.assign(*concat);
        exe::Localization_ParseTableFile(self, p, string.length, string.characters, at<s32>(&string, 8), at<s32>(&string, 12));
        string5.destroy();
        string4.destroy();
        string3.destroy();
        ++p;
    } while (s32(addressOf(p)) < 99);
    char* characters2{};
    if (!leave) {
        characters2 = string2.characters.get();
        if (!characters2) return;
        at<s32>(&string, 12) = 1;
        at<s32>(&string, 8) = string2.length + 1;
    }
    else {
        string4.destroy();
        string3.destroy();
        characters2 = string2.characters.get();
        if (!characters2) return;
        at<s32>(&string, 12) = 1;
        void* p2 = pointer<void>(string2.length + 1);
        at<s32>(&string, 8) = addressOf(p2);
    }
    auto* singleton = exe::SizedStoragePool_GetSingleton(0);
    exe::SizedStoragePool_ReturnBlock(singleton, characters2, at<s32>(&string, 8), at<s32>(&string, 12));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::localization::reloadTables), "auto_menu", "Localization_ReloadTables", GAME_MEMBER(Localization_ReloadTables)},
};
extern "C" const x32::Fn k3a_00AA06D0 = GAME_MEMBER(Localization_ReloadTables); extern "C" void k3_00AA06D0(x32::Cpu& c) { k3a_00AA06D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
