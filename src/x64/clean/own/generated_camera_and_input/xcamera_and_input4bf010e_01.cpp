// xcamera_and_input4bf010e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_input4bf010e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input4bf010e {
namespace {
// 4BF010
Object_1* function_4BF010(Object_1* self, Object_1* object, Object_1* object2, u32, u32, u32) {
    for (; self != object; self = advance(self, 4)) {
        if (object2) object2->field_0 = self->field_0;
        object2 = advance(object2, 4);
    }
    return object2;
}

// 4C2E30
void function_4C2E30(s32* to, s32* to2, s32 arg3) {
    Object_2* object = pointer<Object_2>(arg3 - s32(addressOf(to)));
    for (; to != to2; ++to) at<s32>(object, s32(addressOf(to))) = *to;
}

// 4C3230
void function_4C3230(Object_3* self, s32 i, s32* to, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) self->field_0 = *to;
        self = advance(self, 4);
    }
}

// 4C4300
// to polish: 2 places without a name
void GameInputContexts_ApplyLevels(GameInputContexts* self, s32 level) {
    auto* gameInputContexts = advance(self, s32((u32(level) + 86) << 4));
    s32 value{};
    u32 i{};
    for (;;) {
        auto* singleton = exe::InputManager_GetSingleton(self);
        s32 value2 = 1;
        do {
            if (exe::InputManager_GetContextLevel(singleton, value2) == level) exe::InputManager_SetContextLevel(singleton, value2, 0);
            ++value2;
        } while (value2 < 26);
        for (i = 0u; i < exe::function_4B4C50(gameInputContexts); ++i) {
            checked::checkIndex<4>(gameInputContexts, i);
            value = at<s32>(gameInputContexts->field_4, s32(i << 2));
            if (exe::InputManager_GetContextLevel(singleton, value) < level) exe::InputManager_SetContextLevel(singleton, value, level);
        }
        if (level <= 1) return;
        --level;
        auto* gameInputContexts2 = advance(gameInputContexts, -16);
        self = gameInputContexts;
        gameInputContexts = gameInputContexts2;
    }
}

// 4C5070
float InputManager_GetActionHoldTime(InputManager* self, s32 action) {
    auto* singleton = exe::InputManager_GetSingleton(self);
    return at<float>(singleton->field_4, action * 48 + 36);
}

// 4C5140
void InputManager_SetContextLevel5(InputManager* self, s32 arg1) {
    exe::InputManager_SetContextLevel(exe::InputManager_GetSingleton(self), arg1, 5);
}

// 4C5620
// to polish: 3 places without a name
void function_4C5620(Object_1* object, Object_1* object2, Object_1* object3) {
    if (object != object2) {
        Object_7* object4 = pointer<Object_7>(s32(addressOf(object3) - addressOf(object2)));
        for (;;) {
            auto* object5 = advance(object2, -4);
            at<s32>(object4, s32(addressOf(object5))) = at<s32>(object2, -4);
            if (object5 == object) break;
            object2 = object5;
        }
    }
}

// 4C8630
Object_9* function_4C8630(Object_8* self, Object_9* object, Object_8* object2, s32* to, Object_8* object3, s32* to2) {
    checked::checkIteratorOwner(addressOf(object2), addressOf(object3));
    if (to != to2) {
        auto* child_8 = self->field_8.get();
        auto* p = advance(to, s32((addressOf(child_8) - addressOf(to2)) & 0xFFFFFFFCu));
        Object_10* object4 = pointer<Object_10>(s32(addressOf(to) - addressOf(to2)));
        for (; to2 != child_8; to2 = advance(to2, 4)) at<s32>(object4, s32(addressOf(to2))) = *to2;
        self->field_8.address = addressOf(p);
    }
    object->field_4.address = addressOf(to);
    object->field_0.address = addressOf(object2);
    return object;
}

// 4CB1E0
void function_4CB1E0(Object_8* self) {
    auto* child_8 = self->field_8.get();
    checked::checkIteratorRange(at<u32>(self, 4), addressOf(child_8));
    auto* child_4 = self->field_4.get();
    checked::checkIteratorRange(addressOf(child_4), at<u32>(self, 8));
    Object_9 local{};
    exe::function_4C8630(self, &local, self, child_4, self, child_8);
}

// 4CEED0
void function_4CEED0() {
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

// 4D1630
bool function_4D1630(Object_13* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_4CEED0();
    auto* result = exe::function_4B86E0(bad_alloc_std);
    self->field_4.address = addressOf(result);
    self->field_8.address = addressOf(result);
    self->field_C = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 4));
    return true;
}

