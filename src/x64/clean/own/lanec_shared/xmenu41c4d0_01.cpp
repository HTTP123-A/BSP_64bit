// xmenu41c4d0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xmenu41c4d0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu41c4d0 {
namespace {
// 41C4D0
void STL_Vector12_MoveForwardDispatch(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Vector12_MoveForward(arg1, arg2, arg3);
}

// 420540
bool STL_Vector12_Buy(Object_27* self, u32 capacity) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (capacity == 0u) return false;
    if (capacity > 0x15555555u) exe::function_41F870();
    const s32 allocate2 = exe::STL_Vector12_Allocate(capacity);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(capacity * 12);
    return true;
}

// 4CE520
void STL_StringRange_Destroy_1C(Object_22* self, Object_22* object, u32, u32) {
    for (; self != object; ++self) {
        if (self->field_18 >= 16u) exe::free(self->field_4);
        self->field_18 = 15u;
        self->field_14 = 0;
        part<u8>(self->field_4, 0) = 0;
    }
}

// 4F7210
s32 function_4F7210(Object_31* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 502170
// to polish: 3 places without a name
Object_26* STL_NativeStringIntNode1c_Construct(Object_26* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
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

// 504BD0
s32 STL_NativeStringIntNode1c_Allocate(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::STL_NativeStringIntNode1c_Construct(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 745480
Object_25* function_745480(Object_25* object, Object_25* object2, void* to) {
    if (object == object2) return object;
    for (;;) {
        auto* object3 = as<Object_25>(&object->field_48);
        std::memcpy(object, to, 72u);
        if (object3 == object2) return object3;
        object = object3;
    }
}

// 7454F0
Object_25* function_7454F0(Object_25* self, u32 i, void* to, u32, u32, u32) {
    for (; i != 0u; --i) {
        if (self) {                                                   // rep movsd: forward, one dword at a time (the source may lie inside the run being filled)
            u32* d = reinterpret_cast<u32*>(self); const u32* s = static_cast<const u32*>(to);
            for (u32 k = 0; k < 18u; ++k) d[k] = s[k];
        }
        self = advance(self, 72);
    }
    return self;
}

// 7468B0
Object_25* function_7468B0(Object_32* self, Object_25* object, u32 arg2, void* to) {
    exe::function_7454F0(object, arg2, to, self, to, addressOf(self) & 0xFFFFFF00u);
    return advance(object, s32(arg2) * 72);
}

// 747900
// to polish: 5 places without a name
void STL_Vector_InsertN_747900(Object_32* self, u32, Object_25* object, u32 arg3, s32 arg4) {
    u32 local[19]{};
    std::memcpy(local, pointer<void>(arg4), 72u);
    auto* child_4 = self->field_4.get();
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->field_C.address - addressOf(child_4)) / 72;
        value = value2;
    }
    if (arg3 == 0u) return;
    s32 value3{};
    if (!child_4) {
        value3 = 0;
    }
    else {
        const s32 value4 = s32(self->field_8.address - addressOf(child_4)) / 72;
        value3 = value4;
    }
    if (u32(s32(maxItems(72)) - value3) < arg3) exe::function_747890();
    s32 value5{};
    if (!child_4) {
        value5 = 0;
    }
    else {
        const s32 value6 = s32(self->field_8.address - addressOf(child_4)) / 72;
        value5 = value6;
    }
    if (value >= u32(value5 + s32(arg3))) {
        auto* child_8 = self->field_8.get();
        const u32 value7 = s32(addressOf(child_8) - addressOf(object)) / 72;
        if (value7 >= arg3) {
            const s32 value8 = arg3 * 72;
            Object_25* object2 = pointer<Object_25>(s32(addressOf(child_8)) - value8);
            self->field_8.address = addressOf(exe::function_747760(self, object2, child_8, child_8));
            exe::function_745850(object, object2, child_8);
            exe::function_745480(object, advance(object, value8), local);
            return;
        }
        const s32 value9 = arg3 * 72;
        exe::function_747760(self, object, child_8, advance(object, value9));
        auto* child_82 = self->field_8.get();
        const s32 value10 = s32(addressOf(child_82) - addressOf(object)) / 72;
        exe::function_7468B0(self, child_82, s32(arg3) - value10, local);
        self->field_8.address = addressOf(advance(self->field_8.get(), value9));
        exe::function_745480(object, s32(self->field_8.address) - value9, local);
        return;
    }
    const s32 value11 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(72)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
    s32 value12{};
    if (!child_4) {
        value12 = 0;
    }
    else {
        const s32 value13 = s32(self->field_8.address - addressOf(child_4)) / 72;
        value12 = value13;
    }
    if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_7440F0(self) + s32(arg3));
    }
    auto* result = exe::function_7443D0(bad_alloc_std);
    const u32 value14 = arg3 & 0xFFFFFF00u;
    auto* result2 = exe::function_7468B0(self, exe::function_745100(self->field_4, object, result, self, result, value14), arg3, local);
    exe::function_745100(object, self->field_8, result2, self, result, value14 & 0xFFFFFF00u);
    auto* child_42 = self->field_4.get();
    s32 value15{};
    if (!child_42) {
        value15 = 0;
    }
    else {
        const s32 value16 = s32(self->field_8.address - addressOf(child_42)) / 72;
        value15 = value16;
    }
    const s32 value17 = s32(arg3) + value15;
    if (child_42) exe::free(child_42);
    self->field_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 72));
    self->field_8.address = addressOf(advance(result, value17 * 72));
    self->field_4.address = addressOf(result);
}

