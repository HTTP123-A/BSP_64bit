// xscene7b23c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene7b23c0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene7b23c0e {
namespace {
// 7B23C0
Object_1* function_7B23C0(Object_1* self, Object_2* object) {
    const u32 value_4 = object->field_4;
    u32 value{};
    if (value_4 == 0u) {
        value = 0u;
    }
    else {
        const u32 value2 = (object->field_8 - s32(value_4)) / 12;
        value = value2;
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (value == 0u) return self;
    if (value > 0x15555555u) exe::function_41F870();
    const s32 allocate2 = exe::STL_Vector12_Allocate(value);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(value * 12);
    const s32 value_8 = object->field_8;
    ::game::checked::checkIteratorRange(object->field_4, value_8);
    const u32 value_42 = object->field_4;
    ::game::checked::checkIteratorRange(value_42, object->field_8);
    const s32 value3 = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::function_7B1560(value_42, value_8, self->field_4, self, value3, value3);
    return self;
}

// 7B2850
void Point3PtrArray_InsertAt(Point3PtrArray* self, s32 arg1, Vec3* to) {
    auto* result = callVirtual<Vec3*>(self, 8 /* AllocPoint */);
    auto* object = &self->field_4;
    result->x = to->x;
    Object_5 local{};
    local.field_0.address = addressOf(result);
    result->y = to->y;
    result->z = to->z;
    const s32 value_4 = object->field_4;
    ::game::checked::checkIteratorRange(value_4, at<u32>(object, 8));
    local.field_8 = value_4;
    const s32 value = s32(u32(value_4) + u32(arg1) * 4);
    ::game::checked::checkIteratorPoint(object, value);
    exe::function_7B26F0(object, &local.field_4, object, value, &local);
}

// 7B28C0
PathComponent* PathComponent_Construct(PathComponent* self, s32 arg1) {
    self->entity14 = 0;
    self->knotsDirty18 = 0;
    self->cachedLength1c = 0;
    self->vtable00 = kText_x;
    self->extra20 = arg1;
    self->field_1C = 0.0f;
    self->field_18 = 1;
    self->field_20 = 0;
    return self;
}

// 7B2B10
MSVC* function_7B2B10(OwnedPointsPathSource* self) {
    return &self->field_8;
}

// 7B2B20
Vec3* function_7B2B20(OwnedPointsPathSource* self, Vec3* to, s32 arg2) {
    ::game::checked::checkIndex<12>(advance(self, 8), arg2);
    auto* child_C2 = self->field_C.get();
    auto* p = as<Vec3>(advance(child_C2, s32(u32(arg2) * 12)));
    to->x = p->x;
    to->y = p->y;
    to->z = p->z;
    return to;
}

// 7B2B90
// to polish: 2 places without a name
Vec3* Point3Vector_LastPoint(OwnedPointsPathSource* self, Vec3* to) {
    auto* child_C = self->field_C.get();
    if (child_C) {
        Object_9* object = pointer<Object_9>((self->field_10 - s32(addressOf(child_C))) / 12);
        child_C = object;
    }
    void* p = as<void>(advance(child_C, -1));
    ::game::checked::checkIndex<12>(advance(self, 8), addressOf(p));
    auto* child_C3 = self->field_C.get();
    auto* p2 = as<Vec3>(advance(child_C3, s32(u32(addressOf(p)) * 12)));
    to->x = p2->x;
    to->y = p2->y;
    to->z = p2->z;
    return to;
}

// 7B2C00
Object_9* OwnedPointsPathSource_Save(OwnedPointsPathSource* self, Object_10* archive) {
    callVirtual(archive, 3, {0, kText_type, 0, kText_simple});
    s32 value = 0;
    s32 value2 = 0;
    Vec3 place{};
    for (;;) {
        auto* child_C = self->field_C.get();
        if (child_C) {
            Object_9* object = pointer<Object_9>((self->field_10 - s32(addressOf(child_C))) / 12);
            child_C = object;
        }
        if (value >= s32(addressOf(child_C))) return child_C;
        ::game::checked::checkIndex<12>(advance(self, 8), value);
        auto* child_C3 = self->field_C.get();
        auto* p = as<Vec3>(advance(child_C3, value2));
        place.x = at<float>(child_C3, value2);
        place.y = p->y;
        place.z = p->z;
        callVirtual(archive, 3, {1, value, 5, &place});
        ++value;
        value2 += 12;
    }
}

// 7B2D30
OwnedPointsPathSource* function_7B2D30(OwnedPointsPathSource* self, u32 arg1) {
    auto* child_C = self->field_C.get();
    if (child_C) exe::free(child_C);
    self->field_C.address = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->vtable00 = kTable_OwnedPointsPathSource;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7B2D80
OwnedPointsPathSource* OwnedPointsPathSource_ConstructEmpty(OwnedPointsPathSource* self) {
    self->vtable00 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->vtable00 = kTable_OwnedPointsPathSource_;
    self->field_C.address = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    return self;
}

// 7B2DD0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_7B2DD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esp -= 0xCu;
    push(c, ebx);
    push(c, esi);
    esi = memory<u32>(esp + 0x18);
    push(c, edi);
    ebx = ecx;
    edi = 0;
    edi = edi;
at7B2DE0:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edi;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x14);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::scene::OwnedPointsPathSource_Load + 0x27);
    if (u8(eax) == 0) goto at7B2E36;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 5;
    ecx = esp + 0x14;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edi;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::scene::OwnedPointsPathSource_Load + 0x54);
    ecx = esp + 0xC;
    push(c, ecx);
    ecx = ebx + 8;
    enter(c, esp, game::exe::fn::effect::appendMuzzle, game::exe::fn::scene::OwnedPointsPathSource_Load + 0x61);  // MSVC_Vector12_PushBack
    edi += 1;
    goto at7B2DE0;
