// xshipsc51480e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshipsc51480e_calls.h"

namespace game::xshipsc51480e {
namespace {
// C51480
void DYN_ConvexHull_ExtrudeTriangle(Object_1* object, s32 arg1) {
    auto* dyn_0 = object->dyn_0.get();
    auto* dyn_8 = object->dyn_8.get();
    const s32 global_109EA04 = g_109EA04;
    auto* dyn_4 = object->dyn_4.get();
    const s32 allocate2 = exe::Mit_PoolAllocator_36_128_Allocate();
    Object_3* appendTriangle{};
    if (allocate2 == 0) {
        appendTriangle = nullptr;
    }
    else {
        appendTriangle = exe::DYN_ConvexHull_AppendTriangle(dyn_4, dyn_8, arg1, allocate2);
    }
    appendTriangle->field_C = object->field_C;
    const s32 value = global_109EA04 + 1;
    appendTriangle->field_10 = value;
    const s32 value2 = global_109EA04 + 2;
    appendTriangle->field_14 = value2;
    *exe::DYN_ConvexHull_FindNeighborSlot(g_109EA00.get()[object->field_C], dyn_4, dyn_8) = global_109EA04;
    const s32 allocate3 = exe::Mit_PoolAllocator_36_128_Allocate();
    Object_3* appendTriangle2{};
    if (allocate3 == 0) {
        appendTriangle2 = nullptr;
    }
    else {
        appendTriangle2 = exe::DYN_ConvexHull_AppendTriangle(dyn_8, dyn_0, arg1, allocate3);
    }
    appendTriangle2->field_C = object->field_10;
    appendTriangle2->field_10 = value2;
    appendTriangle2->field_14 = global_109EA04;
    *exe::DYN_ConvexHull_FindNeighborSlot(g_109EA00.get()[object->field_10], dyn_8, dyn_0) = value;
    const s32 allocate4 = exe::Mit_PoolAllocator_36_128_Allocate();
    Object_3* appendTriangle3{};
    if (allocate4 == 0) {
        appendTriangle3 = nullptr;
    }
    else {
        appendTriangle3 = exe::DYN_ConvexHull_AppendTriangle(dyn_0, dyn_4, arg1, allocate4);
    }
    appendTriangle3->field_C = object->field_14;
    appendTriangle3->field_10 = global_109EA04;
    appendTriangle3->field_14 = value;
    *exe::DYN_ConvexHull_FindNeighborSlot(g_109EA00.get()[object->field_14], dyn_0, dyn_4) = value2;
    auto* object2 = g_109EA00.get()[appendTriangle->field_C].get();
    if (object2->field_0 == arg1 || object2->field_4 == arg1 || object2->field_8 == arg1) {
        exe::DYN_ConvexHull_SpliceBackToBack(appendTriangle, object2);
        g_109EA00.get()[appendTriangle->field_18].address = 0;
        exe::Mit_PoolAllocator_36_128_Free(appendTriangle);
        if (object2) {
            g_109EA00.get()[object2->field_18].address = 0;
            exe::Mit_PoolAllocator_36_128_Free(object2);
        }
    }
    auto* object3 = g_109EA00.get()[appendTriangle2->field_C].get();
    if (object3->field_0 == arg1 || object3->field_4 == arg1 || object3->field_8 == arg1) {
        exe::DYN_ConvexHull_SpliceBackToBack(appendTriangle2, object3);
        g_109EA00.get()[appendTriangle2->field_18].address = 0;
        exe::Mit_PoolAllocator_36_128_Free(appendTriangle2);
        if (object3) {
            g_109EA00.get()[object3->field_18].address = 0;
            exe::Mit_PoolAllocator_36_128_Free(object3);
        }
    }
    auto* object4 = g_109EA00.get()[appendTriangle3->field_C].get();
    if (object4->field_0 == arg1 || object4->field_4 == arg1 || object4->field_8 == arg1) {
        exe::DYN_ConvexHull_SpliceBackToBack(appendTriangle3, object4);
        g_109EA00.get()[appendTriangle3->field_18].address = 0;
        exe::Mit_PoolAllocator_36_128_Free(appendTriangle3);
        if (object4) {
            g_109EA00.get()[object4->field_18].address = 0;
            exe::Mit_PoolAllocator_36_128_Free(object4);
        }
    }
    g_109EA00.get()[object->field_18].address = 0;
    exe::Mit_PoolAllocator_36_128_Free(object);
}

// C517D0
DYN* DYN_ConvexHull_OrthogonalVector(DYN* self, Vec3* to) {
    const float z = to->z;
    const float x = z * 0.0f;
    const float y = to->y;
    Vec3 place{};
    place.x = y - x;
    const float x2 = to->x;
    place.y = x - x2;
    const float x3 = x2 * 0.0f;
    const float x4 = 0.0f * y;
    place.z = x3 - x4;
    struct { Vec3 part; u8 rest[4]; } place2_{};
    Vec3& place2 = place2_.part;
    place2.x = x4 - z;
    place2.y = x - x3;
    place2.z = x2 - x4;
    const float x5 = place.x;
    const float y2 = place.y;
    const float z2 = place.z;
    const float y3 = place2.y;
    const float x6 = place2.x;
    const float z3 = place2.z;
    const float sqrtFloat = exe::Math_SqrtFloat(x5 * x5 + y2 * y2 + z2 * z2);
    Vec3* p{};
    if (sqrtFloat > exe::Math_SqrtFloat(x6 * x6 + y3 * y3 + z3 * z3)) {
        p = &place;
    }
    else {
        p = &place2;
    }
    exe::DYN_ConvexHull_NormalizeVector(p, self);
    return self;
}

// ---- functions whose arguments come in registers
void enter_C51480(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_ConvexHull_ExtrudeTriangle(incoming<Object_1*>(c.esi), incomingArgument<s32>(c, 0)); }); }
void enter_C517D0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_ConvexHull_OrthogonalVector(incoming<DYN*>(c.ecx), incoming<Vec3*>(c.eax)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::DYN_ConvexHull_ExtrudeTriangle_00C51480), "auto_ships", "DYN_ConvexHull_ExtrudeTriangle", enter_C51480},
    {s32(game::exe::fn::ships::DYN_ConvexHull_OrthogonalVector_00C517D0), "auto_ships", "DYN_ConvexHull_OrthogonalVector", enter_C517D0},
};
const bool installed = install(rows);
}  // namespace
}
