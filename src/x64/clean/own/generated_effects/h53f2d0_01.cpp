// by hand: fix_scene, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h53f2d0_calls.h"

namespace game::h53f2d0 {
namespace {
// 53F2D0
// to polish: block left with break, long
void HudFreeCameraScreen_UpdateEffects(HudFreeCameraScreen* self, float x1, s32 arg2) {
    s32 value = at<s32>(pointer<u8>(self->field_14.field_4), 0);
    auto* matrix2 = &self->field_14;
    auto* matrix3 = matrix2;
    Object_6 local{};
    Matrix matrix{};
    u32 local2[2]{};
    Ref<Object_9>* fromMatrix{};
    Object_8* object{};
    s32 value2{};
    s32 value_38{};
    float x_28{};
    Matrix* matrix4{};
    s32 value_19EC{};
    Object_9* fromMatrix2{};
    Object_12* unit2{};
    s32 value_382{};
    float x{};
    Matrix* matrix_28{};
    Object_13* child_0{};
    void* p{};
    Object_8* object2{};
    Object_12* child_3C2{};
    s32 value_20{};
    s32 value_383{};
    Object_12* child_3C{};
    s32 value_19EC2{};
    Object_8* object3{};
    Matrix* matrix_282{};
    Object_8* object4{};
    Object_8* object5{};
    s32 value_19EC3{};
    Matrix* matrix_2C{};
    s32 value_384{};
    s32 value_385{};
    Object_8* object6{};
    s32 value3{};
    Ref<Object_9>* fromMatrix3{};
    s32 value_5C{};
    s32 value_386{};
    s32 value_387{};
    Object_8* object7{};
    Object_9* fromMatrix32{};
    s32 value_388{};
    Object_8* object8{};
    Object_13* child_89{};
    s32 value_19F0{};
    s32 value_389{};
    s32 value_3810{};
    Ref<Object_9>* fromMatrix4{};
    void* p2{};
    s32 value4{};
    s32 value_3811{};
    s32 value_3812{};
    Object_9* fromMatrix42{};
    s32 value_3813{};
    Object_13* matrix_4{};
    float x2{};
    for (;;) {
        matrix.field_84 = matrix3->field_4;
        checked::checkIteratorOwner(addressOf(matrix2), addressOf(matrix3));
        if (value == matrix.field_84) {
            exe::FreeCameraEffect_Update(self, x1, arg2);
            return;
        }
        do {
            exe::HitRecord_Reset(&matrix.field_88);
            at<s32>(&matrix, 76) = addressOf(matrix2);
            at<s32>(&matrix, 80) = value;
            checked::checkIteratorNode(addressOf(matrix2), value);
            at<s32>(&matrix, 80) = pointer<Object_10>(value)->field_0;
            checked::checkIterator(value != matrix2->field_4);
            pointer<Object_10>(value)->field_30 -= x1;
            checked::checkIterator(value != matrix2->field_4);
            if (0.0f > pointer<Object_10>(value)->field_30) {
                checked::checkIterator(value != matrix2->field_4);
                if (pointer<Object_10>(value)->pointEffect_34) {
                    checked::checkIterator(value != matrix2->field_4);
                    part<u8>(pointer<Object_10>(value)->pointEffect_34->field_8, 1) = 1;
                    checked::checkIterator(value != matrix2->field_4);
                    exe::PointEffect_StopChildren(pointer<Object_10>(value)->pointEffect_34);
                }
                checked::checkIterator(value != matrix2->field_4);
                value_387 = pointer<Object_10>(value)->field_38;
                checked::checkIndex<48>(advance(self, 4), value_387);
                value3 = advance(&self->field_8->items_0[0], s32(u32(value_387) * 48))->matrix_28 ? s32(game::exe::var::data::data_E17BF8) : 0;
                if (value3 != 0) {
                    matrix4 = g_E188A8.get();
                    matrix.field_4 = bitsOf(0.0f);
                    matrix.field_8 = 0.0f;
                    matrix.w0 = 0.0f;
                    matrix.up = 0.0f;
                    matrix.field_18 = 0.0f;
                    matrix.w1 = 0.0f;
                    matrix.forward = 0.0f;
                    matrix.field_24 = 0.0f;
                    matrix.w2 = 0.0f;
                    matrix.place = matrix.field_90;
                    matrix.field_34 = matrix.field_94;
                    local.field_8 = 0;
                    matrix.row = 1.0f;
                    matrix.field_14 = 1.0f;
                    matrix.field_28 = 1.0f;
                    matrix.one = 1.0f;
                    matrix.field_38 = matrix.field_98;
                    value_19EC = matrix4->field_19EC;
                    local.matrix_4.address = addressOf(&matrix);
                    checked::checkIterator(value != matrix2->field_4);
                    value_383 = pointer<Object_10>(value)->field_38;
                    checked::checkIndex<48>(advance(self, 4), value_383);
                    object = advance(&self->field_8->items_0[0], s32(u32(value_383) * 48));
                    local.matrix_0.address = 0;
                    matrix_28 = object->matrix_28.get();
                    if (matrix_28) {
                        local.matrix_0.address = addressOf(matrix_28);
                        hold(matrix_28);
                    }
                    fromMatrix3 = exe::PointEffect_CreateFromMatrix(&matrix.field_40.field_8, value_19EC, local.matrix_0, local.matrix_4, local.field_8, 0);
                    fromMatrix32 = (*fromMatrix3).get();
                    child_89 = pointer<Object_13>(matrix.field_40.field_8);
                    if (child_89) {
                        letGo(child_89);
                        matrix.field_40.field_8 = 0;
                    }
                    if (fromMatrix32) fromMatrix32->field_9 = 1;
                    checked::checkIterator(value != matrix2->field_4);
                    value_385 = pointer<Object_10>(value)->field_38;
                    checked::checkIndex<48>(advance(self, 4), value_385);
                    object3 = advance(&self->field_8->items_0[0], s32(u32(value_385) * 48));
                    checked::checkIterator(value != matrix2->field_4);
                    value_386 = pointer<Object_10>(value)->field_38;
                    checked::checkIndex<48>(advance(self, 4), value_386);
                    object5 = advance(&self->field_8->items_0[0], s32(u32(value_386) * 48));
                    checked::checkIterator(value != matrix2->field_4);
                    exe::Explosion_ApplyRadialDamage(value + 24, &object5->field_14, &object3->field_10, 0, 0, 0);
                }
                checked::checkIterator(value != matrix2->field_4);
                matrix3 = &self->field_14;
                if (value != self->field_14.field_4) {
                    *pointer<Object_10>(value)->field_4.get() = pointer<Object_10>(value)->field_0;
                    at<s32>(pointer<u8>(pointer<Object_10>(value)->field_0), 4) = pointer<Object_10>(value)->field_4.address;
                    exe::FreeCameraEffectEntry_Destruct(value + 8);
                    exe::free(value);
                    matrix3->field_8 = floatOf(s32(bitsOf(matrix3->field_8)) - 1);
                }
            }
            else {
                checked::checkIterator(value != matrix2->field_4);
                matrix.field_60 = pointer<Object_10>(value)->field_24 * x1;
                matrix.field_64 = pointer<Object_10>(value)->field_28 * x1;
                x2 = x1 * pointer<Object_10>(value)->field_2C;
                checked::checkIterator(value != matrix2->field_4);
                pointer<Object_10>(value)->field_18.field_0 = matrix.field_60 + pointer<Object_10>(value)->field_18.field_0;
                pointer<Object_10>(value)->field_1C += matrix.field_64;
                pointer<Object_10>(value)->field_20 = x2 + pointer<Object_10>(value)->field_20;
                if (value == matrix2->field_4) {
                    checked::checkIterator(false);
                    checked::checkIterator(value != matrix2->field_4);
                }
                value_3810 = pointer<Object_10>(value)->field_38;
                checked::checkIndex<48>(advance(self, 4), value_3810);
                x_28 = pointer<Object_10>(value)->field_28;
                x = at<float>(advance(&self->field_8->items_0[0], s32(u32(value_3810) * 48)), 4) * x1 + x_28;
                pointer<Object_10>(value)->field_28 = x;
                checked::checkIterator(value != matrix2->field_4);
                matrix.field_54 = pointer<Object_10>(value)->field_C;
                matrix.field_58 = pointer<Object_10>(value)->field_10;
                matrix.field_5C = pointer<Object_10>(value)->field_14;
                checked::checkIterator(value != matrix2->field_4);
                checked::checkIterator(value != matrix2->field_4);
                pointer<Object_10>(value)->field_C = pointer<Object_10>(value)->field_18.field_0;
                pointer<Object_10>(value)->field_10 = pointer<Object_10>(value)->field_1C;
                pointer<Object_10>(value)->field_14 = pointer<Object_10>(value)->field_20;
                checked::checkIterator(value != matrix2->field_4);
                if (pointer<Object_10>(value)->pointEffect_34) {
                    matrix.row = 1.0f;
                    matrix.field_4 = bitsOf(0.0f);
                    matrix.field_8 = 0.0f;
                    matrix.w0 = 0.0f;
                    matrix.up = 0.0f;
                    matrix.field_14 = 1.0f;
                    matrix.field_18 = 0.0f;
                    matrix.w1 = 0.0f;
                    matrix.forward = 0.0f;
                    matrix.field_24 = 0.0f;
                    matrix.field_28 = 1.0f;
                    matrix.w2 = 0.0f;
                    matrix.place = 0.0f;
                    matrix.field_34 = 0.0f;
                    matrix.field_38 = 0.0f;
                    matrix.one = 1.0f;
                    checked::checkIterator(value != matrix2->field_4);
                    matrix.forward = pointer<Object_10>(value)->field_24;
                    matrix.field_24 = pointer<Object_10>(value)->field_28;
                    matrix.field_28 = pointer<Object_10>(value)->field_2C;
                    exe::Matrix_OrthonormalizeBasisRows(&matrix);
                    checked::checkIterator(value != matrix2->field_4);
                    matrix.place = pointer<Object_10>(value)->field_18.field_0;
                    matrix.field_34 = pointer<Object_10>(value)->field_1C;
                    matrix.field_38 = pointer<Object_10>(value)->field_20;
                    checked::checkIterator(value != matrix2->field_4);
                    exe::PointEffect_SetWorldMatrix(pointer<Object_10>(value)->pointEffect_34, &matrix);
                }
                checked::checkIterator(value != matrix2->field_4);
                if (!exe::SpatialIndex_QuerySegmentExcluding(&matrix.field_54, value + 24, &matrix.field_88, 0, 0)) {
                    checked::checkIterator(value != matrix2->field_4);
                    value_20 = bitsOf(pointer<Object_10>(value)->field_20);
                    value_5C = bitsOf(matrix.field_5C);
                    value_19F0 = g_E188A8->field_19F0;
                    if (!exe::function_78D6C0(value_19F0, matrix.field_54, matrix.field_58, value_5C, pointer<Object_10>(value)->field_18.field_0, pointer<Object_10>(value)->field_1C, value_20, &matrix.field_68)) {
                        break;
                    }
                    checked::checkIterator(value != matrix2->field_4);
                    value_382 = pointer<Object_10>(value)->field_38;
                    checked::checkIndex<48>(advance(self, 4), value_382);
                    value2 = advance(&self->field_8->items_0[0], s32(u32(value_382) * 48))->matrix_2C ? s32(game::exe::var::data::data_E17BF8) : 0;
                    if (value2 != 0) {
                        matrix.field_4 = bitsOf(0.0f);
                        matrix.field_8 = 0.0f;
                        matrix.w0 = 0.0f;
                        matrix.up = 0.0f;
                        matrix.field_18 = 0.0f;
                        matrix.w1 = 0.0f;
                        matrix.forward = 0.0f;
                        matrix.field_24 = 0.0f;
                        matrix.w2 = 0.0f;
                        matrix.place = matrix.field_68.field_0;
                        matrix.field_34 = matrix.field_6C;
                        local.field_8 = 0;
                        matrix.row = 1.0f;
                        matrix.field_14 = 1.0f;
                        matrix.field_28 = 1.0f;
                        matrix.one = 1.0f;
                        matrix.field_38 = matrix.field_70;
                        value_19EC3 = g_E188A8->field_19EC;
                        local.matrix_4.address = addressOf(&matrix);
                        checked::checkIterator(value != matrix2->field_4);
                        value_388 = pointer<Object_10>(value)->field_38;
                        checked::checkIndex<48>(advance(self, 4), value_388);
                        object4 = advance(&self->field_8->items_0[0], s32(u32(value_388) * 48));
                        local.matrix_0.address = 0;
                        matrix_2C = object4->matrix_2C.get();
                        if (matrix_2C) {
                            local.matrix_0.address = addressOf(matrix_2C);
                            hold(matrix_2C);
                        }
                        fromMatrix = exe::PointEffect_CreateFromMatrix(&matrix.field_40, value_19EC3, local.matrix_0, local.matrix_4, local.field_8, 0);
                        fromMatrix2 = (*fromMatrix).get();
                        child_0 = matrix.field_40.field_0.get();
                        if (child_0) {
                            letGo(child_0);
                            matrix.field_40.field_0.address = 0;
                        }
                        if (fromMatrix2) fromMatrix2->field_9 = 1;
                        checked::checkIterator(value != matrix2->field_4);
                        value_3812 = pointer<Object_10>(value)->field_38;
                        checked::checkIndex<48>(advance(self, 4), value_3812);
                        object8 = advance(&self->field_8->items_0[0], s32(u32(value_3812) * 48));
                        checked::checkIterator(value != matrix2->field_4);
                        value_38 = pointer<Object_10>(value)->field_38;
                        checked::checkIndex<48>(advance(self, 4), value_38);
                        p2 = &advance(&self->field_8->items_0[0], s32(u32(value_38) * 48))->field_14;
                        exe::Explosion_ApplyRadialDamage(&matrix.field_68, p2, &object8->field_10, 0, 0, 0);
                    }
                    checked::checkIterator(value != matrix2->field_4);
                    if (pointer<Object_10>(value)->pointEffect_34) {
                        checked::checkIterator(value != matrix2->field_4);
                        part<u8>(pointer<Object_10>(value)->pointEffect_34->field_8, 1) = 1;
                        checked::checkIterator(value != matrix2->field_4);
                        exe::PointEffect_StopChildren(pointer<Object_10>(value)->pointEffect_34);
                    }
                    p = &matrix.field_DC;
                }
                else {
                    unit2 = matrix.field_88.unit.get();
                    if (unit2) {
                        child_3C = unit2->field_3C.get();
                        if (!child_3C) {
                            child_3C = unit2;
                        }
                        else {
                            for (;;) {
                                child_3C2 = child_3C->field_3C.get();
                                if (!child_3C2) break;
                                child_3C = child_3C2;
                            }
                        }
                        if (callVirtual<bool>(child_3C, 23, {1})) exe::UnitDebugInspector_SetTarget(exe::Singleton00E19AAC_GetOrCreate(0), child_3C);
                    }
                    checked::checkIterator(value != matrix2->field_4);
                    value_3813 = pointer<Object_10>(value)->field_38;
                    checked::checkIndex<48>(advance(self, 4), value_3813);
                    value4 = advance(&self->field_8->items_0[0], s32(u32(value_3813) * 48))->matrix_28 ? s32(game::exe::var::data::data_E17BF8) : 0;
                    if (value4 != 0) {
                        matrix.field_4 = bitsOf(0.0f);
                        matrix.field_8 = 0.0f;
                        matrix.w0 = 0.0f;
                        matrix.up = 0.0f;
                        matrix.field_18 = 0.0f;
                        matrix.w1 = 0.0f;
                        matrix.forward = 0.0f;
                        matrix.field_24 = 0.0f;
                        matrix.w2 = 0.0f;
                        matrix.place = matrix.field_90;
                        matrix.field_34 = matrix.field_94;
                        local.field_8 = 0;
                        matrix.row = 1.0f;
                        matrix.field_14 = 1.0f;
                        matrix.field_28 = 1.0f;
                        matrix.one = 1.0f;
                        matrix.field_38 = matrix.field_98;
                        value_19EC2 = g_E188A8->field_19EC;
                        local.matrix_4.address = addressOf(&matrix);
                        checked::checkIterator(value != matrix2->field_4);
                        value_384 = pointer<Object_10>(value)->field_38;
                        checked::checkIndex<48>(advance(self, 4), value_384);
                        object2 = advance(&self->field_8->items_0[0], s32(u32(value_384) * 48));
                        local.matrix_0.address = 0;
                        matrix_282 = object2->matrix_28.get();
                        if (matrix_282) {
                            local.matrix_0.address = addressOf(matrix_282);
                            hold(matrix_282);
                        }
                        fromMatrix4 = exe::PointEffect_CreateFromMatrix(&matrix.field_40.matrix_4, value_19EC2, local.matrix_0, local.matrix_4, local.field_8, 0);
                        fromMatrix42 = (*fromMatrix4).get();
                        matrix_4 = as<Object_13>(matrix.field_40.matrix_4.get());
                        if (matrix_4) {
                            letGo(matrix_4);
                            matrix.field_40.matrix_4.address = 0;
                        }
                        if (fromMatrix42) fromMatrix42->field_9 = 1;
                        checked::checkIterator(value != matrix2->field_4);
                        value_389 = pointer<Object_10>(value)->field_38;
                        checked::checkIndex<48>(advance(self, 4), value_389);
                        object6 = advance(&self->field_8->items_0[0], s32(u32(value_389) * 48));
                        checked::checkIterator(value != matrix2->field_4);
                        value_3811 = pointer<Object_10>(value)->field_38;
                        checked::checkIndex<48>(advance(self, 4), value_3811);
                        object7 = advance(&self->field_8->items_0[0], s32(u32(value_3811) * 48));
                        matrix.field_74.field_0 = matrix.field_90;
                        matrix.field_78 = matrix.field_94;
                        matrix.field_7C = matrix.field_98;
                        exe::Explosion_ApplyRadialDamage(&matrix.field_74, &object7->field_14, &object6->field_10, 0, 0, 0);
                    }
                    checked::checkIterator(value != matrix2->field_4);
                    if (pointer<Object_10>(value)->pointEffect_34) {
                        checked::checkIterator(value != matrix2->field_4);
                        part<u8>(pointer<Object_10>(value)->pointEffect_34->field_8, 1) = 1;
                        checked::checkIterator(value != matrix2->field_4);
                        exe::PointEffect_StopChildren(pointer<Object_10>(value)->pointEffect_34);
                    }
                    p = local2;
                }
                matrix3 = &self->field_14;
                exe::function_53EB10(matrix3, p, matrix2, value);
            }
        } while (false);
        exe::HitRecord_Destroy(&matrix.field_88);
        matrix2 = pointer<Matrix>(at<s32>(&matrix, 76));
        value = at<s32>(&matrix, 80);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_HudFreeCameraScreen_UpdateEffects), "auto_effects", "HudFreeCameraScreen_UpdateEffects", GAME_MEMBER(HudFreeCameraScreen_UpdateEffects)},
};
const bool installed = install(rows);
}  // namespace
}
