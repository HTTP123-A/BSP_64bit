// xships48f4e0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships48f4e0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xships48f4e0 {
namespace {
// 48F4E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_48F4E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word10 = esi;
    esi = ecx;
    { const u32 left = memory<u32>(esi), right = 0, result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi + 8);
    word14 = edi;
    word8 = eax;
    word4 = ecx;
    if (!zero) goto at48F4FF;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_48F4E0 + 0x1F);  // LIBCRT_unmatched_00bf6713
at48F4FF:
    eax = arg2;
    edx = memory<u32>(esi);
    eax = 0 - eax;
    word18 = eax;
    ecx = entry - 0xC;
    wordC = edx;
    enter(c, entry - 0x18, game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, game::exe::fn::shared::fn_48F4E0 + 0x35);  // STL_BitIterator_Advance_0048D3B0
    esi = arg1;
    edi = wordC;
    { const u32 result = u32(edi); zero = result == 0; }
    ecx = word8;
    edx = word4;
    memory<u32>(esi) = 0;
    memory<u32>(esi + 4) = ecx;
    memory<u32>(esi + 8) = edx;
    if (!zero) goto at48F53A;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_48F4E0 + 0x5A);  // LIBCRT_unmatched_00bf6713
at48F53A:
    memory<u32>(esi) = edi;
    edi = word14;
    eax = esi;
    esi = word10;
    c.esp = entry + 0xC; return;
}

// 4916A0
Object_35* STL_BitVector_CopyBackward(Object_35* object, u32, u32* to, u32 arg4, s32 arg5, u32* to2, u32 arg7, s32 arg8, u32* to3, u32 arg10) {
    while (to != to2 || arg4 != arg7) {
        if (arg7 == 0u) {
            checked::checkIterator(arg5 && to2);
            const u32 sourceFirst = at<u32>(u32(arg5), 8);
            checked::checkIteratorRange(sourceFirst, at<u32>(u32(arg5), 12));
            checked::checkIterator(addressOf(to2) > sourceFirst);
            to2 = advance(to2, -4);
            arg7 = 31u;
        }
        else {
            --arg7;
        }
        checked::checkIterator(arg5 != 0);
        if (arg10 == 0u) {
            checked::checkIterator(arg8 && to3);
            const u32 destinationFirst = at<u32>(u32(arg8), 8);
            checked::checkIteratorRange(destinationFirst, at<u32>(u32(arg8), 12));
            checked::checkIterator(addressOf(to3) > destinationFirst);
            to3 = advance(to3, -4);
            arg10 = 31u;
        }
        else {
            --arg10;
        }
        checked::checkIterator(arg8 != 0);
        checked::checkIterator(arg5 && to2);
        const u32 sourceFirst = at<u32>(u32(arg5), 8);
        checked::checkIteratorRange(sourceFirst, at<u32>(u32(arg5), 12));
        checked::checkIterator((u32(s32(addressOf(to2) - sourceFirst) >> 2) << 5) + arg7 < at<u32>(u32(arg5), 0));
        if (!(*to2 & (1u << s32(arg7 & 0x1Fu)))) {
            checked::checkIterator(arg8 && to3);
            const u32 destinationFirst = at<u32>(u32(arg8), 8);
            checked::checkIteratorRange(destinationFirst, at<u32>(u32(arg8), 12));
            checked::checkIterator((u32(s32(addressOf(to3) - destinationFirst) >> 2) << 5) + arg10 < at<u32>(u32(arg8), 0));
            *to3 = *to3 & ~s32(1u << s32(arg10 & 0x1Fu));
        }
        else {
            checked::checkIterator(arg8 && to3);
            const u32 destinationFirst = at<u32>(u32(arg8), 8);
            checked::checkIteratorRange(destinationFirst, at<u32>(u32(arg8), 12));
            checked::checkIterator((u32(s32(addressOf(to3) - destinationFirst) >> 2) << 5) + arg10 < at<u32>(u32(arg8), 0));
            *to3 = *to3 | (1u << s32(arg10 & 0x1Fu));
        }
    }
    object->field_0 = 0;
    object->field_4.address = addressOf(to3);
    object->field_8 = arg10;
    checked::checkIterator(arg8 != 0);
    object->field_0 = arg8;
    return object;
}

// 5540C0
void STL_InputDeviceIterator_Next(Object_49* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    auto* child_4 = self->field_4.get();
    checked::checkIterator(child_4->field_99 == 0);
    auto* child_8 = child_4->field_8.get();
    if (child_8->field_99 != 0) {
        auto* child_42 = child_4->field_4.get();
        if (child_42->field_99 == 0) {
            while (self->field_4.get() == child_42->field_8.get()) {
                self->field_4.address = addressOf(child_42);
                child_42 = child_42->field_4.get();
                if (child_42->field_99 != 0) break;
            }
        }
        self->field_4.address = addressOf(child_42);
        return;
    }
    auto* child_0 = child_8->field_0.get();
    if (child_0->field_99 == 0) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            if (child_02->field_99 != 0) break;
            child_0 = child_02;
        }
    }
    else {
        child_0 = child_8;
    }
    self->field_4.address = addressOf(child_0);
}

// 558280
// to polish: 4 places without a name
String* STL_StringSensitivityPair_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    at<s32>(self, 8) = at<s32>(string, 8);
    exe::STL_CheckedWordVector_CopyConstruct(advance(self, 12), advance(string, 12));
    return self;
}

