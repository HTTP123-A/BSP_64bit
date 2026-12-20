// xmission6d6170e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission6d6170e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission6d6170e {
namespace {
// 6D6170
bool Vec3_LexicographicLess(Object_1* lhs, Object_1* rhs) {
    const float x_0 = lhs->field_0;
    const float x_02 = rhs->field_0;
    if (x_02 > x_0) return true;
    if (x_0 == x_02) {
        const float x_4 = lhs->field_4;
        const float x_42 = rhs->field_4;
        if (x_42 > x_4 || (x_4 == x_42 && rhs->field_8 > lhs->field_8)) return true;
    }
    return false;
}

// 6D7880
// to polish: block left with break
Object_3* function_6D7880(s32 value, Object_1* object) {
    auto* child_4 = pointer<Length_error_std>(value)->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_25 == 0) {
        const float x_0 = object->field_0;
        Object_3* child_0{};
        float x_4{};
        float x_42{};
        float x_02{};
        do {
            do {
                x_02 = child_42->field_C.field_0;
                if (x_0 > x_02) {
                    child_42 = child_42->field_8.get();
                }
                else {
                    if (x_02 == x_0) {
                        x_4 = child_42->field_C.field_4;
                        x_42 = object->field_4;
                        if (x_42 > x_4 || (x_4 == x_42 && object->field_8 > child_42->field_C.field_8)) {
                            child_42 = child_42->field_8.get();
                            break;
                        }
                    }
                    child_0 = child_42->field_0.get();
                    child_4 = child_42;
                    child_42 = child_0;
                }
            } while (false);
        } while (child_42->field_25 == 0);
    }
    return child_4;
}

