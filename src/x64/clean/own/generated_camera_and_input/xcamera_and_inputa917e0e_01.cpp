// xcamera_and_inputa917e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputa917e0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_inputa917e0e {
namespace {
// A917E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_A917E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    eax = arg1;
    wordC = ebx;
    word10 = esi;
    edx = eax + eax * 8;
    word14 = edi;
    edi = ecx + edx * 4;
    edx = arg2;
    eax = eax + eax * 8 + 0x1B;
    esi = ecx + eax * 4;
    memory<u32>(edi + 0x68) = edx;
    ebx = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= ebx) goto atA9180B;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_InputBackend_ConfigureClass + 0x2B);  // LIBCRT_unmatched_00bf6713
atA9180B:
    word18 = ebp;
    ebp = memory<u32>(esi + 4);
    if (ebp <= memory<u32>(esi + 8)) goto atA91819;
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_InputBackend_ConfigureClass + 0x39);  // LIBCRT_unmatched_00bf6713
atA91819:
    word1C = ebx;
    word20 = esi;
    word24 = ebp;
    word28 = esi;
    ecx = entry - 8;
    word2C = ecx;
    ecx = esi;
    enter(c, entry - 0x2C, game::exe::fn::other::fn_A90D00, game::exe::fn::camera::BSP_InputBackend_ConfigureClass + 0x49);
    esi = edi + 0x7C;
    edi = memory<u32>(esi + 8);
    { const u32 left = memory<u32>(esi + 4), right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebp = word18;
    if (carry || zero) goto atA9183A;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_InputBackend_ConfigureClass + 0x5A);  // LIBCRT_unmatched_00bf6713
atA9183A:
    ebx = memory<u32>(esi + 4);
    if (ebx <= memory<u32>(esi + 8)) goto atA91847;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_InputBackend_ConfigureClass + 0x67);  // LIBCRT_unmatched_00bf6713
atA91847:
    word18 = edi;
    word1C = esi;
    word20 = ebx;
    word24 = esi;
    edx = entry - 8;
    word28 = edx;
    ecx = esi;
    enter(c, entry - 0x28, game::exe::fn::other::STL_CheckedDwordVector_EraseRange_004685A0, game::exe::fn::camera::BSP_InputBackend_ConfigureClass + 0x77);  // STL_CheckedDwordVector_EraseRange_004685A0
    eax = arg3;
    if (eax == 0) goto atA91870;
    word18 = eax;
    ecx = esi;
    enter(c, entry - 0x18, game::exe::fn::shared::fn_4F60E0, game::exe::fn::camera::BSP_InputBackend_ConfigureClass + 0x87);
    edi = word14;
    esi = word10;
    ebx = wordC;
    c.esp = entry + 0x10; return;
atA91870:
    edi = arg2;
    { const u32 result = u32(edi); carry = false; zero = result == 0; }
    if (carry || zero) goto atA91891;
    arg2 = 0xFFFFFFFFu;
atA91880:
    eax = entry + 8;
    word18 = eax;
    ecx = esi;
    enter(c, entry - 0x18, game::exe::fn::other::fn_442190, game::exe::fn::camera::BSP_InputBackend_ConfigureClass + 0xAC);
    edi -= 1;
    if (edi != 0) goto atA91880;
atA91891:
    edi = word14;
    esi = word10;
    ebx = wordC;
    c.esp = entry + 0x10; return;
}

// A919F0
void InputAction_ForceHeld(InputAction* self, float amount) {
    self->field_20 = 1;
    self->field_28 = 1;
    self->field_1C = amount;
    self->value = amount;
}

// A91E20
void InputAction_Reset(InputAction* self) {
    auto* child_2C = self->field_2C.get();
    self->field_1C = 0.0f;
    self->field_20 = 0;
    self->value = 0.0f;
    self->field_28 = 0;
    if (!child_2C) return;
    child_2C->field_8 = 0;
    child_2C->field_A = 0;
    child_2C->field_B = 0;
    child_2C->field_D = 0;
    child_2C->field_E = 0;
    child_2C->field_F = 0;
    child_2C->field_10 = 0;
    child_2C->field_9 = 0;
    child_2C->field_C = 0;
    child_2C->field_11 = 0;
    child_2C->field_12 = 0;
    child_2C->field_13 = 0;
    child_2C->field_14 = 0.0f;
    child_2C->field_18 = 0.0f;
    child_2C->field_1C = 0.0f;
    child_2C->field_20 = 0.0f;
}

// A92050
// to polish: 2 places without a name
bool InputAction_AnyBindingForcesUnitScale(InputAction* self) {
    auto* currentDown = self->currentDown.get();
    if (currentDown != advance(currentDown, self->listener * 52)) {
        auto* object = advance(currentDown, self->listener * 52);
        do {
            if (currentDown->field_14 != 0) return true;
            currentDown = advance(currentDown, 52);
        } while (currentDown != object);
    }
    return false;
}

