// xrenderb57680e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb57680e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb57680e {
namespace {
// B57680
ShaderConstantRow* ShaderConstantRow_Copy(ShaderConstantRow* self, Object_3* object) {
    auto* string = &self->name;
    auto* string2 = as<String>(advance(object, 4));
    self->definition = object->field_0;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->dimension8 = object->field_C;
    self->dimensionC = object->field_10;
    self->arrayCount = object->field_14;
    self->registerIndex = object->field_18;
    return self;
}

// B576F0
// to polish: 5 places without a name
void ShaderConstantRows_Reserve(ShaderConstantRows* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 28);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 28;
        auto* shaderConstantRow = as<ShaderConstantRow>(advance(new_, value));
        if (shaderConstantRow) exe::ShaderConstantRow_Copy(shaderConstantRow, advance(self->field_0.get(), value));
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        char* p = pointer<char>(at<s32>(child_0, j * 28 + 8));
        auto* p2 = as<s32>(advance(child_0, j * 28 + 4));
        if (p) {
            Object_6* object = pointer<Object_6>(*p2 + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(p);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, object, 1);
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// B57800
// to polish: 8 places without a name
void ShaderStateDefinitionArray_Reserve(ShaderStateDefinitionArray* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = as<Object_8>(exe::operator_new(arg1 * 16));
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 16;
        auto* string = as<String>(advance(new_, value));
        if (string) {
            auto* string2 = as<String>(advance(self->field_0.get(), value));
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            at<s32>(string, 8) = at<s32>(string2, 8);
            at<s32>(string, 12) = at<s32>(string2, 12);
        }
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        char* p = pointer<char>(at<s32>(&child_0->items_0[j], 4));
        auto* shaderStateDefinition = &child_0->items_0[j];
        if (p) {
            Object_6* object = pointer<Object_6>(shaderStateDefinition->field_0 + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(p);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, object, 1);
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// B579B0
// to polish: 8 places without a name, block left with break
void ShaderDescriptor_ReadRenderStates(ShaderStatePairs* shaderStatePairs, ShaderStateDefinitionArray* shaderStateDefinitionArray, LuaObject* luaObject) {
    const s32 value = 0;
    auto* luaObject4 = luaObject;
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    bool isNumber{};
    s32 value2{};
    LuaObject* luaObject5{};
    LuaObject* integer{};
    for (u32 i = 0u; i < u32(shaderStateDefinitionArray->field_4); ++i) {
        auto* string2 = as<String>(&shaderStateDefinitionArray->field_0->items_0[i]);
        string.length = 0;
        string.characters.address = 0;
        string.assign(*string2);
        do {
            at<s32>(&string, 8) = at<s32>(string2, 8);
            at<s32>(&string, 12) = at<s32>(string2, 12);
            isNumber = exe::LuaObject_IsNumber(exe::LuaObject_GetByNativeString(luaObject, &luaObject2, &string));
            exe::LuaObject_Destruct(&luaObject2, isNumber);
            if (isNumber) {
                value2 = at<s32>(&string, 12);
                if (value2 == 0) {
                    integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByNativeString(luaObject, &luaObject2, &string));
                    luaObject5 = &luaObject2;
                    luaObject4 = integer;
                }
                else {
                    if (value2 != 1) {
                        exe::ShaderStatePairs_AppendUnique(shaderStatePairs, at<s32>(&string, 8), luaObject4);
                        break;
                    }
                    luaObject4 = pointer<LuaObject>(bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_GetByNativeString(luaObject, &luaObject3, &string))));
                    luaObject5 = &luaObject3;
                }
                exe::LuaObject_Destruct(luaObject5, integer);
                exe::ShaderStatePairs_AppendUnique(shaderStatePairs, at<s32>(&string, 8), luaObject4);
            }
        } while (false);
        string.destroy();
    }
}

// B57B50
// to polish: 4 places without a name
Object_13* ShaderStateDefinitions_ReadSampler(ShaderStateDefinitions* self, LuaObject* luaObject) {
    auto* allocate2 = as<Object_13>(allocate(44u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = kTable_ShaderSampler;
        allocate2->field_4.length = 0;
        allocate2->field_4.characters.address = 0;
        allocate2->field_C = 0;
        allocate2->luaObject_14.address = 0;
        allocate2->field_18.length = 0;
        allocate2->field_18.characters.address = 0;
        allocate2->luaObject_20.address = 0;
        allocate2->shaderStatePairs_24.address = 0;
        allocate2->shaderStatePairs_28.address = 0;
    }
    String string{};
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* assign = exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Name)));
    auto* string2 = &allocate2->field_4;
    if (string2 != &string) {
        assign = exe::NativeString_Resize(string2, string.length, 1);
        if (string.length != 0) {
            assign = as<LuaObject>(std::memcpy(string2->characters.get(), string.characters.get(), u32(string2->length)));
        }
    }
    string.destroy();
    exe::LuaObject_Destruct(&luaObject2, assign);
    auto* integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Type));
    allocate2->luaObject_10.address = addressOf(integer);
    exe::LuaObject_Destruct(&luaObject2, integer);
    const bool isInteger = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_TextureSource));
    exe::LuaObject_Destruct(&luaObject2, isInteger);
    if (isInteger) {
        auto* integer2 = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_TextureSource));
        exe::LuaObject_Destruct(&luaObject2, integer2);
        allocate2->luaObject_14.address = addressOf(integer2);
        if (integer2 == pointer<LuaObject>(0x1) || integer2 == pointer<LuaObject>(0x3)) {
            exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_TextureSourceName)));
            auto* string3 = &allocate2->field_18;
            String* resize{};
            if (string3 == &string) {
                resize = &string;
            }
            else {
                resize = as<String>(exe::NativeString_Resize(string3, string.length, 1));
                if (string.length != 0) {
                    resize = as<String>(std::memcpy(string3->characters.get(), string.characters.get(), u32(string3->length)));
                }
            }
            string.destroy();
            exe::LuaObject_Destruct(&luaObject2, resize);
        }
    }
    const bool isInteger2 = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Index));
    exe::LuaObject_Destruct(&luaObject2, isInteger2);
    if (isInteger2) {
        auto* integer3 = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Index));
        allocate2->luaObject_20.address = addressOf(integer3);
        exe::LuaObject_Destruct(&luaObject2, integer3);
    }
    const bool isBoolean = exe::LuaObject_IsBoolean(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_VertexSampler));
    exe::LuaObject_Destruct(&luaObject2, isBoolean);
    if (isBoolean) {
        const bool booleanOrDefault = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_VertexSampler), 0);
        allocate2->field_C = booleanOrDefault;
        exe::LuaObject_Destruct(&luaObject2, booleanOrDefault);
    }
    const bool isTable = exe::LuaObject_IsTable(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_SamplerStates));
    exe::LuaObject_Destruct(&luaObject2, isTable);
    auto* allocateGlobalSlot = exe::ShaderStateListPool_AllocateGlobalSlot();
    if (!isTable) {
        if (!allocateGlobalSlot) {
            allocateGlobalSlot = nullptr;
        }
        else {
            at<s32>(allocateGlobalSlot, 0) = 0;
            part<s32>(allocateGlobalSlot->items_1, 3) = 0;
            allocateGlobalSlot->field_8 = 0;
        }
    }
    else {
        if (!allocateGlobalSlot) {
            allocateGlobalSlot = nullptr;
        }
        else {
            at<s32>(allocateGlobalSlot, 0) = 0;
            part<s32>(allocateGlobalSlot->items_1, 3) = 0;
            allocateGlobalSlot->field_8 = 0;
        }
        string.length = addressOf(allocateGlobalSlot);
        exe::LuaObject_Destruct(&luaObject2, exe::ShaderDescriptor_ReadRenderStates(allocateGlobalSlot, &self->field_10, exe::LuaObject_GetByName(luaObject, &luaObject2, kText_SamplerStates)));
        allocateGlobalSlot = pointer<ShaderStatePairs>(string.length);
    }
    allocate2->shaderStatePairs_24.address = addressOf(allocateGlobalSlot);
    const bool isTable2 = exe::LuaObject_IsTable(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_TextureStageStates));
    exe::LuaObject_Destruct(&luaObject2, isTable2);
    auto* allocateGlobalSlot2 = exe::ShaderStateListPool_AllocateGlobalSlot();
    if (!isTable2) {
        if (!allocateGlobalSlot2) {
            allocateGlobalSlot2 = nullptr;
        }
        else {
            at<s32>(allocateGlobalSlot2, 0) = 0;
            part<s32>(allocateGlobalSlot2->items_1, 3) = 0;
            allocateGlobalSlot2->field_8 = 0;
        }
        allocate2->shaderStatePairs_28.address = addressOf(allocateGlobalSlot2);
        return allocate2;
    }
    if (!allocateGlobalSlot2) {
        allocateGlobalSlot2 = nullptr;
    }
    else {
        at<s32>(allocateGlobalSlot2, 0) = 0;
        part<s32>(allocateGlobalSlot2->items_1, 3) = 0;
        allocateGlobalSlot2->field_8 = 0;
    }
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_Destruct(&luaObject3, exe::ShaderDescriptor_ReadRenderStates(allocateGlobalSlot2, &self->field_1C, exe::LuaObject_GetByName(luaObject, &luaObject3, kText_TextureStageStates)));
    allocate2->shaderStatePairs_28.address = addressOf(allocateGlobalSlot2);
    return allocate2;
}

