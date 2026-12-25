// xscene98a500e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include <atomic>
#include "xscene98a500e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene98a500e {
namespace {
// memreview: the grid has 30 places for bodies wider than two cells (islands, runways) and no test: the 31st was written over their number. The ones behind
// them stand here; SpatialIndex_QuerySegment (98ADD0, the only reader of the 30) asks for them through x64_more_large_bodies. They are written while a mission is
// loaded or a body leaves; the job threads read: a place is filled before it counts, one that is emptied takes the last one's
constexpr s32 kLargeBodies = 30;
struct MoreLargeBodies {
    static constexpr u32 kPlaces = 1024;
    struct Place { std::atomic<u32> grid, node; } places[kPlaces];
    std::atomic<u32> count;
    bool add(u32 grid, u32 node) {
        const u32 n = count.load(std::memory_order_relaxed);
        if (n == kPlaces) return false;
        places[n].grid = grid; places[n].node = node;
        count.store(n + 1, std::memory_order_release);
        return true;
    }
    bool take(u32 grid, u32 node) {                                        // node 0: every one of that grid
        bool found = false;
        for (u32 i = count; i-- != 0;) {
            if (places[i].grid != grid || (node && places[i].node != node)) continue;
            const u32 last = count - 1;
            places[i].grid = places[last].grid.load(); places[i].node = places[last].node.load();
            count.store(last, std::memory_order_release);
            found = true;
        }
        return found;
    }
    u32 at(u32 grid, u32 k) const {
        for (u32 i = 0, n = count.load(std::memory_order_acquire); i < n; ++i) if (places[i].grid == grid && k-- == 0) return places[i].node;
        return 0;
    }
};
MoreLargeBodies more;
}  // namespace
extern "C" unsigned x64_more_large_bodies(unsigned grid, unsigned k) { return more.at(grid, k); }
extern "C" void x64_forget_large_bodies(unsigned grid) { more.take(grid, 0); }   // a new grid at this address (42D450)
namespace {
// 98A500
void SpatialIndex_DetachNode(SpatialIndex* self, SpatialNode* node) {
    if (node->field_158 != 0) {
        auto* spatialNode_108 = node->spatialNode_108.get();
        if (!spatialNode_108) {
            if (node->field_40 == 0) {
                if (!more.take(addressOf(self), addressOf(node))) exe::SpatialIndex_RemoveLooseNode(self, node);
            }
            else {
                exe::SpatialIndex_UnregisterNodeCells(self, node);
                auto* rootListHead = self->rootListHead.get();
                if (rootListHead == node) self->rootListHead.address = rootListHead->spatialNode_48.address;
                auto* spatialNode_44 = node->spatialNode_44.get();
                if (spatialNode_44) spatialNode_44->spatialNode_48.address = node->spatialNode_48.address;
                auto* spatialNode_48 = node->spatialNode_48.get();
                if (spatialNode_48) spatialNode_48->spatialNode_44.address = node->spatialNode_44.address;
            }
        }
        else {
            exe::SpatialNode_DetachFromParent(spatialNode_108, node);
        }
        node->field_158 = 0;
    }
}

// 98A920
void SpatialNode_SetLocalBounds(SpatialNode* self, Vec3* lo, Vec3* hi) {
    self->field_10C.x = lo->x;
    self->field_10C.y = lo->y;
    self->field_10C.z = lo->z;
    self->field_118.x = hi->x;
    self->field_118.y = hi->y;
    self->field_118.z = hi->z;
    const float x = self->field_118.x * 0.5f - self->field_10C.x * 0.5f;
    self->field_130 = x;
    const float x2 = self->field_118.y * 0.5f - self->field_10C.y * 0.5f;
    self->field_134 = x2;
    const float x3 = self->field_118.z * 0.5f - self->field_10C.z * 0.5f;
    self->field_138 = x3;
    const float x4 = self->field_118.x * 0.5f + self->field_10C.x * 0.5f;
    self->field_124 = x4;
    const float x5 = self->field_118.y * 0.5f + self->field_10C.y * 0.5f;
    self->field_128 = x5;
    const float x6 = 0.5f * self->field_118.z + self->field_10C.z * 0.5f;
    self->field_12C = x6;
}

// 98B130
u8 SpatialIndex_NearestUnitOnSegment(SpatialIndex* self, Vector3f* vector3f, Vec3* to, Object_6* object, Object_6* object2, HitRecord* hitRecord, s32 arg6) {
    Object_8 local{};
    local.field_0 = to->x;
    local.field_4 = to->y;
    local.field_8 = to->z;
    exe::Vector3f_MinMax(vector3f, to, &local.field_18, &local.field_C);
    SpatialIndex spatialIndex{};
    exe::SpatialIndex_CellOfPoint(&spatialIndex, &local.field_18);
    SpatialIndex spatialIndex2{};
    exe::SpatialIndex_CellOfPoint(&spatialIndex2, &local.field_C);
    s32 vtable = spatialIndex.vtable;
    if (vtable < 0) vtable = 0;
    if (spatialIndex.field_4 < 0) spatialIndex.field_4 = 0;
    const s32 vtable2 = spatialIndex2.vtable;
    const s32 value = vtable2 > 149 ? 149 : vtable2;
    if (spatialIndex2.field_4 > 149) spatialIndex2.field_4 = 149;
    if (vtable > value) return 0;
    s32 value_4 = spatialIndex.field_4;
    auto* object3 = as<Object_2>(advance(self, (vtable * 150 + value_4) * 4 + 132));
    s32 value2 = value - vtable + 1;
    u32 value3 = 0u;
    Object_10* child_0{};
    Object_6* child_8{};
    s32 value4{};
    float* p{};
    float* p2{};
    float x_0{};
    float x_28{};
    float x_2C{};
    for (;;) {
        const s32 value_42 = spatialIndex2.field_4;
        if (value_4 <= value_42) {
            s32 value5 = value_42 - value_4 + 1;
            auto* object4 = object3;
            for (;;) {
                child_0 = object4->field_0.get();
                while (child_0) {
                    child_8 = child_0->field_8.get();
                    if ((arg6 <= 0 || !child_8->field_4C || callVirtual<bool>(child_8->field_4C.get(), 23, {arg6})) && object != child_8 && object2 != child_8) {
                        p2 = &child_8->field_13C;
                        if (!(*p2 > local.field_C)) {
                            p = &child_8->field_148;
                            if (!(local.field_18 > child_8->field_148) && !(child_8->field_144 > local.field_14) && !(local.field_20 > child_8->field_150) && !(child_8->field_140 > local.field_10) && !(local.field_1C > child_8->field_14C) && exe::Geometry_SegmentBoxHit(&local.field_24, p2, p, vector3f, &local)) {
                                x_0 = local.field_24.field_0;
                                x_28 = local.field_28;
                                x_2C = local.field_2C;
                                local.field_0 = x_0;
                                local.field_4 = x_28;
                                local.field_8 = x_2C;
                                hitRecord->place = x_0;
                                hitRecord->ignoreFalloff = x_28;
                                hitRecord->armourSelector = x_2C;
                                value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
                                exe::HitRecord_SetEntity(hitRecord, child_8->field_4C);
                            }
                        }
                    }
                    child_0 = child_0->field_4.get();
                }
                object4 = advance(object4, 4);
                value4 = value5 - 1;
                if (value5 == 1) break;
                value5 = value4;
            }
            value_4 = spatialIndex.field_4;
        }
        object3 = advance(object3, 600);
        const s32 value6 = value2 - 1;
        if (value2 == 1) return u8(value3 >> 24);
        value2 = value6;
    }
}

// 98B530
void SpatialNode_MergeChildBounds(SpatialNode* self, SpatialNode* spatialNode) {
    Vector3f vector3f{};
    Vec3 place{};
    struct { Object_11 part; u8 rest[60]; } local_{};
    Object_11& local = local_.part;
    float x{};
    float z{};
    float x2{};
    float x3{};
    float y{};
    float z2{};
    float y2{};
    for (;;) {
        local.field_0 = spatialNode->field_10C.x;
        local.field_4 = spatialNode->field_10C.y;
        local.field_8 = spatialNode->field_10C.z;
        local.field_C = spatialNode->field_118.x;
        local.field_10 = spatialNode->field_118.y;
        auto* matrix = &spatialNode->field_50;
        local.field_14 = spatialNode->field_118.z;
        auto* matrix2 = &self->field_90;
        auto* p = &self->field_10C;
        s32 value = 0;
        do {
            vector3f.field_0 = at<float>(&local, s32(value & 1) * 12);
            vector3f.field_4 = at<float>(&local, s32((value >> 1) & 1) * 12 + 4);
            vector3f.field_8 = at<float>(&local, s32((value >> 2) & 1) * 12 + 8);
            exe::Matrix_Multiply4x4(matrix, &local.field_18, matrix2);
            exe::Vector3f_TransformAffinePoint(&vector3f, &place, &local.field_18);
            x = place.x;
            x2 = p->x;
            x3 = place.x;
            y2 = place.y;
            z = place.z;
            vector3f.field_0 = x3;
            vector3f.field_4 = y2;
            vector3f.field_8 = z;
            if (x2 > x) {
                p->x = x3;
            }
            else if (x > self->field_118.x) self->field_118.x = x3;
            y = place.y;
            if (self->field_10C.y > y) {
                self->field_10C.y = y2;
            }
            else if (y > self->field_118.y) self->field_118.y = y2;
            z2 = place.z;
            if (self->field_10C.z > z2) {
                self->field_10C.z = z;
            }
            else if (z2 > self->field_118.z) self->field_118.z = z;
            ++value;
        } while (value < 8);
        exe::SpatialNode_SetLocalBounds(self, p, &self->field_118);
        auto* spatialNode_108 = self->spatialNode_108.get();
        if (!spatialNode_108) return;
        spatialNode = self;
        self = spatialNode_108;
    }
}

// 98B920
void SpatialNode_AttachAsChild(SpatialNode* self, SpatialNode* spatialNode) {
    const s32 value_104 = self->field_104;
    if (self->field_100 == value_104) {
        const s32 value = value_104 * 2;
        self->field_104 = value;
        auto* new_ = exe::operator_new((highProductUnsigned(u32(value), 4u) != 0u ? -1 : 0) | value * 4);
        std::memcpy(new_, self->field_FC.get(), u32(self->field_100 * 4));
        exe::free(self->field_FC);
        self->field_FC.address = addressOf(new_);
    }
    self->field_FC.get()[self->field_100].address = addressOf(spatialNode);
    spatialNode->field_15C = self->field_100;
    ++self->field_100;
    spatialNode->spatialNode_108.address = addressOf(self);
    exe::SpatialNode_MergeChildBounds(self, spatialNode);
}

// 98BA10
void SpatialIndex_AttachNode(SpatialIndex* self, SpatialNode* spatialNode, SpatialNode* spatialNode2, u32, s32 arg4) {
    const s32 value = u8(arg4);
    auto* entityPose_4C = spatialNode->entityPose_4C.get();
    spatialNode->field_8 = u8(value);
    if (entityPose_4C->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4C, value);
    const s32 copy4x4X87 = exe::Matrix_Copy4x4X87(&spatialNode->field_50, &entityPose_4C->world);
    auto* entityPose_4C2 = spatialNode->entityPose_4C.get();
    if (entityPose_4C2->clearedOnRefresh == 0) {
        exe::EntityPose_RefreshWorld(entityPose_4C2, copy4x4X87);
        entityPose_4C2->clearedOnRefresh = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&entityPose_4C2->field_110, &entityPose_4C2->world);
    }
    exe::Matrix_Copy4x4X87(&spatialNode->field_90, &entityPose_4C2->field_110);
    if (spatialNode2) {
        exe::SpatialNode_AttachAsChild(spatialNode2, spatialNode);
        spatialNode->field_158 = 1;
        return;
    }
    spatialNode->spatialNode_108.address = 0;
    exe::SpatialNode_RebuildWorldBounds(spatialNode);
    SpatialIndex spatialIndex2{};
    exe::SpatialIndex_CellOfPoint(&spatialIndex2, &spatialNode->field_13C);
    SpatialIndex spatialIndex{};
    exe::SpatialIndex_CellOfPoint(&spatialIndex, &spatialNode->field_148);
    if (spatialIndex.vtable - spatialIndex2.vtable > 1 || spatialIndex.field_4 - spatialIndex2.field_4 > 1) {
        const s32 count = s32(self->loose[kLargeBodies].address);           // the number stands behind the 30 places
        if (count < kLargeBodies) {
            self->loose[count].address = addressOf(spatialNode);
            self->loose[kLargeBodies].address = u32(count + 1);
        }
        else if (!more.add(addressOf(self), addressOf(spatialNode))) x32::glog("hit grid: no place for one more large body (island, runway), shots go through it");
        spatialNode->field_158 = 1;
        return;
    }
    exe::SpatialIndex_RegisterNodeCells(self, spatialNode, &spatialIndex2, &spatialIndex);
    spatialNode->spatialNode_44.address = 0;
    spatialNode->spatialNode_48.address = self->rootListHead.address;
    auto* rootListHead = self->rootListHead.get();
    if (rootListHead) rootListHead->spatialNode_44.address = addressOf(spatialNode);
    self->rootListHead.address = addressOf(spatialNode);
    spatialNode->field_158 = 1;
}