// 558310
void STL_StringWordVectorTree_DestroySubtree_N28(s32 value, Object_52* object) {
    if (object->field_25 == 0) {
        for (;;) {
            exe::STL_StringWordVectorTree_DestroySubtree_N28(value, object->field_8);
            const s32 value_18 = object->field_18;
            auto* child_0 = object->field_0.get();
            if (value_18 != 0) exe::free(value_18);
            object->field_18 = 0;
            object->field_1C = 0;
            object->field_20 = 0;
            object->field_C.destroy();
            exe::free(object);
            if (child_0->field_25 != 0) break;
            object = child_0;
        }
    }
}

// 558420
void STL_StringBitVectorTree_DestroySubtree_N2C(s32 value, Object_53* object) {
    if (object->field_29 == 0) {
        for (;;) {
            exe::STL_StringBitVectorTree_DestroySubtree_N2C(value, object->field_8);
            auto* child_0 = object->field_0.get();
            object->field_14 = 0;
            const s32 value_1C = object->field_1C;
            if (value_1C != 0) exe::free(value_1C);
            object->field_1C = 0;
            object->field_20 = 0;
            object->field_24 = 0;
            object->field_C.destroy();
            exe::free(object);
            if (child_0->field_29 != 0) break;
            object = child_0;
        }
    }
}

// 59E690
void HudMapIconArray_Reserve(HudMapIconArray* self, s32 arg1) {
    auto* child_0 = self->field_0.get();
    const s32 value = !child_0 ? 0 : child_0->field_8;
    if (arg1 <= value) {
        child_0->field_8 = arg1;
        return;
    }
    auto* new_ = exe::operator_new(arg1 * 4 + 24);
    auto* child_02 = self->field_0.get();
    const s32 value2 = addressOf(advance(new_, 24)) & 0xFFFFFFF0u;
    if (child_02) {
        const s32 value_8 = child_02->field_8;
        if (value_8 != 0) std::memcpy(pointer<void>(value2), pointer<void>(child_02->field_0), u32(value_8 * 4));
    }
    new_->field_0 = value2;
    auto* child_03 = self->field_0.get();
    const s32 value3 = !child_03 ? 0 : child_03->field_4;
    new_->field_4 = value3;
    new_->field_8 = arg1;
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
}

// 6A3100
// to polish: 2 places without a name
String* STL_StringControllerNamesPair_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::STL_IntStringTree_CopyConstruct_N1C(advance(self, 8), advance(string, 8));
    return self;
}

// 6E56F0
// to polish: 8 places without a name
void MBombPlatform_Tick(MBombPlatform* self, s32 extra, float x1) {
    exe::Gun_FixedStepTick(self, x1);
    auto* plane_E0 = self->plane_E0.get();
    if (plane_E0 && plane_E0->inWorld != 0 && plane_E0->dead == 0 && plane_E0->dying == 0 && plane_E0->removed == 0) {
        BombProjectile* bombProjectile_44 = pointer<BombProjectile>(at<s32>(self, -712));
        while (bombProjectile_44) {
            if (callVirtual<bool>(bombProjectile_44, 23 /* IsKindOf */, {49})) exe::BombProjectile_SetVisible(bombProjectile_44, 0);
            bombProjectile_44 = bombProjectile_44->bombProjectile_44.get();
        }
        const float x_184 = self->field_184;
        if (x_184 > -1.0f) self->field_184 = x_184 - x1;
        if (callVirtual<bool>(self->plane_E0.get(), 121)) {
            call(u32(at<s32>(pointer<u8>(at<s32>(self, -784)), 516)), advance(self, -784), {x1});
        }
        if (self->field_188 != 0 && x1 > 0.0f && 0.0f > self->field_184) {
            auto* session = as<Session>(advance(self, -784));
            if (!call<bool>(u32(at<s32>(pointer<u8>(at<s32>(self, -784)), 464)), session, {1})) {
                if (self->field_A8 != 0 || self->field_174 <= 0) self->field_188 = 0;
            }
            else {
                auto* plane_E02 = self->plane_E0.get();
                s32 dropAttitudeGate{};
                if (plane_E02 && callVirtual<bool>(plane_E02, 23, {15})) {
                    auto* atGrow = exe::TMPL_RefPtrArray_AtGrow(self->plane_E0->field_538 + 148, extra, self->field_7C);
                    dropAttitudeGate = exe::Plane_DropAttitudeGate(self->plane_E0, (*atGrow)->field_E);
                }
                else {
                    dropAttitudeGate = callVirtual<s32>(self->plane_E0.get(), 122, {self->field_E8->field_34});
                    self->field_188 = 0;
                }
                if (u8(dropAttitudeGate) != 0) {
                    struct { GunFireMessage part; u8 rest[30]; } gunFireMessage_{};
                    GunFireMessage& gunFireMessage = gunFireMessage_.part;
                    exe::Session_RouteMessage(session, exe::GunFireMessage_Construct(&gunFireMessage, 0), 1, 0);
                    self->field_184 = self->field_E4->field_E0;
                }
            }
        }
    }
}

