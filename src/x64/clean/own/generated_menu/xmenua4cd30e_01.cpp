// xmenua4cd30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenua4cd30e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenua4cd30e {
namespace {
// A4CD30
s32 MovieDecoder_Close(MovieDecoder* self) {
    s32 value_24 = self->field_24;
    if (value_24 == 0) value_24 = game::exe::var::data::emptyPlayerName;
    exe::function_4254B0(value_24, kText_Closing_movie_s, value_24);
    const s32 movie = self->movie;
    self->finished = 1;
    if (movie == 0) return movie;
    const s32 result = call<s32>(imported(kImport_BinkClose_4), 0, {movie});
    self->movie = 0;
    return result;
}

// A4CEE0
MovieDecoder* MovieDecoder_ConstructState(MovieDecoder* self) {
    self->volume = 1.0f;
    self->vtable = kTable_MovieDecoder;
    self->movie = 0;
    self->playing = 0;
    self->finished = 0;
    self->loops = 0;
    self->field_B = 0;
    self->wantedVolume = 0.0f;
    self->volumeDelay = 0.0f;
    self->clock = 0.0f;
    self->frameSeconds = 0.0f;
    self->fileName = 0;
    self->field_24 = 0;
    return self;
}

// A4D040
// to polish: 2 places without a name
MovieTextureBase* MovieTextureBase_Construct(MovieTextureBase* self, s32 constructVbase) {
    if (constructVbase != 0) {
        self->field_0.address = addressOf(pointer<Object_3>(game::exe::var::rdata::rdata_D24F20));
        exe::MovieDecoder_ConstructState(&self->field_C);
    }
    at<s32>(self, self->field_0->field_4) = kTable_MovieTextureBase;
    const s32 value_4 = self->field_0->field_4;
    at<s32>(self, value_4 + -4) = value_4 - 12;
    self->field_4 = 0;
    return self;
}

// A4D090
Object_4* MovieDecoder_SetFieldMinus8(MovieDecoder* self, Object_4* value) {
    at<s32>(self, -8) = addressOf(value);
    return value;
}

// A4D0F0
// to polish: 11 places without a name
void MovieTextureBase_Destruct(MovieTextureBase* self) {
    at<s32>(self, at<s32>(pointer<u8>(at<s32>(self, -12)), 4) + -12) = kTable_MovieTextureBase;
    const s32 value = at<s32>(pointer<u8>(at<s32>(self, -12)), 4);
    at<s32>(self, value + -16) = value - 12;
    Object_5* object = pointer<Object_5>(at<s32>(self, -8));
    if (object) {
        letGo(object);
        at<s32>(self, -8) = 0;
    }
}

// A4D140
// to polish: 9 places without a name
Object_4* MovieDecoder_PrepareFrame(MovieDecoder* self) {
    Object_4* object = pointer<Object_4>(at<s32>(self, -8));
    if (object) {
        letGo(object);
        at<s32>(self, -8) = 0;
    }
    Object_6* object2 = pointer<Object_6>(at<s32>(self, -12));
    if (at<s32>(self, object2->field_4 + -8) == 0) return nullptr;
    Object_7* object3 = pointer<Object_7>(at<s32>(self, object2->field_4 + -8));
    auto* result = callVirtual<Object_4*>(g_F8D394.get(), 34, {object3->field_0, object3->field_4, 1, 22, 1});
    at<s32>(self, -8) = addressOf(result);
    return result;
}

// A4D1B0
// to polish: 25 places without a name
Object_7* MovieDecoder_DecodeFrame(MovieDecoder* self) {
    call(imported(kImport_BinkDoFrame_4), 0, {at<s32>(self, at<s32>(pointer<u8>(at<s32>(self, -12)), 4) + -8)});
    if (at<s32>(self, -8) != 0) {
        Object_8 local{};
        local.field_0 = 0;
        local.field_4 = 0;
        auto* result = callVirtual<Object_9*>(pointer<void>(at<s32>(self, -8)), 12, {0, 0});
        callVirtual(result, 11, {&local, 0, 0});
        Object_7* object = pointer<Object_7>(at<s32>(self, at<s32>(pointer<u8>(at<s32>(self, -12)), 4) + -8));
        call(imported(kImport_BinkCopyToBuffer_28), 0, {object, local.field_4, local.field_0, object->field_4, 0, 0, 3});
        callVirtual(pointer<void>(at<s32>(self, -8)), 14, {0});
        letGo(result);
    }
    Object_7* object2 = pointer<Object_7>(at<s32>(self, at<s32>(pointer<u8>(at<s32>(self, -12)), 4) + -8));
    if (object2->field_C == object2->field_8) return object2;
    auto* result2 = call<Object_7*>(imported(kImport_BinkNextFrame_4), 0, {at<s32>(self, at<s32>(pointer<u8>(at<s32>(self, -12)), 4) + -8)});
    return result2;
}

// A965A0
void Platform_EnableAndClearTextInput(Platform* self, s32 arg1) {
    self->field_170 = u8(arg1);
    auto* child_178 = self->field_178.get();
    auto* child_0 = child_178->field_0.get();
    child_178->field_0.address = addressOf(child_178);
    auto* child_1782 = self->field_178.get();
    child_1782->field_4.address = addressOf(child_1782);
    self->field_17C = 0;
    if (child_0 != self->field_178.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_178.get()) break;
            child_0 = child_02;
        }
    }
}

