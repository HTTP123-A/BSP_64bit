// xphysics401c20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysics401c20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xphysics401c20e {
namespace {
// 401C20
Object_3* Vec3d_CrossReversed(Vec3d* self, Object_2* a, Object_3* b) {
    const double value = self->z * a->field_8 - a->field_10 * self->y;
    b->field_0 = value;
    const double value2 = a->field_10 * self->x - self->z * a->field_0;
    b->field_8 = value2;
    const double value3 = self->y * a->field_0 - self->x * a->field_8;
    b->field_10 = value3;
    return b;
}

// 401CB0
Object_5* Vec3d_SubtractReversed(Vec3d* self, Object_4* a, Object_5* b) {
    b->field_0 = a->field_0 - self->x;
    b->field_8 = a->field_8 - self->y;
    b->field_10 = a->field_10 - self->z;
    return b;
}

// 401CD0
// to be polished: plain form, because: an undefined value
void enter_401CD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    fpu.push(memory<double>(eax));
    fpu.push(memory<double>(entry + 4));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<double>(eax) = fpu.pop();
    fpu.push(memory<double>(eax + 8));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<double>(eax + 8) = fpu.pop();
    fpu[0] = fpu.mul(fpu[0], memory<double>(eax + 0x10));
    memory<double>(eax + 0x10) = fpu.pop();
    c.esp = entry + 0xC; return;
}

// 403C40
void Dyn_SAPRadixBroadPhaseManager_vslot2(u32) {

}

// 403CC0
void Dyn_CollisionSystem_IntersectTask2_vslot0(IntersectTask2_CollisionSystem_Dyn* self) {
    exe::Dyn_CollisionSystem_IntersectPairRange(self->field_C, self->field_10);
}

// 404540
void Dyn_TerrainShape_vslot2(u32, u32, u32) {

}

// 4071B0
s32 DYN_TaskManager_Delete(s32 extra) {
    exe::DYN_TaskManager_Destroy(extra);
    exe::free(extra);
    return extra;
}

// 407210
// to polish: 2 places without a name
void DYN_WorldBuckets_Destroy(Object_7* object) {
    if (object->field_4) {
        const s32 value = 0;
        for (u32 i = 0u; i < object->field_8; ++i) {
            const s32 value2 = at<s32>(object->field_4, s32(i) * 12);
            if (value2 != 0) exe::free_BF6989(value2);
        }
        exe::free_BF6989(object->field_4);
    }
}

// 407C70
s32 Mit_PoolAllocator_532_128_Construct() {
    auto* object_9 = g_E188B4.get();
    g_109ECF4.address = 0;
    g_109ECF8.address = addressOf(object_9);
    if (object_9) object_9->field_4.address = addressOf(pointer<Object_10>(game::exe::var::data::data_109ECF0));
    g_E188B4.address = addressOf(pointer<Object_9>(game::exe::var::data::data_109ECF0));
    g_109ECF0 = kText__0;
    call(imported(kImport_InitializeCriticalSection), 0, {game::exe::var::data::data_109ECFC});
    g_109ED14 = 0;
    g_109ED18.address = 0;
    g_109ED1C = 0;
    g_109ED24 = -1;
    g_109ED20 = 32;
    auto* new_ = exe::operator_new(128);
    auto* p = new_;
    for (u32 i = 0u; i < u32(g_109ED1C); ++i) {
        if (p) p[i].address = g_109ED18.get()[i].address;
    }
    auto* global_109ED18 = g_109ED18.get();
    if (global_109ED18) exe::free_BF6989(global_109ED18);
    g_109ED18.address = addressOf(new_);
    return s32(game::exe::var::data::data_109ECF0);
}

