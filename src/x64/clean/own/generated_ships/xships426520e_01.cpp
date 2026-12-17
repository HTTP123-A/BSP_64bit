// xships426520e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships426520e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships426520e {
namespace {
// 426520
void NativeStringVector_Reserve(Object_11* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = addressOf(exe::operator_new(arg1 * 8));
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 8;
        String* string = pointer<String>(value + new_);
        if (string) {
            String* string2 = pointer<String>(self->field_0 + value);
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
        }
    }
    for (s32 j = 0; j < self->field_4; ++j) {
        String* string3 = pointer<String>(self->field_0 + j * 8);
        string3->destroy();
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// 4C87D0
StreamedDialogRecord* StreamedDialogRecord_Construct(StreamedDialogRecord* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 1.0f;
    return self;
}

// C58920
// to polish: long
Object_1* DYN_ConvexHull_SelectSimplex(Object_1* object, Object_2* object2, s32 arg3, s32 arg4) {
    Object_4 local4{};
    local4.field_0 = float(0.009999999776482582);
    local4.field_4 = float(0.019999999552965164);
    Object_4 local5{};
    local5.field_0 = local4.field_0;
    local4.field_8 = float(1.0);
    local5.field_4 = local4.field_4;
    local5.field_8 = local4.field_8;
    const s32 stableSupportVertex = exe::DYN_ConvexHull_StableSupportVertex(&local5, object2, arg3, arg4);
    local4.field_0 = float(-0.009999999776482582);
    local4.field_4 = float(-0.019999999552965164);
    local4.field_8 = float(-1.0);
    const s32 stableSupportVertex2 = exe::DYN_ConvexHull_StableSupportVertex(&local4, object2, arg3, arg4);
    auto* p = as<Vec3>(advance(object2, stableSupportVertex2 * 12));
    const s32 value = stableSupportVertex * 3;
    auto* p2 = as<Vec3>(object2 + value);
    const double value2 = double(at<float>(object2, value * 4)) - p->x;
    Object_3 local{};
    local.field_14.address = addressOf(p);
    local4.field_0 = float(value2);
    local4.field_4 = float(double(p2->y) - p->y);
    const double z = p2->z;
    local5.field_4 = local4.field_4;
    const double value3 = z - p->z;
    local5.field_0 = local4.field_0;
    local4.field_8 = float(value3);
    local5.field_8 = local4.field_8;
    if (stableSupportVertex != stableSupportVertex2) {
        const double value_4 = local4.field_4;
        const double value_0 = local4.field_0;
        const double value_8 = local4.field_8;
        if (float(value_8 * value_8 + value_4 * value_4 + value_0 * value_0) != 0.0) {
            const double value4 = value_4 * 0.0;
            Object_4 local3{};
            local3.field_0 = float(value_8 * 0.019999999552965164 - value4);
            Object_4 local6{};
            local6.field_0 = local3.field_0;
            const double value5 = 0.0 * value_0;
            at<double>(&local, 0) = value_8;
            local3.field_4 = float(value5 - value_8);
            local6.field_4 = local3.field_4;
            local3.field_8 = float(value_4 - 0.019999999552965164 * value_0);
            local6.field_8 = local3.field_8;
            local.field_0 = float(at<double>(&local, 0) - value4);
            struct { Object_4 part; u8 rest[4]; } local7_{};
            Object_4& local7 = local7_.part;
            local7.field_0 = local.field_0;
            local.field_4 = float(value5 - value_8 * -0.019999999552965164);
            local7.field_4 = local.field_4;
            local.field_8 = float(-0.019999999552965164 * value_4 - value_0);
            const double value_42 = local3.field_4;
            const double value_02 = local3.field_0;
            local7.field_8 = local.field_8;
            const double value_82 = local3.field_8;
            Object_4 local2{};
            at<double>(&local2, 0) = local.field_4;
            local.field_18 = local.field_0;
            at<double>(&local3, 0) = local.field_8;
            local.field_0 = exe::Math_SqrtFloat(float(value_42 * value_42 + value_02 * value_02 + value_82 * value_82));
            const double value_18 = local.field_18;
            const double value6 = at<double>(&local2, 0);
            const double value7 = at<double>(&local3, 0);
            const double sqrtFloat = exe::Math_SqrtFloat(float(value_18 * value_18 + value6 * value6 + value7 * value7));
            auto* object3 = local.field_0 > sqrtFloat ? &local6 : &local7;
            auto* normalizeVector = exe::DYN_ConvexHull_NormalizeVector(object3, &local3);
            const s32 value_43 = normalizeVector->field_4;
            local6.field_0 = floatOf(normalizeVector->field_0);
            const s32 value_83 = normalizeVector->field_8;
            local6.field_4 = floatOf(value_43);
            local6.field_8 = floatOf(value_83);
            s32 stableSupportVertex3 = exe::DYN_ConvexHull_StableSupportVertex(&local6, object2, arg3, arg4);
            if (stableSupportVertex3 == stableSupportVertex || stableSupportVertex3 == stableSupportVertex2) {
                local3.field_0 = float(-0.0 - local6.field_0);
                local3.field_4 = float(-0.0 - local6.field_4);
                local3.field_8 = float(-0.0 - local6.field_8);
                stableSupportVertex3 = exe::DYN_ConvexHull_StableSupportVertex(&local3, object2, arg3, arg4);
            }
            if (stableSupportVertex3 != stableSupportVertex && stableSupportVertex3 != stableSupportVertex2) {
                const s32 value8 = stableSupportVertex3 * 3;
                const s32 value9 = addressOf(object2 + value8);
                const double value10 = double(at<float>(object2, value8 * 4)) - p2->x;
                local.field_0 = floatOf(value9);
                local3.field_0 = float(value10);
                local3.field_4 = float(double(pointer<Vec3>(value9)->y) - p2->y);
                const double value11 = double(pointer<Vec3>(value9)->z) - p2->z;
                local6.field_0 = local3.field_0;
                local6.field_4 = local3.field_4;
                local3.field_8 = float(value11);
                const double value_44 = local3.field_4;
                local6.field_8 = local3.field_8;
                const double value_84 = local4.field_8;
                const double value_85 = local3.field_8;
                const double value_45 = local4.field_4;
                local2.field_0 = float(value_44 * value_84 - value_85 * value_45);
                const double value_03 = local4.field_0;
                const double value_04 = local3.field_0;
                local2.field_4 = float(value_85 * value_03 - value_84 * value_04);
                local2.field_8 = float(value_45 * value_04 - value_44 * value_03);
                auto* normalizeVector2 = exe::DYN_ConvexHull_NormalizeVector(&local2, &local4);
                const s32 value_46 = normalizeVector2->field_4;
                const s32 value_86 = normalizeVector2->field_8;
                local7.field_0 = floatOf(normalizeVector2->field_0);
                local7.field_4 = floatOf(value_46);
                local7.field_8 = floatOf(value_86);
                s32 stableSupportVertex4 = exe::DYN_ConvexHull_StableSupportVertex(&local7, object2, arg3, arg4);
                if (stableSupportVertex4 == stableSupportVertex || stableSupportVertex4 == stableSupportVertex2 || stableSupportVertex4 == stableSupportVertex3) {
                    local4.field_0 = float(-0.0 - local7.field_0);
                    local4.field_4 = float(-0.0 - local7.field_4);
                    local4.field_8 = float(-0.0 - local7.field_8);
                    stableSupportVertex4 = exe::DYN_ConvexHull_StableSupportVertex(&local4, object2, arg3, arg4);
                }
                if (stableSupportVertex4 != stableSupportVertex && stableSupportVertex4 != stableSupportVertex2 && stableSupportVertex4 != stableSupportVertex3) {
                    const s32 value_05 = bitsOf(local.field_0);
                    local4.field_0 = float(double(pointer<Vec3>(value_05)->x) - p2->x);
                    local4.field_4 = float(double(pointer<Vec3>(value_05)->y) - p2->y);
                    auto* child_14 = local.field_14.get();
                    local4.field_8 = float(double(pointer<Vec3>(value_05)->z) - p2->z);
                    local3.field_0 = float(double(child_14->x) - p2->x);
                    local3.field_4 = float(double(child_14->y) - p2->y);
                    auto* p3 = as<Vec3>(advance(object2, stableSupportVertex4 * 12));
                    local3.field_8 = float(double(child_14->z) - p2->z);
                    const double value_47 = local3.field_4;
                    const double value_87 = local4.field_8;
                    const double value_88 = local3.field_8;
                    const double value_48 = local4.field_4;
                    local2.field_0 = float(value_47 * value_87 - value_88 * value_48);
                    const double value_06 = local4.field_0;
                    const double value_07 = local3.field_0;
                    local2.field_4 = float(value_88 * value_06 - value_87 * value_07);
                    local2.field_8 = float(value_48 * value_07 - value_47 * value_06);
                    local4.field_0 = float(double(p3->x) - p2->x);
                    local4.field_4 = float(double(p3->y) - p2->y);
                    local4.field_8 = float(double(p3->z) - p2->z);
                    const double value12 = float(double(local4.field_4) * local2.field_4 + double(local4.field_0) * local2.field_0 + double(local4.field_8) * local2.field_8);
                    if (0.0 > value12) {
                        const u32 value13 = stableSupportVertex3 ^ stableSupportVertex4;
                        stableSupportVertex4 = stableSupportVertex4 ^ value13;
                        stableSupportVertex3 = value13 ^ stableSupportVertex4;
                    }
                    object->field_0 = stableSupportVertex;
                    object->field_4 = stableSupportVertex2;
                    object->field_8 = stableSupportVertex3;
                    object->field_C = stableSupportVertex4;
                    return object;
                }
            }
        }
    }
    object->field_0 = -1;
    object->field_4 = -1;
    object->field_8 = -1;
    object->field_C = -1;
    return object;
}

// C5D900
// to polish: 4 places without a name
s32 DYN_ConvexHull_CollectTriangles(DYN* self, s32 extra, Ref<Object_7>* to, s32* to2, s32 arg3) {
    if (exe::DYN_ConvexHull_BuildTriangles(extra, self, arg3) == 0) return 0;
    s32 value{};
    Object_7* object{};
    if (g_109EA04 <= 0) {
        value = 0;
        object = nullptr;
    }
    else {
        auto* global_109EA00 = g_109EA00.get();
        s32 value2 = 0;
        value = 0;
        s32 value3 = 0;
        object = nullptr;
        s32 value4 = 0;
        s32 value5{};
        Object_7* object2{};
        s32 value7{};
        Object_7* new_{};
        s32 value8{};
        s32 value9{};
        do {
            if (global_109EA00[value2]) {
                s32 value6 = 0;
                do {
                    value7 = at<s32>(global_109EA00[value2], value6);
                    if (value == value3) {
                        value4 = value3 * 2;
                        if (value3 == 0) value4 = 16;
                        new_ = exe::operator_new((highProductUnsigned(u32(value4), 4u) != 0u ? -1 : 0) | value4 * 4);
                        if (value > 0) {
                            value8 = s32(addressOf(object) - addressOf(new_));
                            object2 = new_;
                            value9 = value;
                            for (;;) {
                                object2->items_0[0] = at<s32>(object2, value8);
                                object2 = advance(object2, 4);
                                value5 = value9 - 1;
                                if (value9 == 1) break;
                                value9 = value5;
                            }
                        }
                        if (object) exe::free(object);
                        object = new_;
                        value3 = value4;
                    }
                    at<s32>(object, value * 4) = value7;
                    global_109EA00 = g_109EA00.get();
                    value6 += 4;
                    ++value;
                } while (value6 < 12);
                auto* global_109EA002 = global_109EA00[value2].get();
                if (global_109EA002) {
                    global_109EA00[global_109EA002->field_18].address = 0;
                    exe::Mit_PoolAllocator_36_128_Free(global_109EA002);
                    global_109EA00 = g_109EA00.get();
                    value3 = value4;
                }
            }
            ++value2;
        } while (value2 < g_109EA04);
    }
    const s32 value10 = value / 3;
    (*to).address = addressOf(object);
    *to2 = value10;
    g_109EA04 = 0;
    return 1;
}

// C5DDD0
void DYN_ConvexHull_BuildInternal(DYN* dyn, s32 arg2, s32 arg3) {
    Object_9 local{};
    local.field_0 = 1;
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = 0;
    local.field_10 = 0;
    local.field_14 = 0;
    Object_10 local2{};
    local2.field_18 = 4096;
    local2.field_1C = 4096;
    local2.field_0 = 1;
    local2.field_10 = 0.001f;
    local2.field_4 = arg2;
    local2.field_14 = 0.01f;
    local2.field_C = 12;
    local2.field_8 = arg3;
    exe::DYN_ConvexHull_GenerateTriangles(&local, &local2);
    const s32 value_14 = local.field_14;
    const s32 value_8 = local.field_8;
    exe::DYN_ConvexHull_BuildVertexAdjacency(dyn, local.field_4, value_8, local.field_C, value_14);
    if (value_8 != 0) exe::free(value_8);
    if (value_14 != 0) exe::free(value_14);
}

// C5DEB0
void DYN_ConvexHull_Replace(DYN* self, s32 arg1, s32 arg2) {
    auto* dyn_0 = self->dyn_0.get();
    if (dyn_0) {
        const s32 value_C = dyn_0->field_C;
        if (value_C != 0) exe::free(value_C);
        auto* dyn_02 = dyn_0->dyn_0.get();
        if (dyn_02) exe::free(dyn_02);
        exe::free_BF65AC(dyn_0);
    }
    auto* allocate2 = as<DYN>(allocate(104u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->dyn_0.address = 0;
        allocate2->field_4 = 0;
        allocate2->field_8 = 0;
        allocate2->field_C = 0;
        allocate2->field_10 = 0;
        allocate2->field_14 = 0;
    }
    exe::DYN_ConvexHull_BuildInternal(allocate2, arg1, arg2);
    self->dyn_0.address = addressOf(allocate2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::stringArray::reserve), "auto_ships", "NativeStringVector_Reserve", GAME_MEMBER(NativeStringVector_Reserve)},
    {EXE_ROW(fn::files::BSP_StreamedDialogRecord_Construct), "auto_ships", "StreamedDialogRecord_Construct", GAME_MEMBER(StreamedDialogRecord_Construct)},
    {EXE_ROW(fn::ships::DYN_ConvexHull_SelectSimplex_00C58920), "auto_ships", "DYN_ConvexHull_SelectSimplex", GAME_STDCALL(DYN_ConvexHull_SelectSimplex)},
    {EXE_ROW(fn::ships::DYN_ConvexHull_CollectTriangles_00C5D900), "auto_ships", "DYN_ConvexHull_CollectTriangles", GAME_REGISTERS(DYN_ConvexHull_CollectTriangles)},
    {EXE_ROW(fn::ships::DYN_ConvexHull_BuildInternal_00C5DDD0), "auto_ships", "DYN_ConvexHull_BuildInternal", GAME_STDCALL(DYN_ConvexHull_BuildInternal)},
    {EXE_ROW(fn::ships::DYN_ConvexHull_Replace_00C5DEB0), "auto_ships", "DYN_ConvexHull_Replace", GAME_MEMBER(DYN_ConvexHull_Replace)},
};
extern "C" const x32::Fn k3a_00C5D900 = GAME_REGISTERS(DYN_ConvexHull_CollectTriangles); extern "C" void k3_00C5D900(x32::Cpu& c) { k3a_00C5D900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C5DDD0 = GAME_STDCALL(DYN_ConvexHull_BuildInternal); extern "C" void k3_00C5DDD0(x32::Cpu& c) { k3a_00C5DDD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00426520 = GAME_MEMBER(NativeStringVector_Reserve); extern "C" void k3_00426520(x32::Cpu& c) { k3a_00426520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C5DEB0 = GAME_MEMBER(DYN_ConvexHull_Replace); extern "C" void k3_00C5DEB0(x32::Cpu& c) { k3a_00C5DEB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
