// xcamera_and_input42c560_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/view_bridge.h"
#include "xcamera_and_input42c560_calls.h"

namespace game::xcamera_and_input42c560 {
namespace {
// 42C560
s32 CameraMover_GetChaseMatrix(CameraMover* self, s32 arg1) {
    std::memcpy(pointer<void>(arg1), ::camera_input::mover(self).aim.data(), 64u);
    return arg1;
}

// 42CD40
void function_42CD40(u32) {

}

// 42D680
Vec3* Entity_PredictPosition(AnimEntity* self, Vec3* to, float x2) {
    u32 local[3]{};
    auto* result = callVirtual<Vec3*>(self, 13 /* GetVelocityZero */, {local});
    const float x = result->x * x2;
    const float x3 = result->y * x2;
    const float x4 = x2 * result->z;
    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, result);
    to->x = self->field_FC + x;
    to->y = self->field_100 + x3;
    to->z = self->field_104 + x4;
    return to;
}

// 42D700
Object_4* Matrix_ReturnIdentity4x4(Object_4* object) {
    object->field_0 = 1.0f;
    object->field_4 = 0.0f;
    object->field_8 = 0.0f;
    object->field_C = 0.0f;
    object->field_10 = 0.0f;
    object->field_14 = 1.0f;
    object->field_18 = 0.0f;
    object->field_1C = 0.0f;
    object->field_20 = 0.0f;
    object->field_24 = 0.0f;
    object->field_28 = 1.0f;
    object->field_2C = 0.0f;
    object->field_30 = 0.0f;
    object->field_34 = 0.0f;
    object->field_38 = 0.0f;
    object->field_3C = 1.0f;
    return object;
}

// 42D770
Object_5* Entity_GetIdentityMatrix(Object_5* object) {
    object->field_0 = 1.0f;
    object->field_4 = 0.0f;
    object->field_8 = 0.0f;
    object->field_C = 0.0f;
    object->field_10 = 0.0f;
    object->field_14 = 1.0f;
    object->field_18 = 0.0f;
    object->field_1C = 0.0f;
    object->field_20 = 0.0f;
    object->field_24 = 0.0f;
    object->field_28 = 1.0f;
    object->field_2C = 0.0f;
    object->field_30 = 0.0f;
    object->field_34 = 0.0f;
    object->field_38 = 0.0f;
    object->field_3C = 1.0f;
    return object;
}

// 42D800
Object_6* CameraMover_ClearByteC(Object_6* object) {
    object->field_C = 0;
    return object;
}

// 42D810
Vec3* Entity_PickBodyFrameAimPoint_OriginStub(Vec3* to, u32, u32, u32, u32, u32, u32) {
    to->x = 0.0f;
    to->y = 0.0f;
    to->z = 0.0f;
    return to;
}

// 42DBA0
void CameraMover_Release(CameraMover* self) {
    auto* node_338 = self->node_338.get();
    if (node_338) {
        auto* game2 = g_E188A8.get();
        exe::Node_PropagateRootRegistration(node_338, game2, game2->effects);
        auto* node_3382 = self->node_338.get();
        letGo(node_3382);
        self->node_338.address = 0;
    }
    if (self->camera != 0) {
        auto* game3 = g_E188A8.get();
        if (game3->cameraMover_1ED4.get() == self) exe::Game_SetCameraMover(game3, 0);
        self->camera = 0;
    }
}

// 42E950
s32 UnitInstance_NamePointerOrFallback(LargeReconPlaneUnitInstance* self) {
    const s32 value_158 = self->field_158;
    if (value_158 != 0) return value_158;
    return s32(game::exe::var::data::data_E1767D);
}

// 42E960
char* Entity_GetName(AnimEntity* self) {
    auto* p = self->field_15C.length == 0 ? self->field_158.get() : self->field_15C.characters.get();
    if (p) return p;
    return pointer<char>(game::exe::var::data::data_E1767D);
}

// 42FEE0
void TorpedoViewCamera_SetTarget(TorpedoViewCamera* self, Observer* target) {
    auto* observer_14 = self->field_384.observer_14.get();
    auto* object = &self->field_384;
    if (observer_14 != target) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, object);
        object->observer_14.address = addressOf(target);
        if (target) exe::Observer_RegisterPair(target, object);
    }
    auto* camera = g_E188A8->camera.get();
    if (!(camera->flags & 2)) exe::Transform_RefreshWorldMatrix(camera);
    auto* copy4x4X87 = exe::Matrix_Copy4x4X87(&self->field_74, &camera->world);
    ::camera_input::mode(self).offset = self->field_A4;
    ::camera_input::publish(self);
    auto* observer_142 = self->field_384.observer_14.get();
    self->field_3AC = self->field_A8;
    self->field_3B0 = self->field_AC;
    self->field_3B4 = self->field_94;
    self->field_3B8 = self->field_98;
    self->field_3BC = self->field_9C;
    self->field_3C0 = self->field_84;
    self->field_3C4 = self->field_88;
    self->field_3C8 = self->field_8C;
    if (!observer_142) {
        self->field_39C = self->field_A4;
        ::camera_input::mode(self).slide = self->field_A8;
        ::camera_input::mode(self).distance = self->field_AC;
        ::camera_input::publish(self);
        return;
    }
    if (observer_142->field_C8 == 0) exe::EntityPose_RefreshWorld(observer_142, copy4x4X87);
    self->field_39C = observer_142->field_FC;
    ::camera_input::mode(self).slide = observer_142->field_100;
    ::camera_input::mode(self).distance = observer_142->field_104;
    ::camera_input::publish(self);
}

