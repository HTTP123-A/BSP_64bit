// xscene8dfc00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene8dfc00e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene8dfc00e {
namespace {
// 8DFC00
void ObjectiveSet_RemoveUnitExpandingGroups(ObjectiveSet* self, void* to, Shipyard* shipyard) {
    auto* object_7 = g_E188A8.get();
    struct { Object_5 part; u8 rest[32]; } local_{};
    Object_5& local = local_.part;
    if (object_7->field_1FE4 == 1) {
        const s32 value_50 = object_7->items_18CC[self->side]->field_50;
        if (value_50 != 0) {
            const s32 result = exe::SessionMessage58_ConstructObjRemoveEntity(&local.field_10, to, shipyard);
            auto* object_72 = g_E188A8.get();
            const s32 value_502 = object_72->items_18CC[self->side]->field_50;
            exe::Session_SendMessageToNonlocalPeer(&object_72->field_1EF0, value_502, result);
            exe::SessionMessage58_Destroy(&local.field_10);
        }
    }
    if (callVirtual<bool>(shipyard, 23, {5})) {
        exe::ObjectiveSet_RemoveUnitFromNamedObjective(self, to, shipyard);
        return;
    }
    if (callVirtual<bool>(shipyard, 23, {24})) {
        if (shipyard->field_3CC <= 0) return;
        auto* object = &shipyard->field_3D0;
        s32 value = 0;
        for (;;) {
            auto* shipyard2 = u32(value) > 4u ? nullptr : object->shipyard_0.get();
            exe::ObjectiveSet_RemoveUnitFromNamedObjective(self, to, shipyard2);
            ++value;
            object = advance(object, 4);
            if (value >= shipyard->field_3CC) return;
        }
    }
    if (callVirtual<bool>(shipyard, 23, {26})) {
        auto* child_4 = shipyard->field_394.field_4.get();
        auto* object2 = &shipyard->field_394;
        ::game::checked::checkIteratorRange(addressOf(child_4), object2->field_8.address);
        for (;;) {
            auto* child_8 = object2->field_8.get();
            ::game::checked::checkIteratorRange(object2->field_4.address, addressOf(child_8));
            ::game::checked::checkIterator(addressOf(object2) == addressOf(object2));
            if (child_4 == child_8) return;
            ::game::checked::checkIterator(addressOf(child_4) < object2->field_8.address);
            exe::ObjectiveSet_RemoveUnitFromNamedObjective(self, to, child_4->shipyard_0);
            ::game::checked::checkIterator(addressOf(child_4) < object2->field_8.address);
            child_4 = advance(child_4, 4);
        }
    }
    Ref<Shipyard>* child_42{};
    if (!callVirtual<bool>(shipyard, 23, {69})) {
        if (!callVirtual<bool>(shipyard, 23, {70})) return;
        local.field_4.address = 0;
        local.field_8 = 0;
        local.field_C = 0;
        exe::Shipyard_CollectLiveHangarObjects(shipyard, &local);
        u32 value2 = 0u;
        for (;;) {
            child_42 = local.field_4.get();
            if (!child_42) return;
            if (value2 >= u32(local.field_8 - s32(addressOf(child_42)) >> 2)) break;
            exe::ObjectiveSet_RemoveUnitFromNamedObjective(self, to, child_42[s32(value2)]);
            ++value2;
        }
    }
    else {
        local.field_4.address = 0;
        local.field_8 = 0;
        local.field_C = 0;
        exe::MarkerGroupVector_Clear(shipyard, &local);
        u32 value3 = 0u;
        for (;;) {
            child_42 = local.field_4.get();
            if (!child_42) return;
            if (value3 >= u32(local.field_8 - s32(addressOf(child_42)) >> 2)) break;
            exe::ObjectiveSet_RemoveUnitFromNamedObjective(self, to, child_42[s32(value3)]);
            ++value3;
        }
    }
    exe::free(child_42);
}

// 8E00B0
void ObjectiveSync_ApplyObjRemoveEntity(ObjectiveSync* self, Object_12* object) {
    const s32 value_20 = object->field_20;
    Object_13* object_13{};
    s32 value{};
    if (value_20 >= g_F89A10) {
        value = value_20 - g_F89A60;
        object_13 = g_F89AA8.get();
    }
    else {
        value = value_20 - g_F89A0C;
        object_13 = g_F89A54.get();
    }
    exe::ObjectiveSet_RemoveUnitExpandingGroups(self, &object->field_18, at<s32>(object_13, value * 16 + 12));
}

// 8E2B40
Object_14* function_8E2B40(Object_14* object, Object_14* object2, Object_16* object3) {
    auto* allocate2 = as<Object_14>(allocate(28u));
    if (allocate2) allocate2->field_0.address = addressOf(object);
    auto* p = &allocate2->field_4;
    if (p) (*p).address = addressOf(object2);
    auto* object4 = &allocate2->field_8;
    if (!object4) return allocate2;
    object4->field_0 = object3->field_0;
    object4->mapPing_4.address = object3->mapPing_4.address;
    object4->field_8 = object3->field_8;
    object4->field_C = object3->field_C;
    object4->field_10 = object3->field_10;
    return allocate2;
}

// 8E2B90
MapPingList* MapPingList_Construct(MapPingList* self) {
    auto* object = &self->field_4;
    self->field_0 = kTable_MapPingList;
    object->field_4 = exe::function_8E28F0();
    object->field_8 = 0;
    return self;
}

// 8E2BC0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_8E2BC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    ecx = esi + 4;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D16168;
    enter(c, entry - 4, game::exe::fn::other::fn_8E2910, game::exe::fn::scene::function_8E2BC0 + 0x11);
    if ((part<u8>(arg1, 0) & 1) == 0) goto at8E2BE1;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::scene::function_8E2BC0 + 0x1E);  // _free