// 7313E0
// to polish: long
void GunClass_ReadBulletLuaFields(GunClass* self, s32 arg1) {
    EffectHandle effectHandle{};
    effectHandle.field_0 = arg1;
    const s32 value_0 = effectHandle.field_0;
    struct { LuaObject part; u8 rest[12]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_GetByName(value_0, &luaObject3, kText_Wind);
    float x_0{};
    if (!exe::LuaObject_IsNil(&luaObject3)) {
        effectHandle.field_0 = bitsOf(exe::LuaObject_GetNumber(&luaObject3));
        x_0 = floatOf(effectHandle.field_0);
    }
    else {
        x_0 = 0.1f;
    }
    self->field_8 = x_0;
    struct { LuaObject part; u8 rest[12]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    self->field_4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(value_0, &luaObject2, kText_Throw));
    exe::LuaObject_Destruct(&luaObject2, 0);
    const s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(value_0, &luaObject2, kText_Ammo));
    self->field_20 = integer;
    exe::LuaObject_Destruct(&luaObject2, integer);
    const s32 integer2 = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(value_0, &luaObject2, kText_TracerRatio));
    self->field_24 = integer2;
    exe::LuaObject_Destruct(&luaObject2, integer2);
    const s32 value = s32(exe::LuaObject_GetNumber(exe::LuaObject_GetByName(value_0, &luaObject2, kText_TracerRatio)));
    self->field_24 = value;
    exe::LuaObject_Destruct(&luaObject2, value);
    struct { LuaObject part; u8 rest[12]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_GetByName(value_0, &luaObject, kText_ReloadTime);
    if (!exe::LuaObject_IsNumber(&luaObject)) {
        self->field_28 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, 1));
        exe::LuaObject_Destruct(&luaObject2, 0);
        self->field_2C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, 2));
        exe::LuaObject_Destruct(&luaObject2, 0);
    }
    else {
        effectHandle.field_0 = bitsOf(exe::LuaObject_GetNumber(&luaObject));
        const float x_02 = floatOf(effectHandle.field_0);
        self->field_2C = x_02;
        self->field_28 = x_02;
    }
    self->field_30 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(value_0, &luaObject2, kText_BarrelDelayTime));
    exe::LuaObject_Destruct(&luaObject2, 0);
    auto* child_C = self->field_C.get();
    if (child_C) {
        letGo(child_C);
        self->field_C.address = 0;
    }
    self->field_C.address = 0;
    exe::LuaObject_GetByName(value_0, &luaObject2, kText_FireEfx);
    s32 isInteger = exe::LuaObject_IsInteger(&luaObject2);
    s32 global_CE2220{};
    if (u8(isInteger) == 0) {
        global_CE2220 = g_CE2220;
    }
    else {
        auto* acquire = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(&luaObject2), 1);
        auto* acquire2 = (*acquire).get();
        auto* child_C2 = self->field_C.get();
        if (child_C2 != acquire2) {
            self->field_C.address = addressOf(acquire2);
            hold(acquire2);
            if (child_C2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_C2->field_4}) == 0) callVirtual(child_C2, 0);
        }
        const s32 value_02 = effectHandle.field_0;
        global_CE2220 = g_CE2220;
        if (value_02 == 0) {
            isInteger = value_02;
        }
        else {
            isInteger = call<s32>(u32(global_CE2220), 0, {value_02 + 4});
            if (isInteger == 0) isInteger = callVirtual<s32>(pointer<void>(value_02), 0);
        }
    }
    exe::LuaObject_Destruct(&luaObject2, isInteger);
    auto* child_10 = self->field_10.get();
    if (child_10) {
        if (call<s32>(u32(global_CE2220), 0, {&child_10->field_4}) == 0) callVirtual(child_10, 0);
        self->field_10.address = 0;
    }
    self->field_10.address = 0;
    exe::LuaObject_GetByName(value_0, &luaObject2, kText_ContFireEfx);
    s32 isInteger2 = exe::LuaObject_IsInteger(&luaObject2);
    if (u8(isInteger2) != 0) {
        auto* acquire3 = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(&luaObject2), 1);
        auto* acquire32 = (*acquire3).get();
        auto* child_102 = self->field_10.get();
        if (child_102 != acquire32) {
            self->field_10.address = addressOf(acquire32);
            hold(acquire32);
            if (child_102 && call<s32>(u32(global_CE2220), 0, {&child_102->field_4}) == 0) callVirtual(child_102, 0);
        }
        const s32 value_03 = effectHandle.field_0;
        if (value_03 == 0) {
            isInteger2 = value_03;
        }
        else {
            isInteger2 = call<s32>(u32(global_CE2220), 0, {value_03 + 4});
            if (isInteger2 == 0) isInteger2 = callVirtual<s32>(pointer<void>(value_03), 0);
        }
    }
    exe::LuaObject_Destruct(&luaObject2, isInteger2);
    auto* child_14 = self->field_14.get();
    if (child_14) {
        if (call<s32>(u32(global_CE2220), 0, {&child_14->field_4}) == 0) callVirtual(child_14, 0);
        self->field_14.address = 0;
    }
    self->field_14.address = 0;
    exe::LuaObject_GetByName(value_0, &luaObject2, kText_FireRumble);
    s32 isNil = exe::LuaObject_IsNil(&luaObject2);
    if (u8(isNil) == 0) {
        auto* acquire4 = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(&luaObject2), 1);
        auto* acquire42 = (*acquire4).get();
        auto* child_142 = self->field_14.get();
        if (child_142 != acquire42) {
            self->field_14.address = addressOf(acquire42);
            hold(acquire42);
            if (child_142 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_142->field_4}) == 0) callVirtual(child_142, 0);
        }
        const s32 value_04 = effectHandle.field_0;
        if (value_04 == 0) {
            isNil = value_04;
        }
        else {
            isNil = call<s32>(imported(kImport_InterlockedDecrement), 0, {value_04 + 4});
            if (isNil == 0) isNil = callVirtual<s32>(pointer<void>(value_04), 0);
        }
    }
    exe::LuaObject_Destruct(&luaObject2, isNil);
    auto* child_18 = self->field_18.get();
    if (child_18) {
        letGo(child_18);
        self->field_18.address = 0;
    }
    self->field_18.address = 0;
    exe::LuaObject_GetByName(value_0, &luaObject2, kText_ContFireRumble);
    s32 isNil2 = exe::LuaObject_IsNil(&luaObject2);
    if (u8(isNil2) == 0) {
        auto* acquire5 = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(&luaObject2), 1);
        auto* acquire52 = (*acquire5).get();
        auto* child_182 = self->field_18.get();
        if (child_182 != acquire52) {
            self->field_18.address = addressOf(acquire52);
            hold(acquire52);
            if (child_182 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_182->field_4}) == 0) callVirtual(child_182, 0);
        }
        const s32 value_05 = effectHandle.field_0;
        if (value_05 == 0) {
            isNil2 = value_05;
        }
        else {
            isNil2 = call<s32>(imported(kImport_InterlockedDecrement), 0, {value_05 + 4});
            if (isNil2 == 0) isNil2 = callVirtual<s32>(pointer<void>(value_05), 0);
        }
    }
    exe::LuaObject_Destruct(&luaObject2, isNil2);
    self->field_1C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(value_0, &luaObject2, kText_PlayerCameraShake), 0);
    exe::LuaObject_Destruct(&luaObject2, 0);
    auto* orCreate = exe::BulletClass_GetOrCreate(&effectHandle, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(value_0, &luaObject2, kText_Bullet)));
    auto* orCreate2 = (*orCreate).get();
    auto* child_34 = self->field_34.get();
    if (child_34 != orCreate2) {
        self->field_34.address = addressOf(orCreate2);
        hold(orCreate2);
        if (child_34 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_34->field_4}) == 0) callVirtual(child_34, 0);
    }
    const s32 value_06 = effectHandle.field_0;
    s32 result{};
    if (value_06 == 0) {
        result = value_06;
    }
    else {
        result = call<s32>(imported(kImport_InterlockedDecrement), 0, {value_06 + 4});
        if (result == 0) result = callVirtual<s32>(pointer<void>(value_06), 0);
        effectHandle.field_0 = 0;
    }
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, result)));
}