// 4D1D00
// to polish: 5 places without a name
void function_4D1D00(Object_15* self, u32, Object_1* object, u32 arg3, Object_16* object2) {
    Object_17 local{};
    local.field_0.address = addressOf(object2);
    local.field_0.address = local.field_0->field_0.address;
    auto* child_4 = self->field_4.get();
    const u32 value = child_4 ? u32(s32(self->field_C.address - addressOf(child_4)) >> 2) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 2 : 0;
    if (u32(s32(maxItems(4)) - value2) < arg3) exe::function_4CEED0();
    const s32 value3 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 2 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        auto* child_8 = self->field_8.get();
        if (u32(s32(addressOf(child_8) - addressOf(object)) >> 2) >= arg3) {
            const s32 value4 = arg3 * 4;
            Object_1* object3 = pointer<Object_1>(s32(addressOf(child_8)) - value4);
            self->field_8.address = addressOf(exe::function_4C8D50(self, object3, child_8, child_8));
            exe::function_4C5620(object, object3, child_8);
            exe::function_4C2F80(object, advance(object, value4), &local);
            return;
        }
        const s32 value5 = arg3 * 4;
        exe::function_4C8D50(self, object, child_8, advance(object, value5));
        auto* child_82 = self->field_8.get();
        exe::function_4C8450(self, child_82, s32(arg3) - (s32(addressOf(child_82) - addressOf(object)) >> 2), &local);
        self->field_8.address = addressOf(advance(self->field_8.get(), value5));
        exe::function_4C2F80(object, s32(self->field_8.address) - value5, &local);
        return;
    }
    const s32 value6 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(4)) - value6) >= value ? pointer<Bad_alloc_std>(s32(value) + value6) : nullptr;
    const s32 value7 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 2 : 0;
    if (addressOf(bad_alloc_std) < u32(value7 + s32(arg3))) {
        const s32 value8 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 2 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value8 + s32(arg3));
    }
    auto* result = exe::function_4B86E0(bad_alloc_std);
    auto* result2 = exe::function_4C8450(self, exe::function_4BF010(self->field_4, object, result, self, arg3, 0), arg3, &local);
    auto* child_83 = self->field_8.get();
    part<u8>(local.field_0, 0) = 0;
    exe::function_4BF010(object, child_83, result2, self, arg3, local.field_0);
    auto* child_42 = self->field_4.get();
    const s32 value9 = child_42 ? s32(self->field_8.address - addressOf(child_42)) >> 2 : 0;
    const s32 value10 = s32(arg3) + value9;
    if (child_42) exe::free(child_42);
    self->field_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 4));
    self->field_8.address = addressOf(advance(result, value10 * 4));
    self->field_4.address = addressOf(result);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::fn_4BF010), "auto_camera_and_input", "function_4BF010", GAME_REGISTERS(function_4BF010)},
    {EXE_ROW(fn::camera_and_input::fn_4C2E30), "auto_camera_and_input", "function_4C2E30", GAME_CDECL(function_4C2E30)},
    {EXE_ROW(fn::camera_and_input::function_4C3230), "auto_camera_and_input", "function_4C3230", GAME_REGISTERS(function_4C3230)},
    {EXE_ROW(fn::camera::BSP_GameInputContexts_ApplyLevels), "auto_camera_and_input", "GameInputContexts_ApplyLevels", GAME_MEMBER(GameInputContexts_ApplyLevels)},
    {EXE_ROW(fn::camera::BSP_InputManager_GetActionHoldTime), "auto_camera_and_input", "InputManager_GetActionHoldTime", GAME_MEMBER(InputManager_GetActionHoldTime)},
    {EXE_ROW(fn::camera::BSP_InputManager_SetContextLevel5), "auto_camera_and_input", "InputManager_SetContextLevel5", GAME_MEMBER(InputManager_SetContextLevel5)},
    {EXE_ROW(fn::camera_and_input::fn_4C5620), "auto_camera_and_input", "function_4C5620", GAME_CDECL(function_4C5620)},
    {EXE_ROW(fn::camera_and_input::fn_4C8630), "auto_camera_and_input", "function_4C8630", GAME_MEMBER(function_4C8630)},
    {EXE_ROW(fn::camera_and_input::fn_4CB1E0), "auto_camera_and_input", "function_4CB1E0", GAME_MEMBER(function_4CB1E0)},
    {EXE_ROW(fn::camera_and_input::fn_4CEED0), "auto_camera_and_input", "function_4CEED0", GAME_STDCALL(function_4CEED0)},
    {EXE_ROW(fn::camera_and_input::fn_4D1630), "auto_camera_and_input", "function_4D1630", GAME_MEMBER(function_4D1630)},
    {EXE_ROW(fn::camera_and_input::function_4D1D00), "auto_camera_and_input", "function_4D1D00", GAME_MEMBER(function_4D1D00)},
};
extern "C" const x32::Fn k3a_004C4300 = GAME_MEMBER(GameInputContexts_ApplyLevels); extern "C" void k3_004C4300(x32::Cpu& c) { k3a_004C4300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C5070 = GAME_MEMBER(InputManager_GetActionHoldTime); extern "C" void k3_004C5070(x32::Cpu& c) { k3a_004C5070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C5140 = GAME_MEMBER(InputManager_SetContextLevel5); extern "C" void k3_004C5140(x32::Cpu& c) { k3a_004C5140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C8630 = GAME_MEMBER(function_4C8630); extern "C" void k3_004C8630(x32::Cpu& c) { k3a_004C8630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CB1E0 = GAME_MEMBER(function_4CB1E0); extern "C" void k3_004CB1E0(x32::Cpu& c) { k3a_004CB1E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CEED0 = GAME_STDCALL(function_4CEED0); extern "C" void k3_004CEED0(x32::Cpu& c) { k3a_004CEED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D1630 = GAME_MEMBER(function_4D1630); extern "C" void k3_004D1630(x32::Cpu& c) { k3a_004D1630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BF010 = GAME_REGISTERS(function_4BF010); extern "C" void k3_004BF010(x32::Cpu& c) { k3a_004BF010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C2E30 = GAME_CDECL(function_4C2E30); extern "C" void k3_004C2E30(x32::Cpu& c) { k3a_004C2E30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C5620 = GAME_CDECL(function_4C5620); extern "C" void k3_004C5620(x32::Cpu& c) { k3a_004C5620(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
