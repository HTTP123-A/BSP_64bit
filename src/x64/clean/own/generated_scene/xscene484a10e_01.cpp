// xscene484a10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene484a10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene484a10e {
namespace {
// 484A10
// to polish: 2 places without a name
void QuadTree_ResetCell(QuadTree* self, Ref<Object_2>* to, s32 arg2) {
    ::game::checked::checkIndexShift<4>(advance(self, 0x48), addressOf(to));
    auto* child_4C = self->field_4C.get();
    const s32 value = s32(addressOf(to) << 4);
    auto* object = as<Object_5>(advance(child_4C, value));
    ::game::checked::checkIndex<4>(object, arg2);
    auto* missionEntity = advance(object->field_4, s32(u32(arg2) * 4))->get();
    if (missionEntity) {
        callVirtual(missionEntity, 69, {0});
        exe::MissionEntity_Kill(missionEntity, 2);
    }
    ::game::checked::checkIndexShift<4>(advance(self, 0x48), addressOf(to));
    auto* child_4C2 = self->field_4C.get();
    auto* object2 = as<Object_4>(advance(child_4C2, value));
    ::game::checked::checkIndex<4>(object2, arg2);
    at<u32>(object2->field_4.get(), s32(u32(arg2) * 4)) = 0;
}

// 484AE0
// to polish: 7 places without a name
void QuadTree_CollectNodes(QuadTree* self, Ref<Object_2>* to, Object_2* object) {
    Ref<Ref<Object_2>> local3{};
    local3.address = addressOf(to);
    Ref<Object_2> local4{};
    local4.address = addressOf(object);
    auto* local42 = local4.get();
    if (self->field_7C > local42->field_C - local42->field_0) {
        s32 local{};
        s32 local2{};
        exe::QuadTree_CellRangeForBounds(self, local42, &local3, &local4, &local2, &local);
        auto* local32 = local3.get();
        if (s32(addressOf(local32)) <= s32(local4.address)) {
            const s32 local5 = local;
            s32 i{};
            do {
                for (i = local2; i <= local5; ++i) exe::QuadTree_ResetCell(self, local32, i);
                local32 = advance(local32, 1);
            } while (s32(addressOf(local32)) <= s32(local4.address));
        }
    }
    else {
        auto* local33 = local3.get();
        auto* local332 = (*local33).get();
        if (local332) {
            exe::QuadTree_CollectNodes(self, advance(local332, 96), local332);
            auto* local333 = (*local33).get();
            exe::QuadTree_CollectNodes(self, advance(local333, 100), advance(local333, 24));
            auto* local334 = (*local33).get();
            exe::QuadTree_CollectNodes(self, advance(local334, 104), advance(local334, 48));
            auto* local335 = (*local33).get();
            exe::QuadTree_CollectNodes(self, advance(local335, 108), advance(local335, 72));
            auto* local336 = (*local33).get();
            if (local336) {
                exe::free(local336);
                (*local33).address = 0;
            }
        }
    }
}

// 4872D0
void ListNode_RemoveChild(ListNode* self, ListNode* listNode) {
    auto* object = &self->field_C;
    auto* child_0 = self->field_C.field_4->field_0.get();
    for (;;) {
        auto* child_4 = object->field_4.get();
        ::game::checked::checkIteratorOwner(addressOf(object), addressOf(object));
        if (child_0 == child_4) return;
        ::game::checked::checkIteratorNode(addressOf(object), addressOf(child_0));
        if (child_0->listNode_8.get() == listNode) {
            ::game::checked::checkIterator(child_0 != object->field_4.get());
            auto* child_02 = child_0->field_0.get();
            if (child_0 != object->field_4.get()) {
                (*child_0->field_4.get()).address = addressOf(child_02);
                child_0->field_0->field_4.address = child_0->field_4.address;
                exe::free(child_0);
                --object->field_8;
            }
            child_0 = child_02;
        }
        else {
            ::game::checked::checkIterator(child_0 != object->field_4.get());
            child_0 = child_0->field_0.get();
        }
    }
}

// 487380
void ClassEntity37_DestructBase(ClassEntity37* self) {
    self->field_0 = kTable_ClassEntity37;
    self->field_10 = kText_tH;
    self->field_24 = kTable_ClassEntity37_;
    auto* pointEffect_180 = self->pointEffect_180.get();
    if (pointEffect_180) {
        exe::PointEffect_StopChildren(pointEffect_180);
        pointEffect_180->field_9 = 1;
    }
    auto* child_178 = self->field_178.get();
    if (child_178) {
        callVirtual(child_178, 1, {1});
        self->field_178.address = 0;
    }
    auto* pointEffect_1802 = self->pointEffect_180.get();
    if (pointEffect_1802) {
        letGo(pointEffect_1802);
        self->pointEffect_180.address = 0;
    }
    exe::Entity_DestructBase(self);
}

// 487470
// to polish: block left with break
void SceneTrafficRuntime_RemapSideTemplates(SceneTrafficRuntime* self) {
    const u32 value = (self->field_16C == 0) * 0x1000000;
    Object_16* object = pointer<Object_16>(g_E188A8->sounds + 64);
    u32 value2 = 0u;
    Object_14 local{};
    s32 stricmp{};
    u8* child_0{};
    Object_18* child_4{};
    Object_19* object2{};
    Object_20* p2{};
    u8* child_02{};
    SoldierClass* soldierClass{};
    SoldierClass* soldierClass2{};
    Object_20* orLoad{};
    for (;;) {
        const s32 value_F4 = self->field_F4;
        if (value_F4 == 0 || value2 >= u32(self->field_F8 - value_F4 >> 2)) break;
        ::game::checked::checkIndex<4>(advance(self, 0xF0), value2);
        auto* p = pointer<Ref<Object_20>>(u32(self->field_F4) + value2 * 4);
        auto* child_03 = object->field_4->field_0.get();
        local.field_4.address = addressOf(child_03);
        local.field_0.address = addressOf(object);
        for (;;) {
            child_4 = object->field_4.get();
            ::game::checked::checkIteratorOwner(local.field_0.address, addressOf(object));
            if (child_03 == child_4) break;
            if (value >> 24 == 0u) {
                ::game::checked::checkIteratorNode(local.field_0.address, addressOf(child_03));
                soldierClass = &child_03->field_C;
                ::game::checked::checkIterator(addressOf(child_03) != at<u32>(local.field_0.address, 4));
                soldierClass2 = &child_03->field_14;
            }
            else {
                ::game::checked::checkIteratorNode(local.field_0.address, addressOf(child_03));
                soldierClass = &child_03->field_14;
                ::game::checked::checkIterator(addressOf(child_03) != at<u32>(local.field_0.address, 4));
                soldierClass2 = &child_03->field_C;
            }
            p2 = (*p).get();
            child_02 = p2->field_4.field_0.get();
            child_0 = soldierClass->field_0.get();
            object2 = &p2->field_4;
            if (child_0 == child_02) {
                if (!child_0) {
                    stricmp = child_02 ? -1 : 0;
                }
                else if (!child_02) {
                    stricmp = addressOf(child_02 + 1);
                }
                else {
                    stricmp = exe::stricmp(soldierClass->field_4, object2->field_4);
                }
                if (stricmp == 0) {
                    orLoad = exe::SoldierClass_GetOrLoad(soldierClass2);
                    if (orLoad) (*p).address = addressOf(orLoad);
                }
            }
            exe::function_480620(&local);
            child_03 = local.field_4.get();
        }
        ++value2;
    }
    Object_16* object3 = pointer<Object_16>(g_E188A8->sounds + 76);
    u32 value3 = 0u;
    Object_14 local2{};
    u8* p3{};
    bool leave{};
    SoldierClass* soldierClass3{};
    SoldierClass* soldierClass4{};
    u8* p4{};
    VehicleVisualClass* byName{};
    Object_18* child_42{};
    u8* child_54{};
    s32 value_4{};
    for (;;) {
        auto* child_E4 = self->field_E4.get();
        if (!child_E4 || value3 >= u32(self->field_E8 - s32(addressOf(child_E4)) >> 2)) return;
        ::game::checked::checkIndex<4>(advance(self, 0xE0), value3);
        auto* child_E42 = self->field_E4.get();
        auto* p5 = advance(child_E42, s32(value3 * 4));
        auto* result = exe::function_479BC0(*p5);
        auto* child_04 = object3->field_4->field_0.get();
        local2.field_4.address = addressOf(child_04);
        local2.field_0.address = addressOf(object3);
        for (;;) {
            child_42 = object3->field_4.get();
            ::game::checked::checkIteratorOwner(local2.field_0.address, addressOf(object3));
            if (child_04 == child_42) break;
            if (value >> 24 == 0u) {
                ::game::checked::checkIteratorNode(local2.field_0.address, addressOf(child_04));
                soldierClass3 = &child_04->field_C;
                ::game::checked::checkIterator(addressOf(child_04) != at<u32>(local2.field_0.address, 4));
                soldierClass4 = &child_04->field_14;
            }
            else {
                ::game::checked::checkIteratorNode(local2.field_0.address, addressOf(child_04));
                soldierClass3 = &child_04->field_14;
                ::game::checked::checkIterator(addressOf(child_04) != at<u32>(local2.field_0.address, 4));
                soldierClass4 = &child_04->field_C;
            }
            leave = false;
            do {
                value_4 = soldierClass3->field_4;
                child_54 = result->field_54.get();
                if (value_4 == 0) {
                    if (child_54) {
                        p3 = child_54 + 1;
                        for (;;) {
                            p4 = child_54 + 1;
                            if (*child_54 == 0) break;
                            child_54 = p4;
                        }
                        if (p4 != p3) {
                            exe::function_480620(&local2);
                            child_04 = local2.field_4.get();
                            leave = true;
                            break;
                        }
                    }
                }
                else if (!child_54) {
                    if (soldierClass3->field_0.get() != child_54) break;
                }
                else if (exe::stricmp(value_4, child_54) != 0) break;
                byName = exe::VehicleClassRegistry_FindByName(soldierClass4);
                if (byName) *p5 = exe::VehicleVisualClass_GetOrCreate(byName);
            } while (false);
            if (leave) continue;
            exe::function_480620(&local2);
            child_04 = local2.field_4.get();
        }
        ++value3;
    }
}

// 4879B0
void TrafficBounds_IsInView(TrafficBounds* self, Ref<Object_2>* to, Object_2* object) {
    const float x = self->field_74 + object->field_10;
    Object_24 local{};
    local.field_C = object->field_C + self->field_70;
    const float x2 = self->field_78 + object->field_14;
    local.field_10 = x;
    const float x3 = object->field_0 - self->field_70;
    local.field_14 = x2;
    const float x4 = object->field_4 - self->field_74;
    const float x5 = object->field_8 - self->field_78;
    local.field_0 = x3;
    local.field_4 = x4;
    local.field_8 = x5;
    if (!exe::Game_IsAabbInView(g_E188A8, &local)) {
        exe::QuadTree_CollectNodes(self, to, object);
        return;
    }
    exe::TrafficCellTree_UpdateVisibleCells(self, to, object);
}

// 4881F0
void Manager21D0_DeleteKind1And2Objects(Manager21D0* self) {
    auto* child_8 = self->field_8.get();
    auto* child_0 = child_8->field_10->field_0.get();
    const u32 owner = addressOf(child_8) + 12;
    for (;;) {
        auto* child_82 = self->field_8.get();
        auto* child_10 = child_82->field_10.get();
        ::game::checked::checkIteratorOwner(owner, addressOf(child_82) + 12);
        if (child_0 == child_10) return;
        ::game::checked::checkIteratorNode(owner, addressOf(child_0));
        auto* child_02 = child_0->field_0.get();
        ::game::checked::checkIteratorNode(owner, addressOf(child_0));
        if (child_0->field_8->field_4 == 2 ||
            (::game::checked::checkIterator(addressOf(child_0) != at<u32>(owner, 4)), child_0->field_8->field_4 == 1)) {
            ::game::checked::checkIterator(addressOf(child_0) != at<u32>(owner, 4));
            auto* child_83 = child_0->field_8.get();
            if (child_83) {
                callVirtual(child_83, 0, {1});
                child_0 = child_02;
                continue;
            }
        }
        child_0 = child_02;
    }
}

// 489760
void SceneNode_SetPositionAndInvalidate(Landscape* self, Vec3* position) {
    self->spatialOwner230 = position->x;
    self->spatialShapes = position->y;
    self->spatialShapeCount2dc = position->z;
    auto* sceneNode_48 = self->sceneNode_48.get();
    self->field_C8 = 0;
    self->field_10C = 0;
    while (sceneNode_48) {
        exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
        sceneNode_48 = sceneNode_48->sceneNode_44.get();
    }
}

// 4897B0
void SceneNode_SetMatrixAndInvalidate(Landscape* self, s32 arg1) {
    exe::Matrix_Copy4x4X87(&self->field_74, arg1);
    self->field_C8 = 0;
    self->field_10C = 0;
    auto* sceneNode_48 = self->sceneNode_48.get();
    while (sceneNode_48) {
        exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
        sceneNode_48 = sceneNode_48->sceneNode_44.get();
    }
}

// 489DD0
void ListNode_Destruct(ListNode* self) {
    self->table = kTable_ListNode;
    auto* warning = self->warning.get();
    if (warning) {
        exe::ListNode_RemoveChild(warning, self);
        self->warning.address = 0;
    }
    auto* object = &self->field_C;
    for (;;) {
        auto* child_4 = object->field_4.get();
        auto* child_0 = child_4->field_0.get();
        ::game::checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) {
            exe::function_485290(object);
            return;
        }
        auto* child_42 = object->field_4.get();
        auto* child_02 = child_42->field_0.get();
        ::game::checked::checkIterator(child_02 != child_42);
        auto* listNode_8 = child_02->listNode_8.get();
        if (listNode_8) callVirtual(listNode_8, 0, {1});
    }
}