// 817C40
void STL_FillRefPtr(Ref<Object_34>* to, Ref<Object_34>* to2, Ref<Object_34>* to3) {
    for (; to != to2; ++to) {
        auto* to32 = (*to3).get();
        auto* to4 = (*to).get();
        if (to4 != to32) {
            (*to).address = addressOf(to32);
            hold(to32);
            if (to4 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&to4->field_4}) == 0) callVirtual(to4, 0);
        }
    }
}

// 817DA0
Object_36* STL_CopyRefPtr(Ref<Object_35>* to, Ref<Object_35>* to2, Object_36* object) {
    for (; to != to2; ++to) {
        auto* to3 = (*to).get();
        auto* child_0 = object->field_0.get();
        if (child_0 != to3) {
            object->field_0.address = addressOf(to3);
            hold(to3);
            if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
        }
        object = advance(object, 4);
    }
    return object;
}

// 817F50
// to polish: 6 places without a name
Object_38* STL_CopyBackwardRefPtr(Object_37* object, Object_37* object2, Object_38* object3) {
    if (object != object2) {
        const s32 global_CE221C = g_CE221C;
        do {
            Object_39* object4 = pointer<Object_39>(at<s32>(object2, -4));
            Object_39* object5 = pointer<Object_39>(at<s32>(object3, -4));
            --object2;
            --object3;
            if (object5 != object4) {
                object3->field_0.address = addressOf(object4);
                if (object4) call(u32(global_CE221C), 0, {advance(object4, 4)});
                if (object5 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(object5, 4)}) == 0) callVirtual(object5, 0);
            }
        } while (object2 != object);
    }
    return object3;
}

// 81C330
void function_81C330(RefPtrRange* refPtrRange, RefPtrRange* refPtrRange2, RefPtrRange* refPtrRange3) {
    exe::STL_CopyBackwardRefPtr(refPtrRange, refPtrRange2, refPtrRange3);
}