// 4313D0
void Entity_SetName(AnimEntity* self, String* string, u32) {
    auto* string2 = &self->field_15C;
    string2->assign(*string);
}

// 431410
void Entity_SetLocalMatrix(StationaryProp* self, void* to) {
    exe::Matrix_Copy4x4X87(&self->field_74, to);
    self->field_C8 = 0;
    self->field_10C = 0;
    auto* sceneNode_48 = self->sceneNode_48.get();
    while (sceneNode_48) {
        exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
        sceneNode_48 = sceneNode_48->sceneNode_44.get();
    }
}

// 4322C0
Object_17* function_4322C0(Object_17* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    return self;
}

// 432480
void Entity_AppendSelfAsSubEntity(StationaryProp* self, PointerVector* pointerVector) {
    Ref<StationaryProp> local{};
    local.address = addressOf(self);
    local.address = addressOf(self);
    exe::PointerVector_PushBack(pointerVector, &local);
}

// 435120
TorpedoViewCamera* TorpedoViewCamera_Construct(TorpedoViewCamera* self) {
    exe::CameraMover_ConstructBase(self);
    auto* object = &self->field_384;
    self->field_0 = kText_RC;
    self->field_10 = kTable_TorpedoViewCamera;
    self->field_24 = kTable_TorpedoViewCamera_;
    self->field_170 = kTable_TorpedoViewCamera__;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->observer_14.address = 0;
    object->field_10 = 1;
    object->field_0 = kTable_FrontEndManager;
    return self;
}

// 4351B0
s32 function_4351B0(TorpedoViewCamera* self, s32 arg1) {
    return exe::TorpedoViewCamera_ScalarDeletingDtor(advance(self, -36), arg1);
}

// 4351C0
s32 function_4351C0(TorpedoViewCamera* self, s32 arg1) {
    return exe::TorpedoViewCamera_ScalarDeletingDtor(advance(self, -16), arg1);
}

// 4351D0
s32 function_4351D0(TorpedoViewCamera* self, s32 arg1) {
    return exe::TorpedoViewCamera_ScalarDeletingDtor(advance(self, -368), arg1);
}

// 4351E0
s32 ClassId4E_IsKindOf_TorpedoView(TorpedoViewCamera* self, s32 arg1) {
    if (arg1 != 78 && arg1 != 76 && arg1 != 0 && arg1 != self->field_C4) return 0;
    return 1;
}

// 435320
s32 BombViewCamera_GetViewKind() {
    return 0;
}

// 435330
s32 function_435330(BombViewCamera* self, s32 arg1) {
    return exe::BombViewCamera_ScalarDeletingDtor(advance(self, -16), arg1);
}

// 435340
s32 Compiler_BombViewSecondaryDeleteAdjustor(TorpedoViewCamera* self, s32 arg1) {
    return exe::BombViewCamera_ScalarDeletingDtor(advance(self, -368), arg1);
}

// 435350
s32 function_435350(BombViewCamera* self, s32 arg1) {
    return exe::BombViewCamera_ScalarDeletingDtor(advance(self, -36), arg1);
}

