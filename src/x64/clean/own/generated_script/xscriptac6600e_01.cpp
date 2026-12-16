// xscriptac6600e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptac6600e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscriptac6600e {
namespace {
// B1BB90
RendererLuaOwner* RendererLuaOwner_Construct(RendererLuaOwner* self) {
    exe::RendererLuaBase_Construct(self);
    auto* luaStateOwner = &self->field_4;
    self->field_0 = kTable_RendererLuaOwner;
    exe::LuaStateOwner_Construct(luaStateOwner);
    exe::LuaStateOwner_Open(luaStateOwner, 1);
    return self;
}

// B1BBF0
void RendererLuaOwner_Destruct(RendererLuaOwner* self) {
    self->field_0 = kTable_RendererLuaOwner;
    exe::LuaStateOwner_Close(&self->field_4);
    exe::RendererLuaBase_Destruct(self);
}

// B1BC70
String* RendererLua_ResolveStringOverride(RendererLua* self, char* to, String* string, s32 arg2) {
    LuaObject luaObject{};
    LuaObject luaObject2{};
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_GetByNativeString(exe::LuaStateOwner_GetGlobals(&self->field_4, &luaObject2), &luaObject, arg2));
    String* result{};
    if (!exe::LuaObject_IsNil(&luaObject)) {
        result = exe::LuaObject_ConstructStringOrDefault(&luaObject, to, string, s32(game::exe::var::strings::empty));
    }
    else {
        result = exe::NativeString_Assign(string, game::exe::var::data::data_F8D438);
    }
    exe::LuaObject_Destruct(&luaObject, result);
    return string;
}

// B1BD20
void LuaGlobals_SetFieldsNamedByStringEntries(LuaGlobals* self, s32 arg1) {
    LuaObject luaObject{};
    exe::LuaStateOwner_GetGlobals(&self->field_4, &luaObject);
    LuaObject luaObject3{};
    exe::LuaObject_Construct(&luaObject3);
    LuaObject luaObject2{};
    exe::LuaObject_Construct(&luaObject2);
    Object_11 local{};
    local.field_0 = 0;
    local.field_4 = 0u;
    local.field_8 = 0;
    exe::LuaObject_IterateFirst(&luaObject, &luaObject3, &luaObject2);
    String string{};
    while (!exe::LuaObject_IsUnbound(&luaObject2)) {
        if (exe::LuaObject_IsString(&luaObject3)) {
            const s32 string2 = exe::LuaObject_GetString(&luaObject3);
            string.length = 0;
            string.characters.address = 0;
            exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(string2)))), 1);
            auto* characters = string.characters.get();
            const s32 length2 = string.length;
            if (characters) std::memcpy(characters, pointer<void>(string2), u32(length2 + 1));
            exe::NativeStringVector_Append(&local, &string);
            if (characters) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
            }
        }
        exe::LuaObject_IterateNext(&luaObject, &luaObject3, &luaObject2);
    }
    for (u32 i = 0u; i < local.field_4; ++i) exe::LuaObject_SetStringField(&luaObject, local.field_0 + s32(i * 8), arg1);
    exe::NativeStringVector_Resize(&local, 0);
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject2, exe::free(local.field_0))));
}

