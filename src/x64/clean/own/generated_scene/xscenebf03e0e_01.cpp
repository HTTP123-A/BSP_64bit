// xscenebf03e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebf03e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebf03e0e {
namespace {
// BF03E0
void StreamReader_SkipRelative(StreamReader* self, s32 arg1, u32) {
    callVirtual(self->field_0.get(), 7, {arg1, 0, 1});
}

// BF0430
void StreamReader_AssignStream(StreamReader* self, Object_2* stream) {
    auto* child_0 = self->field_0.get();
    if (child_0 != stream) {
        self->field_0.address = addressOf(stream);
        hold(stream);
        if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
    }
}

// BF05D0
// to polish: 4 places without a name
void ResourceReaderBuffer_Reserve(ResourceReaderBuffer* self, s32 capacity) {
    if (capacity < 1) capacity = 1;
    if (self->field_8 >= capacity) return;
    auto* new_ = exe::operator_new(capacity * 12);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 12;
        auto* string = as<String>(&new_->items_0[value]);
        if (string) {
            auto* string2 = as<String>(&self->field_0->items_0[value]);
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            at<s32>(string, 8) = at<s32>(string2, 8);
        }
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        char* p = pointer<char>(at<s32>(child_0, j * 12 + 4));
        auto* p2 = as<s32>(child_0 + j);
        if (p) {
            char* p3 = pointer<char>(*p2 + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(p);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, p3, 1);
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = capacity;
}

// BF0780
void StreamWriter_EndChunk(StreamWriter* self, u32) {
    const s32 value = at<s32>(self->field_4.field_0, self->field_4.field_4 * 12 + -4);
    const s32 result = callVirtual<s32>(self->field_0.get(), 8);
    const s32 value2 = value - 4;
    callVirtual(self->field_0.get(), 7, {value2, value2 >> 31, 0});
    callVirtual(self->field_0.get(), 21, {result - value, 0});
    callVirtual(self->field_0.get(), 7, {result, result >> 31, 0});
    const s32 value_4 = self->field_4.field_4;
    if (value_4 != 0) {
        auto* string = as<String>(advance(self->field_4.field_0.get(), value_4 * 12 + -12));
        string->destroy();
        --self->field_4.field_4;
    }
}

// BF0810
void StreamWriterChunkStack_PushBack(StreamWriterChunkStack* self, String* string) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::ResourceReaderBuffer_Reserve(self, value);
    }
    auto* streamWriterChunk = as<StreamWriterChunk>(advance(self->field_0.get(), self->field_4 * 12));
    if (streamWriterChunk) exe::StreamWriterChunk_CopyConstruct(streamWriterChunk, string);
    ++self->field_4;
}

// BF08A0
void StreamWriter_BeginChunk(StreamWriter* self, String* string) {
    Ref<String> local{};
    local.address = addressOf(string);
    auto* local2 = local.get();
    callVirtual(self->field_0.get(), 21, {local2->length, &local});
    callVirtual(self->field_0.get(), 23, {local2, 0});
    callVirtual(self->field_0.get(), 21, {0, &local});
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    string2.length = 0;
    string2.characters.address = 0;
    char* characters{};
    if (&string2 == local2) {
        characters = nullptr;
    }
    else {
        exe::NativeString_Resize(&string2, local2->length, 1);
        characters = string2.characters.get();
        if (local2->length != 0) std::memcpy(characters, local2->characters.get(), u32(string2.length));
    }
    at<s32>(&string2, 8) = callVirtual<s32>(self->field_0.get(), 8);
    exe::StreamWriterChunkStack_PushBack(&self->field_4, &string2);
    if (characters) {
        char* p = pointer<char>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(p);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
    }
}

// BF09A0
StreamReader* StreamReader_Construct(StreamReader* self) {
    self->field_0.address = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    return self;
}

// BF0AC0
s32 NativeStringVector_GrowToIndex(Object_10* self, s32 arg1) {
    String string{};
    while (self->field_4 <= arg1) {
        string.length = 0;
        string.characters.address = 0;
        exe::NativeString_Resize(&string, 0, 1);
        auto* characters = string.characters.get();
        const s32 length2 = string.length;
        if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(length2 + 1));
        exe::NativeStringVector_Append(self, &string);
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
    }
    return self->field_0 + arg1 * 8;
}

// BF0BD0
void NativeStringVectorArray_PushBack(StringTableRows* self, Object_12* object) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::StringTableRows_Reserve(self, value);
    }
    Object_13* object2 = pointer<Object_13>(self->field_0 + self->field_4 * 12);
    if (object2) {
        object2->field_0 = 0;
        object2->field_4 = 0;
        object2->field_8 = 0;
        exe::NativeStringVector_CopyContents(object2, object);
    }
    ++self->field_4;
}