// 98DF50
s32 function_98DF50(Object_13* self) {
    if (*self->field_20.get() == 0) return 0;
    return *self->field_30.get();
}

// 98E210
Ref<Object_15>* function_98E210(Object_14* self, Ref<Object_15>* outLocale) {
    Ref<Ref<Object_15>> local{};
    local.address = addressOf(outLocale);
    auto* object = (*self->field_38.get()).get();
    auto* local2 = local.get();
    (*local2).address = addressOf(object);
    exe::function_BF5993(&local, 0);
    const s32 value_4 = object->field_4;
    if (u32(value_4) < 0xFFFFFFFFu) object->field_4 = value_4 + 1;
    exe::function_BF59B4(&local);
    return local2;
}

// 98E250
s32* function_98E250(Object_16* self) {
    self->field_20.address = addressOf(&self->field_18);
    self->field_24.address = addressOf(&self->field_1C);
    self->field_10.address = addressOf(&self->field_8);
    self->field_30.address = addressOf(&self->field_28);
    auto* p = &self->field_C;
    self->field_14.address = addressOf(p);
    self->field_34.address = addressOf(&self->field_2C);
    *p = 0;
    *self->field_24.get() = 0;
    *self->field_34.get() = 0;
    *self->field_10.get() = 0;
    *self->field_20.get() = 0;
    auto* child_30 = self->field_30.get();
    *child_30 = 0;
    return child_30;
}

