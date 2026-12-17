// xscene8f3610e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8f3610e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene8f3610e {
namespace {
// 8F3610
void ScenePropertyBag_AddVector3ArrayProperty(ScenePropertyBag* self, ScenePropertyBag* scenePropertyBag, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    auto* allocate2 = as<SceneProperty>(allocate(56u));
    Object_3* result{};
    if (!allocate2) {
        result = nullptr;
    }
    else {
        result = exe::SceneProperty_ConstructType11RawStorage(allocate2, arg3, arg2, arg4);
    }
    exe::ScenePropertyBag_Insert(self, scenePropertyBag, arg1, result);
}

// 8F3690
void ScenePropertyBag_AddVector3Property(ScenePropertyBag* self, ScenePropertyBag* scenePropertyBag, s32 arg1, Object_4* object) {
    auto* allocate2 = as<Object_3>(allocate(56u));
    if (!allocate2) {
        exe::ScenePropertyBag_Insert(self, scenePropertyBag, arg1, 0);
        return;
    }
    allocate2->field_0 = kText__0gN;
    allocate2->field_4 = 7;
    allocate2->field_C = object->field_0;
    allocate2->field_10 = floatOf(object->field_4);
    allocate2->field_14 = floatOf(object->field_8);
    allocate2->field_18 = 0;
    allocate2->field_1C = 0;
    allocate2->field_20 = 0;
    allocate2->field_24 = 0;
    allocate2->field_30 = 0;
    allocate2->field_34 = 0;
    allocate2->field_2C = 1;
    exe::ScenePropertyBag_Insert(self, scenePropertyBag, arg1, allocate2);
}

// 8F3770
void ScenePropertyBag_AddFloatProperty(ScenePropertyBag* self, ScenePropertyBag* scenePropertyBag, s32 arg1, float x2) {
    auto* allocate2 = as<Object_3>(allocate(56u));
    if (!allocate2) {
        exe::ScenePropertyBag_Insert(self, scenePropertyBag, arg1, 0);
        return;
    }
    allocate2->field_0 = kText__0gN;
    allocate2->field_C = bitsOf(x2);
    allocate2->field_4 = 1;
    allocate2->field_18 = 0;
    allocate2->field_1C = 0;
    allocate2->field_20 = 0;
    allocate2->field_24 = 0;
    allocate2->field_30 = 0;
    allocate2->field_34 = 0;
    allocate2->field_2C = 1;
    exe::ScenePropertyBag_Insert(self, scenePropertyBag, arg1, allocate2);
}

// 8F37E0
void ScenePropertyBag_AddVector3PropertyXYZ(ScenePropertyBag* self, ScenePropertyBag* scenePropertyBag, s32 arg1, float x2, float x3, float x4) {
    auto* allocate2 = as<Object_3>(allocate(56u));
    if (!allocate2) {
        exe::ScenePropertyBag_Insert(self, scenePropertyBag, arg1, 0);
        return;
    }
    allocate2->field_C = bitsOf(x2);
    allocate2->field_10 = x3;
    allocate2->field_0 = kText__0gN;
    allocate2->field_4 = 7;
    allocate2->field_14 = x4;
    allocate2->field_18 = 0;
    allocate2->field_1C = 0;
    allocate2->field_20 = 0;
    allocate2->field_24 = 0;
    allocate2->field_30 = 0;
    allocate2->field_34 = 0;
    allocate2->field_2C = 1;
    exe::ScenePropertyBag_Insert(self, scenePropertyBag, arg1, allocate2);
}

// 8F3880
void ScenePropertyBag_AddMatrixAsFloatArray(ScenePropertyBag* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17) {
    Object_5& local = argumentObject<Object_5>(2);
    exe::ScenePropertyBag_AddFloatArrayProperty(self, arg1, &local, 16, 1);
}

// 8F3940
void ScenePropertyBag_AddBoolProperty(ScenePropertyBag* self, ScenePropertyBag* scenePropertyBag, s32 arg1, s32 arg2) {
    auto* allocate2 = as<Object_3>(allocate(56u));
    if (!allocate2) {
        exe::ScenePropertyBag_Insert(self, scenePropertyBag, arg1, 0);
        return;
    }
    allocate2->field_0 = kText__0gN;
    allocate2->field_4 = 3;
    part<u8>(allocate2->field_C, 0) = u8(arg2);
    allocate2->field_18 = 0;
    allocate2->field_1C = 0;
    allocate2->field_20 = 0;
    allocate2->field_24 = 0;
    allocate2->field_30 = 0;
    allocate2->field_34 = 0;
    allocate2->field_2C = 1;
    exe::ScenePropertyBag_Insert(self, scenePropertyBag, arg1, allocate2);
}

// 8F3A20
void ScenePropertyBag_AddEnumPropertyFromSymbol(ScenePropertyBag* self, s32 arg1, EnumSymbol* enumSymbol, s32 arg3) {
    auto* allocate2 = as<Object_3>(allocate(56u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = kText__0gN;
        allocate2->field_4 = 4;
        allocate2->field_18 = 0;
        allocate2->field_1C = 0;
        allocate2->field_20 = 0;
        allocate2->field_24 = 0;
        allocate2->field_30 = 0;
        allocate2->enumSymbol_28.address = addressOf(enumSymbol);
        allocate2->field_C = exe::EnumSymbol_ReadWord(enumSymbol, self, arg3);
        allocate2->field_34 = 0;
        allocate2->field_2C = 1;
    }
    exe::ScenePropertyBag_Insert(self, self, arg1, allocate2);
}

// 8F3AC0
void ScenePropertyBag_AddReferenceProperty(ScenePropertyBag* self, s32 arg1, String* string, s32 arg3, s32 arg4) {
    auto* allocate2 = as<Object_3>(allocate(56u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = kText__0gN;
        allocate2->field_4 = 5;
        allocate2->field_8 = arg4;
        allocate2->field_18 = arg3;
        allocate2->field_1C = exe::NativeString_Duplicate(string);
        allocate2->field_20 = 0;
        allocate2->field_24 = 0;
        allocate2->field_34 = 0;
        allocate2->field_2C = 1;
    }
    exe::ScenePropertyBag_Insert(self, self, arg1, allocate2);
}

// 8F3B60
void ScenePropertyBag_AddSubBagProperty(ScenePropertyBag* self, ScenePropertyBag* scenePropertyBag, s32 arg1, s32 arg2) {
    auto* allocate2 = as<Object_3>(allocate(56u));
    if (!allocate2) {
        exe::ScenePropertyBag_Insert(self, scenePropertyBag, arg1, 0);
        return;
    }
    allocate2->field_0 = kText__0gN;
    allocate2->field_4 = 6;
    allocate2->field_C = arg2;
    allocate2->field_18 = 0;
    allocate2->field_1C = 0;
    allocate2->field_20 = 0;
    allocate2->field_24 = 0;
    allocate2->field_30 = 0;
    pointer<Object_8>(arg2)->field_110.address = addressOf(allocate2);
    allocate2->field_34 = 0;
    allocate2->field_8 = 0;
    allocate2->field_2C = 1;
    exe::ScenePropertyBag_Insert(self, scenePropertyBag, arg1, allocate2);
}

// 8F41A0
ScenePropertyBag* ScenePropertyBag_Construct(ScenePropertyBag* self, s32 arg) {
    self->field_0.address = addressOf(pointer<Ref<Object_9>>(kTable_ScenePropertyBag));
    self->field_4.address = addressOf(pointer<Object_9>(kTable_ScenePropertyBag_));
    self->field_8 = 0;
    std::memset(&self->field_C, 0, 256u);
    self->field_110 = arg;
    self->field_10C = 0;
    return self;
}

// 8F41F0
ScenePropertyBag* ScenePropertyBag_Clone(ScenePropertyBag* self, ScenePropertyBag* scenePropertyBag) {
    auto* allocate2 = as<ScenePropertyBag>(allocate(276u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0.address = addressOf(pointer<Ref<Object_9>>(kTable_ScenePropertyBag));
        allocate2->field_4.address = addressOf(pointer<Object_9>(kTable_ScenePropertyBag_));
        allocate2->field_8 = 0;
        std::memset(&allocate2->field_C, 0, 256u);
        allocate2->field_110 = 0;
        allocate2->field_10C = 0;
    }
    ScenePropertyBag scenePropertyBag2{};
    scenePropertyBag2.field_0.address = addressOf(&self->field_4);
    exe::ScenePropertyBag_IteratorBegin(&scenePropertyBag2);
    auto* child_4 = scenePropertyBag2.field_4.get();
    while (child_4) {
        s32 value_4 = child_4->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::emptyPropertyName;
        exe::ScenePropertyBag_Insert(allocate2, scenePropertyBag, value_4, exe::SceneProperty_Clone(child_4->sceneProperty_8));
        exe::ScenePropertyBag_IteratorNext(&scenePropertyBag2);
        child_4 = scenePropertyBag2.field_4.get();
    }
    return allocate2;
}

// 8F4B60
void EnumSymbolMap_Clear(EnumSymbolMap* self) {
    auto* object = &self->field_8;
    s32 value = 64;
    SizedStoragePool* singleton{};
    s32 value2{};
    Object_13* object2{};
    s32 value3{};
    SizedStoragePool* sizedStoragePool_4{};
    u32 value_10{};
    Object_14* child_C{};
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            for (;;) {
                sizedStoragePool_4 = child_0->sizedStoragePool_4.get();
                child_C = child_0->field_C.get();
                if (sizedStoragePool_4) {
                    value3 = child_0->field_0 + 1;
                    singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_4, value3, 1);
                }
                call(imported(kImport_EnterCriticalSection), 0, {game::exe::var::data::data_E17584});
                ++g_E1759C;
                value_10 = child_0->field_10;
                object2 = g_E175A0.get()[s32(value_10)].get();
                value2 = s32(addressOf(child_0) - addressOf(object2)) / 20;
                at<u16>(object2, object2->field_580 * 2 + 1280) = u16(value2);
                object2->field_580 = u16(object2->field_580 + 1);
                if (value_10 < g_E175AC) g_E175AC = value_10;
                --g_E1759C;
                call(imported(kImport_LeaveCriticalSection), 0, {game::exe::var::data::data_E17584});
                if (!child_C) break;
                child_0 = child_C;
            }
        }
        object->field_0.address = 0;
        object = advance(object, 4);
        const s32 value4 = value - 1;
        if (value == 1) {
            self->field_4 = 0;
            return;
        }
        value = value4;
    }
}

// ---- functions whose arguments come in registers
void enter_8F3610(Cpu& c) { enterPrivate(c, 4, [&] { return ScenePropertyBag_AddVector3ArrayProperty(incoming<ScenePropertyBag*>(c.ecx), incoming<ScenePropertyBag*>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<s32>(c, 3)); }); }
void enter_8F3690(Cpu& c) { enterPrivate(c, 2, [&] { return ScenePropertyBag_AddVector3Property(incoming<ScenePropertyBag*>(c.ecx), incoming<ScenePropertyBag*>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<Object_4*>(c, 1)); }); }
void enter_8F3770(Cpu& c) { enterPrivate(c, 2, [&] { return ScenePropertyBag_AddFloatProperty(incoming<ScenePropertyBag*>(c.ecx), incoming<ScenePropertyBag*>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<float>(c, 1)); }); }
void enter_8F37E0(Cpu& c) { enterPrivate(c, 4, [&] { return ScenePropertyBag_AddVector3PropertyXYZ(incoming<ScenePropertyBag*>(c.ecx), incoming<ScenePropertyBag*>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<float>(c, 1), incomingArgument<float>(c, 2), incomingArgument<float>(c, 3)); }); }
void enter_8F3940(Cpu& c) { enterPrivate(c, 2, [&] { return ScenePropertyBag_AddBoolProperty(incoming<ScenePropertyBag*>(c.ecx), incoming<ScenePropertyBag*>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_8F3B60(Cpu& c) { enterPrivate(c, 2, [&] { return ScenePropertyBag_AddSubBagProperty(incoming<ScenePropertyBag*>(c.ecx), incoming<ScenePropertyBag*>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_8F41F0(Cpu& c) { enterPrivate(c, 0, [&] { return ScenePropertyBag_Clone(incoming<ScenePropertyBag*>(c.ecx), incoming<ScenePropertyBag*>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_ScenePropertyBag_AddVector3ArrayProperty), "auto_scene", "ScenePropertyBag_AddVector3ArrayProperty", enter_8F3610},
    {s32(game::exe::fn::other::BSP_ScenePropertyBag_AddVector3Property), "auto_scene", "ScenePropertyBag_AddVector3Property", enter_8F3690},
    {s32(game::exe::fn::bag::addFloat), "auto_scene", "ScenePropertyBag_AddFloatProperty", enter_8F3770},
    {s32(game::exe::fn::bag::addVector), "auto_scene", "ScenePropertyBag_AddVector3PropertyXYZ", enter_8F37E0},
    {EXE_ROW(fn::other::BSP_ScenePropertyBag_AddMatrixAsFloatArray), "auto_scene", "ScenePropertyBag_AddMatrixAsFloatArray", GAME_MEMBER(ScenePropertyBag_AddMatrixAsFloatArray)},
    {s32(game::exe::fn::other::BSP_ScenePropertyBag_AddBoolProperty), "auto_scene", "ScenePropertyBag_AddBoolProperty", enter_8F3940},
    {EXE_ROW(fn::scene::ScenePropertyBag_AddEnumPropertyFromSymbol), "auto_scene", "ScenePropertyBag_AddEnumPropertyFromSymbol", GAME_MEMBER(ScenePropertyBag_AddEnumPropertyFromSymbol)},
    {EXE_ROW(fn::planes::addReference), "auto_scene", "ScenePropertyBag_AddReferenceProperty", GAME_MEMBER(ScenePropertyBag_AddReferenceProperty)},
    {s32(game::exe::fn::other::BSP_ScenePropertyBag_AddSubBagProperty), "auto_scene", "ScenePropertyBag_AddSubBagProperty", enter_8F3B60},
    {EXE_ROW(fn::bag::make), "auto_scene", "ScenePropertyBag_Construct", GAME_MEMBER(ScenePropertyBag_Construct)},
    {s32(game::exe::fn::scenePropertyBag::clone), "auto_scene", "ScenePropertyBag_Clone", enter_8F41F0},
    {EXE_ROW(fn::enumSymbolMap::clear), "auto_scene", "EnumSymbolMap_Clear", GAME_MEMBER(EnumSymbolMap_Clear)},
};
extern "C" const x32::Fn k3a_008F3880 = GAME_MEMBER(ScenePropertyBag_AddMatrixAsFloatArray); extern "C" void k3_008F3880(x32::Cpu& c) { k3a_008F3880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F3AC0 = GAME_MEMBER(ScenePropertyBag_AddReferenceProperty); extern "C" void k3_008F3AC0(x32::Cpu& c) { k3a_008F3AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F4B60 = GAME_MEMBER(EnumSymbolMap_Clear); extern "C" void k3_008F4B60(x32::Cpu& c) { k3a_008F4B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F41A0 = GAME_MEMBER(ScenePropertyBag_Construct); extern "C" void k3_008F41A0(x32::Cpu& c) { k3a_008F41A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_008F3770 = &::game::xscene8f3610e::enter_8F3770; extern "C" void k3_008F3770(x32::Cpu& c) { k3a_008F3770(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_008F37E0 = &::game::xscene8f3610e::enter_8F37E0; extern "C" void k3_008F37E0(x32::Cpu& c) { k3a_008F37E0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_008F3940 = &::game::xscene8f3610e::enter_8F3940; extern "C" void k3_008F3940(x32::Cpu& c) { k3a_008F3940(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_008F3B60 = &::game::xscene8f3610e::enter_8F3B60; extern "C" void k3_008F3B60(x32::Cpu& c) { k3a_008F3B60(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_008F41F0 = &::game::xscene8f3610e::enter_8F41F0; extern "C" void k3_008F41F0(x32::Cpu& c) { k3a_008F41F0(c); }   // K3 direct target (batch 6: adapter of this module)