// 7327B0
// to polish: 64 places without a name
void GunClass_ReadLuaFields(GunDescriptor* self, s32 arg1) {
    exe::GunClass_ReadLuaExplosionEfx(self, arg1);
    String string{};
    struct { String part; u8 rest[100]; } string2_{};
    String& string2 = string2_.part;
    exe::LuaObject_Destruct(advance(&string2, 88), exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_GetByName(arg1, advance(&string2, 88), kText_Function))));
    auto* characters = string.characters.get();
    if (characters && exe::stricmp(characters, kText_PLANEGUN) == 0) {
        self->field_80 = 0;
    }
    else if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_AAMACHINEGUN)) {
        if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_LIGHTARTILLERY)) {
            if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_MEDIUMARTILLERY)) {
                if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_HEAVYARTILLERY)) {
                    if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_FLAK)) {
                        if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_LIGHTARTILLERYFLAK)) {
                            if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_TORPEDO)) {
                                if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_DEPTHCHARGE)) {
                                    if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_DEPTHCHARGELAUNCHER)) {
                                        if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_BOMBPLATFORM)) {
                                            if (exe::NativeString_EqualsCStringInsensitive(&string, kText_CATAPULT)) self->field_80 = 11;
                                        }
                                        else {
                                            self->field_80 = 10;
                                        }
                                    }
                                    else {
                                        self->field_80 = 9;
                                    }
                                }
                                else {
                                    self->field_80 = 8;
                                }
                            }
                            else {
                                self->field_80 = 7;
                            }
                        }
                        else {
                            self->field_80 = 6;
                        }
                    }
                    else {
                        self->field_80 = 5;
                    }
                }
                else {
                    self->field_80 = 4;
                }
            }
            else {
                self->field_80 = 3;
            }
        }
        else {
            self->field_80 = 2;
        }
    }
    else {
        self->field_80 = 1;
    }
    const bool booleanOrDefault = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(arg1, advance(&string2, 48), kText_ReflectionEnable), 0);
    self->field_85 = booleanOrDefault;
    exe::LuaObject_Destruct(advance(&string2, 48), booleanOrDefault);
    const bool booleanOrDefault2 = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(arg1, advance(&string2, 48), kText_ShadowCastEnable), 1);
    self->field_84 = booleanOrDefault2;
    exe::LuaObject_Destruct(advance(&string2, 48), booleanOrDefault2);
    self->field_88 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(arg1, advance(&string2, 48), kText_HorzRotSpeed), 0);
    exe::LuaObject_Destruct(advance(&string2, 48), 0);
    self->field_8C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(arg1, advance(&string2, 48), kText_VertRotSpeed), 0);
    exe::LuaObject_Destruct(advance(&string2, 48), 0);
    self->field_90 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(arg1, advance(&string2, 48), kText_SlowRotLimit), 0);
    exe::LuaObject_Destruct(advance(&string2, 48), 0);
    const s32 integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(arg1, advance(&string2, 48), kText_OneTimeBulletAmount), 1);
    self->field_CC = integerOrDefault;
    exe::LuaObject_Destruct(advance(&string2, 48), integerOrDefault);
    self->field_D0 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(arg1, advance(&string2, 48), kText_MultiBulletConeAngle), 0);
    exe::LuaObject_Destruct(advance(&string2, 48), 0);
    exe::LuaObject_GetByName(arg1, advance(&string2, 68), kText_LoadedBulletMesh);
    if (!exe::LuaObject_IsString(advance(&string2, 68))) {
        self->field_C8 = 0;
    }
    else {
        exe::NativeString_Assign(&string2, exe::LuaObject_GetString(advance(&string2, 68)));
        self->field_C8 = exe::Resource_LoadWithGameFactory(&string2);
        string2.destroy();
    }
    const bool booleanOrDefault3 = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(arg1, advance(&string2, 48), kText_AimFeedback), 0);
    self->field_94 = booleanOrDefault3;
    exe::LuaObject_Destruct(advance(&string2, 48), booleanOrDefault3);
    const bool booleanOrDefault4 = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(arg1, advance(&string2, 48), kText_AddsSpeed), 0);
    self->field_95 = booleanOrDefault4;
    exe::LuaObject_Destruct(advance(&string2, 48), booleanOrDefault4);
    exe::LuaObject_GetByName(arg1, advance(&string2, 8), kText_Bullet);
    exe::LuaObject_Construct(advance(&string2, 28));
    exe::LuaObject_Construct(advance(&string2, 48));
    s32 isNil = exe::LuaObject_IsNil(advance(&string2, 8));
    if (u8(isNil) == 0) {
        exe::LuaObject_IterateFirst(advance(&string2, 8), advance(&string2, 28), advance(&string2, 48));
        isNil = exe::LuaObject_IsUnbound(advance(&string2, 28));
        while (u8(isNil) == 0) {
            const s32 value_78 = self->field_78;
            exe::GunRecordArray_Resize(&self->field_74, value_78 + 1);
            exe::GunClass_ReadBulletLuaFields(self->field_74.field_0 + value_78 * 72, advance(&string2, 48));
            exe::LuaObject_IterateNext(advance(&string2, 8), advance(&string2, 28), advance(&string2, 48));
            isNil = exe::LuaObject_IsUnbound(advance(&string2, 28));
        }
    }
    exe::LuaObject_Destruct(advance(&string2, 8), exe::LuaObject_Destruct(advance(&string2, 28), exe::LuaObject_Destruct(advance(&string2, 48), isNil)));
    exe::LuaObject_GetByName(arg1, advance(&string2, 8), kText_BarrelRecoil);
    s32 isNil2 = exe::LuaObject_IsNil(advance(&string2, 8));
    if (u8(isNil2) == 0) {
        self->field_A8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string2, 8), advance(&string2, 48), kText_BackSpeedStart));
        exe::LuaObject_Destruct(advance(&string2, 48), 0);
        self->field_AC = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string2, 8), advance(&string2, 48), kText_BackSpeedFact));
        exe::LuaObject_Destruct(advance(&string2, 48), 0);
        self->field_B0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string2, 8), advance(&string2, 48), kText_DistMax));
        exe::LuaObject_Destruct(advance(&string2, 48), 0);
        self->field_B4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string2, 8), advance(&string2, 48), kText_FrontSpeedStart));
        isNil2 = exe::LuaObject_Destruct(advance(&string2, 48), 0);
    }
    else {
        self->field_B0 = 0.0f;
    }
    exe::LuaObject_Destruct(advance(&string2, 8), isNil2);
    exe::LuaObject_GetByName(arg1, advance(&string2, 48), kText_OverHeat);
    s32 isNil3 = exe::LuaObject_IsNil(advance(&string2, 48));
    if (u8(isNil3) == 0) {
        self->field_D4 = 1.0f / exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string2, 48), advance(&string2, 28), kText_HeatUpTime));
        exe::LuaObject_Destruct(advance(&string2, 28), 0);
        self->field_D8 = 1.0f / exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string2, 48), advance(&string2, 28), kText_CoolDownTime));
        isNil3 = exe::LuaObject_Destruct(advance(&string2, 28), 0);
    }
    else {
        self->field_D4 = 0.0f;
        self->field_D8 = 0.0f;
    }
    exe::LuaObject_Destruct(advance(&string2, 68), exe::LuaObject_Destruct(advance(&string2, 48), isNil3));
    string.destroy();
}