// A966E0
void TextEditor_SetActive(TextEditor* self, s32 active, s32 row) {
    self->field_4 = u8(active);
    self->field_24 = row;
    exe::Platform_EnableAndClearTextInput(g_109CF04, active);
    exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
    if (u8(active) == 0) return;
    auto* string = &self->field_18;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
    self->field_20 = 0;
}

// A96750
void TextOwner_HandleKeyFallback(TextOwner* self, u32 value, s32 category) {
    const s32 value2 = u8(value);
    String string{};
    String string2{};
    String string3{};
    if (u8(category) == 0) {
        if (u8(value2) == 13) {
            callVirtual(self, 2);
        }
        else if (u8(value2) == 27) {
            callVirtual(self, 3);
        }
        else if (u8(value2) == 8) {
            const s32 value_20 = self->field_20;
            if (value_20 > 0) {
                auto* string9 = &self->field_18;
                auto* substring = exe::NativeString_Substring(string9, &string, value_20, 0x7fffffff);
                exe::NativeString_AssignHeader(string9, exe::NativeString_Concat(exe::NativeString_Substring(string9, &string2, 0, self->field_20 - 1), &string3, substring));
                exe::NativeString_DestroyStorage(&string3);
                exe::NativeString_DestroyStorage(&string2);
                exe::NativeString_DestroyStorage(&string);
                --self->field_20;
                callVirtual(self, 1);
            }
        }
        else if (exe::TextContext_AcceptsInputChar(self->textContext_24, value)) {
            const s32 translate = exe::KeyCharMap_Translate(self, value);
            auto* string10 = &self->field_18;
            String string8{};
            auto* substring2 = exe::NativeString_Substring(string10, &string8, (g_E12F34 == 0) + self->field_20, 0x7fffffff);
            String string7{};
            auto* constructByte = exe::NativeString_ConstructByte(&string7, (value & 0xFFFFFF00u) | u8(translate));
            String string4{};
            String string5{};
            String string6{};
            exe::NativeString_AssignHeader(string10, exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Substring(string10, &string6, 0, self->field_20), &string5, constructByte), &string4, substring2));
            string4.destroy();
            string5.destroy();
            string6.destroy();
            string7.destroy();
            string8.destroy();
            ++self->field_20;
            callVirtual(self, 1);
        }
    }
    else if (u8(value2) == 46) {
        const s32 value_202 = self->field_20;
        auto* string11 = &self->field_18;
        if (u32(value_202) < u32(self->field_18.length)) {
            auto* substring3 = exe::NativeString_Substring(string11, &string3, value_202 + 1, 0x7fffffff);
            exe::NativeString_AssignHeader(string11, exe::NativeString_Concat(exe::NativeString_Substring(string11, &string2, 0, self->field_20), &string, substring3));
            string.destroy();
            string2.destroy();
            string3.destroy();
            callVirtual(self, 1);
        }
    }
    else if (u8(value2) == 45) {
        g_E12F34 = g_E12F34 == 0;
        callVirtual(self, 1);
    }
    else if (u8(value2) == 38) {
        callVirtual(self, 4);
    }
    else if (u8(value2) == 40) {
        if (g_F8BC01 == 0) callVirtual(self, 5);
    }
    else if (u8(value2) == 9) {
        callVirtual(self, 6);
    }
    else if (u8(value2) == 33) {
        callVirtual(self, 8);
    }
    else if (u8(value2) == 34) {
        callVirtual(self, 7);
    }
    else if (u8(value2) == 37) {
        const s32 value_203 = self->field_20;
        if (value_203 > 0) {
            self->field_20 = value_203 - 1;
            callVirtual(self, 1);
        }
    }
    else if (u8(value2) == 39) {
        const s32 value_204 = self->field_20;
        if (u32(value_204) < u32(self->field_18.length)) {
            self->field_20 = value_204 + 1;
            callVirtual(self, 1);
        }
    }
    else if (u8(value2) == 36) {
        if (self->field_20 > 0) {
            self->field_20 = 0;
            callVirtual(self, 1);
        }
    }
    else if (u8(value2) == 35) {
        const s32 length2 = self->field_18.length;
        if (u32(self->field_20) < u32(length2)) {
            self->field_20 = length2;
            callVirtual(self, 1);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MovieDecoder_Close), "auto_menu", "MovieDecoder_Close", GAME_MEMBER(MovieDecoder_Close)},
    {EXE_ROW(fn::other::BSP_MovieDecoder_ConstructState), "auto_menu", "MovieDecoder_ConstructState", GAME_MEMBER(MovieDecoder_ConstructState)},
    {EXE_ROW(fn::render::BSP_MovieTextureBase_Construct), "auto_menu", "MovieTextureBase_Construct", GAME_MEMBER(MovieTextureBase_Construct)},
    {EXE_ROW(fn::other::BSP_MovieDecoder_SetFieldMinus8), "auto_menu", "MovieDecoder_SetFieldMinus8", GAME_MEMBER(MovieDecoder_SetFieldMinus8)},
    {EXE_ROW(fn::render::BSP_MovieTextureBase_Destruct), "auto_menu", "MovieTextureBase_Destruct", GAME_MEMBER(MovieTextureBase_Destruct)},
    {EXE_ROW(fn::app::BSP_MovieDecoder_PrepareFrame), "auto_menu", "MovieDecoder_PrepareFrame", GAME_MEMBER(MovieDecoder_PrepareFrame)},
    {EXE_ROW(fn::app::BSP_MovieDecoder_DecodeFrame), "auto_menu", "MovieDecoder_DecodeFrame", GAME_MEMBER(MovieDecoder_DecodeFrame)},
    {EXE_ROW(fn::camera::BSP_Platform_EnableAndClearTextInput), "auto_menu", "Platform_EnableAndClearTextInput", GAME_MEMBER(Platform_EnableAndClearTextInput)},
    {EXE_ROW(fn::textEditor::setActive), "auto_menu", "TextEditor_SetActive", GAME_MEMBER(TextEditor_SetActive)},
    {EXE_ROW(fn::menu::TextOwner_HandleKeyFallback), "auto_menu", "TextOwner_HandleKeyFallback", GAME_MEMBER(TextOwner_HandleKeyFallback)},
};
extern "C" const x32::Fn k3a_00A4D1B0 = GAME_MEMBER(MovieDecoder_DecodeFrame); extern "C" void k3_00A4D1B0(x32::Cpu& c) { k3a_00A4D1B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4D040 = GAME_MEMBER(MovieTextureBase_Construct); extern "C" void k3_00A4D040(x32::Cpu& c) { k3a_00A4D040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4D0F0 = GAME_MEMBER(MovieTextureBase_Destruct); extern "C" void k3_00A4D0F0(x32::Cpu& c) { k3a_00A4D0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4D140 = GAME_MEMBER(MovieDecoder_PrepareFrame); extern "C" void k3_00A4D140(x32::Cpu& c) { k3a_00A4D140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A965A0 = GAME_MEMBER(Platform_EnableAndClearTextInput); extern "C" void k3_00A965A0(x32::Cpu& c) { k3a_00A965A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A966E0 = GAME_MEMBER(TextEditor_SetActive); extern "C" void k3_00A966E0(x32::Cpu& c) { k3a_00A966E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4CEE0 = GAME_MEMBER(MovieDecoder_ConstructState); extern "C" void k3_00A4CEE0(x32::Cpu& c) { k3a_00A4CEE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4D090 = GAME_MEMBER(MovieDecoder_SetFieldMinus8); extern "C" void k3_00A4D090(x32::Cpu& c) { k3a_00A4D090(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
