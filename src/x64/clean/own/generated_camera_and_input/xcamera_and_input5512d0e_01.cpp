// xcamera_and_input5512d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_input5512d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input5512d0e {
namespace {
// 5512D0
Object_2* function_5512D0(IdleCameraShotVector* self, Object_2* object, IdleCameraShotVector* idleCameraShotVector, s32 arg3, s32 arg4) {
    const s32 value_4 = self->field_4;
    s32 value_42{};
    s32 value{};
    s32 value2{};
    if (value_4 != 0) {
        const s32 value_8 = self->field_8;
        const s32 value3 = s32(u32(value_8) - value_4);
        const s32 value4 = value3 / 28;
        if (value4 != 0) {
            checked::checkIteratorRange(value_4, value_8);
            checked::checkIteratorOwner(addressOf(idleCameraShotVector), addressOf(self));
            const s32 value5 = s32(u32(arg3) - value_4);
            const s32 value6 = value5 / 28;
            value2 = value6;
            exe::IdleCameraShotVector_InsertN(self, idleCameraShotVector, arg3, 1, arg4);
            value_42 = self->field_4;
            checked::checkIteratorRange(value_42, self->field_8);
            value = s32(u32(value_42) + u32(value2) * 28);
            checked::checkIteratorPoint(self, value);
            object->field_4 = value;
            object->idleCameraShotVector_0.address = addressOf(self);
            return object;
        }
    }
    value2 = 0;
    exe::IdleCameraShotVector_InsertN(self, idleCameraShotVector, arg3, 1, arg4);
    value_42 = self->field_4;
    checked::checkIteratorRange(value_42, self->field_8);
    value = s32(u32(value_42) + u32(value2) * 28);
    checked::checkIteratorPoint(self, value);
    object->field_4 = value;
    object->idleCameraShotVector_0.address = addressOf(self);
    return object;
}

// 551390
void IdleCameraShotVector_PushBack(IdleCameraShotVector* self, s32 arg1) {
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_8 - value_4;
        const u32 value3 = value2 / 28;
        value = value3;
    }
    Object_2 local{};
    if (value_4 != 0) {
        const s32 value4 = self->field_C - value_4;
        const u32 value5 = value4 / 28;
        if (value < value5) {
            const s32 value_8 = self->field_8;
            part<u8>(local.idleCameraShotVector_0, 0) = 0;
            exe::function_550BF0(value_8, 1, arg1, self, arg1, local.idleCameraShotVector_0);
            self->field_8 = value_8 + 28;
            return;
        }
    }
    const s32 value_82 = self->field_8;
    checked::checkIteratorRange(value_4, value_82);
    exe::function_5512D0(self, &local, self, value_82, arg1);
}

// 556D50
void function_556D50() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 557200
bool TMPL_Vector_ConstructN(Object_5* self, u32 arg1) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (arg1 == 0u) return false;
    if (arg1 > 0x3FFFFFFFu) exe::STL_xlen_throw();
    const s32 allocate2 = exe::STL_allocator_allocate(arg1);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(arg1 * 4);
    return true;
}

// 55BA00
// to polish: 2 places without a name
String* TMPL_StringPair_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::STL_InputDeviceRecord_CopyConstruct(advance(self, 8), advance(string, 8));
    return self;
}

// 5CAFA0
void MovCam_SetOverviewHeight(MovCam* self, float value) {
    self->field_5C = value;
}

// 5CAFB0
void MovCam_ResetDeviationFactor(MovCam* self) {
    self->deviationFactor = self->field_58;
}

// 5CAFC0
void MovCam_ResetOverviewHeight(MovCam* self) {
    self->field_5C = self->field_60;
}

// 5CB900
void MovCam_SetSpeedLimits(MovCam* self, float linear, float angular) {
    self->viktorAngles488 = linear;
    const float x_44 = self->field_44;
    self->field_38 = angular;
    self->field_4C = linear / x_44;
    self->field_50 = angular / x_44;
}

