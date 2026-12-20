// xscript441a20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript441a20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript441a20e {
namespace {
// 441A20
void LuaReader_DestroyStackInstance(LuaReader* self) {
    self->vtable = kTable_LuaReader;
    exe::LuaObjectVector_Tidy(&self->field_4);
    self->vtable = kTable_LuaReader_;
}

// 441B20
bool function_441B20(Object_3* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_441440();
    const s32 result = exe::function_43F6A0(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    return true;
}

// 441B70
void function_441B70(Object_5* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { LuaObject part; u8 rest[4]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    luaObject.accuracy50percentRange.address = addressOf(self);
    s32 copyConstruct = exe::LuaObject_CopyConstruct(&luaObject, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - value_4;
        copyConstruct = value2 * 0x66666667;
        const u32 value3 = value2 / 20;
        value = value3;
    }
    if (arg3 != 0u) {
        s32 value4{};
        if (value_4 == 0) {
            value4 = 0;
        }
        else {
            const s32 value5 = (self->field_8 - value_4) / 20;
            value4 = value5;
        }
        if (u32(s32(maxItems(20)) - value4) < arg3) exe::function_4413D0();
        s32 value6{};
        if (value_4 == 0) {
            value6 = 0;
        }
        else {
            const s32 value7 = (self->field_8 - value_4) / 20;
            value6 = value7;
        }
        if (value >= u32(value6 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const u32 value8 = (value_8 - arg2) / 20;
            if (value8 >= arg3) {
                const s32 value9 = arg3 * 20;
                const s32 value10 = value_8 - value9;
                self->field_8 = exe::function_441260(self, value10, value_8, value_8);
                exe::function_440550(arg2, value10, value_8);
                copyConstruct = exe::STL_LuaObjectRange_Fill(arg2, value9 + arg2, &luaObject);
            }
            else {
                const s32 value11 = arg3 * 20;
                exe::function_441260(self, arg2, value_8, value11 + arg2);
                const s32 value_82 = self->field_8;
                const s32 value12 = (value_82 - arg2) / 20;
                exe::function_440CF0(self, value_82, s32(arg3) - value12, &luaObject);
                self->field_8 += value11;
                copyConstruct = exe::STL_LuaObjectRange_Fill(arg2, self->field_8 - value11, &luaObject);
            }
        }
        else {
            const s32 value13 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(20)) - value13) >= value ? pointer<Bad_alloc_std>(s32(value) + value13) : nullptr;
            s32 value14{};
            if (value_4 == 0) {
                value14 = 0;
            }
            else {
                const s32 value15 = (self->field_8 - value_4) / 20;
                value14 = value15;
            }
            if (addressOf(bad_alloc_std) < u32(value14 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_43F1C0(self) + s32(arg3));
            }
            copyConstruct = exe::function_43F640(bad_alloc_std);
            const s32 value_42 = self->field_4;
            luaObject.owned = 0;
            const s32 result = exe::function_440CF0(self, exe::function_440230(value_42, arg2, copyConstruct, self, copyConstruct, at<s32>(&luaObject, 20)), arg3, &luaObject);
            const s32 value_83 = self->field_8;
            luaObject.owned = 0;
            exe::function_440230(arg2, value_83, result, self, result, at<s32>(&luaObject, 20));
            const s32 value_43 = self->field_4;
            s32 value16{};
            if (value_43 == 0) {
                value16 = 0;
            }
            else {
                const s32 value17 = (self->field_8 - value_43) / 20;
                value16 = value17;
            }
            const s32 value18 = s32(arg3) + value16;
            if (value_43 != 0) {
                exe::STL_LuaObjectRange_Destroy(value_43, self->field_8);
                exe::free(self->field_4);
            }
            self->field_C = copyConstruct + s32(addressOf(bad_alloc_std)) * 20;
            self->field_8 = copyConstruct + value18 * 20;
            self->field_4 = copyConstruct;
        }
    }
    exe::LuaObject_Destruct(&luaObject, copyConstruct);
}

// 4426C0
void DeviceEntity_PlaceInWorldLua(GunBase* self) {
    exe::MissionEntity_AttachLuaSelfWithResourceUsage(self);
    auto* child_C0 = self->field_C0.get();
    if (!child_C0 || child_C0->field_4 != 3) return;
    OnGameStack<Object_8, 20> local_;
    Object_8& local = *local_.get();
    exe::SEntity_GetSavedEntityLuaData(self, &local);
    struct { LuaReader part; u8 rest[12]; } luaReader_{};
    LuaReader& luaReader = luaReader_.part;
    exe::LuaReader_Construct_placed(&luaReader, &local);
    exe::LuaReader_EnterKey(&luaReader, 0, kText_device);
    exe::LuaReader_ReadField(&luaReader, 0, kText_platform, 1, &self->field_38C);
    exe::LuaReader_LeaveKeyThunk(&luaReader);
    exe::LuaReader_DestroyStackInstance(&luaReader);
}

// 4439B0
void TimeOfDay_SetHoursMinutesSecondsMs(TimeOfDay* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    const float x = float(arg2) / 6e+01f + float(arg1) + float(arg3) / 3.6e+03f + float(arg4) / 3.6e+06f;
    self->field_4 = x;
    if (0.0f > x) {
        do {
            self->field_4 += 24.0f;
        } while (0.0f > self->field_4);
    }
    while (self->field_4 > 24.0f) self->field_4 -= 24.0f;
}

// 443A30
void TimeOfDay_SplitClock(TimeOfDay* self, s32* hours, s32* minutes, s32* seconds, s32* milliseconds) {
    const s32 value = s32(self->field_4);
    *hours = value;
    if (minutes) {
        const float x = (self->field_4 - float(value)) * 6e+01f;
        const s32 value2 = s32(x);
        *minutes = value2;
        if (seconds) {
            const float x2 = 6e+01f * (x - float(value2));
            const s32 value3 = s32(x2);
            *seconds = value3;
            if (milliseconds) *milliseconds = s32((x2 - float(value3)) * 1e+03f);
        }
    }
}

// 450750
void DialogRegistry_CollectActiveIds(DialogRegistry* self, s32 arg1) {
    auto* child_0 = self->field_1C.field_4->field_0.get();
    auto* object = &self->field_1C;
    Object_13 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object);
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIteratorOwner(local.field_0.address, addressOf(object));
        if (child_0 == child_4) return;
        checked::checkIteratorNode(local.field_0.address, addressOf(child_0));
        exe::STL_CheckedNativeStringVector_Append(arg1, advance(child_0, 12));
        exe::function_448C10(&local);
        child_0 = local.field_4.get();
    }
}

