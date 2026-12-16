// xscriptb674c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptb674c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscriptb674c0e {
namespace {
// B674C0
void LuaObject_SetStringField(LuaObject* self, Object_2* key, Object_3* value) {
    exe::lua_checkstack(self->words->field_4, 2);
    const s32 value_0 = key->field_0;
    s32 value_4 = key->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_108FF2C;
    exe::function_A67A10(self->words->field_4, value_4, value_0);
    const s32 value_02 = value->field_0;
    s32 value_42 = value->field_4;
    if (value_42 == 0) value_42 = game::exe::var::data::data_108FF2C;
    exe::function_A67A10(self->words->field_4, value_42, value_02);
    exe::function_A67E10(self->words->field_4, self->index);
}

// B678E0
s32 LuaObject_GetByNativeString(LuaObject* self, s32 arg1, Object_5* object) {
    s32 value_4 = object->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_108FF2C;
    exe::LuaObject_GetByName(self, arg1, value_4);
    return arg1;
}

// B68130
void function_B68130(String* self, String* string) {
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    char* characters{};
    s32 length2{};
    if (&string2 == self) {
        length2 = 0;
        characters = nullptr;
    }
    else {
        exe::NativeString_Resize(&string2, self->length, 1);
        characters = string2.characters.get();
        length2 = string2.length;
        if (self->length != 0) std::memcpy(characters, self->characters.get(), u32(length2));
    }
    self->assign(*string);
    if (string != &string2) {
        exe::NativeString_Resize(string, length2, 1);
        if (length2 != 0) std::memcpy(string->characters.get(), characters, u32(string->length));
    }
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

// B68220
// to polish: block left with break
void function_B68220(Object_7* self, s32 extra, s32 arg1, s32 arg2, char* to) {
    String& string = argumentObject<String>(2);
    s32 value{};
    do {
        const s32 value2 = extra - 1;
        value = value2 - (value2 >> 31) >> 1;
        if (arg1 < extra) {
            bool leave = false;
            for (;;) {
                auto* string2 = &self->items_0[value];
                s32 stricmp{};
                if (self->items_0[value].length == 0) {
                    stricmp = string.length != 0 ? -1 : 0;
                }
                else {
                    if (string.length == 0) break;
                    stricmp = exe::stricmp(string2->characters, string.characters);
                }
                if (stricmp >= 0) break;
                auto* string3 = &self->items_0[extra];
                string3->assign(*string2);
                const s32 value3 = value - 1;
                const s32 value4 = value3 - (value3 >> 31) >> 1;
                if (arg1 >= value) {
                    leave = true;
                    break;
                }
                extra = value;
                value = value4;
            }
            if (leave) break;
        }
        value = extra;
    } while (false);
    auto* string4 = &self->items_0[value];
    string4->assign(string);
    string.destroy();
}

// B68340
LuaFundamentals* LuaFundamentals_Construct(LuaFundamentals* self) {
    self->vtable00 = kTable_LuaFundamentals;
    Object_9 local{};
    local.field_4.construct(pointer<char>(kText_Scripts_fundamentals_lua));
    auto* result = callVirtual<Object_10*>(g_109CEEC.get(), 1, {&local.field_4, 2});
    char* p{};
    char* characters{};
    char* characters2{};
    if (!callVirtual<bool>(result, 6)) {
        characters = local.field_4.characters.get();
        if (!characters) return self;
        p = pointer<char>(local.field_4.length + 1);
        characters2 = characters;
    }
    else {
        const s32 result2 = callVirtual<s32>(result, 12);
        self->field_8 = result2;
        const s32 new_ = exe::operator_new(result2);
        self->field_4 = new_;
        callVirtual(result, 9, {new_, self->field_8, &local});
        letGo(result);
        characters2 = local.field_4.characters.get();
        if (!characters2) return self;
        characters = pointer<char>(local.field_4.length + 1);
        p = characters;
    }
    auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, p, 1);
    return self;
}

// B68460
LuaType* LuaType_ToName(LuaType* self, s32 type) {
    const s32 value = type + 1;
    switch (value) {
    case 0: {
        exe::NativeString_Assign(self, kText_none);
        return self;
    }
    case 1: {
        exe::NativeString_Assign(self, kText_nil);
        return self;
    }
    case 2: {
        exe::NativeString_Assign(self, kText_bool);
        return self;
    }
    case 3: {
        exe::NativeString_Assign(self, kText_lightuserdata);
        return self;
    }
    case 4: {
        exe::NativeString_Assign(self, kText_number);
        return self;
    }
    case 5: {
        exe::NativeString_Assign(self, kText_string);
        return self;
    }
    case 6: {
        exe::NativeString_Assign(self, kText_table);
        return self;
    }
    case 7: {
        exe::NativeString_Assign(self, kText_function);
        return self;
    }
    case 8: {
        exe::NativeString_Assign(self, kText_userdata);
        return self;
    }
    case 9: {
        exe::NativeString_Assign(self, kText_thread);
        return self;
    }
    default: {
        exe::NativeString_Assign(self, kText_unknown);
        return self;
    }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaObject_SetStringField), "auto_script", "LuaObject_SetStringField", GAME_MEMBER(LuaObject_SetStringField)},
    {EXE_ROW(fn::lua::byString), "auto_script", "LuaObject_GetByNativeString", GAME_MEMBER(LuaObject_GetByNativeString)},
    {EXE_ROW(fn::script::fn_B68130), "auto_script", "function_B68130", GAME_REGISTERS(function_B68130)},
    {EXE_ROW(fn::script::fn_B68220), "auto_script", "function_B68220", GAME_REGISTERS(function_B68220)},
    {EXE_ROW(fn::script::LuaFundamentals_Construct), "auto_script", "LuaFundamentals_Construct", GAME_MEMBER(LuaFundamentals_Construct)},
    {EXE_ROW(fn::script::LuaType_ToName), "auto_script", "LuaType_ToName", GAME_REGISTERS(LuaType_ToName)},
};
extern "C" const x32::Fn k3a_00B674C0 = GAME_MEMBER(LuaObject_SetStringField); extern "C" void k3_00B674C0(x32::Cpu& c) { k3a_00B674C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B678E0 = GAME_MEMBER(LuaObject_GetByNativeString); extern "C" void k3_00B678E0(x32::Cpu& c) { k3a_00B678E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B68130 = GAME_REGISTERS(function_B68130); extern "C" void k3_00B68130(x32::Cpu& c) { k3a_00B68130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B68220 = GAME_REGISTERS(function_B68220); extern "C" void k3_00B68220(x32::Cpu& c) { k3a_00B68220(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
