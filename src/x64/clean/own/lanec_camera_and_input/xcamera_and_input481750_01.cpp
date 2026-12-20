// xcamera_and_input481750_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xcamera_and_input481750_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input481750 {
namespace {
// 481750
s32 function_481750(Object_28* self, s32 index) {
    checked::checkIndex<4>(self, index);
    return s32(u32(self->field_4) + u32(index) * 4);
}

// 484270
Vec3* STL_inst(Object_17* self, Vec3* out, s32 index) {
    checked::checkIndex<12>(advance(self, 0x44), index);
    auto* p = as<Vec3>(advance(self->field_48, s32(u32(index) * 12)));
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    return out;
}

// 57E8D0
bool function_57E8D0(Object_35* self, Object_36* other) {
    const u32 owner = at<u32>(self, 0);
    checked::checkIterator(owner && owner == at<u32>(other, 0));
    return self->field_4 != other->field_4;
}

// 5B5E50
s32 function_5B5E50(Object_11* self, s32 arg1) {
    checked::checkIndex<12>(self, arg1);
    return s32(u32(self->field_4) + u32(arg1) * 12);
}

// 611C80
bool function_611C80(Object_5* self, Object_6* object) {
    const u32 owner = at<u32>(self, 0);
    checked::checkIterator(owner && owner == at<u32>(object, 0));
    return self->field_4 != object->field_4;
}

// 658FB0
s32 function_658FB0(Object_7* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    checked::checkIterator(u32(self->field_4) != at<u32>(at<u32>(self, 0), 4));
    return s32(u32(self->field_4) + 8);
}

// 658FE0
Object_9* function_658FE0(Object_8* self, Object_9* out, u32) {
    const s32 value_0 = self->field_0;
    auto* child_4 = self->field_4.get();
    out->field_0 = value_0;
    out->field_4.address = addressOf(child_4);
    checked::checkIterator(value_0 != 0);
    checked::checkIterator(self->field_4.address != at<u32>(u32(self->field_0), 4));
    self->field_4.address = self->field_4->field_0.address;
    return out;
}

// 77BCF0
Entity* Entity_AsKind1B(Entity* self) {
    if (self && callVirtual<bool>(self, 23 /* IsKindOf */, {27})) return self;
    return nullptr;
}

// 79D220
void STL_StringArrayPair_Destruct(String* self) {
    auto* podPointerArray = as<PodPointerArray>(advance(self, 8));
    exe::PodPointerArray_Resize(podPointerArray, 0);
    exe::free(podPointerArray->data);
    self->destroy();
}

// 82C830
void function_82C830(Object_45* self, Object_45* object, u32, u32) {
    for (; self != object; ++self) {
        const s32 value_4 = self->field_4;
        if (value_4 != 0) exe::free_BF65AC(value_4);
        self->field_4 = 0;
        self->field_8 = 0;
        self->field_C = 0;
    }
}

// 847210
void STL_UninitializedFillNShipyardNames(LegacySboString* self, s32 extra, s32 arg1, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) {
            self->field_18 = 15;
            self->field_14 = 0;
            self->field_4 = 0;
            exe::LegacySboString_AssignSubstring(self, arg1, 0, -1);
        }
        --extra;
        self = advance(self, 28);
    }
}

// 84AF00
HitRecord* function_84AF00(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 84u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return as<HitRecord>(allocate(u32(s32(addressOf(self)) * 84)));
}

// 84B970
void STL_DestroyRangeHitRecords(HitRecord* hitRecord, HitRecord* hitRecord2) {
    for (; hitRecord != hitRecord2; ++hitRecord) exe::HitRecord_Destroy(hitRecord);
}

