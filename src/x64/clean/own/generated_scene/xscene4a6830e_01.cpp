// xscene4a6830e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/scene/map_edge.h"
#include "own/scene/traffic_guard.h"
#include "own/auto/checked_iterators.h"
#include "xscene4a6830e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene4a6830e {
namespace {
// 4A6830
// to polish: block left with break
void UnitTraffic_Create(UnitTraffic* self, Object_2* unit2) {
    Ref<Object_2> local2{};
    local2.address = addressOf(unit2);
    auto* local22 = local2.get();
    auto* child_538 = local22->field_538.get();
    u32 value = 0u;
    s32 value2 = 0;
    Object_3 local{};
    UnitPathRuntime* allocate2{};
    UnitPathRuntime* construct{};
    UnitPathRuntime* allocate3{};
    for (;;) {
        const s32 value_6E0 = child_538->field_6E0;
        if (value_6E0 == 0) break;
        const u32 value3 = (child_538->field_6E4 - value_6E0) / 80;
        if (value >= value3) break;
        ::game::checked::checkIndex<80>(advance(child_538, 0x6DC), value);
        Object_7* object = pointer<Object_7>(child_538->field_6E0 + value2);
        exe::TrafficRecord_Copy(&local.field_C, object);
        const s32 value_4C = object->field_4C;
        local.field_58 = value_4C;
        const u32 firstPath = local22->field_117C.address, paths = firstPath != 0 ? (at<u32>(local22, 0x1180) - firstPath) / 4 : 0u;
        const s32 value4 = u32(value_4C) < paths ? *advance(local22->field_117C.get(), s32(u32(value_4C) * 4u)) : 0;
        auto* object2 = value4 == 0 ? nullptr : pointer<Object_8>(value4 + 368);
        local.field_C.unit.address = addressOf(object2);
        if (const char* no = as<traffic::Record>(&local.field_C)->missing()) {   // memreview: the exe read address 8 or 3Ch
            x32::glog("ship traffic: row %u of a ship class has no %s, it is left out", value + 1, no);
            exe::TrafficRecord_Destruct(&local.field_C);
            ++value;
            value2 += 80;
            continue;
        }
        if (local.field_14 <= local.field_10) {
            local.field_14 = 0;
            const s32 value_8 = object2->field_8;
            const s32 value5 = value_8 != 0 ? object2->field_C - value_8 >> 2 : 0;
            local.field_10 = value5 - 1;
        }
        else {
            local.field_10 = 0;
            const s32 value_82 = object2->field_8;
            if (value_82 == 0) {
                local.field_14 = -1;
            }
            else {
                local.field_14 = (object2->field_C - value_82 >> 2) - 1;
            }
        }
        do {
            if (!callVirtual<bool>(local22, 23, {12})) {
                allocate3 = as<UnitPathRuntime>(allocate(384u));
                local.unitPathRuntime_0.address = addressOf(allocate3);
                if (allocate3) {
                    construct = exe::UnitPathRuntime_Construct(allocate3, self->field_8, local22, &local.field_C);
                    break;
                }
            }
            else {
                allocate2 = as<UnitPathRuntime>(allocate(436u));
                local.unitPathRuntime_0.address = addressOf(allocate2);
                if (allocate2) {
                    construct = exe::LandingLane_Construct(allocate2, self->field_8, local22, &local.field_C);
                    break;
                }
            }
            construct = nullptr;
        } while (false);
        local.unitPathRuntime_0.address = addressOf(construct);
        auto* result = exe::function_4A5750(&self->field_1C, &local2);
        const s32 value_4 = result->field_4;
        const u32 value6 = value_4 != 0 ? u32(s32(result->field_8.address) - value_4 >> 2) : 0u;
        if (value_4 != 0 && value6 < u32(result->field_C - value_4 >> 2)) {
            auto* child_8 = result->field_8.get();
            child_8->unitPathRuntime_0.address = addressOf(construct);
            result->field_8.address = addressOf(&child_8->field_4);
        }
        else {
            auto* child_82 = result->field_8.get();
            ::game::checked::checkIteratorRange(value_4, addressOf(child_82));
            exe::function_496110(result, &local.field_4, result, child_82, &local);
        }
        exe::TrafficRecord_Destruct(&local.field_C);
        ++value;
        value2 += 80;
    }
    const s32 value_700 = child_538->field_700;
    if (value_700 != 0) {
        const s32 value7 = child_538->field_704 - value_700;
        const s32 value8 = value7 / 28;
        if (value8 != 0) {
            auto* allocate4 = as<UnitPathRuntime>(allocate(152u));
            local.unitPathRuntime_0.address = addressOf(allocate4);
            UnitPathRuntime* construct2{};
            if (!allocate4) {
                construct2 = nullptr;
            }
            else {
                construct2 = exe::ShipIdleActors_Construct(allocate4, self->field_8, local22);
            }
            local.unitPathRuntime_0.address = addressOf(construct2);
            exe::function_499410(exe::function_4A5750(&self->field_1C, &local2), &local);
        }
    }
}

// 4B01E0
// to polish: 2 places without a name
SoldierRegistryNode* SoldierRegistryNode_Initialize(SoldierRegistryNode* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = &self->field_C;
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<s32>(string2, 8) = at<s32>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

// 4B02A0
SoldierRegistryNode* SoldierRegistryNode_Allocate(s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* allocate2 = as<SoldierRegistryNode>(allocate(28u));
    if (allocate2) exe::SoldierRegistryNode_Initialize(allocate2, arg1, arg2, arg3, string, arg5);
    return allocate2;
}

// 4B4850
Vec3* Game_GetMapBoxCenter(Game* self, Vec3* to) {
    const float x = ::map::edgeOf(self).high + ::map::edgeOf(self).low;
    const float x2 = ::map::edgeOf(self).south + ::map::edgeOf(self).north;
    to->x = (::map::edgeOf(self).east + ::map::edgeOf(self).west) * 0.5f;
    to->y = x * 0.5f;
    to->z = 0.5f * x2;
    return to;
}

// 4B6C40
float Game_GetMapBoxSpan(Game* self, s32 axis) {
    if (axis != 0 && axis != 2) return ::map::edgeOf(self).north - ::map::edgeOf(self).south;
    return ::map::edgeOf(self).east - ::map::edgeOf(self).west;
}

// 4BC120
void World_FirstBoxEdgeCrossing(World* self, Math* math, Vec3* to, Vec3* to2, Vec3* to3, Vec3* to4, u8* to5) {
    const float x_7120 = ::map::edgeOf(self).low;
    const float x_712C = ::map::edgeOf(self).high;
    const float x_711C = ::map::edgeOf(self).west;
    const float x_7124 = ::map::edgeOf(self).north;
    const float x_7128 = ::map::edgeOf(self).east;
    Object_15 local{};
    local.field_28.y = x_7120;
    local.field_40.y = x_7120;
    const float x_0 = math->field_0;
    local.field_34.y = x_712C;
    const float x_7130 = ::map::edgeOf(self).south;
    local.field_18.field_0 = x_0;
    local.field_18.field_4 = math->field_8;
    local.field_8.field_8 = to->x;
    const float z = to->z;
    local.field_28.x = x_711C;
    local.field_28.z = x_7124;
    local.field_34.x = x_7128;
    local.field_34.z = x_7130;
    local.field_40.x = x_711C;
    local.field_40.z = x_7130;
    local.field_14 = z;
    local.field_8.field_0 = x_711C;
    local.field_8.field_4 = x_7124;
    local.field_0 = x_7128;
    local.field_4 = x_7124;
    const bool segmentCrossing2D = exe::Math_SegmentCrossing2D(&local.field_18, &local.field_8.field_8, &local.field_8, &local, &local.field_18.field_8);
    const float z2 = local.field_28.z;
    to2->x = local.field_18.field_8;
    to2->z = local.field_24;
    to2->y = 0.0f;
    *to5 = segmentCrossing2D;
    if (segmentCrossing2D) {
        const float x = local.field_34.x;
        to3->x = local.field_28.x;
        const float y = local.field_28.y;
        to3->y = y;
        to3->z = z2;
        to4->x = x;
        to4->y = y;
        to4->z = z2;
        return;
    }
    local.field_8.field_0 = math->field_0;
    local.field_8.field_4 = math->field_8;
    local.field_8.field_8 = to->x;
    local.field_14 = to->z;
    const float x2 = local.field_34.x;
    local.field_18.field_0 = x2;
    local.field_18.field_8 = x2;
    local.field_18.field_4 = z2;
    local.field_24 = local.field_34.z;
    const bool segmentCrossing2D2 = exe::Math_SegmentCrossing2D(&local.field_8, &local.field_8.field_8, &local.field_18, &local.field_18.field_8, &local);
    to2->x = local.field_0;
    to2->z = local.field_4;
    to2->y = 0.0f;
    *to5 = segmentCrossing2D2;
    if (segmentCrossing2D2) {
        const float x3 = local.field_34.x;
        to3->y = local.field_28.y;
        const float z3 = local.field_28.z;
        to3->x = x3;
        to3->z = z3;
        to4->x = x3;
        to4->y = local.field_34.y;
        to4->z = local.field_34.z;
        return;
    }
    const bool float3 = exe::Math_SegmentCrossing2D_Float3(math, to, &local.field_34, &local.field_40, to2);
    *to5 = float3;
    if (float3) {
        const float x4 = local.field_28.x;
        to3->x = local.field_34.x;
        to3->y = local.field_34.y;
        const float z4 = local.field_34.z;
        to3->z = z4;
        to4->x = x4;
        to4->y = local.field_28.y;
        to4->z = z4;
        return;
    }
    const bool float32 = exe::Math_SegmentCrossing2D_Float3(math, to, &local.field_40, &local.field_28, to2);
    *to5 = float32;
    if (!float32) return;
    const float x5 = local.field_28.x;
    const float y2 = local.field_28.y;
    const float z5 = local.field_34.z;
    to3->x = x5;
    to3->y = y2;
    to3->z = z5;
    to4->x = x5;
    const float z6 = local.field_28.z;
    to4->y = y2;
    to4->z = z6;
}

// 4BD150
MissionEntityLock* MissionEntityLock_Construct(MissionEntityLock* self) {
    self->field_0 = kTable_MissionEntityLock;
    self->field_4 = exe::CriticalSection_Create();
    return self;
}

// 4BE940
s32 LinkedList_NthNode(LinkedList* self, s32 index) {
    auto* child_4 = self->field_4.get();
    Object_19* child_42{};
    if (index <= 0) {
        child_42 = child_4;
    }
    else {
        for (;;) {
            if (!child_4) return 0;
            child_42 = child_4->field_4.get();
            if (!child_42) {
                child_42 = child_4;
                return child_42->field_8;
            }
            --index;
            if (index <= 0) break;
            child_4 = child_42;
        }
    }
    if (child_42) return child_42->field_8;
    return 0;
}

// 4BF500
s32 function_4BF500(s32 value) {
    exe::STL_Tree_Inc_IntKey_N14(value);
    return value;
}

// 4BF930
void SceneRecordList_DestroyAll(SceneRecordList* self) {
    while (self->field_0 != 0) {
        auto* child_4 = self->field_4.get();
        auto* child_8 = child_4->field_8.get();
        if (child_8) {
            callVirtual(child_8, 0, {1});
            child_4->field_8.address = 0;
        }
        auto* child_0 = child_4->field_0.get();
        if (!child_0) {
            self->field_4.address = child_4->field_4.address;
        }
        else {
            child_0->field_4.address = child_4->field_4.address;
        }
        if (!child_4->field_4) {
            self->field_8.address = child_4->field_0.address;
        }
        else {
            child_4->field_4->field_0.address = child_4->field_0.address;
        }
        --self->field_0;
        exe::free(child_4);
    }
}

// 4C5820
Object_25* Library_CaseInsensitiveStringIntMapLowerBound(Library* self, Object_25* object, s32 arg2) {
    const s32 lowerBound = exe::STL_CaseInsensitiveStringIntMap_LowerBound(self, arg2);
    object->library_0.address = 0;
    object->field_4 = lowerBound;
    ::game::checked::checkIterator(self != nullptr);
    object->library_0.address = addressOf(self);
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_UnitTraffic_Create), "auto_scene", "UnitTraffic_Create", GAME_MEMBER(UnitTraffic_Create)},
    {EXE_ROW(fn::app::SoldierRegistryNode_Initialize_004B01E0), "auto_scene", "SoldierRegistryNode_Initialize", GAME_MEMBER(SoldierRegistryNode_Initialize)},
    {EXE_ROW(fn::scene::SoldierRegistryNode_Allocate), "auto_scene", "SoldierRegistryNode_Allocate", GAME_STDCALL(SoldierRegistryNode_Allocate)},
    {EXE_ROW(fn::planes::middleOfMap), "auto_scene", "Game_GetMapBoxCenter", GAME_MEMBER(Game_GetMapBoxCenter)},
    {EXE_ROW(fn::scene::Game_GetMapBoxSpan), "auto_scene", "Game_GetMapBoxSpan", GAME_MEMBER(Game_GetMapBoxSpan)},
    {EXE_ROW(fn::world::firstBoxEdgeCrossing), "auto_scene", "World_FirstBoxEdgeCrossing", GAME_MEMBER(World_FirstBoxEdgeCrossing)},
    {EXE_ROW(fn::missionEntityLock::construct), "auto_scene", "MissionEntityLock_Construct", GAME_MEMBER(MissionEntityLock_Construct)},
    {EXE_ROW(fn::other::BSP_LinkedList_NthNode), "auto_scene", "LinkedList_NthNode", GAME_MEMBER(LinkedList_NthNode)},
    {EXE_ROW(fn::scene::function_4BF500), "auto_scene", "function_4BF500", GAME_MEMBER(function_4BF500)},
    {EXE_ROW(fn::other::BSP_SceneRecordList_DestroyAll), "auto_scene", "SceneRecordList_DestroyAll", GAME_MEMBER(SceneRecordList_DestroyAll)},
    {EXE_ROW(fn::scene::Library_CaseInsensitiveStringIntMapLowerBound), "auto_scene", "Library_CaseInsensitiveStringIntMapLowerBound", GAME_MEMBER(Library_CaseInsensitiveStringIntMapLowerBound)},
};
extern "C" const x32::Fn k3a_004B01E0 = GAME_MEMBER(SoldierRegistryNode_Initialize); extern "C" void k3_004B01E0(x32::Cpu& c) { k3a_004B01E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BC120 = GAME_MEMBER(World_FirstBoxEdgeCrossing); extern "C" void k3_004BC120(x32::Cpu& c) { k3a_004BC120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BF930 = GAME_MEMBER(SceneRecordList_DestroyAll); extern "C" void k3_004BF930(x32::Cpu& c) { k3a_004BF930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BE940 = GAME_MEMBER(LinkedList_NthNode); extern "C" void k3_004BE940(x32::Cpu& c) { k3a_004BE940(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
