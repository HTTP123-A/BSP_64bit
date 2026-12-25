// xscene4772c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene4772c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene4772c0e {
namespace {
// 479BD0
void VehicleVisualEntity_SEntityInit(VehicleVisualEntity* self) {
    exe::ClassEntity37_SEntityInitBase(self);
    self->field_18C = 0.0f;
}

// 47B1F0
VehicleVisualClassRegistry* VehicleVisualClassRegistry_Construct(VehicleVisualClassRegistry* self) {
    auto* object = &self->field_4;
    self->field_0 = kTable_VehicleVisualClassRegistry;
    auto* result = exe::function_47A510();
    object->field_4.address = addressOf(result);
    result->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 47B260
void VehicleVisualClassRegistry_DestructBody(VehicleVisualClassRegistry* self) {
    auto* child_4 = self->field_4.field_4.get();
    auto* object = &self->field_4;
    u32 local[2]{};
    exe::function_47ADF0(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    g_E186DC = 0;
    self->field_0 = kText_A;
}

// 47B4E0
void VehicleVisualClassRegistry_DeleteAllClasses(VehicleVisualClassRegistry* self) {
    auto* singleton = exe::VehicleVisualClassRegistry_GetSingleton(self);
    auto* child_4 = singleton->field_4.field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* child_02 = &singleton->field_4;
    Object_8 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(child_02);
    for (;;) {
        auto* singleton2 = exe::VehicleVisualClassRegistry_GetSingleton(0);
        auto* child_42 = singleton2->field_4.field_4.get();
        ::game::checked::checkIteratorOwner(addressOf(child_02), addressOf(&singleton2->field_4));
        if (child_0 == child_42) break;
        ::game::checked::checkIteratorNode(addressOf(child_02), addressOf(child_0));
        auto* child_10 = child_0->field_10.get();
        if (child_10) {
            callVirtual(child_10, 0, {1});
            child_0->field_10.address = 0;
        }
        exe::function_47A2C0(&local);
        child_0 = local.field_4.get();
        child_02 = local.field_0.get();
    }
    auto* singleton3 = exe::VehicleVisualClassRegistry_GetSingleton(0);
    auto* child_43 = singleton3->field_4.field_4->field_4.get();
    auto* object = &singleton3->field_4;
    if (child_43->field_15 == 0) {
        for (;;) {
            exe::function_47A440(object, child_43->field_8);
            auto* child_03 = child_43->field_0.get();
            exe::free(child_43);
            if (child_03->field_15 != 0) break;
            child_43 = child_03;
        }
    }
    auto* child_44 = object->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object->field_4.get();
    object->field_8 = 0;
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object->field_4.get();
    child_46->field_8.address = addressOf(child_46);
}

// 47B9E0
void ClassEntity_SetClass(ClassEntity* self, s32 arg1) {
    self->field_170 = arg1;
}

// 47B9F0
s32 Unknown_Blob40_GreaterByFloat8(u32, u32, float x3, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, float x19) {
    if (!(x3 > x19)) return 0;
    return 1;
}

// 47C240
Transform* Transform_InitTranslation(Transform* self, Vec3* translation) {
    self->parent = translation->x;
    self->vtable = 1.0f;
    const float y = translation->y;
    self->field_4 = 0.0f;
    self->firstChild = y;
    self->capturedTarget = 0.0f;
    const float z = translation->z;
    self->admittedProfile = 0.0f;
    self->field_38 = z;
    self->field_10 = 0.0f;
    self->field_14 = 1.0f;
    self->field_18 = 0.0f;
    self->field_1C = 0.0f;
    self->field_20 = 0.0f;
    self->field_24 = 0.0f;
    self->field_28 = 1.0f;
    self->field_2C = 0.0f;
    self->nextSibling = 1.0f;
    return self;
}

// 47EA00
s32 function_47EA00(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 24u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 24)));
}


x32::Rep rows[] = {
    {EXE_ROW(fn::scene::VehicleVisualEntity_SEntityInit), "auto_scene", "VehicleVisualEntity_SEntityInit", GAME_MEMBER(VehicleVisualEntity_SEntityInit)},
    {EXE_ROW(fn::scene::VehicleVisualClassRegistry_Construct), "auto_scene", "VehicleVisualClassRegistry_Construct", GAME_MEMBER(VehicleVisualClassRegistry_Construct)},
    {EXE_ROW(fn::scene::VehicleVisualClassRegistry_DestructBody), "auto_scene", "VehicleVisualClassRegistry_DestructBody", GAME_MEMBER(VehicleVisualClassRegistry_DestructBody)},
    {EXE_ROW(fn::other::BSP_VehicleVisualClassRegistry_DeleteAllClasses), "auto_scene", "VehicleVisualClassRegistry_DeleteAllClasses", GAME_MEMBER(VehicleVisualClassRegistry_DeleteAllClasses)},
    {EXE_ROW(fn::classEntity::setClass), "auto_scene", "ClassEntity_SetClass", GAME_MEMBER(ClassEntity_SetClass)},
    {EXE_ROW(fn::other::Unknown_Blob40_GreaterByFloat8_0047b9f0), "auto_scene", "Unknown_Blob40_GreaterByFloat8", GAME_CDECL(Unknown_Blob40_GreaterByFloat8)},
    {EXE_ROW(fn::app::BSP_Transform_InitTranslation_0047c240), "auto_scene", "Transform_InitTranslation", GAME_REGISTERS(Transform_InitTranslation)},
    {EXE_ROW(fn::scene::fn_47EA00), "auto_scene", "function_47EA00", GAME_MEMBER(function_47EA00)},
};
extern "C" const x32::Fn k3a_0047B4E0 = GAME_MEMBER(VehicleVisualClassRegistry_DeleteAllClasses); extern "C" void k3_0047B4E0(x32::Cpu& c) { k3a_0047B4E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047EA00 = GAME_MEMBER(function_47EA00); extern "C" void k3_0047EA00(x32::Cpu& c) { k3a_0047EA00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047B9E0 = GAME_MEMBER(ClassEntity_SetClass); extern "C" void k3_0047B9E0(x32::Cpu& c) { k3a_0047B9E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
