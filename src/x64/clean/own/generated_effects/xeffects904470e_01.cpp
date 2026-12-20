// xeffects904470e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects904470e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects904470e {
namespace {
// 904470
void Explosion_GatherHitRecords(Object_1* object, Vec3* to, float x3, s32 arg4, s32 arg5, Object_2* object2) {
    s32 result{};
    if (!object2) {
        result = 0;
    }
    else {
        result = callVirtual<s32>(object2, 44);
    }
    exe::SpatialIndex_QuerySphere(exe::SpatialIndex_GetSingleton(0), to, x3, result, object);
    auto* hitRecord_4 = object->hitRecord_4.get();
    checked::checkIteratorRange(addressOf(hitRecord_4), object->hitRecord_8.address);
    for (;;) {
        auto* hitRecord_8 = object->hitRecord_8.get();
        checked::checkIteratorRange(object->hitRecord_4.address, addressOf(hitRecord_8));
        checked::checkIteratorOwner(addressOf(object), addressOf(object));
        if (hitRecord_4 == hitRecord_8) return;
        checked::checkIterator(addressOf(object) != 0);
        checked::checkIterator(addressOf(hitRecord_4) < object->hitRecord_8.address);
        exe::HitRecord_SetShot(hitRecord_4, arg5);
        checked::checkIterator(addressOf(hitRecord_4) < object->hitRecord_8.address);
        hitRecord_4->materialKind = to->x;
        hitRecord_4->partIndex = to->y;
        hitRecord_4->partHits = to->z;
        checked::checkIterator(addressOf(hitRecord_4) < object->hitRecord_8.address);
        hitRecord_4->partHitCount = x3;
        checked::checkIterator(addressOf(hitRecord_4) < object->hitRecord_8.address);
        hitRecord_4->field_2C = u8(arg4);
        checked::checkIterator(addressOf(hitRecord_4) < object->hitRecord_8.address);
        hitRecord_4 = advance(hitRecord_4, 84);
    }
}

// 92B920
// result not known: no caller was found that shows whether it is used. Written as void; the test does not compare it
// to polish: block left with break
void SinkingWreck_Update(SinkingWreck* self, float x1) {
    if (x1 != 0.0f && self->object_354) {
        const s32 value = 0;
        for (u32 i = 0u; i < self->field_334; ++i) {
            const s32 value2 = i * 4;
            const s32 value3 = at<s32>(self->field_330, s32(i) * 4) != 0 ? s32(game::exe::var::data::data_E186EC) : 0;
            if (value3 != 0) {
                auto* transform_350 = self->transform_350.get();
                if (!(transform_350->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_350);
                const float x = at<float>(self->field_324, s32(i) * 12 + 4) + transform_350->field_124;
                if (-0.5f > x) {
                    PointEffect* pointEffect = pointer<PointEffect>(at<s32>(self->field_330, value2));
                    exe::PointEffect_StopChildren(pointEffect);
                    pointEffect->field_9 = 1;
                    auto* p = as<Ref<Object_12>>(&self->field_330->items_0[value2]);
                    auto* p2 = (*p).get();
                    if (p2) {
                        letGo(p2);
                        (*p).address = 0;
                    }
                    (*p).address = 0;
                }
            }
        }
        const float x2 = self->field_38C + x1;
        self->field_38C = x2;
        if (4e+01f > x2) {
            exe::HullSurfaceSpray(self);
            exe::HullSideSpray(self);
        }
        self->field_388 -= x1;
        Object_6 local{};
        Object_7 local2{};
        exe::function_C31F90(self->object_354, &local, &local2);
        auto* object_354 = self->object_354.get();
        local.field_0 = 0.0f;
        const float x3 = local.field_4 * 0.5f;
        local.field_4 = 0.0f;
        local2.field_0 = 0.0f;
        local2.field_4 = 0.0f;
        auto* fieldAt8Accessor = exe::Object_FieldAt8Accessor(object_354);
        auto* object_3542 = self->object_354.get();
        const float x_28 = fieldAt8Accessor->field_28;
        const float x4 = fieldAt8Accessor->field_4 * local2.field_0 + fieldAt8Accessor->field_10 * local2.field_4 + fieldAt8Accessor->field_1C * local2.field_8 + x_28;
        const float x5 = x4 + x3;
        auto* fieldAt8Accessor2 = exe::Object_FieldAt8Accessor(object_3542);
        const float x_282 = fieldAt8Accessor2->field_28;
        const float x6 = fieldAt8Accessor2->field_4 * local.field_0 + fieldAt8Accessor2->field_10 * local.field_4 + fieldAt8Accessor2->field_1C * local.field_8 + x_282;
        local2.field_C = x6;
        const float x7 = local2.field_C + x3;
        auto* singleton = exe::GameSettings_GetSingleton(object_3542);
        if (singleton->field_680 != 0 && self->field_394 == 0 && -5.0f > x5 && -5.0f > x7) {
            self->field_394 = 1;
            u32 local3[16]{};
            exe::Dyn_Transform_Expand3x4To4x4(exe::Object_FieldAt8Accessor(self->object_354), local3);
            Vec3 place{};
            Vec3 place2{};
            exe::function_C31F90(self->object_354, &place2, &place);
            local.field_C = place.x - place2.x;
            local.field_10 = place.y - place2.y;
            local.field_14 = place.z - place2.z;
            const s32 value_C = bitsOf(local.field_C);
            const s32 value_10 = bitsOf(local.field_10);
            const s32 value_14 = bitsOf(local.field_14);
            const float mass = exe::Dyn_Body_GetMass(self->object_354);
            exe::UnitInstance_SpawnSinkingWreckDebris(self->unitInstance_390, local3, mass, value_C, value_10, value_14);
        }
        u32 value4{};
        do {
            auto* singleton2 = exe::GameSettings_GetSingleton(0);
            if (singleton2->field_3F4 > x5) {
                auto* singleton3 = exe::GameSettings_GetSingleton(0);
                value4 = (value4 & 0xFFFFFFu) | 0x1000000u;
                if (singleton3->field_3F4 > x7) break;
            }
            value4 &= 0xFFFFFFu;
        } while (false);
        if (0.0f > self->field_388) {
            auto* result = exe::function_C31DC0(self->object_354);
            while (result) {
                if (result->field_30 & 8) exe::function_C47F60(result, result, 8);
                result = result->field_208.get();
            }
        }
        if (value4 >> 24 != 0u) exe::EntityDetachAndKill(self);
    }
}

// 930230
void function_930230() {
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

// 930310
void function_930310() {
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

// 930570
bool vector20_buy(Object_19* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0xCCCCCCC)) exe::function_930310();
    const s32 result = exe::function_92C870(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 20;
    return true;
}

// 930A30
s32 function_930A30(Object_19* self, u32, s32 arg2, u32 arg3, Object_22* object) {
    const s32 value_4 = object->field_4;
    Object_23 local{};
    local.field_0 = object->field_0;
    const s32 value_8 = object->field_8;
    local.field_4 = value_4;
    const s32 value_C = object->field_C;
    s32 value_10 = object->field_10;
    local.field_8 = value_8;
    const s32 value_42 = self->field_4;
    local.field_C = value_C;
    local.field_10 = value_10;
    u32 value{};
    if (value_42 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - value_42;
        value_10 = value2 * 0x66666667;
        const u32 value3 = value2 / 20;
        value = value3;
    }
    if (arg3 == 0u) return value_10;
    s32 value4{};
    if (value_42 == 0) {
        value4 = 0;
    }
    else {
        const s32 value5 = (self->field_8 - value_42) / 20;
        value4 = value5;
    }
    if (u32(s32(maxItems(20)) - value4) < arg3) exe::function_930310();
    s32 value6{};
    if (value_42 == 0) {
        value6 = 0;
    }
    else {
        const s32 value7 = (self->field_8 - value_42) / 20;
        value6 = value7;
    }
    if (value >= u32(value6 + s32(arg3))) {
        const s32 value_82 = self->field_8;
        const u32 value8 = (value_82 - arg2) / 20;
        if (value8 >= arg3) {
            const s32 value9 = arg3 * 20;
            const s32 value10 = value_82 - value9;
            self->field_8 = exe::function_92FF50(self, value10, value_82, value_82);
            exe::function_92F720(arg2, value10, value_82);
            const s32 result = exe::function_92CAD0(arg2, value9 + arg2, &local);
            return result;
        }
        const s32 value11 = arg3 * 20;
        exe::function_92FF50(self, arg2, value_82, value11 + arg2);
        const s32 value_83 = self->field_8;
        const s32 value12 = (value_83 - arg2) / 20;
        exe::function_92FBF0(self, value_83, s32(arg3) - value12, &local);
        self->field_8 += value11;
        return exe::function_92CAD0(arg2, self->field_8 - value11, &local);
    }
    const s32 value13 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(20)) - value13) >= value ? pointer<Bad_alloc_std>(s32(value) + value13) : nullptr;
    s32 value14{};
    if (value_42 == 0) {
        value14 = 0;
    }
    else {
        const s32 value15 = (self->field_8 - value_42) / 20;
        value14 = value15;
    }
    if (addressOf(bad_alloc_std) < u32(value14 + s32(arg3))) bad_alloc_std = advance(exe::function_92C0C0(self), s32(arg3));
    const s32 result2 = exe::function_92C870(bad_alloc_std);
    const u32 value16 = arg3 & 0xFFFFFF00u;
    const s32 result3 = exe::function_92FBF0(self, exe::function_92E540(self->field_4, arg2, result2, self, result2, value16), arg3, &local);
    exe::function_92E540(arg2, self->field_8, result3, self, result2, value16 & 0xFFFFFF00u);
    const s32 value_43 = self->field_4;
    s32 value17{};
    if (value_43 == 0) {
        value17 = 0;
    }
    else {
        const s32 value18 = (self->field_8 - value_43) / 20;
        value17 = value18;
    }
    const s32 value19 = s32(arg3) + value17;
    if (value_43 != 0) exe::free(value_43);
    self->field_C = result2 + s32(addressOf(bad_alloc_std)) * 20;
    self->field_8 = result2 + value19 * 20;
    self->field_4 = result2;
    return result2;
}

// 930DD0
Object_19* function_930DD0(Object_19* self, Object_24* object) {
    const u32 value_4 = object->field_4;
    Bad_alloc_std* bad_alloc_std{};
    if (value_4 == 0u) {
        bad_alloc_std = nullptr;
    }
    else {
        Bad_alloc_std* bad_alloc_std2 = pointer<Bad_alloc_std>((object->field_8 - s32(value_4)) / 20);
        bad_alloc_std = bad_alloc_std2;
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0xCCCCCCC)) exe::function_930310();
    const s32 result = exe::function_92C870(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 20;
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(object->field_4, value_8);
    const u32 value_42 = object->field_4;
    checked::checkIteratorRange(value_42, object->field_8);
    const s32 value = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::function_92E1B0(value_42, value_8, self->field_4, self, value, value);
    return self;
}

// 931070
Object_19* vector20_assign(Object_19* self, Object_19* object) {
    if (self != object) {
        const s32 value_4 = object->field_4;
        if (value_4 != 0) {
            const u32 value = (object->field_8 - value_4) / 20;
            const u32 value2 = value;
            if (value2 != 0u) {
                const s32 value_42 = self->field_4;
                u32 value3{};
                if (value_42 == 0) {
                    value3 = 0u;
                }
                else {
                    const u32 value4 = (self->field_8 - value_42) / 20;
                    value3 = value4;
                }
                if (value2 <= value3) {
                    exe::function_92F080(value_4, object->field_8, value_42);
                    const s32 value_43 = object->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4 + value_43 * 20;
                        return self;
                    }
                    const s32 value5 = (object->field_8 - value_43) / 20;
                    self->field_8 = self->field_4 + value5 * 20;
                    return self;
                }
                u32 value6{};
                if (value_42 == 0) {
                    value6 = 0u;
                }
                else {
                    const u32 value7 = (self->field_C - value_42) / 20;
                    value6 = value7;
                }
                s32 value_44{};
                s32 value_45{};
                if (value2 > value6) {
                    if (value_42 != 0) exe::free(value_42);
                    if (!exe::vector20_buy(self, exe::function_92C0C0(object))) return self;
                    value_44 = self->field_4;
                    value_45 = object->field_4;
                }
                else {
                    value_45 = value_4 + s32(addressOf(exe::function_92C0C0(self))) * 20;
                    exe::function_92F080(value_4, value_45, value_42);
                    value_44 = self->field_8;
                }
                self->field_8 = exe::function_92F900(self, value_45, object->field_8, value_44);
                return self;
            }
        }
        exe::function_92FFC0(self);
    }
    return self;
}

