// xscenebe9f00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebe9f00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebe9f00e {
namespace {
// BE9F00
void StructuredReader_DestroyNameStack(StructuredReader* self) {
    exe::destroyArray(self, 8, 10, kFunction_NativeString_DestroyStorage);
}

// BEA010
s32 StructuredNodeHandle_ReadString(StructuredNodeHandle* self, s32 arg1) {
    exe::StructuredNode_ReadString(self->structuredNode_0, arg1);
    return arg1;
}

// BEA150
StructuredReader* StructuredReader_Construct(StructuredReader* self) {
    exe::StreamReader_Construct(self);
    auto* object = &self->field_10;
    exe::function_BF7CD1(object, 8, 10, kFunction_NativeStringHeader_InitializeEmpty, kFunction_NativeString_DestroyStorage);
    object->field_50 = 0;
    self->field_64 = -1;
    self->field_68 = 0;
    self->field_6C = 0;
    return self;
}

// BEA380
StructuredNode* StructuredNode_ConstructRoot(StructuredNode* self, StreamReader* streamReader) {
    self->streams = kTable_LogicalTextureBase;
    Object_8 local{};
    local.structuredNode_4.address = addressOf(self);
    self->strings = 1;
    auto* string = &self->field_10;
    self->streams = kTable_StructuredNode;
    self->streamReader_8.address = addressOf(streamReader);
    self->field_C = 0;
    string->length = 0;
    string->characters.address = 0;
    self->field_18 = 0;
    local.field_0 = 1000;
    auto* stringAndDebit = exe::StreamReader_ReadStringAndDebit(streamReader, &local.field_8, &local);
    string->assign(*stringAndDebit);
    local.field_8.destroy();
    const s32 dwordSlot34AndDebit = exe::StreamReader_ReadDwordSlot34AndDebit(streamReader, &local);
    self->field_1C = dwordSlot34AndDebit;
    self->field_20 = dwordSlot34AndDebit;
    auto* streamReader_8 = self->streamReader_8.get();
    const s32 value_50 = streamReader_8->field_10.field_50;
    auto* object = &streamReader_8->field_10;
    auto* string2 = as<String>(advance(object, value_50 * 8));
    object->field_50 = value_50 + 1;
    string2->assign(*string);
    return self;
}

// BEA700
Ref<StructuredNode>* StructuredReader_CreateRoot(StructuredReader* self, Ref<StructuredNode>* to) {
    auto* allocate2 = as<StructuredNode>(allocate(36u));
    if (!allocate2) {
        (*to).address = 0;
        return to;
    }
    (*to).address = addressOf(exe::StructuredNode_ConstructRoot(allocate2, self));
    return to;
}

// BEDA60
VFS* VFS_ProviderManager_Construct(VFS* self) {
    exe::NativeVfsManager_ConstructStorage(self);
    self->field_0 = kTable_VFS;
    exe::VFS_RegisterProviderFactory(self, exe::PhysicalDirectoryFactory_Get(0));
    return self;
}

// BEE340
u8 ProviderName_MatchesEnumerationFilter(ProviderName* self, ProviderName* providerName, s32 arg1, String* string) {
    if (exe::NativeString_MatchesAtOffset(string, self, 0) == 0) return 0;
    if (u8(arg1) == 0) {
        const u32 reverseFindAnyByte = exe::NativeString_ReverseFindAnyByte(string, s32(game::exe::var::rdata::rdata_CE7898), 0x7fffffff);
        if (reverseFindAnyByte > self->field_0) return 0;
    }
    return exe::NativeString_MatchesAtOffset(string, providerName, string->length - s32(providerName->field_0));
}

// BEE390
// to polish: 13 places without a name, block left with break
Path* Path_CanonicalizeMountName(Path* self, String* in) {
    const s32 length2 = in->length;
    struct { Object_12 part; u8 rest[256]; } local_{};
    Object_12& local = local_.part;
    Object_12* new_{};
    if (u32(length2) >= 256u) {
        new_ = exe::operator_new(length2 + 1);
    }
    else {
        new_ = &local;
    }
    auto* characters = in->characters.get();
    if (!characters) characters = pointer<char>(game::exe::var::data::data_109DB91);
    auto* object = new_;
    s32 characters2{};
    do {
        characters2 = *characters;
        at<u8>(object, 0) = u8(characters2);
        ++characters;
        object = advance(object, 1);
    } while (u8(characters2) != 0);
    auto* object2 = advance(new_, in->length);
    const s32 value = at<u8>(new_, 0);
    Object_12* object3{};
    if (u8(value) != 47 && u8(value) != 92) {
        object3 = new_;
    }
    else {
        object3 = as<Object_12>(&new_->field_1);
        at<u8>(new_, 0) = 47;
    }
    Object_12* object4{};
    if (object3 == object2) {
        object4 = object3;
    }
    else {
        s32 value2 = 1;
        object4 = object3;
        auto* object5 = object3;
        s32 value3{};
        s32 value_0{};
        Object_13* object6{};
        s32 value_02{};
        Object_14* object7{};
        do {
            const s32 value4 = at<u8>(object3, 0);
            if (u8(value4) != 47 && u8(value4) != 92) {
                bool leave = false;
                do {
                    if (u8(value2) != 0 && u8(value4) == 46) {
                        value3 = s32(addressOf(object2) - addressOf(object3));
                        if (value3 == 1) {
                            object3 = advance(object3, 1);
                            if (object4 > new_) object4 = advance(object4, -1);
                            value2 = 0;
                            leave = true;
                            break;
                        }
                        value_0 = object3->field_1.field_0;
                        if (u8(value_0) == 47 || u8(value_0) == 92) {
                            object3 = advance(object3, 2);
                            leave = true;
                            break;
                        }
                        if (u8(value_0) == u8(value4)) {
                            if (value3 != 2) {
                                value_02 = object3->field_1.field_1.field_0;
                                if (u8(value_02) != 47 && u8(value_02) != 92) break;
                            }
                            if (object4 == object5) {
                                at<u8>(object4, 0) = 46;
                                object6 = &object4->field_1;
                                object6->field_0 = 46;
                                object7 = &object6->field_1;
                                object7->field_0 = 47;
                                object4 = as<Object_12>(advance(object7, 1));
                                object5 = object4;
                            }
                            else {
                                object4 = advance(object4, -1);
                                if (object4 != new_) {
                                    while (at<u8>(object4, -1) != 47) {
                                        object4 = advance(object4, -1);
                                        if (object4 == new_) break;
                                    }
                                }
                            }
                            object3 = advance(object3, 2);
                            value2 = 1;
                            leave = true;
                            break;
                        }
                    }
                } while (false);
                if (!leave) {
                    at<u8>(object4, 0) = u8(exe::function_BF9611(s8(value4)));
                    object4 = advance(object4, 1);
                    object3 = advance(object3, 1);
                    value2 = 0;
                }
            }
            else {
                object3 = advance(object3, 1);
                if (u8(value2) == 0) {
                    at<u8>(object4, 0) = 47;
                    object4 = advance(object4, 1);
                    value2 = 1;
                }
            }
        } while (object3 != object2);
    }
    at<u8>(object4, 0) = 0;
    exe::NativeString_Assign(self, new_);
    if (new_ != &local) exe::free(new_);
    return self;
}

// BEE520
Path* Path_JoinCanonicalName(Path* self, String* string, String* string2) {
    if (string->length == 0) {
        exe::Path_CanonicalizeMountName(self, string2);
        return self;
    }
    if (string2->length == 0) {
        exe::Path_CanonicalizeMountName(self, string);
        return self;
    }
    String string3{};
    exe::NativeString_Assign(&string3, s32(game::exe::var::rdata::rdata_CE7898));
    struct { Path part; u8 rest[4]; } path_{};
    Path& path = path_.part;
    String string4{};
    String string5{};
    exe::Path_CanonicalizeMountName(&path, exe::NativeString_Concat(exe::NativeString_Concat(string, &string5, &string3), &string4, string2));
    string4.destroy();
    string5.destroy();
    string3.destroy();
    exe::NativeString_CopyConstruct(self, &path);
    as<String>(&path)->destroy();
    return self;
}

// BEE780
String* NativeResourcePath_CopyConstructNormalized(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::Path_NormalizeResourceName(self, string);
    return self;
}

// BEF540
s32 MemoryStream_Seek(MemoryStream* self, s32 arg1, u32, s32 arg3) {
    if (arg3 == 0) {
        const s32 value_8 = self->imports->field_8;
        self->field_10 = arg1 + value_8;
        return value_8;
    }
    if (arg3 != 1) {
        const s32 value_C = self->field_C;
        self->field_10 = arg1 + value_C;
        return value_C;
    }
    const s32 value_10 = self->field_10;
    self->field_10 = arg1 + value_10;
    return value_10;
}

// BEF580
u64 MemoryStream_GetPosition(MemoryStream* self) {
    const s32 value = self->field_10 - self->imports->field_8;
    return u64(value);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::StructuredReader_DestroyNameStack), "auto_scene", "StructuredReader_DestroyNameStack", GAME_MEMBER(StructuredReader_DestroyNameStack)},
    {EXE_ROW(fn::scene::fileReadText), "auto_scene", "StructuredNodeHandle_ReadString", GAME_MEMBER(StructuredNodeHandle_ReadString)},
    {EXE_ROW(fn::other::BSP_StructuredReader_Construct), "auto_scene", "StructuredReader_Construct", GAME_MEMBER(StructuredReader_Construct)},
    {EXE_ROW(fn::other::BSP_StructuredNode_ConstructRoot), "auto_scene", "StructuredNode_ConstructRoot", GAME_MEMBER(StructuredNode_ConstructRoot)},
    {EXE_ROW(fn::other::BSP_StructuredReader_CreateRoot), "auto_scene", "StructuredReader_CreateRoot", GAME_MEMBER(StructuredReader_CreateRoot)},
    {EXE_ROW(fn::files::BSP_VFS_ProviderManager_Construct), "auto_scene", "VFS_ProviderManager_Construct", GAME_MEMBER(VFS_ProviderManager_Construct)},
    {EXE_ROW(fn::scene::ProviderName_MatchesEnumerationFilter), "auto_scene", "ProviderName_MatchesEnumerationFilter", GAME_REGISTERS(ProviderName_MatchesEnumerationFilter)},
    {EXE_ROW(fn::scene::cleanPath), "auto_scene", "Path_CanonicalizeMountName", GAME_REGISTERS(Path_CanonicalizeMountName)},
    {EXE_ROW(fn::other::BSP_Path_JoinCanonicalName), "auto_scene", "Path_JoinCanonicalName", GAME_REGISTERS(Path_JoinCanonicalName)},
    {EXE_ROW(fn::files::BSP_NativeResourcePath_CopyConstructNormalized), "auto_scene", "NativeResourcePath_CopyConstructNormalized", GAME_REGISTERS(NativeResourcePath_CopyConstructNormalized)},
    {EXE_ROW(fn::scene::MemoryStream_Seek), "auto_scene", "MemoryStream_Seek", GAME_MEMBER(MemoryStream_Seek)},
    {EXE_ROW(fn::scene::MemoryStream_GetPosition), "auto_scene", "MemoryStream_GetPosition", GAME_MEMBER(MemoryStream_GetPosition)},
};
extern "C" const x32::Fn k3a_00BEA010 = GAME_MEMBER(StructuredNodeHandle_ReadString); extern "C" void k3_00BEA010(x32::Cpu& c) { k3a_00BEA010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEA150 = GAME_MEMBER(StructuredReader_Construct); extern "C" void k3_00BEA150(x32::Cpu& c) { k3a_00BEA150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEA380 = GAME_MEMBER(StructuredNode_ConstructRoot); extern "C" void k3_00BEA380(x32::Cpu& c) { k3a_00BEA380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEA700 = GAME_MEMBER(StructuredReader_CreateRoot); extern "C" void k3_00BEA700(x32::Cpu& c) { k3a_00BEA700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEDA60 = GAME_MEMBER(VFS_ProviderManager_Construct); extern "C" void k3_00BEDA60(x32::Cpu& c) { k3a_00BEDA60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEE390 = GAME_REGISTERS(Path_CanonicalizeMountName); extern "C" void k3_00BEE390(x32::Cpu& c) { k3a_00BEE390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEE520 = GAME_REGISTERS(Path_JoinCanonicalName); extern "C" void k3_00BEE520(x32::Cpu& c) { k3a_00BEE520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEE780 = GAME_REGISTERS(NativeResourcePath_CopyConstructNormalized); extern "C" void k3_00BEE780(x32::Cpu& c) { k3a_00BEE780(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
