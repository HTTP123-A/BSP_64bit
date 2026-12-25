// xeffects476440e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects476440e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects476440e {
namespace {
// 476440
void CloudClassRegistry_ClearSingletonPointer(CloudClassRegistry* self) {
    g_E186A0 = 0;
    self->field_0 = kText_A;
}

// 476550
// to polish: 10 places without a name
void CloudParticleArray_Reserve(CloudParticleArray* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->capacity >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 32);
    Object_4* object = pointer<Object_4>(new_ + 24);
    const s32 value = -24 - new_;
    for (s32 i = 0; i < self->size; ++i) {
        if (advance(object, i * 32) != pointer<Object_4>(0x18)) {
            auto* object2 = as<Object_5>(advance(object, i * 32 + value + self->data));
            at<s32>(object, i * 32 + -24) = object2->field_0;
            at<s32>(object, i * 32 + -20) = object2->field_4;
            at<s32>(object, i * 32 + -16) = object2->field_8;
            at<s32>(object, i * 32 + -12) = object2->field_C;
            at<float>(object, i * 32 + -8) = object2->field_10;
            at<float>(object, i * 32 + -4) = object2->field_14;
            at<float>(object, i * 32) = object2->field_18;
            at<s32>(object, i * 32 + 4) = object2->field_1C;
        }
    }
    exe::free(self->data);
    self->data = new_;
    self->capacity = arg1;
}

// 476BD0
void CloudEntity_CreateVisual(CloudEntity* self) {
    auto* child_188 = self->field_188.get();
    auto* child_34 = child_188->field_34.get();
    if (!child_34) {
        self->field_178.address = addressOf(child_34);
        const s32 value_28 = child_188->field_28;
        self->cloudInstance_1A4.address = addressOf(exe::CloudManager_CreateInstance(exe::Atmosphere_GetCloudManager(g_E188A8->atmosphere_19E8), value_28));
        return;
    }
    auto* allocate2 = as<UnitPartInstance>(allocate(428u));
    Object_9* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::UnitPartInstance_Construct(allocate2, self, callVirtual<s32>(self->field_170->field_10.get(), 2, {6, 1.0f}));
    }
    auto* child_3C = self->field_3C.get();
    self->field_178.address = addressOf(construct);
    if (child_3C && callVirtual<bool>(child_3C, 23, {4})) {
        auto* child_3C2 = self->field_3C.get();
        for (;;) {
            auto* child_360 = child_3C2->field_360.get();
            if ((child_360 && child_360->field_160) || !child_3C2->field_3C || !callVirtual<bool>(child_3C2->field_3C.get(), 23, {4})) break;
            child_3C2 = child_3C2->field_3C.get();
        }
        auto* child_3602 = child_3C2->field_360.get();
        auto* object = !child_3602 ? nullptr : child_3602->field_160.get();
        exe::Node_SetParent(self->field_178->field_160->node_C, object->field_C);
        return;
    }
    auto* node_C = self->field_178->field_160->node_C.get();
    auto* firstChild = node_C->firstChild.get();
    node_C->views |= 0x40000000u;
    while (firstChild) {
        exe::Node_OrFlagsRecursive(firstChild, 2.0f);
        firstChild = firstChild->next.get();
    }
    auto* child_160 = self->field_178->field_160.get();
    exe::Node_PropagateRootRegistration(child_160->node_C, child_160, g_E188A8->field_19EC);
}

// 476D80
void CloudEntity_UpdateVisibility(CloudEntity* self) {
    if (!self->field_188->field_34) {
        if (self->cloudInstance_1A4) {
            callVirtual(self->cloudInstance_1A4.get(), 13 /* SetWorldMatrix */, {&self->field_74});
            if (!self->field_188->field_34) exe::CloudInstance_InvalidateLighting(self->cloudInstance_1A4, 0);
        }
    }
    else {
        auto* child_178 = self->field_178.get();
        if (child_178) {
            auto* node_C = child_178->field_160->node_C.get();
            if (node_C) {
                callVirtual(node_C, 14 /* SetLocalMatrix */, {&self->field_74});
                auto* child_174 = self->field_174.get();
                if (child_174) exe::SceneNode_SetVisibilityFactor(self->field_178->field_160->node_C, child_174->field_1C, 1);
            }
        }
    }
}

