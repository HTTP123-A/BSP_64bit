// xships82b970e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships82b970e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships82b970e {
namespace {
// 82B970
void function_82B970() {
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

// 82C560
u32 function_82C560(Object_3* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17) {
    Object_4& local = argumentObject<Object_4>(2);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 6) : 0u;
    if (value < arg1) {
        const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 6 : 0;
        const s32 value_8 = self->field_8;
        return exe::STL_Vector_InsertN(self, self, value_8, s32(arg1) - value2, &local);
    }
    if (value_4 == 0) return value;
    const s32 value_82 = self->field_8;
    const u32 value3 = value_82 - value_4 >> 6;
    if (arg1 >= value3) return value3;
    const s32 value_42 = self->field_4;
    const s32 value4 = s32(arg1 * 64) + value_42;
    local.field_4 = value_42;
    const u32 result = exe::function_82B220(self, &local, self, value4, self, value_82);
    return result;
}

// 82C790
void function_82C790(Vec3Vector* vec3Vector, Vec3Vector* vec3Vector2, s32 arg3) {
    for (; vec3Vector != vec3Vector2; vec3Vector = advance(vec3Vector, 16)) exe::Vec3Vector_Assign(vec3Vector, arg3);
}

// 82CDE0
s32 function_82CDE0(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i >> 4) * 16 + arg3;
    const s32 value2 = arg3 - i;
    for (; i != arg2; i += 16) exe::Vec3Vector_Assign(i + value2, i);
    return value;
}