// 98E4E0
// to be polished: plain form, because: address of the frame
void enter_98E4E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ecx;
    word8 = ebx;
    wordC = ebp;
    ebp = ecx;
    ebx = memory<u32>(ebp + 0x38);
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u32>(ebp) = game::exe::var::rdata::rdata_D1D214;
    if (zero) goto at98E545;
    word10 = edi;
    edi = memory<u32>(ebx);
    if (edi == 0) goto at98E53B;
    word14 = 0;
    ecx = entry - 4;
    enter(c, entry - 0x14, game::exe::fn::other::fn_BF5993, game::exe::fn::scene::fn_98E4E0 + 0x25);
    eax = memory<u32>(edi + 4);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (carry || zero) goto at98E517;
    if (eax >= 0xFFFFFFFFu) goto at98E517;
    eax += 0xFFFFFFFFu;
    memory<u32>(edi + 4) = eax;
at98E517:
    word14 = esi;
    esi = memory<u32>(edi + 4);
    { const u32 old = esi, result = u32(0 - old); esi = result; carry = old != 0; }
    esi = carry ? 0xFFFFFFFFu : 0;
    esi = ~esi;
    ecx = entry - 4;
    esi &= edi;
    enter(c, entry - 0x14, game::exe::fn::other::fn_BF59B4, game::exe::fn::scene::fn_98E4E0 + 0x4C);
    if (esi == 0) goto at98E53A;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax);
    word18 = 1;
    ecx = esi;
    enter(c, entry - 0x18, edx, game::exe::fn::scene::fn_98E4E0 + 0x5A);