// BF0C60
s32 NativeStringVectorArray_GrowToIndex(StringTableRows* self, s32 arg1) {
    Object_12 local{};
    while (self->field_4 <= arg1) {
        local.field_0 = 0;
        local.field_4 = 0;
        local.field_8 = 0;
        exe::NativeStringVectorArray_PushBack(self, arg1, &local);
        exe::NativeStringVector_Resize(&local, 0);
        exe::free(local.field_0);
    }
    return self->field_0 + arg1 * 12;
}

// BF1040
s32 Substream_WriteUnchecked(Substream* self, s32 arg1, s32 arg2, s32* to) {
    Object_15& local = argumentObject<Object_15>(2);
    callVirtual(self->field_8.get(), 10, {arg1, local.field_0, &local});
    const s32 value_0 = local.field_0;
    const u32 value_20 = self->field_20;
    const u32 value = s32(value_20) + value_0;
    self->field_20 = value;
    auto* child_4 = local.field_4.get();
    self->field_24 = self->field_24 + (value < value_20);
    if (child_4) *child_4 = value_0;
    return value_0;
}

// BF1080
u64 Substream_GetRelativePosition(Substream* self) {
    const u32 value_20 = self->field_20;
    const u32 value_10 = self->field_10;
    const s32 value = self->field_24 - self->field_14 - (value_20 < value_10);
    return wide(value_20 - value_10, value);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_StreamReader_SkipRelative), "auto_scene", "StreamReader_SkipRelative", GAME_MEMBER(StreamReader_SkipRelative)},
    {EXE_ROW(fn::files::BSP_StreamReader_AssignStream), "auto_scene", "StreamReader_AssignStream", GAME_MEMBER(StreamReader_AssignStream)},
    {EXE_ROW(fn::files::BSP_ResourceReaderBuffer_Reserve), "auto_scene", "ResourceReaderBuffer_Reserve", GAME_MEMBER(ResourceReaderBuffer_Reserve)},
    {EXE_ROW(fn::models::BSP_StreamWriter_EndChunk), "auto_scene", "StreamWriter_EndChunk", GAME_MEMBER(StreamWriter_EndChunk)},
    {EXE_ROW(fn::models::BSP_StreamWriterChunkStack_PushBack), "auto_scene", "StreamWriterChunkStack_PushBack", GAME_MEMBER(StreamWriterChunkStack_PushBack)},
    {EXE_ROW(fn::models::BSP_StreamWriter_BeginChunk), "auto_scene", "StreamWriter_BeginChunk", GAME_MEMBER(StreamWriter_BeginChunk)},
    {EXE_ROW(fn::files::BSP_StreamReader_Construct), "auto_scene", "StreamReader_Construct", GAME_MEMBER(StreamReader_Construct)},
    {EXE_ROW(fn::scene::NativeStringVector_GrowToIndex), "auto_scene", "NativeStringVector_GrowToIndex", GAME_MEMBER(NativeStringVector_GrowToIndex)},
    {EXE_ROW(fn::other::BSP_NativeStringVectorArray_PushBack), "auto_scene", "NativeStringVectorArray_PushBack", GAME_MEMBER(NativeStringVectorArray_PushBack)},
    {EXE_ROW(fn::scene::NativeStringVectorArray_GrowToIndex), "auto_scene", "NativeStringVectorArray_GrowToIndex", GAME_MEMBER(NativeStringVectorArray_GrowToIndex)},
    {EXE_ROW(fn::scene::Substream_WriteUnchecked), "auto_scene", "Substream_WriteUnchecked", GAME_MEMBER(Substream_WriteUnchecked)},
    {EXE_ROW(fn::scene::Substream_GetRelativePosition), "auto_scene", "Substream_GetRelativePosition", GAME_MEMBER(Substream_GetRelativePosition)},
};
extern "C" const x32::Fn k3a_00BF03E0 = GAME_MEMBER(StreamReader_SkipRelative); extern "C" void k3_00BF03E0(x32::Cpu& c) { k3a_00BF03E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF0430 = GAME_MEMBER(StreamReader_AssignStream); extern "C" void k3_00BF0430(x32::Cpu& c) { k3a_00BF0430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF05D0 = GAME_MEMBER(ResourceReaderBuffer_Reserve); extern "C" void k3_00BF05D0(x32::Cpu& c) { k3a_00BF05D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF0780 = GAME_MEMBER(StreamWriter_EndChunk); extern "C" void k3_00BF0780(x32::Cpu& c) { k3a_00BF0780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF0810 = GAME_MEMBER(StreamWriterChunkStack_PushBack); extern "C" void k3_00BF0810(x32::Cpu& c) { k3a_00BF0810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF08A0 = GAME_MEMBER(StreamWriter_BeginChunk); extern "C" void k3_00BF08A0(x32::Cpu& c) { k3a_00BF08A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF09A0 = GAME_MEMBER(StreamReader_Construct); extern "C" void k3_00BF09A0(x32::Cpu& c) { k3a_00BF09A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