// 84BA00
void function_84BA00() {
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

// 863B10
Object_42* STL_Tree_Find(Object_41* self, Object_42* object, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_43 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_43 local2{};
    Object_43* object2{};
    if (child_4 != child_43 && *to >= child_4->field_C) {
        object2 = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object2 = &local2;
    }
    auto* child_44 = object2->field_4.get();
    object->field_0.address = object2->field_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}

// 8777D0
// to polish: block left with break
bool UnitInstance_ApplyHitRecord(UnitTickableEntity* self, HitRecord* hit) {
    if (part<s32>(hit->unit, 52) != -1) {
        float result{};
        if (callVirtual<bool>(self, 23 /* IsKindOf */, {6}) && 0.0f > part<float>(hit->unit, 12)) {
            result = callVirtualFloat(self->field_354.get(), 9);
        }
        else {
            result = self->field_368;
        }
        float productForUnit{};
        do {
            if (!callVirtual<bool>(self, 23 /* IsKindOf */, {32})) {
                if (g_E0C978 != 0) {
                    auto* gameplayModifiers = g_F88C30.get();
                    if (gameplayModifiers->field_A0 != 0) {
                        productForUnit = exe::GameplayModifiers_ProductForUnit(gameplayModifiers, 2, self);
                        break;
                    }
                }
            }
            else {
                auto* unitTickableEntity_3F0 = self->unitTickableEntity_3F0.get();
                if (g_E0C978 != 0) {
                    auto* gameplayModifiers2 = g_F88C30.get();
                    if (gameplayModifiers2->field_A0 != 0) {
                        productForUnit = exe::GameplayModifiers_ProductForUnit(gameplayModifiers2, 2, unitTickableEntity_3F0);
                        break;
                    }
                }
            }
            productForUnit = 1.0f;
        } while (false);
        const float hullDamage = exe::HitRecord_HullDamage(hit, productForUnit * result);
        if (hullDamage > 0.0f) {
            part<float>(hit->unit, 72) = hullDamage;
            callVirtual(self, 107 /* ScaleDamageForPlayerUnit */, {hullDamage});
        }
    }
    if (part<s32>(hit->unit, 64) > 0) {
        s32 value = 0;
        s32 value2 = 0;
        s32 value3 = -1;
        float x = -3.4028235e+38f;
        float productForUnit2{};
        UnitTickableEntity* unitTickableEntity_3F02{};
        GameplayModifiers* gameplayModifiers3{};
        GameplayModifiers* gameplayModifiers4{};
        do {
            Object_21* object = pointer<Object_21>(part<s32>(hit->unit, 60) + value);
            if (object->field_4 != -1) {
                float result2{};
                if (object->field_0 == 4) {
                    result2 = callVirtualFloat(self->field_354.get(), 9);
                }
                else {
                    result2 = self->field_368;
                }
                do {
                    if (!callVirtual<bool>(self, 23 /* IsKindOf */, {32})) {
                        if (g_E0C978 != 0) {
                            gameplayModifiers4 = g_F88C30.get();
                            if (gameplayModifiers4->field_A0 != 0) {
                                productForUnit2 = exe::GameplayModifiers_ProductForUnit(gameplayModifiers4, 2, self);
                                break;
                            }
                        }
                    }
                    else {
                        unitTickableEntity_3F02 = self->unitTickableEntity_3F0.get();
                        if (g_E0C978 != 0) {
                            gameplayModifiers3 = g_F88C30.get();
                            if (gameplayModifiers3->field_A0 != 0) {
                                productForUnit2 = exe::GameplayModifiers_ProductForUnit(gameplayModifiers3, 2, unitTickableEntity_3F02);
                                break;
                            }
                        }
                    }
                    productForUnit2 = 1.0f;
                } while (false);
                const float partDamage = exe::HitRecord_PartDamage(hit, productForUnit2 * result2, value2);
                if (partDamage > x) {
                    value3 = value2;
                    x = partDamage;
                }
            }
            ++value2;
            value += 16;
        } while (value2 < part<s32>(hit->unit, 64));
        if (value3 > -1 && x > 0.0f) {
            part<float>(hit->unit, 72) = x;
            callVirtual(self, 107 /* ScaleDamageForPlayerUnit */, {x});
        }
    }
    return true;
}

// 907950
s32 function_907950(Object_37* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    checked::checkIterator(u32(self->field_4) != at<u32>(at<u32>(self, 0), 4));
    return s32(u32(self->field_4) + 12);
}

// 90E850
void* STL_KillListMap_Index(Object_30* self, u32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_3D == 0) {
        const u32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_3D == 0);
    }
    Object_31 local{};
    struct { Object_32 part; u8 rest[40]; } local2_{};
    Object_32& local2 = local2_.part;
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local2.field_0 = *key;
        local.field_28 = -1;
        local.field_2C = 0;
        local.field_32 = 1;
        local.field_33 = 0;
        std::memcpy(&local2.field_4, &local.field_8, 44u);
        auto* result = exe::function_90E0D0(self, &local, self, child_4, &local2);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return advance(child_4, 0x10);
}

