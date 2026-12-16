// xmenu4658d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu4658d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu4658d0e {
namespace {
// 4658D0
MovieTimedFlag* MovieTimedFlag_Construct(MovieTimedFlag* self, float x1) {
    exe::MovieTimedItem_Construct(self, x1);
    auto* string = &self->field_4;
    self->field_34 = 1;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
    self->field_18 = 0.0f;
    return self;
}

// 465950
MovieTimedBox* MovieTimedBox_Construct(MovieTimedBox* self, float x1, float x2, float x3, float x4) {
    exe::MovieTimedItem_Construct(self, x4);
    self->field_C = x1;
    const float x = x1 - 5e+01f;
    self->field_10 = x2;
    self->field_14 = x3;
    auto* string = &self->field_4;
    const float x5 = x3 - 5e+01f;
    self->field_1C = x;
    self->field_20 = x2;
    self->field_24 = x5;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
    self->field_28 = x;
    self->field_2C = x2;
    self->field_30 = x5;
    self->field_34 = 1;
    self->field_18 = 0.0f;
    return self;
}

// 465A40
MovieTimedRecord* MovieTimedRecord_Construct(MovieTimedRecord* self, float x1, float x2, float x3, float x4, float x5, float x6, float x7, float x8, float x9, float x10, s32 arg11, float x12, s32 arg13, char* to) {
    String& string = argumentObject<String>(13);
    exe::MovieTimedItem_Construct(self, x4);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    self->field_C = x1;
    self->field_10 = x2;
    self->field_14 = x3;
    self->field_1C = x5;
    self->field_20 = x6;
    self->field_24 = x7;
    self->field_28 = x8;
    self->field_2C = x9;
    auto* string2 = &self->field_4;
    self->field_30 = x10;
    self->field_34 = arg11;
    if (string2 != &string) {
        exe::NativeString_Resize(string2, length2, 1);
        if (length2 != 0) std::memcpy(string2->characters.get(), characters, u32(string2->length));
    }
    self->field_18 = x12;
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    return self;
}

// 465B60
MovieAction* MovieAction_ConstructBase(MovieAction* self, float x1) {
    exe::MovieTimedItem_Construct(&self->time, x1);
    auto* string = &self->entityName;
    self->vtable = kTable_MovieAction;
    string->length = 0;
    string->characters.address = 0;
    auto* string2 = &self->enumText;
    string2->length = 0;
    string2->characters.address = 0;
    self->entity = 0;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
    self->num = 0.0f;
    self->field_24 = 0.0f;
    self->field_28 = 0.0f;
    exe::NativeString_Resize(string2, 0, 0);
    auto* characters2 = string2->characters.get();
    if (characters2) std::memcpy(characters2, pointer<void>(game::exe::var::strings::empty), u32(string2->length));
    self->offsetX = 0.0f;
    self->offsetZ = 0.0f;
    self->offsetY = 0.0f;
    return self;
}

// 465C40
MovieAction* MovieAction_SetTarget_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kTable_MovieAction_;
    self->type = 0;
    return self;
}

// 465C70
MovieAction* MovieAction_SetParent_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kText_pHF;
    self->type = 1;
    return self;
}

// 465CA0
MovieAction* MovieAction_UnParent_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kText_PCF;
    self->type = 5;
    return self;
}

// 465CD0
MovieAction* MovieAction_EngineFailure_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kTable_MovieAction__;
    self->type = 2;
    return self;
}

// 465D00
void MovieAction_EngineFailure_Run(Object_8* entitySlot194) {
    String string{};
    string.construct(pointer<char>(kText_explosion_delayed));
    callVirtual(entitySlot194, 101, {&string, 0});
    string.destroy();
}

// 465DB0
MovieAction* MovieAction_ForceRelease_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kTable_MovieAction___;
    self->type = 3;
    return self;
}

// 465E40
MovieAction* MovieAction_TogglePeriscope_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kTable_MovieAction____;
    self->type = 8;
    return self;
}

// 465FC0
MovieAction* MovieAction_SetDepth_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kTable_MovieAction_____;
    self->type = 16;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MovieTimedFlag_Construct), "auto_menu", "MovieTimedFlag_Construct", GAME_MEMBER(MovieTimedFlag_Construct)},
    {EXE_ROW(fn::menu::MovieTimedBox_Construct), "auto_menu", "MovieTimedBox_Construct", GAME_MEMBER(MovieTimedBox_Construct)},
    {EXE_ROW(fn::menu::MovieTimedRecord_Construct), "auto_menu", "MovieTimedRecord_Construct", GAME_MEMBER(MovieTimedRecord_Construct)},
    {EXE_ROW(fn::movie::newAction), "auto_menu", "MovieAction_ConstructBase", GAME_MEMBER(MovieAction_ConstructBase)},
    {EXE_ROW(fn::menu::MovieAction_SetTarget_Construct), "auto_menu", "MovieAction_SetTarget_Construct", GAME_MEMBER(MovieAction_SetTarget_Construct)},
    {EXE_ROW(fn::menu::MovieAction_SetParent_Construct), "auto_menu", "MovieAction_SetParent_Construct", GAME_MEMBER(MovieAction_SetParent_Construct)},
    {EXE_ROW(fn::menu::MovieAction_UnParent_Construct), "auto_menu", "MovieAction_UnParent_Construct", GAME_MEMBER(MovieAction_UnParent_Construct)},
    {EXE_ROW(fn::menu::MovieAction_EngineFailure_Construct), "auto_menu", "MovieAction_EngineFailure_Construct", GAME_MEMBER(MovieAction_EngineFailure_Construct)},
    {EXE_ROW(fn::menu::MovieAction_EngineFailure_Run), "auto_menu", "MovieAction_EngineFailure_Run", GAME_STDCALL(MovieAction_EngineFailure_Run)},
    {EXE_ROW(fn::menu::MovieAction_ForceRelease_Construct), "auto_menu", "MovieAction_ForceRelease_Construct", GAME_MEMBER(MovieAction_ForceRelease_Construct)},
    {EXE_ROW(fn::menu::MovieAction_TogglePeriscope_Construct), "auto_menu", "MovieAction_TogglePeriscope_Construct", GAME_MEMBER(MovieAction_TogglePeriscope_Construct)},
    {EXE_ROW(fn::menu::MovieAction_SetDepth_Construct), "auto_menu", "MovieAction_SetDepth_Construct", GAME_MEMBER(MovieAction_SetDepth_Construct)},
};
extern "C" const x32::Fn k3a_004658D0 = GAME_MEMBER(MovieTimedFlag_Construct); extern "C" void k3_004658D0(x32::Cpu& c) { k3a_004658D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00465B60 = GAME_MEMBER(MovieAction_ConstructBase); extern "C" void k3_00465B60(x32::Cpu& c) { k3a_00465B60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
