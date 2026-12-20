// xscene721ed0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene721ed0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene721ed0 {
namespace {
// 721ED0
s32 STL_Vector_Size6(Object_1* self) {
    const s32 value_4 = self->field_4;
    if (value_4 == 0) return value_4;
    const s32 value = (self->field_8 - value_4) / 6;
    return value;
}

// 723700
// to polish: 4 places without a name
s32 STL_CopyBackward6(Object_2* object, Object_2* object2, s32 arg3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 6;
    const s32 value2 = arg3 - value * 6;
    if (object != object2) {
        Object_3* object3 = pointer<Object_3>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -6);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -6);
            at<u16>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
    return value2;
}

// 724540
WeaponDirectorStateMessage* function_724540(WeaponDirectorStateMessage* self, u32 arg1) {
    self->field_0 = kTable_vtable_CFB978;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 724890
void STL_Fill6(Object_6* object, Object_6* object2, Object_7* object3) {
    for (; object != object2; object = advance(object, 6)) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
    }
}

// 724A20
void GeomMesh_DebugDrawWireframe(GeomMesh* self, void* to, Object_5* object) {
    auto* triangles = self->triangles.get();
    if (u32(addressOf(triangles)) > u32(self->field_30.address)) call(::game::exe::fn::crt::invalidParameter, 0);
    Vector3f vector3f{};
    Vector3f vector3f2{};
    Vector3f vector3f3{};
    u32 local[3]{};
    u32 local2[3]{};
    u32 local3[3]{};
    u32 local4[3]{};
    u32 local5[3]{};
    u32 local6[3]{};
    for (;;) {
        auto* child_30 = self->field_30.get();
        if (u32(self->triangles.address) > u32(addressOf(child_30))) call(::game::exe::fn::crt::invalidParameter, 0);
        const u32 owner = addressOf(self) + 0x28;
        if (owner != owner) call(::game::exe::fn::crt::invalidParameter, 0); // cmp eax, eax
        if (triangles == child_30) return;
        if (addressOf(triangles) >= self->field_30.address) call(::game::exe::fn::crt::invalidParameter, 0);
        const s32 value = s16(triangles->field_0);
        const u32 positions = self->positions.address;
        if (!positions || u32(value) >= u32(s32(at<u32>(self, 0x20) - positions) / 12)) call(::game::exe::fn::crt::invalidParameter, 0);
        const s32 value2 = value * 3;
        auto* positions2 = self->positions.get();
        auto* p = as<Vec3>(advance(positions2, value2 * 4));
        vector3f3.field_0 = p->x;
        vector3f3.field_4 = p->y;
        vector3f3.field_8 = p->z;
        if (addressOf(triangles) >= self->field_30.address) call(::game::exe::fn::crt::invalidParameter, 0);
        const s32 value3 = s16(triangles->field_2);
        const u32 positions3 = self->positions.address;
        if (!positions3 || u32(value3) >= u32(s32(at<u32>(self, 0x20) - positions3) / 12)) call(::game::exe::fn::crt::invalidParameter, 0);
        auto* positions4 = self->positions.get();
        const s32 value4 = value3 * 3;
        auto* p2 = as<Vec3>(advance(positions4, value4 * 4));
        vector3f.field_0 = p2->x;
        vector3f.field_4 = p2->y;
        vector3f.field_8 = p2->z;
        if (addressOf(triangles) >= self->field_30.address) call(::game::exe::fn::crt::invalidParameter, 0);
        const u32 positions5 = self->positions.address;
        const s32 value5 = s16(triangles->field_4);
        if (!positions5 || u32(value5) >= u32(s32(at<u32>(self, 0x20) - positions5) / 12)) call(::game::exe::fn::crt::invalidParameter, 0);
        auto* positions6 = self->positions.get();
        const s32 value6 = value5 * 3;
        auto* p3 = as<Vec3>(advance(positions6, value6 * 4));
        const s32 value_0 = object->field_0;
        const s32 value_4 = object->field_4;
        vector3f2.field_0 = p3->x;
        vector3f2.field_4 = p3->y;
        const s32 value_8 = object->field_8;
        const s32 value_C = object->field_C;
        const s32 value_02 = object->field_0;
        const s32 value_42 = object->field_4;
        const s32 value_82 = object->field_8;
        const s32 value_C2 = object->field_C;
        vector3f2.field_8 = p3->z;
        auto* transformAffinePoint = exe::Vector3f_TransformAffinePoint(&vector3f, local, to);
        exe::DebugDraw_LineRgbaFloats(exe::Vector3f_TransformAffinePoint(&vector3f3, local2, to), transformAffinePoint, value_02, value_42, value_82, value_C2, value_0, value_4, value_8, value_C);
        const s32 value_03 = object->field_0;
        const s32 value_43 = object->field_4;
        const s32 value_83 = object->field_8;
        const s32 value_C3 = object->field_C;
        const s32 value_04 = object->field_0;
        const s32 value_44 = object->field_4;
        const s32 value_84 = object->field_8;
        const s32 value_C4 = object->field_C;
        auto* transformAffinePoint2 = exe::Vector3f_TransformAffinePoint(&vector3f2, local3, to);
        exe::DebugDraw_LineRgbaFloats(exe::Vector3f_TransformAffinePoint(&vector3f, local4, to), transformAffinePoint2, value_04, value_44, value_84, value_C4, value_03, value_43, value_83, value_C3);
        const s32 value_05 = object->field_0;
        const s32 value_45 = object->field_4;
        const s32 value_85 = object->field_8;
        const s32 value_C5 = object->field_C;
        const s32 value_06 = object->field_0;
        const s32 value_46 = object->field_4;
        const s32 value_86 = object->field_8;
        const s32 value_C6 = object->field_C;
        auto* transformAffinePoint3 = exe::Vector3f_TransformAffinePoint(&vector3f2, local5, to);
        exe::DebugDraw_LineRgbaFloats(exe::Vector3f_TransformAffinePoint(&vector3f3, local6, to), transformAffinePoint3, value_06, value_46, value_86, value_C6, value_05, value_45, value_85, value_C5);
        if (addressOf(triangles) >= self->field_30.address) call(::game::exe::fn::crt::invalidParameter, 0);
        triangles = advance(triangles, 6);
    }
}