// 926670
Object_3* STL_list_BuyNodeHitRecord(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_3>(allocate(104u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    exe::ThinkRecordPlacementCopy(&allocate2->field_8, arg3);
    return allocate2;
}

// 98BFC0
HitRecord* function_98BFC0(Object_26* self, HitRecord* hitRecord, u32 arg2, BSP* bsp) {
    exe::function_98BDE0(hitRecord, arg2, bsp, self, bsp, addressOf(self) & 0xFFFFFF00u);
    return hitRecord + s32(arg2);
}

// 98C000
void function_98C000(HitRecord* hitRecord, HitRecord* hitRecord2, BSP* bsp) {
    for (; hitRecord != hitRecord2; ++hitRecord) exe::HitRecord_Assign(hitRecord, bsp);
}

// 98C0E0
void function_98C0E0(Object_26* self, u32, HitRecord* hitRecord, u32 arg3, s32 arg4) {
    BSP bsp{};
    bsp.field_58.address = addressOf(self);
    exe::ThinkRecordCopyConstruct(&bsp, arg4);
    auto* hitRecord_4 = self->hitRecord_4.get();
    u32 value{};
    if (!hitRecord_4) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - s32(addressOf(hitRecord_4))) / 84;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!hitRecord_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->hitRecord_8.address - addressOf(hitRecord_4)) / 84;
            value3 = value4;
        }
        if (u32(s32(maxItems(84)) - value3) < arg3) exe::function_84BA00();
        s32 value5{};
        if (!hitRecord_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->hitRecord_8.address - addressOf(hitRecord_4)) / 84;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* hitRecord_8 = self->hitRecord_8.get();
            const u32 value7 = s32(addressOf(hitRecord_8) - addressOf(hitRecord)) / 84;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 84;
                HitRecord* hitRecord2 = pointer<HitRecord>(s32(addressOf(hitRecord_8)) - value8);
                self->hitRecord_8.address = addressOf(exe::function_98C080(self, hitRecord2, hitRecord_8, hitRecord_8));
                exe::function_98C0B0(hitRecord, hitRecord2, hitRecord_8);
                exe::function_98C000(hitRecord, &hitRecord->unit[value8], &bsp);
            }
            else {
                const s32 value9 = arg3 * 84;
                exe::function_98C080(self, hitRecord, hitRecord_8, &hitRecord->unit[value9]);
                auto* hitRecord_82 = self->hitRecord_8.get();
                const s32 value10 = s32(addressOf(hitRecord_82) - addressOf(hitRecord)) / 84;
                exe::function_98BFC0(self, hitRecord_82, s32(arg3) - value10, &bsp);
                self->hitRecord_8.address = addressOf(&self->hitRecord_8->unit[value9]);
                exe::function_98C000(hitRecord, s32(self->hitRecord_8.address) - value9, &bsp);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(84)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!hitRecord_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->hitRecord_8.address - addressOf(hitRecord_4)) / 84;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_98A620(self) + s32(arg3));
            }
            auto* result = exe::function_84AF00(bad_alloc_std);
            auto* hitRecord_42 = self->hitRecord_4.get();
            bsp.field_54 = 0;
            auto* result2 = exe::function_98BFC0(self, exe::function_98BBE0(hitRecord_42, hitRecord, result, self, result, at<s32>(&bsp, 84)), arg3, &bsp);
            auto* hitRecord_83 = self->hitRecord_8.get();
            bsp.field_54 = 0;
            exe::function_98BBE0(hitRecord, hitRecord_83, result2, self, result2, at<s32>(&bsp, 84));
            auto* hitRecord_43 = self->hitRecord_4.get();
            s32 value14{};
            if (!hitRecord_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->hitRecord_8.address - addressOf(hitRecord_43)) / 84;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (hitRecord_43) {
                exe::STL_DestroyRangeHitRecords(hitRecord_43, self->hitRecord_8);
                exe::free_BF65AC(self->hitRecord_4);
            }
            self->field_C = addressOf(result + s32(addressOf(bad_alloc_std)));
            self->hitRecord_8.address = addressOf(result + value16);
            self->hitRecord_4.address = addressOf(result);
        }
    }
    exe::HitRecord_Destroy(&bsp);
}

