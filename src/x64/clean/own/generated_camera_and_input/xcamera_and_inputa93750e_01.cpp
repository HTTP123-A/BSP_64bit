// xcamera_and_inputa93750e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputa93750e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_inputa93750e {
namespace {
// A93750
void InputManager_InstallActionBinding(InputManager* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, float x8) {
    InputAction* inputAction = pointer<InputAction>(arg1 * 48 + self->field_4);
    auto* inputBindingVector = &inputAction->currentDown;
    if (inputAction->currentDown.field_4 <= arg2) exe::InputBindingVector_Resize(inputBindingVector, arg2 + 1);
    auto* object = as<Object_5>(advance(inputBindingVector->field_0.get(), arg2 * 52));
    object->field_4 = arg3;
    object->field_8 = arg4;
    object->field_C = arg5;
    object->field_10 = arg6;
    object->field_1 = arg3 == 2;
    object->field_14 = arg7;
    object->field_30 = x8;
    exe::InputAction_RebindDeviceReferences(inputAction);
}

// A93830
void InputManager_AppendDescriptorBinding(InputManager* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, float x5) {
    exe::InputAction_AppendDescriptorBinding(arg1 * 48 + self->field_4, arg2, arg3, arg4, x5);
}

// A93880
void InputAction_ClearRegistration(InputAction* self) {
    exe::NativeDwordVector_Resize(&self->holdTime24, 0);
    exe::InputBindingVector_Resize(&self->currentDown, 0);
    if (self->field_2C) {
        auto* child_2C = self->field_2C.get();
        if (child_2C) {
            letGo(child_2C);
            self->field_2C.address = 0;
        }
        self->field_2C.address = 0;
    }
    self->previousDown20 = 0;
}

// A93920
void InputManager_UnregisterAction(InputManager* self, s32 extra, s32 arg1) {
    exe::InputAction_ClearRegistration(arg1 * 48 + self->field_4, extra);
}

// A93940
Object_8* NativeInputActionRecord_Construct(Object_8* self) {
    self->field_0 = 0;
    self->field_1 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_2C.address = 0;
    auto* child_2C = self->field_2C.get();
    self->field_1C = 0.0f;
    self->field_20 = 0;
    self->field_24 = 0.0f;
    self->field_28 = 0;
    if (!child_2C) return self;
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
    return self;
}

// A939C0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_A939C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_NativeInputActionRecord_Destroy;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = esi;
    esi = ecx;
    word18 = edi;
    word10 = esi;
    edi = memory<u32>(esi + 0x2C);
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 1;
    if (zero) goto atA93A0A;
    eax = edi + 4;
    word1C = eax;
    enter(c, entry - 0x1C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::camera::BSP_NativeInputActionRecord_Destroy + 0x37);
    if (eax != 0) goto atA93A03;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x18, eax, game::exe::fn::camera::BSP_NativeInputActionRecord_Destroy + 0x43);
atA93A03:
    memory<u32>(esi + 0x2C) = 0;
atA93A0A:
    edi = esi + 0x10;
    word1C = 0;
    ecx = edi;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x1C, game::exe::fn::camera::BSP_InputBindingVector_Resize, game::exe::fn::camera::BSP_NativeInputActionRecord_Destroy + 0x5B);  // InputBindingVector_Resize
    edi = memory<u32>(edi);
    word1C = edi;
    enter(c, entry - 0x1C, game::exe::fn::crt::free, game::exe::fn::camera::BSP_NativeInputActionRecord_Destroy + 0x63);  // _free_00bf6989
    esi += 4;
    word1C = 0;
    ecx = esi;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x1C, game::exe::fn::words::resize, game::exe::fn::camera::BSP_NativeInputActionRecord_Destroy + 0x7A);  // NativeDwordVector_Resize_00696E70
    ecx = memory<u32>(esi);
    word1C = ecx;
    enter(c, entry - 0x1C, game::exe::fn::crt::free, game::exe::fn::camera::BSP_NativeInputActionRecord_Destroy + 0x82);  // _free_00bf6989
    ecx = wordC;
    edi = word18;
    esi = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// A939C0 typed name kept for callers in this unit
void NativeInputActionRecord_Destroy(Object_10* self) { callVia<u32>(enter_A939C0, ::game::exe::fn::camera::BSP_NativeInputActionRecord_Destroy, self, {}); }   // lane F 17.12: forwards to the plain form at A939C0 (direct), one path; typed text in tools/_retired/laneF_gen

// A93A80
Object_12* NativeInputActionRecord_CopyConstruct(Object_12* self, Object_13* object) {
    self->field_0 = object->field_0;
    self->field_1 = object->field_1;
    auto* object2 = &self->field_4;
    object2->field_0 = 0;
    object2->field_4 = 0;
    object2->field_8 = 0;
    exe::NativeInputContextWords_Assign(object2, 0, &object->field_4);
    auto* inputBindingVector = &self->field_10;
    inputBindingVector->field_0.address = 0;
    inputBindingVector->field_4 = 0;
    inputBindingVector->field_8 = 0;
    exe::NativeInputBindingVector_Assign(inputBindingVector, &object->field_10);
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C.address = 0;
    auto* child_2C = object->field_2C.get();
    if (child_2C) {
        self->field_2C.address = addressOf(child_2C);
        hold(child_2C);
    }
    return self;
}

