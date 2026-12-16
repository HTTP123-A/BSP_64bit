// xscene8f0700e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8f0700e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene8f0700e {
namespace {
// 8F0700
SceneProperty* SceneProperty_AssignValueFrom(SceneProperty* self, Object_4* actualSource) {
    const s32 type = self->type;
    switch (type) {
    case 0: case 4: {
        self->field_C.field_0 = actualSource->field_C.field_0;
        return self;
    }
    case 1: {
        self->field_C.field_0 = actualSource->field_C.field_0;
        return self;
    }
    case 2: {
        auto* object = &self->field_C;
        exe::TMPL_FreeAndClear(object);
        object->field_0 = exe::NativeString_Duplicate(actualSource->field_C.field_0);
        return self;
    }
    case 3: {
        part<u8>(self->field_C.field_0, 0) = part<u8>(actualSource->field_C.field_0, 0);
        return self;
    }
    case 5: {
        exe::ReferencePayload_CopyRawStorage(&self->bytes, &actualSource->field_18);
        return self;
    }
    case 7: {
        auto* object2 = &actualSource->field_C;
        self->field_C.field_0 = actualSource->field_C.field_0;
        self->text = object2->field_4;
        self->field_14 = object2->field_8;
        return self;
    }
    case 8: case 9: case 10: case 11: {
        exe::SceneProperty_CopyArrayBlock(advance(self, 32), &actualSource->field_20);
        return self;
    }
    default: {
        return self;
    }
    }
}

// 8F0800
// to polish: 2 places without a name
CString* skip_native_scene_group(SceneTokenizer* sceneTokenizer) {
    exe::SceneTokenizer_ExpectToken(sceneTokenizer, s32(game::exe::var::rdata::rdata_CE4D38));
    s32 value = 1;
    Object_7* object{};
    Object_7* object2{};
    Object_7* object3{};
    for (;;) {
        auto* stricmp = exe::stricmp(exe::SceneTokenizer_ReadToken(sceneTokenizer), s32(game::exe::var::rdata::rdata_CE4CD4));
        if (!stricmp) {
            --value;
        }
        else if (!exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(sceneTokenizer), s32(game::exe::var::rdata::rdata_CE55BC))) {
            exe::SceneTokenizer_ConsumeToken(sceneTokenizer);
            bool leave = false;
            for (;;) {
                stricmp = exe::SceneTokenizer_PeekToken(sceneTokenizer);
                if (sceneTokenizer->field_80A != 0) {
                    leave = true;
                    break;
                }
                object2 = &sceneTokenizer->field_5;
                object = advance(object2, 1);
                for (;;) {
                    object3 = advance(object2, 1);
                    if (object2->field_0 == 0) break;
                    object2 = object3;
                }
                stricmp = pointer<CString>(s32(addressOf(object3) - addressOf(object)));
                if (object3 == object && sceneTokenizer->reported == u8(addressOf(stricmp))) {
                    leave = true;
                    break;
                }
                if (!exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(sceneTokenizer), s32(game::exe::var::rdata::rdata_CE5698))) break;
                exe::SceneTokenizer_ReadToken(sceneTokenizer);
            }
            if (!leave) stricmp = exe::SceneTokenizer_ConsumeToken(sceneTokenizer);
        }
        else {
            stricmp = exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(sceneTokenizer), s32(game::exe::var::rdata::rdata_CE4D38));
            if (!stricmp) {
                stricmp = exe::SceneTokenizer_ConsumeToken(sceneTokenizer);
                ++value;
            }
        }
        if (value == 0) return stricmp;
    }
}

