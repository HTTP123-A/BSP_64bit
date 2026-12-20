// xscene71fc20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene71fc20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene71fc20e {
namespace {
// 71FC20
Vec3Vector* function_71FC20(DirectorPathObject* self) {
    return &self->field_40;
}

// 71FC40
bool DirectorPathObject_IsAttached(DirectorPathObject* self) {
    auto* child_4 = self->cursor18.field_4.get();
    if (!child_4) return self == pointer<DirectorPathObject>(u32(-64));
    return callVirtual<Vec3Vector*>(child_4, 9) == &self->field_40;
}

// 71FC70
void DirectorPathObject_Destruct(DirectorPathObject* self) {
    const s32 value_44 = self->field_44;
    if (value_44 != 0) exe::free(value_44);
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    self->cursor18.field_0 = kTable_RefHolderDB04;
    auto* child_4 = self->cursor18.field_4.get();
    if (child_4) {
        letGo(child_4);
        self->cursor18.field_4.address = 0;
    }
    self->table = kTable_CG;
}

// 71FD10
void DirectorPathObject_CopyFrom(DirectorPathObject* self, DirectorPathObject* directorPathObject) {
    EntityPathSource entityPathSource{};
    entityPathSource.directorPathObject_0.address = addressOf(directorPathObject);
    auto* directorPathObject_0 = entityPathSource.directorPathObject_0.get();
    if (directorPathObject_0 != self) {
        self->startMode0c = directorPathObject_0->startMode0c;
        self->source14 = directorPathObject_0->source14;
        auto* pathSourceRef = &directorPathObject_0->cursor18;
        auto* pathSourceRef2 = &self->cursor18;
        exe::PathSourceRef_CopyFrom(pathSourceRef2, pathSourceRef);
        auto* vec3Vector = &self->field_40;
        auto* vec3Vector2 = &directorPathObject_0->field_40;
        exe::Vec3Vector_Assign(vec3Vector, vec3Vector2);
        auto* child_4 = pathSourceRef->field_4.get();
        Vec3Vector* result{};
        if (!child_4) {
            result = nullptr;
        }
        else {
            result = callVirtual<Vec3Vector*>(child_4, 9);
        }
        if (result == vec3Vector2) {
            exe::RefPtr_Assign(pathSourceRef2, exe::EntityPathSource_CreateForSlot(&entityPathSource, vec3Vector));
            auto* directorPathObject_02 = entityPathSource.directorPathObject_0.get();
            if (directorPathObject_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&directorPathObject_02->followMode08}) == 0) {
                callVirtual(directorPathObject_02, 0);
            }
        }
    }
}

// 722840
s32 function_722840(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 6u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 6)));
}

// 723030
Vec3* GeomMeshElement_RootBoxCentre(GeomMeshElement* self, Vec3* to) {
    if (self->field_28 <= 0) {
        to->x = g_F87574;
        to->y = g_F87578;
        to->z = g_F8757C;
        return to;
    }
    auto* lows = self->lows.get();
    auto* highs = self->highs.get();
    const float x = highs->y + lows->y;
    const float x2 = highs->z + lows->z;
    to->x = (highs->x + lows->x) * 0.5f;
    to->y = x * 0.5f;
    to->z = 0.5f * x2;
    return to;
}

