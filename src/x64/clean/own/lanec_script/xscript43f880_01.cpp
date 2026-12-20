// xscript43f880_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript43f880_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript43f880 {
namespace {
// 43F880
s32 function_43F880(Object_48* self, s32 arg1) {
    checked::checkIndex<4>(self, arg1);
    return s32(u32(self->field_4) + u32(arg1) * 4);
}

// 44CD80
// to polish: 3 places without a name
Object_22* STL_MapNativeStringDword_ConstructNode(Object_22* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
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

// 44D4B0
s32 STL_MapNativeStringDword_BuyNode(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::STL_MapNativeStringDword_ConstructNode(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 469F50
// to polish: 3 places without a name
Object_17* STL_Tree_ConstructNode(Object_17* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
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

// 46A340
s32 STL_Tree_BuyNode_46A340(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::STL_Tree_ConstructNode(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 49CDC0
Object_11* STL_Tree_BuyNode_49CDC0(s32 arg1, s32 arg2, s32 arg3, Object_10* object, s32 arg5) {
    auto* allocate2 = as<Object_11>(allocate(36u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_496580(&allocate2->field_10, &object->field_4);
    allocate2->field_20 = u8(arg5);
    allocate2->field_21 = 0;
    return allocate2;
}

// 55AF60
void STL_IntIntTreeTree_DestroySubtree_N20(s32 value, Object_49* object) {
    u32 local[2]{};
    if (object->field_1D == 0) {
        for (;;) {
            exe::STL_IntIntTreeTree_DestroySubtree_N20(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::STL_IntScalarTree_EraseRange_N18(object2, local, object2, *child_4, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_1D != 0) break;
            object = child_0;
        }
    }
}

// 5F6190
void STL_BitVector_Clear(Object_13* self) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(value_8, at<u32>(self, 12));
    Object_15 local2{};
    local2.field_0.address = 0;
    local2.field_4 = value_8;
    local2.field_8 = 0;
    checked::checkIterator(addressOf(self) != 0);
    local2.field_0.address = addressOf(self);
    const s32 value_0 = self->field_0;
    if (value_0 != 0) exe::STL_BitIterator_Advance(&local2, value_0);
    const s32 value_82 = self->field_8;
    checked::checkIteratorRange(value_82, at<u32>(self, 12));
    Object_14 local{};
    local.field_0.address = 0;
    local.field_4 = value_82;
    local.field_8 = 0;
    local.field_0.address = addressOf(self);
    u32 local3[3]{};
    exe::STL_BitVector_Erase(self, local3, local.field_0, local.field_4, local.field_8, local2.field_0, local2.field_4, local2.field_8);
}

// 604C20
void HudPlaneScreen_HideIndicatorGrid(HudPlaneScreen* self) {
    if (self->field_88) callVirtual(self->field_88.get(), 13, {0});
    auto* object = &self->samples;
    s32 value = 6;
    s32 value2{};
    for (;;) {
        s32 value3 = 5;
        for (;;) {
            if (object->field_0) callVirtual(object->field_0.get(), 13, {0});
            object = advance(object, 4);
            value2 = value3 - 1;
            if (value3 == 1) break;
            value3 = value2;
        }
        const s32 value4 = value - 1;
        if (value == 1) return;
        value = value4;
    }
}

// 609620
void HudPlaneScreen_UpdateDropIndicator(HudPlaneScreen* self) {
    Object_25 local{};
    local.field_48 = 0;
    local.field_50.address = 0;
    local.field_54 = 0;
    local.field_58 = 0;
    local.field_34 = 0;
    local.field_3C = 0;
    local.field_40 = 0;
    local.field_44 = 0;
    local.field_28 = 0u;
    local.field_2C = 0u;
    local.field_30 = 0;
    auto* plane_168 = self->plane_168.get();
    if (plane_168) {
        const s32 payloadFrame = exe::HudPlaneScreen_GetPayloadFrame(self);
        switch (payloadFrame) {
        case 0: case 1: case 2: case 3: case 5: {
            auto* parts = plane_168->parts.get();
            while (parts) {
                if (callVirtual<bool>(parts, 23, {37})) {
                    exe::function_49F2D0(&local.field_48, callVirtual<s32>(parts, 132, {42, 0}));
                    const bool result = callVirtual<bool>(self->plane_168.get(), 23, {16});
                    auto* plane_1682 = self->plane_168.get();
                    s32 dropAttitudeGate{};
                    if (!result) {
                        dropAttitudeGate = exe::Plane_DropAttitudeGate(plane_1682, 0);
                    }
                    else {
                        dropAttitudeGate = exe::Plane_LevelBombAttitudeGate(plane_1682, 0);
                    }
                    exe::function_49F2D0(&local.field_34, dropAttitudeGate);
                    local.field_0 = 1.0f - parts->field_490 / parts->field_48C;
                    exe::function_45AFD0(&local.field_24, &local);
                }
                parts = parts->field_44.get();
            }
            break;
        }
        case 4: {
            auto* parts2 = plane_168->parts.get();
            if (parts2) {
                bool leave = false;
                while (!callVirtual<bool>(parts2, 23, {38})) {
                    if (callVirtual<bool>(parts2, 23, {37})) {
                        exe::function_49F2D0(&local.field_48, callVirtual<s32>(parts2, 132, {42, 0}));
                        exe::function_49F2D0(&local.field_34, exe::Plane_DropAttitudeGate(self->plane_168, 0));
                        local.field_0 = 1.0f - parts2->field_490 / parts2->field_48C;
                        exe::function_45AFD0(&local.field_24, &local);
                        leave = true;
                        break;
                    }
                    parts2 = parts2->field_44.get();
                    if (!parts2) {
                        leave = true;
                        break;
                    }
                }
                if (leave) break;
                exe::function_6E3520(parts2);
                auto* object = &parts2->field_5B4;
                for (s32 i = 0; i < exe::function_6E3520(parts2); ++i) {
                    const bool yes = parts2->items_654[i] != 0 || at<s32>(object, i * 4 + -160) != 0;
                    exe::function_49F2D0(&local.field_48, yes);
                    exe::function_49F2D0(&local.field_34, 1);
                    local.field_0 = 1.0f - object->items_0[i] / parts2->field_48C;
                    exe::function_45AFD0(&local.field_24, &local);
                }
            }
            break;
        }
        }
        auto* child_98 = self->field_98.get();
        if (child_98) {
            const s32 value = self->field_9C - s32(addressOf(child_98)) >> 2;
            local.field_8 = value;
            if (value != 0 && value > 0) {
                s32 value2 = 0;
                do {
                    checked::checkIndex<4>(advance(self, 0x94), value2);
                    callVirtual(advance(self->field_98, s32(u32(value2) * 4))->get(), 13, {self->field_190});
                    auto* child_50 = local.field_50.get();
                    checked::checkIteratorRange(addressOf(child_50), local.field_54);
                    local.field_C.address = addressOf(&local.field_48);
                    local.field_10.address = addressOf(child_50);
                    local.field_14 = 0u;
                    exe::STL_BitIterator_Advance(&local.field_C, value2);
                    const u32 bitOwner = local.field_C.address;
                    if (!bitOwner) {
                        checked::checkIterator(false);
                        checked::checkIterator(false);
                    }
                    checked::checkIterator(bitOwner && local.field_10.address);
                    const u32 firstWord = at<u32>(bitOwner, 8);
                    checked::checkIteratorRange(firstWord, at<u32>(bitOwner, 12));
                    const u32 value_14 = local.field_14;
                    checked::checkIterator((u32(s32(local.field_10.address - firstWord) >> 2) << 5) + value_14 < at<u32>(bitOwner, 0));
                    if (!(*local.field_10.get() & (1u << s32(value_14 & 0x1Fu)))) {
                        checked::checkIndex<4>(advance(self, 0x94), value2);
                        callVirtual(advance(self->field_98, s32(u32(value2) * 4))->get(), 34, {2, 0, 1.0f});
                        checked::checkIndex<4>(advance(self, 0xA4), value2);
                        callVirtual(advance(self->field_A8, s32(u32(value2) * 4))->get(), 13 /* SetVisible */, {self->field_190});
                        checked::checkIndex<4>(&local.field_24, value2);
                        s32* p = pointer<s32>(local.field_28 + u32(value2) * 4);
                        checked::checkIndex<4>(advance(self, 0xA4), value2);
                        exe::GuiWidget_SetQuadFloats(*advance(self->field_A8, s32(u32(value2) * 4)), *p, 0, 0, 1.0f);
                    }
                    else {
                        checked::checkIndex<4>(advance(self, 0x94), value2);
                        local.field_4.address = advance(self->field_98, s32(u32(value2) * 4))->address;
                        auto* result2 = exe::function_48F930(&local.field_34, &local.field_18, value2);
                        checked::checkIterator(at<u32>(result2, 0) && result2->field_4.address);
                        const u32 owner = at<u32>(result2, 0);
                        const u32 first = at<u32>(owner, 8);
                        local.field_0 = floatOf(result2->field_8);
                        checked::checkIteratorRange(first, at<u32>(owner, 12));
                        checked::checkIterator((u32(s32(result2->field_4.address - first) >> 2) << 5) + u32(result2->field_8) < at<u32>(owner, 0));
                        const s32 value3 = (1u << s32(result2->field_8 & 0x1Fu)) & *result2->field_4.get() ? -1 : 0;
                        callVirtual(local.field_4.get(), 34, {value3 + 1, 0, 1.0f});
                        checked::checkIndex<4>(advance(self, 0xA4), value2);
                        callVirtual(advance(self->field_A8, s32(u32(value2) * 4))->get(), 13 /* SetVisible */, {0});
                    }
                    ++value2;
                } while (value2 < local.field_8);
            }
        }
    }
    exe::STL_BitVector_Clear(&local.field_48);
    exe::STL_BitVector_Clear(&local.field_34);
    const u32 value_2C = local.field_2C;
    u32 value_282 = local.field_28;
    checked::checkIteratorRange(value_282, value_2C);
    const u32 value_2C2 = local.field_2C;
    checked::checkIteratorRange(value_282, value_2C2);
    u32 value_283 = value_282;
    if (value_282 != value_2C) {
        const s32 value4 = s32(value_2C2 - value_2C) >> 2;
        const s32 value5 = value4 * 4;
        const u32 value6 = s32(value_282) + value5;
        if (value4 > 0) {
            exe::memmove_s(value_282, value5, value_2C, value5);
            value_283 = local.field_28;
        }
        local.field_2C = value6;
    }
    if (value_283 != 0u) exe::free(value_283);
    const s32 value_3C = local.field_3C;
    local.field_28 = 0u;
    local.field_2C = 0u;
    local.field_30 = 0;
    local.field_34 = 0;
    if (value_3C != 0) exe::free(value_3C);
    auto* child_502 = local.field_50.get();
    local.field_3C = 0;
    local.field_40 = 0;
    local.field_44 = 0;
    local.field_48 = 0;
    if (child_502) exe::free(child_502);
}

// 637790
s32 function_637790(Object_54* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 6377B0
s32 function_6377B0(Object_55* self, s32 index) {
    checked::checkIndex<4>(self, index);
    return s32(u32(self->field_4) + u32(index) * 4);
}

// 6A6D20
Object_52* STL_StringVectorGroupRange_TransferToEmpty(Object_51* self, Object_51* object, Object_52* object2, u32, u32, u32) {
    Object_53 local{};
    local.field_1C.address = addressOf(object);
    local.field_18.address = addressOf(object2);
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = 0;
    s32 value_4 = 0;
    for (; self != local.field_1C.get(); ++self) {
        local.field_14.address = addressOf(object2);
        local.field_10.address = addressOf(object2);
        if (object2) {
            exe::STL_CheckedStringVectorVector_CopyConstruct(object2, &local);
            value_4 = local.field_4;
        }
        const s32 value_42 = object2->field_4;
        object2->field_4 = self->field_4;
        self->field_4 = value_42;
        const s32 value_8 = object2->field_8;
        object2->field_8 = self->field_8;
        self->field_8 = value_8;
        const s32 value_C = object2->field_C;
        object2->field_C = self->field_C;
        object2 = advance(object2, 16);
        self->field_C = value_C;
    }
    if (value_4 != 0) {
        exe::STL_StringVectorRange_Destroy(value_4, local.field_8, &local, object2);
        exe::free(value_4);
    }
    return object2;
}

// 6D2FF0
AirFieldLockSingleton* AirFieldLockSingleton_Construct(AirFieldLockSingleton* self) {
    self->field_0 = kTable_AirFieldLockSingleton;
    self->field_4 = exe::CriticalSection_Create();
    return self;
}

// 7BCFA0
// to polish: 7 places without a name, block left with break
float WeaponController_TorpedoRunValue(WeaponController* self) {
    const s32 value_994 = self->field_994;
    s32 value{};
    float x_E4{};
    if (value_994 < 4) {
        value = 0;
        x_E4 = 3.4028235e+38f;
    }
    else {
        s32 value2 = (u32(value_994 - 4) >> 2) + 1;
        auto* object = &self->field_978;
        value = value2 * 4;
        x_E4 = 3.4028235e+38f;
        Object_38* object2{};
        float x_E42{};
        Object_41* child_342{};
        float x_E43{};
        Object_37* child_34{};
        float x_E44{};
        Object_44* child_343{};
        for (;;) {
            do {
                object2 = pointer<Object_38>(at<s32>(pointer<u8>(at<s32>(pointer<u8>(at<s32>(object, -4)), 1016)), 52));
                if (object2->field_8 == 10) {
                    x_E43 = object2->field_E4;
                    if (!(x_E43 > x_E4)) break;
                }
                x_E43 = x_E4;
            } while (false);
            do {
                child_342 = object->field_0->field_3F8->field_34.get();
                if (child_342->field_8 == 10) {
                    x_E42 = child_342->field_E4;
                    if (!(x_E42 > x_E43)) break;
                }
                x_E42 = x_E43;
            } while (false);
            do {
                child_343 = object->field_4->field_3F8->field_34.get();
                if (child_343->field_8 == 10) {
                    x_E44 = child_343->field_E4;
                    if (!(x_E44 > x_E42)) break;
                }
                x_E44 = x_E42;
            } while (false);
            do {
                child_34 = object->field_8->field_3F8->field_34.get();
                if (child_34->field_8 == 10) {
                    x_E4 = child_34->field_E4;
                    if (!(x_E4 > x_E44)) break;
                }
                x_E4 = x_E44;
            } while (false);
            object = advance(object, 16);
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    if (value < value_994) {
        auto* object3 = as<Object_34>(advance(self, value * 4 + 2420));
        s32 value4 = value_994 - value;
        for (;;) {
            auto* child_344 = object3->field_0->field_3F8->field_34.get();
            if (child_344->field_8 == 10) {
                const float x_E45 = child_344->field_E4;
                if (!(x_E45 > x_E4)) x_E4 = x_E45;
            }
            object3 = advance(object3, 4);
            const s32 value5 = value4 - 1;
            if (value4 == 1) break;
            value4 = value5;
        }
    }
    return x_E4;
}

// 7CD370
// to polish: 3 places without a name
void STL_UninitFillN(Object_18* self, s32 extra, Object_19* object, u32, u32, u32) {
    auto* object2 = as<Object_20>(advance(self, 12));
    for (;;) {
        if (extra == 0) return;
        if (self) {
            self->field_0.address = 0;
            auto* child_0 = object->field_0.get();
            if (child_0) {
                self->field_0.address = addressOf(child_0);
                hold(child_0);
            }
            at<float>(object2, -8) = object->field_4;
            at<float>(object2, -4) = object->field_8;
            object2->field_0 = object->field_C;
        }
        --extra;
        self = advance(self, 16);
        object2 = advance(object2, 16);
    }
}

// 829BC0
// to polish: 6 places without a name
Object_2* STL_CopyBackwardRefPtr(Object_1* object, Object_1* object2, Object_2* object3) {
    if (object != object2) {
        const s32 global_CE221C = g_CE221C;
        do {
            Object_3* object4 = pointer<Object_3>(at<s32>(object2, -4));
            Object_3* object5 = pointer<Object_3>(at<s32>(object3, -4));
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

// 82A3F0
void STL_FillRefPtr(Ref<Object_4>* to, Ref<Object_4>* to2, Ref<Object_4>* to3) {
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

// 82AF70
void function_82AF70(u32 arg1, u32 arg2, u32 arg3) {
    exe::STL_CopyBackwardRefPtr(arg1, arg2, arg3);
}

// 82C710
Object_6* function_82C710(Object_5* self, Object_6* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 value_8 = self->field_8;
        exe::STL_CopyRefPtr(arg5, value_8, arg3);
        const s32 value = arg3 + (value_8 - arg5 >> 2) * 4;
        exe::STL_DestroyRangeRefPtr(value, self->field_8, self, object);
        self->field_8 = value;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 82CB20
void STL_Vector_InsertN(Object_7* self, u32, u32 arg2, u32 arg3, Ref<Object_8>* to) {
    auto* to2 = (*to).get();
    Ref<Object_8> local{};
    local.address = 0;
    if (to2) {
        local.address = addressOf(to2);
        hold(to2);
    }
    const u32 value_4 = self->field_4;
    const u32 value = value_4 != 0u ? u32(self->field_C - s32(value_4) >> 2) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
        if (u32(s32(maxItems(4)) - value2) < arg3) exe::function_82BA50();
        const s32 value3 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const u32 value_8 = self->field_8;
            if (u32(s32(value_8 - arg2) >> 2) >= arg3) {
                const s32 value4 = arg3 * 4;
                const u32 value5 = s32(value_8) - value4;
                self->field_8 = exe::function_82C7C0(self, value5, value_8, value_8);
                exe::function_82AF70(arg2, value5, value_8);
                exe::STL_FillRefPtr(arg2, value4 + s32(arg2), &local);
            }
            else {
                const s32 value6 = arg3 * 4;
                exe::function_82C7C0(self, arg2, value_8, value6 + s32(arg2));
                const u32 value_82 = self->field_8;
                exe::function_82C250(self, value_82, s32(arg3) - (s32(value_82 - arg2) >> 2), &local);
                self->field_8 = s32(self->field_8) + value6;
                exe::STL_FillRefPtr(arg2, s32(self->field_8) - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(4)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            const u32 result = exe::function_828930(bad_alloc_std);
            const u32 result2 = exe::function_82C250(self, exe::function_82B4D0(self->field_4, arg2, result, self, arg3, 0), arg3, &local);
            exe::function_82B4D0(arg2, self->field_8, result2, self, arg3, arg2 & 0xFFFFFF00u);
            const u32 value_42 = self->field_4;
            const s32 value10 = value_42 != 0u ? s32(self->field_8 - value_42) >> 2 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_42 != 0u) {
                exe::STL_DestroyRangeRefPtr(value_42, self->field_8, self, arg3);
                exe::free(self->field_4);
            }
            self->field_C = s32(result) + s32(addressOf(bad_alloc_std)) * 4;
            self->field_8 = s32(result) + value11 * 4;
            self->field_4 = result;
        }
    }
    auto* local2 = local.get();
    if (local2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&local2->field_4}) == 0) callVirtual(local2, 0);
}

// 8E70B0
void STL_PowerupClassPair_Destroy(String* self) {
    exe::PowerupClass_Destroy(advance(self, 8));
    self->destroy();
}

// 8E7AE0
// to polish: 2 places without a name
String* STL_PowerupClassMapValue_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::PowerupClass_CopyConstruct(advance(self, 8), advance(string, 8));
    return self;
}

// 8E7C80
String* STL_PowerupClassPair_Construct(String* self, String* string, PowerupClass* powerupClass) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::PowerupClass_CopyConstruct(advance(self, 8), powerupClass);
    return self;
}

// 96D9F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_96D9F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = arg1;
    edx = arg3;
    word4 = esi;
    esi = ecx;
    ecx = arg2;
    memory<u32>(esi) = eax;
    eax = arg4;
    memory<u32>(esi + 4) = ecx;
    memory<u32>(esi + 8) = edx;
    ecx = memory<u32>(eax);
    memory<u32>(esi + 0xC) = ecx;
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x14) = float(fpu.pop());
    memory<u32>(esi + 0x18) = 0;
    eax = memory<u32>(eax + 0xC);
    if (eax == 0) goto at96DA37;
    memory<u32>(esi + 0x18) = eax;
    eax += 4;
    word8 = eax;
    enter(c, entry - 8, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::shared::fn_96D9F0 + 0x47);
at96DA37:
    setLow(edx, part<u8>(arg5, 0));
    memory<u8>(esi + 0x1C) = u8(u8(edx));
    memory<u8>(esi + 0x1D) = u8(0);
    eax = esi;
    esi = word4;
    c.esp = entry + 0x18; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::function_43F880), "lanec_script", "function_43F880", GAME_MEMBER(function_43F880)},
    {EXE_ROW(fn::other::STL_MapNativeStringDword_ConstructNode), "lanec_script", "STL_MapNativeStringDword_ConstructNode", GAME_MEMBER(STL_MapNativeStringDword_ConstructNode)},
    {EXE_ROW(fn::script::STL_MapNativeStringDword_BuyNode), "lanec_script", "STL_MapNativeStringDword_BuyNode", GAME_STDCALL(STL_MapNativeStringDword_BuyNode)},
    {EXE_ROW(fn::other::STL_Tree_ConstructNode_00469F50), "lanec_script", "STL_Tree_ConstructNode", GAME_MEMBER(STL_Tree_ConstructNode)},
    {EXE_ROW(fn::script::STL_Tree_BuyNode_46A340), "lanec_script", "STL_Tree_BuyNode_46A340", GAME_STDCALL(STL_Tree_BuyNode_46A340)},
    {EXE_ROW(fn::script::STL_Tree_BuyNode_49CDC0), "lanec_script", "STL_Tree_BuyNode_49CDC0", GAME_STDCALL(STL_Tree_BuyNode_49CDC0)},
    {EXE_ROW(fn::other::STL_IntIntTreeTree_DestroySubtree_N20_0055AF60), "lanec_script", "STL_IntIntTreeTree_DestroySubtree_N20", GAME_MEMBER(STL_IntIntTreeTree_DestroySubtree_N20)},
    {EXE_ROW(fn::mission::clearBits), "lanec_script", "STL_BitVector_Clear", GAME_MEMBER(STL_BitVector_Clear)},
    {EXE_ROW(fn::planes::BSP_HudPlaneScreen_HideIndicatorGrid), "lanec_script", "HudPlaneScreen_HideIndicatorGrid", GAME_MEMBER(HudPlaneScreen_HideIndicatorGrid)},
    {EXE_ROW(fn::planes::BSP_HudPlaneScreen_UpdateDropIndicator), "lanec_script", "HudPlaneScreen_UpdateDropIndicator", GAME_MEMBER(HudPlaneScreen_UpdateDropIndicator)},
    {EXE_ROW(fn::script::function_637790), "lanec_script", "function_637790", GAME_MEMBER(function_637790)},
    {EXE_ROW(fn::script::function_6377B0), "lanec_script", "function_6377B0", GAME_MEMBER(function_6377B0)},
    {EXE_ROW(fn::script::STL_StringVectorGroupRange_TransferToEmpty), "lanec_script", "STL_StringVectorGroupRange_TransferToEmpty", GAME_REGISTERS(STL_StringVectorGroupRange_TransferToEmpty)},
    {EXE_ROW(fn::script::AirFieldLockSingleton_Construct), "lanec_script", "AirFieldLockSingleton_Construct", GAME_MEMBER(AirFieldLockSingleton_Construct)},
    {EXE_ROW(fn::weapons::BSP_WeaponController_TorpedoRunValue), "lanec_script", "WeaponController_TorpedoRunValue", GAME_MEMBER(WeaponController_TorpedoRunValue)},
    {EXE_ROW(fn::app::STL_UninitFillN_007cd370), "lanec_script", "STL_UninitFillN", GAME_REGISTERS(STL_UninitFillN)},
    {EXE_ROW(fn::other::STL_CopyBackwardRefPtr_00829BC0), "lanec_script", "STL_CopyBackwardRefPtr", GAME_CDECL(STL_CopyBackwardRefPtr)},
    {EXE_ROW(fn::other::STL_FillRefPtr_0082A3F0), "lanec_script", "STL_FillRefPtr", GAME_CDECL(STL_FillRefPtr)},
    {EXE_ROW(fn::script::fn_82AF70), "lanec_script", "function_82AF70", GAME_CDECL(function_82AF70)},
    {EXE_ROW(fn::script::fn_82C710), "lanec_script", "function_82C710", GAME_MEMBER(function_82C710)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_0082CB20), "lanec_script", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::other::STL_PowerupClassPair_Destroy), "lanec_script", "STL_PowerupClassPair_Destroy", GAME_MEMBER(STL_PowerupClassPair_Destroy)},
    {EXE_ROW(fn::script::STL_PowerupClassMapValue_CopyConstruct), "lanec_script", "STL_PowerupClassMapValue_CopyConstruct", GAME_MEMBER(STL_PowerupClassMapValue_CopyConstruct)},
    {EXE_ROW(fn::other::STL_PowerupClassPair_Construct), "lanec_script", "STL_PowerupClassPair_Construct", GAME_MEMBER(STL_PowerupClassPair_Construct)},
    {s32(game::exe::fn::shared::fn_96D9F0), "lanec_script", "sub_96D9F0", enter_96D9F0},
};
extern "C" const x32::Fn k3a_0044CD80 = GAME_MEMBER(STL_MapNativeStringDword_ConstructNode); extern "C" void k3_0044CD80(x32::Cpu& c) { k3a_0044CD80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00469F50 = GAME_MEMBER(STL_Tree_ConstructNode); extern "C" void k3_00469F50(x32::Cpu& c) { k3a_00469F50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055AF60 = GAME_MEMBER(STL_IntIntTreeTree_DestroySubtree_N20); extern "C" void k3_0055AF60(x32::Cpu& c) { k3a_0055AF60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F6190 = GAME_MEMBER(STL_BitVector_Clear); extern "C" void k3_005F6190(x32::Cpu& c) { k3a_005F6190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CD370 = GAME_REGISTERS(STL_UninitFillN); extern "C" void k3_007CD370(x32::Cpu& c) { k3a_007CD370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00829BC0 = GAME_CDECL(STL_CopyBackwardRefPtr); extern "C" void k3_00829BC0(x32::Cpu& c) { k3a_00829BC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082A3F0 = GAME_CDECL(STL_FillRefPtr); extern "C" void k3_0082A3F0(x32::Cpu& c) { k3a_0082A3F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082AF70 = GAME_CDECL(function_82AF70); extern "C" void k3_0082AF70(x32::Cpu& c) { k3a_0082AF70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082C710 = GAME_MEMBER(function_82C710); extern "C" void k3_0082C710(x32::Cpu& c) { k3a_0082C710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082CB20 = GAME_MEMBER(STL_Vector_InsertN); extern "C" void k3_0082CB20(x32::Cpu& c) { k3a_0082CB20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E70B0 = GAME_MEMBER(STL_PowerupClassPair_Destroy); extern "C" void k3_008E70B0(x32::Cpu& c) { k3a_008E70B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E7C80 = GAME_MEMBER(STL_PowerupClassPair_Construct); extern "C" void k3_008E7C80(x32::Cpu& c) { k3a_008E7C80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0096D9F0 = &::game::xscript43f880::enter_96D9F0; extern "C" void k3_0096D9F0(x32::Cpu& c) { k3a_0096D9F0(c); }   // K3 direct target (batch 6: adapter of this module)