// 8F0B00
s32 SceneEnumTable_FindNameByValue(SceneEnumTable* self, s32 arg1) {
    auto* object = &self->field_8;
    u32 value = 0u;
    Object_11* child_0{};
    for (;;) {
        child_0 = object->field_0.get();
        bool leave = false;
        while (child_0) {
            if (child_0->field_8 == arg1) {
                leave = true;
                break;
            }
            child_0 = child_0->field_C.get();
        }
        if (leave) break;
        ++value;
        object = advance(object, 4);
        if (value >= 64u) return 0;
    }
    const s32 value_4 = child_0->field_4;
    if (value_4 != 0) return value_4;
    return s32(game::exe::var::data::emptyPropertyName);
}

// 8F0D80
s32 SceneEnumDecl_FindNameByValue(SceneEnumDecl* self, s32 arg1) {
    struct { PropertyHash64Iterator part; u8 rest[4]; } propertyHash64Iterator_{};
    PropertyHash64Iterator& propertyHash64Iterator = propertyHash64Iterator_.part;
    propertyHash64Iterator.field_0.address = addressOf(&self->field_4);
    exe::PropertyHash64Iterator_Begin(&propertyHash64Iterator);
    auto* child_4 = propertyHash64Iterator.field_4.get();
    if (!child_4) return 0;
    while (child_4->field_8 != arg1) {
        exe::PropertyHash64Iterator_NextCopy(&propertyHash64Iterator);
        child_4 = propertyHash64Iterator.field_4.get();
        if (!child_4) return 0;
    }
    const s32 value_4 = child_4->field_4;
    if (value_4 != 0) return value_4;
    return s32(game::exe::var::data::emptyPropertyName);
}

// 8F0DF0
s32 SceneProperty_GetStringValue(SceneProperty* self) {
    const s32 type = self->type;
    if (type == 2) return self->field_C.field_0;
    if (type == 4) return exe::SceneEnumDecl_FindNameByValue(self->sceneEnumDecl_28, self->field_C.field_0);
    const s32 enumDeclaration = self->enumDeclaration;
    if (enumDeclaration != 0) return enumDeclaration;
    return s32(game::exe::var::strings::empty);
}

// 8F1790
// to polish: 3 places without a name
s32 function_8F1790(Object_15* self, s32 extra, s32 arg1) {
    s32 value = extra - s32(addressOf(self));
    const s32 value2 = value >> 2;
    if (value2 <= 1) return value2;
    for (;;) {
        const s32 value3 = at<s32>(self, value + -4);
        at<s32>(self, value + -4) = self->field_0;
        exe::function_8F01E0(self, 0, value - 4 >> 2, value3, arg1);
        value -= 4;
        const s32 value4 = value >> 2;
        if (value4 <= 1) return value4;
    }
}

// 8F17E0
// to polish: 2 places without a name
void EnumTable_InsertOrReplaceCEnum(EnumTable* self, String* string, String* string2) {
    Object_18& local = argumentObject<Object_18>(1);
    auto* child_0 = local.field_0.get();
    auto* node = exe::EnumTable_FindNode(self, child_0, &local);
    if (node) {
        auto* child_8 = node->field_8.get();
        if (child_8) {
            callVirtual(child_8, 0, {1});
            node->field_8.address = 0;
        }
        node->field_8.address = local.field_4.address;
        return;
    }
    auto* allocate14h = exe::EnumNodePool_Allocate14h(game::exe::var::enumTableNodePool::object);
    if (!allocate14h) {
        allocate14h = nullptr;
    }
    else {
        allocate14h->length = 0;
        allocate14h->characters.address = 0;
    }
    allocate14h->assign(*child_0);
    at<s32>(allocate14h, 8) = local.field_4.address;
    auto* child_02 = local.field_0.get();
    at<s32>(allocate14h, 12) = self->items_8[s32(addressOf(child_02))].address;
    self->items_8[s32(addressOf(child_02))].address = addressOf(allocate14h);
    ++self->field_4;
}

