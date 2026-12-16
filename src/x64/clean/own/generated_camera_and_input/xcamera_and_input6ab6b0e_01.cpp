// xcamera_and_input6ab6b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_input6ab6b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input6ab6b0e {
namespace {
// 6AB6B0
InputSettings* InputSettings_Construct(InputSettings* self) {
    auto* object = &self->field_8;
    self->scripts = kTable_InputSettings;
    auto* inst = exe::STL_inst();
    object->field_4.address = addressOf(inst);
    inst->field_99 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    auto* object2 = &self->field_24;
    auto* buyHeadNode = exe::STL_Tree_BuyHeadNode();
    object2->field_4.address = addressOf(buyHeadNode);
    buyHeadNode->field_29 = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    auto* object3 = &self->field_54;
    auto* buyHeadNode2 = exe::STL_Tree_BuyHeadNode_69D290();
    object3->field_4.address = addressOf(buyHeadNode2);
    buyHeadNode2->field_15 = 1;
    auto* child_47 = object3->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object3->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object3->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object3->field_8 = 0;
    auto* object4 = &self->field_60;
    auto* buyHeadNode3 = exe::STL_Tree_BuyHeadNode_69D320();
    object4->field_4.address = addressOf(buyHeadNode3);
    buyHeadNode3->field_21 = 1;
    auto* child_410 = object4->field_4.get();
    child_410->field_4.address = addressOf(child_410);
    auto* child_411 = object4->field_4.get();
    child_411->field_0.address = addressOf(child_411);
    auto* child_412 = object4->field_4.get();
    child_412->field_8.address = addressOf(child_412);
    object4->field_8 = 0;
    auto* object5 = &self->field_6C;
    auto* inst2 = as<Object_12>(exe::STL_inst());
    object5->field_4.address = addressOf(inst2);
    inst2->field_99 = 1;
    auto* child_413 = object5->field_4.get();
    child_413->field_4.address = addressOf(child_413);
    auto* child_414 = object5->field_4.get();
    child_414->field_0.address = addressOf(child_414);
    auto* child_415 = object5->field_4.get();
    child_415->field_8.address = addressOf(child_415);
    object5->field_8 = 0;
    exe::LuaStateOwner_Construct(&self->field_78);
    self->field_4 = 0;
    self->field_5 = 0;
    exe::InputSettings_LoadDataTables(self);
    return self;
}

// 6AC030
void InputSettings_LoadForCurrentProfile(InputSettings* self) {
    auto* luaStateOwner = &self->field_78;
    String string{};
    LuaReader luaReader{};
    LuaObject luaObject3{};
    exe::LuaObject_Destruct(&luaReader.field_28, exe::LuaObject_Destruct(&luaObject3, exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(luaStateOwner, &luaReader.field_28), &luaObject3, kText_DefaultPreset)))));
    LuaObject luaObject2{};
    LuaObject luaObject4{};
    exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_GetByNativeString(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(luaStateOwner, &luaObject4), &luaObject2, kText_ControlPresets), &luaReader.field_14, &string)));
    OnGameStack<LuaObject, 20> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    exe::LuaObject_CopyConstruct(&luaObject, &luaReader.field_14);
    exe::InputSettings_ReadKeyboardArchive(self, exe::LuaReader_Construct_placed(&luaReader, &luaObject));
    luaReader.vtable = kTable_LuaReader;
    const s32 tidy = exe::LuaObjectVector_Tidy(&luaReader.field_4);
    luaReader.vtable = kTable_LuaReader_;
    exe::LuaObject_Destruct(&luaReader.field_14, tidy);
    string.destroy();
}

// 6F5840
void* command_building_powerup_binding(CommandBuilding* self) {
    if (!self) return nullptr;
    return &self->field_758;
}

// 78E230
VehicleCameraLimits* VehicleCameraLimits_Initialize(VehicleCameraLimits* self) {
    self->field_0 = -3.1415927f;
    self->field_4 = 3.1415927f;
    self->field_8 = -1.5707964f;
    self->field_C = 1.5707964f;
    return self;
}

// 78E2B0
bool MovCam_AngleWindowContains(MovCam* self, float a, float b) {
    const float heading = self->heading;
    const float submode388 = self->submode388;
    if ((!(submode388 >= heading) || (!(heading > a) && !(a > submode388))) && (!(heading > submode388) || !(heading > a) || !(a > submode388))) {
        const float pitch = self->pitch;
        const float lookTarget390 = self->lookTarget390;
        if ((!(lookTarget390 >= pitch) || (!(pitch > b) && !(b > lookTarget390))) && (!(pitch > lookTarget390) || !(pitch > b) || lookTarget390 >= b)) {
            return true;
        }
    }
    return false;
}

// 78E480
void MovCam_SetZoom(MovCam* self, float x1) {
    self->field_460 = x1;
    exe::Camera_SetFieldOfView(self->camera_1BC, g_F889B4 / x1);
    self->field_4F4 = self->field_460;
}