// 725550
void GeomMeshComponent_DebugDraw(WeaponDirectorStateMessage* self) {
    auto* transform_4 = self->transform_4.get();
    if (!(transform_4->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_4);
    exe::GeomMesh_DebugDrawWireframe(self->geomMesh_8, &transform_4->world, &self->field_C);
}

// 725F00
void STL_Vector_InsertN6(Object_13* self, u32, s32 arg2, u32 arg3, Object_14* object) {
    const s32 value_4 = object->field_4;
    Object_15 local{};
    local.field_0 = object->field_0;
    const s32 value_42 = self->field_4;
    local.field_4 = u16(value_4);
    u32 value{};
    if (value_42 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_42) / 6;
        value = value2;
    }
    if (arg3 == 0u) return;
    s32 value3{};
    if (value_42 == 0) {
        value3 = 0;
    }
    else {
        const s32 value4 = (self->field_8 - value_42) / 6;
        value3 = value4;
    }
    if (u32(s32(maxItems(6)) - value3) < arg3) exe::function_725CC0();
    s32 value5{};
    if (value_42 == 0) {
        value5 = 0;
    }
    else {
        const s32 value6 = (self->field_8 - value_42) / 6;
        value5 = value6;
    }
    if (value >= u32(value5 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        const u32 value7 = (value_8 - arg2) / 6;
        if (value7 >= arg3) {
            const s32 value8 = arg3 * 6;
            const s32 value9 = value_8 - value8;
            self->field_8 = exe::function_725A10(self, value9, value_8, value_8);
            exe::function_725260(arg2, value9, value_8);
            exe::STL_Fill6(arg2, value8 + arg2, &local);
            return;
        }
        const s32 value10 = arg3 * 6;
        exe::function_725A10(self, arg2, value_8, value10 + arg2);
        const s32 value_82 = self->field_8;
        const s32 value11 = (value_82 - arg2) / 6;
        exe::function_725730(self, value_82, s32(arg3) - value11, &local);
        self->field_8 += value10;
        exe::STL_Fill6(arg2, self->field_8 - value10, &local);
        return;
    }
    const s32 value12 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(6)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
    s32 value13{};
    if (value_42 == 0) {
        value13 = 0;
    }
    else {
        const s32 value14 = (self->field_8 - value_42) / 6;
        value13 = value14;
    }
    if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::STL_Vector_Size6(self) + s32(arg3));
    }
    const s32 result = exe::function_722840(bad_alloc_std);
    const u32 value15 = arg3 & 0xFFFFFF00u;
    const s32 result2 = exe::function_725730(self, exe::STL_UninitCopy6(self->field_4, arg2, result, self, result, value15), arg3, &local);
    exe::STL_UninitCopy6(arg2, self->field_8, result2, self, result, value15 & 0xFFFFFF00u);
    const s32 value_43 = self->field_4;
    s32 value16{};
    if (value_43 == 0) {
        value16 = 0;
    }
    else {
        const s32 value17 = (self->field_8 - value_43) / 6;
        value16 = value17;
    }
    const s32 value18 = s32(arg3) + value16;
    if (value_43 != 0) exe::free(value_43);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 6;
    self->field_8 = result + value18 * 6;
    self->field_4 = result;
}

