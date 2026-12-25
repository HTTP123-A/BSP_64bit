// xeffects4b2030e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects4b2030e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/scene/property_or_zero.h"

namespace game::xeffects4b2030e {
namespace {
// 4B2030
ClassEntity37* WreckClass_CreateInstance(WreckClass* self, EntityPose* entityPose) {
    auto* new_ = exe::operator_new(412);
    std::memset(new_, 0, 412u);
    if (!new_) {
        new_ = nullptr;
    }
    else {
        exe::ClassEntity37_ConstructBase(new_);
        new_->table = kTable_Wreck;
        new_->field_10 = kTable_Wreck_;
        new_->field_24 = kTable_Wreck__;
        new_->field_18C = 0;
        new_->field_190 = 0;
        new_->field_C4 = 59;
    }
    exe::ClassEntity_SetClass(new_, self);
    new_->wreckClass_188.address = addressOf(self);
    exe::SEntity_PushPending(new_);
    if (!entityPose) return new_;
    auto* parent = entityPose->parent.get();
    struct { Object_5 part; u8 rest[4]; } local_{};
    Object_5& local = local_.part;
    std::memcpy(&local, &entityPose->local, 64u);
    Vec3 place{};
    struct { Vector3f part; u8 rest[8]; } vector3f_{};
    Vector3f& vector3f = vector3f_.part;
    if (!parent) {
        if (entityPose->worldValid == u8(addressOf(parent))) exe::EntityPose_RefreshWorld(entityPose, parent);
        auto* world_30 = entityPose->world_30.get();
        place.x = entityPose->field_FC;
        place.y = entityPose->field_100;
        place.z = entityPose->field_104;
        parent = exe::World_LandscapeAt(world_30, &place);
        if (parent->clearedOnRefresh == 0) {
            exe::EntityPose_RefreshWorld(parent, parent);
            parent->clearedOnRefresh = 1;
            exe::Matrix_BuildOrthogonalScaledAffineInverse(&parent->field_110, &parent->world);
        }
        auto* transformProjectPoint = exe::Vector3f_TransformProjectPoint(&vector3f, &place, &parent->field_110, 0);
        local.field_30 = transformProjectPoint->x;
        local.field_34 = transformProjectPoint->y;
        local.field_38 = transformProjectPoint->z;
    }
    callVirtual(new_, 38, {parent, entityPose->world_30, &local});
    new_->field_C0 = 0;
    return new_;
}

// 4B2590
void Wreck_Destruct(Wreck* self) {
    self->table = kTable_Wreck;
    self->field_10 = kTable_Wreck_;
    self->field_24 = kTable_Wreck__;
    auto* pointEffect_18C = self->pointEffect_18C.get();
    if (pointEffect_18C) {
        exe::PointEffect_StopChildren(pointEffect_18C);
        pointEffect_18C->field_9 = 1;
    }
    auto* pointEffect_190 = self->pointEffect_190.get();
    if (pointEffect_190) {
        exe::PointEffect_StopChildren(pointEffect_190);
        pointEffect_190->field_9 = 1;
    }
    auto* pointEffect_1902 = self->pointEffect_190.get();
    const s32 global_CE2220 = g_CE2220;
    if (pointEffect_1902) {
        if (call<s32>(u32(global_CE2220), 0, {&pointEffect_1902->field_4}) == 0) callVirtual(pointEffect_1902, 0);
        self->pointEffect_190.address = 0;
    }
    auto* pointEffect_18C2 = self->pointEffect_18C.get();
    if (pointEffect_18C2) {
        if (call<s32>(u32(global_CE2220), 0, {&pointEffect_18C2->field_4}) == 0) callVirtual(pointEffect_18C2, 0);
        self->pointEffect_18C.address = 0;
    }
    exe::ClassEntity37_DestructBase(self, 0);
}

// 4B2760
void Wreck_PlaceOnSurface(Wreck* self) {
    if (!self->landscape_3C || !callVirtual<bool>(self->landscape_3C.get(), 23 /* IsKindOf */, {68})) return;
    auto* landscape_3C = self->landscape_3C.get();
    const float forwardLocalHeight = exe::Landscape_ForwardLocalHeight(landscape_3C, self->field_A4, self->field_AC);
    self->field_A8 = forwardLocalHeight - landscape_3C->spatialShapes;
    u32 local[3]{};
    auto* forwardLocalNormal = exe::Landscape_ForwardLocalNormal(landscape_3C, local, self->field_A4, self->field_AC);
    auto* matrix = &self->field_74;
    matrix->up = forwardLocalNormal->x;
    matrix->field_14 = forwardLocalNormal->y;
    matrix->field_18 = forwardLocalNormal->z;
    exe::Matrix_OrthonormalizeFromRowYThenZ(matrix);
    exe::SceneNode_InvalidateSubtreePose(self);
}

// 4B2A70
s32 function_4B2A70(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::function_4B29B0(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 4B3480
// to polish: long
s32 Wreck_SEntityInit(Wreck* self) {
    exe::ClassEntity37_SEntityInitBase(self);
    auto* child_C0 = self->field_C0.get();
    OnGameStack<Object_11, 20> local_;
    Object_11& local = *local_.get();
    PointEffect pointEffect{};
    PointEffect pointEffect2{};
    LuaReader luaReader{};
    if (!child_C0) {
        local.field_10 = bitsOf(1.0f);
        local.field_C = bitsOf(0.0f);
        pointEffect2.field_0 = exe::Random_UniformFloatRange(0, local.field_C, local.field_10);
        auto* child_188 = self->field_188.get();
        pointEffect.field_0 = child_188->field_2C;
        const float x_0 = pointEffect2.field_0;
        const float x_02 = pointEffect.field_0;
        float x_03{};
        if (x_02 > x_0) {
            self->field_194 = 3e-45f;
            pointEffect.field_0 = child_188->field_40;
            x_03 = pointEffect.field_0;
        }
        else if (x_02 + child_188->field_30 > x_0) {
            self->field_194 = 1e-45f;
            pointEffect.field_0 = child_188->field_48;
            x_03 = pointEffect.field_0;
        }
        else {
            self->field_194 = 0.0f;
            pointEffect.field_0 = child_188->field_50;
            x_03 = pointEffect.field_0;
        }
        local.field_10 = bitsOf(x_03);
        local.field_C = bitsOf(x_03);
        self->field_198 = exe::Random_UniformFloatRange(0, local.field_C, local.field_10);
    }
    else {
        const s32 value_4 = child_C0->field_4;
        const s32 value = value_4 - 1;
        if (value_4 == 1) {
            auto* find = ::scene::orZero(exe::ScenePropertyBag_Find(child_C0->scenePropertyBag_8, kText_Fire), "Fire");
            if (part<u8>(find->field_C, 0) == 0) {
                auto* find2 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_Smoke), "Smoke");
                self->field_194 = floatOf(part<u8>(find2->field_C, 0) != 0);
            }
            else {
                self->field_194 = 3e-45f;
            }
            auto* find3 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_Duration), "Duration");
            const float x = find3->field_4 != 0 ? find3->field_C : float(s32(bitsOf(find3->field_C)));
            self->field_198 = x;
            if (0.0f >= x) self->field_198 = 1e+10f;
        }
        else if (value == 2) {
            exe::SEntity_GetSavedEntityLuaData(self, &local);
            exe::LuaReader_Construct_placed(&luaReader, &local);
            exe::LuaReader_EnterKey(&luaReader, 0, kText_wreck);
            exe::LuaReader_ReadField(&luaReader, 0, kText_state, 1, &self->field_194);
            exe::LuaReader_ReadField(&luaReader, 0, kText_timeLeft, 2, &self->field_198);
            exe::LuaReader_LeaveKeyThunk(&luaReader);
            exe::LuaReader_DestroyStackInstance(&luaReader);
        }
    }
    exe::Wreck_PlaceOnSurface(self);
    s32 result = callVirtual<s32>(self, 54);
    auto* pointEffect_190 = self->pointEffect_190.get();
    if (pointEffect_190) {
        result = call<s32>(imported(kImport_InterlockedDecrement), 0, {&pointEffect_190->field_4});
        if (result == 0) result = callVirtual<s32>(pointEffect_190, 0);
        self->pointEffect_190.address = 0;
    }
    self->pointEffect_190.address = 0;
    auto* pointEffect_18C = self->pointEffect_18C.get();
    if (pointEffect_18C) {
        self->pointEffect_18C.address = 0;
        result = call<s32>(imported(kImport_InterlockedDecrement), 0, {&pointEffect_18C->field_4});
        if (result == 0) result = callVirtual<s32>(pointEffect_18C, 0);
    }
    const s32 global_CE221C = g_CE221C;
    if (s32(bitsOf(self->field_194)) >= 2) {
        auto* child_178 = self->field_178.get();
        local.field_10 = 0;
        local.field_C = 0;
        luaReader.field_14.field_0 = 1.0f;
        luaReader.field_14.field_4 = 0.0f;
        luaReader.field_1C = 0.0f;
        luaReader.field_20 = 0.0f;
        luaReader.field_24 = 0.0f;
        luaReader.field_28 = 1.0f;
        luaReader.field_2C = 0.0f;
        luaReader.field_30 = 0.0f;
        luaReader.field_34 = 0.0f;
        luaReader.field_38 = 0.0f;
        luaReader.field_3C = 1.0f;
        luaReader.field_40 = 0.0f;
        luaReader.field_44 = 0.0f;
        luaReader.field_48 = 0.0f;
        luaReader.field_4C = 0.0f;
        luaReader.field_50 = 1.0f;
        const s32 value_C = child_178->field_160->field_C;
        auto* child_1882 = self->field_188.get();
        local.field_8 = 1;
        local.field_4.address = addressOf(&luaReader.field_14);
        local.table = addressOf(&luaReader.field_14);
        pointEffect.field_0 = floatOf(addressOf(&local));
        local.table = 0u;
        auto* child_34 = child_1882->field_34.get();
        if (child_34) {
            local.table = addressOf(child_34);
            call(u32(global_CE221C), 0, {&child_34->field_4});
        }
        auto* withParentMatrix = exe::PointEffect_CreateWithParentMatrix_placed(&pointEffect, value_C, &local);
        auto* withParentMatrix2 = (*withParentMatrix).get();
        auto* pointEffect_18C2 = self->pointEffect_18C.get();
        if (pointEffect_18C2 != withParentMatrix2) {
            self->pointEffect_18C.address = addressOf(withParentMatrix2);
            if (withParentMatrix2) call(u32(global_CE221C), 0, {&withParentMatrix2->field_4});
            if (pointEffect_18C2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&pointEffect_18C2->field_4}) == 0) {
                callVirtual(pointEffect_18C2, 0);
            }
        }
        const s32 value_0 = bitsOf(pointEffect.field_0);
        if (value_0 == 0) {
            result = value_0;
        }
        else {
            result = call<s32>(imported(kImport_InterlockedDecrement), 0, {value_0 + 4});
            if (result == 0) result = callVirtual<s32>(pointer<void>(value_0), 0);
        }
    }
    if (s32(bitsOf(self->field_194)) < 1) return result;
    auto* child_1782 = self->field_178.get();
    local.field_10 = 0;
    local.field_C = 0;
    luaReader.field_54.field_0 = 1.0f;
    luaReader.field_54.field_4 = 0.0f;
    luaReader.field_5C = 0.0f;
    luaReader.field_60 = 0.0f;
    luaReader.field_64 = 0.0f;
    luaReader.field_68 = 1.0f;
    luaReader.field_6C = 0.0f;
    luaReader.field_70 = 0.0f;
    luaReader.field_74 = 0.0f;
    luaReader.field_78 = 0.0f;
    luaReader.field_7C = 1.0f;
    luaReader.field_80 = 0.0f;
    luaReader.field_84 = 0.0f;
    luaReader.field_88 = 0.0f;
    luaReader.field_8C = 0.0f;
    luaReader.field_90 = 1.0f;
    const s32 value_C2 = child_1782->field_160->field_C;
    auto* child_1883 = self->field_188.get();
    local.field_8 = 1;
    local.field_4.address = addressOf(&luaReader.field_54);
    local.table = addressOf(&luaReader.field_54);
    local.table = 0u;
    auto* child_38 = child_1883->field_38.get();
    if (child_38) {
        local.table = addressOf(child_38);
        call(u32(global_CE221C), 0, {&child_38->field_4});
    }
    auto* withParentMatrix3 = exe::PointEffect_CreateWithParentMatrix_placed(&pointEffect2, value_C2, &local);
    auto* withParentMatrix32 = (*withParentMatrix3).get();
    auto* pointEffect_1902 = self->pointEffect_190.get();
    if (pointEffect_1902 != withParentMatrix32) {
        self->pointEffect_190.address = addressOf(withParentMatrix32);
        if (withParentMatrix32) call(u32(global_CE221C), 0, {&withParentMatrix32->field_4});
        if (pointEffect_1902 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&pointEffect_1902->field_4}) == 0) {
            callVirtual(pointEffect_1902, 0);
        }
    }
    const s32 value_02 = bitsOf(pointEffect2.field_0);
    if (value_02 == 0) return value_02;
    const s32 result2 = call<s32>(imported(kImport_InterlockedDecrement), 0, {value_02 + 4});
    if (result2 != 0) return result2;
    const s32 result3 = callVirtual<s32>(pointer<void>(value_02), 0);
    return result3;
}