at7B2E36:
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp += 0xCu;
    c.esp = esp + 8; return;
}


// 7B34F0
void ScenePath_LoadSourceHolder(Path* self, Object_13* object) {
    if (object) {
        const s32 value_4 = object->field_4;
        struct { Object_15 part; u8 rest[124]; } local2_{};
        Object_15& local2 = local2_.part;
        if (value_4 == 1) {
            auto* find = exe::ScenePropertyBag_Find(object->field_8, kText_Group);
            if (!find) {
                self->next = 0.0f;
            }
            else {
                self->next = find->field_C.field_0;
            }
            auto* find2 = exe::ScenePropertyBag_Find(object->field_8, kText_PathPoints);
            const float x_0 = find2->field_C.field_0;
            exe::FormatString128(&local2.field_20, kText_Point_002i, exe::function_415870(self));
            auto* find3 = exe::ScenePropertyBag_Find(x_0, &local2.field_20);
            if (find3) {
                while (find3->field_4 == 6) {
                    auto* find4 = exe::ScenePropertyBag_Find(find3->field_C.field_0, kText_Pos);
                    auto* object2 = &find4->field_C;
                    local2.field_0 = find4->field_C.field_0;
                    local2.field_4 = object2->field_4;
                    local2.field_8 = object2->field_8;
                    callVirtual(self, 2, {&local2});
                    exe::FormatString128(&local2.field_20, kText_Point_002i, exe::function_415870(self));
                    find3 = exe::ScenePropertyBag_Find(x_0, &local2.field_20);
                    if (!find3) break;
                }
            }
        }
        else if (value_4 == 2) {
            const float x_8 = object->field_8;
            u32 value = 0u;
            s32 value2 = 0;
            for (;;) {
                const s32 value_114 = pointer<ScenePropertyBag>(bitsOf(x_8))->field_114;
                if (value_114 == 0) break;
                const u32 value3 = (pointer<ScenePropertyBag>(bitsOf(x_8))->field_118 - value_114) / 12;
                if (value >= value3) break;
                ::game::checked::checkIndex<12>(pointer<void>(bitsOf(x_8) + 0x110), value);
                callVirtual(self, 2, {s32(u32(pointer<ScenePropertyBag>(bitsOf(x_8))->field_114) + u32(value2))});
                ++value;
                value2 += 12;
            }
        }
        else if (value_4 == 3) {
            OnGameStack<Object_14, 20> local_;
            Object_14& local = *local_.get();
            exe::SEntity_GetSavedEntityLuaData(self->sEntity_14, &local);
            exe::LuaReader_Construct_placed(&local2.field_C, &local);
            exe::LuaReader_EnterKey(&local2.field_C, 0, kText_pathBaseEntity);
            callVirtual(self, 6 /* LoadFromArchive */, {&local2.field_C});
            exe::LuaReader_LeaveKeyThunk(&local2.field_C);
            exe::LuaReader_DestroyStackInstance(&local2.field_C);
        }
    }
    if (self->place == 0) exe::CameraPath_DeriveKnots(self);
}

