// xmenu524000e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu524000e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu524000e {
namespace {
// 524000
Object_2* TMPL_ObserverHandle_CopyRange(Object_1* object, Object_1* object2, Object_2* object3) {
    for (; object != object2; ++object) {
        auto* observer_14 = object->observer_14.get();
        Observer* observer = pointer<Observer>(part<s32>(object3->items_0, 20));
        if (observer != observer_14) {
            if (observer) exe::Observer_UnregisterPair(observer, object3);
            part<s32>(object3->items_0, 20) = addressOf(observer_14);
            if (observer_14) exe::Observer_RegisterPair(observer_14, object3);
        }
        object3 = advance(object3, 24);
    }
    return object3;
}

// 5240E0
// to polish: 4 places without a name
Object_2* TMPL_ObserverHandle_CopyBackward(Object_4* object, Object_4* object2, Object_2* object3) {
    if (object != object2) {
        do {
            Observer* observer = pointer<Observer>(at<s32>(object2, -4));
            Observer* observer2 = pointer<Observer>(at<s32>(object3, -4));
            object2 += -6;
            object3 = advance(object3, -24);
            if (observer2 != observer) {
                if (observer2) exe::Observer_UnregisterPair(observer2, object3);
                part<s32>(object3->items_0, 20) = addressOf(observer);
                if (observer) exe::Observer_RegisterPair(observer, object3);
            }
        } while (object2 != object);
    }
    return object3;
}

// 5241D0
bool HudUnitPickScreen_IssueCommandToTarget(HudUnitPickScreen* self, s32 arg1) {
    auto* entity = g_E188D8.get();
    if (!entity || arg1 == 0) return false;
    SessionMessage sessionMessage{};
    if (g_E188A8->field_19C4 != 0) {
        exe::SessionMessage_ConstructBase(&sessionMessage, 87);
        sessionMessage.name = 0;
        sessionMessage.field_1A = 0;
        sessionMessage.field_4 = 1;
        sessionMessage.direction = 0;
        at<s32>(&sessionMessage, 0) = kTable_SessionMessage87;
        exe::Session_RouteMessage(callVirtual<Session*>(g_E188D8.get(), 79), &sessionMessage, 0, 0);
        entity = g_E188D8.get();
    }
    const s32 value_B0 = self->field_B0;
    if (value_B0 != 0) {
        auto* fromEntity = exe::CommandTarget_FromEntity(&sessionMessage, value_B0, 0);
        exe::Entity_IssueCommand(g_E188D8, arg1, fromEntity, 0);
        auto* controlledVehicle = exe::Game_GetControlledVehicle();
        if (controlledVehicle && callVirtual<bool>(controlledVehicle, 23, {15})) {
            exe::Plane_SetPilotCommandLastTime(controlledVehicle, g_E188A8->field_18EC, g_F876A4);
        }
        return true;
    }
    auto* object_11 = g_E198C4.get();
    const float x_F0 = object_11->field_F0;
    const float x_F8 = object_11->field_F8;
    if (object_11->field_FC == 0) {
        SessionMessage sessionMessage2{};
        sessionMessage2.mode = g_F87574;
        sessionMessage2.source = g_F87578;
        sessionMessage2.kind = g_F8757C;
        sessionMessage2.vtable = 0;
        sessionMessage2.field_4 = 0;
        part<u8>(sessionMessage2.vtable, 0) = 0;
        sessionMessage2.shipyardLaunch7a = 0;
        sessionMessage2.sender = 0.0f;
        exe::Entity_IssueCommand(entity, arg1, &sessionMessage2, 0);
        return true;
    }
    Entity* entity2{};
    if (entity->worldIsFresh == 0) {
        exe::EntityPose_RefreshWorld(entity, object_11);
        entity2 = g_E188D8.get();
    }
    else {
        entity2 = entity;
    }
    float x_100 = entity->field_100;
    if (callVirtual<bool>(entity2, 23 /* IsKindOf */, {24})) {
        auto* singleton = exe::GameTuning_GetSingleton(0);
        x_100 = singleton->field_210 - 3e+02f;
    }
    sessionMessage.mode = x_F0;
    sessionMessage.source = x_100;
    sessionMessage.vtable = 0;
    sessionMessage.kind = x_F8;
    part<u8>(sessionMessage.vtable, 1) = 1;
    sessionMessage.field_4 = 0;
    part<u8>(sessionMessage.vtable, 0) = 0;
    sessionMessage.shipyardLaunch7a = 0;
    sessionMessage.sender = 0.0f;
    exe::Entity_IssueCommand(g_E188D8, arg1, &sessionMessage, 0);
    return true;
}

// 524560
void TMPL_ObserverHandle_DestroyRange(Object_13* object, Object_13* object2) {
    for (; object != object2; object += 6) callVirtual(object, 0, {0});
}

// 524590
void TMPL_ObserverHandleVector_Tidy(Object_14* self) {
    auto* child_4 = self->field_4.get();
    if (child_4) {
        auto* child_8 = self->field_8.get();
        for (; child_4 != child_8; child_4 += 6) callVirtual(child_4, 0, {0});
        exe::free(self->field_4);
    }
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C = 0;
}

// 524690
void TMPL_ObserverHandle_FillRange(Object_2* object, Object_2* object2, Object_16* object3) {
    for (; object != object2; object = advance(object, 24)) {
        auto* observer_14 = object3->observer_14.get();
        Observer* observer = pointer<Observer>(part<s32>(object->items_0, 20));
        if (observer != observer_14) {
            if (observer) exe::Observer_UnregisterPair(observer, object);
            part<s32>(object->items_0, 20) = addressOf(observer_14);
            if (observer_14) exe::Observer_RegisterPair(observer_14, object);
        }
    }
}

// 524770
s32 TMPL_ObserverHandle_CopyBackwardRet(Object_4* object, Object_4* object2, Object_2* object3) {
    exe::TMPL_ObserverHandle_CopyBackward(object, object2, object3);
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 24;
    return s32(addressOf(object3)) - value * 24;
}

// 5247D0
// to polish: 5 places without a name
void TMPL_PtrFloatHeap_SortHeap(Object_17* self, s32 extra) {
    for (s32 i = extra - s32(addressOf(self)); i >> 3 > 1; i -= 8) {
        const s32 value = at<s32>(self, i + -4);
        const s32 value2 = at<s32>(self, i + -8);
        at<s32>(self, i + -8) = self->field_0;
        at<s32>(self, i + -4) = self->field_4;
        exe::TMPL_PtrFloatHeap_AdjustHeap(self, 0, i - 8 >> 3, value2, value);
    }
}

// 524820
ObserverHandle* TMPL_ObserverHandle_UninitCopy(ObserverHandleDerived* self, ObserverHandleDerived* observerHandleDerived, ObserverHandle* observerHandle, u32, u32, u32) {
    for (;;) {
        if (self == observerHandleDerived) return observerHandle;
        if (observerHandle) {
            exe::ObserverHandle_Construct(observerHandle, self);
            observerHandle->vtable = kTable_ObserverHandleDerived;
        }
        observerHandle = advance(observerHandle, 24);
        self = advance(self, 24);
    }
}

// 5249F0
void* function_5249F0(Object_1* object, Object_1* object2, Object_2* object3) {
    exe::TMPL_ObserverHandle_CopyRange(object, object2, object3);
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 24;
    return as<void>(advance(object3, value * 24));
}

// 524A90
void TMPL_ObserverHandle_UninitFillN(ObserverHandleDerived* self, s32 extra, ObserverHandleDerived* observerHandleDerived, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) {
            exe::ObserverHandle_Construct(self, observerHandleDerived);
            self->field_0 = kTable_ObserverHandleDerived;
        }
        --extra;
        self = advance(self, 24);
    }
}