// A93B30
void NativeInputActionVector_Reserve(Object_3* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 48);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 48;
        Object_12* object = pointer<Object_12>(value + new_);
        if (object) exe::NativeInputActionRecord_CopyConstruct(object, self->field_0 + value);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) exe::NativeInputActionRecord_Destroy(self->field_0 + j * 48, j * 48);
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// A93C10
void NativeInputActionVector_Resize(Object_3* self, s32 count) {
    if (count > self->field_8) exe::NativeInputActionVector_Reserve(self, count);
    const s32 value_4 = self->field_4;
    if (value_4 < count) {
        s32 value = value_4 * 48;
        s32 value2 = count - value_4;
        for (;;) {
            Object_8* object = pointer<Object_8>(self->field_0 + value);
            if (object) exe::NativeInputActionRecord_Construct(object);
            value += 48;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (count < self->field_4) {
        --self->field_4;
        exe::NativeInputActionRecord_Destroy(self->field_4 * 48 + self->field_0, count);
    }
    self->field_4 = count;
}

// A93C80
void InputAction_Configure(InputAction* self, s32 extra, u32 arg1, Object_14* object, s32 arg3) {
    if (arg1 >= u32(self->holdTime24.field_4)) exe::NativeInputActionVector_Resize(&self->holdTime24, arg1 + 1);
    InputAction* inputAction = pointer<InputAction>(s32(arg1 * 48) + self->holdTime24.field_0);
    inputAction->previousDown20 = 1;
    if (u8(arg3) != 0) exe::InputAction_ReplaceListener(inputAction);
    exe::NativeInputContextWords_Assign(&inputAction->holdTime24, extra, object);
    auto* child_0 = object->field_0.get();
    if (child_0 != advance(child_0, object->field_4 * 4)) {
        do {
            const s32 value_0 = child_0->field_0;
            if (value_0 != -1) {
                s32 i = self->currentDown.field_4;
                if (value_0 >= i) {
                    const s32 value = value_0 + 1;
                    auto* inputBindingVector = &self->currentDown;
                    exe::NativeDwordVector_Resize_86A430(inputBindingVector, value);
                    for (; i < value; ++i) inputBindingVector->field_0.get()[i] = 0;
                }
            }
            child_0 = advance(child_0, 4);
        } while (child_0 != advance(object->field_0.get(), object->field_4 * 4));
    }
    exe::InputAction_ActivateContext(inputAction, &self->currentDown, self->field_1C, self->field_20);
}

// ---- functions whose arguments come in registers
void enter_A93920(Cpu& c) { enterPrivate(c, 1, [&] { return InputManager_UnregisterAction(incoming<InputManager*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }
void enter_A93C80(Cpu& c) { enterPrivate(c, 3, [&] { return InputAction_Configure(incoming<InputAction*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0), incomingArgument<Object_14*>(c, 1), incomingArgument<s32>(c, 2)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_InputManager_InstallActionBinding), "auto_camera_and_input", "InputManager_InstallActionBinding", GAME_MEMBER(InputManager_InstallActionBinding)},
    {EXE_ROW(fn::camera_and_input::InputManager_AppendDescriptorBinding), "auto_camera_and_input", "InputManager_AppendDescriptorBinding", GAME_MEMBER(InputManager_AppendDescriptorBinding)},
    {EXE_ROW(fn::camera::BSP_InputAction_ClearRegistration), "auto_camera_and_input", "InputAction_ClearRegistration", GAME_MEMBER(InputAction_ClearRegistration)},
    {s32(game::exe::fn::camera::BSP_InputManager_UnregisterAction), "auto_camera_and_input", "InputManager_UnregisterAction", enter_A93920},
    {EXE_ROW(fn::camera::BSP_NativeInputActionRecord_Construct), "auto_camera_and_input", "NativeInputActionRecord_Construct", GAME_MEMBER(NativeInputActionRecord_Construct)},
    {EXE_ROW(fn::camera::BSP_NativeInputActionRecord_Destroy), "auto_camera_and_input", "NativeInputActionRecord_Destroy", enter_A939C0},
    {EXE_ROW(fn::camera::BSP_NativeInputActionRecord_CopyConstruct), "auto_camera_and_input", "NativeInputActionRecord_CopyConstruct", GAME_MEMBER(NativeInputActionRecord_CopyConstruct)},
    {EXE_ROW(fn::camera::BSP_NativeInputActionVector_Reserve), "auto_camera_and_input", "NativeInputActionVector_Reserve", GAME_MEMBER(NativeInputActionVector_Reserve)},
    {EXE_ROW(fn::camera::BSP_NativeInputActionVector_Resize), "auto_camera_and_input", "NativeInputActionVector_Resize", GAME_MEMBER(NativeInputActionVector_Resize)},
    {s32(game::exe::fn::camera::BSP_InputAction_Configure), "auto_camera_and_input", "InputAction_Configure", enter_A93C80},
};
extern "C" const x32::Fn k3a_00A93A80 = GAME_MEMBER(NativeInputActionRecord_CopyConstruct); extern "C" void k3_00A93A80(x32::Cpu& c) { k3a_00A93A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A93B30 = GAME_MEMBER(NativeInputActionVector_Reserve); extern "C" void k3_00A93B30(x32::Cpu& c) { k3a_00A93B30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A93C10 = GAME_MEMBER(NativeInputActionVector_Resize); extern "C" void k3_00A93C10(x32::Cpu& c) { k3a_00A93C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A93940 = GAME_MEMBER(NativeInputActionRecord_Construct); extern "C" void k3_00A93940(x32::Cpu& c) { k3a_00A93940(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