// 726760
void STL_Copy_GeomMeshElements(Object_17* object, Object_17* object2, Object_18* object3) {
    const s32 value = addressOf(advance(object3, 16));
    for (; object != object2; ++object) {
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
        object->field_C = object3->field_C;
        exe::STL_Vector_Assign_Words(&object->field_10, value);
        object->field_20 = object3->field_20;
        object->field_24 = object3->field_24;
        object->field_28 = object3->field_28;
    }
}

// 726830
// to polish: 2 places without a name
Object_20* STL_CopyBackward_GeomMeshElements(Object_19* object, Object_19* object2, Object_20* object3) {
    if (object != object2) {
        for (;;) {
            auto* object4 = advance(object2, -44);
            --object3;
            object3->field_4 = at<s32>(object2, -40);
            object3->field_8 = object4->field_8;
            object3->field_C = object4->field_C;
            exe::STL_Vector_Assign_Words(&object3->field_10, &object4->field_10);
            object3->field_20 = object4->field_20;
            object3->field_24 = object4->field_24;
            object3->field_28 = object4->field_28;
            if (object4 == object) break;
            object2 = object4;
        }
    }
    return object3;
}

// 726A20
s32 STL_CopyBackward_GeomMeshElements_Thunk(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackward_GeomMeshElements(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 44;
    return arg3 - value * 44;
}

// 726EB0
void STL_Vector_InsertN_GeomMeshElements(GeomMeshElement* self, u32, s32 arg2, u32 arg3, Object_22* object) {
    const s32 value_C = object->field_C;
    const s32 value_8 = object->field_8;
    GeomMeshElement geomMeshElement{};
    geomMeshElement.field_4 = object->field_4;
    geomMeshElement.field_8 = value_8;
    geomMeshElement.geomMeshElement_30.address = addressOf(self);
    geomMeshElement.vtable = kTable_GeomMeshElement;
    geomMeshElement.shape = value_C;
    exe::STL_VectorU16_CopyConstruct(&geomMeshElement.field_10, &object->field_10);
    const s32 value_24 = object->field_24;
    const s32 value_28 = object->field_28;
    geomMeshElement.lows = object->field_20;
    geomMeshElement.highs = value_24;
    geomMeshElement.field_28 = value_28;
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->shape - value_4) / 44;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 44;
            value3 = value4;
        }
        if (u32(s32(maxItems(44)) - value3) < arg3) exe::function_725C50();
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 44;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const s32 value_82 = self->field_8;
            const u32 value7 = (value_82 - arg2) / 44;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 44;
                const s32 value9 = value_82 - value8;
                self->field_8 = exe::function_726D50(self, value9, value_82, value_82);
                exe::function_726C20(arg2, value9, value_82);
                exe::STL_Copy_GeomMeshElements(arg2, value8 + arg2, &geomMeshElement);
            }
            else {
                const s32 value10 = arg3 * 44;
                exe::function_726D50(self, arg2, value_82, value10 + arg2);
                const s32 value_83 = self->field_8;
                const s32 value11 = (value_83 - arg2) / 44;
                exe::function_726C80(self, value_83, s32(arg3) - value11, &geomMeshElement);
                self->field_8 += value10;
                exe::STL_Copy_GeomMeshElements(arg2, self->field_8 - value10, &geomMeshElement);
            }
        }
        else {
            const s32 value12 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(44)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
            s32 value13{};
            if (value_4 == 0) {
                value13 = 0;
            }
            else {
                const s32 value14 = (self->field_8 - value_4) / 44;
                value13 = value14;
            }
            if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_637640(self) + s32(arg3));
            }
            const s32 result = exe::function_7227E0(bad_alloc_std);
            const s32 value_42 = self->field_4;
            geomMeshElement.field_2C = 0;
            const s32 result2 = exe::function_726C80(self, exe::STL_UninitCopy_GeomMeshElements(value_42, arg2, result, self, result, at<s32>(&geomMeshElement, 44)), arg3, &geomMeshElement);
            const s32 value_84 = self->field_8;
            geomMeshElement.field_2C = 0;
            exe::STL_UninitCopy_GeomMeshElements(arg2, value_84, result2, self, result2, at<s32>(&geomMeshElement, 44));
            const s32 value_43 = self->field_4;
            s32 value15{};
            if (value_43 == 0) {
                value15 = 0;
            }
            else {
                const s32 value16 = (self->field_8 - value_43) / 44;
                value15 = value16;
            }
            const s32 value17 = s32(arg3) + value15;
            if (value_43 != 0) {
                exe::STL_DestroyRange_GeomMeshElement(value_43, self->field_8);
                exe::free(self->field_4);
            }
            self->shape = s32(addressOf(bad_alloc_std)) * 44 + result;
            self->field_8 = value17 * 44 + result;
            self->field_4 = result;
        }
    }
    exe::GeomMeshElement_Destruct(&geomMeshElement);
}

