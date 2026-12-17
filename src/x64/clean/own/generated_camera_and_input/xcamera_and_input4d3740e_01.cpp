// xcamera_and_input4d3740e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_input4d3740e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input4d3740e {
namespace {
// 4D3740
Object_1* function_4D3740(Object_1* self, Object_1* object) {
    if (self != object) {
        const s32 value_4 = object->field_4;
        if (value_4 != 0) {
            const s32 value_8 = object->field_8;
            const u32 value = value_8 - value_4 >> 2;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 2) : 0u;
                if (value <= value2) {
                    exe::function_4C2E30(value_4, value_8, value_42);
                    const s32 value_43 = object->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = self->field_4 + (object->field_8 - value_43 >> 2) * 4;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 2) : 0u;
                if (value <= value4) {
                    const s32 value5 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
                    const s32 value6 = value_4 + value5 * 4;
                    exe::function_4C2E30(value_4, value6, value_42);
                    self->field_8 = exe::function_4C5530(self, value6, object->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) exe::free(value_42);
                const s32 value_44 = object->field_4;
                const s32 value7 = value_44 != 0 ? object->field_8 - value_44 >> 2 : 0;
                if (exe::function_4D1630(self, value7)) {
                    self->field_8 = exe::function_4C5530(self, object->field_4, object->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::function_4CB1E0(self);
    }
    return self;
}

// 4D9480
bool InputRepeat_ActionFired(InputRepeat* self, s32 arg1) {
    s32 local{};
    local = arg1;
    auto* singleton = exe::InputManager_GetSingleton(self);
    Object_4* object = pointer<Object_4>(local * 48 + singleton->field_4);
    if (object->field_28 != 0 && object->field_20 == 0) {
        void* p = &self->field_5C8;
        auto* result = exe::function_4D6900(p, &local);
        if (!(*result >= self->field_64C)) {
            auto* result2 = exe::function_4D6900(p, &local);
            *result2 = self->field_64C;
            return true;
        }
    }
    return false;
}

// 4DCEB0
void InputConfiguration_Destroy(InputConfiguration* self) {
    const s32 value_514 = self->field_514;
    if (value_514 != 0) exe::free(value_514);
    self->field_514 = 0;
    self->field_518 = 0;
    self->field_51C = 0;
    const s32 value_504 = self->field_504;
    if (value_504 != 0) exe::free(value_504);
    self->field_504 = 0;
    self->field_508 = 0;
    self->field_50C = 0;
    const s32 value_4F4 = self->field_4F4;
    if (value_4F4 != 0) exe::free(value_4F4);
    self->field_4F4 = 0;
    self->field_4F8 = 0;
    self->field_4FC = 0;
    const s32 value_4E4 = self->field_4E4;
    if (value_4E4 != 0) exe::free(value_4E4);
    auto* object = &self->field_4D0;
    self->field_4E4 = 0;
    self->field_4E8 = 0;
    self->field_4EC = 0;
    const s32 value_4 = object->field_4;
    if (value_4 != 0) {
        exe::STL_inst(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    exe::LuaStateOwner_Close(self);
}

// 4E5850
CameraPath* CameraPath_Construct(CameraPath* self, s32 id) {
    exe::GameEntity_Construct(self, 0, id);
    auto* cameraPathComponent = &self->field_1E4;
    exe::CameraPathComponent_Construct(cameraPathComponent, self);
    cameraPathComponent->field_0 = kText_PfN;
    self->table = kText_PiN;
    self->field_10 = kText_fN;
    self->field_24 = kTable_CameraPath;
    self->field_170 = kText_pYN;
    self->field_C4 = 74;
    return self;
}

// 4E58E0
void CameraPath_Destruct(CameraPath* self, s32 entity) {
    auto* cameraPathComponent = &self->field_1E4;
    self->table = kText_PiN;
    self->field_10 = kText_fN;
    self->field_24 = kTable_CameraPath;
    self->field_170 = kText_pYN;
    cameraPathComponent->field_0 = kText_PfN;
    exe::PathComponent_Destruct(cameraPathComponent);
    exe::GameEntity_Destruct(self, entity);
}

// 4E5BB0
s32 FreeCamera_SetMatrixReturnZero(u32, FreeCamera* freeCamera, u32, u32) {
    exe::FreeCamera_SetMatrix(freeCamera);
    return 0;
}

// 4E6920
s32 CameraPath_IsKindOf(CameraPath* self, s32 arg1) {
    if (arg1 != 74 && arg1 != 1 && arg1 != 0 && arg1 != self->field_C4) return 0;
    return 1;
}

// 4E7E90
s32 CameraPath_RegisterInWorldLists(CameraPath* self) {
    exe::GameEntity_RegisterInParentEntityList(self);
    return exe::UnitList_PushBack(&self->field_30->field_390, self);
}

// 4E7EB0
Object_13* CameraPath_UnregisterFromWorldLists(CameraPath* self) {
    exe::game_entity_unlink_from_parent_list(self);
    auto* child_30 = self->field_30.get();
    auto* child_394 = child_30->field_394.get();
    auto* unitList = &child_30->field_390;
    while (child_394) {
        if (child_394->cameraPath_8.get() == self) {
            auto* eraseNode = exe::UnitList_EraseNode(unitList, child_394);
            return eraseNode;
        }
        child_394 = child_394->field_4.get();
    }
    return child_394;
}

// 4EA760
CameraPath* CameraPath_CreateFromScene(s32 extra, s32 arg1, s32 arg2, u32, u32) {
    auto* new_ = exe::operator_new(528);
    std::memset(new_, 0, 528u);
    String string{};
    CameraPath* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(&string, extra);
        construct = exe::CameraPath_Construct(new_, u16(exe::EntityNetworkId_FromNameStub(string.length, string.characters)));
    }
    u32 local[16]{};
    std::memcpy(local, pointer<void>(arg2), 64u);
    callVirtual(construct, 38, {arg1, g_E188A8->field_19CC, local});
    auto* string2 = &construct->field_154;
    s32 value{};
    if (extra == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(extra))));
    }
    exe::NativeString_Resize(string2, value, 0);
    auto* characters = string2->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(extra), u32(string2->length));
    return construct;
}

// 53D700
void FreeCamera_SetMatrix(FreeCamera* self) {
    exe::Matrix_Copy4x4X87(game::exe::var::data::data_E192B0, self);
    g_E192A9 = 1;
}

// 54EEF0
s32 function_54EEF0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 28u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 28)));
}