// 452A50
void DepthOfField_SetRange(DepthOfField* self, float x1, float x2) {
    self->field_14 = x1;
    self->field_1C = x2;
}

// 454EF0
Vec3* ShakeChannel_Evaluate(ShakeChannel* self, Vec3* to, s32 arg2) {
    Math math{};
    math.field_0 = floatOf(arg2);
    const s32 values00 = self->values00[12];
    float local{};
    local = math.field_0 - part<float>(self->values00, 0);
    if (values00 == 0) {
        const float local3 = local;
        if (!(0.0f > local3)) {
            Object_19 local2{};
            local2.field_0 = part<float>(self->values00, 40);
            const float x = part<float>(self->values00, 8) * 4.0f;
            const float local4 = local;
            const float x_0 = local2.field_0;
            Vec3 place{};
            float x_18{};
            float x_14{};
            float x_10{};
            if (!(x_0 - x > local4)) {
                local2.field_0 = self->field_68;
                const float x_02 = local2.field_0;
                if (!(local4 > x + x_02)) {
                    s32 value_0{};
                    if (x_0 > local4) {
                        exe::ShakeChannel_ShiftAndRedrawKeys(self, 3, 0, 3);
                        value_0 = bitsOf(math.field_0);
                    }
                    else {
                        if (!(local4 > x_02)) {
                            auto* object = &self->field_38;
                            s32 value = 1;
                            while (!(object->field_0 > local4)) {
                                ++value;
                                object = advance(object, 16);
                                if (value >= 5) break;
                            }
                            const s32 value2 = value * 16;
                            auto* object2 = as<Object_18>(&self->values00[value2]);
                            math.field_0 = at<float>(self, value2 + 24);
                            const float x_03 = math.field_0;
                            local2.field_0 = 1.0f;
                            const float x2 = object2->field_28 - x_03;
                            local = 0.0f;
                            math.field_0 = (local4 - x_03) / x2;
                            exe::Math_ClampInPlace(&math, &local, &local2);
                            const float x_04 = math.field_0;
                            local2.field_10 = object2->field_1C * x_04;
                            local2.field_14 = object2->field_20 * x_04;
                            local2.field_18 = object2->field_24 * x_04;
                            math.field_0 = 1.0f - x_04;
                            const float x_05 = math.field_0;
                            local2.field_4 = object2->field_C * x_05;
                            local2.field_8 = object2->field_10 * x_05;
                            local2.field_C = x_05 * object2->field_14;
                            place.x = local2.field_4 + local2.field_10;
                            place.y = local2.field_8 + local2.field_14;
                            place.z = local2.field_C + local2.field_18;
                            local2.field_10 = place.x;
                            x_10 = local2.field_10;
                            local2.field_14 = place.y;
                            x_14 = local2.field_14;
                            local2.field_18 = place.z;
                            x_18 = local2.field_18;
                            to->x = x_10;
                            to->y = x_14;
                            to->z = x_18;
                            return to;
                        }
                        exe::ShakeChannel_ShiftAndRedrawKeys(self, 1, 1, -3);
                        value_0 = bitsOf(math.field_0);
                    }
                    auto* evaluate = exe::ShakeChannel_Evaluate(self, &place, value_0);
                    x_10 = evaluate->x;
                    x_14 = evaluate->y;
                    x_18 = evaluate->z;
                    to->x = x_10;
                    to->y = x_14;
                    to->z = x_18;
                    return to;
                }
            }
            self->field_38.field_10 = local3;
            const float x3 = part<float>(self->values00, 16);
            math.field_0 = x3;
            self->field_38.field_4 = exe::Random_UniformFloatRange(1, -0.0f - x3, math.field_0);
            const float x4 = part<float>(self->values00, 20);
            math.field_0 = x4;
            self->field_38.field_8 = exe::Random_UniformFloatRange(1, -0.0f - x4, math.field_0);
            const float x5 = part<float>(self->values00, 24);
            math.field_0 = x5;
            self->field_38.field_C = exe::Random_UniformFloatRange(1, -0.0f - x5, math.field_0);
            exe::ShakeChannel_ShiftAndRedrawKeys(self, 2, 1, 0);
            exe::ShakeChannel_ShiftAndRedrawKeys(self, 2, 0, 0);
            x_10 = self->field_38.field_4;
            x_14 = self->field_38.field_8;
            x_18 = self->field_38.field_C;
            to->x = x_10;
            to->y = x_14;
            to->z = x_18;
            return to;
        }
    }
    to->x = g_F87574;
    to->y = g_F87578;
    to->z = g_F8757C;
    return to;
}