// 477020
void CloudParticleArray_Clear(CloudParticleArray* self) {
    if (self->capacity < 0) exe::CloudParticleArray_Reserve(self, 0);
    while (self->size > 0) --self->size;
    self->size = 0;
    exe::free(self->data);
}

// 477110
void CloudClass_Destruct(CloudClass* self) {
    self->center = kTable_CloudClass;
    self->texture.destroy();
    exe::NamedClassBase_Destroy(self);
}

// 477180
s32 CloudEntity_WriteSceneProperties(CloudEntity* self, Object_24* object) {
    exe::EntityWriteArchive(self, object);
    auto* object2 = &self->field_188->field_4;
    Object_25 local{};
    local.field_0 = 0;
    s32 value_4 = object2->field_4;
    if (value_4 == 0) value_4 = game::exe::var::text::emptySceneText;
    local.field_4 = value_4;
    return callVirtual<s32>(object, 3, {0, kText_cloudclass, local.field_0, local.field_4});
}

// 4797A0
CloudClassRegistry* CloudClassRegistry_Construct(CloudClassRegistry* self) {
    auto* object = &self->field_4;
    self->field_0 = kTable_CloudClassRegistry;
    auto* result = exe::function_476FA0();
    object->field_4.address = addressOf(result);
    result->field_19 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 479810
void CloudClassRegistry_DestructBody(CloudClassRegistry* self) {
    auto* child_4 = self->field_4.field_4.get();
    auto* object = &self->field_4;
    u32 local[2]{};
    exe::function_4792F0(object, local, object, child_4->field_0, object, child_4);
    exe::free_BF65AC(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    g_E186A0 = 0;
    self->field_0 = kText_A;
}

// 479970
// to polish: 6 places without a name
NamedClassBase* CloudClass_GetOrCreate(CloudClass* self) {
    auto* index = exe::CloudClassRegistry_Index(&exe::CloudClassRegistry_GetSingleton(self)->field_4, self);
    auto* index2 = (*index).get();
    struct { LuaObject part; u8 rest[56]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    if (!index2) {
        exe::LuaStateOwner_GetGlobals(&g_E188A8->field_1A0C, advance(&luaObject, 40));
        exe::LuaObject_GetByName(advance(&luaObject, 40), advance(&luaObject, 20), kText_CloudClass);
        exe::LuaObject_GetByNativeString(advance(&luaObject, 20), &luaObject, self);
        index2 = as<NamedClassBase>(allocate(56u));
        if (!index2) {
            index2 = nullptr;
        }
        else {
            exe::NamedClassBase_Construct(index2);
            index2->table = kTable_CloudClass;
            index2->field_2C = 0;
            index2->field_30 = 0;
            index2->field_28 = 0;
        }
        auto* string = &index2->field_4;
        string->assign(*as<String>(self));
        callVirtual(index2, 1 /* ReadLua */, {&luaObject});
        auto* index3 = exe::CloudClassRegistry_Index(&exe::CloudClassRegistry_GetSingleton(0)->field_4, self);
        (*index3).address = addressOf(index2);
        exe::LuaObject_Destruct(advance(&luaObject, 40), exe::LuaObject_Destruct(advance(&luaObject, 20), exe::LuaObject_Destruct(&luaObject, index3)));
    }
    callVirtual(index2, 3);
    return index2;
}

// 479AC0
void CloudClassRegistry_DeleteAllClasses(CloudClassRegistry* self) {
    auto* singleton = exe::CloudClassRegistry_GetSingleton(self);
    auto* child_4 = singleton->field_4.field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* child_02 = &singleton->field_4;
    Object_31 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(child_02);
    for (;;) {
        auto* singleton2 = exe::CloudClassRegistry_GetSingleton(0);
        auto* child_42 = singleton2->field_4.field_4.get();
        checked::checkIteratorOwner(addressOf(child_02), addressOf(singleton2) + 4);
        if (child_0 == child_42) break;
        checked::checkIteratorNode(addressOf(child_02), addressOf(child_0));
        auto* child_14 = child_0->field_14.get();
        if (child_14) {
            callVirtual(child_14, 0, {1});
            child_0->field_14.address = 0;
        }
        exe::function_476770(&local);
        child_0 = local.field_4.get();
        child_02 = local.field_0.get();
    }
    auto* singleton3 = exe::CloudClassRegistry_GetSingleton(0);
    auto* object = &singleton3->field_4;
    exe::function_478F50(object, singleton3->field_4.field_4->field_4);
    auto* child_43 = object->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    auto* child_44 = object->field_4.get();
    object->field_8 = 0;
    child_44->field_0.address = addressOf(child_44);
    auto* child_45 = object->field_4.get();
    child_45->field_8.address = addressOf(child_45);
}

// 47BE80
s32 function_47BE80(Object_34* self, s32 arg1) {
    checked::checkIndex<84>(self, arg1);
    return s32(u32(arg1) * 84 + self->field_4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::CloudClassRegistry_ClearSingletonPointer), "auto_effects", "CloudClassRegistry_ClearSingletonPointer", GAME_MEMBER(CloudClassRegistry_ClearSingletonPointer)},
    {EXE_ROW(fn::ocean::BSP_CloudParticleArray_Reserve), "auto_effects", "CloudParticleArray_Reserve", GAME_MEMBER(CloudParticleArray_Reserve)},
    {EXE_ROW(fn::effects::CloudEntity_CreateVisual), "auto_effects", "CloudEntity_CreateVisual", GAME_MEMBER(CloudEntity_CreateVisual)},
    {EXE_ROW(fn::effects::CloudEntity_UpdateVisibility), "auto_effects", "CloudEntity_UpdateVisibility", GAME_MEMBER(CloudEntity_UpdateVisibility)},
    {EXE_ROW(fn::ocean::BSP_CloudParticleArray_Clear_00477020), "auto_effects", "CloudParticleArray_Clear", GAME_MEMBER(CloudParticleArray_Clear)},
    {EXE_ROW(fn::effects::CloudClass_Destruct), "auto_effects", "CloudClass_Destruct", GAME_MEMBER(CloudClass_Destruct)},
    {EXE_ROW(fn::effects::CloudEntity_WriteSceneProperties), "auto_effects", "CloudEntity_WriteSceneProperties", GAME_MEMBER(CloudEntity_WriteSceneProperties)},
    {EXE_ROW(fn::effects::CloudClassRegistry_Construct), "auto_effects", "CloudClassRegistry_Construct", GAME_MEMBER(CloudClassRegistry_Construct)},
    {EXE_ROW(fn::effects::CloudClassRegistry_DestructBody), "auto_effects", "CloudClassRegistry_DestructBody", GAME_MEMBER(CloudClassRegistry_DestructBody)},
    {EXE_ROW(fn::ocean::BSP_CloudClass_GetOrCreate), "auto_effects", "CloudClass_GetOrCreate", GAME_MEMBER(CloudClass_GetOrCreate)},
    {EXE_ROW(fn::ocean::BSP_CloudClassRegistry_DeleteAllClasses), "auto_effects", "CloudClassRegistry_DeleteAllClasses", GAME_MEMBER(CloudClassRegistry_DeleteAllClasses)},
    {EXE_ROW(fn::effects::fn_47BE80), "auto_effects", "function_47BE80", GAME_MEMBER(function_47BE80)},
};
extern "C" const x32::Fn k3a_00476550 = GAME_MEMBER(CloudParticleArray_Reserve); extern "C" void k3_00476550(x32::Cpu& c) { k3a_00476550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00477020 = GAME_MEMBER(CloudParticleArray_Clear); extern "C" void k3_00477020(x32::Cpu& c) { k3a_00477020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00479970 = GAME_MEMBER(CloudClass_GetOrCreate); extern "C" void k3_00479970(x32::Cpu& c) { k3a_00479970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00479AC0 = GAME_MEMBER(CloudClassRegistry_DeleteAllClasses); extern "C" void k3_00479AC0(x32::Cpu& c) { k3a_00479AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047BE80 = GAME_MEMBER(function_47BE80); extern "C" void k3_0047BE80(x32::Cpu& c) { k3a_0047BE80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