// 7240E0
void GeomMeshPart_BuildTreeNode(GeomMeshPart* self, s32 arg1, s32 arg2, s32 arg3) {
    u16* child_4{};
    s32 value{};
    float x{};
    Object_11* child_C{};
    float y{};
    s32 value2{};
    Vec3* p2{};
    float z{};
    Object_12* object2{};
    s32 value3{};
    Object_13* object3{};
    s32 value5{};
    Vec3* p{};
    s32 value6{};
    Object_12* object4{};
    Object_10* object{};
    Vec3* p3{};
    Object_12* object5{};
    float x2{};
    float y2{};
    s32 value7{};
    float z2{};
    for (;;) {
        float x3{};
        float x4{};
        float z3{};
        float y3{};
        float x5{};
        float x6{};
        if (arg3 <= 0) {
            x5 = -3.4028235e+38f;
            x3 = 3.4028235e+38f;
            y3 = -3.4028235e+38f;
            x4 = 3.4028235e+38f;
            x6 = 3.4028235e+38f;
            z3 = -3.4028235e+38f;
        }
        else {
            s32 value4 = arg2 * 16;
            x3 = 3.4028235e+38f;
            x4 = 3.4028235e+38f;
            x6 = 3.4028235e+38f;
            x5 = -3.4028235e+38f;
            y3 = -3.4028235e+38f;
            z3 = -3.4028235e+38f;
            s32 value8 = arg3;
            for (;;) {
                child_C = self->field_C.get();
                value5 = at<s32>(g_E19BD8, value4 + 12);
                object = &child_C->field_28;
                ::game::checked::checkIndex<6>(object, value5);
                child_4 = object->field_4.get();
                value = value5 * 3;
                value2 = s16(*advance(child_4, s32(u32(value) * 2u)));
                object2 = &self->field_C->field_18;
                object3 = as<Object_13>(advance(child_4, s32(u32(value) * 2u)));
                ::game::checked::checkIndex<12>(object2, value2);
                value3 = s16(object3->field_2);
                p = pointer<Vec3>(object2->field_4 + value2 * 12);
                object4 = &self->field_C->field_18;
                ::game::checked::checkIndex<12>(object4, value3);
                value6 = s16(object3->field_4);
                p3 = pointer<Vec3>(object4->field_4 + value3 * 12);
                object5 = &self->field_C->field_18;
                ::game::checked::checkIndex<12>(object5, value6);
                p2 = pointer<Vec3>(object5->field_4 + value6 * 12);
                x = p->x;
                if (x3 > x) x3 = x;
                y = p->y;
                if (x4 > y) x4 = y;
                z = p->z;
                if (x6 > z) x6 = z;
                if (!(x > x5)) x = x5;
                if (!(y > y3)) y = y3;
                if (!(z > z3)) z = z3;
                x2 = p3->x;
                if (x3 > x2) x3 = x2;
                y2 = p3->y;
                if (x4 > y2) x4 = y2;
                z2 = p3->z;
                if (x6 > z2) x6 = z2;
                if (!(x2 > x)) x2 = x;
                if (!(y2 > y)) y2 = y;
                if (!(z2 > z)) z2 = z;
                x5 = p2->x;
                if (x3 > x5) x3 = x5;
                y3 = p2->y;
                if (x4 > y3) x4 = y3;
                z3 = p2->z;
                if (x6 > z3) x6 = z3;
                if (!(x5 > x2)) x5 = x2;
                if (!(y3 > y2)) y3 = y2;
                if (!(z3 > z2)) z3 = z2;
                value4 += 16;
                value7 = value8 - 1;
                if (value8 == 1) break;
                value8 = value7;
            }
        }
        auto* nodeMin = self->nodeMin.get();
        const float x7 = x5 - x3;
        const s32 value9 = arg1 * 12;
        at<float>(nodeMin, value9) = x3;
        auto* p4 = as<Vec3>(&nodeMin->items_0[value9]);
        p4->y = x4;
        const float x8 = y3 - x4;
        p4->z = x6;
        Vec3* p5 = pointer<Vec3>(self->nodeMax + value9);
        const float x9 = z3 - x6;
        p5->x = x5;
        p5->y = y3;
        p5->z = z3;
        if (arg3 <= 20) return;
        s32 value10 = s32(x7);
        s32 value11{};
        if (x8 > float(value10)) {
            value10 = s32(x8);
            value11 = 1;
        }
        else {
            value11 = 0;
        }
        if (x9 > float(value10)) value11 = 2;
        exe::GeomMesh_RadixSortByAxis(value11, arg2, arg3);
        const s32 value12 = arg3 - (arg3 >> 31) >> 1;
        exe::GeomMeshPart_BuildTreeNode(self, arg1 * 2 + 1, arg2, value12);
        arg3 -= value12;
        arg2 += value12;
        arg1 = arg1 * 2 + 2;
    }
}

// 725620
void function_725620(Object_16* self) {
    const s32 value_8 = self->field_8;
    ::game::checked::checkIteratorRange(at<u32>(self, 4), value_8);
    const s32 value_4 = self->field_4;
    ::game::checked::checkIteratorRange(value_4, at<u32>(self, 8));
    if (value_4 == value_8) return;
    const s32 value = self->field_8 - value_8 >> 1;
    const s32 value2 = value * 2;
    const s32 value3 = value2 + value_4;
    if (value > 0) exe::memmove_s(value_4, value2, value_8, value2);
    self->field_8 = value3;
}

