// xscript73f9c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript73f9c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript73f9c0e {
namespace {
// 73F9C0
s32 NamedKeyArray_IndexOf(NamedKeyArray* self, Object_2* object) {
    for (s32 i = 0; u32(i) < self->field_14; ++i) {
        auto* object2 = self->field_10.get()[i].get();
        const s32 value_0 = object2->field_0;
        const s32 value_02 = object->field_0;
        if (value_0 == value_02) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = value_02 != 0 ? -1 : 0;
            }
            else if (value_02 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(object2->field_4, object->field_4);
            }
            if (stricmp == 0) return i;
        }
    }
    return -1;
}

// 741120
void function_741120(Object_4* self) {
    self->field_3A8 = 0;
}

// 741130
void function_741130(Object_5* self) {
    self->field_3A8 = 1;
}

// 741140
void LandConvoy_SetSpeed(LandConvoy* self, float speed) {
    self->field_368 = speed;
}

// 741160
void LandConvoy_SetField344(LandConvoy* self, s32 value) {
    self->field_344 = value;
}

// 742A70
LandConvoy* LandConvoy_BuildMemberName(LandConvoy* self, s32 extra) {
    String string{};
    string.length = 0;
    string.characters.address = 0;
    if (u32(extra - 1) > 3998u) {
        exe::NativeString_Assign(self, kText_N_A);
        return self;
    }
    s32 value = 1000;
    auto* object = pointer<Object_8>(game::exe::var::data::data_E0CC68);
    s32 length2 = 0;
    String string2{};
    do {
        if (extra >= value) {
            const s32 value2 = extra % value;
            exe::NativeString_Assign(&string2, at<s32>(object->field_0, extra / value * 4 + -4));
            const s32 length3 = string2.length;
            auto* characters = string2.characters.get();
            if (length3 != 0) {
                exe::NativeString_Resize(&string, length3 + length2, 1);
                std::memcpy(string.characters.get() + length2, characters, u32(length3));
                length2 = string.length;
            }
            if (characters) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length3 + 1, 1);
            }
            extra = value2;
        }
        object = advance(object, 4);
        const s32 value3 = value / 10;
        value = value3;
    } while (value > 0);
    self->field_0 = 0;
    self->field_4 = 0;
    if (addressOf(self) != addressOf(&string)) {
        exe::NativeString_Resize(self, length2, 1);
        if (length2 != 0) std::memcpy(pointer<void>(self->field_4), string.characters.get(), u32(self->field_0));
    }
    auto* characters2 = string.characters.get();
    if (characters2) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, length2 + 1, 1);
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_NamedKeyArray_IndexOf), "auto_script", "NamedKeyArray_IndexOf", GAME_MEMBER(NamedKeyArray_IndexOf)},
    {EXE_ROW(fn::script::function_741120), "auto_script", "function_741120", GAME_MEMBER(function_741120)},
    {EXE_ROW(fn::script::function_741130), "auto_script", "function_741130", GAME_MEMBER(function_741130)},
    {EXE_ROW(fn::script::LandConvoy_SetSpeed), "auto_script", "LandConvoy_SetSpeed", GAME_MEMBER(LandConvoy_SetSpeed)},
    {EXE_ROW(fn::script::LandConvoy_SetField344), "auto_script", "LandConvoy_SetField344", GAME_MEMBER(LandConvoy_SetField344)},
    {EXE_ROW(fn::other::BSP_LandConvoy_BuildMemberName), "auto_script", "LandConvoy_BuildMemberName", GAME_REGISTERS(LandConvoy_BuildMemberName)},
};
extern "C" const x32::Fn k3a_00742A70 = GAME_REGISTERS(LandConvoy_BuildMemberName); extern "C" void k3_00742A70(x32::Cpu& c) { k3a_00742A70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
