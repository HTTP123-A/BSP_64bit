// xsounda7bf40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7bf40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda7bf40e {
namespace {
// A7BF40
void SoundChannel_Destruct(SoundChannel* self) {
    self->vtable = kTable_SoundChannel;
    exe::function_C2DE0C(self->handle);
    exe::SoundInstance_Destruct(self);
}

// A7C1C0
void SoundEntryArray_Resize(SoundEntryArray* self, s32 arg1) {
    if (arg1 > self->field_8) exe::SoundEntryArray_Reserve(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        auto* p = as<s32>(self->field_0.get() + i);
        if (p) *p = 0;
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        const s32 value_4 = self->field_4;
        auto* child_0 = self->field_0.get();
        auto* child_02 = child_0[value_4].get();
        auto* p2 = as<s32>(child_0 + value_4);
        if (child_02) {
            letGo(child_02);
            *p2 = 0;
        }
    }
    self->field_4 = arg1;
}

// A7C2C0
void SoundClassTable_Resize(SoundClassTable* self, s32 count) {
    if (count > self->field_8) exe::SoundClassTable_Reserve(self, count);
    for (s32 i = self->field_4; i < count; ++i) {
        auto* p = as<s32>(self->field_0.get() + i);
        if (p) *p = 0;
    }
    while (count < self->field_4) {
        --self->field_4;
        const s32 value_4 = self->field_4;
        auto* child_0 = self->field_0.get();
        auto* child_02 = child_0[value_4].get();
        auto* p2 = as<s32>(child_0 + value_4);
        if (child_02) {
            letGo(child_02);
            *p2 = 0;
        }
    }
    self->field_4 = count;
}

// A7C350
SoundClass* SoundClass_Construct(SoundClass* self) {
    self->vtable = kTable_LogicalTextureBase;
    self->references = 1;
    auto* string = &self->field_18;
    self->vtable = kTable_SoundClass;
    string->length = 0;
    string->characters.address = 0;
    self->volume = 1.0f;
    self->fade = 1.0f;
    self->paused = 0;
    self->field_8 = 0;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
    return self;
}

// A7C3F0
void SoundClass_Destroy(SoundClass* self) {
    self->field_18.destroy();
    exe::RefCounted_DestroyBase(self);
}

// A7C5F0
SoundRetainedSourceRecord* SoundRetainedSourceRecord_CopyConstruct(SoundRetainedSourceRecord* self, Object_9* object) {
    self->source.address = 0;
    auto* child_0 = object->field_0.get();
    if (child_0) {
        self->source.address = addressOf(child_0);
        hold(child_0);
    }
    auto* string = &self->name;
    auto* string2 = &object->field_4;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundChannel_Destruct), "auto_sound", "SoundChannel_Destruct", GAME_MEMBER(SoundChannel_Destruct)},
    {EXE_ROW(fn::sound::BSP_SoundEntryArray_Resize), "auto_sound", "SoundEntryArray_Resize", GAME_MEMBER(SoundEntryArray_Resize)},
    {EXE_ROW(fn::sound::BSP_SoundClassTable_Resize), "auto_sound", "SoundClassTable_Resize", GAME_MEMBER(SoundClassTable_Resize)},
    {EXE_ROW(fn::sound::BSP_SoundClass_Construct), "auto_sound", "SoundClass_Construct", GAME_MEMBER(SoundClass_Construct)},
    {EXE_ROW(fn::sound::SoundClass_Destroy), "auto_sound", "SoundClass_Destroy", GAME_MEMBER(SoundClass_Destroy)},
    {EXE_ROW(fn::sound::BSP_SoundRetainedSourceRecord_CopyConstruct), "auto_sound", "SoundRetainedSourceRecord_CopyConstruct", GAME_MEMBER(SoundRetainedSourceRecord_CopyConstruct)},
};
extern "C" const x32::Fn k3a_00A7BF40 = GAME_MEMBER(SoundChannel_Destruct); extern "C" void k3_00A7BF40(x32::Cpu& c) { k3a_00A7BF40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A7C1C0 = GAME_MEMBER(SoundEntryArray_Resize); extern "C" void k3_00A7C1C0(x32::Cpu& c) { k3a_00A7C1C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A7C2C0 = GAME_MEMBER(SoundClassTable_Resize); extern "C" void k3_00A7C2C0(x32::Cpu& c) { k3a_00A7C2C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A7C5F0 = GAME_MEMBER(SoundRetainedSourceRecord_CopyConstruct); extern "C" void k3_00A7C5F0(x32::Cpu& c) { k3a_00A7C5F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