// 435360
s32 ClassId4E_IsKindOf_BombView(BombViewCamera* self, s32 arg1) {
    if (arg1 != 78 && arg1 != 76 && arg1 != 0 && arg1 != self->field_C4) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::CameraMover_GetChaseMatrix), "lanec_camera_and_input", "CameraMover_GetChaseMatrix", GAME_MEMBER(CameraMover_GetChaseMatrix)},
    {EXE_ROW(fn::camera_and_input::function_42CD40), "lanec_camera_and_input", "function_42CD40", GAME_STDCALL(function_42CD40)},
    {EXE_ROW(fn::camera_and_input::Entity_PredictPosition), "lanec_camera_and_input", "Entity_PredictPosition", GAME_MEMBER(Entity_PredictPosition)},
    {EXE_ROW(fn::camera_and_input::Matrix_ReturnIdentity4x4), "lanec_camera_and_input", "Matrix_ReturnIdentity4x4", GAME_STDCALL(Matrix_ReturnIdentity4x4)},
    {EXE_ROW(fn::camera_and_input::Entity_GetIdentityMatrix), "lanec_camera_and_input", "Entity_GetIdentityMatrix", GAME_STDCALL(Entity_GetIdentityMatrix)},
    {EXE_ROW(fn::camera_and_input::CameraMover_ClearByteC), "lanec_camera_and_input", "CameraMover_ClearByteC", GAME_STDCALL(CameraMover_ClearByteC)},
    {EXE_ROW(fn::camera_and_input::Entity_PickBodyFrameAimPoint_OriginStub), "lanec_camera_and_input", "Entity_PickBodyFrameAimPoint_OriginStub", GAME_STDCALL(Entity_PickBodyFrameAimPoint_OriginStub)},
    {EXE_ROW(fn::camera_and_input::CameraMover_Release), "lanec_camera_and_input", "CameraMover_Release", GAME_MEMBER(CameraMover_Release)},
    {EXE_ROW(fn::camera_and_input::UnitInstance_NamePointerOrFallback), "lanec_camera_and_input", "UnitInstance_NamePointerOrFallback", GAME_MEMBER(UnitInstance_NamePointerOrFallback)},
    {EXE_ROW(fn::camera_and_input::Entity_GetName), "lanec_camera_and_input", "Entity_GetName", GAME_MEMBER(Entity_GetName)},
    {EXE_ROW(fn::weapons::BSP_TorpedoViewCamera_SetTarget), "lanec_camera_and_input", "TorpedoViewCamera_SetTarget", GAME_MEMBER(TorpedoViewCamera_SetTarget)},
    {EXE_ROW(fn::camera_and_input::Entity_SetName), "lanec_camera_and_input", "Entity_SetName", GAME_MEMBER(Entity_SetName)},
    {EXE_ROW(fn::camera_and_input::Entity_SetLocalMatrix), "lanec_camera_and_input", "Entity_SetLocalMatrix", GAME_MEMBER(Entity_SetLocalMatrix)},
    {EXE_ROW(fn::shared::fn_4322C0), "lanec_camera_and_input", "function_4322C0", GAME_MEMBER(function_4322C0)},
    {EXE_ROW(fn::camera_and_input::Entity_AppendSelfAsSubEntity), "lanec_camera_and_input", "Entity_AppendSelfAsSubEntity", GAME_MEMBER(Entity_AppendSelfAsSubEntity)},
    {EXE_ROW(fn::weapons::BSP_TorpedoViewCamera_Construct), "lanec_camera_and_input", "TorpedoViewCamera_Construct", GAME_MEMBER(TorpedoViewCamera_Construct)},
    {EXE_ROW(fn::camera_and_input::function_4351B0), "lanec_camera_and_input", "function_4351B0", GAME_MEMBER(function_4351B0)},
    {EXE_ROW(fn::camera_and_input::function_4351C0), "lanec_camera_and_input", "function_4351C0", GAME_MEMBER(function_4351C0)},
    {EXE_ROW(fn::camera_and_input::function_4351D0), "lanec_camera_and_input", "function_4351D0", GAME_MEMBER(function_4351D0)},
    {EXE_ROW(fn::camera_and_input::ClassId4E_IsKindOf_TorpedoView), "lanec_camera_and_input", "ClassId4E_IsKindOf_TorpedoView", GAME_MEMBER(ClassId4E_IsKindOf_TorpedoView)},
    {EXE_ROW(fn::camera_and_input::BombViewCamera_GetViewKind), "lanec_camera_and_input", "BombViewCamera_GetViewKind", GAME_STDCALL(BombViewCamera_GetViewKind)},
    {EXE_ROW(fn::camera_and_input::function_435330), "lanec_camera_and_input", "function_435330", GAME_MEMBER(function_435330)},
    {EXE_ROW(fn::camera_and_input::Compiler_BombViewSecondaryDeleteAdjustor), "lanec_camera_and_input", "Compiler_BombViewSecondaryDeleteAdjustor", GAME_MEMBER(Compiler_BombViewSecondaryDeleteAdjustor)},
    {EXE_ROW(fn::camera_and_input::function_435350), "lanec_camera_and_input", "function_435350", GAME_MEMBER(function_435350)},
    {EXE_ROW(fn::camera_and_input::ClassId4E_IsKindOf_BombView), "lanec_camera_and_input", "ClassId4E_IsKindOf_BombView", GAME_MEMBER(ClassId4E_IsKindOf_BombView)},
};
const bool installed = install(rows);
}  // namespace
}