// 8F18B0
// to polish: 7 places without a name
bool PropertyMap_RenameKey(PropertyMap* self, String* string, String* string2) {
    Object_21 local{};
    local.field_0.address = addressOf(string2);
    auto* child_0 = local.field_0.get();
    if (exe::NativeString_EqualsInsensitive(string, child_0)) return true;
    if (!exe::PropertyMap_FindBorrowedKeyNode(self, child_0, &local)) {
        auto* borrowedKeyNode = exe::PropertyMap_FindBorrowedKeyNode(self, string, &local);
        if (borrowedKeyNode) {
            auto* child_02 = local.field_0.get();
            auto* size = self->size[s32(addressOf(child_02))].get();
            s32 bucket{};
            if (size != borrowedKeyNode) {
                for (;;) {
                    String* string3 = pointer<String>(at<s32>(size, 12));
                    if (string3 == borrowedKeyNode) break;
                    size = string3;
                }
                if (size) {
                    at<s32>(size, 12) = at<s32>(borrowedKeyNode, 12);
                    bucket = exe::PropertyKey_ComputeBucket(child_0);
                    at<s32>(borrowedKeyNode, 12) = self->size[bucket].address;
                    self->size[bucket].address = addressOf(borrowedKeyNode);
                    exe::NativeString_AssignHeader(borrowedKeyNode, child_0);
                    return true;
                }
            }
            self->size[s32(addressOf(child_02))].address = at<s32>(borrowedKeyNode, 12);
            bucket = exe::PropertyKey_ComputeBucket(child_0);
            at<s32>(borrowedKeyNode, 12) = self->size[bucket].address;
            self->size[bucket].address = addressOf(borrowedKeyNode);
            exe::NativeString_AssignHeader(borrowedKeyNode, child_0);
            return true;
        }
    }
    return false;
}

// 8F2260
// to polish: 3 places without a name
String* ScenePropertyBag_Find(ScenePropertyBag* self, String* name) {
    Object_21 local{};
    local.field_0.address = addressOf(name);
    auto* child_0 = local.field_0.get();
    const s32 strchr = exe::strchr(child_0, 46);
    String string{};
    if (strchr != 0) {
        Object_23* object = pointer<Object_23>(strchr - s32(addressOf(child_0)));
        std::memcpy(pointer<void>(game::exe::var::data::data_F89658), child_0, addressOf(object));
        object->field_F89658 = 0;
        exe::NativeString_Assign(&string, &g_F89658);
        auto* borrowedKeyNode = exe::PropertyMap_FindBorrowedKeyNode(&self->field_4, &string, &local);
        String* child_02{};
        if (!borrowedKeyNode) {
            part<u8>(local.field_0, 0) = 0;
            child_02 = local.field_0.get();
        }
        else {
            child_02 = pointer<String>(at<s32>(borrowedKeyNode, 8));
            part<u8>(local.field_0, 0) = 1;
        }
        string.destroy();
        if (part<u8>(local.field_0, 0) != 0 && child_02->characters.get() == pointer<char>(0x6)) {
            return exe::ScenePropertyBag_Find(at<s32>(child_02, 12), strchr + 1);
        }
        return nullptr;
    }
    exe::NativeString_Assign(&string, child_0);
    auto* borrowedKeyNode2 = exe::PropertyMap_FindBorrowedKeyNode(&self->field_4, &string, &local);
    String* child_03{};
    s32 value{};
    if (!borrowedKeyNode2) {
        child_03 = local.field_0.get();
        value = 0;
    }
    else {
        child_03 = pointer<String>(at<s32>(borrowedKeyNode2, 8));
        value = 1;
    }
    auto* string2 = u8(value) != 0 ? child_03 : nullptr;
    string.destroy();
    return string2;
}

