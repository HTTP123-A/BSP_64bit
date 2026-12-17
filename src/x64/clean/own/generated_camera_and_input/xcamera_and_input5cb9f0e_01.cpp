// xcamera_and_input5cb9f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_input5cb9f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input5cb9f0e {
namespace {
// 5CB9F0
void MovCam_SetLinearSpeedLimit(MovCam* self, float value) {
    self->viktorAngles488 = value;
    const float x_44 = self->field_44;
    self->field_4C = value / x_44;
    self->field_50 = self->field_38 / x_44;
}

// 5CBA20
void MovCam_SetAngularSpeedLimit(MovCam* self, float x1) {
    self->field_38 = x1;
    const float x_44 = self->field_44;
    self->field_4C = self->viktorAngles488 / x_44;
    self->field_50 = x1 / x_44;
}

// 5CD070
// to polish: 6 places without a name
VehicleCameraRow* VehicleCameraRow_CopyConstruct(VehicleCameraRow* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    std::memcpy(&self->field_8, advance(string, 8), 64u);
    self->field_48 = at<s32>(string, 72);
    self->field_4C = at<s32>(string, 76);
    self->field_50 = at<s32>(string, 80);
    self->field_54 = at<s32>(string, 84);
    self->field_58 = at<u8>(string, 88);
    return self;
}

// 5CD0F0
void MovCam_SpectateUnit(MovCam* self, s32 arg1) {
    exe::FrontEndManager_PushInterfaceRequest(g_E198C4, 43, arg1);
    exe::HudMovieScreen_EnsureMovCam(self);
    exe::MovCam_SetTarget(self->movCam_30, arg1);
}

// 5CD160
MovCam* MovCam_EnsureTarget(MovCam* self) {
    if (self->submode388 == 0) {
        const s32 global_E188D8 = g_E188D8;
        exe::FrontEndManager_PushInterfaceRequest(g_E198C4, 43, global_E188D8);
        exe::HudMovieScreen_EnsureMovCam(self);
        exe::MovCam_SetTarget(self->movCam_30, global_E188D8);
    }
    return self->movCam_30.get();
}

// 5CD260
// to polish: 2 places without a name
void VehicleCameraArray_ReserveCapacity(VehicleCameraArray* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 92);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 92;
        auto* vehicleCameraRow = as<VehicleCameraRow>(&new_->items_0[value]);
        if (vehicleCameraRow) exe::VehicleCameraRow_CopyConstruct(vehicleCameraRow, &self->field_0->items_0[value]);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(child_0, j * 92 + 4));
        auto* string = as<String>(child_0 + j);
        if (sizedStoragePool) {
            const s32 value3 = string->length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value3, 1);
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// 5CD640
void VehicleCameraArray_Resize(VehicleCameraArray* self, s32 arg1) {
    if (arg1 > self->field_8) exe::VehicleCameraArray_ReserveCapacity(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        auto* string = as<String>(self->field_0.get() + i);
        if (string) {
            string->length = 0;
            string->characters.address = 0;
            exe::VehicleCameraLimits_Initialize(advance(string, 72));
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        auto* string2 = as<String>(self->field_0.get() + self->field_4);
        string2->destroy();
    }
    self->field_4 = arg1;
}

// 5CD820
String* VehicleCameraArray_At(VehicleCameraArray* self, s32 extra, s32 arg1) {
    if (arg1 >= self->field_4) exe::VehicleCameraArray_Resize(self, extra, arg1 + 1);
    return as<String>(self->field_0.get() + arg1);
}

// 606250
u8 InputManager_IsActionEnabled(InputManager* self, s32 action) {
    auto* singleton = exe::InputManager_GetSingleton(self);
    return at<u8>(singleton->field_4, action * 48 + 1);
}

// 64A740
s32 Math_SignFloat(float value) {
    if (0.0f > value) return -1;
    if (!(value > 0.0f)) return 0;
    return 1;
}

// 6965A0
void Game_InputDeadlineCallback() {
    exe::Game_RecordActionDeadlines(g_E188A8);
}

// 696DE0
// to polish: 8 places without a name
void NativeInputModifierVector_Reserve(Object_10* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = as<Object_11>(exe::operator_new(arg1 * 20));
    auto* object = new_;
    const s32 value = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            auto* object2 = as<Object_12>(advance(child_0, i * 20));
            at<s32>(object, i * 20) = at<s32>(child_0, i * 20);
            at<s32>(object, i * 20 + 4) = object2->field_4;
            at<s32>(object, i * 20 + 8) = object2->field_8;
            at<s32>(object, i * 20 + 12) = object2->field_C;
            at<s32>(object, i * 20 + 16) = object2->field_10;
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// ---- functions whose arguments come in registers
void enter_5CD820(Cpu& c) { enterPrivate(c, 1, [&] { return VehicleCameraArray_At(incoming<VehicleCameraArray*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MovCam_SetLinearSpeedLimit), "auto_camera_and_input", "MovCam_SetLinearSpeedLimit", GAME_MEMBER(MovCam_SetLinearSpeedLimit)},
    {EXE_ROW(fn::other::BSP_MovCam_SetAngularSpeedLimit), "auto_camera_and_input", "MovCam_SetAngularSpeedLimit", GAME_MEMBER(MovCam_SetAngularSpeedLimit)},
    {EXE_ROW(fn::camera::BSP_VehicleCameraRow_CopyConstruct), "auto_camera_and_input", "VehicleCameraRow_CopyConstruct", GAME_MEMBER(VehicleCameraRow_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_MovCam_SpectateUnit), "auto_camera_and_input", "MovCam_SpectateUnit", GAME_MEMBER(MovCam_SpectateUnit)},
    {EXE_ROW(fn::movCam::ensureTarget), "auto_camera_and_input", "MovCam_EnsureTarget", GAME_MEMBER(MovCam_EnsureTarget)},
    {EXE_ROW(fn::camera::BSP_VehicleCameraArray_ReserveCapacity), "auto_camera_and_input", "VehicleCameraArray_ReserveCapacity", GAME_MEMBER(VehicleCameraArray_ReserveCapacity)},
    {EXE_ROW(fn::camera::BSP_VehicleCameraArray_Resize), "auto_camera_and_input", "VehicleCameraArray_Resize", GAME_MEMBER(VehicleCameraArray_Resize)},
    {s32(game::exe::fn::camera::BSP_VehicleCameraArray_At), "auto_camera_and_input", "VehicleCameraArray_At", enter_5CD820},
    {EXE_ROW(fn::camera::BSP_InputManager_IsActionEnabled), "auto_camera_and_input", "InputManager_IsActionEnabled", GAME_MEMBER(InputManager_IsActionEnabled)},
    {EXE_ROW(fn::other::BSP_Math_SignFloat_0064A740), "auto_camera_and_input", "Math_SignFloat", GAME_STDCALL(Math_SignFloat)},
    {EXE_ROW(fn::camera::BSP_Game_InputDeadlineCallback), "auto_camera_and_input", "Game_InputDeadlineCallback", GAME_STDCALL(Game_InputDeadlineCallback)},
    {EXE_ROW(fn::camera::BSP_NativeInputModifierVector_Reserve), "auto_camera_and_input", "NativeInputModifierVector_Reserve", GAME_MEMBER(NativeInputModifierVector_Reserve)},
};
extern "C" const x32::Fn k3a_005CD070 = GAME_MEMBER(VehicleCameraRow_CopyConstruct); extern "C" void k3_005CD070(x32::Cpu& c) { k3a_005CD070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CD260 = GAME_MEMBER(VehicleCameraArray_ReserveCapacity); extern "C" void k3_005CD260(x32::Cpu& c) { k3a_005CD260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CD0F0 = GAME_MEMBER(MovCam_SpectateUnit); extern "C" void k3_005CD0F0(x32::Cpu& c) { k3a_005CD0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CD160 = GAME_MEMBER(MovCam_EnsureTarget); extern "C" void k3_005CD160(x32::Cpu& c) { k3a_005CD160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00606250 = GAME_MEMBER(InputManager_IsActionEnabled); extern "C" void k3_00606250(x32::Cpu& c) { k3a_00606250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00696DE0 = GAME_MEMBER(NativeInputModifierVector_Reserve); extern "C" void k3_00696DE0(x32::Cpu& c) { k3a_00696DE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CB9F0 = GAME_MEMBER(MovCam_SetLinearSpeedLimit); extern "C" void k3_005CB9F0(x32::Cpu& c) { k3a_005CB9F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CBA20 = GAME_MEMBER(MovCam_SetAngularSpeedLimit); extern "C" void k3_005CBA20(x32::Cpu& c) { k3a_005CBA20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005CD820 = &::game::xcamera_and_input5cb9f0e::enter_5CD820; extern "C" void k3_005CD820(x32::Cpu& c) { k3a_005CD820(c); }   // K3 direct target (batch 6: adapter of this module)