// 6DA460
s32 function_6DA460(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::function_6D94B0(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 6DA4F0
s32 function_6DA4F0(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::function_6D9520(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 6DCB50
Object_6* function_6DCB50(s32 arg1, s32 arg2, s32 arg3, Object_4* object, s32 arg5) {
    auto* allocate2 = as<Object_6>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_6DC760(&allocate2->field_10, &object->field_4);
    part<u8>(allocate2->field_10.field_C.field_0, 0) = u8(arg5);
    part<u8>(allocate2->field_10.field_C.field_0, 1) = 0;
    return allocate2;
}

// 6DCBF0
// to polish: 2 places without a name
Object_8* function_6DCBF0(s32 arg1, s32 arg2, s32 arg3, Object_7* object, s32 arg5) {
    auto* allocate2 = as<Object_8>(allocate(40u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    auto* object2 = &object->field_C;
    allocate2->field_10 = at<float>(object2, -8);
    allocate2->field_14 = at<float>(object2, -4);
    exe::function_6DC760(&allocate2->field_18, object2);
    part<u8>(allocate2->field_18.field_C.field_0, 0) = u8(arg5);
    part<u8>(allocate2->field_18.field_C.field_0, 1) = 0;
    return allocate2;
}

// 6DD590
// to polish: block left with break
Object_9* function_6DD590(s32 value, Object_9* object, Object_1* object2) {
    auto* child_4 = pointer<Length_error_std>(value)->field_4.get();
    auto* child_42 = child_4->field_4.get();
    Object_10 local{};
    s32 value2{};
    u32 value3{};
    if (child_42->field_25 == 0) {
        const float x_0 = object2->field_0;
        value3 = 1u;
        Object_3* child_8{};
        float x_02{};
        float x_4{};
        float x_03{};
        for (;;) {
            bool leave = false;
            do {
                x_03 = child_42->field_C.field_0;
                if (!(x_03 > x_0)) {
                    if (x_0 == x_03) {
                        x_4 = object2->field_4;
                        local.field_0 = bitsOf(child_42->field_C.field_4);
                        x_02 = floatOf(local.field_0);
                        if (x_02 > x_4 || (x_4 == x_02 && child_42->field_C.field_8 > object2->field_8)) break;
                    }
                    child_8 = child_42->field_8.get();
                    value3 &= 0xFFFFFF00u;
                    value2 = 0;
                    leave = true;
                    break;
                }
            } while (false);
            if (!leave) {
                child_8 = child_42->field_0.get();
                value3 = (value3 & 0xFFFFFF00u) | 1;
                value2 = 1;
            }
            if (child_8->field_25 != 0) break;
            child_42 = child_8;
        }
    }
    else {
        value2 = 1;
        child_42 = child_4;
        value3 = 1u;
    }
    local.field_4.address = addressOf(child_42);
    local.field_0 = value;
    s32 value_0{};
    Object_11* result{};
    Object_3* child_43{};
    if (u8(value2) == 0) {
        child_43 = child_42;
    }
    else {
        if (child_42 == pointer<Length_error_std>(value)->field_4->field_0.get()) {
            value3 = 1u;
            result = exe::function_6DCF50(value, &local, value3, child_42, object2);
            value_0 = result->field_0;
            object->field_4.address = result->field_4.address;
            object->field_8 = 1;
            object->field_0 = value_0;
            return object;
        }
        exe::function_6D7020(&local);
        child_43 = local.field_4.get();
    }
    if (!exe::Vec3_LexicographicLess(&child_43->field_C, object2)) {
        const s32 value_02 = local.field_0;
        object->field_4.address = addressOf(child_43);
        object->field_8 = 0;
        object->field_0 = value_02;
        return object;
    }
    result = exe::function_6DCF50(value, &local, value3, child_42, object2);
    value_0 = result->field_0;
    object->field_4.address = result->field_4.address;
    object->field_8 = 1;
    object->field_0 = value_0;
    return object;
}

// 6DDD00
Object_10* function_6DDD00(s32 value, Object_10* object, s32 arg2, Object_3* object2, Object_1* object3) {
    Object_10& local2 = argumentObject<Object_10>(2);
    if (pointer<Length_error_std>(value)->field_8 == 0) {
        exe::function_6DCF50(value, object, 1, pointer<Length_error_std>(value)->field_4, local2.field_8);
        return object;
    }
    auto* child_0 = pointer<Length_error_std>(value)->field_4->field_0.get();
    const s32 value_0 = local2.field_0;
    checked::checkIteratorOwner(value_0, value);
    auto* child_4 = local2.field_4.get();
    Object_9 local{};
    Object_1* child_8{};
    if (child_4 == child_0) {
        child_8 = local2.field_8.get();
        if (exe::Vec3_LexicographicLess(child_8, &child_4->field_C)) {
            exe::function_6DCF50(value, object, 1, child_4, child_8);
            return object;
        }
    }
    else {
        auto* child_42 = pointer<Length_error_std>(value)->field_4.get();
        checked::checkIteratorOwner(value_0, value);
        child_8 = local2.field_8.get();
        if (child_4 == child_42) {
            auto* child_82 = pointer<Length_error_std>(value)->field_4->field_8.get();
            if (exe::Vec3_LexicographicLess(&child_82->field_C, child_8)) {
                exe::function_6DCF50(value, object, 0, child_82, child_8);
                return object;
            }
        }
        else {
            if (exe::Vec3_LexicographicLess(child_8, &child_4->field_C)) {
                local2.field_0 = value_0;
                local2.field_4.address = addressOf(child_4);
                exe::function_6D7020(&local2);
                if (exe::Vec3_LexicographicLess(&local2.field_4->field_C, child_8)) {
                    auto* child_43 = local2.field_4.get();
                    if (child_43->field_8->field_25 == 0) {
                        exe::function_6DCF50(value, object, 1, child_4, child_8);
                        return object;
                    }
                    exe::function_6DCF50(value, object, 0, child_43, child_8);
                    return object;
                }
            }
            if (exe::Vec3_LexicographicLess(&child_4->field_C, child_8)) {
                auto* child_44 = pointer<Length_error_std>(value)->field_4.get();
                local2.field_0 = value_0;
                local2.field_4.address = addressOf(child_4);
                local.field_4.address = addressOf(child_44);
                local.field_0 = value;
                exe::function_6D7DA0(&local2);
                const bool result = exe::function_6D6650(&local2, &local);
                auto* child_45 = local2.field_4.get();
                if (result || exe::Vec3_LexicographicLess(child_8, &child_45->field_C)) {
                    if (child_4->field_8->field_25 == 0) {
                        exe::function_6DCF50(value, object, 1, child_45, child_8);
                        return object;
                    }
                    exe::function_6DCF50(value, object, 0, child_4, child_8);
                    return object;
                }
            }
        }
    }
    auto* result2 = exe::function_6DD590(value, &local, child_8);
    object->field_0 = result2->field_0;
    object->field_4.address = result2->field_4.address;
    return object;
}

// 6DE150
void* function_6DE150(s32 value, Object_1* object) {
    s32 local[2]{};
    *local = value;
    auto* result = exe::function_6D7880(value, object);
    Object_10 local2{};
    Object_5 local3{};
    checked::checkIterator(value != 0);
    if (result == pointer<Length_error_std>(value)->field_4.get() || exe::Vec3_LexicographicLess(object, &result->field_C)) {
        const s32 result2 = exe::function_6D8700();
        local3.field_4 = result2;
        pointer<Object_15>(result2)->field_19 = 1;
        const s32 value_4 = local3.field_4;
        pointer<Object_15>(value_4)->field_4 = value_4;
        const s32 value_42 = local3.field_4;
        pointer<Object_15>(value_42)->field_0 = value_42;
        const s32 value_43 = local3.field_4;
        pointer<Object_15>(value_43)->field_8 = value_43;
        local3.field_8 = 0;
        local3.field_C.field_0 = object->field_0;
        local3.field_C.field_4 = object->field_4;
        local3.field_C.field_8 = object->field_8;
        exe::function_6DC760(&local3.field_18, &local3);
        auto* result3 = exe::function_6DDD00(*local, &local2, value, result, &local3.field_C);
        value = result3->field_0;
        result = result3->field_4.get();
        const s32 value_1C = local3.field_1C;
        exe::function_6DB970(&local3.field_18, local, &local3.field_18, pointer<Object_15>(value_1C)->field_0, &local3.field_18, value_1C);
        exe::free(local3.field_1C);
        const s32 value_44 = local3.field_4;
        local3.field_1C = 0;
        local3.field_20 = 0;
        exe::function_6DB970(&local3, local, &local3, pointer<Object_15>(value_44)->field_0, &local3, value_44);
        exe::free(local3.field_4);
        local3.field_4 = 0;
        local3.field_8 = 0;
    }
    checked::checkIteratorNode(value, addressOf(result));
    return &result->field_18;
}

// 6DE3E0
void function_6DE3E0(u32, u32, u32, u32) {

}

// 6DE3F0
void MarkerManager_DropUnitMarker(MarkerManager* self, s32 arg1, u32 arg2) {
    u32 local2{};
    local2 = arg2;
    auto* object = &self->lists;
    auto* result = exe::function_6DBD40(exe::function_6DE000(object, &local2), arg1);
    auto* result2 = (*result).get();
    if (result2) {
        callVirtual(result2, 0, {1});
        (*result).address = 0;
    }
    auto* result3 = exe::function_6DE000(object, &local2);
    auto* child_0 = result3->field_4->field_0.get();
    Object_18 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(result3);
    for (;;) {
        auto* result4 = exe::function_6DE000(object, &local2);
        auto* child_4 = result4->field_4.get();
        checked::checkIteratorOwner(local.field_0.address, addressOf(result4));
        if (child_0 == child_4) break;
        checked::checkIteratorNode(local.field_0.address, local.field_4.address);
        if (child_0->field_14 != 0) return;
        exe::function_6D7D20(&local);
        child_0 = local.field_4.get();
        result3 = local.field_0.get();
    }
    const u32 local22 = local2;
    if (exe::Observer_IsPairRegistered(local22, self)) exe::Observer_UnregisterPair(local22, self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Vec3_LexicographicLess), "auto_mission", "Vec3_LexicographicLess", GAME_STDCALL(Vec3_LexicographicLess)},
    {EXE_ROW(fn::mission::fn_6D7880), "auto_mission", "function_6D7880", GAME_MEMBER(function_6D7880)},
    {EXE_ROW(fn::mission::function_6DA460), "auto_mission", "function_6DA460", GAME_STDCALL(function_6DA460)},
    {EXE_ROW(fn::mission::function_6DA4F0), "auto_mission", "function_6DA4F0", GAME_STDCALL(function_6DA4F0)},
    {EXE_ROW(fn::mission::function_6DCB50), "auto_mission", "function_6DCB50", GAME_STDCALL(function_6DCB50)},
    {EXE_ROW(fn::mission::function_6DCBF0), "auto_mission", "function_6DCBF0", GAME_STDCALL(function_6DCBF0)},
    {EXE_ROW(fn::mission::fn_6DD590), "auto_mission", "function_6DD590", GAME_MEMBER(function_6DD590)},
    {EXE_ROW(fn::mission::fn_6DDD00), "auto_mission", "function_6DDD00", GAME_MEMBER(function_6DDD00)},
    {EXE_ROW(fn::mission::fn_6DE150), "auto_mission", "function_6DE150", GAME_MEMBER(function_6DE150)},
    {EXE_ROW(fn::mission::markerBindPlace), "auto_mission", "function_6DE3E0", GAME_STDCALL(function_6DE3E0)},
    {EXE_ROW(fn::mission::markerDropUnit), "auto_mission", "MarkerManager_DropUnitMarker", GAME_MEMBER(MarkerManager_DropUnitMarker)},
};
extern "C" const x32::Fn k3a_006DD590 = GAME_MEMBER(function_6DD590); extern "C" void k3_006DD590(x32::Cpu& c) { k3a_006DD590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006DDD00 = GAME_MEMBER(function_6DDD00); extern "C" void k3_006DDD00(x32::Cpu& c) { k3a_006DDD00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006DE150 = GAME_MEMBER(function_6DE150); extern "C" void k3_006DE150(x32::Cpu& c) { k3a_006DE150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006D6170 = GAME_STDCALL(Vec3_LexicographicLess); extern "C" void k3_006D6170(x32::Cpu& c) { k3a_006D6170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006D7880 = GAME_MEMBER(function_6D7880); extern "C" void k3_006D7880(x32::Cpu& c) { k3a_006D7880(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