// 8F23E0
// to polish: 3 places without a name
void ScenePropertyBag_AssignExistingFrom(ScenePropertyBag* self, s32 arg1) {
    auto* allocate2 = as<ScenePropertyBag>(allocate(12u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = arg1 + 4;
        exe::ScenePropertyBag_IteratorBegin(allocate2);
    }
    auto* propertyMap = &self->field_4;
    Object_21 local{};
    String string{};
    String* string2{};
    while (allocate2->field_4.allocator) {
        const s32 iteratorKeyCString = exe::ScenePropertyBag_IteratorKeyCString(allocate2);
        string.length = 0;
        string.characters.address = 0;
        exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(iteratorKeyCString)))), 1);
        auto* characters = string.characters.get();
        const s32 length2 = string.length;
        if (characters) std::memcpy(characters, pointer<void>(iteratorKeyCString), u32(length2 + 1));
        auto* borrowedKeyNode = exe::PropertyMap_FindBorrowedKeyNode(propertyMap, &string, &local);
        s32 value{};
        if (!borrowedKeyNode) {
            value = 0;
        }
        else {
            string2 = pointer<String>(at<s32>(borrowedKeyNode, 8));
            value = 1;
        }
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
        if (u8(value) != 0) {
            if (string2->characters.get() == pointer<char>(0x6)) {
                exe::ScenePropertyBag_AssignExistingFrom(at<s32>(string2, 12), allocate2->field_4.allocator->field_8->field_C.field_0);
            }
            else {
                exe::SceneProperty_AssignValueFrom(string2, allocate2->field_4.allocator->field_8);
            }
        }
        exe::ScenePropertyBag_IteratorNext(allocate2);
    }
    exe::free(allocate2);
}

// 8F2850
// to polish: 2 places without a name
void EnumSymbolMap_InsertWord(EnumSymbolMap* self, String* string, String* string2) {
    Object_27& local = argumentObject<Object_27>(1);
    auto* child_0 = local.field_0.get();
    auto* node = exe::EnumSymbol_FindNode(self, child_0, &local);
    if (node) {
        node->field_8.address = local.field_4.address;
        return;
    }
    auto* allocate14h = exe::EnumNodePool_Allocate14h(game::exe::var::enumSymbolNodePool::object);
    if (!allocate14h) {
        allocate14h = nullptr;
    }
    else {
        allocate14h->length = 0;
        allocate14h->characters.address = 0;
    }
    allocate14h->assign(*child_0);
    at<s32>(allocate14h, 8) = local.field_4.address;
    auto* child_02 = local.field_0.get();
    at<s32>(allocate14h, 12) = self->items_8[s32(addressOf(child_02))].address;
    self->items_8[s32(addressOf(child_02))].address = addressOf(allocate14h);
    ++self->field_4;
}