// 787E90
void function_787E90(Object_51* self, s32 i, s32* to, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) self->field_0 = *to;
        self = advance(self, 4);
    }
}

// 7B9FB0
s32 function_7B9FB0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 16u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 16)));
}

// 7C4220
// to polish: 4 places without a name
void STL_UninitCopy_7C4220(Object_21* object, Object_21* object2, Object_22* object3) {
    auto* object4 = as<Object_23>(advance(object, 12));
    while (object != object2) {
        auto* child_0 = object3->field_0.get();
        auto* child_02 = object->field_0.get();
        if (child_02 != child_0) {
            object->field_0.address = addressOf(child_0);
            hold(child_0);
            if (child_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_02->field_4}) == 0) callVirtual(child_02, 0);
        }
        object = advance(object, 16);
        at<float>(object4, -8) = object3->field_4;
        object4 = advance(object4, 16);
        at<float>(object4, -20) = object3->field_8;
        at<float>(object4, -16) = object3->field_C;
    }
}

// 7CCDD0
void function_7CCDD0(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitCopy(arg1, arg2, arg3);
}

// 7CCF10
// to polish: 6 places without a name
Object_26* STL_UninitCopy_7CCF10(Object_25* self, Object_25* object, Object_26* object2, u32, u32, u32) {
    auto* object3 = as<Object_27>(advance(object2, 12));
    auto* object4 = as<Object_28>(advance(self, 12));
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0.address = 0;
            auto* child_0 = self->field_0.get();
            if (child_0) {
                object2->field_0.address = addressOf(child_0);
                hold(child_0);
            }
            at<float>(object3, -8) = at<float>(object4, -8);
            at<float>(object3, -4) = at<float>(object4, -4);
            object3->field_0 = object4->field_0;
        }
        object2 = advance(object2, 16);
        object3 = advance(object3, 16);
        self = advance(self, 16);
        object4 = advance(object4, 16);
    }
}

