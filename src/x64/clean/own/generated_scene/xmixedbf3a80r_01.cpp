// xmixedbf3a80r_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmixedbf3a80r_calls.h"

namespace game::xmixedbf3a80r {
namespace {
// BF3A80
// to polish: 29 places without a name
Object_2* PhysicalDirectory_GetFileDate(PhysicalDirectory* self, Object_2* object, String* string) {
    if (g_109CEEC->field_78 != 0) {
        object->field_10 = 0;
        object->field_C = 0;
        object->field_8 = 0;
        object->field_4 = 0;
        object->field_0 = 0;
        return object;
    }
    struct { String part; u8 rest[56]; } string2_{};   // 56: GetFileAttributesExA below writes its 36 bytes at +28 (was 40: 16 bytes past the block; tools/checks/row_import_blocks.py)
    String& string2 = string2_.part;
    at<s32>(&string2, 24) = 0;
    at<s32>(&string2, 20) = 0;
    string2.length = 0;
    string2.characters.address = 0;
    string2.assign(*string);
    callVirtual(self, 6 /* ReplacePathIfExists */, {&string2});
    auto* characters = string2.characters.get();
    if (!characters) characters = pointer<char>(game::exe::var::data::data_109DBEC);
    u32 local[2]{};
    s32 value{};
    s32 value2{};
    s32 value3{};
    s32 value4{};
    s32 value5{};
    if (call<s32>(imported(kImport_GetFileAttributesExA), 0, {characters, 0, advance(&string2, 28)}) == 0) {
        auto* characters2 = string->characters.get();
        if (!characters2) characters2 = pointer<char>(game::exe::var::data::data_109DBEC);
        const s32 result = call<s32>(imported(kImport_GetLastError), 0);
        exe::function_4254B0(result, kText_cPhysicalDirectoryX86_GetFileDate_GetFil, characters2, result);
        value3 = at<s32>(&string2, 20);
        value5 = at<s32>(&string2, 24);
        value4 = 0;
        value = 0;
        value2 = 0;
    }
    else {
        call(imported(kImport_FileTimeToSystemTime), 0, {local, advance(&string2, 8)});
        value4 = at<u16>(&string2, 8);
        value = at<u16>(&string2, 10);
        value2 = at<u16>(&string2, 14);
        value3 = at<u16>(&string2, 20) + (at<u16>(&string2, 18) + at<u16>(&string2, 16) * 60) * 60;
        value5 = at<u16>(&string2, 22);
    }
    object->field_0 = value4;
    object->field_4 = value;
    object->field_8 = value2;
    object->field_C = value3;
    auto* characters3 = string2.characters.get();
    object->field_10 = value5;
    if (characters3) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters3, sizedStoragePool, 1);
    }
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::PhysicalDirectory_GetFileDate), "auto_scene", "PhysicalDirectory_GetFileDate", GAME_MEMBER(PhysicalDirectory_GetFileDate)},
};
const bool installed = install(rows);
}  // namespace
}