// 7B38D0
void ScenePathEntity_LoadHolderProperties(ScenePathEntity* self) {
    exe::Entity_InheritRaceAndActivateThunk(self);
    auto* child_C0 = self->field_C0.get();
    if (child_C0 && child_C0->field_4 == 1) {
        auto* find = exe::ScenePropertyBag_Find(child_C0->field_8, kText_Party);
        self->field_54 = find->field_C.field_0;
    }
    exe::ScenePath_LoadSourceHolder(&self->field_1E4, self->field_C0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_7B23C0), "auto_scene", "function_7B23C0", GAME_MEMBER(function_7B23C0)},
    {EXE_ROW(fn::other::BSP_Point3PtrArray_InsertAt), "auto_scene", "Point3PtrArray_InsertAt", GAME_MEMBER(Point3PtrArray_InsertAt)},
    {EXE_ROW(fn::other::BSP_PathComponent_Construct), "auto_scene", "PathComponent_Construct", GAME_MEMBER(PathComponent_Construct)},
    {EXE_ROW(fn::scene::function_7B2B10), "auto_scene", "function_7B2B10", GAME_MEMBER(function_7B2B10)},
    {EXE_ROW(fn::scene::function_7B2B20), "auto_scene", "function_7B2B20", GAME_MEMBER(function_7B2B20)},
    {EXE_ROW(fn::scene::Point3Vector_LastPoint), "auto_scene", "Point3Vector_LastPoint", GAME_MEMBER(Point3Vector_LastPoint)},
    {EXE_ROW(fn::scene::OwnedPointsPathSource_Save), "auto_scene", "OwnedPointsPathSource_Save", GAME_MEMBER(OwnedPointsPathSource_Save)},
    {EXE_ROW(fn::scene::function_7B2D30), "auto_scene", "function_7B2D30", GAME_MEMBER(function_7B2D30)},
    {EXE_ROW(fn::other::BSP_OwnedPointsPathSource_ConstructEmpty), "auto_scene", "OwnedPointsPathSource_ConstructEmpty", GAME_MEMBER(OwnedPointsPathSource_ConstructEmpty)},
    {EXE_ROW(fn::scene::OwnedPointsPathSource_Load), "auto_scene", "OwnedPointsPathSource_Load", enter_7B2DD0},
    {EXE_ROW(fn::other::BSP_ScenePath_LoadSourceHolder), "auto_scene", "ScenePath_LoadSourceHolder", GAME_MEMBER(ScenePath_LoadSourceHolder)},
    {EXE_ROW(fn::scene::ScenePathEntity_LoadHolderProperties), "auto_scene", "ScenePathEntity_LoadHolderProperties", GAME_MEMBER(ScenePathEntity_LoadHolderProperties)},
};
extern "C" const x32::Fn k3a_007B23C0 = GAME_MEMBER(function_7B23C0); extern "C" void k3_007B23C0(x32::Cpu& c) { k3a_007B23C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B2850 = GAME_MEMBER(Point3PtrArray_InsertAt); extern "C" void k3_007B2850(x32::Cpu& c) { k3a_007B2850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B34F0 = GAME_MEMBER(ScenePath_LoadSourceHolder); extern "C" void k3_007B34F0(x32::Cpu& c) { k3a_007B34F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B28C0 = GAME_MEMBER(PathComponent_Construct); extern "C" void k3_007B28C0(x32::Cpu& c) { k3a_007B28C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B2D80 = GAME_MEMBER(OwnedPointsPathSource_ConstructEmpty); extern "C" void k3_007B2D80(x32::Cpu& c) { k3a_007B2D80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