// 8F28F0
// to polish: 6 places without a name
void PropertyMap_InsertOrReplaceNode_Provisional(PropertyMap* self, String* string, String* string2) {
    Object_21& local = argumentObject<Object_21>(1);
    auto* child_0 = local.field_0.get();
    auto* borrowedKeyNode = exe::PropertyMap_FindBorrowedKeyNode(self, child_0, &local);
    if (borrowedKeyNode) {
        String* string3 = pointer<String>(at<s32>(borrowedKeyNode, 8));
        if (string3) {
            callVirtual(string3, 0, {1});
            at<s32>(borrowedKeyNode, 8) = 0;
        }
        at<s32>(borrowedKeyNode, 8) = local.field_4.address;
        return;
    }
    auto* allocate14h = exe::EnumNodePool_Allocate14h(game::exe::var::data::data_E175B0);
    if (!allocate14h) {
        allocate14h = nullptr;
    }
    else {
        allocate14h->length = 0;
        allocate14h->characters.address = 0;
    }
    allocate14h->assign(*child_0);
    at<s32>(allocate14h, 8) = local.field_4.address;
    auto* child_02 = local.field_0.get();
    at<s32>(allocate14h, 12) = self->size[s32(addressOf(child_02))].address;
    self->size[s32(addressOf(child_02))].address = addressOf(allocate14h);
    ++self->head;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SceneProperty_AssignValueFrom), "auto_scene", "SceneProperty_AssignValueFrom", GAME_MEMBER(SceneProperty_AssignValueFrom)},
    {EXE_ROW(fn::scene::skip_native_scene_group), "auto_scene", "skip_native_scene_group", GAME_STDCALL(skip_native_scene_group)},
    {EXE_ROW(fn::scene::SceneEnumTable_FindNameByValue), "auto_scene", "SceneEnumTable_FindNameByValue", GAME_MEMBER(SceneEnumTable_FindNameByValue)},
    {EXE_ROW(fn::other::BSP_SceneEnumDecl_FindNameByValue), "auto_scene", "SceneEnumDecl_FindNameByValue", GAME_MEMBER(SceneEnumDecl_FindNameByValue)},
    {EXE_ROW(fn::sceneProperty::getStringValue), "auto_scene", "SceneProperty_GetStringValue", GAME_MEMBER(SceneProperty_GetStringValue)},
    {EXE_ROW(fn::scene::function_8F1790), "auto_scene", "function_8F1790", GAME_REGISTERS(function_8F1790)},
    {EXE_ROW(fn::other::BSP_EnumTable_InsertOrReplaceCEnum), "auto_scene", "EnumTable_InsertOrReplaceCEnum", GAME_MEMBER(EnumTable_InsertOrReplaceCEnum)},
    {EXE_ROW(fn::other::BSP_PropertyMap_RenameKey), "auto_scene", "PropertyMap_RenameKey", GAME_MEMBER(PropertyMap_RenameKey)},
    {EXE_ROW(fn::scenePropertyBag::find), "auto_scene", "ScenePropertyBag_Find", GAME_MEMBER(ScenePropertyBag_Find)},
    {EXE_ROW(fn::other::BSP_ScenePropertyBag_AssignExistingFrom), "auto_scene", "ScenePropertyBag_AssignExistingFrom", GAME_MEMBER(ScenePropertyBag_AssignExistingFrom)},
    {EXE_ROW(fn::other::BSP_EnumSymbolMap_InsertWord), "auto_scene", "EnumSymbolMap_InsertWord", GAME_MEMBER(EnumSymbolMap_InsertWord)},
    {EXE_ROW(fn::other::BSP_PropertyMap_InsertOrReplaceNode_Provisional), "auto_scene", "PropertyMap_InsertOrReplaceNode_Provisional", GAME_MEMBER(PropertyMap_InsertOrReplaceNode_Provisional)},
};
extern "C" const x32::Fn k3a_008F0700 = GAME_MEMBER(SceneProperty_AssignValueFrom); extern "C" void k3_008F0700(x32::Cpu& c) { k3a_008F0700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F0D80 = GAME_MEMBER(SceneEnumDecl_FindNameByValue); extern "C" void k3_008F0D80(x32::Cpu& c) { k3a_008F0D80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F0DF0 = GAME_MEMBER(SceneProperty_GetStringValue); extern "C" void k3_008F0DF0(x32::Cpu& c) { k3a_008F0DF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F17E0 = GAME_MEMBER(EnumTable_InsertOrReplaceCEnum); extern "C" void k3_008F17E0(x32::Cpu& c) { k3a_008F17E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F18B0 = GAME_MEMBER(PropertyMap_RenameKey); extern "C" void k3_008F18B0(x32::Cpu& c) { k3a_008F18B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F2260 = GAME_MEMBER(ScenePropertyBag_Find); extern "C" void k3_008F2260(x32::Cpu& c) { k3a_008F2260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F23E0 = GAME_MEMBER(ScenePropertyBag_AssignExistingFrom); extern "C" void k3_008F23E0(x32::Cpu& c) { k3a_008F23E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F2850 = GAME_MEMBER(EnumSymbolMap_InsertWord); extern "C" void k3_008F2850(x32::Cpu& c) { k3a_008F2850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F28F0 = GAME_MEMBER(PropertyMap_InsertOrReplaceNode_Provisional); extern "C" void k3_008F28F0(x32::Cpu& c) { k3a_008F28F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