// A92180
void InputManagerBase_Destruct(InputManagerBase* self) {
    g_F8BBF8 = 0;
    self->field_0 = kText_A;
}

// A92260
bool InputManager_IsActionRegistered(InputManager* self, u32 action) {
    if (action < self->field_8 && at<u8>(self->inputAction_4, s32(action) * 48) != 0) return true;
    return false;
}

// A922A0
// to polish: 2 places without a name
void InputManager_RebindAllActions(InputManager* self) {
    auto* inputAction_4 = self->inputAction_4.get();
    if (inputAction_4 != advance(inputAction_4, s32(self->field_8) * 48)) {
        do {
            exe::InputAction_RebindDeviceReferences(inputAction_4);
            inputAction_4 = advance(inputAction_4, 48);
        } while (inputAction_4 != advance(self->inputAction_4.get(), s32(self->field_8) * 48));
    }
}

// A926F0
void InputAction_ApplyModifierName(InputAction* self, String* listener) {
    auto* characters = listener->characters.get();
    if (characters && exe::stricmp(characters, kText_fastRelease) == 0) {
        self->field_B = 1;
        return;
    }
    if (exe::NativeString_EqualsCStringInsensitive(listener, kText_holdPress)) part<u8>(self->currentDown, 0) = 1;
}

// A92790
void InputManager_ReadBindingDescriptor(InputManager* self, s32 arg1, s32 arg2, Object_13* object, float* to) {
    auto* object2 = as<Object_14>(advance(self->inputAction_4.get(), arg1 * 48 + 16));
    if (object2->field_4 <= arg2) {
        object->field_0 = -1;
        object->field_4 = 0;
        object->field_8 = 0;
        object->field_C = -1;
        object->field_10 = 0;
        *to = 0.0f;
        return;
    }
    Object_15* object3 = pointer<Object_15>(arg2 * 52 + object2->field_0);
    object->field_0 = object3->field_4;
    object->field_4 = object3->field_8;
    object->field_8 = object3->field_C;
    object->field_C = object3->field_10;
    object->field_10 = object3->field_14;
    *to = object3->field_30;
}

// A92820
s32 InputManager_CountBindings(InputManager* self, s32 action) {
    return at<s32>(self->inputAction_4, action * 48 + 20);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_InputBackend_ConfigureClass), "auto_camera_and_input", "InputBackend_ConfigureClass", enter_A917E0},
    {EXE_ROW(fn::camera_and_input::InputAction_ForceHeld), "auto_camera_and_input", "InputAction_ForceHeld", GAME_MEMBER(InputAction_ForceHeld)},
    {EXE_ROW(fn::camera::BSP_InputAction_Reset), "auto_camera_and_input", "InputAction_Reset", GAME_MEMBER(InputAction_Reset)},
    {EXE_ROW(fn::camera::BSP_InputAction_AnyBindingForcesUnitScale), "auto_camera_and_input", "InputAction_AnyBindingForcesUnitScale", GAME_MEMBER(InputAction_AnyBindingForcesUnitScale)},
    {EXE_ROW(fn::camera_and_input::InputManagerBase_Destruct), "auto_camera_and_input", "InputManagerBase_Destruct", GAME_MEMBER(InputManagerBase_Destruct)},
    {EXE_ROW(fn::camera::BSP_InputManager_IsActionRegistered), "auto_camera_and_input", "InputManager_IsActionRegistered", GAME_MEMBER(InputManager_IsActionRegistered)},
    {EXE_ROW(fn::input::bindAgain), "auto_camera_and_input", "InputManager_RebindAllActions", GAME_MEMBER(InputManager_RebindAllActions)},
    {EXE_ROW(fn::camera::BSP_InputAction_ApplyModifierName), "auto_camera_and_input", "InputAction_ApplyModifierName", GAME_MEMBER(InputAction_ApplyModifierName)},
    {EXE_ROW(fn::camera_and_input::InputManager_ReadBindingDescriptor), "auto_camera_and_input", "InputManager_ReadBindingDescriptor", GAME_MEMBER(InputManager_ReadBindingDescriptor)},
    {EXE_ROW(fn::camera_and_input::InputManager_CountBindings), "auto_camera_and_input", "InputManager_CountBindings", GAME_MEMBER(InputManager_CountBindings)},
};
extern "C" const x32::Fn k3a_00A917E0 = enter_A917E0; extern "C" void k3_00A917E0(x32::Cpu& c) { k3a_00A917E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A926F0 = GAME_MEMBER(InputAction_ApplyModifierName); extern "C" void k3_00A926F0(x32::Cpu& c) { k3a_00A926F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A91E20 = GAME_MEMBER(InputAction_Reset); extern "C" void k3_00A91E20(x32::Cpu& c) { k3a_00A91E20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