// 4569E0
Vec3* ShakeList_Evaluate(ShakeList* self, Vec3* to, float x2) {
    float global_F87574 = g_F87574;
    if (self->field_8 == 0) {
        to->x = global_F87574;
        to->y = g_F87578;
        to->z = g_F8757C;
        return to;
    }
    float global_F87578 = g_F87578;
    auto* child_0 = self->field_4->field_0.get();
    float global_F8757C = g_F8757C;
    Vec3 place{};
    for (;;) {
        auto* child_4 = self->field_4.get();
        checked::checkIteratorOwner(addressOf(self), addressOf(self));
        if (child_0 == child_4) break;
        checked::checkIteratorNode(addressOf(self), addressOf(child_0));
        if (part<float>(child_0->field_8.values00, 0) > x2) break;
        checked::checkIterator(child_0 != self->field_4.get());
        auto* child_02 = child_0->field_0.get();
        checked::checkIterator(child_0 != self->field_4.get());
        float x = part<float>(child_0->field_8.values00, 4) + 0.5f - x2;
        checked::checkIterator(child_0 != self->field_4.get());
        auto* shakeChannel = &child_0->field_8;
        const float x3 = x2 - part<float>(shakeChannel->values00, 0);
        if (x > x3) x = x3;
        float x4 = x + x;
        if (0.0f > x4) {
            child_0 = child_02;
        }
        else {
            if (x4 > 1.0f) {
                x4 = 1.0f;
            }
            else if (!(x4 > 0.0f)) {
                child_0 = child_02;
                continue;
            }
            checked::checkIterator(child_0 != self->field_4.get());
            auto* evaluate = exe::ShakeChannel_Evaluate(shakeChannel, &place, x2);
            global_F87574 = evaluate->x * x4 + global_F87574;
            global_F87578 = evaluate->y * x4 + global_F87578;
            global_F8757C = x4 * evaluate->z + global_F8757C;
            child_0 = child_02;
        }
    }
    to->x = global_F87574;
    to->y = global_F87578;
    to->z = global_F8757C;
    return to;
}