// 7CF770
void STL_Vector_InsertN(Object_30* self, u32, s32 arg2, u32 arg3, Object_31* object) {
    auto* child_0 = object->field_0.get();
    Object_32 local{};
    local.field_14.address = addressOf(self);
    local.field_0.address = 0;
    if (child_0) {
        local.field_0.address = addressOf(child_0);
        hold(child_0);
    }
    local.field_4 = object->field_4;
    local.field_8 = object->field_8;
    local.field_C = object->field_C;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 == 0 ? 0u : u32(self->field_C - value_4 >> 4);
    if (arg3 != 0u) {
        const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_7CDB00();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            local.field_10 = value_8;
            if (u32(value_8 - arg2 >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::function_7CF350(self, value5, value_8, value_8);
                exe::function_7CCDD0(arg2, value5, local.field_10);
                exe::STL_UninitCopy_7C4220(arg2, value4 + arg2, &local);
            }
            else {
                const s32 value6 = arg3 * 16;
                exe::function_7CF350(self, arg2, value_8, value6 + arg2);
                const s32 value_82 = self->field_8;
                exe::function_7CDE40(self, value_82, s32(arg3) - (value_82 - arg2 >> 4), &local);
                self->field_8 += value6;
                exe::STL_UninitCopy_7C4220(arg2, self->field_8 - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(16)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            const s32 result = exe::function_7B9FB0(bad_alloc_std);
            const s32 value_42 = self->field_4;
            part<u8>(local.field_10, 0) = 0;
            const s32 result2 = exe::function_7CDE40(self, exe::STL_UninitCopy_7CCF10(value_42, arg2, result, self, result, local.field_10), arg3, &local);
            const s32 value_83 = self->field_8;
            part<u8>(local.field_10, 0) = 0;
            exe::STL_UninitCopy_7CCF10(arg2, value_83, result2, self, result2, local.field_10);
            const s32 value_43 = self->field_4;
            const s32 value10 = value_43 != 0 ? self->field_8 - value_43 >> 4 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_43 != 0) {
                exe::STL_DestroyRange(value_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 16 + result;
            self->field_8 = value11 * 16 + result;
            self->field_4 = result;
        }
    }
    auto* child_02 = local.field_0.get();
    if (child_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_02->field_4}) == 0) {
        callVirtual(local.field_0.get(), 0);
    }
}

// 8E7EB0
void STL_List_Clear(Object_46* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            child_0->field_8 = 0;
            child_0->field_28.destroy();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 93A940
Object_2* function_93A940(Object_1* self, Object_2* object) {
    const s32 value_8 = self->field_8;
    const u32 first = at<u32>(self, 4);
    object->field_0.address = 0;
    checked::checkIteratorRange(first, value_8);
    object->field_0.address = addressOf(self);
    object->field_4 = value_8;
    return object;
}

// 93AC30
void NativeString_ReleaseStorage(String* self) {
    as<String>(&self->characters)->destroy();
}

// 93BED0
// to polish: 6 places without a name, block left with break
void ShipSystems_RollComponentFailure(ShipSystems* self, Object_5* object, float x2) {
    const s32 value_1FE4 = g_E188A8->field_1FE4;
    if (value_1FE4 == 0 || value_1FE4 == 1) {
        const s32 value_34 = object->field_34;
        if (value_34 != -1) {
            auto* damageSection = exe::UnitTickableEntity_FindDamageSection(self->unitTickableEntity_0, object->field_30, value_34);
            if (damageSection) {
                float x{};
                do {
                    auto* damageSection2 = (*damageSection).get();
                    const float x_28 = damageSection2->field_28;
                    if (!(0.0f > x_28)) {
                        const float x_2C = damageSection2->field_2C;
                        if (!(0.0f > x_2C)) {
                            x = x_28 * x2 / x_2C;
                            break;
                        }
                    }
                    auto* singleton = exe::GameSettings_GetSingleton(0);
                    auto* singleton2 = exe::GameSettings_GetSingleton(0);
                    x = singleton->field_3DC * x2 / singleton2->field_3E0;
                } while (false);
                if (!(exe::Random_UniformFloatRange(1, 0, 1.0f) > x)) {
                    const s32 value_30 = object->field_30;
                    auto* failureRowByKind = exe::ShipGlobals_FindFailureRowByKind(exe::GameSettings_GetSingleton(0), value_30);
                    if (failureRowByKind) {
                        auto* object2 = &self->field_14;
                        const s32 value = addressOf(advance(failureRowByKind, 4));
                        Object_2 local{};
                        auto* result = exe::function_93A940(object2, &local);
                        u32 local2[2]{};
                        auto* result2 = exe::function_93A910(object2, local2);
                        Object_2 local3{};
                        auto* result3 = exe::function_93A940(object2, &local3);
                        u32 local4[2]{};
                        if (!exe::function_93A5D0(exe::named_row_find_iterator(local4, value, result2->field_0, result2->field_4, result->field_0, result->field_4), result3)) {
                            struct { String part; u8 rest[52]; } string_{};
                            String& string = string_.part;
                            string.characters.address = 0;
                            at<s32>(&string, 8) = 0;
                            const s32 value_302 = object->field_30;
                            at<float>(&string, 12) = failureRowByKind->field_C;
                            string.length = value_302;
                            exe::NativeString_AssignHeader(&string.characters, value);
                            const s32 construct = exe::SessionMessage9B_Construct(advance(&string, 16), object->field_30, object->field_34, 1);
                            exe::Session_RouteMessage(self->unitTickableEntity_0, construct, 7, 0);
                            at<s32>(&string, 16) = kTable_SessionMessageRoot;
                            exe::function_93BC30(object2, &string);
                            exe::WarningManager_FireFailure(g_F8A0C4, self->unitTickableEntity_0, &string.characters, at<s32>(&string, 12));
                            exe::MissionScoring_RecordComponentFailure(g_E188A8->missionScoring_21A0, self->unitTickableEntity_0, object, string.length);
                            callVirtual(self->unitTickableEntity_0.get(), 135, {value, object});
                            self->field_44 = 0;
                            exe::NativeString_ReleaseStorage(&string);
                        }
                    }
                }
            }
        }
    }
}

// B7F1B0
// to polish: 3 places without a name
Object_34* STL_ResourceParserMap_ConstructNode(Object_34* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = as<String>(advance(self, 12));
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<s32>(string2, 8) = at<s32>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

// B7F610
s32 STL_ResourceParserMap_AllocateNode(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::STL_ResourceParserMap_ConstructNode(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// BBE490
void CloudInstance_SetAlpha(CloudInstance* self, float alpha) {
    self->field_1D8 = alpha;
}

// BD2FE0
void RandomThreads_RegisterCurrent() {
    auto* object_48 = g_1090AC0.get();
    if (object_48) {
        call(imported(kImport_EnterCriticalSection), 0, {object_48});
        ++object_48->field_18;
    }
    s32 value = 0;
    bool leave = false;
    do {
        if (table_1090AC4[value] == 0) {
            leave = true;
            break;
        }
        ++value;
    } while (value < 10);
    if (!leave) {
        if (!object_48) return;
    }
    else {
        table_1090AC4[value] = call<s32>(imported(kImport_GetCurrentThreadId), 0);
        const s32 value2 = value + 1;
        if (value2 <= g_1090AEC) {
            if (!object_48) return;
        }
        else {
            g_1090AEC = value2;
            if (!object_48) return;
        }
    }
    --object_48->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {object_48});
}

// ---- functions whose arguments come in registers
void enter_6E56F0(Cpu& c) { enterPrivate(c, 1, [&] { return MBombPlatform_Tick(incoming<MBombPlatform*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_48F4E0), "lanec_ships", "sub_48F4E0", enter_48F4E0},
    {EXE_ROW(fn::other::STL_BitVector_CopyBackward_004916A0), "lanec_ships", "STL_BitVector_CopyBackward", GAME_CDECL(STL_BitVector_CopyBackward)},
    {EXE_ROW(fn::camera::STL_InputDeviceIterator_Next_005540C0), "lanec_ships", "STL_InputDeviceIterator_Next", GAME_MEMBER(STL_InputDeviceIterator_Next)},
    {EXE_ROW(fn::ships::STL_StringSensitivityPair_CopyConstruct), "lanec_ships", "STL_StringSensitivityPair_CopyConstruct", GAME_MEMBER(STL_StringSensitivityPair_CopyConstruct)},
    {EXE_ROW(fn::other::STL_StringWordVectorTree_DestroySubtree_N28_0055), "lanec_ships", "STL_StringWordVectorTree_DestroySubtree_N28", GAME_MEMBER(STL_StringWordVectorTree_DestroySubtree_N28)},
    {EXE_ROW(fn::other::STL_StringBitVectorTree_DestroySubtree_N2C_00558), "lanec_ships", "STL_StringBitVectorTree_DestroySubtree_N2C", GAME_MEMBER(STL_StringBitVectorTree_DestroySubtree_N2C)},
    {EXE_ROW(fn::hud::BSP_HudMapIconArray_Reserve), "lanec_ships", "HudMapIconArray_Reserve", GAME_MEMBER(HudMapIconArray_Reserve)},
    {EXE_ROW(fn::ships::STL_StringControllerNamesPair_CopyConstruct), "lanec_ships", "STL_StringControllerNamesPair_CopyConstruct", GAME_MEMBER(STL_StringControllerNamesPair_CopyConstruct)},
    {s32(game::exe::fn::rack::step), "lanec_ships", "MBombPlatform_Tick", enter_6E56F0},
    {EXE_ROW(fn::weapons::BSP_GunClass_ReadBulletLuaFields), "lanec_ships", "GunClass_ReadBulletLuaFields", GAME_MEMBER(GunClass_ReadBulletLuaFields)},
    {EXE_ROW(fn::weapons::BSP_GunClass_ReadLuaFields), "lanec_ships", "GunClass_ReadLuaFields", GAME_MEMBER(GunClass_ReadLuaFields)},
    {EXE_ROW(fn::ships::function_787E90), "lanec_ships", "function_787E90", GAME_REGISTERS(function_787E90)},
    {EXE_ROW(fn::planes::fn_7B9FB0), "lanec_ships", "function_7B9FB0", GAME_MEMBER(function_7B9FB0)},
    {EXE_ROW(fn::app::STL_UninitCopy_007c4220), "lanec_ships", "STL_UninitCopy_7C4220", GAME_CDECL(STL_UninitCopy_7C4220)},
    {EXE_ROW(fn::planes::fn_7CCDD0), "lanec_ships", "function_7CCDD0", GAME_CDECL(function_7CCDD0)},
    {EXE_ROW(fn::app::STL_UninitCopy_007ccf10), "lanec_ships", "STL_UninitCopy_7CCF10", GAME_REGISTERS(STL_UninitCopy_7CCF10)},
    {EXE_ROW(fn::ships::STL_Vector_InsertN), "lanec_ships", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::other::STL_List_Clear_008E7EB0), "lanec_ships", "STL_List_Clear", GAME_MEMBER(STL_List_Clear)},
    {EXE_ROW(fn::ships::fn_93A940), "lanec_ships", "function_93A940", GAME_MEMBER(function_93A940)},
    {EXE_ROW(fn::other::BSP_NativeString_ReleaseStorage_0093ac30), "lanec_ships", "NativeString_ReleaseStorage", GAME_MEMBER(NativeString_ReleaseStorage)},
    {EXE_ROW(fn::shipSystems::rollComponentFailure), "lanec_ships", "ShipSystems_RollComponentFailure", GAME_MEMBER(ShipSystems_RollComponentFailure)},
    {EXE_ROW(fn::files::STL_ResourceParserMap_ConstructNode), "lanec_ships", "STL_ResourceParserMap_ConstructNode", GAME_MEMBER(STL_ResourceParserMap_ConstructNode)},
    {EXE_ROW(fn::ships::STL_ResourceParserMap_AllocateNode), "lanec_ships", "STL_ResourceParserMap_AllocateNode", GAME_STDCALL(STL_ResourceParserMap_AllocateNode)},
    {EXE_ROW(fn::cloudInstance::setAlpha), "lanec_ships", "CloudInstance_SetAlpha", GAME_MEMBER(CloudInstance_SetAlpha)},
    {EXE_ROW(fn::shared::threadBegins), "lanec_ships", "RandomThreads_RegisterCurrent", GAME_STDCALL(RandomThreads_RegisterCurrent)},
};
extern "C" const x32::Fn k3a_004916A0 = GAME_CDECL(STL_BitVector_CopyBackward); extern "C" void k3_004916A0(x32::Cpu& c) { k3a_004916A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B7F1B0 = GAME_MEMBER(STL_ResourceParserMap_ConstructNode); extern "C" void k3_00B7F1B0(x32::Cpu& c) { k3a_00B7F1B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005540C0 = GAME_MEMBER(STL_InputDeviceIterator_Next); extern "C" void k3_005540C0(x32::Cpu& c) { k3a_005540C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00558310 = GAME_MEMBER(STL_StringWordVectorTree_DestroySubtree_N28); extern "C" void k3_00558310(x32::Cpu& c) { k3a_00558310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00558420 = GAME_MEMBER(STL_StringBitVectorTree_DestroySubtree_N2C); extern "C" void k3_00558420(x32::Cpu& c) { k3a_00558420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0059E690 = GAME_MEMBER(HudMapIconArray_Reserve); extern "C" void k3_0059E690(x32::Cpu& c) { k3a_0059E690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B9FB0 = GAME_MEMBER(function_7B9FB0); extern "C" void k3_007B9FB0(x32::Cpu& c) { k3a_007B9FB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C4220 = GAME_CDECL(STL_UninitCopy_7C4220); extern "C" void k3_007C4220(x32::Cpu& c) { k3a_007C4220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CCDD0 = GAME_CDECL(function_7CCDD0); extern "C" void k3_007CCDD0(x32::Cpu& c) { k3a_007CCDD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CCF10 = GAME_REGISTERS(STL_UninitCopy_7CCF10); extern "C" void k3_007CCF10(x32::Cpu& c) { k3a_007CCF10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E7EB0 = GAME_MEMBER(STL_List_Clear); extern "C" void k3_008E7EB0(x32::Cpu& c) { k3a_008E7EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093A940 = GAME_MEMBER(function_93A940); extern "C" void k3_0093A940(x32::Cpu& c) { k3a_0093A940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093AC30 = GAME_MEMBER(NativeString_ReleaseStorage); extern "C" void k3_0093AC30(x32::Cpu& c) { k3a_0093AC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBE490 = GAME_MEMBER(CloudInstance_SetAlpha); extern "C" void k3_00BBE490(x32::Cpu& c) { k3a_00BBE490(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0048F4E0 = &::game::xships48f4e0::enter_48F4E0; extern "C" void k3_0048F4E0(x32::Cpu& c) { k3a_0048F4E0(c); }   // K3 direct target (batch 6: adapter of this module)
