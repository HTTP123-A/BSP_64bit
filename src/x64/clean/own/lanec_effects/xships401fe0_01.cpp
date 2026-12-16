// xships401fe0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships401fe0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xships401fe0 {
namespace {
// 401FE0
Vec3* Mit_Mat33_MulVec(Mat33* self, Vec3* to, Vec3* to2) {
    const float y = to->y;
    const float x = to->x;
    const float z = to->z;
    const float x2 = self->field_8 * z + self->field_4 * y + x * self->field_0;
    to2->x = x2;
    const float x3 = self->field_10 * y + self->field_C * x + self->field_14 * z;
    to2->y = x3;
    const float x4 = z * self->field_20 + y * self->field_1C + x * self->field_18;
    to2->z = x4;
    return to2;
}

// 4029B0
void Mit_Mat33_RotateAroundAxis(Mat33* self, Vec3* to, Object_16* object, float x1) {
    const float x_20 = self->field_20;
    const float x_18 = self->field_18;
    const float x = to->x;
    const float y = to->y;
    const float x_1C = self->field_1C;
    const float z = to->z;
    const float x2 = y * x_1C + x_18 * x + z * x_20;
    const float x3 = x * x2;
    const float x4 = y * x2;
    const float x5 = x2 * z;
    const float x6 = x_18 - x3;
    const float x7 = x_1C - x4;
    const float x8 = x_20 - x5;
    const float x9 = float(std::sin(double(x1)));
    const float x10 = float(std::cos(double(x1)));
    const float x11 = x10 * x6 + (y * x8 - z * x7) * x9 + x3;
    object->field_18 = x11;
    const float x12 = x7 * x10 + (z * x6 - x8 * x) * x9 + x4;
    object->field_1C = x12;
    const float x13 = x10 * x8 + x9 * (x * x7 - x6 * y) + x5;
    object->field_20 = x13;
    const float x_14 = self->field_14;
    const float x14 = to->x;
    const float x_C = self->field_C;
    const float y2 = to->y;
    const float x_10 = self->field_10;
    const float z2 = to->z;
    const float x15 = y2 * x_10 + x14 * x_C + z2 * x_14;
    const float x16 = x14 * x15;
    const float x17 = x15 * y2;
    const float x18 = x15 * z2;
    const float x19 = x_C - x16;
    const float x20 = x_10 - x17;
    const float x21 = x_14 - x18;
    const float x22 = float(std::sin(double(x1)));
    const float x23 = float(std::cos(double(x1)));
    const float x24 = x23 * x19 + (x21 * y2 - x20 * z2) * x22 + x16;
    object->field_C = x24;
    const float x25 = x20 * x23 + (z2 * x19 - x21 * x14) * x22 + x17;
    object->field_10 = x25;
    const float x26 = x23 * x21 + x22 * (x14 * x20 - y2 * x19) + x18;
    object->field_14 = x26;
    const float x_1C2 = object->field_1C;
    const float x_182 = object->field_18;
    const float x_202 = object->field_20;
    const float sqrtFloat = exe::Math_SqrtFloat(x_1C2 * x_1C2 + x_182 * x_182 + x_202 * x_202);
    object->field_18 = x_182 / sqrtFloat;
    object->field_1C = x_1C2 / sqrtFloat;
    object->field_20 = x_202 / sqrtFloat;
    const float x27 = object->field_10 * object->field_20 - object->field_14 * object->field_1C;
    object->field_0 = x27;
    const float x28 = object->field_18 * object->field_14 - object->field_20 * object->field_C;
    object->field_4 = x28;
    const float x29 = object->field_1C * object->field_C - object->field_18 * object->field_10;
    object->field_8 = x29;
    const float x_4 = object->field_4;
    const float x_0 = object->field_0;
    const float sqrtFloat2 = exe::Math_SqrtFloat(x29 * x29 + x_4 * x_4 + x_0 * x_0);
    object->field_0 = x_0 / sqrtFloat2;
    const float x30 = object->field_4 / sqrtFloat2;
    object->field_4 = x30;
    const float x31 = object->field_8 / sqrtFloat2;
    object->field_8 = x31;
    const float x33 = x31 * object->field_1C - x30 * object->field_20;
    object->field_C = x33;
    const float x34 = object->field_20 * object->field_0 - object->field_18 * object->field_8;
    object->field_10 = x34;
    const float x35 = object->field_18 * object->field_4 - object->field_1C * object->field_0;
    object->field_14 = x35;
}

// 403850
void Dyn_Scene_LCPSolver2Task_vslot0(Dyn* self) {
    auto* child_8 = self->field_8.get();
    struct { Object_18 part; u8 rest[80]; } local_{};
    Object_18& local = local_.part;
    local.field_EA6C = 0;
    local.field_EA70 = 0;
    local.field_0.address = addressOf(child_8);
    local.field_EA78 = 0;
    local.field_EA74 = 0;
    s32 value_C = self->field_C;
    if (value_C <= self->field_10) {
        s32 value = value_C * 12;
        do {
            exe::Dyn_LCPSolver_PreStepGroup(self->field_8->field_44C + value, self->field_14);
            exe::Dyn_LCPSolver_SolveGroupConstraints(&local);
            ++value_C;
            value += 12;
        } while (value_C <= self->field_10);
        const s32 value_EA74 = local.field_EA74;
        if (value_EA74 != 0) exe::free(value_EA74);
        const s32 value_EA6C = local.field_EA6C;
        if (value_EA6C != 0) exe::free_BF6989(value_EA6C);
    }
}

// 4041F0
SAPRadixBroadPhaseManager_Dyn* function_4041F0(SAPRadixBroadPhaseManager_Dyn* self, u32 arg1) {
    const s32 value_1C = self->field_1C;
    if (value_1C != 0) exe::free_BF6989(value_1C);
    const s32 value_10 = self->field_10;
    if (value_10 != 0) exe::free_BF6989(value_10);
    const s32 value_4 = self->field_4;
    if (value_4 != 0) exe::free_BF6989(value_4);
    self->field_0 = kTable_BroadPhaseManager_Dyn;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 404250
void DYN_SAPBroadPhaseManager_DestroyAxes(Object_21* object) {
    const s32 value_1C = object->field_1C;
    if (value_1C != 0) exe::free_BF6989(value_1C);
    const s32 value_10 = object->field_10;
    if (value_10 != 0) exe::free_BF6989(value_10);
    const s32 value_4 = object->field_4;
    if (value_4 != 0) exe::free_BF6989(value_4);
    object->field_0 = kTable_BroadPhaseManager_Dyn;
}

// 4042A0
SAPBroadPhaseManager_Dyn* function_4042A0(SAPBroadPhaseManager_Dyn* self, u32 arg1) {
    exe::Unknown_Dtor(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4042C0
void Unknown_Dtor(SAPBroadPhaseManager_Dyn* sapBroadPhaseManager_Dyn) {
    const s32 value_194 = sapBroadPhaseManager_Dyn->field_194;
    if (value_194 != 0) exe::free_BF6989(value_194);
    for (u32 i = 0u; i < sapBroadPhaseManager_Dyn->field_FC; ++i) release(pointer<void>(sapBroadPhaseManager_Dyn->field_F8.get()[i]));
    auto* child_F8 = sapBroadPhaseManager_Dyn->field_F8.get();
    if (child_F8) exe::free_BF6989(child_F8);
    for (u32 j = 0u; j < sapBroadPhaseManager_Dyn->field_60; ++j) release(pointer<void>(sapBroadPhaseManager_Dyn->field_5C.get()[j]));
    auto* child_5C = sapBroadPhaseManager_Dyn->field_5C.get();
    if (child_5C) exe::free_BF6989(child_5C);
    for (u32 k = 0u; k < sapBroadPhaseManager_Dyn->field_2C; ++k) release(pointer<void>(sapBroadPhaseManager_Dyn->field_28.get()[k]));
    auto* child_28 = sapBroadPhaseManager_Dyn->field_28.get();
    if (child_28) exe::free_BF6989(child_28);
    exe::destroyArray(&sapBroadPhaseManager_Dyn->field_4, 12, 3, kFunction_DYN_Vector_FreeBuffer);
    sapBroadPhaseManager_Dyn->field_0 = kTable_BroadPhaseManager_Dyn;
}

// 404550
void Dyn_TerrainShape_vslot3(u32, u32, u32) {

}

// 404DC0
bool DYN_GeneralConvex_SimplexTriangleRegion(DYN* self, s32 extra, s32 extra2, s32 extra3, Object_24* object) {
    const s32 value = extra2 * 3;
    auto* object2 = as<Object_27>(advance(object, value * 8 + 152));
    const s32 value2 = s32(addressOf(self)) * 3;
    const double value3 = at<double>(&object->items_98, value * 8) - at<double>(&object->items_98, value2 * 8);
    auto* object3 = as<Object_25>(advance(object, value2 * 8));
    const double value4 = object2->field_8 - object3->field_A0;
    auto* object4 = as<Object_28>(advance(object, extra * 24));
    const double value5 = object2->field_10 - object3->field_A8;
    auto* object5 = &object->items_98[extra3];
    const double value6 = object4->field_98 - object3->field_98;
    const double value7 = object4->field_A0 - object3->field_A0;
    const double value8 = object4->field_A8 - object3->field_A8;
    const double value9 = value7 * value5 - value8 * value4;
    const double value10 = value8 * value3 - value5 * value6;
    const double value11 = value4 * value6 - value3 * value7;
    const double value12 = object4->field_98 - object3->field_98;
    const double value13 = object4->field_A0 - object3->field_A0;
    const double value14 = object4->field_A8 - object3->field_A8;
    const double value15 = object5->field_0 - object3->field_98;
    const double value16 = object5->field_8 - object3->field_A0;
    const double value17 = object5->field_10 - object3->field_A8;
    const double value18 = value16 * value14 - value17 * value13;
    const double value19 = value17 * value12 - value14 * value15;
    const double value20 = value15 * value13 - value12 * value16;
    const double value21 = (object4->field_98 - object3->field_98) * object3->field_98;
    const double value22 = (object4->field_A8 - object3->field_A8) * object3->field_A8;
    const double value23 = value21 + (object4->field_A0 - object3->field_A0) * object3->field_A0 + value22;
    if (0.0 >= value23) {
        const double value24 = (object3->field_98 - object4->field_98) * object4->field_98;
        const double value25 = (object3->field_A8 - object4->field_A8) * object4->field_A8;
        const double value26 = value24 + (object3->field_A0 - object4->field_A0) * object4->field_A0 + value25;
        if (0.0 >= value26) {
            const double value27 = object4->field_98 - object3->field_98;
            const double value28 = object4->field_A0 - object3->field_A0;
            const double value29 = object4->field_A8 - object3->field_A8;
            const double value30 = (value28 * value11 - value29 * value10) * object3->field_98 + object3->field_A0 * (value29 * value9 - value11 * value27);
            const double value31 = (value27 * value10 - value28 * value9) * object3->field_A8 + value30;
            if (0.0 >= value31) {
                const double value32 = object4->field_98 - object3->field_98;
                const double value33 = object4->field_A0 - object3->field_A0;
                const double value34 = object4->field_A8 - object3->field_A8;
                const double value35 = (value20 * value32 - value34 * value18) * object3->field_A0 + (value34 * value19 - value33 * value20) * object3->field_98;
                const double value36 = (value18 * value33 - value32 * value19) * object3->field_A8 + value35;
                if (0.0 >= value36) {
                    object->items_98[0].field_0 = object3->field_98;
                    object->items_98[0].field_8 = object3->field_A0;
                    object->items_98[0].field_10 = object3->field_A8;
                    object->items_98[1].field_0 = object4->field_98;
                    object->items_98[1].field_8 = object4->field_A0;
                    object->items_98[1].field_10 = object4->field_A8;
                    object->field_F8 = object3->field_F8;
                    object->field_100 = object3->field_100;
                    object->field_108 = object3->field_108;
                    object->field_110 = object4->field_F8;
                    object->field_118 = object4->field_100;
                    object->field_120 = object4->field_108;
                    object->field_158 = object3->field_158;
                    object->field_160 = object3->field_160;
                    object->field_168 = object3->field_168;
                    object->field_170 = object4->field_158;
                    object->field_178 = object4->field_160;
                    object->field_180 = object4->field_168;
                    const double value37 = object->items_98[1].field_0 - object->items_98[0].field_0;
                    const double value38 = object->items_98[1].field_8 - object->items_98[0].field_8;
                    const double value39 = object->items_98[1].field_10 - object->items_98[0].field_10;
                    const double value40 = value38 * value38 + value37 * value37 + value39 * value39;
                    const double value41 = (object->items_98[0].field_8 * value38 + value37 * object->items_98[0].field_0 + object->items_98[0].field_10 * value39) / value40;
                    object->field_80 = value37 * value41 - object->items_98[0].field_0;
                    object->field_88 = value38 * value41 - object->items_98[0].field_8;
                    object->field_90 = value39 * value41 - object->items_98[0].field_10;
                    object->field_1B8 = 2;
                    return true;
                }
            }
        }
    }
    return false;
}

// 405AA0
void Dyn_TriangleShape_vslot0() {

}

// 405BF0
Vec3* Dyn_TriangleShape_vslot2(TriangleShape_Dyn* self, Vec3* to, Vec3* to2, Object_30* object) {
    const float y = to2->y;
    const float x_0 = object->field_0;
    const float x = to2->x;
    const float z = to2->z;
    const float x2 = object->field_8 * z + x_0 * x + object->field_4 * y;
    Object_31 local{};
    local.items_0[0] = x2;
    const float x3 = object->field_10 * y + object->field_C * x + object->field_14 * z;
    local.items_0[1] = x3;
    const float x4 = z * object->field_20 + x * object->field_18 + y * object->field_1C;
    local.items_0[2] = x4;
    const float x_02 = local.items_0[1];
    const float x_03 = local.items_0[0];
    const float x_04 = local.items_0[2];
    const float x5 = self->field_218 * x_04 + self->field_210 * x_03 + self->field_214 * x_02;
    local.items_0[0] = x5;
    const float x6 = self->field_220 * x_02 + self->field_21C * x_03 + self->field_224 * x_04;
    local.items_0[1] = x6;
    const float x7 = x_03 * self->field_228 + x_02 * self->field_22C + x_04 * self->field_230;
    local.items_0[2] = x7;
    s32 value = local.items_0[1] > local.items_0[0];
    if (local.items_0[2] > local.items_0[value]) value = 2;
    const s32 value2 = value * 3 + 132;
    auto* p = as<Vec3>(advance(self, value2 * 4));
    const float x8 = p->z * object->field_18;
    const float x_24 = object->field_24;
    const float x9 = x_0 * at<float>(self, value2 * 4) + p->y * object->field_C + x8 + x_24;
    to->x = x9;
    const float x10 = object->field_1C * p->z;
    const float x_28 = object->field_28;
    const float x11 = object->field_10 * p->y + p->x * object->field_4 + x10 + x_28;
    to->y = x11;
    const float x12 = object->field_20 * p->z;
    const float x_2C = object->field_2C;
    const float x13 = object->field_14 * p->y + object->field_8 * p->x + x12 + x_2C;
    to->z = x13;
    return p;
}

// 405D80
Object_32* Dyn_TriangleShape_vslot3(TriangleShape_Dyn* self, Object_32* object, Object_33* object2, Object_34* object3) {
    Object_35 local{};
    local.items_0[0] = float(object2->field_0);
    local.items_0[1] = float(object2->field_8);
    local.items_0[2] = float(object2->field_10);
    const double value_8 = object3->field_8;
    const double value_4 = object3->field_4;
    const double value_0 = local.items_0[1];
    const double value_02 = object3->field_0;
    const double value_03 = local.items_0[0];
    const double value_04 = local.items_0[2];
    local.items_0[0] = float(value_8 * value_04 + value_02 * value_03 + value_4 * value_0);
    const double value = object3->field_10 * value_0 + object3->field_C * value_03 + object3->field_14 * value_04;
    local.items_0[1] = float(value);
    const double value2 = value_04 * object3->field_20 + value_03 * object3->field_18 + value_0 * object3->field_1C;
    local.items_0[2] = float(value2);
    const double value_05 = local.items_0[1];
    const double value_06 = local.items_0[0];
    const double value_07 = local.items_0[2];
    const double value3 = self->field_218 * value_07 + self->field_210 * value_06 + self->field_214 * value_05;
    local.items_0[0] = float(value3);
    const double value4 = self->field_220 * value_05 + self->field_21C * value_06 + self->field_224 * value_07;
    local.items_0[1] = float(value4);
    const double value5 = value_06 * self->field_228 + value_05 * self->field_22C + value_07 * self->field_230;
    local.items_0[2] = float(value5);
    s32 value6 = local.items_0[1] > local.items_0[0];
    if (local.items_0[2] > local.items_0[value6]) value6 = 2;
    const s32 value7 = value6 * 3 + 132;
    auto* p = as<Vec3>(advance(self, value7 * 4));
    const double value8 = at<float>(self, value7 * 4 + 4);
    const double x = p->x;
    const double z = p->z;
    const double value_24 = object3->field_24;
    const double value9 = object3->field_18 * z + value_02 * x + value8 * object3->field_C + value_24;
    local.items_0[0] = float(value9);
    const double value_28 = object3->field_28;
    const double value10 = value_4 * x + object3->field_10 * value8 + object3->field_1C * z + value_28;
    local.items_0[1] = float(value10);
    const double value_2C = object3->field_2C;
    const double value11 = x * value_8 + value8 * object3->field_14 + z * object3->field_20 + value_2C;
    local.items_0[2] = float(value11);
    const double value_08 = local.items_0[1];
    const double value_09 = local.items_0[2];
    object->field_0 = local.items_0[0];
    object->field_8 = value_08;
    object->field_10 = value_09;
    return object;
}

// 405FC0
TriangleShape_Dyn* function_405FC0(TriangleShape_Dyn* self, u32 arg1) {
    part<s32>(self->items_0, 0) = kTable_Shape_Dyn;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 406210
TerrainShape_Dyn* function_406210(TerrainShape_Dyn* self, u32 arg1) {
    self->field_0 = kTable_Shape_Dyn;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 406240
SphereShape_Dyn* function_406240(SphereShape_Dyn* self, u32 arg1) {
    self->field_0 = kTable_Shape_Dyn;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 406270
Shape_Dyn* function_406270(Shape_Dyn* self, u32 arg1) {
    self->field_0 = kTable_Shape_Dyn;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 406290
CylinderShape_Dyn* function_406290(CylinderShape_Dyn* self, u32 arg1) {
    self->field_0 = kTable_Shape_Dyn;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4708A0
void function_4708A0() {

}

// 590BA0
Object_3* STL_Tree_Buynode_TreeValue(s32 arg1, s32 arg2, s32 arg3, Object_2* object, s32 arg5) {
    auto* allocate2 = as<Object_3>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_58D4B0(&allocate2->field_10, &object->field_4);
    allocate2->field_1C = u8(arg5);
    allocate2->field_1D = 0;
    return allocate2;
}

// 669F50
Object_5* STL_Tree_BuyNode(s32 arg1, s32 arg2, s32 arg3, Object_4* object, s32 arg5) {
    auto* allocate2 = as<Object_5>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_665340(&allocate2->field_10, &object->field_4);
    allocate2->field_1C = u8(arg5);
    allocate2->field_1D = 0;
    return allocate2;
}

// 8011C0
Object_7* STL_UninitializedCopy20(Object_6* self, Object_6* object, Object_7* object2, u32, u32, u32) {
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

// 801E20
// to polish: 14 places without a name
Object_10* STL_Vector_InsertN(Object_8* self, u32, Object_9* object, u32 arg3, Object_10* object2) {
    Object_11 local{};
    local.field_0 = at<float>(object2, 0);
    local.field_4 = at<float>(object2, 4);
    auto* child_4 = self->field_4.get();
    local.field_8 = at<float>(object2, 8);
    local.field_C = object2->field_C;
    local.field_10 = object2->field_10;
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - s32(addressOf(child_4));
        object2 = pointer<Object_10>(value2 * 0x66666667);
        const u32 value3 = value2 / 20;
        value = value3;
    }
    if (arg3 == 0u) return object2;
    s32 value4{};
    if (!child_4) {
        value4 = 0;
    }
    else {
        const s32 value5 = (self->field_8 - s32(addressOf(child_4))) / 20;
        value4 = value5;
    }
    if (u32(s32(maxItems(20)) - value4) < arg3) exe::function_801D40();
    s32 value6{};
    if (!child_4) {
        value6 = 0;
    }
    else {
        const s32 value7 = (self->field_8 - s32(addressOf(child_4))) / 20;
        value6 = value7;
    }
    if (value < u32(value6 + s32(arg3))) {
        const s32 value8 = value >> 1;
        auto* bad_alloc_std = u32(s32(maxItems(20)) - value8) >= value ? pointer<Bad_alloc_std>(s32(value) + value8) : nullptr;
        s32 value9{};
        if (!child_4) {
            value9 = 0;
        }
        else {
            const s32 value10 = (self->field_8 - s32(addressOf(child_4))) / 20;
            value9 = value10;
        }
        if (addressOf(bad_alloc_std) < u32(value9 + s32(arg3))) {
            bad_alloc_std = pointer<Bad_alloc_std>(exe::function_8003D0(self) + s32(arg3));
        }
        auto* result = exe::function_800630(bad_alloc_std);
        const u32 value11 = arg3 & 0xFFFFFF00u;
        const s32 result2 = exe::function_801AA0(self, exe::STL_UninitializedCopy20(self->field_4, object, result, self, result, value11), arg3, &local);
        exe::STL_UninitializedCopy20(object, self->field_8, result2, self, result, value11 & 0xFFFFFF00u);
        auto* child_42 = self->field_4.get();
        s32 value12{};
        if (!child_42) {
            value12 = 0;
        }
        else {
            const s32 value13 = (self->field_8 - s32(addressOf(child_42))) / 20;
            value12 = value13;
        }
        const s32 value14 = s32(arg3) + value12;
        if (child_42) exe::free(child_42);
        self->field_C = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 20));
        self->field_8 = addressOf(advance(result, value14 * 20));
        self->field_4.address = addressOf(result);
        return result;
    }
    const s32 value_8 = self->field_8;
    const u32 value15 = (value_8 - s32(addressOf(object))) / 20;
    if (value15 < arg3) {
        Object_10* object3 = pointer<Object_10>(arg3 * 20);
        exe::function_801B40(self, object, value_8, advance(object3, s32(addressOf(object))));
        const s32 value_82 = self->field_8;
        const s32 value16 = (value_82 - s32(addressOf(object))) / 20;
        exe::function_801AA0(self, value_82, s32(arg3) - value16, &local);
        self->field_8 = addressOf(advance(object3, self->field_8));
        Object_9* object4 = pointer<Object_9>(self->field_8 - s32(addressOf(object3)));
        for (; object != object4; ++object) {
            object->field_0 = local.field_0;
            object->field_4 = local.field_4;
            object->field_8 = local.field_8;
            object->field_C = local.field_C;
            object->field_10 = local.field_10;
        }
        return object3;
    }
    const s32 value17 = arg3 * 20;
    Object_9* object5 = pointer<Object_9>(value_8 - value17);
    self->field_8 = exe::function_801B40(self, object5, value_8, value_8);
    auto* result3 = exe::function_801910(object, object5, value_8);
    auto* object6 = advance(object, value17);
    if (object == object6) return result3;
    const float x_C = local.field_C;
    const float x_4 = local.field_4;
    const float x_0 = local.field_0;
    const float x_8 = local.field_8;
    const float x_10 = local.field_10;
    auto* object7 = as<Object_10>(&object->field_8);
    for (;;) {
        at<float>(object7, -8) = x_0;
        at<float>(object7, -4) = x_4;
        at<float>(object7, 0) = x_8;
        at<float>(object7, 4) = x_C;
        at<float>(object7, 8) = x_10;
        object7 = advance(object7, 20);
        if (addressOf(advance(object7, -8)) == addressOf(object6)) return object7;
    }
}

// BC7A90
void CloudPuff_SetSortKey(CloudPuff* self, float key) {
    self->field_34 = key;
}

// BC8070
// to polish: 5 places without a name
void LightningStrandVector_Reserve(LightningStrandVector* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 8);
    auto* object = new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            at<s32>(object, i * 8) = at<s32>(child_0, i * 8);
            at<s32>(object, i * 8 + 4) = at<s32>(child_0, i * 8 + 4);
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// ---- functions whose arguments come in registers
void enter_401FE0(Cpu& c) { enterPrivate(c, 0, [&] { return Mit_Mat33_MulVec(incoming<Mat33*>(c.ecx), incoming<Vec3*>(c.edx), incoming<Vec3*>(c.eax)); }); }
void enter_4029B0(Cpu& c) { enterPrivate(c, 1, [&] { return Mit_Mat33_RotateAroundAxis(incoming<Mat33*>(c.ecx), incoming<Vec3*>(c.eax), incoming<Object_16*>(c.esi), incomingArgument<float>(c, 0)); }); }
void enter_404250(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_SAPBroadPhaseManager_DestroyAxes(incoming<Object_21*>(c.esi)); }); }
void enter_404DC0(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_GeneralConvex_SimplexTriangleRegion(incoming<DYN*>(c.ecx), incoming<s32>(c.edx), incoming<s32>(c.eax), incoming<s32>(c.edi), incomingArgument<Object_24*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::Mit_Mat33_MulVec_00401FE0), "lanec_effects", "Mit_Mat33_MulVec", enter_401FE0},
    {s32(game::exe::fn::other::Mit_Mat33_RotateAroundAxis_004029B0), "lanec_effects", "Mit_Mat33_RotateAroundAxis", enter_4029B0},
    {EXE_ROW(fn::effects::Dyn_Scene_LCPSolver2Task_vslot0), "lanec_effects", "Dyn_Scene_LCPSolver2Task_vslot0", GAME_MEMBER(Dyn_Scene_LCPSolver2Task_vslot0)},
    {EXE_ROW(fn::effects::function_4041F0), "lanec_effects", "function_4041F0", GAME_MEMBER(function_4041F0)},
    {s32(game::exe::fn::other::DYN_SAPBroadPhaseManager_DestroyAxes_00404250), "lanec_effects", "DYN_SAPBroadPhaseManager_DestroyAxes", enter_404250},
    {EXE_ROW(fn::effects::function_4042A0), "lanec_effects", "function_4042A0", GAME_MEMBER(function_4042A0)},
    {EXE_ROW(fn::other::Unknown_Dtor_004042c0), "lanec_effects", "Unknown_Dtor", GAME_STDCALL(Unknown_Dtor)},
    {EXE_ROW(fn::effects::Dyn_TerrainShape_vslot3), "lanec_effects", "Dyn_TerrainShape_vslot3", GAME_STDCALL(Dyn_TerrainShape_vslot3)},
    {s32(game::exe::fn::other::DYN_GeneralConvex_SimplexTriangleRegion_00404DC0), "lanec_effects", "DYN_GeneralConvex_SimplexTriangleRegion", enter_404DC0},
    {EXE_ROW(fn::effects::Dyn_TriangleShape_vslot0), "lanec_effects", "Dyn_TriangleShape_vslot0", GAME_STDCALL(Dyn_TriangleShape_vslot0)},
    {EXE_ROW(fn::effects::Dyn_TriangleShape_vslot2), "lanec_effects", "Dyn_TriangleShape_vslot2", GAME_MEMBER(Dyn_TriangleShape_vslot2)},
    {EXE_ROW(fn::dyn::triangleShapeVslot3), "lanec_effects", "Dyn_TriangleShape_vslot3", GAME_MEMBER(Dyn_TriangleShape_vslot3)},
    {EXE_ROW(fn::effects::function_405FC0), "lanec_effects", "function_405FC0", GAME_MEMBER(function_405FC0)},
    {EXE_ROW(fn::effects::function_406210), "lanec_effects", "function_406210", GAME_MEMBER(function_406210)},
    {EXE_ROW(fn::effects::function_406240), "lanec_effects", "function_406240", GAME_MEMBER(function_406240)},
    {EXE_ROW(fn::effects::function_406270), "lanec_effects", "function_406270", GAME_MEMBER(function_406270)},
    {EXE_ROW(fn::effects::function_406290), "lanec_effects", "function_406290", GAME_MEMBER(function_406290)},
    {EXE_ROW(fn::menu::fn_4708A0), "lanec_effects", "function_4708A0", GAME_STDCALL(function_4708A0)},
    {EXE_ROW(fn::effects::STL_Tree_Buynode_TreeValue), "lanec_effects", "STL_Tree_Buynode_TreeValue", GAME_STDCALL(STL_Tree_Buynode_TreeValue)},
    {EXE_ROW(fn::effects::STL_Tree_BuyNode), "lanec_effects", "STL_Tree_BuyNode", GAME_STDCALL(STL_Tree_BuyNode)},
    {EXE_ROW(fn::app::STL_UninitializedCopy20_008011C0), "lanec_effects", "STL_UninitializedCopy20", GAME_REGISTERS(STL_UninitializedCopy20)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_00801E20), "lanec_effects", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::effects::CloudPuff_SetSortKey), "lanec_effects", "CloudPuff_SetSortKey", GAME_MEMBER(CloudPuff_SetSortKey)},
    {EXE_ROW(fn::effects::LightningStrandVector_Reserve), "lanec_effects", "LightningStrandVector_Reserve", GAME_MEMBER(LightningStrandVector_Reserve)},
};
extern "C" const x32::Fn k3a_004042C0 = GAME_STDCALL(Unknown_Dtor); extern "C" void k3_004042C0(x32::Cpu& c) { k3a_004042C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004708A0 = GAME_STDCALL(function_4708A0); extern "C" void k3_004708A0(x32::Cpu& c) { k3a_004708A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008011C0 = GAME_REGISTERS(STL_UninitializedCopy20); extern "C" void k3_008011C0(x32::Cpu& c) { k3a_008011C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00801E20 = GAME_MEMBER(STL_Vector_InsertN); extern "C" void k3_00801E20(x32::Cpu& c) { k3a_00801E20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
