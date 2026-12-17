// xscene8ef6a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8ef6a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene8ef6a0e {
namespace {
// 8EF6A0
u8 HexDigit_Value(HexDigit* self) {
    const s32 value = u8(addressOf(self));
    if (u8(u8(value) - 48) <= 9) return u8(value - 48);
    if (u8(u8(value) - 97) <= 5) return u8(value - 87);
    if (u8(u8(value) - 65) > 5) return 0;
    return u8(value - 55);
}

// 8EF730
s32 ByteBuffer_Assign(ByteBuffer* self, s32 arg1, s32 arg2, s32 arg3) {
    s32 value_0 = self->field_0;
    if (value_0 != 0) {
        value_0 = exe::free(value_0);
        self->field_0 = 0;
    }
    self->field_4 = arg2;
    if (u8(arg3) == 0) {
        self->field_0 = arg1;
        return value_0;
    }
    const s32 new_ = exe::operator_new(arg2);
    self->field_0 = new_;
    return addressOf(std::memcpy(pointer<void>(new_), pointer<void>(arg1), u32(arg2)));
}

// 8EF780
ScenePropertyRecord* ScenePropertyRecord_Type6ConstructRawStorage(ScenePropertyRecord* self, Object_5* object) {
    self->field_0 = kText__0gN;
    self->field_4 = 6;
    self->field_C.address = addressOf(object);
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_30 = 0;
    object->scenePropertyRecord_110.address = addressOf(self);
    self->field_34 = 0;
    self->field_2C = 1;
    self->field_8 = 0;
    return self;
}

// 8EF7F0
s32 SceneProperty_ArrayElementCount(SceneProperty* self) {
    const s32 type = self->type;
    const s32 value = type - 9;
    if (type != 9) {
        const s32 value2 = value - 1;
        if (value != 1) {
            if (value2 == 1) return highProductUnsigned(0xAAAAAAABu, self->field_24) >> 3;
            return 0;
        }
    }
    return self->field_24 >> 2;
}

// 8F01E0
s32 function_8F01E0(Object_6* self, s32 extra, s32 arg1, s32 arg2, s32 arg3) {
    s32 value = extra * 2 + 2;
    bool yes = value != arg1;
    s32 value2{};
    if (value >= arg1) {
        value2 = extra;
    }
    else {
        s32 value3 = extra;
        for (;;) {
            const s32 value_0 = self->items_0[value];
            if (call<s32>(u32(arg3), value_0, {value_0, at<s32>(self, value * 4 + -4)}) == 0) {
                value2 = value;
            }
            else {
                value2 = value - 1;
            }
            self->items_0[value3] = self->items_0[value2];
            value = value2 * 2 + 2;
            yes = value != arg1;
            if (value >= arg1) break;
            value3 = value2;
        }
    }
    if (!yes) {
        self->items_0[value2] = at<s32>(self, arg1 * 4 + -4);
        value2 = arg1 - 1;
    }
    return exe::function_8EEED0(self, value2, extra, arg2, arg3);
}

// 8F02B0
bool ScenePropertyDecl_IsEnumLetter(ScenePropertyDecl* self) {
    const s32 value_118 = self->field_118;
    if (value_118 != 0) return exe::stricmp(value_118, s32(game::exe::var::rdata::rdata_D162D4)) == 0;
    return false;
}

// 8F03B0
void SceneProperty_CopyArrayBlock(SceneProperty* self, Object_8* actualSourceBlock) {
    const s32 value_0 = actualSourceBlock->field_0;
    const s32 value_4 = actualSourceBlock->field_4;
    const s32 value_02 = self->field_0;
    if (value_02 != 0) {
        exe::free(value_02);
        self->field_0 = 0;
    }
    self->type = value_4;
    const s32 new_ = exe::operator_new(value_4);
    self->field_0 = new_;
    std::memcpy(pointer<void>(new_), pointer<void>(value_0), u32(value_4));
}

// 8F03F0
void SceneProperty_ReleaseArrayBlock(SceneProperty* self) {
    const s32 value_0 = self->field_0;
    if (value_0 != 0) {
        exe::free(value_0);
        self->field_0 = 0;
    }
    self->type = 0;
    self->field_0 = 0;
}

// 8F0420
SceneProperty* SceneProperty_SetReference(SceneProperty* self, String* string, s32 arg2, s32 arg3) {
    auto* enumDeclaration = self->enumDeclaration.get();
    if (enumDeclaration) {
        exe::free(enumDeclaration);
        self->enumDeclaration.address = 0;
    }
    self->enumDeclaration.address = addressOf(exe::NativeString_Duplicate(string));
    self->bytes = arg2;
    self->field_8 = arg3;
    return self;
}

// 8F0580
SceneProperty* SceneProperty_AssignTwelveByteArray(SceneProperty* self, s32 arg1, s32 arg2, s32 arg3) {
    const s32 value_20 = self->field_20;
    const u32 value = arg1 * 12;
    if (value_20 != 0) {
        exe::free(value_20);
        self->field_20 = 0;
    }
    self->field_24 = value;
    if (u8(arg3) == 0) {
        self->field_20 = arg2;
        return self;
    }
    const s32 new_ = exe::operator_new(value);
    self->field_20 = new_;
    std::memcpy(pointer<void>(new_), pointer<void>(arg2), value);
    return self;
}

// 8F0640
Object_10* SceneProperty_ReleaseValue(SceneProperty* self) {
    Object_10* object = pointer<Object_10>(self->type - 2);
    Object_10* child_8F06F4{};
    if (object > pointer<Object_10>(0x9)) {
        child_8F06F4 = object;
    }
    else {
        child_8F06F4 = pointer<Object_10>(object->field_8F06F4);
        switch (s32(addressOf(object))) {
        case 0: {
            child_8F06F4 = self->field_C.get();
            if (child_8F06F4) {
                Object_10* free = pointer<Object_10>(exe::free(child_8F06F4));
                self->field_C.address = 0;
                self->type = 0;
                self->field_C.address = 0;
                self->field_28 = 0;
                self->field_8 = 0;
                return free;
            }
            break;
        }
        case 1: case 2: case 5:
            break;
        case 3: {
            auto* enumDeclaration = self->enumDeclaration.get();
            if (enumDeclaration) {
                enumDeclaration = pointer<Object_10>(exe::free(enumDeclaration));
                self->enumDeclaration.address = 0;
            }
            self->bytes = 0;
            self->type = 0;
            self->field_C.address = 0;
            self->field_28 = 0;
            self->field_8 = 0;
            return enumDeclaration;
        }
        case 4: {
            auto* child_C = self->field_C.get();
            if (child_C) {
                auto* result = callVirtual<Object_10*>(child_C, 0, {1});
                self->field_C.address = 0;
                self->type = 0;
                self->field_C.address = 0;
                self->field_28 = 0;
                self->field_8 = 0;
                return result;
            }
            break;
        }
        case 6: case 7: case 8: case 9: {
            child_8F06F4 = exe::SceneProperty_ReleaseArrayBlock(&self->field_20);
            break;
        }
        }
    }
    self->type = 0;
    self->field_C.address = 0;
    self->field_28 = 0;
    self->field_8 = 0;
    return child_8F06F4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_HexDigit_Value), "auto_scene", "HexDigit_Value", GAME_MEMBER(HexDigit_Value)},
    {EXE_ROW(fn::scene::ByteBuffer_Assign), "auto_scene", "ByteBuffer_Assign", GAME_MEMBER(ByteBuffer_Assign)},
    {EXE_ROW(fn::other::BSP_ScenePropertyRecord_Type6ConstructRawStorage), "auto_scene", "ScenePropertyRecord_Type6ConstructRawStorage", GAME_MEMBER(ScenePropertyRecord_Type6ConstructRawStorage)},
    {EXE_ROW(fn::other::BSP_SceneProperty_ArrayElementCount), "auto_scene", "SceneProperty_ArrayElementCount", GAME_MEMBER(SceneProperty_ArrayElementCount)},
    {EXE_ROW(fn::scene::fn_8F01E0), "auto_scene", "function_8F01E0", GAME_REGISTERS(function_8F01E0)},
    {EXE_ROW(fn::scene::ScenePropertyDecl_IsEnumLetter), "auto_scene", "ScenePropertyDecl_IsEnumLetter", GAME_MEMBER(ScenePropertyDecl_IsEnumLetter)},
    {EXE_ROW(fn::other::BSP_SceneProperty_CopyArrayBlock), "auto_scene", "SceneProperty_CopyArrayBlock", GAME_MEMBER(SceneProperty_CopyArrayBlock)},
    {EXE_ROW(fn::other::BSP_SceneProperty_ReleaseArrayBlock), "auto_scene", "SceneProperty_ReleaseArrayBlock", GAME_MEMBER(SceneProperty_ReleaseArrayBlock)},
    {EXE_ROW(fn::scene::SceneProperty_SetReference), "auto_scene", "SceneProperty_SetReference", GAME_MEMBER(SceneProperty_SetReference)},
    {EXE_ROW(fn::scene::SceneProperty_AssignTwelveByteArray), "auto_scene", "SceneProperty_AssignTwelveByteArray", GAME_MEMBER(SceneProperty_AssignTwelveByteArray)},
    {EXE_ROW(fn::other::BSP_SceneProperty_ReleaseValue), "auto_scene", "SceneProperty_ReleaseValue", GAME_MEMBER(SceneProperty_ReleaseValue)},
};
extern "C" const x32::Fn k3a_008F0640 = GAME_MEMBER(SceneProperty_ReleaseValue); extern "C" void k3_008F0640(x32::Cpu& c) { k3a_008F0640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F01E0 = GAME_REGISTERS(function_8F01E0); extern "C" void k3_008F01E0(x32::Cpu& c) { k3a_008F01E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F03B0 = GAME_MEMBER(SceneProperty_CopyArrayBlock); extern "C" void k3_008F03B0(x32::Cpu& c) { k3a_008F03B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F03F0 = GAME_MEMBER(SceneProperty_ReleaseArrayBlock); extern "C" void k3_008F03F0(x32::Cpu& c) { k3a_008F03F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF6A0 = GAME_MEMBER(HexDigit_Value); extern "C" void k3_008EF6A0(x32::Cpu& c) { k3a_008EF6A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF780 = GAME_MEMBER(ScenePropertyRecord_Type6ConstructRawStorage); extern "C" void k3_008EF780(x32::Cpu& c) { k3a_008EF780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EF7F0 = GAME_MEMBER(SceneProperty_ArrayElementCount); extern "C" void k3_008EF7F0(x32::Cpu& c) { k3a_008EF7F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
