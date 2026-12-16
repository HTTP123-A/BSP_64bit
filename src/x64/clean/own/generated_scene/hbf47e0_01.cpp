// by hand: fix_rest, 15.12.2026; the judge: weak
#include "hbf47e0_calls.h"

namespace game::hbf47e0 {
namespace {
// BF47E0
constexpr u32 kAttributeDirectory = 16;

void append(String& text, const String& tail) {
    if (tail.length == 0) return;
    const s32 before = text.length;
    exe::NativeString_Resize(&text, tail.length + before, 1);
    std::memcpy(text.characters.get() + before, tail.characters.get(), u32(tail.length));
}

// 1 file or directory of the search: files with the wanted ending go into the list, directories are searched when wanted
void takeEntry(PhysicalDirectory* self, const FindData& found, s32 path, String* ending, s32 deep, s32 names) {
    const s32 length = s32(std::strlen(found.name));
    if (found.name[0] == '.') return;
    if (found.attributes & kAttributeDirectory) {
        if (u8(deep) == 0) return;
        String name{};
        String inner{};
        exe::NativeString_Assign(&name, found.name);
        callVirtual(self, 5 /* EnumerateNames */, {exe::Path_JoinCanonicalName(&inner, path, &name), ending, deep, names});
        inner.destroy();
        name.destroy();
        return;
    }
    if (u32(length) <= u32(ending->length)) return;
    if (!exe::NativeString_EqualsCStringInsensitive(ending, found.name + (length - ending->length))) return;
    if (exe::stricmp(found.name, kText_MidwayDL_Content) == 0) return;
    String name{};
    String whole{};
    exe::NativeStringVector_Append(names, exe::Path_JoinCanonicalName(&whole, path, exe::NativeString_Assign(&name, found.name)));
    whole.destroy();
    name.destroy();
}

// BF47E0
void PhysicalDirectory_EnumerateNames(PhysicalDirectory* self, s32 path, String* ending, s32 deep, s32 names) {
    String folder{};
    callVirtual(self, 7 /* BuildPath */, {&folder, path});
    if (folder.characters.get()[folder.length - 1] != '\\') exe::NativeString_AppendByte(&folder, '\\');
    String pattern{};
    pattern.assign(folder);
    String all{};
    all.construct("*");
    append(pattern, all);
    all.destroy();
    FindData found{};
    const char* text = pattern.characters ? pattern.characters.get() : pointer<char>(game::exe::var::data::data_109DBEC);
    const s32 search = call<s32>(imported(kImport_FindFirstFileA), 0, {text, &found});
    if (search != -1) {
        do {
            takeEntry(self, found, path, ending, deep, names);
        } while (call<s32>(imported(kImport_FindNextFileA), 0, {search, &found}) != 0);
        call(imported(kImport_FindClose), 0, {search});
    }
    pattern.destroy();
    folder.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::PhysicalDirectory_EnumerateNames), "auto_scene", "PhysicalDirectory_EnumerateNames", GAME_MEMBER(PhysicalDirectory_EnumerateNames)},
};
const bool installed = install(rows);
}  // namespace
}