// 45F440
void Game_CallLuaEntryPointThreadSafe(Game* self, s32 arg1, s32 arg2) {
    LuaObject luaObject{};
    LuaObject luaObject2{};
    const bool isFunction = exe::LuaObject_IsFunction(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&self->lua, &luaObject2), &luaObject, arg1));
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, isFunction));
    if (isFunction) {
        String string{};
        exe::NativeString_Assign(&string, arg1);
        exe::MissionLuaHost_CallNamedThreadSafe(self->scriptHost, 0, &string, arg2, 0, -1);
        string.destroy();
    }
}

// 45F520
void Game_CallLuaEntryPointForced(Game* self, s32 arg1, s32 arg2) {
    LuaObject luaObject{};
    LuaObject luaObject2{};
    const bool isFunction = exe::LuaObject_IsFunction(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&self->lua, &luaObject2), &luaObject, arg1));
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, isFunction));
    if (isFunction) {
        String string{};
        exe::NativeString_Assign(&string, arg1);
        exe::MissionLuaHost_CallNamedForced(self->scriptHost, 0, &string, arg2, 0, -1);
        string.destroy();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::saved::endReader), "auto_script", "LuaReader_DestroyStackInstance", GAME_MEMBER(LuaReader_DestroyStackInstance)},
    {EXE_ROW(fn::script::fn_441B20), "auto_script", "function_441B20", GAME_MEMBER(function_441B20)},
    {EXE_ROW(fn::script::function_441B70), "auto_script", "function_441B70", GAME_MEMBER(function_441B70)},
    {EXE_ROW(fn::device::place), "auto_script", "DeviceEntity_PlaceInWorldLua", GAME_MEMBER(DeviceEntity_PlaceInWorldLua)},
    {EXE_ROW(fn::timeOfDay::setHoursMinutesSecondsMs), "auto_script", "TimeOfDay_SetHoursMinutesSecondsMs", GAME_MEMBER(TimeOfDay_SetHoursMinutesSecondsMs)},
    {EXE_ROW(fn::timeOfDay::splitClock), "auto_script", "TimeOfDay_SplitClock", GAME_MEMBER(TimeOfDay_SplitClock)},
    {EXE_ROW(fn::dialogRegistry::collectActiveIds), "auto_script", "DialogRegistry_CollectActiveIds", GAME_MEMBER(DialogRegistry_CollectActiveIds)},
    {EXE_ROW(fn::depthOfField::setRange), "auto_script", "DepthOfField_SetRange", GAME_MEMBER(DepthOfField_SetRange)},
    {EXE_ROW(fn::script::BSP_ShakeChannel_Evaluate), "auto_script", "ShakeChannel_Evaluate", GAME_MEMBER(ShakeChannel_Evaluate)},
    {EXE_ROW(fn::script::BSP_ShakeList_Evaluate), "auto_script", "ShakeList_Evaluate", GAME_MEMBER(ShakeList_Evaluate)},
    {EXE_ROW(fn::script::BSP_Game_CallLuaEntryPointThreadSafe), "auto_script", "Game_CallLuaEntryPointThreadSafe", GAME_MEMBER(Game_CallLuaEntryPointThreadSafe)},
    {EXE_ROW(fn::script::BSP_Game_CallLuaEntryPointForced), "auto_script", "Game_CallLuaEntryPointForced", GAME_MEMBER(Game_CallLuaEntryPointForced)},
};
extern "C" const x32::Fn k3a_00454EF0 = GAME_MEMBER(ShakeChannel_Evaluate); extern "C" void k3_00454EF0(x32::Cpu& c) { k3a_00454EF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00441A20 = GAME_MEMBER(LuaReader_DestroyStackInstance); extern "C" void k3_00441A20(x32::Cpu& c) { k3a_00441A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00441B20 = GAME_MEMBER(function_441B20); extern "C" void k3_00441B20(x32::Cpu& c) { k3a_00441B20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004426C0 = GAME_MEMBER(DeviceEntity_PlaceInWorldLua); extern "C" void k3_004426C0(x32::Cpu& c) { k3a_004426C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004569E0 = GAME_MEMBER(ShakeList_Evaluate); extern "C" void k3_004569E0(x32::Cpu& c) { k3a_004569E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045F440 = GAME_MEMBER(Game_CallLuaEntryPointThreadSafe); extern "C" void k3_0045F440(x32::Cpu& c) { k3a_0045F440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045F520 = GAME_MEMBER(Game_CallLuaEntryPointForced); extern "C" void k3_0045F520(x32::Cpu& c) { k3a_0045F520(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
