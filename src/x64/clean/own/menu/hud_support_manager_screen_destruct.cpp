// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hud_support_manager_screen_destruct_calls.h"

namespace game::menu_hud_support_manager_screen_destruct {
namespace {
// a list is a ring of nodes: all of them are freed, the end node last
template <class Node> void freeList(Ref<Node>& end, s32& count) {
    auto* node = end->field_0.get();
    end->field_0 = end;
    end->field_4 = end;
    count = 0;
    while (node != end.get()) {
        auto* next = node->field_0.get();
        exe::free(node);
        node = next;
    }
    exe::free(end);
}

// 672660
// to polish: long
void HudSupportManagerScreen_Destruct(HudSupportManagerScreen* self) {
    Object_9 local{};
    local.hudSupportManagerScreen_8.address = addressOf(self);
    self->record = game::exe::var::rdata::rdata_CF6B44;
    auto* callbackOwner_0 = self->allSites.callbackOwner_4->callbackOwner_0.get();
    for (;;) {
        local.callbackOwner_4.address = self->allSites.callbackOwner_4.address;
        if (callbackOwner_0 == local.callbackOwner_4.get()) break;
        auto* child_18 = callbackOwner_0->field_18.get();
        if (child_18) callVirtual(child_18, 1, {1});
        callbackOwner_0 = callbackOwner_0->callbackOwner_0.get();
    }
    auto* callbackOwner_02 = self->markers.callbackOwner_4->callbackOwner_0.get();
    auto* callbackOwner = &self->markers;
    local.callbackOwner_0.address = addressOf(callbackOwner);
    local.callbackOwner_4.address = addressOf(callbackOwner_02);
    for (;;) {
        auto* callbackOwner_4 = callbackOwner->callbackOwner_4.get();
        if (local.callbackOwner_4.get() == callbackOwner_4) break;
        auto* child_10 = local.callbackOwner_4->field_10.get();
        if (child_10) callVirtual(child_10, 1, {1});
        exe::function_654650(&local);
    }
    auto* object = &self->section;
    s32 value = 4;
    for (;;) {
        Object_12* object2 = pointer<Object_12>(at<s32>(object, -48));
        if (object2) callVirtual(object2, 1, {1});
        auto* child_0 = object->field_0.get();
        if (child_0) callVirtual(child_0, 1, {1});
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* callbackOwner_42 = self->field_42C.callbackOwner_4.get();
    auto* callbackOwner_43 = callbackOwner_42->callbackOwner_4.get();
    const s32 value3 = part<u8>(callbackOwner_43->observer_14, 1);
    auto* object3 = &self->field_42C;
    local.callbackOwner_0.address = addressOf(callbackOwner_43);
    if (value3 == 0) {
        s32 value4{};
        do {
            exe::function_659850(object3, callbackOwner_43->callbackOwner_8);
            callbackOwner_43 = callbackOwner_43->callbackOwner_0.get();
            exe::free(local.callbackOwner_0);
            value4 = part<u8>(callbackOwner_43->observer_14, 1);
            local.callbackOwner_0.address = addressOf(callbackOwner_43);
        } while (value4 == 0);
    }
    auto* callbackOwner_44 = object3->callbackOwner_4.get();
    callbackOwner_44->callbackOwner_4.address = addressOf(callbackOwner_44);
    auto* callbackOwner_45 = object3->callbackOwner_4.get();
    object3->field_8 = 0;
    callbackOwner_45->callbackOwner_0.address = addressOf(callbackOwner_45);
    auto* callbackOwner_46 = object3->callbackOwner_4.get();
    callbackOwner_46->callbackOwner_8.address = addressOf(callbackOwner_46);
    auto* orCreate = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->panel);
    auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate2, self->field_78);
    auto* callbackOwner_47 = object3->callbackOwner_4.get();
    exe::function_6647B0(object3, &local, object3, callbackOwner_47->callbackOwner_0, object3, callbackOwner_47);
    exe::free(object3->callbackOwner_4);
    object3->callbackOwner_4.address = 0;
    object3->field_8 = 0;
    s32* child_28 = pointer<s32>(self->markers.field_28);
    auto* object4 = as<Object_15>(&self->markers.field_24);
    exe::STL_MissionScalarTree_EraseRange(object4, &local, object4, *child_28, object4, child_28);
    exe::free(object4->field_4);
    object4->field_4.address = 0;
    object4->field_8 = 0;
    s32* p = pointer<s32>(at<s32>(&self->markers, 28));
    auto* object5 = as<Object_16>(&self->markers.field_18);
    exe::STL_MissionScalarTree_EraseRange(object5, &local, object5, *p, object5, p);
    exe::free(object5->field_4);
    object5->field_4.address = 0;
    object5->field_8 = 0;
    auto* child_102 = as<s32>(self->markers.field_10.get());
    auto* object6 = as<Object_17>(advance(&self->markers, 12));
    exe::function_66DBC0(object6, &local, object6, *child_102, object6, child_102);
    exe::free(object6->field_4);
    object6->field_4.address = 0;
    object6->field_8 = 0;
    auto* callbackOwner_48 = callbackOwner->callbackOwner_4.get();
    exe::function_663370(callbackOwner, &local, callbackOwner, callbackOwner_48->callbackOwner_0, callbackOwner, callbackOwner_48);
    exe::free(callbackOwner->callbackOwner_4);
    callbackOwner->callbackOwner_4.address = 0;
    callbackOwner->callbackOwner_8.address = 0;
    freeList(self->field_3F0, self->field_3F4);
    self->field_3F0.address = 0;
    freeList(self->field_3E4, self->field_3E8);
    self->field_3E4.address = 0;
    freeList(self->field_3C8, self->field_3CC);
    self->field_3C8.address = 0;
    freeList(self->field_3BC, self->field_3C0);
    self->field_3BC.address = 0;
    freeList(self->field_3B0, self->field_3B4);
    self->field_3B0.address = 0;
    freeList(self->field_398, self->field_39C);
    self->field_398.address = 0;
    freeList(self->field_38C, self->field_390);
    self->field_38C.address = 0;
    freeList(self->field_380, self->field_384);
    self->field_380.address = 0;
    freeList(self->field_374, self->field_378);
    self->field_374.address = 0;
    freeList(self->field_360, self->field_364);
    auto* object7 = &self->sites;
    self->field_360.address = 0;
    exe::STL_List_ClearNested(object7);
    exe::free(object7->field_4);
    object7->field_4 = 0;
    auto* object8 = &self->allSites;
    exe::STL_List_ClearNested(object8);
    exe::free(object8->callbackOwner_4);
    object8->callbackOwner_4.address = 0;
    freeList(self->field_2F4, self->field_2F8);
    self->field_2F4.address = 0;
    freeList(self->field_2E8, self->field_2EC);
    self->field_2E8.address = 0;
    freeList(self->field_280, self->field_284);
    self->field_280.address = 0;
    freeList(self->field_274, self->field_278);
    auto* callbackOwner2 = advance(&self->field_208, 28);
    self->field_274.address = 0;
    local.callbackOwner_0.address = addressOf(callbackOwner2);
    callbackOwner2->callbackOwner_0.address = addressOf(pointer<CallbackOwner>(game::exe::var::rdata::rdata_CF6544));
    auto* callbackOwner3 = advance(callbackOwner2, 52);
    callbackOwner3->callbackOwner_0.address = addressOf(pointer<CallbackOwner>(game::exe::var::rdata::interfaceRequestVtable));
    auto* observer_14 = callbackOwner3->observer_14.get();
    if (observer_14) exe::Observer_UnregisterPair(observer_14, callbackOwner3);
    exe::CallbackOwner_Destroy(callbackOwner3);
    if (callbackOwner2->field_28 >= 16u) exe::free(callbackOwner2->observer_14);
    callbackOwner2->field_28 = 15u;
    callbackOwner2->field_24 = 0;
    part<u8>(callbackOwner2->observer_14, 0) = 0;
    auto* callbackOwner4 = &self->field_208;
    local.callbackOwner_0.address = addressOf(callbackOwner4);
    callbackOwner4->callbackOwner_0.address = addressOf(pointer<CallbackOwner>(game::exe::vtable::EntityWatcher));
    auto* observer_142 = callbackOwner4->observer_14.get();
    if (observer_142) exe::Observer_UnregisterPair(observer_142, callbackOwner4);
    exe::CallbackOwner_Destroy(callbackOwner4);
    freeList(self->field_1FC, self->field_200);
    self->field_1FC.address = 0;
    freeList(self->field_1F0, self->field_1F4);
    self->field_1F0.address = 0;
    freeList(self->field_160, self->field_164);
    auto* object9 = &self->field_50;
    self->field_160.address = 0;
    auto* child_4 = object9->field_4.get();
    exe::function_6641B0(object9, &local, object9, *child_4, object9, child_4);
    exe::free(object9->field_4);
    object9->field_4.address = 0;
    object9->field_8 = 0;
    auto* child_42 = self->field_40.field_4.get();
    auto* object10 = &self->field_40;
    exe::function_66FDD0(object10, &local, object10, *child_42, object10, child_42);
    exe::free(object10->field_4);
    object10->field_4.address = 0;
    object10->field_8 = 0;
    freeList(self->field_38, self->field_3C);

    self->field_38.address = 0;
    auto* child_2C = self->field_2C.get();
    if (child_2C) {
        letGo(child_2C);
        self->field_2C.address = 0;
    }
    auto* child_282 = self->field_28.get();
    if (child_282) {
        letGo(child_282);
        self->field_28.address = 0;
    }
    auto* child_24 = self->field_24.get();
    if (child_24) {
        letGo(child_24);
        self->field_24.address = 0;
    }
    auto* child_20 = self->field_20.get();
    if (child_20) {
        letGo(child_20);
        self->field_20.address = 0;
    }
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        letGo(child_1C);
        self->field_1C.address = 0;
    }
    auto* child_182 = self->field_18.get();
    if (child_182) {
        letGo(child_182);
        self->field_18.address = 0;
    }
    auto* child_14 = self->field_14.get();
    if (child_14) {
        letGo(child_14);
        self->field_14.address = 0;
    }
    auto* child_103 = self->field_10.get();
    if (child_103) {
        letGo(child_103);
        self->field_10.address = 0;
    }
    exe::FrontEndScreen_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudSupportManagerScreen_Destruct), "menu_hud_support_manager_screen_destruct", "HudSupportManagerScreen_Destruct", GAME_MEMBER(HudSupportManagerScreen_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