// 81DB50
Object_42* function_81DB50(Object_41* self, Object_42* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        auto* refPtrRange_8 = self->refPtrRange_8.get();
        exe::STL_CopyRefPtr(arg5, refPtrRange_8, arg3);
        RefPtrRange* refPtrRange = pointer<RefPtrRange>(arg3 + (s32(addressOf(refPtrRange_8)) - arg5 >> 2) * 4);
        exe::RefPtrRange_Release(refPtrRange, self->refPtrRange_8, self, object);
        self->refPtrRange_8.address = addressOf(refPtrRange);
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 81E600
// to polish: 7 places without a name
void STL_Vector_InsertN_81E600(Object_41* self, u32, RefPtrRange* refPtrRange, Object_42* object, Ref<Object_43>* to) {
    auto* to2 = (*to).get();
    Ref<Object_43> local{};
    local.address = 0;
    if (to2) {
        local.address = addressOf(to2);
        hold(to2);
    }
    auto* refPtrRange_4 = self->refPtrRange_4.get();
    const u32 value = refPtrRange_4 ? u32(self->field_C - s32(addressOf(refPtrRange_4)) >> 2) : 0u;
    if (object) {
        const s32 value2 = refPtrRange_4 ? s32(self->refPtrRange_8.address - addressOf(refPtrRange_4)) >> 2 : 0;
        if (u32(s32(maxItems(4)) - value2) < addressOf(object)) exe::function_81CB80();
        const s32 value3 = refPtrRange_4 ? s32(self->refPtrRange_8.address - addressOf(refPtrRange_4)) >> 2 : 0;
        if (value >= addressOf(advance(object, value3))) {
            auto* refPtrRange_8 = self->refPtrRange_8.get();
            if (u32(s32(addressOf(refPtrRange_8) - addressOf(refPtrRange)) >> 2) >= addressOf(object)) {
                const s32 value4 = s32(addressOf(object)) * 4;
                RefPtrRange* refPtrRange2 = pointer<RefPtrRange>(s32(addressOf(refPtrRange_8)) - value4);
                self->refPtrRange_8.address = addressOf(exe::function_81DC50(self, refPtrRange2, refPtrRange_8, refPtrRange_8));
                exe::function_81C330(refPtrRange, refPtrRange2, refPtrRange_8);
                exe::STL_FillRefPtr(refPtrRange, advance(refPtrRange, value4), &local);
            }
            else {
                const s32 value5 = s32(addressOf(object)) * 4;
                exe::function_81DC50(self, refPtrRange, refPtrRange_8, advance(refPtrRange, value5));
                auto* refPtrRange_82 = self->refPtrRange_8.get();
                exe::function_81D7E0(self, refPtrRange_82, s32(addressOf(object)) - (s32(addressOf(refPtrRange_82) - addressOf(refPtrRange)) >> 2), &local);
                self->refPtrRange_8.address = addressOf(advance(self->refPtrRange_8.get(), value5));
                exe::STL_FillRefPtr(refPtrRange, s32(self->refPtrRange_8.address) - value5, &local);
            }
        }
        else {
            const s32 value6 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(4)) - value6) >= value ? pointer<Bad_alloc_std>(s32(value) + value6) : nullptr;
            const s32 value7 = refPtrRange_4 ? s32(self->refPtrRange_8.address - addressOf(refPtrRange_4)) >> 2 : 0;
            if (addressOf(bad_alloc_std) < addressOf(advance(object, value7))) {
                const s32 value8 = refPtrRange_4 ? s32(self->refPtrRange_8.address - addressOf(refPtrRange_4)) >> 2 : 0;
                bad_alloc_std = as<Bad_alloc_std>(advance(object, value8));
            }
            auto* result = exe::function_80F170(bad_alloc_std);
            auto* result2 = exe::function_81D7E0(self, exe::function_81C460(self->refPtrRange_4, refPtrRange, result, self, object, 0), object, &local);
            exe::function_81C460(refPtrRange, self->refPtrRange_8, result2, self, object, addressOf(refPtrRange) & 0xFFFFFF00u);
            auto* refPtrRange_42 = self->refPtrRange_4.get();
            const s32 value9 = refPtrRange_42 ? s32(self->refPtrRange_8.address - addressOf(refPtrRange_42)) >> 2 : 0;
            const s32 value10 = addressOf(advance(object, value9));
            if (refPtrRange_42) {
                exe::RefPtrRange_Release(refPtrRange_42, self->refPtrRange_8, self, object);
                exe::free(self->refPtrRange_4);
            }
            self->field_C = addressOf(result + s32(addressOf(bad_alloc_std)));
            self->refPtrRange_8.address = addressOf(result + value10);
            self->refPtrRange_4.address = addressOf(result);
        }
    }
    auto* local2 = local.get();
    if (local2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&local2->field_4}) == 0) callVirtual(local2, 0);
}

// 92DFE0
s32 Copy48hRecords(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - arg1) / 72;
    const s32 value2 = arg3 + value * 72;
    if (arg1 != arg2) {
        const s32 value3 = arg3 - arg1;
        for (;;) {
            const s32 value4 = arg1 + 72;
            std::memcpy(pointer<void>(arg1 + value3), pointer<void>(arg1), 72u);
            if (value4 == arg2) break;
            arg1 = value4;
        }
    }
    return value2;
}