// B573F0
// to polish: 5 places without a name
String* ShaderField_FromLuaTable(LuaObject* luaObject) {
    LuaObject luaObject3{};
    exe::LuaObject_Construct(&luaObject3);
    LuaObject luaObject2{};
    exe::LuaObject_Construct(&luaObject2);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::LuaObject_IterateFirst(luaObject, &luaObject3, &luaObject2);
    String string2{};
    String* integerOrDefault{};
    char* characters{};
    s32 length2{};
    s32 integer{};
    String* integerOrDefault2{};
    s32 integer2{};
    if (!exe::LuaObject_IsUnbound(&luaObject2)) {
        s32 value = 0;
        characters = nullptr;
        length2 = 0;
        integerOrDefault = nullptr;
        do {
            if (exe::LuaObject_IsInteger(&luaObject3)) {
                if (value == 0) {
                    auto* result = exe::LuaObject_ConstructStringOrDefault(&luaObject2, characters, &string2, kText_undef);
                    if (&string != result) {
                        exe::NativeString_Resize(&string, result->length, 1);
                        length2 = string.length;
                        characters = string.characters.get();
                        if (result->length != value) std::memcpy(characters, result->characters.get(), u32(length2));
                    }
                    string2.destroy();
                }
                else if (value == 1) {
                    integer2 = exe::LuaObject_GetInteger(&luaObject2);
                }
                else if (value == 2) {
                    integerOrDefault2 = exe::LuaReference_GetIntegerOrDefault(&luaObject2, 0);
                }
                else if (value == 3) {
                    integer = exe::LuaObject_GetInteger(&luaObject2);
                }
                else if (value == 4) integerOrDefault = exe::LuaReference_GetIntegerOrDefault(&luaObject2, 0);
                ++value;
            }
            exe::LuaObject_IterateNext(luaObject, &luaObject3, &luaObject2);
        } while (!exe::LuaObject_IsUnbound(&luaObject2));
    }
    else {
        length2 = 0;
        characters = nullptr;
        integerOrDefault = nullptr;
    }
    auto* allocate2 = as<String>(allocate(28u));
    String* string3{};
    if (!allocate2) {
        string3 = nullptr;
    }
    else {
        allocate2->length = 0;
        allocate2->characters.address = 0;
        if (allocate2 != &string) {
            exe::NativeString_Resize(allocate2, length2, 1);
            if (length2 != 0) std::memcpy(allocate2->characters.get(), characters, u32(allocate2->length));
        }
        at<s32>(allocate2, 8) = integer2;
        at<s32>(allocate2, 12) = addressOf(integerOrDefault2);
        at<s32>(allocate2, 16) = 0;
        at<s32>(allocate2, 20) = integer;
        at<s32>(allocate2, 24) = addressOf(integerOrDefault);
        string3 = allocate2;
        allocate2 = integerOrDefault2;
    }
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        allocate2 = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject2, allocate2));
    return string3;
}

// ---- functions whose arguments come in registers
void enter_B1BC70(Cpu& c) { enterPrivate(c, 2, [&] { return RendererLua_ResolveStringOverride(incoming<RendererLua*>(c.ecx), incoming<char*>(c.ebx), incomingArgument<String*>(c, 0), incomingArgument<s32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RendererLuaOwner_Construct), "auto_script", "RendererLuaOwner_Construct", GAME_MEMBER(RendererLuaOwner_Construct)},
    {EXE_ROW(fn::script::RendererLuaOwner_Destruct), "auto_script", "RendererLuaOwner_Destruct", GAME_MEMBER(RendererLuaOwner_Destruct)},
    {s32(game::exe::fn::render::BSP_RendererLua_ResolveStringOverride), "auto_script", "RendererLua_ResolveStringOverride", enter_B1BC70},
    {EXE_ROW(fn::script::BSP_LuaGlobals_SetFieldsNamedByStringEntries), "auto_script", "LuaGlobals_SetFieldsNamedByStringEntries", GAME_MEMBER(LuaGlobals_SetFieldsNamedByStringEntries)},
    {EXE_ROW(fn::render::BSP_ShaderField_FromLuaTable), "auto_script", "ShaderField_FromLuaTable", GAME_STDCALL(ShaderField_FromLuaTable)},
};
extern "C" const x32::Fn k3a_00B1BB90 = GAME_MEMBER(RendererLuaOwner_Construct); extern "C" void k3_00B1BB90(x32::Cpu& c) { k3a_00B1BB90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1BD20 = GAME_MEMBER(LuaGlobals_SetFieldsNamedByStringEntries); extern "C" void k3_00B1BD20(x32::Cpu& c) { k3a_00B1BD20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B573F0 = GAME_STDCALL(ShaderField_FromLuaTable); extern "C" void k3_00B573F0(x32::Cpu& c) { k3a_00B573F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