// 931B40
void function_931B40(Object_19* object, Object_19* object2, Object_19* object3) {
    for (; object != object2; object = advance(object, 16)) exe::vector20_assign(object, object3);
}

// 931DE0
Object_19* uninit_swap_move_vectors(Object_19* self, Object_19* object, Object_19* object2, u32, u32, u32) {
    Object_24 local{};
    local.field_1C.address = addressOf(object);
    local.field_18.address = addressOf(object2);
    local.field_4 = 0u;
    local.field_8 = 0;
    local.field_C = 0;
    for (; self != local.field_1C.get(); self = advance(self, 16)) {
        local.field_14.address = addressOf(object2);
        local.field_10.address = addressOf(object2);
        if (object2) exe::function_930DD0(object2, &local);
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
    const u32 value_42 = local.field_4;
    if (value_42 != 0u) exe::free(value_42);
    return object2;
}

// 932150
Object_19* function_932150(Object_25* self, Object_19* object, u32 arg2, Object_19* object2) {
    exe::uninit_fill_n_vectors(object, arg2, object2, self, object2, addressOf(self) & 0xFFFFFF00u);
    return advance(object, s32(arg2) * 16);
}

// 932570
// to polish: 5 places without a name
void insert_n_nested(Object_25* self, u32, Object_19* object, u32 arg3, Object_24* object2) {
    Object_19 local{};
    local.field_14.address = addressOf(self);
    exe::function_930DD0(&local, object2);
    auto* child_4 = self->field_4.get();
    const u32 value = child_4 ? u32(s32(self->field_C.address - addressOf(child_4)) >> 4) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = !child_4 ? 0 : s32(self->field_8.address - addressOf(child_4)) >> 4;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_930230();
        const s32 value3 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            auto* child_8 = self->field_8.get();
            local.field_10.field_0.address = addressOf(child_8);
            if (u32(s32(addressOf(child_8) - addressOf(object)) >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                Object_19* object3 = pointer<Object_19>(s32(addressOf(child_8)) - value4);
                self->field_8.address = addressOf(exe::function_932200(self, object3, child_8, child_8));
                exe::function_932230(object, object3, local.field_10.field_0);
                exe::function_931B40(object, advance(object, value4), &local);
            }
            else {
                const s32 value5 = arg3 * 16;
                exe::function_932200(self, object, child_8, advance(object, value5));
                auto* child_82 = self->field_8.get();
                exe::function_932150(self, child_82, s32(arg3) - (s32(addressOf(child_82) - addressOf(object)) >> 4), &local);
                self->field_8.address = addressOf(advance(self->field_8.get(), value5));
                exe::function_931B40(object, s32(self->field_8.address) - value5, &local);
            }
        }
        else {
            const s32 value6 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(16)) - value6) >= value ? pointer<Bad_alloc_std>(s32(value) + value6) : nullptr;
            const s32 value7 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 4 : 0;
            if (addressOf(bad_alloc_std) < u32(value7 + s32(arg3))) {
                const s32 value8 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 4 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value8 + s32(arg3));
            }
            auto* result = exe::function_92C7B0(bad_alloc_std);
            auto* child_42 = self->field_4.get();
            part<u8>(local.field_10.field_0, 0) = 0;
            auto* result2 = exe::function_932150(self, exe::uninit_swap_move_vectors(child_42, object, result, self, result, local.field_10.field_0), arg3, &local);
            auto* child_83 = self->field_8.get();
            part<u8>(local.field_10.field_0, 0) = 0;
            exe::uninit_swap_move_vectors(object, child_83, result2, self, result2, local.field_10.field_0);
            auto* child_43 = self->field_4.get();
            const s32 value9 = child_43 ? s32(self->field_8.address - addressOf(child_43)) >> 4 : 0;
            const s32 value10 = s32(arg3) + value9;
            if (child_43) {
                exe::function_931760(child_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 16));
            self->field_8.address = addressOf(advance(result, value10 * 16));
            self->field_4.address = addressOf(result);
        }
    }
    const s32 value_4 = local.field_4;
    if (value_4 != 0) exe::free(value_4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::BSP_Explosion_GatherHitRecords), "auto_effects", "Explosion_GatherHitRecords", GAME_STDCALL(Explosion_GatherHitRecords)},
    {EXE_ROW(fn::effects::SinkingWreck_Update), "auto_effects", "SinkingWreck_Update", GAME_MEMBER(SinkingWreck_Update)},
    {EXE_ROW(fn::effects::fn_930230), "auto_effects", "function_930230", GAME_STDCALL(function_930230)},
    {EXE_ROW(fn::effects::fn_930310), "auto_effects", "function_930310", GAME_STDCALL(function_930310)},
    {EXE_ROW(fn::other::vector20_buy_00930570), "auto_effects", "vector20_buy", GAME_MEMBER(vector20_buy)},
    {EXE_ROW(fn::effects::function_930A30), "auto_effects", "function_930A30", GAME_MEMBER(function_930A30)},
    {EXE_ROW(fn::effects::fn_930DD0), "auto_effects", "function_930DD0", GAME_MEMBER(function_930DD0)},
    {EXE_ROW(fn::other::vector20_assign_00931070), "auto_effects", "vector20_assign", GAME_MEMBER(vector20_assign)},
    {EXE_ROW(fn::effects::fn_931B40), "auto_effects", "function_931B40", GAME_CDECL(function_931B40)},
    {EXE_ROW(fn::app::uninit_swap_move_vectors_00931de0), "auto_effects", "uninit_swap_move_vectors", GAME_REGISTERS(uninit_swap_move_vectors)},
    {EXE_ROW(fn::effects::fn_932150), "auto_effects", "function_932150", GAME_MEMBER(function_932150)},
    {EXE_ROW(fn::effects::insert_n_nested), "auto_effects", "insert_n_nested", GAME_MEMBER(insert_n_nested)},
};
extern "C" const x32::Fn k3a_00904470 = GAME_STDCALL(Explosion_GatherHitRecords); extern "C" void k3_00904470(x32::Cpu& c) { k3a_00904470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00931DE0 = GAME_REGISTERS(uninit_swap_move_vectors); extern "C" void k3_00931DE0(x32::Cpu& c) { k3a_00931DE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00930230 = GAME_STDCALL(function_930230); extern "C" void k3_00930230(x32::Cpu& c) { k3a_00930230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00930310 = GAME_STDCALL(function_930310); extern "C" void k3_00930310(x32::Cpu& c) { k3a_00930310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00930570 = GAME_MEMBER(vector20_buy); extern "C" void k3_00930570(x32::Cpu& c) { k3a_00930570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00930DD0 = GAME_MEMBER(function_930DD0); extern "C" void k3_00930DD0(x32::Cpu& c) { k3a_00930DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00931070 = GAME_MEMBER(vector20_assign); extern "C" void k3_00931070(x32::Cpu& c) { k3a_00931070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00931B40 = GAME_CDECL(function_931B40); extern "C" void k3_00931B40(x32::Cpu& c) { k3a_00931B40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00932150 = GAME_MEMBER(function_932150); extern "C" void k3_00932150(x32::Cpu& c) { k3a_00932150(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