at98E53A:
    esi = word14;
at98E53B:
    word14 = ebx;
    enter(c, entry - 0x14, game::exe::fn::ship::deleteSlot, game::exe::fn::scene::fn_98E4E0 + 0x61);  // _free
    edi = word10;
at98E545:
    ecx = ebp + 4;
    ebp = wordC;
    ebx = word8;
    goto atBF5F19;
atBF5F19:
    word4 = esi;
    esi = ecx;
    word8 = memory<u32>(esi);
    enter(c, entry - 8, game::exe::fn::other::fn_BF62C9, game::exe::fn::other::fn_BF5EC3 + 0x60);
    wordC = memory<u32>(esi);
    enter(c, entry - 0xC, game::exe::fn::ship::deleteSlot, game::exe::fn::other::fn_BF5EC3 + 0x67);  // _free
    ecx = wordC;
    ecx = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// 98E560
s32 function_98E560(u32) {
    return -1;
}

// 98E5A0
s32 function_98E5A0(StdBasicStreambuf* self, s32 arg1, s32 arg2) {
    return callVirtual<s32>(self, 7 /* XsgetnS */, {arg1, -1, arg2});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SpatialIndex_DetachNode), "auto_scene", "SpatialIndex_DetachNode", GAME_MEMBER(SpatialIndex_DetachNode)},
    {EXE_ROW(fn::physics::setLocalBox), "auto_scene", "SpatialNode_SetLocalBounds", GAME_MEMBER(SpatialNode_SetLocalBounds)},
    {EXE_ROW(fn::hit::nearestUnitOnLine), "auto_scene", "SpatialIndex_NearestUnitOnSegment", GAME_MEMBER(SpatialIndex_NearestUnitOnSegment)},
    {EXE_ROW(fn::other::BSP_SpatialNode_MergeChildBounds), "auto_scene", "SpatialNode_MergeChildBounds", GAME_MEMBER(SpatialNode_MergeChildBounds)},
    {EXE_ROW(fn::other::BSP_SpatialNode_AttachAsChild), "auto_scene", "SpatialNode_AttachAsChild", GAME_MEMBER(SpatialNode_AttachAsChild)},
    {EXE_ROW(fn::physics::putInTree), "auto_scene", "SpatialIndex_AttachNode", GAME_MEMBER(SpatialIndex_AttachNode)},
    {EXE_ROW(fn::scene::function_98DF50), "auto_scene", "function_98DF50", GAME_MEMBER(function_98DF50)},
    {EXE_ROW(fn::scene::fn_98E210), "auto_scene", "function_98E210", GAME_MEMBER(function_98E210)},
    {EXE_ROW(fn::scene::fn_98E250), "auto_scene", "function_98E250", GAME_MEMBER(function_98E250)},
    {s32(game::exe::fn::scene::fn_98E4E0), "auto_scene", "sub_98E4E0", enter_98E4E0},
    {EXE_ROW(fn::scene::function_98E560), "auto_scene", "function_98E560", GAME_STDCALL(function_98E560)},
    {EXE_ROW(fn::scene::function_98E5A0), "auto_scene", "function_98E5A0", GAME_MEMBER(function_98E5A0)},
};
extern "C" const x32::Fn k3a_0098A500 = GAME_MEMBER(SpatialIndex_DetachNode); extern "C" void k3_0098A500(x32::Cpu& c) { k3a_0098A500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098B130 = GAME_MEMBER(SpatialIndex_NearestUnitOnSegment); extern "C" void k3_0098B130(x32::Cpu& c) { k3a_0098B130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098B530 = GAME_MEMBER(SpatialNode_MergeChildBounds); extern "C" void k3_0098B530(x32::Cpu& c) { k3a_0098B530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098B920 = GAME_MEMBER(SpatialNode_AttachAsChild); extern "C" void k3_0098B920(x32::Cpu& c) { k3a_0098B920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098BA10 = GAME_MEMBER(SpatialIndex_AttachNode); extern "C" void k3_0098BA10(x32::Cpu& c) { k3a_0098BA10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098E210 = GAME_MEMBER(function_98E210); extern "C" void k3_0098E210(x32::Cpu& c) { k3a_0098E210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098A920 = GAME_MEMBER(SpatialNode_SetLocalBounds); extern "C" void k3_0098A920(x32::Cpu& c) { k3a_0098A920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098E250 = GAME_MEMBER(function_98E250); extern "C" void k3_0098E250(x32::Cpu& c) { k3a_0098E250(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0098E4E0 = &::game::xscene98a500e::enter_98E4E0; extern "C" void k3_0098E4E0(x32::Cpu& c) { k3a_0098E4E0(c); }   // K3 direct target (batch 6: adapter of this module)
