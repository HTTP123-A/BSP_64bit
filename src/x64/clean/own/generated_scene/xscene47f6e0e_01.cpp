// xscene47f6e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene47f6e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene47f6e0e {
namespace {
// 47F6E0
// to polish: 7 places without a name
void function_47F6E0(Object_1* object, Object_1* object2, Object_2* object3) {
    auto* object4 = as<Object_3>(advance(object, 20));
    while (object != object2) {
        object += 6;
        at<float>(object, -24) = object3->field_0;
        object4 += 6;
        at<float>(object4, -40) = object3->field_4;
        at<float>(object4, -36) = object3->field_8;
        at<float>(object4, -32) = object3->field_C;
        at<float>(object4, -28) = object3->field_10;
        at<float>(object4, -24) = object3->field_14;
    }
}

// 47FE80
// to polish: 12 places without a name
void function_47FE80(Object_4* object, Object_4* object2, Object_5* object3) {
    if (object != object2) {
        auto* object4 = as<Object_6>(advance(object3, 20));
        auto* object5 = as<Object_7>(advance(object2, 20));
        do {
            object5 += -6;
            at<float>(object3, -24) = at<float>(object2, -24);
            object2 += -6;
            object4 += -6;
            at<float>(object4, -16) = at<float>(object5, -16);
            object3 += -6;
            at<float>(object4, -12) = at<float>(object5, -12);
            at<float>(object4, -8) = at<float>(object5, -8);
            at<float>(object4, -4) = at<float>(object5, -4);
            object4->field_0 = object5->field_0;
        } while (object2 != object);
    }
}

// 480810
Vec3* Point3Array_SetAt(Point3PtrArray* self, s32 arg1, Vec3* to) {
    auto* result = exe::function_7AD030(self, arg1);
    result->x = to->x;
    result->y = to->y;
    result->z = to->z;
    return result;
}

// 480860
void Point3Array_SetAtDirty(Path* self, s32 arg1, Vec3* to) {
    self->place = 0;
    auto* result = exe::function_7AD030(self, arg1);
    result->x = to->x;
    result->y = to->y;
    result->z = to->z;
}

// 480890
void function_480890(Path* self, s32 arg1) {
    self->place = 0;
    exe::Point3PtrArray_AddPoint(self, arg1);
}

// 4808A0
void Point3PtrArray_InsertAtDirty(Path* self, s32 arg1, s32 arg2) {
    self->place = 0;
    exe::Point3PtrArray_InsertAt(self, arg1, arg2);
}

// 4808B0
void Point3PtrArray_EraseAtDirty(Path* self, s32 arg1) {
    self->place = 0;
    exe::Point3PtrArray_EraseAt(self, arg1);
}

// 4808F0
Object_10* ScenePathRecord_Create() {
    auto* allocate2 = as<Object_10>(allocate(32u));
    if (!allocate2) return nullptr;
    allocate2->field_0 = 0.0f;
    allocate2->field_4 = 0.0f;
    allocate2->field_8 = 0.0f;
    allocate2->field_C = 0.0f;
    allocate2->field_10 = 0.0f;
    allocate2->field_14 = 0.0f;
    allocate2->field_18 = 0.0f;
    allocate2->field_1C = 0.0f;
    return allocate2;
}

// 480960
s32 ScenePathSource_GetWord174(Path* self) {
    auto* child_14 = self->field_14.get();
    return (addressOf(child_14) & 0xFFFF0000u) | child_14->field_174;
}

// 4809F0
void TrafficWeights_Normalize(TrafficWeights* self) {
    float x{};
    if (exe::STL_Vector_Size(self) == 0) {
        x = 0.0f;
    }
    else {
        u32 value = 0u;
        x = 0.0f;
        for (;;) {
            const u32 value2 = value + 1;
            ::game::checked::checkIndex<4>(self, value);
            x = *advance(self->field_4, s32(value * 4)) + x;
            if (value2 >= u32(exe::STL_Vector_Size(self))) break;
            value = value2;
        }
    }
    if (exe::STL_Vector_Size(self) != 0) {
        u32 value3 = 0u;
        for (;;) {
            ::game::checked::checkIndex<4>(self, value3);
            auto* child_4 = self->field_4.get();
            const u32 value4 = value3 + 1;
            *advance(child_4, s32(value3 * 4)) /= x;
            if (value4 >= u32(exe::STL_Vector_Size(self))) break;
            value3 = value4;
        }
    }
}

// 480B70
Object_14* scene_runtime_detach(ListNode* self, Object_14* object) {
    if (!object) return object;
    self->field_18 = g_F876A4;
    return callVirtual<Object_14*>(object, 69, {0});
}

// 480BA0
void SceneEntity_OnDestroyedReleaseLinks(AnimEntity* self) {
    if (self->field_174) callVirtual(self->field_174.get(), 2, {self});
    auto* child_178 = self->field_178.get();
    if (child_178) {
        callVirtual(child_178, 1, {1});
        self->field_178.address = 0;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_47F6E0), "auto_scene", "function_47F6E0", GAME_CDECL(function_47F6E0)},
    {EXE_ROW(fn::scene::fn_47FE80), "auto_scene", "function_47FE80", GAME_CDECL(function_47FE80)},
    {EXE_ROW(fn::scene::Point3Array_SetAt), "auto_scene", "Point3Array_SetAt", GAME_MEMBER(Point3Array_SetAt)},
    {EXE_ROW(fn::other::BSP_Point3Array_SetAtDirty), "auto_scene", "Point3Array_SetAtDirty", GAME_MEMBER(Point3Array_SetAtDirty)},
    {EXE_ROW(fn::scene::fn_480890), "auto_scene", "function_480890", GAME_MEMBER(function_480890)},
    {EXE_ROW(fn::scene::Point3PtrArray_InsertAtDirty), "auto_scene", "Point3PtrArray_InsertAtDirty", GAME_MEMBER(Point3PtrArray_InsertAtDirty)},
    {EXE_ROW(fn::scene::Point3PtrArray_EraseAtDirty), "auto_scene", "Point3PtrArray_EraseAtDirty", GAME_MEMBER(Point3PtrArray_EraseAtDirty)},
    {EXE_ROW(fn::scene::ScenePathRecord_Create), "auto_scene", "ScenePathRecord_Create", GAME_STDCALL(ScenePathRecord_Create)},
    {EXE_ROW(fn::scene::ScenePathSource_GetWord174), "auto_scene", "ScenePathSource_GetWord174", GAME_MEMBER(ScenePathSource_GetWord174)},
    {EXE_ROW(fn::other::BSP_TrafficWeights_Normalize_004809f0), "auto_scene", "TrafficWeights_Normalize", GAME_MEMBER(TrafficWeights_Normalize)},
    {EXE_ROW(fn::scene::scene_runtime_detach), "auto_scene", "scene_runtime_detach", GAME_MEMBER(scene_runtime_detach)},
    {EXE_ROW(fn::scene::SceneEntity_OnDestroyedReleaseLinks), "auto_scene", "SceneEntity_OnDestroyedReleaseLinks", GAME_MEMBER(SceneEntity_OnDestroyedReleaseLinks)},
};
extern "C" const x32::Fn k3a_00480860 = GAME_MEMBER(Point3Array_SetAtDirty); extern "C" void k3_00480860(x32::Cpu& c) { k3a_00480860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00480890 = GAME_MEMBER(function_480890); extern "C" void k3_00480890(x32::Cpu& c) { k3a_00480890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004809F0 = GAME_MEMBER(TrafficWeights_Normalize); extern "C" void k3_004809F0(x32::Cpu& c) { k3a_004809F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047F6E0 = GAME_CDECL(function_47F6E0); extern "C" void k3_0047F6E0(x32::Cpu& c) { k3a_0047F6E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047FE80 = GAME_CDECL(function_47FE80); extern "C" void k3_0047FE80(x32::Cpu& c) { k3a_0047FE80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