at8E2BE1:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}


// 8E2D60
void function_8E2D60(Length_error_std* self, Object_16* valPtr) {
    auto* child_4 = self->field_4.get();
    auto* result = exe::function_8E2B40(child_4, child_4->field_4, valPtr);
    exe::function_8E2C80(self, 1);
    child_4->field_4.address = addressOf(result);
    result->field_4->field_0.address = addressOf(result);
}

// 8E2DA0
void MapPing_HandleReceived(MapPing* self) {
    auto* object_7 = g_E188A8.get();
    if (object_7->field_1FE4 == 1) {
        exe::function_76A9F0(&object_7->field_1EF0, self, 0);
        object_7 = g_E188A8.get();
    }
    if (object_7->field_21C8) {
        const s32 value_18CC = object_7->items_18CC[8].address;
        if (value_18CC >= 0 && value_18CC <= 7) {
            const s32 value_18 = self->field_18;
            const s32 value_28 = object_7->items_18CC[value_18]->field_28;
            if (object_7->items_18CC[value_18CC]->field_28 == value_28) {
                const float x_20 = self->field_20;
                const float x_24 = self->field_24;
                Object_16 local{};
                local.field_0 = value_18;
                local.mapPing_4.address = self->mapPing_1C.address;
                local.field_10 = g_F876A4 + 8.0f;
                auto* length_error_std = &object_7->field_21C8->field_4;
                local.field_8 = x_20;
                local.field_C = x_24;
                exe::function_8E2D60(length_error_std, &local);
                exe::SoundRequestQueue_GetSingleton(0)->field_1A = 1;
            }
        }
    }
}

// 8E2E50
void MapPing_AddLocal(MapPing* self, float x, float y) {
    auto* object_7 = g_E188A8.get();
    const s32 value_18CC = object_7->items_18CC[8].address;
    Object_16 local{};
    local.field_10 = g_F876A4 + 8.0f;
    auto* child_21C8 = object_7->field_21C8.get();
    auto* child_4 = child_21C8->field_4.field_4.get();
    local.mapPing_4.address = addressOf(self);
    auto* child_42 = child_4->field_4.get();
    local.field_8 = x;
    local.field_0 = value_18CC;
    local.field_C = y;
    auto* result = exe::function_8E2B40(child_4, child_42, &local);
    exe::function_8E2C80(&child_21C8->field_4, 1);
    child_4->field_4.address = addressOf(result);
    result->field_4->field_0.address = addressOf(result);
    exe::SoundRequestQueue_GetSingleton(0)->field_1A = 1;
}

// 8E35D0
CommandBuildingPowerupBinding* CommandBuildingPowerupBinding_Construct(CommandBuildingPowerupBinding* self, s32 arg1) {
    self->field_0 = kTable_CommandBuildingPowerupBinding;
    self->field_4 = arg1;
    self->field_8 = 0;
    return self;
}

// 8E4070
void function_8E4070(Object_24* self) {
    ::game::checked::checkIterator(at<u32>(self, 0) != 0);
    auto* child_4 = self->field_4.get();
    if (child_4->field_F9 != 0) {
        auto* child_8 = child_4->field_8.get();
        self->field_4.address = addressOf(child_8);
        if (child_8->field_F9 == 0) return;
        return;
    }
    auto* child_0 = child_4->field_0.get();
    if (child_0->field_F9 == 0) {
        auto* child_82 = child_0->field_8.get();
        if (child_82->field_F9 == 0) {
            for (;;) {
                auto* child_83 = child_82->field_8.get();
                if (child_83->field_F9 != 0) break;
                child_82 = child_83;
            }
        }
        else {
            child_82 = child_0;
        }
        self->field_4.address = addressOf(child_82);
        return;
    }
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_F9 == 0) {
        while (self->field_4.get() == child_42->field_0.get()) {
            self->field_4.address = addressOf(child_42);
            child_42 = child_42->field_4.get();
            if (child_42->field_F9 != 0) break;
        }
    }
    if (self->field_4->field_F9 != 0) return;
    self->field_4.address = addressOf(child_42);
}