// 407D70
Object_10* Mit_PoolAllocator_532_128_DestroyGlobal() {
    g_109ECF0 = kText__0;
    for (u32 i = 0u; i < u32(g_109ED1C); ++i) exe::free(g_109ED18.get()[i]);
    auto* global_109ED18 = g_109ED18.get();
    if (global_109ED18) exe::free_BF6989(global_109ED18);
    if (g_109ED14 > 0) {
        const s32 global_CE2210 = g_CE2210;
        do {
            --g_109ED14;
            call(u32(global_CE2210), 0, {game::exe::var::data::data_109ECFC});
        } while (g_109ED14 > 0);
    }
    call(imported(kImport_DeleteCriticalSection), 0, {game::exe::var::data::data_109ECFC});
    auto* object_10 = g_109ECF4.get();
    g_109ECF0 = kTable_allocator_list_elem_Mit;
    Object_9* object_9{};
    if (!object_10) {
        object_9 = g_109ECF8.get();
        g_E188B4.address = addressOf(object_9);
    }
    else {
        object_10->field_8.address = g_109ECF8.address;
        object_9 = g_109ECF8.get();
        object_10 = g_109ECF4.get();
    }
    if (object_9) object_9->field_4.address = addressOf(object_10);
    return object_10;
}

// ---- functions whose arguments come in registers
void enter_401C20(Cpu& c) { enterPrivate(c, 0, [&] { return Vec3d_CrossReversed(incoming<Vec3d*>(c.ecx), incoming<Object_2*>(c.edx), incoming<Object_3*>(c.eax)); }); }
void enter_401CB0(Cpu& c) { enterPrivate(c, 0, [&] { return Vec3d_SubtractReversed(incoming<Vec3d*>(c.ecx), incoming<Object_4*>(c.edx), incoming<Object_5*>(c.eax)); }); }
void enter_4071B0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_TaskManager_Delete(incoming<s32>(c.esi)); }); }
void enter_407210(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_WorldBuckets_Destroy(incoming<Object_7*>(c.esi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_Vec3d_CrossReversed), "auto_physics", "Vec3d_CrossReversed", enter_401C20},
    {s32(game::exe::fn::other::BSP_Vec3d_SubtractReversed), "auto_physics", "Vec3d_SubtractReversed", enter_401CB0},
    {s32(game::exe::fn::other::BSP_Vec3d_ScaleInPlace), "auto_physics", "Vec3d_ScaleInPlace", enter_401CD0},
    {EXE_ROW(fn::physics::Dyn_SAPRadixBroadPhaseManager_vslot2), "auto_physics", "Dyn_SAPRadixBroadPhaseManager_vslot2", GAME_STDCALL(Dyn_SAPRadixBroadPhaseManager_vslot2)},
    {EXE_ROW(fn::physics::Dyn_CollisionSystem_IntersectTask2_vslot0), "auto_physics", "Dyn_CollisionSystem_IntersectTask2_vslot0", GAME_MEMBER(Dyn_CollisionSystem_IntersectTask2_vslot0)},
    {EXE_ROW(fn::physics::Dyn_TerrainShape_vslot2), "auto_physics", "Dyn_TerrainShape_vslot2", GAME_STDCALL(Dyn_TerrainShape_vslot2)},
    {s32(game::exe::fn::ai::DYN_TaskManager_Delete_004071B0), "auto_physics", "DYN_TaskManager_Delete", enter_4071B0},
    {s32(game::exe::fn::other::DYN_WorldBuckets_Destroy_00407210), "auto_physics", "DYN_WorldBuckets_Destroy", enter_407210},
    {EXE_ROW(fn::other::Mit_PoolAllocator_532_128_Construct_00407C70), "auto_physics", "Mit_PoolAllocator_532_128_Construct", GAME_STDCALL(Mit_PoolAllocator_532_128_Construct)},
    {EXE_ROW(fn::other::Mit_PoolAllocator_532_128_DestroyGlobal_00407D70), "auto_physics", "Mit_PoolAllocator_532_128_DestroyGlobal", GAME_STDCALL(Mit_PoolAllocator_532_128_DestroyGlobal)},
};
extern "C" const x32::Fn k3a_00407C70 = GAME_STDCALL(Mit_PoolAllocator_532_128_Construct); extern "C" void k3_00407C70(x32::Cpu& c) { k3a_00407C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00407D70 = GAME_STDCALL(Mit_PoolAllocator_532_128_DestroyGlobal); extern "C" void k3_00407D70(x32::Cpu& c) { k3a_00407D70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