// 98C3B0
Object_27* function_98C3B0(Object_26* self, Object_27* object, s32 arg2, HitRecord* hitRecord, s32 arg4) {
    auto* hitRecord_4 = self->hitRecord_4.get();
    HitRecord* hitRecord_42{};
    void* p{};
    s32 value{};
    if (hitRecord_4) {
        auto* hitRecord_8 = self->hitRecord_8.get();
        const s32 value2 = s32(addressOf(hitRecord_8) - addressOf(hitRecord_4)) / 84;
        if (value2 != 0) {
            checked::checkIteratorRange(addressOf(hitRecord_4), addressOf(hitRecord_8));
            checked::checkIteratorOwner(arg2, addressOf(self));
            value = s32(addressOf(hitRecord) - addressOf(hitRecord_4)) / 84;
        }
    }
    exe::function_98C0E0(self, arg2, hitRecord, 1, arg4);
    hitRecord_42 = self->hitRecord_4.get();
    checked::checkIteratorRange(addressOf(hitRecord_42), self->hitRecord_8.address);
    p = advance(hitRecord_42, s32(u32(value) * 84));
    checked::checkIteratorPoint(self, addressOf(p));
    object->field_0.address = addressOf(self);
    object->field_4.address = addressOf(p);
    return object;
}

// 9C4F80
float BotDiveBomb_AimHeading(BotDiveBomb* self) {
    auto* child_4 = self->field_4.get();
    auto* entityPose_4 = child_4->entityPose_4.get();
    float x_C68 = entityPose_4->field_C68;
    if (!(x_C68 > 0.0f)) x_C68 = -0.0f - x_C68;
    if (entityPose_4->field_C64 > -0.69813174f) {
        const float result = callVirtualFloat(entityPose_4, 20);
        if (!(x_C68 > 1.5707964f)) return result;
        return exe::Math_AddWrappedAngle(result, 0x40490fdb);
    }
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, child_4);
    Vec3 place{};
    place.x = 0.0f;
    place.y = 1e+02f;
    place.z = 0.0f;
    Vector3f vector3f{};
    exe::Vector3f_TransformDirectionOptionalNormalize(&vector3f, &place, &entityPose_4->world, 0);
    float x = 1.5707964f - float(std::atan2(double(vector3f.field_8), double(vector3f.field_0)));
    if (0.0f > x) x += 6.2831855f;
    auto* entityPose_42 = self->field_4->entityPose_4.get();
    if (-1.0471976f > entityPose_42->field_C64) return x;
    float result2 = callVirtualFloat(entityPose_42, 20);
    if (x_C68 > 1.5707964f) result2 = exe::Math_AddWrappedAngle(result2, 0x40490fdb);
    const float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(x, result2);
    const float subtractWrappedAngle2 = exe::Math_SubtractWrappedAngle(x, exe::Math_InterpolateClamped(-0x4079F56E, 0, -0x40CD473D, 1.0f, self->field_4->entityPose_4->field_C64) * subtractWrappedAngle);
    return subtractWrappedAngle2;
}