// 92FEC0
Object_45* function_92FEC0(DynShapeDescVector* self, Object_45* object, DynShapeDescVector* dynShapeDescVector, s32 arg3, DynShapeDescVector* dynShapeDescVector2, s32 arg5) {
    checked::checkIteratorOwner(addressOf(dynShapeDescVector), addressOf(dynShapeDescVector2));
    if (arg3 != arg5) self->field_8 = exe::Copy48hRecords(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->dynShapeDescVector_0.address = addressOf(dynShapeDescVector);
    return object;
}

// 931610
Object_45* function_931610(DynShapeDescVector* self, u32 arg1, DynShapeDescVector* dynShapeDescVector, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19) {
    Object_45& local = argumentObject<Object_45>(2);
    const s32 value_4 = self->field_4;
    Object_45* object{};
    if (value_4 == 0) {
        object = nullptr;
    }
    else {
        Object_45* object2 = pointer<Object_45>((s32(u32(self->field_8) - value_4)) / 72);
        object = object2;
    }
    if (addressOf(object) < arg1) {
        s32 value{};
        if (value_4 == 0) {
            value = 0;
        }
        else {
            const s32 value2 = (s32(u32(self->field_8) - value_4)) / 72;
            value = value2;
        }
        const s32 value_8 = self->field_8;
        checked::checkIteratorRange(value_4, value_8);
        return exe::STL_Vector_InsertN(self, self, value_8, s32(arg1) - value, &local);
    }
    if (value_4 == 0) return object;
    const s32 value_82 = self->field_8;
    Object_45* object3 = pointer<Object_45>((s32(u32(value_82) - value_4)) / 72);
    auto* object4 = object3;
    if (arg1 >= addressOf(object4)) return object4;
    checked::checkIteratorRange(value_4, value_82);
    const s32 value_42 = self->field_4;
    checked::checkIteratorRange(value_42, self->field_8);
    const s32 value3 = s32(u32(value_42) + arg1 * 72);
    local.field_4 = value_42;
    checked::checkIteratorPoint(self, value3);
    auto* result = exe::function_92FEC0(self, &local, self, value3, self, value_82);
    return result;
}

// 931A10
void DynShapeDescVector_ResizeWithDefault(DynShapeDescVector* self, u32 arg1) {
    Object_47 local2{};
    local2.field_8 = 0;
    local2.field_C = 0;
    local2.field_14 = 0;
    local2.field_0 = 0.0f;
    local2.field_4 = 0.0f;
    local2.field_38 = 1.0f;
    local2.field_28 = 1.0f;
    local2.field_18 = 1.0f;
    local2.field_34 = 0.0f;
    local2.field_30 = 0.0f;
    local2.field_2C = 0.0f;
    local2.field_24 = 0.0f;
    local2.field_20 = 0.0f;
    local2.field_1C = 0.0f;
    local2.field_44 = 0.0f;
    local2.field_40 = 0.0f;
    local2.field_3C = 0.0f;
    local2.field_10 = 4;
    Object_46 local{};
    std::memcpy(&local, &local2, 72u);
    auto* dynShapeDescVector_0 = local.dynShapeDescVector_0.get();
    const s32 value_4 = local.field_4;
    const s32 value_8 = local.field_8;
    const s32 value_C = local.field_C;
    const s32 value_10 = local.field_10;
    const s32 value_14 = local.field_14;
    const s32 value_18 = local.field_18;
    const s32 value_1C = local.field_1C;
    const s32 value_20 = local.field_20;
    const s32 value_24 = local.field_24;
    const s32 value_28 = local.field_28;
    const s32 value_2C = local.field_2C;
    const s32 value_30 = local.field_30;
    const s32 value_34 = local.field_34;
    const s32 value_38 = local.field_38;
    const s32 value_3C = local.field_3C;
    const s32 value_40 = local.field_40;
    const s32 value_44 = local.field_44;
    exe::function_931610(self, arg1, dynShapeDescVector_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_3C, value_40, value_44);
}

// 9E4F90
ShipAiSubAttack* ShipAiSubAttack_Construct(ShipAiSubAttack* self, s32 arg1) {
    self->countdownCc = arg1;
    self->intervalC8 = kTable_ShipAiSubAttack;
    self->approach = 0;
    self->field_10 = 0;
    self->fire = 0;
    self->field_1C = 0;
    self->field_18 = 1;
    self->seeded = kTable_ShipAiSubAttack_;
    auto* botStateRegistry = &self->field_20;
    exe::BotStateRegistry_Construct(botStateRegistry);
    botStateRegistry->profileWord00 = kTable_ShipAiSubAttack__;
    auto* object = &self->field_34;
    self->intervalC8 = kTable_ShipAiSubAttack___;
    object->field_4 = arg1;
    object->field_C = 0;
    object->field_10 = 0;
    object->field_14 = 0;
    object->field_1C = 0;
    object->field_18 = 1;
    object->field_8 = kTable_ShipAiSubAttack_;
    object->table = kTable_ShipAiSubAttack____;
    auto* object2 = &self->field_58;
    object2->field_4 = arg1;
    object2->field_C = 0;
    object2->field_10 = 0;
    object2->field_14 = 0;
    object2->field_1C = 0;
    object2->field_18 = 1;
    object2->field_8 = kTable_ShipAiSubAttack_;
    object2->table = kTable_ShipAiSubAttack_____;
    self->field_C8 = 1.0f;
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_D0 = kText_x;
    self->field_CC = -uniformFloatRange;
    self->field_D4.address = addressOf(object);
    callVirtual(object, 1);
    auto* botStateRegistry2 = &self->field_20;
    exe::BotStateRegistry_Add(botStateRegistry2, kText_approach, object);
    exe::BotStateRegistry_Add(botStateRegistry2, kText_fire, object2);
    return self;
}

// 9F6A20
WeaponDirector* WeaponDirector_AutoTargetConstruct(WeaponDirector* self, Object_30* object) {
    self->subKind2Value.address = addressOf(object);
    self->table = kTable_WeaponDirectorAutoTarget;
    self->field_8 = object->field_24C;
    exe::AutoTarget_SearchStateInit(&self->targetChangeGate, object->field_24C);
    self->field_34 = 1.0f;
    self->field_38 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->fireTarget.address = addressOf(object);
    self->firesFreely = 3.4028235e+38f;
    return self;
}

// A32930
void function_A32930(Object_23* self, s32 i, Object_24* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
            self->field_8 = object->field_8;
        }
        self = advance(self, 12);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_Vector12_MoveForwardDispatch_0041C4D0), "lanec_shared", "STL_Vector12_MoveForwardDispatch", GAME_CDECL(STL_Vector12_MoveForwardDispatch)},
    {EXE_ROW(fn::other::STL_Vector12_Buy_00420540), "lanec_shared", "STL_Vector12_Buy", GAME_MEMBER(STL_Vector12_Buy)},
    {EXE_ROW(fn::other::STL_StringRange_Destroy_1C), "lanec_shared", "STL_StringRange_Destroy_1C", GAME_REGISTERS(STL_StringRange_Destroy_1C)},
    {EXE_ROW(fn::shared::function_4F7210), "lanec_shared", "function_4F7210", GAME_MEMBER(function_4F7210)},
    {EXE_ROW(fn::other::STL_NativeStringIntNode1c_Construct), "lanec_shared", "STL_NativeStringIntNode1c_Construct", GAME_MEMBER(STL_NativeStringIntNode1c_Construct)},
    {EXE_ROW(fn::shared::STL_NativeStringIntNode1c_Allocate), "lanec_shared", "STL_NativeStringIntNode1c_Allocate", GAME_STDCALL(STL_NativeStringIntNode1c_Allocate)},
    {EXE_ROW(fn::physics::fn_745480), "lanec_shared", "function_745480", GAME_CDECL(function_745480)},
    {EXE_ROW(fn::physics::fn_7454F0), "lanec_shared", "function_7454F0", GAME_REGISTERS(function_7454F0)},
    {EXE_ROW(fn::physics::fn_7468B0), "lanec_shared", "function_7468B0", GAME_MEMBER(function_7468B0)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_00747900), "lanec_shared", "STL_Vector_InsertN_747900", GAME_MEMBER(STL_Vector_InsertN_747900)},
    {EXE_ROW(fn::other::STL_FillRefPtr_00817C40), "lanec_shared", "STL_FillRefPtr", GAME_CDECL(STL_FillRefPtr)},
    {EXE_ROW(fn::other::STL_CopyRefPtr_00817DA0), "lanec_shared", "STL_CopyRefPtr", GAME_CDECL(STL_CopyRefPtr)},
    {EXE_ROW(fn::other::STL_CopyBackwardRefPtr_00817F50), "lanec_shared", "STL_CopyBackwardRefPtr", GAME_CDECL(STL_CopyBackwardRefPtr)},
    {EXE_ROW(fn::ships::fn_81C330), "lanec_shared", "function_81C330", GAME_CDECL(function_81C330)},
    {EXE_ROW(fn::ships::fn_81DB50), "lanec_shared", "function_81DB50", GAME_MEMBER(function_81DB50)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_0081E600), "lanec_shared", "STL_Vector_InsertN_81E600", GAME_MEMBER(STL_Vector_InsertN_81E600)},
    {EXE_ROW(fn::other::BSP_Copy48hRecords), "lanec_shared", "Copy48hRecords", GAME_CDECL(Copy48hRecords)},
    {EXE_ROW(fn::physics::fn_92FEC0), "lanec_shared", "function_92FEC0", GAME_MEMBER(function_92FEC0)},
    {EXE_ROW(fn::physics::fn_931610), "lanec_shared", "function_931610", GAME_MEMBER(function_931610)},
    {EXE_ROW(fn::other::BSP_DynShapeDescVector_ResizeWithDefault), "lanec_shared", "DynShapeDescVector_ResizeWithDefault", GAME_MEMBER(DynShapeDescVector_ResizeWithDefault)},
    {EXE_ROW(fn::ships::BSP_ShipAiSubAttack_Construct), "lanec_shared", "ShipAiSubAttack_Construct", GAME_MEMBER(ShipAiSubAttack_Construct)},
    {EXE_ROW(fn::director::constructAutoTarget), "lanec_shared", "WeaponDirector_AutoTargetConstruct", GAME_MEMBER(WeaponDirector_AutoTargetConstruct)},
    {EXE_ROW(fn::AI::fn_A32930), "lanec_shared", "function_A32930", GAME_REGISTERS(function_A32930)},
};
extern "C" const x32::Fn k3a_00502170 = GAME_MEMBER(STL_NativeStringIntNode1c_Construct); extern "C" void k3_00502170(x32::Cpu& c) { k3a_00502170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041C4D0 = GAME_CDECL(STL_Vector12_MoveForwardDispatch); extern "C" void k3_0041C4D0(x32::Cpu& c) { k3a_0041C4D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00420540 = GAME_MEMBER(STL_Vector12_Buy); extern "C" void k3_00420540(x32::Cpu& c) { k3a_00420540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CE520 = GAME_REGISTERS(STL_StringRange_Destroy_1C); extern "C" void k3_004CE520(x32::Cpu& c) { k3a_004CE520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00745480 = GAME_CDECL(function_745480); extern "C" void k3_00745480(x32::Cpu& c) { k3a_00745480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007454F0 = GAME_REGISTERS(function_7454F0); extern "C" void k3_007454F0(x32::Cpu& c) { k3a_007454F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007468B0 = GAME_MEMBER(function_7468B0); extern "C" void k3_007468B0(x32::Cpu& c) { k3a_007468B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00747900 = GAME_MEMBER(STL_Vector_InsertN_747900); extern "C" void k3_00747900(x32::Cpu& c) { k3a_00747900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00817C40 = GAME_CDECL(STL_FillRefPtr); extern "C" void k3_00817C40(x32::Cpu& c) { k3a_00817C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00817DA0 = GAME_CDECL(STL_CopyRefPtr); extern "C" void k3_00817DA0(x32::Cpu& c) { k3a_00817DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00817F50 = GAME_CDECL(STL_CopyBackwardRefPtr); extern "C" void k3_00817F50(x32::Cpu& c) { k3a_00817F50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0081C330 = GAME_CDECL(function_81C330); extern "C" void k3_0081C330(x32::Cpu& c) { k3a_0081C330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0081DB50 = GAME_MEMBER(function_81DB50); extern "C" void k3_0081DB50(x32::Cpu& c) { k3a_0081DB50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0081E600 = GAME_MEMBER(STL_Vector_InsertN_81E600); extern "C" void k3_0081E600(x32::Cpu& c) { k3a_0081E600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092DFE0 = GAME_CDECL(Copy48hRecords); extern "C" void k3_0092DFE0(x32::Cpu& c) { k3a_0092DFE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092FEC0 = GAME_MEMBER(function_92FEC0); extern "C" void k3_0092FEC0(x32::Cpu& c) { k3a_0092FEC0(c); }   // K3 direct target
// k3_00931610 moved to lanec_shared/lanec6_plain.cpp (17/12 lane B: laneC7 e37dcf493 made the plain row the winner; k3verify B10.61)
extern "C" const x32::Fn k3a_00931A10 = GAME_MEMBER(DynShapeDescVector_ResizeWithDefault); extern "C" void k3_00931A10(x32::Cpu& c) { k3a_00931A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A32930 = GAME_REGISTERS(function_A32930); extern "C" void k3_00A32930(x32::Cpu& c) { k3a_00A32930(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