// 82D040
// to polish: 32 places without a name, long
void ShipClass_BuildBuoyancyElements(ShipClass* self, s32 arg1, s32 arg2, float x3) {
    auto* damageToDeath = self->damageToDeath.get();
    const s32 value_14 = damageToDeath->field_14;
    Object_9 local{};
    local.field_0 = bitsOf(float(3.4028234663852886e+38));
    local.field_4 = float(3.4028234663852886e+38);
    local.field_8 = float(3.4028234663852886e+38);
    struct { Vec3Vector part; u8 rest[4]; } vec3Vector_{};
    Vec3Vector& vec3Vector = vec3Vector_.part;
    vec3Vector.shipClass_14.address = addressOf(self);
    vec3Vector.field_38 = float(-3.4028234663852886e+38);
    vec3Vector.field_3C = float(-3.4028234663852886e+38);
    vec3Vector.field_40 = float(-3.4028234663852886e+38);
    if (value_14 > 0) {
        s32 value = 0;
        do {
            auto* partShape = damageToDeath->field_10.get()[value].get();
            if (partShape) {
                s32* p = pointer<s32>(partShape->field_0 + 12);
                const s32 type44Token = exe::GameResource_Type44Token();
                if (call<bool>(u32(*p), partShape, {type44Token})) {
                    exe::PartShape_CopyLocalBounds(partShape, &vec3Vector.field_48, &vec3Vector.field_54);
                    if (floatOf(local.field_0) > vec3Vector.field_48) local.field_0 = bitsOf(vec3Vector.field_48);
                    if (local.field_4 > vec3Vector.field_4C) local.field_4 = vec3Vector.field_4C;
                    if (local.field_8 > vec3Vector.field_50) local.field_8 = vec3Vector.field_50;
                    if (vec3Vector.field_54 > vec3Vector.field_38) vec3Vector.field_38 = vec3Vector.field_54;
                    if (vec3Vector.field_58 > vec3Vector.field_3C) vec3Vector.field_3C = vec3Vector.field_58;
                    if (vec3Vector.field_5C > vec3Vector.field_40) vec3Vector.field_40 = vec3Vector.field_5C;
                }
            }
            damageToDeath = self->damageToDeath.get();
            ++value;
        } while (value < damageToDeath->field_14);
    }
    const double length2 = self->length;
    vec3Vector.field_88 = float(length2);
    vec3Vector.field_4.address = 0;
    vec3Vector.field_8.address = 0;
    vec3Vector.field_C = 0;
    vec3Vector.field_84 = float(-length2 * 0.5);
    vec3Vector.field_1C = 0u;
    vec3Vector.field_20 = 0u;
    vec3Vector.field_24 = 0;
    vec3Vector.field_2C = 0u;
    vec3Vector.field_30 = 0u;
    vec3Vector.field_34 = 0;
    exe::Vec3Vector_Assign(&vec3Vector, arg1);
    vec3Vector.field_10 = float(-1000.0);
    Object_13* child_8{};
    Object_13* object{};
    for (;;) {
        auto* child_4 = vec3Vector.field_4.get();
        auto* child_82 = vec3Vector.field_8.get();
        if (!child_4) break;
        const s32 value2 = s32(addressOf(child_82) - addressOf(child_4)) / 12;
        if (value2 == 0) break;
        vec3Vector.field_44 = float(3.4028234663852886e+38);
        local.field_0 = 0;
        Object_13* object2 = nullptr;
        for (;;) {
            child_8 = vec3Vector.field_8.get();
            if (child_4 == child_8) break;
            if (vec3Vector.field_44 > at<float>(child_4, 8)) {
                vec3Vector.field_44 = at<float>(child_4, 8);
                local.field_0 = addressOf(&vec3Vector);
                object2 = child_4;
            }
            child_4 += 3;
        }
        if (at<float>(object2, 4) > vec3Vector.field_10) vec3Vector.field_10 = at<float>(object2, 4);
        exe::MSVC_Vector12_PushBack(&vec3Vector.field_18, object2);
        auto* child_83 = vec3Vector.field_8.get();
        auto* object3 = advance(object2, 12);
        if (object3 != child_83) {
            auto* object4 = as<Object_14>(advance(object3, -4));
            for (;;) {
                object = advance(object3, 12);
                at<float>(object4, -8) = at<float>(object3, 0);
                object4 = advance(object4, 12);
                at<float>(object4, -16) = at<float>(object4, -4);
                at<float>(object4, -12) = object4->field_0;
                if (object == child_83) break;
                object3 = object;
            }
        }
        vec3Vector.field_8.address = addressOf(advance(vec3Vector.field_8.get(), -12));
    }
    exe::Vec3Vector_Assign(&vec3Vector, arg2);
    double value3 = 1000.0;
    Object_13* child_84{};
    Object_13* object6{};
    for (;;) {
        auto* child_42 = vec3Vector.field_4.get();
        if (!child_42) break;
        const s32 value4 = s32(vec3Vector.field_8.address - addressOf(child_42)) / 12;
        if (value4 == 0) break;
        auto* child_43 = vec3Vector.field_4.get();
        vec3Vector.field_10 = float(3.4028234663852886e+38);
        local.field_0 = 0;
        Object_13* object5 = nullptr;
        for (;;) {
            child_84 = vec3Vector.field_8.get();
            if (child_43 == child_84) break;
            if (vec3Vector.field_10 > at<float>(child_43, 8)) {
                vec3Vector.field_10 = at<float>(child_43, 8);
                local.field_0 = addressOf(&vec3Vector);
                object5 = child_43;
            }
            child_43 += 3;
        }
        if (value3 > at<float>(object5, 4)) value3 = at<float>(object5, 4);
        exe::MSVC_Vector12_PushBack(&vec3Vector.field_28, object5);
        auto* child_85 = vec3Vector.field_8.get();
        auto* object7 = advance(object5, 12);
        if (object7 != child_85) {
            auto* object8 = as<Object_14>(advance(object7, -4));
            for (;;) {
                object6 = advance(object7, 12);
                at<float>(object8, -8) = at<float>(object7, 0);
                object8 = advance(object8, 12);
                at<float>(object8, -16) = at<float>(object8, -4);
                at<float>(object8, -12) = object8->field_0;
                if (object6 == child_85) break;
                object7 = object6;
            }
        }
        vec3Vector.field_8.address = addressOf(advance(vec3Vector.field_8.get(), -12));
    }
    auto* shipClass_14 = vec3Vector.shipClass_14.get();
    s32 value_720 = shipClass_14->field_720;
    if (value_720 > 0) {
        auto* msvc = &shipClass_14->field_528;
        at<double>(&local, 0) = 1.0 - x3;
        s32 value5 = 0;
        do {
            vec3Vector.field_78 = float(vec3Vector.shipClass_14->field_A4 * 0.5);
            if (value_720 <= 1) {
                vec3Vector.field_80 = float(0.0);
            }
            else {
                const double value6 = double(value5) * vec3Vector.field_88 / double(value_720 - 1) + vec3Vector.field_84;
                vec3Vector.field_80 = float(value6);
            }
            const u32 value_30 = vec3Vector.field_30;
            u32 value_2C = vec3Vector.field_2C;
            if (value_2C > value_30) value_2C = vec3Vector.field_2C;
            vec3Vector.field_7C = exe::ShipClass_SampleHullProfileY(&vec3Vector.field_28, value_2C, &vec3Vector.field_28, value_30, vec3Vector.field_80);
            const u32 value_20 = vec3Vector.field_20;
            u32 value_1C = vec3Vector.field_1C;
            vec3Vector.field_68 = vec3Vector.field_7C;
            if (value_1C > value_20) value_1C = vec3Vector.field_1C;
            vec3Vector.field_6C = exe::ShipClass_SampleHullProfileY(&vec3Vector.field_18, value_1C, &vec3Vector.field_18, value_20, vec3Vector.field_80);
            const double value_7C = vec3Vector.field_7C;
            auto* shipClass_142 = vec3Vector.shipClass_14.get();
            const double value_6C = vec3Vector.field_6C;
            vec3Vector.field_70 = float(value_7C - value_6C);
            vec3Vector.field_64 = float(value_6C * x3 + value_7C * at<double>(&local, 0));
            const double value7 = vec3Vector.field_64 - value_6C;
            vec3Vector.field_74 = float(value7);
            const double value8 = shipClass_142->field_B0 * 10.0 * 0.5 / value7 / double(shipClass_142->field_720);
            vec3Vector.field_60 = float(value8);
            exe::MSVC_VectorBuoyancyElement_PushBack(msvc, &vec3Vector.field_60);
            vec3Vector.field_78 = float(-shipClass_142->field_A4 * 0.5);
            exe::MSVC_VectorBuoyancyElement_PushBack(msvc, &vec3Vector.field_60);
            value_720 = shipClass_142->field_720;
            ++value5;
        } while (value5 < value_720);
    }
    const u32 value_2C2 = vec3Vector.field_2C;
    if (value_2C2 != 0u) exe::free(value_2C2);
    const u32 value_1C2 = vec3Vector.field_1C;
    vec3Vector.field_2C = 0u;
    vec3Vector.field_30 = 0u;
    vec3Vector.field_34 = 0;
    if (value_1C2 != 0u) exe::free(value_1C2);
    auto* child_44 = vec3Vector.field_4.get();
    vec3Vector.field_1C = 0u;
    vec3Vector.field_20 = 0u;
    vec3Vector.field_24 = 0;
    if (child_44) exe::free(child_44);
}