// 728860
// to polish: 2 places without a name
void STL_CopyBackward20(Object_23* object, Object_23* object2, Object_24* object3) {
    if (object != object2) {
        for (;;) {
            auto* object4 = advance(object2, -20);
            --object3;
            object3->field_0 = at<s32>(object2, -20);
            object3->field_4 = object4->field_4;
            object3->field_8 = object4->field_8;
            object3->field_C = object4->field_C;
            object3->field_10 = object4->field_10;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 7289B0
bool gun_failure_slot101(u32, u32) {
    return false;
}

// 7289C0
bool gun_failure_slot102(u32, u32, u32) {
    return false;
}

// 7289D0
bool gun_failure_slot103(u32, u32) {
    return false;
}

// 728E10
void SessionMessage_GUN_SET_FIRE_MODE_Read(Gun* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->paletteModelsRemaining);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 2);
}

// 728EC0
void SessionMessage_R_T_GUN_SET_CONTFIRING_Write(Gun* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->paletteModelsRemaining);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_20);
}

// 728EF0
void SessionMessage_R_T_GUN_SET_CONTFIRING_Read(Gun* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->paletteModelsRemaining);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_20);
}

// 729050
SessionMessage104* SessionMessage104_ScalarDelete(SessionMessage104* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 729070
SessionMessage105* SessionMessage105_ScalarDelete(SessionMessage105* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 729510
GunShotDecision* function_729510(GunShotDecision* self, u32 arg1) {
    self->field_0 = kText_r;
    exe::HitRecord_Destroy(&self->field_4);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 72A910
s32 function_72A910(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackward20(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 - value * 20;
}

// 72ACC0
Gun* function_72ACC0(Gun* self, u32 arg1) {
    self->table = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 72ACE0
Gun* function_72ACE0(Gun* self, u32 arg1) {
    self->table = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 72AD00
SessionMessage* function_72AD00(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_Vector_Size6_00721ed0), "lanec_scene", "STL_Vector_Size6", GAME_MEMBER(STL_Vector_Size6)},
    {EXE_ROW(fn::scene::STL_CopyBackward6), "lanec_scene", "STL_CopyBackward6", GAME_CDECL(STL_CopyBackward6)},
    {EXE_ROW(fn::scene::function_724540), "lanec_scene", "function_724540", GAME_MEMBER(function_724540)},
    {EXE_ROW(fn::other::STL_Fill6_00724890), "lanec_scene", "STL_Fill6", GAME_CDECL(STL_Fill6)},
    {EXE_ROW(fn::render::BSP_GeomMesh_DebugDrawWireframe), "lanec_scene", "GeomMesh_DebugDrawWireframe", GAME_MEMBER(GeomMesh_DebugDrawWireframe)},
    {EXE_ROW(fn::scene::GeomMeshComponent_DebugDraw), "lanec_scene", "GeomMeshComponent_DebugDraw", GAME_MEMBER(GeomMeshComponent_DebugDraw)},
    {EXE_ROW(fn::other::STL_Vector_InsertN6_00725f00), "lanec_scene", "STL_Vector_InsertN6", GAME_MEMBER(STL_Vector_InsertN6)},
    {EXE_ROW(fn::models::STL_Copy_GeomMeshElements_00726760), "lanec_scene", "STL_Copy_GeomMeshElements", GAME_CDECL(STL_Copy_GeomMeshElements)},
    {EXE_ROW(fn::models::STL_CopyBackward_GeomMeshElements_00726830), "lanec_scene", "STL_CopyBackward_GeomMeshElements", GAME_CDECL(STL_CopyBackward_GeomMeshElements)},
    {EXE_ROW(fn::scene::STL_CopyBackward_GeomMeshElements_Thunk), "lanec_scene", "STL_CopyBackward_GeomMeshElements_Thunk", GAME_CDECL(STL_CopyBackward_GeomMeshElements_Thunk)},
    {EXE_ROW(fn::models::STL_Vector_InsertN_GeomMeshElements_00726eb0), "lanec_scene", "STL_Vector_InsertN_GeomMeshElements", GAME_MEMBER(STL_Vector_InsertN_GeomMeshElements)},
    {EXE_ROW(fn::other::STL_CopyBackward20_00728860), "lanec_scene", "STL_CopyBackward20", GAME_CDECL(STL_CopyBackward20)},
    {EXE_ROW(fn::scene::gun_failure_slot101), "lanec_scene", "gun_failure_slot101", GAME_STDCALL(gun_failure_slot101)},
    {EXE_ROW(fn::scene::gun_failure_slot102), "lanec_scene", "gun_failure_slot102", GAME_STDCALL(gun_failure_slot102)},
    {EXE_ROW(fn::scene::gun_failure_slot103), "lanec_scene", "gun_failure_slot103", GAME_STDCALL(gun_failure_slot103)},
    {EXE_ROW(fn::scene::SessionMessage_GUN_SET_FIRE_MODE_Read), "lanec_scene", "SessionMessage_GUN_SET_FIRE_MODE_Read", GAME_MEMBER(SessionMessage_GUN_SET_FIRE_MODE_Read)},
    {EXE_ROW(fn::scene::SessionMessage_R_T_GUN_SET_CONTFIRING_Write), "lanec_scene", "SessionMessage_R_T_GUN_SET_CONTFIRING_Write", GAME_MEMBER(SessionMessage_R_T_GUN_SET_CONTFIRING_Write)},
    {EXE_ROW(fn::scene::SessionMessage_R_T_GUN_SET_CONTFIRING_Read), "lanec_scene", "SessionMessage_R_T_GUN_SET_CONTFIRING_Read", GAME_MEMBER(SessionMessage_R_T_GUN_SET_CONTFIRING_Read)},
    {EXE_ROW(fn::scene::SessionMessage104_ScalarDelete), "lanec_scene", "SessionMessage104_ScalarDelete", GAME_MEMBER(SessionMessage104_ScalarDelete)},
    {EXE_ROW(fn::scene::SessionMessage105_ScalarDelete), "lanec_scene", "SessionMessage105_ScalarDelete", GAME_MEMBER(SessionMessage105_ScalarDelete)},
    {EXE_ROW(fn::scene::function_729510), "lanec_scene", "function_729510", GAME_MEMBER(function_729510)},
    {EXE_ROW(fn::scene::function_72A910), "lanec_scene", "function_72A910", GAME_CDECL(function_72A910)},
    {EXE_ROW(fn::scene::function_72ACC0), "lanec_scene", "function_72ACC0", GAME_MEMBER(function_72ACC0)},
    {EXE_ROW(fn::scene::function_72ACE0), "lanec_scene", "function_72ACE0", GAME_MEMBER(function_72ACE0)},
    {EXE_ROW(fn::scene::function_72AD00), "lanec_scene", "function_72AD00", GAME_MEMBER(function_72AD00)},
};
extern "C" const x32::Fn k3a_00726EB0 = GAME_MEMBER(STL_Vector_InsertN_GeomMeshElements); extern "C" void k3_00726EB0(x32::Cpu& c) { k3a_00726EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00721ED0 = GAME_MEMBER(STL_Vector_Size6); extern "C" void k3_00721ED0(x32::Cpu& c) { k3a_00721ED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00724890 = GAME_CDECL(STL_Fill6); extern "C" void k3_00724890(x32::Cpu& c) { k3a_00724890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00724A20 = GAME_MEMBER(GeomMesh_DebugDrawWireframe); extern "C" void k3_00724A20(x32::Cpu& c) { k3a_00724A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00725F00 = GAME_MEMBER(STL_Vector_InsertN6); extern "C" void k3_00725F00(x32::Cpu& c) { k3a_00725F00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00726760 = GAME_CDECL(STL_Copy_GeomMeshElements); extern "C" void k3_00726760(x32::Cpu& c) { k3a_00726760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00726830 = GAME_CDECL(STL_CopyBackward_GeomMeshElements); extern "C" void k3_00726830(x32::Cpu& c) { k3a_00726830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00728860 = GAME_CDECL(STL_CopyBackward20); extern "C" void k3_00728860(x32::Cpu& c) { k3a_00728860(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
