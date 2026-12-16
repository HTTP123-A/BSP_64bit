// xscene8ef030e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8ef030e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene8ef030e {
namespace {
// 8EF030
void ScenePropertyReader_Destruct(ScenePropertyReader* self) {
    self->field_0 = kTable_SceneTokenizer;
    exe::SceneTextChunkList_Clear(self);
    self->field_0 = kTable_Win32FileWriter;
}

// 8EF080
SceneTokenizer* function_8EF080(SceneTokenizer* self, u32 arg1) {
    self->base = kTable_SceneTokenizer;
    exe::SceneTextChunkList_Clear(self);
    self->base = kTable_Win32FileWriter;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 8EF140
ScenePropertyRecord* ScenePropertyRecord_ConstructType0(ScenePropertyRecord* self, s32 arg1) {
    self->field_0 = kText__0gN;
    self->field_4 = 0;
    self->field_C = arg1;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_2C = 1;
    return self;
}

// 8EF170
SceneFloatProperty* SceneFloatProperty_Construct(SceneFloatProperty* self, float x1) {
    self->field_0 = kText__0gN;
    self->field_4 = 1;
    self->field_C = x1;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_2C = 1;
    return self;
}

// 8EF1B0
SceneProperty* SceneProperty_ConstructType2StringRawStorage(SceneProperty* self, String* string) {
    self->field_0 = kText__0gN;
    self->type = 2;
    self->bytes = 0;
    self->enumDeclaration = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_30 = 0;
    const s32 duplicate = exe::NativeString_Duplicate(string);
    self->field_34 = 0;
    self->field_C = duplicate;
    self->field_2C = 1;
    return self;
}

// 8EF1F0
ScenePropertyRecord* ScenePropertyRecord_ConstructType3Byte(ScenePropertyRecord* self, s32 arg1) {
    part<u8>(self->field_C, 0) = u8(arg1);
    self->field_0 = kText__0gN;
    self->field_4 = 3;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_2C = 1;
    return self;
}

// 8EF230
SceneProperty* SceneProperty_ConstructType4RawStorage(SceneProperty* self, s32 arg1, s32 arg2) {
    self->field_0 = kText__0gN;
    self->type = 4;
    self->bytes = 0;
    self->enumDeclaration = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = arg1;
    self->field_30 = 0;
    self->field_C = arg2;
    self->field_34 = 0;
    self->field_2C = 1;
    return self;
}

// 8EF270
SceneProperty* SceneProperty_ConstructType7RawStorage(SceneProperty* self, Object_7* object) {
    self->field_0 = kText__0gN;
    self->type = 7;
    self->field_C = object->field_0;
    self->text = object->field_4;
    self->field_14 = object->field_8;
    self->bytes = 0;
    self->enumDeclaration = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_2C = 1;
    return self;
}

// 8EF2B0
SceneProperty* SceneProperty_ConstructType5RawStorage(SceneProperty* self, String* string, s32 arg2, s32 arg3) {
    self->field_0 = kText__0gN;
    self->type = 5;
    self->field_8 = arg3;
    self->bytes = arg2;
    self->enumDeclaration = exe::NativeString_Duplicate(string);
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_34 = 0;
    self->field_2C = 1;
    return self;
}

// 8EF2F0
SceneProperty* SceneProperty_ConstructType8RawStorage(SceneProperty* self, s32 arg1, s32 arg2, s32 arg3) {
    self->field_0 = kText__0gN;
    self->type = 8;
    self->bytes = 0;
    self->enumDeclaration = 0;
    self->field_24 = arg2;
    if (u8(arg3) == 0) {
        self->field_20 = arg1;
        self->field_34 = 0;
        self->field_2C = 1;
        return self;
    }
    const s32 new_ = exe::operator_new(arg2);
    self->field_20 = new_;
    std::memcpy(pointer<void>(new_), pointer<void>(arg1), u32(arg2));
    self->field_34 = 0;
    self->field_2C = 1;
    return self;
}

// 8EF360
SceneProperty* SceneProperty_ConstructFourByteArrayRawStorage(SceneProperty* self, s32 arg1, s32 arg2, s32 arg3) {
    self->field_0 = kText__0gN;
    self->type = 9;
    const s32 value = arg1 * 4;
    self->bytes = 0;
    self->enumDeclaration = 0;
    self->field_24 = value;
    if (u8(arg3) == 0) {
        self->field_20 = arg2;
        self->field_34 = 0;
        self->field_2C = 1;
        return self;
    }
    const s32 new_ = exe::operator_new(value);
    self->field_20 = new_;
    std::memcpy(pointer<void>(new_), pointer<void>(arg2), u32(value));
    self->field_34 = 0;
    self->field_2C = 1;
    return self;
}

// 8EF3E0
SceneProperty* SceneProperty_ConstructType10RawStorage(SceneProperty* self, s32 arg1, s32 arg2, s32 arg3) {
    self->field_0 = kText__0gN;
    self->type = 10;
    const s32 value = arg1 * 4;
    self->bytes = 0;
    self->enumDeclaration = 0;
    self->field_24 = value;
    if (u8(arg3) == 0) {
        self->field_20 = arg2;
        self->field_34 = 0;
        self->field_2C = 1;
        return self;
    }
    const s32 new_ = exe::operator_new(value);
    self->field_20 = new_;
    std::memcpy(pointer<void>(new_), pointer<void>(arg2), u32(value));
    self->field_34 = 0;
    self->field_2C = 1;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::ScenePropertyReader_Destruct), "auto_scene", "ScenePropertyReader_Destruct", GAME_MEMBER(ScenePropertyReader_Destruct)},
    {EXE_ROW(fn::scene::function_8EF080), "auto_scene", "function_8EF080", GAME_MEMBER(function_8EF080)},
    {EXE_ROW(fn::other::BSP_ScenePropertyRecord_ConstructType0), "auto_scene", "ScenePropertyRecord_ConstructType0", GAME_MEMBER(ScenePropertyRecord_ConstructType0)},
    {EXE_ROW(fn::other::BSP_SceneFloatProperty_Construct), "auto_scene", "SceneFloatProperty_Construct", GAME_MEMBER(SceneFloatProperty_Construct)},
    {EXE_ROW(fn::other::BSP_SceneProperty_ConstructType2StringRawStorage), "auto_scene", "SceneProperty_ConstructType2StringRawStorage", GAME_MEMBER(SceneProperty_ConstructType2StringRawStorage)},
    {EXE_ROW(fn::other::BSP_ScenePropertyRecord_ConstructType3Byte), "auto_scene", "ScenePropertyRecord_ConstructType3Byte", GAME_MEMBER(ScenePropertyRecord_ConstructType3Byte)},
    {EXE_ROW(fn::other::BSP_SceneProperty_ConstructType4RawStorage), "auto_scene", "SceneProperty_ConstructType4RawStorage", GAME_MEMBER(SceneProperty_ConstructType4RawStorage)},
    {EXE_ROW(fn::other::BSP_SceneProperty_ConstructType7RawStorage), "auto_scene", "SceneProperty_ConstructType7RawStorage", GAME_MEMBER(SceneProperty_ConstructType7RawStorage)},
    {EXE_ROW(fn::other::BSP_SceneProperty_ConstructType5RawStorage), "auto_scene", "SceneProperty_ConstructType5RawStorage", GAME_MEMBER(SceneProperty_ConstructType5RawStorage)},
    {EXE_ROW(fn::other::BSP_SceneProperty_ConstructType8RawStorage), "auto_scene", "SceneProperty_ConstructType8RawStorage", GAME_MEMBER(SceneProperty_ConstructType8RawStorage)},
    {EXE_ROW(fn::other::BSP_SceneProperty_ConstructFourByteArrayRawStora), "auto_scene", "SceneProperty_ConstructFourByteArrayRawStorage", GAME_MEMBER(SceneProperty_ConstructFourByteArrayRawStorage)},
    {EXE_ROW(fn::other::BSP_SceneProperty_ConstructType10RawStorage), "auto_scene", "SceneProperty_ConstructType10RawStorage", GAME_MEMBER(SceneProperty_ConstructType10RawStorage)},
};
extern "C" const x32::Fn k3a_008EF1B0 = GAME_MEMBER(SceneProperty_ConstructType2StringRawStorage); extern "C" void k3_008EF1B0(x32::Cpu& c) { k3a_008EF1B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF2B0 = GAME_MEMBER(SceneProperty_ConstructType5RawStorage); extern "C" void k3_008EF2B0(x32::Cpu& c) { k3a_008EF2B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF2F0 = GAME_MEMBER(SceneProperty_ConstructType8RawStorage); extern "C" void k3_008EF2F0(x32::Cpu& c) { k3a_008EF2F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF360 = GAME_MEMBER(SceneProperty_ConstructFourByteArrayRawStorage); extern "C" void k3_008EF360(x32::Cpu& c) { k3a_008EF360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF3E0 = GAME_MEMBER(SceneProperty_ConstructType10RawStorage); extern "C" void k3_008EF3E0(x32::Cpu& c) { k3a_008EF3E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF140 = GAME_MEMBER(ScenePropertyRecord_ConstructType0); extern "C" void k3_008EF140(x32::Cpu& c) { k3a_008EF140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF170 = GAME_MEMBER(SceneFloatProperty_Construct); extern "C" void k3_008EF170(x32::Cpu& c) { k3a_008EF170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF1F0 = GAME_MEMBER(ScenePropertyRecord_ConstructType3Byte); extern "C" void k3_008EF1F0(x32::Cpu& c) { k3a_008EF1F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF230 = GAME_MEMBER(SceneProperty_ConstructType4RawStorage); extern "C" void k3_008EF230(x32::Cpu& c) { k3a_008EF230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF270 = GAME_MEMBER(SceneProperty_ConstructType7RawStorage); extern "C" void k3_008EF270(x32::Cpu& c) { k3a_008EF270(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