// 82D700
void ShipClass_AppendModelType54Pointers_Provisional(ShipClass* self) {
    auto* object = &self->damageToDeath->field_54;
    auto* child_4 = object->field_4.get();
    struct { Object_15 part; u8 rest[4]; } local_{};
    Object_15& local = local_.part;
    for (;;) {
        auto* damageToDeath = self->damageToDeath.get();
        auto* child_5C = damageToDeath->field_5C.get();
        if (child_4 == child_5C) return;
        const s32 context = self->field_6BC.context;
        const s32 value_0 = child_4->field_0;
        auto* gameResource = &self->field_6BC;
        local.field_0 = value_0;
        const u32 value = context != 0 ? u32(s32(gameResource->field_8.address) - context >> 2) : 0u;
        if (context != 0 && value < u32(gameResource->field_C - context >> 2)) {
            auto* child_8 = gameResource->field_8.get();
            child_8->field_0 = value_0;
            gameResource->field_8.address = addressOf(&child_8->field_4);
        }
        else {
            auto* child_82 = gameResource->field_8.get();
            exe::GameResource_Type54List_InsertOne(gameResource, &local.field_4, gameResource, child_82, &local);
        }
        child_4 = advance(child_4, 4);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_82B970), "auto_ships", "function_82B970", GAME_STDCALL(function_82B970)},
    {EXE_ROW(fn::ships::fn_82C560), "auto_ships", "function_82C560", GAME_MEMBER(function_82C560)},
    {EXE_ROW(fn::ships::fn_82C790), "auto_ships", "function_82C790", GAME_CDECL(function_82C790)},
    {EXE_ROW(fn::ships::fn_82CDE0), "auto_ships", "function_82CDE0", GAME_CDECL(function_82CDE0)},
    {EXE_ROW(fn::ships::BSP_ShipClass_BuildBuoyancyElements), "auto_ships", "ShipClass_BuildBuoyancyElements", GAME_MEMBER(ShipClass_BuildBuoyancyElements)},
    {EXE_ROW(fn::models::BSP_ShipClass_AppendModelType54Pointers_Provisio), "auto_ships", "ShipClass_AppendModelType54Pointers_Provisional", GAME_MEMBER(ShipClass_AppendModelType54Pointers_Provisional)},
};
extern "C" const x32::Fn k3a_0082B970 = GAME_STDCALL(function_82B970); extern "C" void k3_0082B970(x32::Cpu& c) { k3a_0082B970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082C790 = GAME_CDECL(function_82C790); extern "C" void k3_0082C790(x32::Cpu& c) { k3a_0082C790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082CDE0 = GAME_CDECL(function_82CDE0); extern "C" void k3_0082CDE0(x32::Cpu& c) { k3a_0082CDE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082D040 = GAME_MEMBER(ShipClass_BuildBuoyancyElements); extern "C" void k3_0082D040(x32::Cpu& c) { k3a_0082D040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082D700 = GAME_MEMBER(ShipClass_AppendModelType54Pointers_Provisional); extern "C" void k3_0082D700(x32::Cpu& c) { k3a_0082D700(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