// B58050
void ShaderStateDefinitionArray_Append(ShaderStateDefinitionArray* self, String* string) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::ShaderStateDefinitionArray_Reserve(self, value);
    }
    auto* shaderStateDefinition = &self->field_0->items_0[self->field_4];
    if (shaderStateDefinition) exe::ShaderStateDefinition_CopyConstruct(shaderStateDefinition, string);
    ++self->field_4;
}

// B58200
// to polish: 2 places without a name
void ShaderStateDefinitions_Register(ShaderStateDefinitions* self, String* string, s32 arg2, s32 arg3) {
    struct { String part; u8 rest[8]; } string2_{};
    String& string2 = string2_.part;
    string2.length = 0;
    string2.characters.address = 0;
    char* characters{};
    if (&string2 == string) {
        characters = nullptr;
    }
    else {
        exe::NativeString_Resize(&string2, string->length, 1);
        characters = string2.characters.get();
        if (string->length != 0) std::memcpy(characters, string->characters.get(), u32(string2.length));
    }
    at<s32>(&string2, 8) = arg2;
    at<s32>(&string2, 12) = arg3;
    exe::ShaderStateDefinitionArray_Append(self, &string2);
    if (characters) {
        Object_6* object = pointer<Object_6>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
    }
}

// B58320
void ShaderStateDefinitions_Destroy(ShaderStateDefinitions* self) {
    self->field_0 = kTable_ShaderStateDefinitions;
    auto* shaderStateDefinitionArray = &self->field_1C;
    exe::ShaderStateDefinitionArray_Resize(shaderStateDefinitionArray, 0);
    exe::free(shaderStateDefinitionArray->field_0);
    auto* shaderStateDefinitionArray2 = &self->field_10;
    exe::ShaderStateDefinitionArray_Resize(shaderStateDefinitionArray2, 0);
    exe::free(shaderStateDefinitionArray2->field_0);
    auto* shaderStateDefinitionArray3 = &self->field_4;
    exe::ShaderStateDefinitionArray_Resize(shaderStateDefinitionArray3, 0);
    exe::free(shaderStateDefinitionArray3->field_0);
    exe::ShaderStateDefinitionsBase_Destroy(self);
}

