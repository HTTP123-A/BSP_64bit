// xrender4fc490_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xrender4fc490_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrender4fc490 {
namespace {
// 4FC490
s32 function_4FC490(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg2 - arg1 >> 2;
    const s32 value2 = value * 4;
    const s32 value3 = value2 + arg3;
    if (value > 0) exe::memmove_s(arg3, value2, arg1, value2);
    return value3;
}

// 4FDCA0
void function_4FDCA0(Object_35* self) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(at<u32>(self, 4), value_8);
    const s32 value_4 = self->field_4;
    checked::checkIteratorRange(value_4, self->field_8);
    u32 local[2]{};
    exe::STL_CheckedDwordVector_EraseRange(self, local, self, value_4, self, value_8);
}

// 6970D0
void STL_UninitFillN(Object_24* self, s32 i, s32* to, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) self->field_0 = *to;
        self = advance(self, 4);
    }
}

// 70F3D0
s32 STL_PartGroupRows_Allocate(Bad_alloc_std* self) {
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

// 70F900
// to polish: 4 places without a name
s32 STL_LegacySboString_FindFirstOf(Object_25* self, s32 arg1, u32 arg2, s32 arg3) {
    if (arg3 == 0) return -1;
    const u32 value_14 = self->field_14;
    if (arg2 >= value_14) return -1;
    const u32 value_18 = self->field_18;
    auto* object = &self->field_4;
    auto* object2 = value_18 < 16u ? object : pointer<Object_26>(at<s32>(object, 0));
    auto* object3 = as<Object_27>(&object2->items_0[s32(value_14)]);
    auto* object4 = value_18 < 16u ? object : pointer<Object_26>(at<s32>(object, 0));
    auto* object5 = as<Object_27>(&object4->items_0[s32(arg2)]);
    if (object5 >= object3) return -1;
    while (exe::memchr(arg1, s8(object5->field_0), arg3) == 0) {
        object5 = advance(object5, 1);
        if (object5 >= object3) return -1;
    }
    if (self->field_18 >= 16u) object = pointer<Object_26>(at<s32>(object, 0));
    return s32(addressOf(object5) - addressOf(object));
}

// 711460
Object_38* CollisionShapeList_BuyNode(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_38>(allocate(48u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    exe::UnitPartCollisionShape_CopyConstruct(&allocate2->field_8, arg3);
    return allocate2;
}

// 711E60
void STL_xlen_throw() {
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

// 711F70
void STL_PartGroupRows_DestroyRange(Object_41* self, Object_41* object, u32, u32) {
    for (; self != object; ++self) {
        const s32 value_4 = self->field_4;
        if (value_4 != 0) exe::free_BF65AC(value_4);
        self->field_4 = 0;
        self->field_8 = 0;
        self->field_C = 0;
    }
}

// 712100
Object_35* STL_Vector_Assign(Object_35* self, Object_35* rhs) {
    if (self != rhs) {
        const s32 value_4 = rhs->field_4;
        if (value_4 != 0) {
            const s32 value_8 = rhs->field_8;
            const u32 value = value_8 - value_4 >> 2;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 2) : 0u;
                if (value <= value2) {
                    exe::function_4FC490(value_4, value_8, value_42);
                    const s32 value_43 = rhs->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = self->field_4 + (rhs->field_8 - value_43 >> 2) * 4;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 2) : 0u;
                if (value <= value4) {
                    const s32 value5 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
                    const s32 value6 = value_4 + value5 * 4;
                    exe::function_4FC490(value_4, value6, value_42);
                    self->field_8 = exe::STL_MoveDwords(value6, rhs->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) exe::free_BF65AC(value_42);
                const s32 value_44 = rhs->field_4;
                const s32 value7 = value_44 != 0 ? rhs->field_8 - value_44 >> 2 : 0;
                if (exe::TMPL_DwordVector_ConstructN(self, value7)) {
                    self->field_8 = exe::STL_MoveDwords(rhs->field_4, rhs->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::function_4FDCA0(self);
    }
    return self;
}

// 712900
s32 STL_PartGroupRows_AssignForward(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i >> 4) * 16 + arg3;
    const s32 value2 = arg3 - i;
    for (; i != arg2; i += 16) exe::STL_Vector_Assign(i + value2, i);
    return value;
}

// 712940
void STL_PartGroupRows_AssignRepeated(s32 i, s32 arg2, s32 arg3) {
    for (; i != arg2; i += 16) exe::STL_Vector_Assign(i, arg3);
}

// 712A10
Object_43* STL_PartGroupRows_TransferConstruct(Object_42* self, Object_42* object, Object_43* object2, u32, u32, u32) {
    Object_44 local{};
    local.field_1C.address = addressOf(object);
    local.field_18.address = addressOf(object2);
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = 0;
    for (; self != local.field_1C.get(); ++self) {
        local.field_14.address = addressOf(object2);
        local.field_10.address = addressOf(object2);
        if (object2) exe::STL_CheckedDwordVector_CopyConstruct(object2, &local);
        const s32 value_4 = object2->field_4;
        object2->field_4 = self->field_4;
        self->field_4 = value_4;
        const s32 value_8 = object2->field_8;
        object2->field_8 = self->field_8;
        self->field_8 = value_8;
        const s32 value_C = object2->field_C;
        object2->field_C = self->field_C;
        object2 = advance(object2, 16);
        self->field_C = value_C;
    }
    const s32 value_42 = local.field_4;
    if (value_42 != 0) exe::free_BF65AC(value_42);
    return object2;
}

// 712AF0
// to polish: 4 places without a name
void STL_SwapBackward_Vector16(Object_45* first, Object_45* last, Object_46* dstLast) {
    if (first != last) {
        for (;;) {
            const s32 value = at<s32>(dstLast, -12);
            auto* object = advance(last, -16);
            --dstLast;
            dstLast->field_4 = at<s32>(last, -12);
            object->field_4 = value;
            const s32 value_8 = dstLast->field_8;
            dstLast->field_8 = object->field_8;
            object->field_8 = value_8;
            const s32 value_C = dstLast->field_C;
            dstLast->field_C = object->field_C;
            object->field_C = value_C;
            if (object == first) break;
            last = object;
        }
    }
}

// 716B50
void STL_UninitFillN8(Object_20* self, s32 i, Object_21* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 717880
// to polish: 4 places without a name
void STL_CopyBackward8(Object_22* object, Object_22* object2, s32 arg3) {
    if (object != object2) {
        Object_23* object3 = pointer<Object_23>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 8EEB10
void PropertyHash64Iterator_Begin(PropertyHash64Iterator* self) {
    auto* child_0 = self->field_0.get();
    if (child_0->field_4 == 0) {
        self->field_4.address = 0;
        return;
    }
    self->field_8 = 0u;
    if (!child_0->items_8[0]) {
        u32 value{};
        do {
            const u32 value_8 = self->field_8;
            if (value_8 >= 64u) break;
            value = value_8 + 1;
            self->field_8 = value;
        } while (!child_0->items_8[s32(value)]);
    }
    self->field_4.address = child_0->items_8[s32(self->field_8)].address;
}

// 8EEB60
bool PropertyHash64Iterator_NextCopy(PropertyHash64Iterator* self) {
    auto* child_4 = self->field_4.get();
    if (child_4) {
        auto* child_C = child_4->field_C.get();
        if (!child_C) {
            ++self->field_8;
            u32 value_8 = self->field_8;
            if (value_8 < 64u) {
                auto* child_0 = self->field_0.get();
                while (!child_0->items_8[s32(value_8)]) {
                    ++value_8;
                    self->field_8 = value_8;
                    if (value_8 >= 64u) break;
                }
            }
            const u32 value_82 = self->field_8;
            if (value_82 >= 64u) {
                self->field_4.address = 0;
                return self->field_4.address != 0;
            }
            child_C = self->field_0->items_8[s32(value_82)].get();
        }
        self->field_4.address = addressOf(child_C);
    }
    return self->field_4.address != 0;
}

// 92E1B0
Object_34* function_92E1B0(Object_33* self, Object_33* object, Object_34* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
            object2->field_C = self->field_C;
            object2->field_10 = self->field_10;
        }
        object2 = advance(object2, 20);
    }
    return object2;
}

// 9542B0
bool Unit_HasWeaponGroup(Unit* self, s32 arg1) {
    switch (arg1) {
    case 0: {
        return true;
    }
    case 2: {
        const s32 value_194 = self->field_194;
        if (value_194 != 9) {
            const s32 value_18EC = g_E188A8->field_18EC;
            if (value_194 != value_18EC && !exe::Unit_IsRoleOpenToSlot(self, 2, value_18EC)) break;
        }
        if (callVirtual<bool>(self, 23, {8})) {
            auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(self);
            if (-3.0f > worldPositionRefreshed->field_4) break;
        }
        auto* firstChild = self->firstChild.get();
        while (firstChild) {
            if (callVirtual<bool>(firstChild, 23 /* IsKindOf */, {32}) && exe::Gun_IsAntiAirKind(firstChild)) return true;
            firstChild = firstChild->next.get();
        }
        break;
    }
    case 3: {
        const s32 value_198 = self->field_198;
        if (value_198 == 9 || value_198 == g_E188A8->field_18EC) {
            if (callVirtual<bool>(self, 23, {8})) {
                auto* worldPositionRefreshed2 = exe::EntityPose_GetWorldPositionRefreshed(self);
                if (-3.0f > worldPositionRefreshed2->field_4) break;
            }
            auto* firstChild2 = self->firstChild.get();
            while (firstChild2) {
                if (callVirtual<bool>(firstChild2, 23 /* IsKindOf */, {32}) && exe::Gun_IsArtilleryKind(firstChild2)) return true;
                firstChild2 = firstChild2->next.get();
            }
        }
        break;
    }
    case 4: {
        const s32 value_19C = self->field_19C;
        if ((value_19C == 9 || value_19C == g_E188A8->field_18EC) && (!callVirtual<bool>(self, 23, {8}) || exe::Submarine_IsShallowEnoughToEngage(self))) {
            auto* firstChild3 = self->firstChild.get();
            while (firstChild3) {
                if (callVirtual<bool>(firstChild3, 23 /* IsKindOf */, {32}) && firstChild3->gunClass->field_80 == 7) return true;
                firstChild3 = firstChild3->next.get();
            }
        }
        break;
    }
    case 5: {
        const s32 value_1A4 = self->field_1A4;
        if (value_1A4 == 9 || value_1A4 == g_E188A8->field_18EC) {
            auto* firstChild4 = self->firstChild.get();
            while (firstChild4) {
                if (callVirtual<bool>(firstChild4, 23 /* IsKindOf */, {32})) {
                    const s32 value_80 = firstChild4->gunClass->field_80;
                    if (value_80 == 8 || value_80 == 9) return true;
                }
                firstChild4 = firstChild4->next.get();
            }
        }
        break;
    }
    }
    return false;
}

// 9C7A80
// to polish: block left with break
void BotTaskDiveBombApproach_Update(BotTaskDiveBombApproach* self, float dt, s32 diving) {
    self->field_C4 = dt + self->field_C4;
    exe::BotApproachTargetRef_Update(&self->field_30, dt);
    auto* child_C = self->field_C.get();
    self->field_AC = child_C->field_398;
    float x = child_C->field_39C - self->field_A8 * 0.05f;
    const float x_A8 = self->field_A8;
    if (x > x_A8) x = x_A8;
    self->field_A8 = x;
    const bool hasGeneralBombOrdnance = exe::WeaponController_HasGeneralBombOrdnance(self->weaponController_4, 0);
    self->field_D1 = hasGeneralBombOrdnance;
    if (self->field_48 == 0) {
        self->field_D0 = 0;
        return;
    }
    auto* weaponController_4 = self->weaponController_4.get();
    if (weaponController_4->field_C8 == 0) exe::EntityPose_RefreshWorld(weaponController_4, hasGeneralBombOrdnance);
    Vector2f vector2f{};
    auto* result = callVirtual<Vec3*>(self, 0, {&vector2f});
    vector2f.field_C = result->x - weaponController_4->field_FC;
    vector2f.field_10 = result->y - weaponController_4->field_100;
    vector2f.field_14 = result->z - weaponController_4->field_104;
    const float x_14 = vector2f.field_14;
    const float x_C = vector2f.field_C;
    const float x2 = x_14 * x_14 + x_C * x_C;
    const float x3 = !(x2 > 1e-10) ? 0.0f : std::sqrt(x2);
    const float x_142 = vector2f.field_14;
    const float x_C2 = vector2f.field_C;
    self->field_BC = x3;
    float x4 = 1.5707964f - float(std::atan2(double(x_142), double(x_C2)));
    if (0.0f > x4) x4 += 6.2831855f;
    Object_7* child_C2{};
    do {
        self->field_C0 = x4;
        if (self->field_D0 == 0) {
            if (!(self->field_B8 > x3)) {
                child_C2 = nullptr;
                break;
            }
        }
        else if ((self->field_C->field_369 == 0 || g_E17BF2 == 0) && !(self->field_B8 + 1e+02f > x3)) {
            child_C2 = nullptr;
            break;
        }
        child_C2 = pointer<Object_7>(0x1);
    } while (false);
    self->field_D0 = addressOf(child_C2);
    if (self->field_D1 == 0) {
        child_C2 = self->field_C.get();
        if (child_C2->field_369 == 0 || g_E17BF2 == 0) {
            auto* weaponController_3D0 = child_C2->weaponController_3D0.get();
            if (weaponController_3D0 != self->weaponController_4.get()) {
                if (weaponController_3D0->field_C8 == 0) exe::EntityPose_RefreshWorld(weaponController_3D0, child_C2);
                const float x_FC = weaponController_3D0->field_FC;
                const float x_104 = weaponController_3D0->field_104;
                auto* result2 = callVirtual<Vec3*>(self, 0, {&vector2f});
                const float z = result2->z;
                vector2f.field_0 = result2->x - x_FC;
                vector2f.field_4 = z - x_104;
                const float lengthWithCutoff = exe::Vector2f_LengthWithCutoff(&vector2f);
                child_C2 = pointer<Object_7>(self->field_B8 > lengthWithCutoff);
                self->field_D0 = u8(self->field_D0 & u8(addressOf(child_C2)));
            }
        }
    }
    if (u8(diving) == 0 && self->field_D0 == 0) {
        auto* weaponController_42 = self->weaponController_4.get();
        if (weaponController_42->field_C8 == 0) exe::EntityPose_RefreshWorld(weaponController_42, child_C2);
        self->field_D8 = weaponController_42->field_FC;
        self->field_DC = weaponController_42->field_100;
        self->field_E0 = weaponController_42->field_104;
        auto* result3 = callVirtual<Object_9*>(self, 0, {&vector2f.field_C});
        self->field_DC = result3->field_4;
    }
    else {
        exe::BotTask_SetOwner25C(self->botTask_18, self->field_48);
        const float x5 = exe::Weapon_DropFallTime(self->weaponController_4, -0.0f - vector2f.field_10) + 0.1f;
        auto* result4 = callVirtual<Object_7*>(self->weaponController_4.get(), 13, {&vector2f.field_C});
        auto* weaponController_43 = self->weaponController_4.get();
        const s32 value_C8 = weaponController_43->field_C8;
        vector2f.field_0 = result4->field_0 * x5;
        vector2f.field_8 = x5 * result4->field_8;
        if (value_C8 == 0) exe::EntityPose_RefreshWorld(weaponController_43, result4);
        vector2f.field_C = weaponController_43->field_FC + vector2f.field_0;
        vector2f.field_10 = weaponController_43->field_100 + 0.0f;
        vector2f.field_14 = weaponController_43->field_104 + vector2f.field_8;
        self->field_D8 = vector2f.field_C;
        self->field_DC = vector2f.field_10;
        self->field_E0 = vector2f.field_14;
        auto* result5 = callVirtual<Object_10*>(self, 0, {&vector2f.field_C});
        self->field_DC = result5->field_4;
        const float x6 = self->field_C8 + x5;
        if (!(0.0f > x6)) {
            if (!(x6 > 3e+01f)) {
                self->field_74 = x6;
                return;
            }
            self->field_74 = 3e+01f;
            return;
        }
    }
    self->field_74 = 0.0f;
}

// 9C82D0
void BotTaskDiveBomb_SetState(BotTaskDiveBomb* self, Object_15* object) {
    auto* child_310 = self->field_310.get();
    if (object != child_310) {
        if (child_310) callVirtual(child_310, 2);
        self->field_310.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// A4C2D0
void function_A4C2D0(u32) {

}

// B253E0
// to polish: 3 places without a name
bool remove_native_vertex_shader_registry(Object_16* self, s32* pointerCell) {
    auto* child_0 = self->field_0.get();
    const s32 value_4 = self->field_4;
    const u32 value = addressOf(advance(child_0, value_4 * 4));
    s32 value2{};
    if (addressOf(child_0) >= value) {
        value2 = -1;
    }
    else {
        const s32 pointerCell2 = *pointerCell;
        auto* object = child_0;
        while (object->items_0[0] != pointerCell2) {
            object = advance(object, 4);
            if (addressOf(object) >= value) return false;
        }
        value2 = s32(addressOf(object) - addressOf(child_0)) >> 2;
        if (value2 != -1) {
            if (value2 != value_4 - 1) at<s32>(child_0, value2 * 4) = at<s32>(child_0, value_4 * 4 + -4);
            --self->field_4;
        }
    }
    return value2 != -1;
}

// B25450
// to polish: 3 places without a name
bool remove_native_pixel_shader_registry(Object_18* self, s32* pointerCell) {
    auto* child_0 = self->field_0.get();
    const s32 value_4 = self->field_4;
    const u32 value = addressOf(advance(child_0, value_4 * 4));
    s32 value2{};
    if (addressOf(child_0) >= value) {
        value2 = -1;
    }
    else {
        const s32 pointerCell2 = *pointerCell;
        auto* object = child_0;
        while (object->items_0[0] != pointerCell2) {
            object = advance(object, 4);
            if (addressOf(object) >= value) return false;
        }
        value2 = s32(addressOf(object) - addressOf(child_0)) >> 2;
        if (value2 != -1) {
            if (value2 != value_4 - 1) at<s32>(child_0, value2 * 4) = at<s32>(child_0, value_4 * 4 + -4);
            --self->field_4;
        }
    }
    return value2 != -1;
}

// B40B40
// to polish: 6 places without a name
void MaterialThirdStates_Reserve_Provisional(MaterialThirdStates* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 12);
    auto* object = new_;
    const s32 value = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            auto* object2 = as<Object_3>(advance(child_0, i * 12));
            at<s32>(object, i * 12) = at<s32>(child_0, i * 12);
            at<s32>(object, i * 12 + 4) = object2->field_4;
            at<s32>(object, i * 12 + 8) = object2->field_8;
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_4FC490), "lanec_render", "function_4FC490", GAME_CDECL(function_4FC490)},
    {EXE_ROW(fn::scene::fn_4FDCA0), "lanec_render", "function_4FDCA0", GAME_MEMBER(function_4FDCA0)},
    {EXE_ROW(fn::render::STL_UninitFillN), "lanec_render", "STL_UninitFillN", GAME_REGISTERS(STL_UninitFillN)},
    {EXE_ROW(fn::other::STL_PartGroupRows_Allocate_0070f3d0), "lanec_render", "STL_PartGroupRows_Allocate", GAME_MEMBER(STL_PartGroupRows_Allocate)},
    {EXE_ROW(fn::other::STL_LegacySboString_FindFirstOf_0070f900), "lanec_render", "STL_LegacySboString_FindFirstOf", GAME_MEMBER(STL_LegacySboString_FindFirstOf)},
    {EXE_ROW(fn::other::BSP_CollisionShapeList_BuyNode), "lanec_render", "CollisionShapeList_BuyNode", GAME_STDCALL(CollisionShapeList_BuyNode)},
    {EXE_ROW(fn::other::STL_xlen_throw_00711e60), "lanec_render", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::other::STL_PartGroupRows_DestroyRange_00711f70), "lanec_render", "STL_PartGroupRows_DestroyRange", GAME_REGISTERS(STL_PartGroupRows_DestroyRange)},
    {EXE_ROW(fn::other::STL_Vector_Assign_00712100), "lanec_render", "STL_Vector_Assign", GAME_MEMBER(STL_Vector_Assign)},
    {EXE_ROW(fn::other::STL_PartGroupRows_AssignForward_00712900), "lanec_render", "STL_PartGroupRows_AssignForward", GAME_CDECL(STL_PartGroupRows_AssignForward)},
    {EXE_ROW(fn::other::STL_PartGroupRows_AssignRepeated_00712940), "lanec_render", "STL_PartGroupRows_AssignRepeated", GAME_CDECL(STL_PartGroupRows_AssignRepeated)},
    {EXE_ROW(fn::other::STL_PartGroupRows_TransferConstruct_00712a10), "lanec_render", "STL_PartGroupRows_TransferConstruct", GAME_REGISTERS(STL_PartGroupRows_TransferConstruct)},
    {EXE_ROW(fn::other::STL_SwapBackward_Vector16_00712af0), "lanec_render", "STL_SwapBackward_Vector16", GAME_CDECL(STL_SwapBackward_Vector16)},
    {EXE_ROW(fn::render::STL_UninitFillN8), "lanec_render", "STL_UninitFillN8", GAME_REGISTERS(STL_UninitFillN8)},
    {EXE_ROW(fn::render::STL_CopyBackward8), "lanec_render", "STL_CopyBackward8", GAME_CDECL(STL_CopyBackward8)},
    {EXE_ROW(fn::other::BSP_PropertyHash64Iterator_Begin), "lanec_render", "PropertyHash64Iterator_Begin", GAME_MEMBER(PropertyHash64Iterator_Begin)},
    {EXE_ROW(fn::other::BSP_PropertyHash64Iterator_NextCopy), "lanec_render", "PropertyHash64Iterator_NextCopy", GAME_MEMBER(PropertyHash64Iterator_NextCopy)},
    {EXE_ROW(fn::effects::fn_92E1B0), "lanec_render", "function_92E1B0", GAME_REGISTERS(function_92E1B0)},
    {EXE_ROW(fn::unit::hasWeaponGroup), "lanec_render", "Unit_HasWeaponGroup", GAME_MEMBER(Unit_HasWeaponGroup)},
    {EXE_ROW(fn::render::BotTaskDiveBombApproach_Update), "lanec_render", "BotTaskDiveBombApproach_Update", GAME_MEMBER(BotTaskDiveBombApproach_Update)},
    {EXE_ROW(fn::weapons::BSP_BotTaskDiveBomb_SetState), "lanec_render", "BotTaskDiveBomb_SetState", GAME_MEMBER(BotTaskDiveBomb_SetState)},
    {EXE_ROW(fn::menu::soundAnswerCall), "lanec_render", "function_A4C2D0", GAME_STDCALL(function_A4C2D0)},
    {EXE_ROW(fn::render::remove_native_vertex_shader_registry), "lanec_render", "remove_native_vertex_shader_registry", GAME_MEMBER(remove_native_vertex_shader_registry)},
    {EXE_ROW(fn::render::remove_native_pixel_shader_registry), "lanec_render", "remove_native_pixel_shader_registry", GAME_MEMBER(remove_native_pixel_shader_registry)},
    {EXE_ROW(fn::render::MaterialThirdStates_Reserve_Provisional), "lanec_render", "MaterialThirdStates_Reserve_Provisional", GAME_MEMBER(MaterialThirdStates_Reserve_Provisional)},
};
extern "C" const x32::Fn k3a_0070F900 = GAME_MEMBER(STL_LegacySboString_FindFirstOf); extern "C" void k3_0070F900(x32::Cpu& c) { k3a_0070F900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FC490 = GAME_CDECL(function_4FC490); extern "C" void k3_004FC490(x32::Cpu& c) { k3a_004FC490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FDCA0 = GAME_MEMBER(function_4FDCA0); extern "C" void k3_004FDCA0(x32::Cpu& c) { k3a_004FDCA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070F3D0 = GAME_MEMBER(STL_PartGroupRows_Allocate); extern "C" void k3_0070F3D0(x32::Cpu& c) { k3a_0070F3D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00711E60 = GAME_STDCALL(STL_xlen_throw); extern "C" void k3_00711E60(x32::Cpu& c) { k3a_00711E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00711F70 = GAME_REGISTERS(STL_PartGroupRows_DestroyRange); extern "C" void k3_00711F70(x32::Cpu& c) { k3a_00711F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00712100 = GAME_MEMBER(STL_Vector_Assign); extern "C" void k3_00712100(x32::Cpu& c) { k3a_00712100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00712900 = GAME_CDECL(STL_PartGroupRows_AssignForward); extern "C" void k3_00712900(x32::Cpu& c) { k3a_00712900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00712940 = GAME_CDECL(STL_PartGroupRows_AssignRepeated); extern "C" void k3_00712940(x32::Cpu& c) { k3a_00712940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00712A10 = GAME_REGISTERS(STL_PartGroupRows_TransferConstruct); extern "C" void k3_00712A10(x32::Cpu& c) { k3a_00712A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00712AF0 = GAME_CDECL(STL_SwapBackward_Vector16); extern "C" void k3_00712AF0(x32::Cpu& c) { k3a_00712AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EEB10 = GAME_MEMBER(PropertyHash64Iterator_Begin); extern "C" void k3_008EEB10(x32::Cpu& c) { k3a_008EEB10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EEB60 = GAME_MEMBER(PropertyHash64Iterator_NextCopy); extern "C" void k3_008EEB60(x32::Cpu& c) { k3a_008EEB60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092E1B0 = GAME_REGISTERS(function_92E1B0); extern "C" void k3_0092E1B0(x32::Cpu& c) { k3a_0092E1B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009C82D0 = GAME_MEMBER(BotTaskDiveBomb_SetState); extern "C" void k3_009C82D0(x32::Cpu& c) { k3a_009C82D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4C2D0 = GAME_STDCALL(function_A4C2D0); extern "C" void k3_00A4C2D0(x32::Cpu& c) { k3a_00A4C2D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