// ---- functions whose arguments come in registers
void enter_4E58E0(Cpu& c) { enterPrivate(c, 0, [&] { return CameraPath_Destruct(incoming<CameraPath*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_4EA760(Cpu& c) { enterPrivate(c, 4, [&] { return CameraPath_CreateFromScene(incoming<s32>(c.edx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<u32>(c, 2), incomingArgument<u32>(c, 3)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::byteList::assign), "auto_camera_and_input", "function_4D3740", GAME_MEMBER(function_4D3740)},
    {EXE_ROW(fn::camera::BSP_InputRepeat_ActionFired), "auto_camera_and_input", "InputRepeat_ActionFired", GAME_MEMBER(InputRepeat_ActionFired)},
    {EXE_ROW(fn::camera_and_input::InputConfiguration_Destroy), "auto_camera_and_input", "InputConfiguration_Destroy", GAME_MEMBER(InputConfiguration_Destroy)},
    {EXE_ROW(fn::camera::BSP_CameraPath_Construct), "auto_camera_and_input", "CameraPath_Construct", GAME_MEMBER(CameraPath_Construct)},
    {s32(game::exe::fn::camera::BSP_CameraPath_Destruct), "auto_camera_and_input", "CameraPath_Destruct", enter_4E58E0},
    {EXE_ROW(fn::camera::BSP_FreeCamera_SetMatrixReturnZero), "auto_camera_and_input", "FreeCamera_SetMatrixReturnZero", GAME_STDCALL(FreeCamera_SetMatrixReturnZero)},
    {EXE_ROW(fn::models::BSP_CameraPath_IsKindOf), "auto_camera_and_input", "CameraPath_IsKindOf", GAME_MEMBER(CameraPath_IsKindOf)},
    {EXE_ROW(fn::camera_and_input::CameraPath_RegisterInWorldLists), "auto_camera_and_input", "CameraPath_RegisterInWorldLists", GAME_MEMBER(CameraPath_RegisterInWorldLists)},
    {EXE_ROW(fn::camera_and_input::CameraPath_UnregisterFromWorldLists), "auto_camera_and_input", "CameraPath_UnregisterFromWorldLists", GAME_MEMBER(CameraPath_UnregisterFromWorldLists)},
    {s32(game::exe::fn::camera::BSP_CameraPath_CreateFromScene), "auto_camera_and_input", "CameraPath_CreateFromScene", enter_4EA760},
    {EXE_ROW(fn::camera::BSP_FreeCamera_SetMatrix), "auto_camera_and_input", "FreeCamera_SetMatrix", GAME_MEMBER(FreeCamera_SetMatrix)},
    {EXE_ROW(fn::camera_and_input::fn_54EEF0), "auto_camera_and_input", "function_54EEF0", GAME_MEMBER(function_54EEF0)},
};
extern "C" const x32::Fn k3a_004D3740 = GAME_MEMBER(function_4D3740); extern "C" void k3_004D3740(x32::Cpu& c) { k3a_004D3740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004E5850 = GAME_MEMBER(CameraPath_Construct); extern "C" void k3_004E5850(x32::Cpu& c) { k3a_004E5850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0053D700 = GAME_MEMBER(FreeCamera_SetMatrix); extern "C" void k3_0053D700(x32::Cpu& c) { k3a_0053D700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054EEF0 = GAME_MEMBER(function_54EEF0); extern "C" void k3_0054EEF0(x32::Cpu& c) { k3a_0054EEF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004E58E0 = &::game::xcamera_and_input4d3740e::enter_4E58E0; extern "C" void k3_004E58E0(x32::Cpu& c) { k3a_004E58E0(c); }   // K3 direct target (batch 6: adapter of this module)
