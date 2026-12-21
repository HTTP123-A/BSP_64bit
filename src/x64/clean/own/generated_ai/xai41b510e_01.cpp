// xai41b510e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/scene/map_edge.h"
#include "own/auto/checked_iterators.h"
#include "xai41b510e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai41b510e {
namespace {
// 41B510
bool AvoidZoneGroup_CircleArcHit(AvoidZoneGroup* self, s32 arg1, float x2, float x3, float x4) {
    for (auto* colour = self->colour.get(); colour != advance(self->colour.get(), s32(self->names) * 4); colour = advance(colour, 4)) {
        if (exe::AvoidZone_CircleArcHit(colour->avoidZone_0[0], arg1, x2, x3, x4)) return true;
    }
    return false;
}

// 41B680
// to polish: 2 places without a name
float AvoidZoneGroup_DistanceWithinSlack(AvoidZoneGroup* self, s32 arg1, float x2) {
    auto* colour = self->colour.get();
    if (colour == advance(self->colour.get(), s32(self->names) * 4)) return 3.4028235e+38f;
    float x = 3.4028235e+38f;
    for (;;) {
        const float distanceWithinSlack = exe::AvoidZone_DistanceWithinSlack(colour->avoidZone_0[0], arg1, x2);
        if (x > distanceWithinSlack) x = distanceWithinSlack;
        colour = advance(colour, 4);
        if (colour == advance(self->colour.get(), s32(self->names) * 4)) return x;
    }
}

// 41B840
Object_3* AvoidZoneGroup_NearestBoundaryPoint(AvoidZoneGroup* self, Object_3* zones, Object_4* point, float slack, float push) {
    auto* colour = self->colour.get();
    float x_0 = point->field_0;
    float x_4 = point->field_4;
    float x = 3.4028235e+38f;
    Object_5 local{};
    for (; colour != advance(self->colour.get(), s32(self->names) * 4); colour = advance(colour, 4)) {
        const float result = exe::AvoidZone_DistanceAndBoundaryDirection(colour->avoidZone_0[0], point, slack, &local);
        if (x > result) {
            if (0.0f >= result) {
                zones->field_0 = point->field_0;
                zones->field_4 = point->field_4;
                return zones;
            }
            const float x2 = result + push;
            x_0 = point->field_0 - local.field_0 * x2;
            x_4 = point->field_4 - x2 * local.field_4;
            x = result;
        }
    }
    zones->field_0 = x_0;
    zones->field_4 = x_4;
    return zones;
}

// 41BAE0
float AvoidZoneLayer_CellHeight(AvoidZoneLayer* self, s32 x, s32 z) {
    const s32 value_8 = self->field_8;
    const s32 value = value_8 - 1;
    if (x >= 0) {
        if (x > value) x = value;
    }
    else {
        x = 0;
    }
    if (z >= 0) {
        if (z > value) z = value;
    }
    else {
        z = 0;
    }
    const s32 value2 = s32(u32(value_8) * u32(z) + u32(x));
    checked::checkIndex<1>(advance(self, 0x18), value2);
    const float x2 = float(*advance(self->field_1C, value2)) * self->field_10;
    return x2;
}

// 41CCD0
AvoidZone* AvoidZone_ConstructFromScenePath(AvoidZone* self, ScenePath* scenePath, s32 arg2) {
    self->corners.address = 0;
    self->count = 0u;
    self->lo = 0u;
    self->field_C = arg2;
    self->hi.address = 0;
    const s32 slots = scenePath->slots;
    if (slots != 0 && scenePath->field_C - slots >> 2 != 0) {
        Object_11 local2{};
        exe::ScenePath_TransformPointToWorld(scenePath, &local2, 0);
        float x_0 = local2.field_0;
        float x_8 = local2.field_8;
        self->low.field_0 = x_0;
        self->field_18 = x_8;
        Object_11 local3{};
        local3.field_C = x_0;
        local3.field_10 = x_8;
        local3.field_14 = x_0;
        local3.field_18 = x_8;
        self->high = x_0;
        self->field_20 = x_8;
        auto* allocate2 = as<Object_12>(allocate(36u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0 = x_0;
            allocate2->field_4 = x_8;
            allocate2->field_14 = 0.0f;
            allocate2->field_10 = 0.0f;
            allocate2->field_8 = 0.0f;
            allocate2->field_C = allocate2->field_14;
            allocate2->field_18 = 0.0f;
            allocate2->field_1C = 0.0f;
            allocate2->field_20 = -1.0f;
        }
        const u32 lo = self->lo;
        if (self->count == lo) {
            const u32 value = lo * 2 + 2;
            if (value > self->lo) {
                self->lo = value;
                auto* new_ = exe::operator_new((highProductUnsigned(value, 4u) != 0u ? -1 : 0) | value * 4);
                if (self->corners) {
                    for (u32 i = 0u; i < self->count; ++i) new_[i].address = self->corners.get()[i].address;
                    exe::free(self->corners);
                }
                self->corners.address = addressOf(new_);
            }
        }
        self->corners.get()[s32(self->count)].address = addressOf(allocate2);
        ++self->count;
        const s32 slots2 = scenePath->slots;
        const s32 value2 = slots2 != 0 ? scenePath->field_C - slots2 >> 2 : 0;
        Object_10 local{};
        u32 j{};
        for (s32 k = 1; k < value2; ++k) {
            auto* transformPointToWorld = exe::ScenePath_TransformPointToWorld(scenePath, &local3, k);
            const float x = transformPointToWorld->x;
            local2.field_0 = x;
            local2.field_4 = transformPointToWorld->y;
            const float z = transformPointToWorld->z;
            local.field_8 = local2.field_0 - x_0;
            local2.field_8 = z;
            local.field_0 = x;
            local.field_4 = z;
            local.field_C = local2.field_8 - x_8;
            const float x_C = local.field_C;
            const float x_82 = local.field_8;
            if (x_C * x_C + x_82 * x_82 > 25.0f) {
                auto* allocate3 = as<Object_12>(allocate(36u));
                if (!allocate3) {
                    allocate3 = nullptr;
                }
                else {
                    allocate3->field_0 = local.field_0;
                    allocate3->field_4 = local.field_4;
                    allocate3->field_14 = 0.0f;
                    allocate3->field_10 = 0.0f;
                    allocate3->field_8 = 0.0f;
                    allocate3->field_C = allocate3->field_14;
                    allocate3->field_18 = 0.0f;
                    allocate3->field_1C = 0.0f;
                    allocate3->field_20 = -1.0f;
                }
                const u32 lo2 = self->lo;
                if (self->count == lo2) {
                    const u32 value3 = lo2 * 2 + 2;
                    if (value3 > self->lo) {
                        self->lo = value3;
                        auto* new_2 = exe::operator_new((highProductUnsigned(value3, 4u) != 0u ? -1 : 0) | value3 * 4);
                        if (self->corners) {
                            for (j = 0u; j < self->count; ++j) new_2[j].address = self->corners.get()[j].address;
                            exe::free(self->corners);
                        }
                        self->corners.address = addressOf(new_2);
                    }
                }
                self->corners.get()[s32(self->count)].address = addressOf(allocate3);
                ++self->count;
                exe::Geometry_IncludePoint(&self->low, &local);
                x_0 = local.field_0;
                x_8 = local.field_4;
            }
        }
    }
    auto* object_13 = g_E188A8.get();
    Vec3 place2{};
    place2.x = ::map::edgeOf(object_13).west;
    place2.y = ::map::edgeOf(object_13).low;
    Vec3 place{};
    place.x = ::map::edgeOf(object_13).east;
    place.y = ::map::edgeOf(object_13).high;
    place.z = ::map::edgeOf(object_13).north;
    place2.z = ::map::edgeOf(object_13).south;
    exe::AvoidZone_ClipWorldBoundsAndRebuildCorners(self, &place2, &place);
    if (self->count != 0u) {
        exe::AvoidZone_DeriveCornerGeometryAndWinding(self, 1);
        if (exe::EntityAncestor(scenePath->bsp_14, 1) && callVirtual<bool>(exe::EntityAncestor(scenePath->bsp_14, 1), 23, {68})) {
            self->hi.address = addressOf(exe::EntityAncestor(scenePath->bsp_14, 1));
        }
    }
    return self;
}

// 41D0C0
void AvoidZoneGroup_Clear(AvoidZoneGroup* self) {
    u32 i{};
    for (auto* colour = self->colour.get(); colour != advance(self->colour.get(), s32(self->names) * 4); colour = advance(colour, 4)) {
        auto* avoidZone_0 = colour->avoidZone_0[0].get();
        if (avoidZone_0) {
            for (i = 0u; i < avoidZone_0->count; ++i) exe::free_BF65AC(avoidZone_0->corners.get()[i]);
            auto* corners = avoidZone_0->corners.get();
            avoidZone_0->count = 0u;
            if (corners) {
                exe::free(corners);
                avoidZone_0->corners.address = 0;
            }
            exe::free_BF65AC(avoidZone_0);
            colour->avoidZone_0[0].address = 0;
        }
    }
    self->names = 0u;
}

// 41D150
// to polish: 3 places without a name
void AvoidZoneGroup_RemoveOwner(AvoidZoneGroup* self, Object_14* object) {
    if (!object) {
        exe::AvoidZoneGroup_Clear(self);
        return;
    }
    auto* colour = self->colour.get();
    while (colour != advance(self->colour.get(), s32(self->names) * 4)) {
        auto* avoidZone_0 = colour->avoidZone_0[0].get();
        if (avoidZone_0->hi.get() == object) {
            if (avoidZone_0) {
                exe::AvoidZone_ClearOwnedCornerRecords(avoidZone_0);
                auto* corners = avoidZone_0->corners.get();
                if (corners) {
                    exe::free(corners);
                    avoidZone_0->corners.address = 0;
                }
                exe::free_BF65AC(avoidZone_0);
                colour->avoidZone_0[0].address = 0;
            }
            AvoidZone* avoidZone = pointer<AvoidZone>(at<s32>(self->colour, s32(self->names) * 4 + -4));
            colour->avoidZone_0[0].address = addressOf(avoidZone);
            --self->names;
        }
        else {
            colour = advance(colour, 4);
        }
    }
}

// 41D1E0
// to polish: 3 places without a name
void AvoidZoneGroup_AddSceneEntity(AvoidZoneGroup* self, Entity* entity) {
    auto* pathInterfaceForKind = exe::Entity_PathInterfaceForKind(entity);
    if (entity->side != 2) return;
    auto* allocate2 = as<AvoidZone>(allocate(36u));
    AvoidZone* constructFromScenePath{};
    if (!allocate2) {
        constructFromScenePath = nullptr;
    }
    else {
        constructFromScenePath = exe::AvoidZone_ConstructFromScenePath(allocate2, pathInterfaceForKind, self->field_10);
    }
    if (constructFromScenePath->count == 0u) {
        exe::AvoidZone_ClearOwnedCornerRecords(constructFromScenePath);
        auto* corners = constructFromScenePath->corners.get();
        if (corners) {
            exe::free(corners);
            constructFromScenePath->corners.address = 0;
        }
        exe::free_BF65AC(constructFromScenePath);
        return;
    }
    const u32 temporary = self->temporary;
    if (self->names == temporary) {
        const u32 value = temporary * 2 + 2;
        if (value > self->temporary) {
            self->temporary = value;
            auto* new_ = as<Object_2>(exe::operator_new((highProductUnsigned(value, 4u) != 0u ? -1 : 0) | value * 4));
            if (self->colour) {
                for (u32 i = 0u; i < self->names; ++i) at<s32>(new_, s32(i) * 4) = at<s32>(self->colour, s32(i) * 4);
                exe::free(self->colour);
            }
            self->colour.address = addressOf(new_);
        }
    }
    at<s32>(self->colour, s32(self->names) * 4) = addressOf(constructFromScenePath);
    ++self->names;
}

// 41DE70
void AvoidZoneGroup_Destruct(AvoidZoneGroup* self) {
    self->scalarDelete = kTable_AvoidZoneGroup;
    exe::AvoidZoneGroup_Clear(self);
    auto* colour = self->colour.get();
    if (colour) {
        exe::free(colour);
        self->colour.address = 0;
    }
}

// 41DED0
void AvoidZoneRegistry_ClearLayers(AvoidZoneRegistry* self) {
    while (self->size != 0) {
        auto* child_4 = self->field_4.field_4.get();
        auto* child_0 = child_4->field_0.get();
        checked::checkIterator(child_0 != child_4);
        auto* child_8 = child_0->field_8.get();
        if (child_8) callVirtual(child_8, 0, {1});
        auto* child_42 = self->field_4.field_4.get();
        auto* child_02 = child_42->field_0.get();
        checked::checkIterator(child_02 != child_42);
        if (child_02 != self->field_4.field_4.get()) {
            (*child_02->field_4.get()).address = child_02->field_0.address;
            child_02->field_0->field_4.address = child_02->field_4.address;
            exe::free_BF65AC(child_02);
            --self->size;
        }
    }
}

// 41DF40
Object_19* AvoidZoneRegistry_SelectLayerBySlope(AvoidZoneRegistry* self, float slope, s32 flag) {
    if (u8(flag) != 0) slope = exe::Math_TangentX87Float(slope);
    auto* child_4 = self->field_4.field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* object = &self->field_4;
    checked::checkIterator(child_0 != child_4);
    auto* child_42 = object->field_4.get();
    auto* child_8 = child_0->field_8.get();
    auto* child_02 = child_42->field_0.get();
    float x = 0.0f;
    for (;;) {
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_02 == child_42) return child_8;
        checked::checkIterator(child_02 != object->field_4.get());
        auto* child_82 = child_02->field_8.get();
        const float x_14 = child_82->field_14;
        if (x_14 > x && slope > x_14) {
            child_8 = child_82;
            x = x_14;
        }
        checked::checkIterator(child_02 != object->field_4.get());
        child_02 = child_02->field_0.get();
    }
}

// 41E590
s32 function_41E590(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Pod12Range_UninitializedFillN(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 12;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::AvoidZoneGroup_CircleArcHit), "auto_ai", "AvoidZoneGroup_CircleArcHit", GAME_MEMBER(AvoidZoneGroup_CircleArcHit)},
    {EXE_ROW(fn::ai::AvoidZoneGroup_DistanceWithinSlack), "auto_ai", "AvoidZoneGroup_DistanceWithinSlack", GAME_MEMBER(AvoidZoneGroup_DistanceWithinSlack)},
    {EXE_ROW(fn::units::nearestBoundary), "auto_ai", "AvoidZoneGroup_NearestBoundaryPoint", GAME_MEMBER(AvoidZoneGroup_NearestBoundaryPoint)},
    {EXE_ROW(fn::ai::AvoidZoneLayer_CellHeight), "auto_ai", "AvoidZoneLayer_CellHeight", GAME_MEMBER(AvoidZoneLayer_CellHeight)},
    {EXE_ROW(fn::ai::BSP_AvoidZone_ConstructFromScenePath), "auto_ai", "AvoidZone_ConstructFromScenePath", GAME_MEMBER(AvoidZone_ConstructFromScenePath)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneGroup_Clear), "auto_ai", "AvoidZoneGroup_Clear", GAME_MEMBER(AvoidZoneGroup_Clear)},
    {EXE_ROW(fn::ai::AvoidZoneGroup_RemoveOwner), "auto_ai", "AvoidZoneGroup_RemoveOwner", GAME_MEMBER(AvoidZoneGroup_RemoveOwner)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneGroup_AddSceneEntity), "auto_ai", "AvoidZoneGroup_AddSceneEntity", GAME_MEMBER(AvoidZoneGroup_AddSceneEntity)},
    {EXE_ROW(fn::ai::AvoidZoneGroup_Destruct), "auto_ai", "AvoidZoneGroup_Destruct", GAME_MEMBER(AvoidZoneGroup_Destruct)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneRegistry_ClearLayers), "auto_ai", "AvoidZoneRegistry_ClearLayers", GAME_MEMBER(AvoidZoneRegistry_ClearLayers)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneRegistry_SelectLayerBySlope), "auto_ai", "AvoidZoneRegistry_SelectLayerBySlope", GAME_MEMBER(AvoidZoneRegistry_SelectLayerBySlope)},
    {EXE_ROW(fn::AI::fn_41E590), "auto_ai", "function_41E590", GAME_MEMBER(function_41E590)},
};
extern "C" const x32::Fn k3a_0041CCD0 = GAME_MEMBER(AvoidZone_ConstructFromScenePath); extern "C" void k3_0041CCD0(x32::Cpu& c) { k3a_0041CCD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041B840 = GAME_MEMBER(AvoidZoneGroup_NearestBoundaryPoint); extern "C" void k3_0041B840(x32::Cpu& c) { k3a_0041B840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041D0C0 = GAME_MEMBER(AvoidZoneGroup_Clear); extern "C" void k3_0041D0C0(x32::Cpu& c) { k3a_0041D0C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041D1E0 = GAME_MEMBER(AvoidZoneGroup_AddSceneEntity); extern "C" void k3_0041D1E0(x32::Cpu& c) { k3a_0041D1E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041DED0 = GAME_MEMBER(AvoidZoneRegistry_ClearLayers); extern "C" void k3_0041DED0(x32::Cpu& c) { k3a_0041DED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041DF40 = GAME_MEMBER(AvoidZoneRegistry_SelectLayerBySlope); extern "C" void k3_0041DF40(x32::Cpu& c) { k3a_0041DF40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041E590 = GAME_MEMBER(function_41E590); extern "C" void k3_0041E590(x32::Cpu& c) { k3a_0041E590(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
