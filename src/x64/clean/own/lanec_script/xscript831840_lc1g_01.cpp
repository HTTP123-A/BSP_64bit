// xscript831840_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript831840_lc1g_calls.h"

namespace game::xscript831840_lc1g {
namespace {
// 831840
// to polish: long
void ShipClass_ReadLuaFields(s32 value, LuaObject* luaObject) {
    exe::VehicleClass_ReadLuaFields(value, luaObject);
    struct { Object_5 part; u8 rest[16]; } local_{};
    Object_5& local = local_.part;
    pointer<ShipClass>(value)->field_4F8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &local.field_488, kText_MaxRotAngle));
    exe::LuaObject_Destruct(&local.field_488, 0);
    pointer<ShipClass>(value)->field_4FC = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &local.field_67C, kText_MaxRotAngleChangeRatio));
    exe::LuaObject_Destruct(&local.field_67C, 0);
    pointer<ShipClass>(value)->topSpeed = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &local.field_4B0, kText_MaxSpeed));
    exe::LuaObject_Destruct(&local.field_4B0, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject12_{};
    LuaObject& luaObject12 = luaObject12_.part;
    pointer<ShipClass>(value)->field_504 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject12, kText_MaxAccel));
    exe::LuaObject_Destruct(&luaObject12, 0);
    pointer<ShipClass>(value)->field_508 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &local.field_4D8, kText_Retardation));
    exe::LuaObject_Destruct(&local.field_4D8, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* byName = exe::LuaObject_GetByName(luaObject, &luaObject2, kText_CollisionMaxSpeedDamage);
    OnGameStack<TrafficRecord, 80> trafficRecord_;
    TrafficRecord& trafficRecord = *trafficRecord_.get();
    trafficRecord.field_4C = bitsOf(0.0f);
    pointer<ShipClass>(value)->field_50C = exe::LuaReference_GetFloatOrDefault(byName, trafficRecord.field_4C);
    exe::LuaObject_Destruct(&luaObject2, 0);
    auto* byName2 = exe::LuaObject_GetByName(luaObject, &local.field_500, kText_KamikazeDamage);
    trafficRecord.field_4C = bitsOf(0.0f);
    pointer<ShipClass>(value)->field_510 = exe::LuaReference_GetFloatOrDefault(byName2, trafficRecord.field_4C);
    exe::LuaObject_Destruct(&local.field_500, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject18_{};
    LuaObject& luaObject18 = luaObject18_.part;
    auto* byName3 = exe::LuaObject_GetByName(luaObject, &luaObject18, kText_KamikazeBlastDamage);
    trafficRecord.field_4C = bitsOf(0.0f);
    pointer<ShipClass>(value)->field_514 = exe::LuaReference_GetFloatOrDefault(byName3, trafficRecord.field_4C);
    exe::LuaObject_Destruct(&luaObject18, 0);
    auto* byName4 = exe::LuaObject_GetByName(luaObject, &local.field_528, kText_KamikazeBlastRange);
    trafficRecord.field_4C = bitsOf(0.0f);
    pointer<ShipClass>(value)->field_518 = exe::LuaReference_GetFloatOrDefault(byName4, trafficRecord.field_4C);
    exe::LuaObject_Destruct(&local.field_528, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    auto* byName5 = exe::LuaObject_GetByName(luaObject, &luaObject4, kText_RotorSpdTurnDiff);
    trafficRecord.field_4C = bitsOf(0.0f);
    pointer<ShipClass>(value)->field_69C = exe::LuaReference_GetFloatOrDefault(byName5, trafficRecord.field_4C);
    exe::LuaObject_Destruct(&luaObject4, 0);
    auto* byName6 = exe::LuaObject_GetByName(luaObject, &local.field_44C, kText_RotorSpd);
    trafficRecord.field_4C = bitsOf(15.0f);
    pointer<ShipClass>(value)->field_6A0 = exe::LuaReference_GetFloatOrDefault(byName6, trafficRecord.field_4C);
    exe::LuaObject_Destruct(&local.field_44C, 0);
    const bool isInteger = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(luaObject, &local.field_550, kText_DeathEfx));
    exe::LuaObject_Destruct(&local.field_550, isInteger);
    if (u8(isInteger | 0xFFFFFF00u) != 0) {
        struct { LuaObject part; u8 rest[16]; } luaObject14_{};
        LuaObject& luaObject14 = luaObject14_.part;
        const s32 acquire = exe::EffectHandle_Acquire(&local.field_AC.field_4, exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject14, kText_DeathEfx), 0), 1);
        const s32 table = pointer<ShipClass>(acquire)->table;
        const s32 value_55C = pointer<ShipClass>(value)->field_55C;
        if (value_55C != table) {
            pointer<ShipClass>(value)->field_55C = table;
            hold(pointer<void>(table));
            if (value_55C != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value_55C + 4}) == 0) {
                callVirtual(pointer<void>(value_55C), 0);
            }
        }
        const s32 value_4 = local.field_AC.field_4;
        s32 result{};
        if (value_4 == 0) {
            result = value_4;
        }
        else {
            result = call<s32>(imported(kImport_InterlockedDecrement), 0, {value_4 + 4});
            if (result == 0) result = callVirtual<s32>(pointer<void>(value_4), 0);
            local.field_AC.field_4 = 0;
        }
        exe::LuaObject_Destruct(&luaObject14, result);
    }
    const bool isInteger2 = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(luaObject, &local.field_58C, kText_ExplosionEfx));
    exe::LuaObject_Destruct(&local.field_58C, isInteger2);
    if (isInteger2) {
        struct { LuaObject part; u8 rest[16]; } luaObject6_{};
        LuaObject& luaObject6 = luaObject6_.part;
        const s32 acquire2 = exe::EffectHandle_Acquire(&local.field_98, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(luaObject, &luaObject6, kText_ExplosionEfx)), 1);
        const s32 table2 = pointer<ShipClass>(acquire2)->table;
        const s32 value_51C = pointer<ShipClass>(value)->field_51C;
        if (value_51C != table2) {
            pointer<ShipClass>(value)->field_51C = table2;
            hold(pointer<void>(table2));
            if (value_51C != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value_51C + 4}) == 0) {
                callVirtual(pointer<void>(value_51C), 0);
            }
        }
        const s32 value_0 = local.field_98.field_0;
        s32 result2{};
        if (value_0 == 0) {
            result2 = value_0;
        }
        else {
            result2 = call<s32>(imported(kImport_InterlockedDecrement), 0, {value_0 + 4});
            if (result2 == 0) result2 = callVirtual<s32>(pointer<void>(value_0), 0);
            local.field_98.field_0 = 0;
        }
        exe::LuaObject_Destruct(&luaObject6, result2);
    }
    auto* byName7 = exe::LuaObject_GetByName(luaObject, &local.field_5B4, kText_UnderwaterArmour);
    trafficRecord.field_4C = bitsOf(0.0f);
    pointer<ShipClass>(value)->field_6B4 = exe::LuaReference_GetFloatOrDefault(byName7, trafficRecord.field_4C);
    exe::LuaObject_Destruct(&local.field_5B4, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject20_{};
    LuaObject& luaObject20 = luaObject20_.part;
    auto* byName8 = exe::LuaObject_GetByName(luaObject, &luaObject20, kText_DamageThreshold);
    trafficRecord.field_4C = bitsOf(1e+02f);
    pointer<ShipClass>(value)->field_6B8 = exe::LuaReference_GetFloatOrDefault(byName8, trafficRecord.field_4C);
    exe::LuaObject_Destruct(&luaObject20, 0);
    exe::LuaObject_GetByName(luaObject, &local.field_6C, kText_CaptainCameraHeight);
    if (exe::LuaObject_IsNil(&local.field_6C) == 0) {
        pointer<ShipClass>(value)->field_538 = exe::LuaObject_GetNumber(&local.field_6C);
    }
    else {
        pointer<ShipClass>(value)->field_538 = 1e+01f;
    }
    exe::LuaObject_Destruct(&local.field_5DC, exe::LuaObject_Assign(&local.field_6C, exe::LuaObject_GetByName(luaObject, &local.field_5DC, kText_CameraDistanceFront)));
    float number{};
    if (exe::LuaObject_IsNil(&local.field_6C) == 0) {
        number = exe::LuaObject_GetNumber(&local.field_6C);
    }
    else {
        number = pointer<ShipClass>(value)->length;
    }
    pointer<ShipClass>(value)->field_53C = number;
    struct { LuaObject part; u8 rest[16]; } luaObject8_{};
    LuaObject& luaObject8 = luaObject8_.part;
    exe::LuaObject_Destruct(&luaObject8, exe::LuaObject_Assign(&local.field_6C, exe::LuaObject_GetByName(luaObject, &luaObject8, kText_CameraDistanceSide)));
    float number2{};
    if (exe::LuaObject_IsNil(&local.field_6C) == 0) {
        number2 = exe::LuaObject_GetNumber(&local.field_6C);
    }
    else {
        number2 = pointer<ShipClass>(value)->field_53C;
    }
    pointer<ShipClass>(value)->field_540 = number2;
    exe::LuaObject_Destruct(&local.field_604, exe::LuaObject_Assign(&local.field_6C, exe::LuaObject_GetByName(luaObject, &local.field_604, kText_CameraDistanceVertical)));
    float number3{};
    if (exe::LuaObject_IsNil(&local.field_6C) == 0) {
        number3 = exe::LuaObject_GetNumber(&local.field_6C);
    }
    else {
        number3 = pointer<ShipClass>(value)->field_53C;
    }
    pointer<ShipClass>(value)->field_544 = number3;
    struct { LuaObject part; u8 rest[16]; } luaObject16_{};
    LuaObject& luaObject16 = luaObject16_.part;
    exe::LuaObject_Destruct(&luaObject16, exe::LuaObject_Assign(&local.field_6C, exe::LuaObject_GetByName(luaObject, &luaObject16, kText_CameraMinHeight)));
    float number4{};
    if (exe::LuaObject_IsNil(&local.field_6C) == 0) {
        number4 = exe::LuaObject_GetNumber(&local.field_6C);
    }
    else {
        number4 = pointer<ShipClass>(value)->field_538;
    }
    pointer<ShipClass>(value)->field_548 = number4;
    auto* byName9 = exe::LuaObject_GetByName(luaObject, &local.field_62C, kText_DamageToDeath);
    trafficRecord.field_4C = bitsOf(-1.0f);
    pointer<ShipClass>(value)->field_54C = exe::LuaReference_GetFloatOrDefault(byName9, trafficRecord.field_4C);
    exe::LuaObject_Destruct(&local.field_62C, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject10_{};
    LuaObject& luaObject10 = luaObject10_.part;
    auto* byName10 = exe::LuaObject_GetByName(luaObject, &luaObject10, kText_TimeToDeath);
    trafficRecord.field_4C = bitsOf(-1.0f);
    pointer<ShipClass>(value)->field_550 = exe::LuaReference_GetFloatOrDefault(byName10, trafficRecord.field_4C);
    exe::LuaObject_Destruct(&luaObject10, 0);
    auto* byName11 = exe::LuaObject_GetByName(luaObject, &local.field_654, kText_PumpTimeToEmpty);
    trafficRecord.field_4C = bitsOf(-1.0f);
    pointer<ShipClass>(value)->field_554 = exe::LuaReference_GetFloatOrDefault(byName11, trafficRecord.field_4C);
    exe::LuaObject_Destruct(&local.field_654, 0);
    auto* byName12 = exe::LuaObject_GetByName(luaObject, &local.field_460, kText_WaterForceMultiplier);
    trafficRecord.field_4C = bitsOf(1.0f);
    pointer<ShipClass>(value)->field_558 = exe::LuaReference_GetFloatOrDefault(byName12, trafficRecord.field_4C);
    exe::LuaObject_Destruct(&local.field_460, 0);
    exe::LuaObject_GetByName(luaObject, &local.field_3B4, kText_BowParticle);
    if (exe::LuaObject_IsInteger(&local.field_3B4)) {
        const s32 acquire3 = exe::EffectHandle_Acquire(&local.field_88, exe::LuaObject_GetInteger(&local.field_3B4), 1);
        const s32 table3 = pointer<ShipClass>(acquire3)->table;
        const s32 value_5AC = pointer<ShipClass>(value)->field_5AC;
        if (value_5AC != table3) {
            pointer<ShipClass>(value)->field_5AC = table3;
            hold(pointer<void>(table3));
            if (value_5AC != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value_5AC + 4}) == 0) {
                callVirtual(pointer<void>(value_5AC), 0);
            }
        }
        const s32 value_02 = local.field_88.field_0;
        if (value_02 != 0) {
            letGo(pointer<void>(value_02));
            local.field_88.field_0 = 0;
        }
    }
    exe::LuaObject_GetByName(luaObject, &local.field_3C8, kText_BowWave);
    if (exe::LuaObject_IsInteger(&local.field_3C8)) {
        const s32 acquire4 = exe::EffectHandle_Acquire(&local.field_98.field_4, exe::LuaObject_GetInteger(&local.field_3C8), 1);
        const s32 table4 = pointer<ShipClass>(acquire4)->table;
        const s32 value_630 = pointer<ShipClass>(value)->field_630;
        if (value_630 != table4) {
            pointer<ShipClass>(value)->field_630 = table4;
            hold(pointer<void>(table4));
            if (value_630 != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value_630 + 4}) == 0) {
                callVirtual(pointer<void>(value_630), 0);
            }
        }
        const s32 value_42 = local.field_98.field_4;
        if (value_42 != 0) {
            letGo(pointer<void>(value_42));
            local.field_98.field_4 = 0;
        }
    }
    exe::LuaObject_GetByName(luaObject, &local.field_1AC, kText_WaveStern);
    if (exe::LuaObject_IsInteger(&local.field_1AC)) {
        const s32 acquire5 = exe::EffectHandle_Acquire(&local.field_90, exe::LuaObject_GetInteger(&local.field_1AC), 1);
        const s32 table5 = pointer<ShipClass>(acquire5)->table;
        const s32 value_634 = pointer<ShipClass>(value)->field_634;
        if (value_634 != table5) {
            pointer<ShipClass>(value)->field_634 = table5;
            hold(pointer<void>(table5));
            if (value_634 != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value_634 + 4}) == 0) {
                callVirtual(pointer<void>(value_634), 0);
            }
        }
        const s32 value_03 = local.field_90.field_0;
        if (value_03 != 0) {
            letGo(pointer<void>(value_03));
            local.field_90.field_0 = 0;
        }
    }
    exe::LuaObject_Destruct(&local.field_474, exe::LuaObject_Assign(&local.field_1AC, exe::LuaObject_GetByName(luaObject, &local.field_474, kText_RotorParticle)));
    if (exe::LuaObject_IsInteger(&local.field_1AC)) {
        const s32 acquire6 = exe::EffectHandle_Acquire(&local.field_90.field_4, exe::LuaObject_GetInteger(&local.field_1AC), 0);
        const s32 table6 = pointer<ShipClass>(acquire6)->table;
        const s32 value_65C = pointer<ShipClass>(value)->field_65C;
        if (value_65C != table6) {
            pointer<ShipClass>(value)->field_65C = table6;
            hold(pointer<void>(table6));
            if (value_65C != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value_65C + 4}) == 0) {
                callVirtual(pointer<void>(value_65C), 0);
            }
        }
        const s32 value_43 = local.field_90.field_4;
        if (value_43 != 0) {
            letGo(pointer<void>(value_43));
            local.field_90.field_4 = 0;
        }
    }
    exe::LuaObject_GetByName(luaObject, &local.field_288, kText_DamageSmoke);
    EffectHandle effectHandle{};
    u32 value2{};
    if (exe::LuaObject_IsTable(&local.field_288) == 0) {
        RefCountedPointerVector* refCountedPointerVector = pointer<RefCountedPointerVector>(value + 1636);
        pointer<ShipClass>(value)->field_660 = 0;
        const s32 value_8 = refCountedPointerVector->field_8;
        local.field_C.field_0 = value_8;
        checked::checkIteratorRange(refCountedPointerVector->field_4, value_8);
        s32 value_44 = refCountedPointerVector->field_4;
        const s32 value_82 = refCountedPointerVector->field_8;
        effectHandle.field_0 = value_44;
        checked::checkIteratorRange(value_44, value_82);
        exe::function_4D17C0(refCountedPointerVector, &local.field_43C, refCountedPointerVector, value_44, refCountedPointerVector, local.field_C.field_0);
    }
    else {
        const s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&local.field_288, &local.field_49C, kText_MaxNumber));
        pointer<ShipClass>(value)->field_660 = integer;
        exe::LuaObject_Destruct(&local.field_49C, integer);
        exe::LuaObject_GetByName(&local.field_288, &local.field_260, kText_Effect);
        const bool isInteger3 = exe::LuaObject_IsInteger(exe::LuaObject_GetByIndex(&local.field_260, &local.field_2D8, 1));
        value2 = isInteger3 * 0x1000000;
        s32 destruct = exe::LuaObject_Destruct(&local.field_2D8, isInteger3);
        s32 value3 = 1;
        while (value2 >> 24 != 0u) {
            exe::LuaObject_Destruct(&local.field_4C4, exe::EffectHandle_Acquire(&local.field_24, exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByIndex(&local.field_260, &local.field_4C4, value3), 0), 1));
            s32 value_04 = local.field_24.field_0;
            if (value_04 == 0) {
                pointer<ShipClass>(value)->field_660 = value_04;
            }
            else {
                exe::RefCountedPointerVector_PushBack(value + 1636, &local.field_24);
                value_04 = local.field_24.field_0;
            }
            ++value3;
            if (value_04 != 0) {
                effectHandle.field_0 = value_04;
                if (call<s32>(imported(kImport_InterlockedDecrement), 0, {value_04 + 4}) == 0) {
                    callVirtual(pointer<void>(effectHandle.field_0), 0);
                }
                local.field_24.field_0 = 0;
            }
            const bool isInteger4 = exe::LuaObject_IsInteger(exe::LuaObject_GetByIndex(&local.field_260, &local.field_2D8, value3));
            value2 = (value2 & 0xFFFFFFu) | isInteger4 * 0x1000000;
            destruct = exe::LuaObject_Destruct(&local.field_2D8, isInteger4);
        }
        exe::LuaObject_Destruct(&local.field_260, destruct);
    }
    exe::LuaObject_GetByName(luaObject, &local.field_378, kText_HoD);
    if (exe::LuaObject_IsTable(&local.field_378) != 0) {
        Object_8* object = pointer<Object_8>(value + 348);
        s32 value4 = 0;
        u32 value5{};
        Object_17* child_8{};
        Object_19* child_82{};
        s32 integer2{};
        Object_17* child_83{};
        s32 integer3{};
        s32 value6{};
        Object_19* child_84{};
        s32 value7{};
        u32 value8{};
        do {
            exe::LuaObject_GetByIndex(&local.field_378, &local.field_1E8, value4);
            s32 isTable = exe::LuaObject_IsTable(&local.field_1E8);
            if (u8(isTable) != 0) {
                exe::LuaObject_Construct(&local.field_120);
                exe::LuaObject_Construct(&local.field_58);
                exe::LuaObject_GetByName(&local.field_1E8, &local.field_198, kText_Flag);
                s32 isTable2 = exe::LuaObject_IsTable(&local.field_198);
                if (u8(isTable2) != 0) {
                    exe::LuaObject_IterateFirst(&local.field_198, &local.field_120, &local.field_58);
                    isTable2 = exe::LuaObject_IsUnbound(&local.field_58);
                    void* p = as<void>(advance(object, -36));
                    while (u8(isTable2) == 0) {
                        local.field_118 = exe::LuaObject_GetInteger(&local.field_58);
                        exe::function_442190(p, &local.field_118);
                        exe::LuaObject_IterateNext(&local.field_198, &local.field_120, &local.field_58);
                        isTable2 = exe::LuaObject_IsUnbound(&local.field_58);
                    }
                }
                exe::LuaObject_Destruct(&local.field_198, isTable2);
                exe::LuaObject_GetByName(&local.field_1E8, &local.field_170, kText_Smoke);
                s32 isTable3 = exe::LuaObject_IsTable(&local.field_170);
                if (u8(isTable3) != 0) {
                    exe::LuaObject_IterateFirst(&local.field_170, &local.field_120, &local.field_58);
                    isTable3 = exe::LuaObject_IsUnbound(&local.field_58);
                    auto* object3 = as<Object_20>(advance(object, -20));
                    while (u8(isTable3) == 0) {
                        integer3 = exe::LuaObject_GetInteger(&local.field_58);
                        value7 = at<s32>(object, -16);
                        local.field_108 = integer3;
                        value5 = value7 != 0 ? u32(s32(object3->field_8.address) - value7 >> 2) : 0u;
                        if (value7 != 0 && value5 < u32(object3->field_C - value7 >> 2)) {
                            child_84 = object3->field_8.get();
                            child_84->field_0 = integer3;
                            local.field_43 = 0;
                            local.field_42 = 0;
                            local.field_33 = 0;
                            object3->field_8.address = addressOf(&child_84->field_4);
                        }
                        else {
                            child_82 = object3->field_8.get();
                            checked::checkIteratorRange(value7, addressOf(child_82));
                            exe::function_441F30(object3, &local.field_424, object3, child_82, &local.field_108);
                        }
                        exe::LuaObject_IterateNext(&local.field_170, &local.field_120, &local.field_58);
                        isTable3 = exe::LuaObject_IsUnbound(&local.field_58);
                    }
                }
                exe::LuaObject_Destruct(&local.field_170, isTable3);
                exe::LuaObject_GetByName(&local.field_1E8, &local.field_148, kText_Idle);
                s32 isTable4 = exe::LuaObject_IsTable(&local.field_148);
                if (u8(isTable4) != 0) {
                    exe::LuaObject_IterateFirst(&local.field_148, &local.field_120, &local.field_58);
                    isTable4 = exe::LuaObject_IsUnbound(&local.field_58);
                    auto* object2 = as<Object_18>(advance(object, -4));
                    while (u8(isTable4) == 0) {
                        integer2 = exe::LuaObject_GetInteger(&local.field_58);
                        value6 = at<s32>(object, 0);
                        local.field_114 = integer2;
                        value8 = value6 != 0 ? u32(s32(object2->field_8.address) - value6 >> 2) : 0u;
                        if (value6 != 0 && value8 < u32(object2->field_C - value6 >> 2)) {
                            child_83 = object2->field_8.get();
                            child_83->field_0 = integer2;
                            local.field_40 = 0;
                            local.field_3F = 0;
                            local.field_41 = 0;
                            object2->field_8.address = addressOf(&child_83->field_4);
                        }
                        else {
                            child_8 = object2->field_8.get();
                            checked::checkIteratorRange(value6, addressOf(child_8));
                            exe::function_441F30(object2, &local.field_434, object2, child_8, &local.field_114);
                        }
                        exe::LuaObject_IterateNext(&local.field_148, &local.field_120, &local.field_58);
                        isTable4 = exe::LuaObject_IsUnbound(&local.field_58);
                    }
                }
                isTable = exe::LuaObject_Destruct(&local.field_120, exe::LuaObject_Destruct(&local.field_58, exe::LuaObject_Destruct(&local.field_148, isTable4)));
            }
            exe::LuaObject_Destruct(&local.field_1E8, isTable);
            ++value4;
            object = advance(object, 48);
        } while (value4 < 20);
    }
    exe::LuaObject_GetByName(luaObject, &local.field_2C4, kText_ExplosionTypes);
    if (exe::LuaObject_IsTable(&local.field_2C4) != 0) {
        s32 value9 = 1;
        do {
            const bool isInteger5 = exe::LuaObject_IsInteger(exe::LuaObject_GetByIndex(&local.field_2C4, &local.field_4EC, value9));
            exe::LuaObject_Destruct(&local.field_4EC, isInteger5);
            if (isInteger5) {
                const s32 integer4 = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(&local.field_2C4, &local.field_514, value9));
                PodPointerArray* podPointerArray = pointer<PodPointerArray>(value + 1680);
                const s32 capacity = podPointerArray->capacity;
                if (podPointerArray->size == capacity) {
                    s32 value10 = capacity * 2;
                    if (value10 <= 1) value10 = 1;
                    exe::PodPointerArray_Reserve(podPointerArray, value10);
                }
                const s32 value11 = podPointerArray->data + podPointerArray->size * 4;
                if (value11 != 0) pointer<ShipClass>(value11)->table = integer4;
                ++podPointerArray->size;
                exe::LuaObject_Destruct(&local.field_514, value11);
            }
            ++value9;
        } while (value9 < 24);
    }
    const s32 acquire7 = exe::EffectHandle_Acquire(&local.field_AC, exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, &local.field_53C, kText_Smoke), 0), 1);
    const s32 table7 = pointer<ShipClass>(acquire7)->table;
    const s32 value_674 = pointer<ShipClass>(value)->field_674;
    if (value_674 != table7) {
        pointer<ShipClass>(value)->field_674 = table7;
        hold(pointer<void>(table7));
        if (value_674 != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value_674 + 4}) == 0) {
            callVirtual(pointer<void>(value_674), 0);
        }
    }
    const s32 value_05 = local.field_AC.field_0;
    s32 result3{};
    if (value_05 == 0) {
        result3 = value_05;
    }
    else {
        result3 = call<s32>(imported(kImport_InterlockedDecrement), 0, {value_05 + 4});
        if (result3 == 0) result3 = callVirtual<s32>(pointer<void>(value_05), 0);
        local.field_AC.field_0 = 0;
    }
    exe::LuaObject_Destruct(&local.field_53C, result3);
    const s32 acquire8 = exe::EffectHandle_Acquire(&local.field_80.field_4, 61, 1);
    const s32 table8 = pointer<ShipClass>(acquire8)->table;
    const s32 value_6A4 = pointer<ShipClass>(value)->field_6A4;
    if (value_6A4 != table8) {
        pointer<ShipClass>(value)->field_6A4 = table8;
        hold(pointer<void>(table8));
        if (value_6A4 != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value_6A4 + 4}) == 0) {
            callVirtual(pointer<void>(value_6A4), 0);
        }
    }
    const s32 value_45 = local.field_80.field_4;
    if (value_45 != 0) {
        letGo(pointer<void>(value_45));
        local.field_80.field_4 = 0;
    }
    const s32 acquire9 = exe::EffectHandle_Acquire(&local.field_80, 74, 1);
    const s32 table9 = pointer<ShipClass>(acquire9)->table;
    const s32 value_6A8 = pointer<ShipClass>(value)->field_6A8;
    if (value_6A8 != table9) {
        pointer<ShipClass>(value)->field_6A8 = table9;
        hold(pointer<void>(table9));
        if (value_6A8 != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value_6A8 + 4}) == 0) {
            callVirtual(pointer<void>(value_6A8), 0);
        }
    }
    const s32 value_06 = local.field_80.field_0;
    if (value_06 != 0) {
        letGo(pointer<void>(value_06));
        local.field_80.field_0 = 0;
    }
    exe::LuaObject_GetByName(luaObject, &local.field_29C, kText_Hull);
    if (exe::LuaObject_IsTable(&local.field_29C) != 0) {
        pointer<ShipClass>(value)->field_71C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&local.field_29C, &local.field_578, kText_WaterLineRatio));
        exe::LuaObject_Destruct(&local.field_578, 0);
        const s32 value12 = s32(exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&local.field_29C, &local.field_5A0, kText_Segments)));
        pointer<ShipClass>(value)->field_720 = value12;
        exe::LuaObject_Destruct(&local.field_5A0, value12);
    }
    exe::LuaObject_GetByName(luaObject, &local.field_24C, kText_Traffic);
    if (exe::LuaObject_IsNil(&local.field_24C) == 0) {
        const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&local.field_24C, &local.field_3A0, 1));
        exe::LuaObject_Destruct(&local.field_3A0, isNil);
        if (!isNil) {
            s32 value_07 = value + 1756;
            effectHandle.field_0 = value_07;
            s32 value13 = 1;
            for (;;) {
                exe::LuaObject_GetByIndex(&local.field_24C, &local.field_33C, value13);
                exe::TrafficRecord_Construct(&trafficRecord);
                trafficRecord.field_4C = 0;
                exe::ShipClass_ResizeTrafficRecords_placed(value_07, value13, &trafficRecord);
                const s32 maxSpeed = pointer<ShipClass>(value_07)->maxSpeed;
                checked::checkIteratorRange(at<u32>(pointer<u8>(value_07), 4), maxSpeed);
                local.field_24.field_4 = value_07;
                at<s32>(&local, 44) = maxSpeed;
                TrafficRecord* trafficRecord2 = pointer<TrafficRecord>(maxSpeed - 80);
                checked::checkIteratorPoint(pointer<u8>(value_07), addressOf(trafficRecord2));
                checked::checkIterator(addressOf(trafficRecord2) < at<u32>(pointer<u8>(value_07), 8));
                const s32 value14 = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&local.field_33C, &local.field_5C8, kText_pathID)) - 1;
                trafficRecord2->field_4C = value14;
                exe::LuaObject_Destruct(&local.field_5C8, value14);
                exe::LuaObject_Destruct(&local.field_33C, exe::TrafficRecord_ApplyFromLua(trafficRecord2, &local.field_33C));
                ++value13;
                const bool isNil2 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&local.field_24C, &local.field_3A0, value13));
                exe::LuaObject_Destruct(&local.field_3A0, isNil2);
                if (isNil2) break;
                value_07 = effectHandle.field_0;
            }
        }
    }
    exe::LuaObject_GetByName(luaObject, &local.field_224, kText_Idle);
    if (exe::LuaObject_IsNil(&local.field_224) == 0) {
        const bool isNil3 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&local.field_224, &local.field_2EC, 1));
        exe::LuaObject_Destruct(&local.field_2EC, isNil3);
        if (!isNil3) {
            s32 value15 = 1;
            s32 characters{};
            s32 length2{};
            bool isNil4{};
            s32 string{};
            float* result4{};
            VehicleClass* word2{};
            s32 string2{};
            float* orInsert{};
            bool contains{};
            s32 characters2{};
            s32 characters3{};
            SizedStoragePool* singleton{};
            do {
                exe::LuaObject_GetByIndex(&local.field_224, &local.field_2B0, value15);
                exe::ShipIdleRecord_Construct(&trafficRecord.field_34);
                ShipClass* shipClass = pointer<ShipClass>(value + 1788);
                trafficRecord.field_30 = value15;
                exe::ShipClass_ResizeIdleRecords_placed(shipClass, &trafficRecord.field_30);
                const s32 maxSpeed2 = shipClass->maxSpeed;
                checked::checkIteratorRange(at<u32>(shipClass, 4), maxSpeed2);
                at<s32>(&local, 44) = maxSpeed2;
                Object_23* object4 = pointer<Object_23>(maxSpeed2 - 28);
                checked::checkIteratorPoint(shipClass, addressOf(object4));
                checked::checkIterator(addressOf(object4) < at<u32>(shipClass, 8));
                const s32 value16 = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&local.field_2B0, &local.field_5F0, kText_posID)) - 1;
                object4->field_C.maxAccel = value16;
                exe::LuaObject_Destruct(&local.field_5F0, value16);
                exe::LuaObject_GetByName(&local.field_2B0, &local.field_F0, kText_templates);
                exe::LuaObject_Construct(&local.field_C8);
                exe::LuaObject_Construct(&local.field_134);
                exe::LuaObject_IterateFirst(&local.field_F0, &local.field_C8, &local.field_134);
                while (exe::LuaObject_IsUnbound(&local.field_C8) == 0) {
                    string2 = exe::LuaObject_GetString(&local.field_C8);
                    local.field_4.length = 0;
                    local.field_4.characters.address = 0;
                    exe::NativeString_Resize(&local.field_4, s32(std::strlen(as<char>(pointer<void>(string2)))), 1);
                    characters = local.field_4.characters.address;
                    if (characters != 0) {
                        std::memcpy(pointer<void>(characters), pointer<void>(string2), u32(local.field_4.length + 1));
                        characters = local.field_4.characters.address;
                    }
                    if (characters == 0) characters = game::exe::var::data::data_F87538;
                    contains = exe::EnumSymbol_Contains(exe::EnumTable_ReadWord(g_E1867C, 0, kText_LandVehicleclasses), 0, characters);
                    characters2 = local.field_4.characters.address;
                    if (!contains) {
                        if (characters2 == 0) characters2 = game::exe::var::data::data_F87538;
                        local.field_A8.address = addressOf(exe::EnumSymbol_ReadWord(exe::EnumTable_ReadWord(g_E1867C, 0, kText_SoldierTypes), 0, characters2));
                        exe::SoldierClass_GetOrLoad(&local.field_4);
                    }
                    else {
                        if (characters2 == 0) characters2 = game::exe::var::data::data_F87538;
                        word2 = exe::EnumSymbol_ReadWord(exe::EnumTable_ReadWord(g_E1867C, 0, kText_LandVehicleclasses), 0, characters2);
                        local.field_A8.address = addressOf(word2);
                        exe::VehicleClass_GetOrCreate(word2, 1, 0);
                    }
                    result4 = exe::function_499030(object4, &local.field_A8);
                    *result4 = exe::LuaObject_GetNumber(&local.field_134);
                    local.field_4.destroy();
                    exe::LuaObject_IterateNext(&local.field_F0, &local.field_C8, &local.field_134);
                }
                exe::LuaObject_Destruct(&local.field_618, exe::LuaObject_Assign(&local.field_F0, exe::LuaObject_GetByName(&local.field_2B0, &local.field_618, kText_anims)));
                exe::LuaObject_IterateFirst(&local.field_F0, &local.field_C8, &local.field_134);
                s32 isUnbound = exe::LuaObject_IsUnbound(&local.field_C8);
                if (u8(isUnbound) == 0) {
                    effectHandle.field_0 = addressOf(&object4->field_C);
                    do {
                        string = exe::LuaObject_GetString(&local.field_C8);
                        local.field_A0.length = 0;
                        local.field_A0.characters.address = 0;
                        exe::NativeString_Resize(&local.field_A0, s32(std::strlen(as<char>(pointer<void>(string)))), 1);
                        characters3 = local.field_A0.characters.address;
                        length2 = local.field_A0.length;
                        if (characters3 != 0) std::memcpy(pointer<void>(characters3), pointer<void>(string), u32(length2 + 1));
                        orInsert = exe::WeatherFloatMap_LookupOrInsert(effectHandle.field_0, &local.field_A0);
                        *orInsert = exe::LuaObject_GetNumber(&local.field_134);
                        if (characters3 != 0) {
                            singleton = exe::SizedStoragePool_GetSingleton(0);
                            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters3, length2 + 1, 1);
                        }
                        exe::LuaObject_IterateNext(&local.field_F0, &local.field_C8, &local.field_134);
                        isUnbound = exe::LuaObject_IsUnbound(&local.field_C8);
                    } while (u8(isUnbound) == 0);
                }
                ++value15;
                exe::LuaObject_Destruct(&local.field_2B0, exe::LuaObject_Destruct(&local.field_F0, exe::LuaObject_Destruct(&local.field_C8, exe::LuaObject_Destruct(&local.field_134, isUnbound))));
                isNil4 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&local.field_224, &local.field_2EC, value15));
                exe::LuaObject_Destruct(&local.field_2EC, isNil4);
            } while (!isNil4);
        }
    }
    exe::LuaObject_GetByName(luaObject, &local.field_184, kText_Camos);
    u32 local3[4]{};
    if (exe::LuaObject_IsTable(&local.field_184) != 0) {
        exe::LuaObject_Construct(&local.field_15C);
        exe::LuaObject_Construct(&local.field_238);
        exe::LuaObject_IterateFirst(&local.field_184, &local.field_15C, &local.field_238);
        s32 isUnbound2 = exe::LuaObject_IsUnbound(&local.field_15C);
        if (u8(isUnbound2) == 0) {
            Object_11* child_110 = pointer<Object_11>(value + 1804);
            local.field_110.address = addressOf(child_110);
            SizedStoragePool* singleton2{};
            s32 value17{};
            s32 value_46{};
            bool isTable5{};
            s32 string3{};
            s32 destruct2{};
            s32 string4{};
            s32 destruct3{};
            do {
                const s32 integer5 = exe::LuaObject_GetInteger(&local.field_15C);
                effectHandle.field_4 = integer5;
                exe::function_82D7F0(child_110, integer5 + 1, 0);
                auto* allocate2 = as<Object_26>(allocate(44u));
                if (!allocate2) {
                    allocate2 = nullptr;
                }
                else {
                    allocate2->field_0 = kTable_LogicalTextureBase;
                    allocate2->field_4 = 1;
                    allocate2->field_0 = kTable_ShipClass;
                    allocate2->field_C = 0;
                    allocate2->field_10 = 0;
                    allocate2->field_14 = 0;
                }
                checked::checkIndex<4>(child_110, integer5);
                auto* child_4 = child_110->field_4.get();
                const s32 value18 = s32(u32(effectHandle.field_4) * 4);
                Object_28* object5 = pointer<Object_28>(at<s32>(child_4, value18));
                auto* p2 = as<Ref<Object_26>>(advance(child_4, value18));
                local.field_88.field_4 = value18;
                if (object5) {
                    letGo(object5);
                    (*p2).address = 0;
                }
                (*p2).address = addressOf(allocate2);
                checked::checkIndex<4>(child_110, effectHandle.field_4);
                Object_28* object6 = pointer<Object_28>(at<s32>(child_110->field_4, local.field_88.field_4));
                exe::LuaObject_GetByName(&local.field_238, &local.field_1C0, kText_TextureRemaps);
                if (exe::LuaObject_IsNil(&local.field_1C0) == 0) {
                    exe::LuaObject_Construct(&local.field_690);
                    const bool isTable6 = exe::LuaObject_IsTable(exe::LuaObject_GetByIndex(&local.field_1C0, &local.field_364, 1));
                    value2 = (value2 & 0xFFFFFFu) | isTable6 * 0x1000000;
                    s32 destruct4 = exe::LuaObject_Destruct(&local.field_364, isTable6);
                    if (value2 >> 24 != 0u) {
                        effectHandle.field_4 = 1;
                        s32 value19 = 1;
                        do {
                            exe::LuaObject_GetByIndex(&local.field_1C0, &local.field_300, value19);
                            string3 = exe::LuaObject_GetString(exe::LuaObject_GetByIndex(&local.field_300, &local.field_668, 2));
                            local.field_34.construct(pointer<char>(string3));
                            string4 = exe::LuaObject_GetString(exe::LuaObject_GetByIndex(&local.field_300, &local.field_640, 1));
                            local.field_24.field_4 = 0;
                            at<s32>(&local, 44) = 0;
                            exe::NativeString_Resize(&local.field_24.field_4, s32(std::strlen(as<char>(pointer<void>(string4)))), 1);
                            value17 = at<s32>(&local, 44);
                            value_46 = local.field_24.field_4;
                            if (value17 != 0) std::memcpy(pointer<void>(value17), pointer<void>(string4), u32(value_46 + 1));
                            exe::function_82E160(&object6->field_8, exe::NativeStringPair_Construct(&local.field_414, &local.field_24.field_4, &local.field_34));
                            destruct2 = exe::NativeStringPair_Destruct(&local.field_414);
                            if (value17 != 0) {
                                singleton2 = exe::SizedStoragePool_GetSingleton(0);
                                destruct2 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, value17, value_46 + 1, 1);
                            }
                            destruct3 = exe::LuaObject_Destruct(&local.field_640, destruct2);
                            local.field_34.destroy();
                            exe::LuaObject_Destruct(&local.field_300, exe::LuaObject_Destruct(&local.field_668, destruct3));
                            value19 = effectHandle.field_4 + 1;
                            effectHandle.field_4 = value19;
                            isTable5 = exe::LuaObject_IsTable(exe::LuaObject_GetByIndex(&local.field_1C0, &local.field_364, value19));
                            destruct4 = exe::LuaObject_Destruct(&local.field_364, isTable5);
                        } while (isTable5);
                        child_110 = local.field_110.get();
                    }
                    exe::LuaObject_Destruct(&local.field_690, destruct4);
                }
                exe::LuaObject_GetByName(&local.field_238, &local.field_38C, kText_GunColor);
                s32 isNil5 = exe::LuaObject_IsNil(&local.field_38C);
                if (u8(isNil5) == 0) {
                    object6->field_18 = 1;
                    isNil5 = exe::LuaObject_GetFloat4(&local.field_38C, local3);
                    object6->field_1C = pointer<ShipClass>(isNil5)->table;
                    object6->field_20 = bitsOf(pointer<ShipClass>(isNil5)->maxRotAngleChangeRatio);
                    object6->field_24 = pointer<ShipClass>(isNil5)->maxSpeed;
                    object6->field_28 = pointer<ShipClass>(isNil5)->maxAccel;
                }
                else {
                    object6->field_18 = 0;
                }
                exe::LuaObject_Destruct(&local.field_1C0, exe::LuaObject_Destruct(&local.field_38C, isNil5));
                exe::LuaObject_IterateNext(&local.field_184, &local.field_15C, &local.field_238);
                isUnbound2 = exe::LuaObject_IsUnbound(&local.field_15C);
            } while (u8(isUnbound2) == 0);
        }
        exe::LuaObject_Destruct(&local.field_15C, exe::LuaObject_Destruct(&local.field_238, isUnbound2));
    }
    exe::LuaObject_GetByName(luaObject, &local.field_350, kText_LSClassId);
    if (exe::LuaObject_IsNil(&local.field_350) == 0) {
        pointer<ShipClass>(value)->field_724 = exe::LuaObject_GetInteger(&local.field_350);
        exe::LuaObject_GetByName(luaObject, &local.field_3DC, kText_LSPoints);
        Object_12* object7 = pointer<Object_12>(value + 1840);
        s32 value20 = 0;
        struct { LuaObject part; u8 rest[16]; } luaObject3_{};
        LuaObject& luaObject3 = luaObject3_.part;
        u32 local2[3]{};
        do {
            ++value20;
            const s32 vector3 = exe::LuaObject_GetVector3(exe::LuaObject_ArgumentAt(&local.field_3DC, &luaObject3, value20), local2);
            at<float>(object7, -8) = floatOf(pointer<ShipClass>(vector3)->table);
            at<float>(object7, -4) = pointer<ShipClass>(vector3)->maxRotAngleChangeRatio;
            object7->field_0 = floatOf(pointer<ShipClass>(vector3)->maxSpeed);
            exe::LuaObject_Destruct(&luaObject3, vector3);
            object7 = advance(object7, 12);
        } while (value20 < 8);
        exe::LuaObject_GetByName(luaObject, &local.field_3F0, kText_LSReload);
        pointer<ShipClass>(value)->field_788 = 1.0f / exe::LuaObject_GetNumber(&local.field_3F0);
        exe::LuaObject_Destruct(&local.field_3DC, exe::LuaObject_Destruct(&local.field_3F0, value));
    }
    pointer<ShipClass>(value)->field_78C.address = 0;
    struct { LuaObject part; u8 rest[16]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    const s32 integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject5, kText_LandingShip), 0);
    exe::LuaObject_Destruct(&luaObject5, integerOrDefault);
    if (integerOrDefault != 0) {
        auto* orCreate = exe::VehicleClass_GetOrCreate(integerOrDefault, 1, integerOrDefault);
        if (callVirtual<bool>(orCreate, 6, {12})) pointer<ShipClass>(value)->field_78C.address = addressOf(orCreate);
    }
    struct { LuaObject part; u8 rest[16]; } luaObject7_{};
    LuaObject& luaObject7 = luaObject7_.part;
    const s32 integerOrDefault2 = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject7, kText_LandingShipAmount), 0);
    pointer<ShipClass>(value)->field_790 = integerOrDefault2;
    exe::LuaObject_Destruct(&luaObject7, integerOrDefault2);
    struct { LuaObject part; u8 rest[16]; } luaObject9_{};
    LuaObject& luaObject9 = luaObject9_.part;
    const s32 integerOrDefault3 = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject9, kText_LandingShipCoolDown), 60);
    pointer<ShipClass>(value)->field_794 = integerOrDefault3;
    exe::LuaObject_Destruct(&luaObject9, integerOrDefault3);
    exe::LuaObject_GetByName(luaObject, &local.field_328, kText_Fire);
    auto* singleton3 = exe::GameSettings_GetSingleton(0);
    if (exe::LuaObject_IsNil(&local.field_328) == 0) {
        exe::LuaObject_GetByName(&local.field_328, &local.field_314, kText_FireDamagePerFireTick);
        const bool isNumber = exe::LuaObject_IsNumber(&local.field_314);
        float x_74C{};
        if (!isNumber) {
            x_74C = singleton3->field_74C;
        }
        else {
            x_74C = exe::LuaObject_GetNumber(&local.field_314);
        }
        pointer<ShipClass>(value)->field_574 = x_74C;
        exe::LuaObject_Destruct(&local.field_314, isNumber);
    }
    else {
        pointer<ShipClass>(value)->field_574 = singleton3->field_74C;
    }
    exe::LuaObject_GetByName(luaObject, &local.field_C.field_4, kText_MaxTorpedoStock);
    if (exe::LuaObject_IsNil(&local.field_C.field_4) == 0) {
        pointer<ShipClass>(value)->field_7A0 = exe::LuaObject_GetInteger(&local.field_C.field_4);
    }
    else {
        pointer<ShipClass>(value)->field_7A0 = 0;
    }
    struct { LuaObject part; u8 rest[16]; } luaObject11_{};
    LuaObject& luaObject11 = luaObject11_.part;
    exe::LuaObject_Destruct(&luaObject11, exe::LuaObject_Assign(&local.field_C.field_4, exe::LuaObject_GetByName(luaObject, &luaObject11, kText_DamagedGFXRemove)));
    if (exe::LuaObject_IsNil(&local.field_C.field_4) == 0) {
        exe::LuaObject_GetByName(&local.field_C.field_4, &local.field_44, kText_Slots);
        exe::LuaObject_Construct(&local.field_B4);
        exe::LuaObject_Construct(&local.field_DC);
        if (exe::LuaObject_IsNil(&local.field_44) == 0) {
            exe::LuaObject_IterateFirst(&local.field_44, &local.field_B4, &local.field_DC);
            Object_13* object8 = pointer<Object_13>(value + 1956);
            while (exe::LuaObject_IsUnbound(&local.field_B4) == 0) {
                const s32 integer6 = exe::LuaObject_GetInteger(&local.field_DC);
                const s32 value_47 = object8->field_4;
                local.field_11C = integer6;
                const u32 value21 = value_47 != 0 ? u32(s32(object8->field_8.address) - value_47 >> 2) : 0u;
                if (value_47 != 0 && value21 < u32(object8->field_C - value_47 >> 2)) {
                    auto* child_85 = object8->field_8.get();
                    child_85->field_0 = integer6;
                    object8->field_8.address = addressOf(&child_85->field_4);
                }
                else {
                    auto* child_86 = object8->field_8.get();
                    checked::checkIteratorRange(value_47, addressOf(child_86));
                    exe::function_441F30(object8, &local.field_42C, object8, child_86, &local.field_11C);
                }
                exe::LuaObject_IterateNext(&local.field_44, &local.field_B4, &local.field_DC);
            }
        }
        struct { LuaObject part; u8 rest[16]; } luaObject13_{};
        LuaObject& luaObject13 = luaObject13_.part;
        exe::LuaObject_Destruct(&luaObject13, exe::LuaObject_Assign(&local.field_44, exe::LuaObject_GetByName(&local.field_C.field_4, &luaObject13, kText_Funnels)));
        if (exe::LuaObject_IsNil(&local.field_44) == 0) {
            exe::LuaObject_IterateFirst(&local.field_44, &local.field_B4, &local.field_DC);
            Object_14* object9 = pointer<Object_14>(value + 1972);
            while (exe::LuaObject_IsUnbound(&local.field_B4) == 0) {
                const s32 integer7 = exe::LuaObject_GetInteger(&local.field_DC);
                const s32 value_48 = object9->field_4;
                ShipClass* shipClass2 = pointer<ShipClass>(integer7 - 1);
                local.field_104.address = addressOf(shipClass2);
                const u32 value22 = value_48 != 0 ? u32(s32(object9->field_8.address) - value_48 >> 2) : 0u;
                if (value_48 != 0 && value22 < u32(object9->field_C - value_48 >> 2)) {
                    auto* child_87 = object9->field_8.get();
                    child_87->shipClass_0.address = addressOf(shipClass2);
                    object9->field_8.address = addressOf(&child_87->field_4);
                }
                else {
                    auto* child_88 = object9->field_8.get();
                    checked::checkIteratorRange(value_48, addressOf(child_88));
                    exe::function_441F30(object9, &local.field_404, object9, child_88, &local.field_104);
                }
                exe::LuaObject_IterateNext(&local.field_44, &local.field_B4, &local.field_DC);
            }
        }
        struct { LuaObject part; u8 rest[16]; } luaObject15_{};
        LuaObject& luaObject15 = luaObject15_.part;
        exe::LuaObject_Destruct(&luaObject15, exe::LuaObject_Assign(&local.field_44, exe::LuaObject_GetByName(&local.field_C.field_4, &luaObject15, kText_Flags)));
        s32 isNil6 = exe::LuaObject_IsNil(&local.field_44);
        if (u8(isNil6) == 0) {
            exe::LuaObject_IterateFirst(&local.field_44, &local.field_B4, &local.field_DC);
            isNil6 = exe::LuaObject_IsUnbound(&local.field_B4);
            Object_15* object10 = pointer<Object_15>(value + 1988);
            while (u8(isNil6) == 0) {
                const s32 integer8 = exe::LuaObject_GetInteger(&local.field_DC);
                const s32 value_49 = object10->field_4;
                ShipClass* shipClass3 = pointer<ShipClass>(integer8 - 1);
                local.field_10C.address = addressOf(shipClass3);
                const u32 value23 = value_49 != 0 ? u32(s32(object10->field_8.address) - value_49 >> 2) : 0u;
                if (value_49 != 0 && value23 < u32(object10->field_C - value_49 >> 2)) {
                    auto* child_89 = object10->field_8.get();
                    child_89->shipClass_0.address = addressOf(shipClass3);
                    object10->field_8.address = addressOf(&child_89->field_4);
                }
                else {
                    auto* child_810 = object10->field_8.get();
                    checked::checkIteratorRange(value_49, addressOf(child_810));
                    exe::function_441F30(object10, &local.field_444, object10, child_810, &local.field_10C);
                }
                exe::LuaObject_IterateNext(&local.field_44, &local.field_B4, &local.field_DC);
                isNil6 = exe::LuaObject_IsUnbound(&local.field_B4);
            }
        }
        exe::LuaObject_Destruct(&local.field_44, exe::LuaObject_Destruct(&local.field_B4, exe::LuaObject_Destruct(&local.field_DC, isNil6)));
    }
    struct { LuaObject part; u8 rest[16]; } luaObject17_{};
    LuaObject& luaObject17 = luaObject17_.part;
    exe::LuaObject_Destruct(&luaObject17, exe::LuaObject_Assign(&local.field_C.field_4, exe::LuaObject_GetByName(luaObject, &luaObject17, kText_InnerExplosionEfx)));
    if (exe::LuaObject_IsNil(&local.field_C.field_4) == 0) {
        exe::LuaObject_Construct(&local.field_1D4);
        exe::LuaObject_Construct(&local.field_210);
        exe::LuaObject_IterateFirst(&local.field_C.field_4, &local.field_1D4, &local.field_210);
        s32 isUnbound3 = exe::LuaObject_IsUnbound(&local.field_1D4);
        Object_16* object11 = pointer<Object_16>(value + 2004);
        RefCountedPointerVector* refCountedPointerVector2 = pointer<RefCountedPointerVector>(value + 2020);
        while (u8(isUnbound3) == 0) {
            const s32 integer9 = exe::LuaObject_GetInteger(&local.field_210);
            const s32 value_410 = object11->field_4;
            local.field_0 = integer9;
            const u32 value24 = value_410 != 0 ? u32(s32(object11->field_8.address) - value_410 >> 2) : 0u;
            if (value_410 != 0 && value24 < u32(object11->field_C - value_410 >> 2)) {
                auto* child_811 = object11->field_8.get();
                child_811->field_0 = integer9;
                object11->field_8.address = addressOf(&child_811->field_4);
            }
            else {
                auto* child_812 = object11->field_8.get();
                checked::checkIteratorRange(value_410, addressOf(child_812));
                exe::function_441F30(object11, &local.field_40C, object11, child_812, &local);
            }
            exe::RefCountedPointerVector_PushBack(refCountedPointerVector2, exe::EffectHandle_Acquire(&local.field_C, exe::LuaObject_GetInteger(&local.field_210), 1));
            const s32 value_08 = local.field_C.field_0;
            if (value_08 != 0) {
                letGo(pointer<void>(value_08));
                local.field_C.field_0 = 0;
            }
            exe::LuaObject_IterateNext(&local.field_C.field_4, &local.field_1D4, &local.field_210);
            isUnbound3 = exe::LuaObject_IsUnbound(&local.field_1D4);
        }
        exe::LuaObject_Destruct(&local.field_1D4, exe::LuaObject_Destruct(&local.field_210, isUnbound3));
    }
    struct { LuaObject part; u8 rest[16]; } luaObject19_{};
    LuaObject& luaObject19 = luaObject19_.part;
    exe::LuaObject_Destruct(&luaObject19, exe::LuaObject_Assign(&local.field_C.field_4, exe::LuaObject_GetByName(luaObject, &luaObject19, kText_StructuralDamageEfx)));
    if (exe::LuaObject_IsNil(&local.field_C.field_4) == 0) {
        exe::LuaObject_Construct(&local.field_1FC);
        exe::LuaObject_Construct(&local.field_274);
        exe::LuaObject_IterateFirst(&local.field_C.field_4, &local.field_1FC, &local.field_274);
        s32 isUnbound4 = exe::LuaObject_IsUnbound(&local.field_1FC);
        RefCountedPointerVector* refCountedPointerVector3 = pointer<RefCountedPointerVector>(value + 2036);
        while (u8(isUnbound4) == 0) {
            exe::RefCountedPointerVector_PushBack(refCountedPointerVector3, exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(&local.field_274), 1));
            const s32 value_09 = effectHandle.field_0;
            if (value_09 != 0) {
                local.field_0 = value_09;
                if (call<s32>(imported(kImport_InterlockedDecrement), 0, {value_09 + 4}) == 0) callVirtual(pointer<void>(local.field_0), 0);
                effectHandle.field_0 = 0;
            }
            exe::LuaObject_IterateNext(&local.field_C.field_4, &local.field_1FC, &local.field_274);
            isUnbound4 = exe::LuaObject_IsUnbound(&local.field_1FC);
        }
        exe::LuaObject_Destruct(&local.field_1FC, exe::LuaObject_Destruct(&local.field_274, isUnbound4));
    }
    struct { LuaObject part; u8 rest[16]; } luaObject22_{};
    LuaObject& luaObject22 = luaObject22_.part;
    exe::LuaObject_Destruct(&luaObject22, exe::LuaObject_Assign(&local.field_C.field_4, exe::LuaObject_GetByName(luaObject, &luaObject22, kText_HackShipRotationAdd)));
    auto* singleton4 = exe::GameSettings_GetSingleton(0);
    trafficRecord.field_4C = bitsOf(singleton4->field_238);
    pointer<ShipClass>(value)->field_798 = exe::LuaReference_GetFloatOrDefault(&local.field_C.field_4, trafficRecord.field_4C);
    struct { LuaObject part; u8 rest[16]; } luaObject21_{};
    LuaObject& luaObject21 = luaObject21_.part;
    exe::LuaObject_Destruct(&luaObject21, exe::LuaObject_Assign(&local.field_C.field_4, exe::LuaObject_GetByName(luaObject, &luaObject21, kText_HackShipHeightAdd)));
    auto* singleton5 = exe::GameSettings_GetSingleton(0);
    trafficRecord.field_4C = bitsOf(singleton5->field_23C);
    pointer<ShipClass>(value)->field_79C = exe::LuaReference_GetFloatOrDefault(&local.field_C.field_4, trafficRecord.field_4C);
    const s32 integerOrDefault4 = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, &local.field_564, kText_CapturePower), 10);
    pointer<ShipClass>(value)->repairGoods = float(integerOrDefault4);
    exe::LuaObject_Destruct(&local.field_6C, exe::LuaObject_Destruct(&local.field_3B4, exe::LuaObject_Destruct(&local.field_3C8, exe::LuaObject_Destruct(&local.field_1AC, exe::LuaObject_Destruct(&local.field_288, exe::LuaObject_Destruct(&local.field_378, exe::LuaObject_Destruct(&local.field_2C4, exe::LuaObject_Destruct(&local.field_29C, exe::LuaObject_Destruct(&local.field_24C, exe::LuaObject_Destruct(&local.field_224, exe::LuaObject_Destruct(&local.field_184, exe::LuaObject_Destruct(&local.field_350, exe::LuaObject_Destruct(&local.field_328, exe::LuaObject_Destruct(&local.field_C.field_4, exe::LuaObject_Destruct(&local.field_564, integerOrDefault4)))))))))))))));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipClass_ReadLuaFields), "lanec_script", "ShipClass_ReadLuaFields", GAME_MEMBER(ShipClass_ReadLuaFields)},
};
const bool installed = install(rows);
}  // namespace
}