// 725730
s32 function_725730(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitFillN6(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 6;
}

// 725B40
void function_725B40(Object_17* self, u32 capacity) {
    if (capacity > 0x15555555u) exe::function_41F870();
    u32 value_4 = self->field_4;
    if (value_4 != 0u) {
        const u32 value = (self->field_C - s32(value_4)) / 12;
        value_4 = value;
    }
    if (value_4 >= capacity) return;
    const u32 allocate2 = exe::STL_Vector12_Allocate(capacity);
    const s32 value_8 = self->field_8;
    ::game::checked::checkIteratorRange(at<u32>(self, 4), value_8);
    const u32 value_42 = self->field_4;
    ::game::checked::checkIteratorRange(value_42, at<u32>(self, 8));
    exe::STL_Vector12_UninitializedCopy(value_42, value_8, allocate2, self, capacity, 0);
    const u32 value_43 = self->field_4;
    s32 value2{};
    if (value_43 == 0u) {
        value2 = 0;
    }
    else {
        const s32 value3 = (self->field_8 - s32(value_43)) / 12;
        value2 = value3;
    }
    if (value_43 != 0u) exe::free(value_43);
    self->field_C = allocate2 + capacity * 12;
    self->field_8 = s32(allocate2) + value2 * 12;
    self->field_4 = allocate2;
}

// 725C50
void function_725C50() {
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

// 725CC0
void function_725CC0() {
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

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_71FC20), "auto_scene", "function_71FC20", GAME_MEMBER(function_71FC20)},
    {EXE_ROW(fn::scene::DirectorPathObject_IsAttached), "auto_scene", "DirectorPathObject_IsAttached", GAME_MEMBER(DirectorPathObject_IsAttached)},
    {EXE_ROW(fn::scene::DirectorPathObject_Destruct), "auto_scene", "DirectorPathObject_Destruct", GAME_MEMBER(DirectorPathObject_Destruct)},
    {EXE_ROW(fn::scene::DirectorPathObject_CopyFrom), "auto_scene", "DirectorPathObject_CopyFrom", GAME_MEMBER(DirectorPathObject_CopyFrom)},
    {EXE_ROW(fn::scene::fn_722840), "auto_scene", "function_722840", GAME_MEMBER(function_722840)},
    {EXE_ROW(fn::models::BSP_GeomMeshElement_RootBoxCentre), "auto_scene", "GeomMeshElement_RootBoxCentre", GAME_MEMBER(GeomMeshElement_RootBoxCentre)},
    {EXE_ROW(fn::models::BSP_GeomMeshPart_BuildTreeNode), "auto_scene", "GeomMeshPart_BuildTreeNode", GAME_MEMBER(GeomMeshPart_BuildTreeNode)},
    {EXE_ROW(fn::scene::fn_725620), "auto_scene", "function_725620", GAME_MEMBER(function_725620)},
    {EXE_ROW(fn::scene::fn_725730), "auto_scene", "function_725730", GAME_MEMBER(function_725730)},
    {EXE_ROW(fn::scene::fn_725B40), "auto_scene", "function_725B40", GAME_MEMBER(function_725B40)},
    {EXE_ROW(fn::scene::fn_725C50), "auto_scene", "function_725C50", GAME_STDCALL(function_725C50)},
    {EXE_ROW(fn::scene::fn_725CC0), "auto_scene", "function_725CC0", GAME_STDCALL(function_725CC0)},
};
extern "C" const x32::Fn k3a_007240E0 = GAME_MEMBER(GeomMeshPart_BuildTreeNode); extern "C" void k3_007240E0(x32::Cpu& c) { k3a_007240E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00722840 = GAME_MEMBER(function_722840); extern "C" void k3_00722840(x32::Cpu& c) { k3a_00722840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00725620 = GAME_MEMBER(function_725620); extern "C" void k3_00725620(x32::Cpu& c) { k3a_00725620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00725730 = GAME_MEMBER(function_725730); extern "C" void k3_00725730(x32::Cpu& c) { k3a_00725730(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00725B40 = GAME_MEMBER(function_725B40); extern "C" void k3_00725B40(x32::Cpu& c) { k3a_00725B40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00725C50 = GAME_STDCALL(function_725C50); extern "C" void k3_00725C50(x32::Cpu& c) { k3a_00725C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00725CC0 = GAME_STDCALL(function_725CC0); extern "C" void k3_00725CC0(x32::Cpu& c) { k3a_00725CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00723030 = GAME_MEMBER(GeomMeshElement_RootBoxCentre); extern "C" void k3_00723030(x32::Cpu& c) { k3a_00723030(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
