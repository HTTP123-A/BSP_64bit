// xscene8f5670e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8f5670e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene8f5670e {
namespace {
// 8F5670
PropertyTreeLibrary* PropertyTreeLibrary_ConstructAtStorage(PropertyTreeLibrary* self) {
    self->field_0 = kTable_PropertyTreeLibrary;
    self->field_4.field_0 = kTable_PropertyTreeLibrary_;
    self->field_8 = 0;
    std::memset(&self->field_C, 0, 256u);
    return self;
}

// 8F56A0
void PropertyTreeLibrary_Destruct(PropertyTreeLibrary* self) {
    self->field_0 = kTable_PropertyTreeLibrary;
    auto* propertyLibraryMap = &self->field_4;
    exe::PropertyLibraryMap_ClearOwnedBags(propertyLibraryMap);
    propertyLibraryMap->field_0 = kTable_PropertyTreeLibrary_;
    exe::PropertyLibraryMap_ClearOwnedBags(propertyLibraryMap);
}

// 8F67B0
// to polish: 38 places without a name
void CPropTreeLibrary_Load(CPropTreeLibrary* self, s32 arg1) {
    struct { String part; u8 rest[148]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 24) = addressOf(self);
    exe::NativeString_Assign(&string2, arg1);
    at<s32>(&string2, 8) = 0;
    at<s32>(&string2, 12) = 0;
    exe::NativeString_Resize(advance(&string2, 8), 23, 1);
    char* p = pointer<char>(at<s32>(&string2, 12));
    CEnum* cEnum = pointer<CEnum>(at<s32>(&string2, 8));
    if (p) std::memcpy(p, pointer<void>(kText_CPropTreeLibrary_Load), addressOf(advance(cEnum, 1)));
    exe::NativeString_Concat(advance(&string2, 8), advance(&string2, 16), &string2);
    advance(&string2, 16)->destroy();
    if (p) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, advance(cEnum, 1), 1);
    }
    string2.destroy();
    auto* allocate2 = as<SceneTokenizer>(allocate(2104u));
    at<s32>(&string2, 16) = addressOf(allocate2);
    String string{};
    u32 value{};
    SceneTokenizer* construct{};
    if (!allocate2) {
        at<s32>(&string2, 16) = 0;
        construct = nullptr;
        value = 0u;
    }
    else {
        exe::NativeString_Assign(&string, arg1);
        construct = exe::SceneTokenizer_Construct(allocate2, string.length, string.characters, kText_x);
        at<s32>(&string2, 16) = addressOf(construct);
        value = 0u;
    }
    s32 value_0{};
    s32 value_02{};
    Object_9* object2{};
    s32 value_03{};
    for (;;) {
        exe::SceneTokenizer_PeekToken(construct);
        if (construct->field_80A != 0) break;
        auto* object3 = &construct->field_5;
        auto* object4 = advance(object3, 1);
        for (;;) {
            object2 = advance(object3, 1);
            if (object3->field_0 == 0) break;
            object3 = object2;
        }
        const s32 value2 = u8(s32(addressOf(object2) - addressOf(object4)));
        if (object2 == object4 && construct->reported == u8(value2)) break;
        if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(construct), kText_enum) == 0) {
            exe::SceneTokenizer_ConsumeToken(construct);
            auto* token2 = exe::SceneTokenizer_ReadToken(construct);
            auto* object5 = as<Object_11>(advance(&string2, 28));
            do {
                value_03 = token2->field_0;
                object5->items_0[0] = u8(value_03);
                token2 = advance(token2, 1);
                object5 = advance(object5, 1);
            } while (u8(value_03) != 0);
            value = (value & 0xFFFFFF00u) | exe::EnumTable_ContainsName(g_E1867C, value, advance(&string2, 28));
            exe::SceneTokenizer_ExpectToken(construct, s32(game::exe::var::rdata::rdata_CE4D38));
            SceneEnum* constructStorage{};
            if (u8(value) == 0) {
                auto* allocate3 = as<CEnum>(allocate(412u));
                at<s32>(&string2, 8) = addressOf(allocate3);
                if (!allocate3) {
                    constructStorage = nullptr;
                }
                else {
                    constructStorage = exe::CEnum_ConstructStorage(allocate3);
                }
                const s32 value3 = s32(addressOf(constructStorage) - addressOf(advance(&string2, 28))) + 284;
                auto* object = as<Object_11>(advance(&string2, 28));
                do {
                    value_02 = object->items_0[0];
                    at<u8>(object, value3) = u8(value_02);
                    object = advance(object, 1);
                } while (u8(value_02) != 0);
            }
            else {
                constructStorage = exe::EnumTable_ReadWord(g_E1867C, value, advance(&string2, 28));
            }
            exe::SceneEnum_ReadSymbols(constructStorage, construct);
            if (u8(value) == 0) exe::EnumTable_InsertOrReplaceCEnumByName(g_E1867C, value, advance(&string2, 28), constructStorage);
        }
        else if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(construct), kText_properties) == 0) {
            exe::SceneTokenizer_ConsumeToken(construct);
            auto* token = exe::SceneTokenizer_ReadToken(construct);
            auto* object6 = as<Object_11>(advance(&string2, 28));
            do {
                value_0 = token->field_0;
                object6->items_0[0] = u8(value_0);
                token = advance(token, 1);
                object6 = advance(object6, 1);
            } while (u8(value_0) != 0);
            value = (value & 0xFFFFFF00u) | exe::SceneNameHash_ContainsName(g_E18678, value, advance(&string2, 28));
            ScenePropertyBag* allocate4{};
            if (u8(value) == 0) {
                allocate4 = as<ScenePropertyBag>(allocate(276u));
                if (!allocate4) {
                    allocate4 = nullptr;
                }
                else {
                    allocate4->field_0 = kTable_ScenePropertyBag;
                    allocate4->field_4 = kTable_ScenePropertyBag_;
                    allocate4->field_8 = 0;
                    std::memset(&allocate4->field_C, 0, 256u);
                    allocate4->field_110 = 0;
                    allocate4->field_10C = 0;
                }
            }
            else {
                allocate4 = exe::SceneDatabase_LookupNameTableValue(g_E18678, value, advance(&string2, 28));
            }
            exe::ScenePropertyBag_Parse(allocate4, construct, 0, at<s32>(&string2, 24));
            if (u8(value) == 0) {
                string2.length = 0;
                string2.characters.address = 0;
                exe::NativeString_Resize(&string2, s32(std::strlen(as<char>(advance(&string2, 28)))), 1);
                auto* characters = string2.characters.get();
                const s32 length2 = string2.length;
                if (characters) std::memcpy(characters, advance(&string2, 28), u32(length2 + 1));
                exe::SceneNameHash_InsertOrReplace(at<s32>(&string2, 24) + 4, &string2, allocate4);
                if (characters) {
                    auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, length2 + 1, 1);
                }
                construct = pointer<SceneTokenizer>(at<s32>(&string2, 16));
                value = 0u;
            }
        }
    }
    callVirtual(construct, 0 /* write */, {1});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_PropertyTreeLibrary_ConstructAtStorage), "auto_scene", "PropertyTreeLibrary_ConstructAtStorage", GAME_MEMBER(PropertyTreeLibrary_ConstructAtStorage)},
    {EXE_ROW(fn::scene::PropertyTreeLibrary_Destruct), "auto_scene", "PropertyTreeLibrary_Destruct", GAME_MEMBER(PropertyTreeLibrary_Destruct)},
    {EXE_ROW(fn::scene::CPropTreeLibrary_Load), "auto_scene", "CPropTreeLibrary_Load", GAME_MEMBER(CPropTreeLibrary_Load)},
};
extern "C" const x32::Fn k3a_008F5670 = GAME_MEMBER(PropertyTreeLibrary_ConstructAtStorage); extern "C" void k3_008F5670(x32::Cpu& c) { k3a_008F5670(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