// B5B960
s32 ShaderConstants_FindByName(ShaderConstants* self, Object_15* actualNameHeader) {
    const s32 value = 0;
    for (u32 i = 0u; i < self->field_8; ++i) {
        const s32 value_0 = actualNameHeader->field_0;
        Object_16* object = pointer<Object_16>(s32(i * 32) + self->field_4 + 20);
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
                stricmp = exe::stricmp(actualNameHeader->field_4, object->field_4);
            }
            if (stricmp == 0) return s32(i * 32) + self->field_4;
        }
    }
    return 0;
}

// B5BB40
Object_17* NativeShaderConstantRecord_DefaultConstruct_Provisional(Object_17* self) {
    auto* string = as<String>(advance(self, 20));
    string->length = 0;
    string->characters.address = 0;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
    self->field_1C = 55;
    return self;
}

// B5BC60
Object_18* NativeShaderConstantRecord_ConstructValues_Provisional(Object_18* self, s32 arg1, s32 arg2, String* string, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    auto* string2 = as<String>(advance(self, 20));
    string2->length = 0;
    string2->characters.address = 0;
    self->field_0 = arg1;
    self->field_4 = arg2;
    string2->assign(*string);
    self->field_1C = arg4;
    self->field_10 = arg7;
    self->field_8 = arg5;
    self->field_C = arg6;
    return self;
}