// 5CB940
void MovCam_SetAccelTime(MovCam* self, float seconds) {
    self->field_44 = seconds;
    self->field_4C = self->viktorAngles488 / seconds;
    self->field_50 = self->field_38 / seconds;
}

// 5CB970
void MovCam_ResetSpeedLimits(MovCam* self) {
    const float x_3C = self->field_3C;
    self->viktorAngles488 = x_3C;
    const float x_44 = self->field_44;
    const float x_40 = self->field_40;
    self->field_38 = x_40;
    self->field_4C = x_3C / x_44;
    self->field_50 = x_40 / x_44;
}

// 5CB9C0
void MovCam_ResetAccelTime(MovCam* self) {
    const float x_48 = self->field_48;
    self->field_44 = x_48;
    self->field_4C = self->viktorAngles488 / x_48;
    self->field_50 = self->field_38 / x_48;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::fn_5512D0), "auto_camera_and_input", "function_5512D0", GAME_MEMBER(function_5512D0)},
    {EXE_ROW(fn::camera::BSP_IdleCameraShotVector_PushBack), "auto_camera_and_input", "IdleCameraShotVector_PushBack", GAME_MEMBER(IdleCameraShotVector_PushBack)},
    {EXE_ROW(fn::camera_and_input::fn_556D50), "auto_camera_and_input", "function_556D50", GAME_STDCALL(function_556D50)},
    {EXE_ROW(fn::other::TMPL_Vector_ConstructN_00557200), "auto_camera_and_input", "TMPL_Vector_ConstructN", GAME_MEMBER(TMPL_Vector_ConstructN)},
    {EXE_ROW(fn::camera_and_input::TMPL_StringPair_CopyConstruct), "auto_camera_and_input", "TMPL_StringPair_CopyConstruct", GAME_MEMBER(TMPL_StringPair_CopyConstruct)},
    {EXE_ROW(fn::movCam::setOverviewHeight), "auto_camera_and_input", "MovCam_SetOverviewHeight", GAME_MEMBER(MovCam_SetOverviewHeight)},
    {EXE_ROW(fn::movCam::resetDeviationFactor), "auto_camera_and_input", "MovCam_ResetDeviationFactor", GAME_MEMBER(MovCam_ResetDeviationFactor)},
    {EXE_ROW(fn::movCam::resetOverviewHeight), "auto_camera_and_input", "MovCam_ResetOverviewHeight", GAME_MEMBER(MovCam_ResetOverviewHeight)},
    {EXE_ROW(fn::movCam::setSpeedLimits), "auto_camera_and_input", "MovCam_SetSpeedLimits", GAME_MEMBER(MovCam_SetSpeedLimits)},
    {EXE_ROW(fn::movCam::setAccelTime), "auto_camera_and_input", "MovCam_SetAccelTime", GAME_MEMBER(MovCam_SetAccelTime)},
    {EXE_ROW(fn::camera_and_input::MovCam_ResetSpeedLimits), "auto_camera_and_input", "MovCam_ResetSpeedLimits", GAME_MEMBER(MovCam_ResetSpeedLimits)},
    {EXE_ROW(fn::movCam::resetAccelTime), "auto_camera_and_input", "MovCam_ResetAccelTime", GAME_MEMBER(MovCam_ResetAccelTime)},
};
extern "C" const x32::Fn k3a_005512D0 = GAME_MEMBER(function_5512D0); extern "C" void k3_005512D0(x32::Cpu& c) { k3a_005512D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00551390 = GAME_MEMBER(IdleCameraShotVector_PushBack); extern "C" void k3_00551390(x32::Cpu& c) { k3a_00551390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00556D50 = GAME_STDCALL(function_556D50); extern "C" void k3_00556D50(x32::Cpu& c) { k3a_00556D50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00557200 = GAME_MEMBER(TMPL_Vector_ConstructN); extern "C" void k3_00557200(x32::Cpu& c) { k3a_00557200(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