// B1F970
// to polish: 7 places without a name
void FrameTargets_ReserveRecordStorage(FrameTargets* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->actualGroupProfile00d5e600 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 16);
    auto* object = new_;
    const s32 value = 0;
    for (s32 i = 0; i < self->users; ++i) {
        if (object) {
            auto* table = self->table.get();
            auto* object2 = as<Object_40>(advance(table, i * 16));
            at<s32>(object, i * 16) = at<s32>(table, i * 16);
            at<s32>(object, i * 16 + 4) = object2->field_4;
            at<s32>(object, i * 16 + 8) = object2->field_8;
            at<s32>(object, i * 16 + 12) = object2->field_C;
        }
    }
    exe::free(self->table);
    self->table.address = addressOf(new_);
    self->actualGroupProfile00d5e600 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::function_481750), "lanec_camera_and_input", "function_481750", GAME_MEMBER(function_481750)},
    {EXE_ROW(fn::other::STL_inst_00484270), "lanec_camera_and_input", "STL_inst", GAME_MEMBER(STL_inst)},
    {EXE_ROW(fn::camera_and_input::function_57E8D0), "lanec_camera_and_input", "function_57E8D0", GAME_MEMBER(function_57E8D0)},
    {EXE_ROW(fn::camera_and_input::function_5B5E50), "lanec_camera_and_input", "function_5B5E50", GAME_MEMBER(function_5B5E50)},
    {EXE_ROW(fn::menu::fn_611C80), "lanec_camera_and_input", "function_611C80", GAME_MEMBER(function_611C80)},
    {EXE_ROW(fn::menu::fn_658FB0), "lanec_camera_and_input", "function_658FB0", GAME_MEMBER(function_658FB0)},
    {EXE_ROW(fn::menu::fn_658FE0), "lanec_camera_and_input", "function_658FE0", GAME_MEMBER(function_658FE0)},
    {EXE_ROW(fn::camera_and_input::Entity_AsKind1B), "lanec_camera_and_input", "Entity_AsKind1B", GAME_MEMBER(Entity_AsKind1B)},
    {EXE_ROW(fn::other::STL_StringArrayPair_Destruct_0079d220), "lanec_camera_and_input", "STL_StringArrayPair_Destruct", GAME_MEMBER(STL_StringArrayPair_Destruct)},
    {EXE_ROW(fn::ships::fn_82C830), "lanec_camera_and_input", "function_82C830", GAME_REGISTERS(function_82C830)},
    {EXE_ROW(fn::ships::STL_UninitializedFillNShipyardNames_00847210), "lanec_camera_and_input", "STL_UninitializedFillNShipyardNames", GAME_REGISTERS(STL_UninitializedFillNShipyardNames)},
    {EXE_ROW(fn::physics::fn_84AF00), "lanec_camera_and_input", "function_84AF00", GAME_MEMBER(function_84AF00)},
    {EXE_ROW(fn::other::STL_DestroyRangeHitRecords_0084B970), "lanec_camera_and_input", "STL_DestroyRangeHitRecords", GAME_STDCALL(STL_DestroyRangeHitRecords)},
    {EXE_ROW(fn::physics::fn_84BA00), "lanec_camera_and_input", "function_84BA00", GAME_STDCALL(function_84BA00)},
    {EXE_ROW(fn::other::STL_Tree_Find_00863B10), "lanec_camera_and_input", "STL_Tree_Find", GAME_MEMBER(STL_Tree_Find)},
    {EXE_ROW(fn::unitInstance::applyHitRecord), "lanec_camera_and_input", "UnitInstance_ApplyHitRecord", GAME_MEMBER(UnitInstance_ApplyHitRecord)},
    {EXE_ROW(fn::camera_and_input::function_907950), "lanec_camera_and_input", "function_907950", GAME_MEMBER(function_907950)},
    {EXE_ROW(fn::camera_and_input::STL_KillListMap_Index), "lanec_camera_and_input", "STL_KillListMap_Index", GAME_MEMBER(STL_KillListMap_Index)},
    {EXE_ROW(fn::other::STL_list_BuyNodeHitRecord_00926670), "lanec_camera_and_input", "STL_list_BuyNodeHitRecord", GAME_STDCALL(STL_list_BuyNodeHitRecord)},
    {EXE_ROW(fn::physics::fn_98BFC0), "lanec_camera_and_input", "function_98BFC0", GAME_MEMBER(function_98BFC0)},
    {EXE_ROW(fn::physics::fn_98C000), "lanec_camera_and_input", "function_98C000", GAME_CDECL(function_98C000)},
    {EXE_ROW(fn::physics::fn_98C0E0), "lanec_camera_and_input", "function_98C0E0", GAME_MEMBER(function_98C0E0)},
    {EXE_ROW(fn::camera_and_input::function_98C3B0), "lanec_camera_and_input", "function_98C3B0", GAME_MEMBER(function_98C3B0)},
    {EXE_ROW(fn::weapons::BSP_BotDiveBomb_AimHeading), "lanec_camera_and_input", "BotDiveBomb_AimHeading", GAME_MEMBER(BotDiveBomb_AimHeading)},
    {EXE_ROW(fn::ai::BSP_FrameTargets_ReserveRecordStorage), "lanec_camera_and_input", "FrameTargets_ReserveRecordStorage", GAME_MEMBER(FrameTargets_ReserveRecordStorage)},
};
extern "C" const x32::Fn k3a_00484270 = GAME_MEMBER(STL_inst); extern "C" void k3_00484270(x32::Cpu& c) { k3a_00484270(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00611C80 = GAME_MEMBER(function_611C80); extern "C" void k3_00611C80(x32::Cpu& c) { k3a_00611C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082C830 = GAME_REGISTERS(function_82C830); extern "C" void k3_0082C830(x32::Cpu& c) { k3a_0082C830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00847210 = GAME_REGISTERS(STL_UninitializedFillNShipyardNames); extern "C" void k3_00847210(x32::Cpu& c) { k3a_00847210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084AF00 = GAME_MEMBER(function_84AF00); extern "C" void k3_0084AF00(x32::Cpu& c) { k3a_0084AF00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084B970 = GAME_STDCALL(STL_DestroyRangeHitRecords); extern "C" void k3_0084B970(x32::Cpu& c) { k3a_0084B970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084BA00 = GAME_STDCALL(function_84BA00); extern "C" void k3_0084BA00(x32::Cpu& c) { k3a_0084BA00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00863B10 = GAME_MEMBER(STL_Tree_Find); extern "C" void k3_00863B10(x32::Cpu& c) { k3a_00863B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00926670 = GAME_STDCALL(STL_list_BuyNodeHitRecord); extern "C" void k3_00926670(x32::Cpu& c) { k3a_00926670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098BFC0 = GAME_MEMBER(function_98BFC0); extern "C" void k3_0098BFC0(x32::Cpu& c) { k3a_0098BFC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098C000 = GAME_CDECL(function_98C000); extern "C" void k3_0098C000(x32::Cpu& c) { k3a_0098C000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098C0E0 = GAME_MEMBER(function_98C0E0); extern "C" void k3_0098C0E0(x32::Cpu& c) { k3a_0098C0E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1F970 = GAME_MEMBER(FrameTargets_ReserveRecordStorage); extern "C" void k3_00B1F970(x32::Cpu& c) { k3a_00B1F970(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