// B5E050
void RendererWorkerRecord_StopAndClose(RendererWorkerRecord* self) {
    if (self->field_50 == 0) return;
    const s32 global_CE2218 = g_CE2218;
    auto* child_4C = self->field_4C.get();
    call(u32(global_CE2218), 0, {child_4C});
    ++child_4C->field_18;
    auto* child_4C2 = self->field_4C.get();
    self->field_44 = 1;
    --child_4C2->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_4C2});
    for (;;) {
        call(imported(kImport_Sleep), 0, {10});
        auto* child_4C3 = self->field_4C.get();
        call(u32(global_CE2218), 0, {child_4C3});
        ++child_4C3->field_18;
        auto* child_4C4 = self->field_4C.get();
        const s32 value_45 = self->field_45;
        --child_4C4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4C4});
        if (u8(value_45) != 0) {
            call(imported(kImport_CloseHandle), 0, {self->field_50});
            return;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderConstantRow_Copy), "auto_render", "ShaderConstantRow_Copy", GAME_MEMBER(ShaderConstantRow_Copy)},
    {EXE_ROW(fn::render::BSP_ShaderConstantRows_Reserve), "auto_render", "ShaderConstantRows_Reserve", GAME_MEMBER(ShaderConstantRows_Reserve)},
    {EXE_ROW(fn::render::BSP_ShaderStateDefinitionArray_Reserve), "auto_render", "ShaderStateDefinitionArray_Reserve", GAME_MEMBER(ShaderStateDefinitionArray_Reserve)},
    {EXE_ROW(fn::render::BSP_ShaderDescriptor_ReadRenderStates), "auto_render", "ShaderDescriptor_ReadRenderStates", GAME_STDCALL(ShaderDescriptor_ReadRenderStates)},
    {EXE_ROW(fn::render::BSP_ShaderStateDefinitions_ReadSampler), "auto_render", "ShaderStateDefinitions_ReadSampler", GAME_MEMBER(ShaderStateDefinitions_ReadSampler)},
    {EXE_ROW(fn::render::BSP_ShaderStateDefinitionArray_Append), "auto_render", "ShaderStateDefinitionArray_Append", GAME_MEMBER(ShaderStateDefinitionArray_Append)},
    {EXE_ROW(fn::render::BSP_ShaderStateDefinitions_Register), "auto_render", "ShaderStateDefinitions_Register", GAME_MEMBER(ShaderStateDefinitions_Register)},
    {EXE_ROW(fn::render::ShaderStateDefinitions_Destroy), "auto_render", "ShaderStateDefinitions_Destroy", GAME_MEMBER(ShaderStateDefinitions_Destroy)},
    {EXE_ROW(fn::render::BSP_ShaderConstants_FindByName), "auto_render", "ShaderConstants_FindByName", GAME_MEMBER(ShaderConstants_FindByName)},
    {EXE_ROW(fn::render::BSP_NativeShaderConstantRecord_DefaultConstruct), "auto_render", "NativeShaderConstantRecord_DefaultConstruct_Provisional", GAME_MEMBER(NativeShaderConstantRecord_DefaultConstruct_Provisional)},
    {EXE_ROW(fn::render::BSP_NativeShaderConstantRecord_ConstructValues_P), "auto_render", "NativeShaderConstantRecord_ConstructValues_Provisional", GAME_MEMBER(NativeShaderConstantRecord_ConstructValues_Provisional)},
    {EXE_ROW(fn::render::BSP_RendererWorkerRecord_StopAndClose), "auto_render", "RendererWorkerRecord_StopAndClose", GAME_MEMBER(RendererWorkerRecord_StopAndClose)},
};
extern "C" const x32::Fn k3a_00B57800 = GAME_MEMBER(ShaderStateDefinitionArray_Reserve); extern "C" void k3_00B57800(x32::Cpu& c) { k3a_00B57800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B57B50 = GAME_MEMBER(ShaderStateDefinitions_ReadSampler); extern "C" void k3_00B57B50(x32::Cpu& c) { k3a_00B57B50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B57680 = GAME_MEMBER(ShaderConstantRow_Copy); extern "C" void k3_00B57680(x32::Cpu& c) { k3a_00B57680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B576F0 = GAME_MEMBER(ShaderConstantRows_Reserve); extern "C" void k3_00B576F0(x32::Cpu& c) { k3a_00B576F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B579B0 = GAME_STDCALL(ShaderDescriptor_ReadRenderStates); extern "C" void k3_00B579B0(x32::Cpu& c) { k3a_00B579B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B58050 = GAME_MEMBER(ShaderStateDefinitionArray_Append); extern "C" void k3_00B58050(x32::Cpu& c) { k3a_00B58050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B58200 = GAME_MEMBER(ShaderStateDefinitions_Register); extern "C" void k3_00B58200(x32::Cpu& c) { k3a_00B58200(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5BB40 = GAME_MEMBER(NativeShaderConstantRecord_DefaultConstruct_Provisional); extern "C" void k3_00B5BB40(x32::Cpu& c) { k3a_00B5BB40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5BC60 = GAME_MEMBER(NativeShaderConstantRecord_ConstructValues_Provisional); extern "C" void k3_00B5BC60(x32::Cpu& c) { k3a_00B5BC60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5E050 = GAME_MEMBER(RendererWorkerRecord_StopAndClose); extern "C" void k3_00B5E050(x32::Cpu& c) { k3a_00B5E050(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
