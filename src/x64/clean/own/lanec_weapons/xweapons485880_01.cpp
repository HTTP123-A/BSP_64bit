// xweapons485880_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xweapons485880_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xweapons485880 {
namespace {
// 485880
Object_21* function_485880(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_21>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 4914E0
Object_22* STL_BitVector_CopyRange(Object_22* object, s32 arg2, Object_23* object2, u32 arg4, u32, Object_23* object3, u32 arg7, s32 arg8, Object_24* object4, u32 arg10) {
    const auto checkBit = [](u32 owner, u32 word, u32 bit, bool increment) {
        const u32 first = at<u32>(owner, 8);
        checked::checkIteratorRange(first, at<u32>(owner, 12));
        const u32 position = (u32(s32(word - first) >> 2) << 5) + bit;
        const u32 size = at<u32>(owner, 0);
        checked::checkIterator(increment ? position + 1 <= size : position < size);
    };
    while (object2 != object3 || arg4 != arg7) {
        checked::checkIterator(arg2 != 0);
        checked::checkIterator(arg8 != 0);
        checked::checkIterator(arg2 && object2);
        checkBit(arg2, addressOf(object2), arg4, false);
        if (!(object2->field_0 & (1u << s32(arg4 & 0x1Fu)))) {
            checked::checkIterator(arg8 && object4);
            checkBit(arg8, addressOf(object4), arg10, false);
            object4->field_0 = object4->field_0 & ~s32(1u << s32(arg10 & 0x1Fu));
        }
        else {
            checked::checkIterator(arg8 && object4);
            checkBit(arg8, addressOf(object4), arg10, false);
            object4->field_0 = object4->field_0 | (1u << s32(arg10 & 0x1Fu));
        }
        checkBit(arg8, addressOf(object4), arg10, true);
        if (arg10 >= 31u) {
            object4 = advance(object4, 4);
            arg10 = 0u;
        }
        else {
            ++arg10;
        }
        checkBit(arg2, addressOf(object2), arg4, true);
        if (arg4 >= 31u) {
            object2 = advance(object2, 4);
            arg4 = 0u;
        }
        else {
            ++arg4;
        }
    }
    object->field_0 = 0;
    object->field_4.address = addressOf(object4);
    object->field_8 = arg10;
    checked::checkIterator(arg8 != 0);
    object->field_0 = arg8;
    return object;
}

// 4F7990
Object_31* function_4F7990(s32* self, s32* to, Object_31* object, u32, u32, u32) {
    for (; self != to; ++self) {
        if (object) object->field_0 = *self;
        object = advance(object, 4);
    }
    return object;
}

// 5B5D70
s32 function_5B5D70(Object_36* self) {
    const s32 value_4 = self->field_4;
    if (value_4 == 0) return value_4;
    const s32 value = self->field_8 - value_4;
    const s32 value2 = value / 28;
    return value2;
}

// 69B9B0
s32 function_69B9B0(Bad_alloc_std* self) {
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

// 69EEA0
void STL_DwordVectorRange_Destroy(Object_8* self, Object_8* last, u32, u32) {
    for (; self != last; ++self) {
        const s32 value_4 = self->field_4;
        if (value_4 != 0) exe::free(value_4);
        self->field_4 = 0;
        self->field_8 = 0;
        self->field_C = 0;
    }
}

// 6A1D00
void function_6A1D00(s32 i, s32 arg2, Object_14* object) {
    for (; i != arg2; i += 16) exe::function_4F60E0(i, object);
}

// 6A23F0
// to polish: 4 places without a name
void STL_SwapBackward_Vector16(Object_15* object, Object_15* object2, Object_16* object3) {
    if (object != object2) {
        for (;;) {
            const s32 value = at<s32>(object3, -12);
            auto* object4 = advance(object2, -16);
            --object3;
            object3->field_4 = at<s32>(object2, -12);
            object4->field_4 = value;
            const s32 value_8 = object3->field_8;
            object3->field_8 = object4->field_8;
            object4->field_8 = value_8;
            const s32 value_C = object3->field_C;
            object3->field_C = object4->field_C;
            object4->field_C = value_C;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 6A31B0
void STL_MoveBackward_DwordVector16(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_SwapBackward_Vector16(arg1, arg2, arg3);
}

// 6A3D30
void STL_CheckedDwordVectorVector_InsertCount(Object_17* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    Object_14 local{};
    local.field_14.address = addressOf(self);
    exe::STL_CheckedDwordVector_CopyConstruct(&local, arg4);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 4) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_69F110();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            local.field_10 = value_8;
            if (u32(value_8 - arg2 >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::STL_DwordVectorRange_TransferToEmpty_Thunk(self, value5, value_8, value_8);
                exe::STL_MoveBackward_DwordVector16(arg2, value5, local.field_10);
                exe::function_6A1D00(arg2, value4 + arg2, &local);
            }
            else {
                const s32 value6 = arg3 * 16;
                exe::STL_DwordVectorRange_TransferToEmpty_Thunk(self, arg2, value_8, value6 + arg2);
                const s32 value_82 = self->field_8;
                exe::function_6A30C0(self, value_82, s32(arg3) - (value_82 - arg2 >> 4), &local);
                self->field_8 += value6;
                exe::function_6A1D00(arg2, self->field_8 - value6, &local);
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
            const s32 result = exe::function_69B9B0(bad_alloc_std);
            const s32 value_42 = self->field_4;
            part<u8>(local.field_10, 0) = 0;
            const s32 result2 = exe::function_6A30C0(self, exe::STL_DwordVectorRange_TransferToEmpty(value_42, arg2, result, self, result, local.field_10), arg3, &local);
            const s32 value_83 = self->field_8;
            part<u8>(local.field_10, 0) = 0;
            exe::STL_DwordVectorRange_TransferToEmpty(arg2, value_83, result2, self, result2, local.field_10);
            const s32 value_43 = self->field_4;
            const s32 value10 = value_43 != 0 ? self->field_8 - value_43 >> 4 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_43 != 0) {
                exe::STL_DwordVectorRange_Destroy(value_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 16 + result;
            self->field_8 = value11 * 16 + result;
            self->field_4 = result;
        }
    }
    const s32 value_44 = local.field_4;
    if (value_44 != 0) exe::free(value_44);
}

// 6A4710
void STL_CheckedDwordVectorVector_Resize(Object_18* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Object_20& local2 = argumentObject<Object_20>(2);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 4) : 0u;
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            if (arg1 < u32(value_8 - value_4 >> 4)) {
                checked::checkIteratorRange(value_4, value_8);
                const s32 value_42 = self->field_4;
                checked::checkIteratorRange(value_42, self->field_8);
                const s32 value2 = s32(arg1 * 16 + u32(value_42));
                Object_19 local{};
                local.field_4 = value_42;
                checked::checkIteratorPoint(self, value2);
                exe::function_6A2160(self, &local, self, value2, self, value_8);
            }
        }
    }
    else {
        const s32 value3 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        const s32 value_82 = self->field_8;
        checked::checkIteratorRange(value_4, value_82);
        exe::STL_CheckedDwordVectorVector_InsertCount(self, self, value_82, s32(arg1) - value3, &local2);
    }
    const s32 value_43 = local2.field_4;
    if (value_43 != 0) exe::free(value_43);
}

// 7034A0
s32 STL_Copy_MessageTimedKeys(s32 i, s32 arg2, s32 arg3) {
    const s32 value = arg2 - i;
    const s32 value2 = value / 28;
    const s32 value3 = arg3 + value2 * 28;
    const s32 value4 = arg3 - i;
    for (; i != arg2; i += 28) exe::MessageTimedKey_Assign(value4 + i, i);
    return value3;
}

// 703A70
void STL_Destroy_MessageTimedKeys(MessageTimedKey* messageTimedKey, MessageTimedKey* messageTimedKey2) {
    for (; messageTimedKey != messageTimedKey2; messageTimedKey = advance(messageTimedKey, 28)) {
        exe::MessageTimedKey_Destroy(messageTimedKey);
    }
}

// 703AA0
s32 STL_UninitFillN_MessageTimedKeys_Thunk(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitFillN_MessageTimedKeys(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 28;
}

// 703B10
Object_39* STL_MessageTimedKeys_Erase(Object_38* self, Object_39* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        auto* messageTimedKeys = exe::STL_Copy_MessageTimedKeys(arg5, self->messageTimedKey_8, arg3);
        auto* messageTimedKey_8 = self->messageTimedKey_8.get();
        for (auto* messageTimedKey = messageTimedKeys; messageTimedKey != messageTimedKey_8; messageTimedKey = advance(messageTimedKey, 28)) {
            exe::MessageTimedKey_Destroy(messageTimedKey);
        }
        self->messageTimedKey_8.address = addressOf(messageTimedKeys);
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 703CE0
void STL_MessageTimedKeys_FillInsert(Object_36* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { MessageTimedKey part; u8 rest[4]; } messageTimedKey_{};
    MessageTimedKey& messageTimedKey = messageTimedKey_.part;
    messageTimedKey.field_20.address = addressOf(self);
    exe::MessageTimedKey_CopyConstruct(&messageTimedKey, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - value_4;
        const u32 value3 = value2 / 28;
        value = value3;
    }
    if (arg3 != 0u) {
        s32 value_42 = self->field_4;
        if (value_42 != 0) {
            const s32 value4 = self->field_8 - value_42;
            const s32 value5 = value4 / 28;
            value_42 = value5;
        }
        if (u32(s32(maxItems(28)) - value_42) < arg3) exe::function_703710();
        s32 value_43 = self->field_4;
        if (value_43 != 0) {
            const s32 value6 = self->field_8 - value_43;
            const s32 value7 = value6 / 28;
            value_43 = value7;
        }
        if (value >= u32(value_43 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const s32 value8 = value_8 - arg2;
            messageTimedKey.field_1C = value_8;
            const u32 value9 = value8 / 28;
            const s32 value10 = arg3 * 8;
            if (value9 >= arg3) {
                const s32 value11 = (value10 - s32(arg3)) * 4;
                const s32 value12 = value_8 - value11;
                self->field_8 = exe::function_703BE0(self, value12, value_8, value_8);
                exe::function_7039A0(arg2, value12, messageTimedKey.field_1C);
                exe::function_7037B0(arg2, value11 + arg2, &messageTimedKey);
            }
            else {
                const s32 value13 = (value10 - s32(arg3)) * 4;
                exe::function_703BE0(self, arg2, value_8, value13 + arg2);
                const s32 value14 = self->field_8 - arg2;
                const s32 value15 = value14 / 28;
                exe::STL_UninitFillN_MessageTimedKeys_Thunk(self, self->field_8, s32(arg3) - value15, &messageTimedKey);
                self->field_8 += value13;
                exe::function_7037B0(arg2, self->field_8 - value13, &messageTimedKey);
            }
        }
        else {
            const s32 value16 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(28)) - value16) >= value ? pointer<Bad_alloc_std>(s32(value) + value16) : nullptr;
            s32 value_44 = self->field_4;
            if (value_44 != 0) {
                const s32 value17 = self->field_8 - value_44;
                const s32 value18 = value17 / 28;
                value_44 = value18;
            }
            if (addressOf(bad_alloc_std) < u32(value_44 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_5B5D70(self) + s32(arg3));
            }
            const s32 result = exe::function_701CA0(bad_alloc_std);
            const s32 value_45 = self->field_4;
            part<u8>(messageTimedKey.field_1C, 0) = 0;
            const s32 thunk = exe::STL_UninitFillN_MessageTimedKeys_Thunk(self, exe::STL_UninitCopy_MessageTimedKeys(value_45, arg2, result, self, result, messageTimedKey.field_1C), arg3, &messageTimedKey);
            const s32 value_82 = self->field_8;
            part<u8>(messageTimedKey.field_1C, 0) = 0;
            exe::STL_UninitCopy_MessageTimedKeys(arg2, value_82, thunk, self, thunk, messageTimedKey.field_1C);
            s32 value_46 = self->field_4;
            if (value_46 != 0) {
                const s32 value19 = self->field_8 - value_46;
                const s32 value20 = value19 / 28;
                value_46 = value20;
            }
            const s32 value21 = s32(arg3) + value_46;
            const s32 value_47 = self->field_4;
            if (value_47 != 0) {
                exe::STL_Destroy_MessageTimedKeys(value_47, self->field_8);
                exe::free(self->field_4);
            }
            self->field_C = result + s32(addressOf(bad_alloc_std)) * 28;
            self->field_8 = result + value21 * 28;
            self->field_4 = result;
        }
    }
    exe::MessageTimedKey_Destroy(&messageTimedKey);
}

// 732F50
void GunClassBase_Destruct(GunClassBase* self) {
    self->field_0 = kTable_GunDescriptor;
    auto* child_C8 = self->field_C8.get();
    if (child_C8) {
        letGo(child_C8);
        self->field_C8.address = 0;
    }
    const s32 value_BC = self->field_BC;
    if (value_BC != 0) exe::free(value_BC);
    self->field_BC = 0;
    self->field_C0 = 0;
    self->field_C4 = 0;
    const s32 value_9C = self->field_9C;
    if (value_9C != 0) exe::free(value_9C);
    auto* gunRecordArray = &self->field_74;
    self->field_9C = 0;
    self->field_A0 = 0;
    self->field_A4 = 0;
    exe::GunRecordArray_Resize(gunRecordArray, 0);
    exe::free_BF6989(gunRecordArray->field_0);
    exe::DeviceClass_Destruct(self);
}

// 745200
void IntrusiveList_ClearNodes(IntrusiveList* self) {
    while (self->field_0 != 0) {
        auto* child_4 = self->field_4.get();
        auto* child_0 = child_4->field_0.get();
        if (!child_0) {
            self->field_4.address = child_4->field_4.address;
        }
        else {
            child_0->field_4.address = child_4->field_4.address;
        }
        if (!child_4->field_4) {
            self->field_8.address = child_4->field_0.address;
        }
        else {
            child_4->field_4->field_0.address = child_4->field_0.address;
        }
        --self->field_0;
        exe::free(child_4);
    }
}

// 7CD3F0
void STL_DestroyRange(Object_34* self, Object_34* object, u32, u32) {
    if (self != object) {
        const s32 global_CE2220 = g_CE2220;
        do {
            auto* child_0 = self->field_0.get();
            if (child_0) {
                if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
                self->field_0.address = 0;
            }
            self = advance(self, 16);
        } while (self != object);
    }
}

// 7F6E50
// to polish: 6 places without a name
void GunPlatform_ActivateDeviceClassesAndPruneArcs(GunPlatform* self) {
    auto* child_20 = self->field_20.get();
    const u32 owner = addressOf(self) + 0x1C;
    for (auto* child_0 = child_20->field_0.get(); ; child_0 = child_0->field_0.get()) {
        checked::checkIteratorOwner(owner, owner);
        if (child_0 == child_20) break;
        checked::checkIteratorNode(owner, addressOf(child_0));
        exe::DeviceClass_ResolveAndActivate(child_0->field_8->deviceClass_6C, 0);
        checked::checkIterator(child_0 != self->field_20.get());
    }
    auto* child_3C = self->field_3C.get();
    if (child_3C != advance(child_3C, self->field_40 * 20)) {
        Object_4* object{};
        do {
            if (child_3C->field_0 == 0 && 0.008726646f > child_3C->field_8 - child_3C->field_4) {
                auto* object2 = advance(self->field_3C.get(), self->field_40 * 20 + -20);
                if (child_3C != object2) {
                    auto* object3 = child_3C;
                    do {
                        at<s32>(object3, 0) = object3->field_14;
                        object3->field_4 = floatOf(object3->field_18);
                        object3->field_8 = floatOf(object3->field_1C);
                        object3->field_C = object3->field_20;
                        object3->field_10 = object3->field_24;
                        object3 = advance(object3, 20);
                        object = advance(self->field_3C.get(), self->field_40 * 20 + -20);
                    } while (object3 != object);
                }
                --self->field_40;
            }
            else {
                child_3C = advance(child_3C, 20);
            }
        } while (child_3C != advance(self->field_3C.get(), self->field_40 * 20));
    }
    auto* child_3C2 = self->field_3C.get();
    auto* child_3C3 = self->field_3C.get();
    s32 value = child_3C2->field_0 & 1;
    auto* object4 = advance(child_3C3, self->field_40 * 20);
    for (auto* object5 = as<Object_4>(&child_3C2->field_14); object5 != object4; object5 = advance(object5, 20)) {
        const s32 value2 = object5->field_0 & 1;
        if (u8(value2) != u8(value)) value = u8(value2);
    }
}

// 7FA3A0
// to be polished: plain form, because: a value of a register nobody set
void enter_7FA3A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool carry = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word4C = memory<u32>(entry - 0x4C);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    eax = memory<u32>(x32::g_fs);
    edx = arg1;
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::other::EH_handler_00c8f9a8;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = memory<u32>(ecx + 8);
    word54 = esi;
    esi |= 0xFFFFFFFFu;
    esi -= eax;
    { const u32 left = esi, right = edx, result = u32(left - right); carry = left < right; }
    esi = word54;
    if (!carry) goto at7FA41B;
    word54 = 0x10u;
    word58 = game::exe::var::text::list_T_too_long;  // "list<T> too long"
    ecx = entry - 0x50;
    word38 = 0xFu;
    word3C = 0;
    part<u8>(word4C, 0) = u8(0);
    enter(c, entry - 0x58, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::other::STL_list_GrowSizeChecked_007fa3a0 + 0x4F);  // CharacterString_AssignCounted
    eax = entry - 0x50;
    word54 = eax;
    ecx = entry - 0x34;
    word4 = 0;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, game::exe::fn::other::STL_list_GrowSizeChecked_007fa3a0 + 0x64);  // NativeLegacyLogicError_Construct
    word54 = game::exe::var::rdata::rdata_D83F98;
    ecx = entry - 0x34;
    word58 = ecx;
    word34 = game::exe::var::rdata::rdata_D69260;
    enter(c, entry - 0x58, game::exe::fn::other::fn_BF6885, game::exe::fn::other::STL_list_GrowSizeChecked_007fa3a0 + 0x7B);
at7FA41B:
    eax += edx;
    memory<u32>(ecx + 8) = eax;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 876180
bool ReturnByteOne() {
    return true;
}

// 955180
void function_955180(Object_28* self) {
    while (self->field_0 != 0) {
        auto* child_4 = self->field_4.get();
        auto* child_0 = child_4->field_0.get();
        if (!child_0) {
            self->field_4.address = child_4->field_4.address;
        }
        else {
            child_0->field_4.address = child_4->field_4.address;
        }
        if (!child_4->field_4) {
            self->field_8.address = child_4->field_0.address;
        }
        else {
            child_4->field_4->field_0.address = child_4->field_0.address;
        }
        --self->field_0;
        exe::free(child_4);
    }
}

// 9589D0
Object_9* function_9589D0(Object_9* self, Object_11* object) {
    self->field_0 = object->field_0;
    auto* string = &self->field_8;
    auto* string2 = &object->field_8;
    self->field_4 = object->field_4;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_10 = object->field_10;
    return self;
}

// A7BAA0
SoundSamplePointers* SoundSamplePointers_Assign(SoundSamplePointers* self, Object_33* source) {
    exe::SoundSamplePointers_Resize(self, 0);
    exe::SoundSamplePointers_Reserve(self, source->field_4);
    for (s32 i = 0; i < source->field_4; ++i) {
        const s32 value_8 = self->field_8;
        s32* p = pointer<s32>(source->field_0 + i * 4);
        if (self->field_4 == value_8) {
            s32 value = value_8 * 2;
            if (value <= 1) value = 1;
            exe::SoundSamplePointers_Reserve(self, value);
        }
        s32* p2 = pointer<s32>(self->field_0 + self->field_4 * 4);
        if (p2) *p2 = *p;
        ++self->field_4;
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_485880), "lanec_weapons", "function_485880", GAME_STDCALL(function_485880)},
    {EXE_ROW(fn::other::STL_BitVector_CopyRange_004914E0), "lanec_weapons", "STL_BitVector_CopyRange", GAME_CDECL(STL_BitVector_CopyRange)},
    {EXE_ROW(fn::menu::fn_4F7990), "lanec_weapons", "function_4F7990", GAME_REGISTERS(function_4F7990)},
    {EXE_ROW(fn::mission::fn_5B5D70), "lanec_weapons", "function_5B5D70", GAME_MEMBER(function_5B5D70)},
    {EXE_ROW(fn::camera_and_input::fn_69B9B0), "lanec_weapons", "function_69B9B0", GAME_MEMBER(function_69B9B0)},
    {EXE_ROW(fn::other::STL_DwordVectorRange_Destroy_0069EEA0), "lanec_weapons", "STL_DwordVectorRange_Destroy", GAME_REGISTERS(STL_DwordVectorRange_Destroy)},
    {EXE_ROW(fn::camera_and_input::fn_6A1D00), "lanec_weapons", "function_6A1D00", GAME_CDECL(function_6A1D00)},
    {EXE_ROW(fn::other::STL_SwapBackward_Vector16_006a23f0), "lanec_weapons", "STL_SwapBackward_Vector16", GAME_CDECL(STL_SwapBackward_Vector16)},
    {EXE_ROW(fn::other::STL_MoveBackward_DwordVector16_006a31b0), "lanec_weapons", "STL_MoveBackward_DwordVector16", GAME_CDECL(STL_MoveBackward_DwordVector16)},
    {EXE_ROW(fn::other::STL_CheckedDwordVectorVector_InsertCount_006A3D3), "lanec_weapons", "STL_CheckedDwordVectorVector_InsertCount", GAME_MEMBER(STL_CheckedDwordVectorVector_InsertCount)},
    {EXE_ROW(fn::other::STL_CheckedDwordVectorVector_Resize_006A4710), "lanec_weapons", "STL_CheckedDwordVectorVector_Resize", GAME_MEMBER(STL_CheckedDwordVectorVector_Resize)},
    {EXE_ROW(fn::other::STL_Copy_MessageTimedKeys_007034a0), "lanec_weapons", "STL_Copy_MessageTimedKeys", GAME_CDECL(STL_Copy_MessageTimedKeys)},
    {EXE_ROW(fn::other::STL_Destroy_MessageTimedKeys_00703a70), "lanec_weapons", "STL_Destroy_MessageTimedKeys", GAME_STDCALL(STL_Destroy_MessageTimedKeys)},
    {EXE_ROW(fn::app::STL_UninitFillN_MessageTimedKeys_Thunk_00703aa0), "lanec_weapons", "STL_UninitFillN_MessageTimedKeys_Thunk", GAME_MEMBER(STL_UninitFillN_MessageTimedKeys_Thunk)},
    {EXE_ROW(fn::other::STL_MessageTimedKeys_Erase_00703b10), "lanec_weapons", "STL_MessageTimedKeys_Erase", GAME_MEMBER(STL_MessageTimedKeys_Erase)},
    {EXE_ROW(fn::other::STL_MessageTimedKeys_FillInsert_00703ce0), "lanec_weapons", "STL_MessageTimedKeys_FillInsert", GAME_MEMBER(STL_MessageTimedKeys_FillInsert)},
    {EXE_ROW(fn::weapons::GunClassBase_Destruct), "lanec_weapons", "GunClassBase_Destruct", GAME_MEMBER(GunClassBase_Destruct)},
    {EXE_ROW(fn::other::BSP_IntrusiveList_ClearNodes_00745200), "lanec_weapons", "IntrusiveList_ClearNodes", GAME_MEMBER(IntrusiveList_ClearNodes)},
    {EXE_ROW(fn::other::STL_DestroyRange_007cd3f0), "lanec_weapons", "STL_DestroyRange", GAME_REGISTERS(STL_DestroyRange)},
    {EXE_ROW(fn::weapons::BSP_GunPlatform_ActivateDeviceClassesAndPruneArc), "lanec_weapons", "GunPlatform_ActivateDeviceClassesAndPruneArcs", GAME_MEMBER(GunPlatform_ActivateDeviceClassesAndPruneArcs)},
    {s32(game::exe::fn::other::STL_list_GrowSizeChecked_007fa3a0), "lanec_weapons", "STL_list_GrowSizeChecked", enter_7FA3A0},
    {EXE_ROW(fn::other::BSP_ReturnByteOne), "lanec_weapons", "ReturnByteOne", GAME_STDCALL(ReturnByteOne)},
    {EXE_ROW(fn::planes::fn_955180), "lanec_weapons", "function_955180", GAME_MEMBER(function_955180)},
    {EXE_ROW(fn::weapons::function_9589D0), "lanec_weapons", "function_9589D0", GAME_MEMBER(function_9589D0)},
    {EXE_ROW(fn::sound::BSP_SoundSamplePointers_Assign), "lanec_weapons", "SoundSamplePointers_Assign", GAME_MEMBER(SoundSamplePointers_Assign)},
};
extern "C" const x32::Fn k3a_004914E0 = GAME_CDECL(STL_BitVector_CopyRange); extern "C" void k3_004914E0(x32::Cpu& c) { k3a_004914E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00485880 = GAME_STDCALL(function_485880); extern "C" void k3_00485880(x32::Cpu& c) { k3a_00485880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F7990 = GAME_REGISTERS(function_4F7990); extern "C" void k3_004F7990(x32::Cpu& c) { k3a_004F7990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B5D70 = GAME_MEMBER(function_5B5D70); extern "C" void k3_005B5D70(x32::Cpu& c) { k3a_005B5D70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069B9B0 = GAME_MEMBER(function_69B9B0); extern "C" void k3_0069B9B0(x32::Cpu& c) { k3a_0069B9B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069EEA0 = GAME_REGISTERS(STL_DwordVectorRange_Destroy); extern "C" void k3_0069EEA0(x32::Cpu& c) { k3a_0069EEA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A1D00 = GAME_CDECL(function_6A1D00); extern "C" void k3_006A1D00(x32::Cpu& c) { k3a_006A1D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A23F0 = GAME_CDECL(STL_SwapBackward_Vector16); extern "C" void k3_006A23F0(x32::Cpu& c) { k3a_006A23F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A31B0 = GAME_CDECL(STL_MoveBackward_DwordVector16); extern "C" void k3_006A31B0(x32::Cpu& c) { k3a_006A31B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A3D30 = GAME_MEMBER(STL_CheckedDwordVectorVector_InsertCount); extern "C" void k3_006A3D30(x32::Cpu& c) { k3a_006A3D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A4710 = GAME_MEMBER(STL_CheckedDwordVectorVector_Resize); extern "C" void k3_006A4710(x32::Cpu& c) { k3a_006A4710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007034A0 = GAME_CDECL(STL_Copy_MessageTimedKeys); extern "C" void k3_007034A0(x32::Cpu& c) { k3a_007034A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00703A70 = GAME_STDCALL(STL_Destroy_MessageTimedKeys); extern "C" void k3_00703A70(x32::Cpu& c) { k3a_00703A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00703AA0 = GAME_MEMBER(STL_UninitFillN_MessageTimedKeys_Thunk); extern "C" void k3_00703AA0(x32::Cpu& c) { k3a_00703AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00703CE0 = GAME_MEMBER(STL_MessageTimedKeys_FillInsert); extern "C" void k3_00703CE0(x32::Cpu& c) { k3a_00703CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00745200 = GAME_MEMBER(IntrusiveList_ClearNodes); extern "C" void k3_00745200(x32::Cpu& c) { k3a_00745200(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CD3F0 = GAME_REGISTERS(STL_DestroyRange); extern "C" void k3_007CD3F0(x32::Cpu& c) { k3a_007CD3F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00876180 = GAME_STDCALL(ReturnByteOne); extern "C" void k3_00876180(x32::Cpu& c) { k3a_00876180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00955180 = GAME_MEMBER(function_955180); extern "C" void k3_00955180(x32::Cpu& c) { k3a_00955180(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007FA3A0 = &::game::xweapons485880::enter_7FA3A0; extern "C" void k3_007FA3A0(x32::Cpu& c) { k3a_007FA3A0(c); }   // K3 direct target (batch 6: adapter of this module)