// 524BA0
void Unknown_VtCECCF8_Destruct(Unknown* self) {
    self->vtable = kTable_Unknown;
    self->field_8.field_0 = kText_MR;
    self->field_18.field_0 = kText__0MR;
    exe::TMPL_NodeList_Clear(&self->field_3C);
    const s32 cursor = self->cursor;
    self->field_48 = 0;
    if (cursor != 0) {
        as<String>(pointer<void>(cursor + 16))->destroy();
        exe::free(cursor);
    }
    auto* object = &self->sounds;
    auto* object2 = pointer<Object_24>(0x2);
    Object_24* object3{};
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            letGo(child_0);
            object->field_0.address = 0;
        }
        object->field_0.address = 0;
        object = advance(object, 4);
        object3 = advance(object2, -1);
        if (object2 == pointer<Object_24>(0x1)) break;
        object2 = object3;
    }
    exe::destroyArray(&self->sounds, 4, 2, kFunction_RefCountedPointerSlot_Destroy);
    auto* child_C8 = self->field_C8.get();
    if (child_C8 != object3) {
        auto* child_CC = self->field_CC.get();
        for (; child_C8 != child_CC; child_C8 += 6) callVirtual(child_C8, 0, {object3});
        exe::free(self->field_C8);
    }
    self->field_C8.address = addressOf(object3);
    self->field_CC.address = addressOf(object3);
    self->field_D0.address = addressOf(object3);
    exe::TMPL_NodeList_Clear(&self->field_3C);
    exe::CallbackOwner_Destroy(&self->field_18);
    exe::ObserverEndpoint_Destruct(&self->field_8);
    exe::FrontEndScreen_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::TMPL_ObserverHandle_CopyRange_00524000), "auto_menu", "TMPL_ObserverHandle_CopyRange", GAME_CDECL(TMPL_ObserverHandle_CopyRange)},
    {EXE_ROW(fn::other::TMPL_ObserverHandle_CopyBackward_005240e0), "auto_menu", "TMPL_ObserverHandle_CopyBackward", GAME_CDECL(TMPL_ObserverHandle_CopyBackward)},
    {EXE_ROW(fn::ai::BSP_HudUnitPickScreen_IssueCommandToTarget), "auto_menu", "HudUnitPickScreen_IssueCommandToTarget", GAME_MEMBER(HudUnitPickScreen_IssueCommandToTarget)},
    {EXE_ROW(fn::other::TMPL_ObserverHandle_DestroyRange_00524560), "auto_menu", "TMPL_ObserverHandle_DestroyRange", GAME_STDCALL(TMPL_ObserverHandle_DestroyRange)},
    {EXE_ROW(fn::menu::TMPL_ObserverHandleVector_Tidy), "auto_menu", "TMPL_ObserverHandleVector_Tidy", GAME_MEMBER(TMPL_ObserverHandleVector_Tidy)},
    {EXE_ROW(fn::other::TMPL_ObserverHandle_FillRange_00524690), "auto_menu", "TMPL_ObserverHandle_FillRange", GAME_CDECL(TMPL_ObserverHandle_FillRange)},
    {EXE_ROW(fn::menu::TMPL_ObserverHandle_CopyBackwardRet), "auto_menu", "TMPL_ObserverHandle_CopyBackwardRet", GAME_CDECL(TMPL_ObserverHandle_CopyBackwardRet)},
    {EXE_ROW(fn::other::TMPL_PtrFloatHeap_SortHeap_005247d0), "auto_menu", "TMPL_PtrFloatHeap_SortHeap", GAME_REGISTERS(TMPL_PtrFloatHeap_SortHeap)},
    {EXE_ROW(fn::app::TMPL_ObserverHandle_UninitCopy_00524820), "auto_menu", "TMPL_ObserverHandle_UninitCopy", GAME_REGISTERS(TMPL_ObserverHandle_UninitCopy)},
    {EXE_ROW(fn::menu::fn_5249F0), "auto_menu", "function_5249F0", GAME_CDECL(function_5249F0)},
    {EXE_ROW(fn::app::TMPL_ObserverHandle_UninitFillN_00524a90), "auto_menu", "TMPL_ObserverHandle_UninitFillN", GAME_REGISTERS(TMPL_ObserverHandle_UninitFillN)},
    {EXE_ROW(fn::menu::Unknown_VtCECCF8_Destruct), "auto_menu", "Unknown_VtCECCF8_Destruct", GAME_MEMBER(Unknown_VtCECCF8_Destruct)},
};
extern "C" const x32::Fn k3a_00524000 = GAME_CDECL(TMPL_ObserverHandle_CopyRange); extern "C" void k3_00524000(x32::Cpu& c) { k3a_00524000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005240E0 = GAME_CDECL(TMPL_ObserverHandle_CopyBackward); extern "C" void k3_005240E0(x32::Cpu& c) { k3a_005240E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00524560 = GAME_STDCALL(TMPL_ObserverHandle_DestroyRange); extern "C" void k3_00524560(x32::Cpu& c) { k3a_00524560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00524690 = GAME_CDECL(TMPL_ObserverHandle_FillRange); extern "C" void k3_00524690(x32::Cpu& c) { k3a_00524690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005247D0 = GAME_REGISTERS(TMPL_PtrFloatHeap_SortHeap); extern "C" void k3_005247D0(x32::Cpu& c) { k3a_005247D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00524820 = GAME_REGISTERS(TMPL_ObserverHandle_UninitCopy); extern "C" void k3_00524820(x32::Cpu& c) { k3a_00524820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005249F0 = GAME_CDECL(function_5249F0); extern "C" void k3_005249F0(x32::Cpu& c) { k3a_005249F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00524A90 = GAME_REGISTERS(TMPL_ObserverHandle_UninitFillN); extern "C" void k3_00524A90(x32::Cpu& c) { k3a_00524A90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