// 8E4110
void function_8E4110(Object_26* self) {
    ::game::checked::checkIterator(at<u32>(self, 0) != 0);
    auto* child_4 = self->field_4.get();
    if (child_4->field_F9 != 0) return;
    auto* child_8 = child_4->field_8.get();
    if (child_8->field_F9 != 0) {
        auto* child_42 = child_4->field_4.get();
        if (child_42->field_F9 == 0) {
            while (self->field_4.get() == child_42->field_8.get()) {
                self->field_4.address = addressOf(child_42);
                child_42 = child_42->field_4.get();
                if (child_42->field_F9 != 0) break;
            }
        }
        self->field_4.address = addressOf(child_42);
        return;
    }
    auto* child_0 = child_8->field_0.get();
    if (child_0->field_F9 == 0) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            if (child_02->field_F9 != 0) break;
            child_0 = child_02;
        }
    }
    else {
        child_0 = child_8;
    }
    self->field_4.address = addressOf(child_0);
}

// 8E5ED0
s32 function_8E5ED0(Object_28* self) {
    auto* child_4 = self->field_4.get();
    const s32 value_4 = child_4->field_4;
    ::game::checked::checkIterator(u32(value_4) != addressOf(child_4));
    ::game::checked::checkIterator(u32(value_4) != self->field_4.address);
    return value_4 + 8;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::removeUnitOrGroup), "auto_scene", "ObjectiveSet_RemoveUnitExpandingGroups", GAME_MEMBER(ObjectiveSet_RemoveUnitExpandingGroups)},
    {EXE_ROW(fn::mission::applyRemoveUnit), "auto_scene", "ObjectiveSync_ApplyObjRemoveEntity", GAME_MEMBER(ObjectiveSync_ApplyObjRemoveEntity)},
    {EXE_ROW(fn::scene::fn_8E2B40), "auto_scene", "function_8E2B40", GAME_STDCALL(function_8E2B40)},
    {EXE_ROW(fn::scene::MapPingList_Construct), "auto_scene", "MapPingList_Construct", GAME_MEMBER(MapPingList_Construct)},
    {EXE_ROW(fn::scene::function_8E2BC0), "auto_scene", "function_8E2BC0", enter_8E2BC0},
    {EXE_ROW(fn::scene::fn_8E2D60), "auto_scene", "function_8E2D60", GAME_MEMBER(function_8E2D60)},
    {EXE_ROW(fn::other::BSP_MapPing_HandleReceived), "auto_scene", "MapPing_HandleReceived", GAME_MEMBER(MapPing_HandleReceived)},
    {EXE_ROW(fn::mapPing::addLocal), "auto_scene", "MapPing_AddLocal", GAME_MEMBER(MapPing_AddLocal)},
    {EXE_ROW(fn::camera::BSP_CommandBuildingPowerupBinding_Construct), "auto_scene", "CommandBuildingPowerupBinding_Construct", GAME_MEMBER(CommandBuildingPowerupBinding_Construct)},
    {EXE_ROW(fn::scene::fn_8E4070), "auto_scene", "function_8E4070", GAME_MEMBER(function_8E4070)},
    {EXE_ROW(fn::scene::fn_8E4110), "auto_scene", "function_8E4110", GAME_MEMBER(function_8E4110)},
    {EXE_ROW(fn::scene::fn_8E5ED0), "auto_scene", "function_8E5ED0", GAME_MEMBER(function_8E5ED0)},
};
extern "C" const x32::Fn k3a_008DFC00 = GAME_MEMBER(ObjectiveSet_RemoveUnitExpandingGroups); extern "C" void k3_008DFC00(x32::Cpu& c) { k3a_008DFC00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E2B40 = GAME_STDCALL(function_8E2B40); extern "C" void k3_008E2B40(x32::Cpu& c) { k3a_008E2B40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E2D60 = GAME_MEMBER(function_8E2D60); extern "C" void k3_008E2D60(x32::Cpu& c) { k3a_008E2D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E2DA0 = GAME_MEMBER(MapPing_HandleReceived); extern "C" void k3_008E2DA0(x32::Cpu& c) { k3a_008E2DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E4070 = GAME_MEMBER(function_8E4070); extern "C" void k3_008E4070(x32::Cpu& c) { k3a_008E4070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E4110 = GAME_MEMBER(function_8E4110); extern "C" void k3_008E4110(x32::Cpu& c) { k3a_008E4110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E5ED0 = GAME_MEMBER(function_8E5ED0); extern "C" void k3_008E5ED0(x32::Cpu& c) { k3a_008E5ED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E35D0 = GAME_MEMBER(CommandBuildingPowerupBinding_Construct); extern "C" void k3_008E35D0(x32::Cpu& c) { k3a_008E35D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