// 48A5A0
void TrafficRuntime_KillAllMembers(TrafficRuntime* self) {
    if (self->field_6C.field_8 != 0) {
        auto* object = &self->field_6C;
        auto* child_0 = self->field_6C.field_4->field_0.get();
        for (;;) {
            auto* child_4 = object->field_4.get();
            if (child_0 == child_4) break;
            // 48A5CA 48A5E3 48A5F7 48A608: the exe's checked list iterator; dereferencing the list head (end()) stops the game (_invalid_parameter_noinfo).
            // The head is read again after every call: a member that the kill takes out of the list ends the walk there (gate1095: C++-only frees in 4A6510 / 4A67C0)
            const auto atEnd = [&] { if (child_0 == object->field_4.get()) call(::game::exe::fn::crt::invalidParameter, 0); };
            atEnd();
            callVirtual(child_0->missionEntity_8.get(), 69, {0});
            atEnd();
            exe::MissionEntity_Kill(child_0->missionEntity_8, 2);
            atEnd();
            child_0->missionEntity_8.address = 0;
            atEnd();
            child_0 = child_0->field_0.get();
        }
        auto* child_42 = object->field_4.get();
        auto* child_02 = child_42->field_0.get();
        child_42->field_0.address = addressOf(child_42);
        auto* child_43 = object->field_4.get();
        child_43->field_4.address = addressOf(child_43);
        object->field_8 = 0;
        if (child_02 != object->field_4.get()) {
            for (;;) {
                auto* child_03 = child_02->field_0.get();
                exe::free(child_02);
                if (child_03 == object->field_4.get()) break;
                child_02 = child_03;
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_QuadTree_ResetCell), "auto_scene", "QuadTree_ResetCell", GAME_MEMBER(QuadTree_ResetCell)},
    {EXE_ROW(fn::other::BSP_QuadTree_CollectNodes), "auto_scene", "QuadTree_CollectNodes", GAME_MEMBER(QuadTree_CollectNodes)},
    {EXE_ROW(fn::other::BSP_ListNode_RemoveChild), "auto_scene", "ListNode_RemoveChild", GAME_MEMBER(ListNode_RemoveChild)},
    {EXE_ROW(fn::other::BSP_ClassEntity37_DestructBase), "auto_scene", "ClassEntity37_DestructBase", GAME_MEMBER(ClassEntity37_DestructBase)},
    {EXE_ROW(fn::other::BSP_SceneTrafficRuntime_RemapSideTemplates), "auto_scene", "SceneTrafficRuntime_RemapSideTemplates", GAME_MEMBER(SceneTrafficRuntime_RemapSideTemplates)},
    {EXE_ROW(fn::scene::trafficCell), "auto_scene", "TrafficBounds_IsInView", GAME_MEMBER(TrafficBounds_IsInView)},
    {EXE_ROW(fn::other::BSP_Manager21D0_DeleteKind1And2Objects), "auto_scene", "Manager21D0_DeleteKind1And2Objects", GAME_MEMBER(Manager21D0_DeleteKind1And2Objects)},
    {EXE_ROW(fn::planes::setPlace), "auto_scene", "SceneNode_SetPositionAndInvalidate", GAME_MEMBER(SceneNode_SetPositionAndInvalidate)},
    {EXE_ROW(fn::scene::SceneNode_SetMatrixAndInvalidate), "auto_scene", "SceneNode_SetMatrixAndInvalidate", GAME_MEMBER(SceneNode_SetMatrixAndInvalidate)},
    {EXE_ROW(fn::other::BSP_ListNode_Destruct), "auto_scene", "ListNode_Destruct", GAME_MEMBER(ListNode_Destruct)},
    {EXE_ROW(fn::other::BSP_TrafficRuntime_KillAllMembers), "auto_scene", "TrafficRuntime_KillAllMembers", GAME_MEMBER(TrafficRuntime_KillAllMembers)},
};
extern "C" const x32::Fn k3a_00484A10 = GAME_MEMBER(QuadTree_ResetCell); extern "C" void k3_00484A10(x32::Cpu& c) { k3a_00484A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00484AE0 = GAME_MEMBER(QuadTree_CollectNodes); extern "C" void k3_00484AE0(x32::Cpu& c) { k3a_00484AE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004872D0 = GAME_MEMBER(ListNode_RemoveChild); extern "C" void k3_004872D0(x32::Cpu& c) { k3a_004872D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00487470 = GAME_MEMBER(SceneTrafficRuntime_RemapSideTemplates); extern "C" void k3_00487470(x32::Cpu& c) { k3a_00487470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004879B0 = GAME_MEMBER(TrafficBounds_IsInView); extern "C" void k3_004879B0(x32::Cpu& c) { k3a_004879B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004881F0 = GAME_MEMBER(Manager21D0_DeleteKind1And2Objects); extern "C" void k3_004881F0(x32::Cpu& c) { k3a_004881F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00489DD0 = GAME_MEMBER(ListNode_Destruct); extern "C" void k3_00489DD0(x32::Cpu& c) { k3a_00489DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048A5A0 = GAME_MEMBER(TrafficRuntime_KillAllMembers); extern "C" void k3_0048A5A0(x32::Cpu& c) { k3a_0048A5A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