// 4B3B50
WreckClassRegistry* WreckClassRegistry_Construct(WreckClassRegistry* self) {
    auto* object = &self->field_4;
    self->field_0 = kText__0_K;
    auto* result = exe::function_4B1DD0();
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

// 4B3BC0
void WreckClassRegistry_Destruct(WreckClassRegistry* self) {
    auto* child_4 = self->field_4.field_4.get();
    auto* object = &self->field_4;
    u32 local[2]{};
    exe::function_4B3170(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    g_E187F8 = 0;
    self->field_0 = kText_A;
}

// 4B3D20
// to polish: 6 places without a name
NamedClassBase* WreckClass_GetOrCreate(WreckClass* self) {
    auto* result = exe::function_4B39B0(&exe::WreckClassRegistry_GetSingleton(self)->field_4, self);
    auto* result2 = (*result).get();
    if (result2) return result2;
    struct { LuaObject part; u8 rest[56]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, advance(&luaObject, 40));
    exe::LuaObject_GetByName(advance(&luaObject, 40), advance(&luaObject, 20), kText_WreckClass);
    exe::LuaObject_GetByNativeString(advance(&luaObject, 20), &luaObject, self);
    auto* allocate2 = as<NamedClassBase>(allocate(84u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        exe::NamedClassBase_Construct(allocate2);
        allocate2->table = kTable_WreckClass;
        allocate2->field_28 = 0;
        allocate2->field_34 = 0;
        allocate2->field_38 = 0;
    }
    auto* string = &allocate2->field_4;
    string->assign(*as<String>(self));
    callVirtual(allocate2, 1 /* ReadLua */, {&luaObject});
    auto* result3 = exe::function_4B39B0(&exe::WreckClassRegistry_GetSingleton(0)->field_4, self);
    (*result3).address = addressOf(allocate2);
    exe::LuaObject_Destruct(advance(&luaObject, 40), exe::LuaObject_Destruct(advance(&luaObject, 20), exe::LuaObject_Destruct(&luaObject, result3)));
    return allocate2;
}

// 4B3E60
void WreckClassRegistry_Clear(WreckClassRegistry* self) {
    auto* singleton = exe::WreckClassRegistry_GetSingleton(self);
    auto* child_4 = singleton->field_4.field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* child_02 = &singleton->field_4;
    Object_27 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(child_02);
    for (;;) {
        auto* singleton2 = exe::WreckClassRegistry_GetSingleton(0);
        auto* child_42 = singleton2->field_4.field_4.get();
        checked::checkIteratorOwner(addressOf(child_02), addressOf(singleton2) + 4);
        if (child_0 == child_42) break;
        checked::checkIteratorNode(addressOf(child_02), addressOf(child_0));
        auto* child_14 = child_0->field_14.get();
        if (child_14) {
            callVirtual(child_14, 0, {1});
            child_0->field_14.address = 0;
        }
        exe::function_4B1B70(&local);
        child_0 = local.field_4.get();
        child_02 = local.field_0.get();
    }
    auto* singleton3 = exe::WreckClassRegistry_GetSingleton(0);
    auto* object = &singleton3->field_4;
    exe::function_4B2DD0(object, singleton3->field_4.field_4->field_4);
    auto* child_43 = object->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    auto* child_44 = object->field_4.get();
    object->field_8 = 0;
    child_44->field_0.address = addressOf(child_44);
    auto* child_45 = object->field_4.get();
    child_45->field_8.address = addressOf(child_45);
}

// 4B3F10
NamedClassBase* WreckClass_GetOrCreateActivated(WreckClass* self) {
    auto* orCreate = exe::WreckClass_GetOrCreate(self);
    if (orCreate && orCreate->field_28 == 0) callVirtual(orCreate, 3);
    return orCreate;
}

// 4B6980
CloudLightColours* CloudLightColours_ConstructDefault(CloudLightColours* self) {
    self->field_0 = floatBits(0.2f);
    self->field_4 = floatBits(0.2f);
    self->field_8 = floatBits(0.2f);
    self->field_C = 0;
    self->field_10 = floatBits(0.8f);
    self->field_14 = floatBits(0.8f);
    self->field_18 = floatBits(0.8f);
    self->field_1C = 0;
    self->field_20 = floatBits(0.1f);
    self->field_24 = floatBits(0.1f);
    self->field_28 = floatBits(0.3f);
    self->field_2C = 0;
    return self;
}

// 4B7F50
void LiveEffectManager_UnwindBase(LiveEffectManager* self) {
    g_F8765C = 0;
    self->field_0 = kText_A;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::WreckClass_CreateInstance), "auto_effects", "WreckClass_CreateInstance", GAME_MEMBER(WreckClass_CreateInstance)},
    {EXE_ROW(fn::other::BSP_Wreck_Destruct), "auto_effects", "Wreck_Destruct", GAME_MEMBER(Wreck_Destruct)},
    {EXE_ROW(fn::render::BSP_Wreck_PlaceOnSurface), "auto_effects", "Wreck_PlaceOnSurface", GAME_MEMBER(Wreck_PlaceOnSurface)},
    {EXE_ROW(fn::effects::function_4B2A70), "auto_effects", "function_4B2A70", GAME_STDCALL(function_4B2A70)},
    {EXE_ROW(fn::effects::Wreck_SEntityInit), "auto_effects", "Wreck_SEntityInit", GAME_MEMBER(Wreck_SEntityInit)},
    {EXE_ROW(fn::effects::WreckClassRegistry_Construct), "auto_effects", "WreckClassRegistry_Construct", GAME_MEMBER(WreckClassRegistry_Construct)},
    {EXE_ROW(fn::effects::WreckClassRegistry_Destruct), "auto_effects", "WreckClassRegistry_Destruct", GAME_MEMBER(WreckClassRegistry_Destruct)},
    {EXE_ROW(fn::other::BSP_WreckClass_GetOrCreate), "auto_effects", "WreckClass_GetOrCreate", GAME_MEMBER(WreckClass_GetOrCreate)},
    {EXE_ROW(fn::other::BSP_WreckClassRegistry_Clear), "auto_effects", "WreckClassRegistry_Clear", GAME_MEMBER(WreckClassRegistry_Clear)},
    {EXE_ROW(fn::other::BSP_WreckClass_GetOrCreateActivated), "auto_effects", "WreckClass_GetOrCreateActivated", GAME_MEMBER(WreckClass_GetOrCreateActivated)},
    {EXE_ROW(fn::render::BSP_CloudLightColours_ConstructDefault), "auto_effects", "CloudLightColours_ConstructDefault", GAME_MEMBER(CloudLightColours_ConstructDefault)},
    {EXE_ROW(fn::effects::LiveEffectManager_UnwindBase), "auto_effects", "LiveEffectManager_UnwindBase", GAME_MEMBER(LiveEffectManager_UnwindBase)},
};
extern "C" const x32::Fn k3a_004B2590 = GAME_MEMBER(Wreck_Destruct); extern "C" void k3_004B2590(x32::Cpu& c) { k3a_004B2590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B2760 = GAME_MEMBER(Wreck_PlaceOnSurface); extern "C" void k3_004B2760(x32::Cpu& c) { k3a_004B2760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B3D20 = GAME_MEMBER(WreckClass_GetOrCreate); extern "C" void k3_004B3D20(x32::Cpu& c) { k3a_004B3D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B3E60 = GAME_MEMBER(WreckClassRegistry_Clear); extern "C" void k3_004B3E60(x32::Cpu& c) { k3a_004B3E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B3F10 = GAME_MEMBER(WreckClass_GetOrCreateActivated); extern "C" void k3_004B3F10(x32::Cpu& c) { k3a_004B3F10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B6980 = GAME_MEMBER(CloudLightColours_ConstructDefault); extern "C" void k3_004B6980(x32::Cpu& c) { k3a_004B6980(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