// 78E770
void CameraModifier_ConstructBase(CameraModifier* self) {
    self->field_0 = kTable_CameraModifier;
}

// 78E780
s32 CameraModifier_SetOwner(CameraModifier* self, s32 arg1) {
    self->field_4 = arg1;
    return arg1;
}

// 78E790
OrbitInputModifier* OrbitInputModifier_Construct(OrbitInputModifier* self) {
    self->yawRateC = 0.0f;
    self->pitchRate14 = 1.5707964f;
    self->distance18 = 2.0f;
    self->pitch10 = 2.0f;
    self->distanceRate1c = 5e+01f;
    self->lastTime20 = 7e+01f;
    self->yaw8 = 0;
    self->owner4 = kTable_OrbitInputModifier;
    self->deckIndex24 = -1.0f;
    self->deckCount28 = -1;
    self->field_28 = 0;
    return self;
}

// 78E870
void GameCameraModifier_TrackTick(GameCameraModifier* self, float x1) {
    if (self->lastTimeC != 0) callVirtual(pointer<void>(self->lastTimeC + 368), 1, {x1});
}

// 78E9E0
s32 function_78E9E0(Object_23* self, s32 arg1) {
    const s32 value_4 = self->field_4;
    return self->field_4 + arg1 * 24;
}

// 78FC60
Object_24* MovCam_GetPathPointPair(MovCam* self, Object_24* object, s32 arg2) {
    auto* result = exe::function_7AD070(self, arg2);
    object->field_0 = result->field_34;
    object->field_4 = result->field_38;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::InputSettings_Construct), "auto_camera_and_input", "InputSettings_Construct", GAME_MEMBER(InputSettings_Construct)},
    {EXE_ROW(fn::camera::BSP_InputSettings_LoadForCurrentProfile), "auto_camera_and_input", "InputSettings_LoadForCurrentProfile", GAME_MEMBER(InputSettings_LoadForCurrentProfile)},
    {EXE_ROW(fn::camera_and_input::command_building_powerup_binding), "auto_camera_and_input", "command_building_powerup_binding", GAME_MEMBER(command_building_powerup_binding)},
    {EXE_ROW(fn::camera::BSP_VehicleCameraLimits_Initialize), "auto_camera_and_input", "VehicleCameraLimits_Initialize", GAME_MEMBER(VehicleCameraLimits_Initialize)},
    {EXE_ROW(fn::other::BSP_MovCam_AngleWindowContains), "auto_camera_and_input", "MovCam_AngleWindowContains", GAME_MEMBER(MovCam_AngleWindowContains)},
    {EXE_ROW(fn::movCam::setZoom), "auto_camera_and_input", "MovCam_SetZoom", GAME_MEMBER(MovCam_SetZoom)},
    {EXE_ROW(fn::camera_and_input::CameraModifier_ConstructBase), "auto_camera_and_input", "CameraModifier_ConstructBase", GAME_MEMBER(CameraModifier_ConstructBase)},
    {EXE_ROW(fn::camera_and_input::CameraModifier_SetOwner), "auto_camera_and_input", "CameraModifier_SetOwner", GAME_MEMBER(CameraModifier_SetOwner)},
    {EXE_ROW(fn::camera::BSP_OrbitInputModifier_Construct), "auto_camera_and_input", "OrbitInputModifier_Construct", GAME_MEMBER(OrbitInputModifier_Construct)},
    {EXE_ROW(fn::camera_and_input::GameCameraModifier_TrackTick), "auto_camera_and_input", "GameCameraModifier_TrackTick", GAME_MEMBER(GameCameraModifier_TrackTick)},
    {EXE_ROW(fn::camera_and_input::fn_78E9E0), "auto_camera_and_input", "function_78E9E0", GAME_MEMBER(function_78E9E0)},
    {EXE_ROW(fn::other::BSP_MovCam_GetPathPointPair), "auto_camera_and_input", "MovCam_GetPathPointPair", GAME_MEMBER(MovCam_GetPathPointPair)},
};
extern "C" const x32::Fn k3a_0078E480 = GAME_MEMBER(MovCam_SetZoom); extern "C" void k3_0078E480(x32::Cpu& c) { k3a_0078E480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078E9E0 = GAME_MEMBER(function_78E9E0); extern "C" void k3_0078E9E0(x32::Cpu& c) { k3a_0078E9E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078FC60 = GAME_MEMBER(MovCam_GetPathPointPair); extern "C" void k3_0078FC60(x32::Cpu& c) { k3a_0078FC60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078E230 = GAME_MEMBER(VehicleCameraLimits_Initialize); extern "C" void k3_0078E230(x32::Cpu& c) { k3a_0078E230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078E2B0 = GAME_MEMBER(MovCam_AngleWindowContains); extern "C" void k3_0078E2B0(x32::Cpu& c) { k3a_0078E2B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078E790 = GAME_MEMBER(OrbitInputModifier_Construct); extern "C" void k3_0078E790(x32::Cpu& c) { k3a_0078E790(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
