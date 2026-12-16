// xmenu529a30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu529a30e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu529a30e {
namespace {
// 529A30
// to polish: 17 places without a name, block left with break
void HudCounters_Relayout(HudCounters* self) {
    auto* object = &self->maxWaitUs;
    s32 value = 0;
    Object_3* child_0{};
    while (value < self->maxWaitUs.field_4) {
        do {
            if (!callVirtual<bool>(object->field_0->items_0[value]->root.get(), 14)) {
                child_0 = as<Object_3>(object->field_0->items_0[value].get());
                if (child_0->field_A5 == 0 && child_0->field_A6 == 0 && child_0->field_A8 == 0 && child_0->field_A7 == 0 && child_0->field_A9 == 0) {
                    exe::TMPL_PtrArray_EraseAt(object, value);
                    break;
                }
            }
            exe::GuiWidget_GetLocalPosition(at<s32>(object->field_0->items_0[value], 8));
            ++value;
        } while (false);
    }
    float local[3]{};
    s32 value2{};
    do {
        if (self->maxWaitUs.field_4 != 0) {
            auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->maxWaitUs.field_0->items_0[0]->root, local);
            if (-9e+02f > *resolvedPosition) {
                value2 = 1;
                break;
            }
        }
        value2 = 0;
    } while (false);
    float x{};
    do {
        auto* object_6 = g_E198C4.get();
        if (object_6->field_C0->field_4 == 0) {
            const s32 result = exe::function_6529E0(object_6->field_BC);
            if (u8(result) == 0) {
                if (g_109CF04->field_D == u8(result)) {
                    x = 0.07f;
                    break;
                }
                x = -0.07f;
                break;
            }
        }
        x = g_109CF04->field_D == 0 ? 0.385f : 0.23f;
    } while (false);
    float* size{};
    s32 value3{};
    Object_4* child_02{};
    Object_4* child_03{};
    Object_9* object2{};
    for (s32 i = 0; i < self->maxWaitUs.field_4; ++i) {
        do {
            value3 = i * 4;
            if (!callVirtual<bool>(pointer<void>(at<s32>(pointer<u8>(at<s32>(&self->maxWaitUs.field_0->items_0, value3)), 0)), 14)) {
                object2 = pointer<Object_9>(at<s32>(&self->maxWaitUs.field_0->items_0, value3));
                if (object2->field_A5 == 0 && object2->field_A6 == 0 && object2->field_A8 == 0 && object2->field_A7 == 0 && object2->field_A9 == 0) {
                    break;
                }
            }
            exe::GuiWidget_GetResolvedPosition(at<s32>(pointer<u8>(at<s32>(&self->maxWaitUs.field_0->items_0, value3)), 0), local);
            child_02 = self->maxWaitUs.field_0.get();
            *local = x;
            exe::GuiWidget_SetResolvedPosition(at<s32>(pointer<u8>(at<s32>(&child_02->items_0, value3)), 0), local);
            size = exe::GuiWidget_GetSize(at<s32>(pointer<u8>(at<s32>(&self->maxWaitUs.field_0->items_0, value3)), 44));
            x = *size + 0.0305f + x;
            if (u8(value2) != 0) {
                child_03 = self->maxWaitUs.field_0.get();
                *local -= 1e+03f;
                exe::GuiWidget_SetResolvedPosition(at<s32>(pointer<u8>(at<s32>(&child_03->items_0, value3)), 0), local);
            }
        } while (false);
    }
    exe::HudCounters_UpdateOcclusion(self);
}

// 529C70
// to polish: 3 places without a name
void TMPL_Rec18Array_Reserve(ObserverHandleDerived* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 24);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 24;
        auto* observerHandle = as<ObserverHandle>(advance(new_, value));
        if (observerHandle) {
            exe::ObserverHandle_Construct(observerHandle, advance(self->field_0.get(), value));
            observerHandle->vtable = kTable_ObserverHandleDerived;
        }
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        call(u32(at<s32>(pointer<u8>(child_0->items_0[j].vtable), 0)), &child_0->items_0[j], {0});
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// 52AB40
void HudCounters_RemoveCounterA(HudCounters* self) {
    auto* p = &self->busy;
    if (callVirtual<bool>(self->busy->root.get(), 14)) {
        callVirtual((*p)->root.get(), 13, {0});
        auto* object = &self->maxWaitUs;
        exe::TMPL_PtrArray_EraseAt(object, exe::TMPL_PtrArray_IndexOf(object, p));
        exe::HudCounters_Relayout(self);
    }
}

// 52AB90
void HudCounters_CancelCountdown(HudCounters* self) {
    auto* p = &self->ringFull;
    if (callVirtual<bool>(self->ringFull->root.get(), 14)) {
        callVirtual((*p)->root.get(), 13, {0});
        auto* object = &self->maxWaitUs;
        exe::TMPL_PtrArray_EraseAt(object, exe::TMPL_PtrArray_IndexOf(object, p));
        exe::HudCounters_Relayout(self);
    }
}

// 52AD50
void TMPL_Rec18Array_PushBack(ObserverHandleDerived* self, s32 arg1) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::TMPL_Rec18Array_Reserve(self, value);
    }
    auto* observerHandle = &self->field_0->items_0[self->field_4];
    if (observerHandle) {
        exe::ObserverHandle_Construct(observerHandle, arg1);
        observerHandle->vtable = kTable_ObserverHandleDerived;
    }
    ++self->field_4;
}

// 52ADD0
// to polish: 6 places without a name
void TMPL_Rec18Array_RemoveAtSwapLast(Object_13* self, s32 index) {
    if (index == -1) return;
    const s32 value_4 = self->field_4;
    if (index != value_4 - 1) {
        auto* child_0 = self->field_0.get();
        auto* object = as<Object_15>(advance(child_0, index * 24));
        Observer* observer = pointer<Observer>(at<s32>(child_0, value_4 * 24 + -4));
        auto* observer_14 = object->observer_14.get();
        if (observer_14 != observer) {
            if (observer_14) exe::Observer_UnregisterPair(observer_14, object);
            object->observer_14.address = addressOf(observer);
            if (observer) exe::Observer_RegisterPair(observer, object);
        }
    }
    auto* child_02 = self->field_0.get();
    const s32 value = self->field_4 * 3;
    call(u32(at<s32>(pointer<u8>(at<s32>(child_02, value * 8 + -24)), 0)), advance(child_02, value * 8 + -24), {0});
    --self->field_4;
}

// 52AE60
// to polish: 4 places without a name
void TMPL_Rec18Array_Resize(ObserverHandleDerived* self, s32 count) {
    if (count > self->field_8) exe::TMPL_Rec18Array_Reserve(self, count);
    const s32 value_4 = self->field_4;
    if (value_4 < count) {
        s32 value = value_4 * 24;
        s32 value2 = count - value_4;
        for (;;) {
            auto* object = as<Object_17>(advance(self->field_0.get(), value));
            if (object) {
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_14 = 0;
                object->field_10 = 1;
                object->field_0 = kTable_ObserverHandleDerived;
            }
            value += 24;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (count < self->field_4) {
        --self->field_4;
        auto* child_0 = self->field_0.get();
        const s32 value4 = self->field_4 * 3;
        call(u32(at<s32>(pointer<u8>(at<s32>(&child_0->items_0, value4 * 8)), 0)), advance(child_0, value4 * 8), {0});
    }
    self->field_4 = count;
}

// 52B570
void HudCounters_SendHideUnitHP(s32 extra, s32 arg1) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 35);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_HudCounters;
    sessionMessage.field_28.length = 0;
    sessionMessage.field_28.characters.address = 0;
    sessionMessage.field_30.length = 0;
    sessionMessage.field_30.characters.address = 0;
    sessionMessage.field_40 = 0;
    sessionMessage.field_44 = 0;
    sessionMessage.field_48 = 0;
    sessionMessage.field_4C = 0;
    sessionMessage.field_50 = 0;
    sessionMessage.field_25 = 0;
    sessionMessage.field_24 = 1;
    sessionMessage.entries = 0;
    sessionMessage.direction = arg1;
    exe::Session_SendToPlayerSlot(g_E188A8 + 7920, &sessionMessage);
    exe::SessionMessage35_Destroy(&sessionMessage, extra);
}

// 52B620
void HudCounters_SendDisplayScore(s32 arg1, s32 arg2, s32 arg3, char* to, s32 arg5, char* to2) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 35);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_HudCounters;
    sessionMessage.field_28.length = 0;
    sessionMessage.field_28.characters.address = 0;
    sessionMessage.field_30.length = 0;
    sessionMessage.field_30.characters.address = 0;
    sessionMessage.field_40 = 0;
    sessionMessage.field_44 = 0;
    sessionMessage.field_48 = 0;
    sessionMessage.field_4C = 0;
    sessionMessage.field_50 = 0;
    sessionMessage.field_25 = 0;
    sessionMessage.field_24 = 0;
    sessionMessage.direction = arg2;
    sessionMessage.entries = 1;
    sessionMessage.name = arg1;
    exe::NativeString_Resize(&sessionMessage.field_28, arg3, 1);
    if (arg3 != 0) std::memcpy(sessionMessage.field_28.characters.get(), to, u32(sessionMessage.field_28.length));
    exe::NativeString_Resize(&sessionMessage.field_30, arg5, 1);
    if (arg5 != 0) std::memcpy(sessionMessage.field_30.characters.get(), to2, u32(sessionMessage.field_30.length));
    exe::Session_SendToPlayerSlot(g_E188A8 + 7920, &sessionMessage);
    exe::SessionMessage35_Destroy(&sessionMessage, 0);
    if (to) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, to, arg3 + 1, 1);
    }
    if (to2) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, to2, arg5 + 1, 1);
    }
}

// 52B780
void HudCounters_SendDisplayScorePair(s32 arg1, s32 arg2, s32 arg3, char* to, s32 arg5, char* to2, s32 arg7, s32 arg8) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 35);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_HudCounters;
    sessionMessage.field_28.length = 0;
    sessionMessage.field_28.characters.address = 0;
    sessionMessage.field_30.length = 0;
    sessionMessage.field_30.characters.address = 0;
    sessionMessage.field_40 = 0;
    sessionMessage.field_44 = 0;
    sessionMessage.field_48 = 0;
    sessionMessage.field_4C = 0;
    sessionMessage.field_50 = 0;
    sessionMessage.field_25 = 0;
    sessionMessage.field_24 = 0;
    sessionMessage.direction = arg2;
    sessionMessage.entries = 1;
    sessionMessage.name = arg1;
    exe::NativeString_Resize(&sessionMessage.field_28, arg3, 1);
    if (arg3 != 0) std::memcpy(sessionMessage.field_28.characters.get(), to, u32(sessionMessage.field_28.length));
    exe::NativeString_Resize(&sessionMessage.field_30, arg5, 1);
    if (arg5 != 0) std::memcpy(sessionMessage.field_30.characters.get(), to2, u32(sessionMessage.field_30.length));
    sessionMessage.field_38 = arg7;
    sessionMessage.field_25 = 1;
    sessionMessage.field_3C = arg8;
    exe::Session_SendToPlayerSlot(g_E188A8 + 7920, &sessionMessage);
    exe::SessionMessage35_Destroy(&sessionMessage, 0);
    if (to) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, to, arg3 + 1, 1);
    }
    if (to2) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, to2, arg5 + 1, 1);
    }
}

// 52B900
void HudCounters_SendHideScore(s32 extra, s32 arg1, s32 arg2) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 35);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_HudCounters;
    sessionMessage.field_28.length = 0;
    sessionMessage.field_28.characters.address = 0;
    sessionMessage.field_30.length = 0;
    sessionMessage.field_30.characters.address = 0;
    sessionMessage.field_40 = 0;
    sessionMessage.field_44 = 0;
    sessionMessage.field_48 = 0;
    sessionMessage.field_4C = 0;
    sessionMessage.field_50 = 0;
    sessionMessage.field_25 = 0;
    sessionMessage.entries = 1;
    sessionMessage.field_24 = 1;
    sessionMessage.name = arg1;
    sessionMessage.direction = arg2;
    exe::Session_SendToPlayerSlot(g_E188A8 + 7920, &sessionMessage);
    exe::SessionMessage35_Destroy(&sessionMessage, extra);
}

// 52B9B0
void HudCounters_ShowCountdown(HudCounters* self, s32 arg1, char* to, s32 arg3) {
    String& string2 = argumentObject<String>(1);
    self->field_4 = 1;
    if (!callVirtual<bool>(self->ringFull->root.get(), 14)) {
        const s32 value_28 = self->field_28;
        auto* object = &self->maxWaitUs;
        if (self->maxWaitUs.field_4 == value_28) {
            s32 value = value_28 * 2;
            if (value <= 1) value = 1;
            exe::TMPL_PtrArray_Reserve(object, value);
        }
        auto* p = &object->field_0->items_0[object->field_4];
        if (p) (*p).address = self->ringFull.address;
        ++object->field_4;
    }
    const s32 length2 = string2.length;
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<float>(&string, 8) = at<float>(&string2, 8);
    string.length = 0;
    string.characters.address = 0;
    auto* characters = string2.characters.get();
    if (&string != &string2) {
        exe::NativeString_Resize(&string, length2, 1);
        if (length2 != 0) std::memcpy(string.characters.get(), characters, u32(string.length));
    }
    exe::HudCounter_LayoutCountdown(self->ringFull, string.length, string.characters, at<s32>(&string, 8));
    exe::HudCounters_Relayout(self);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

// ---- functions whose arguments come in registers
void enter_52B570(Cpu& c) { enterPrivate(c, 1, [&] { return HudCounters_SendHideUnitHP(incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }
void enter_52B900(Cpu& c) { enterPrivate(c, 2, [&] { return HudCounters_SendHideScore(incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudCounters_Relayout), "auto_menu", "HudCounters_Relayout", GAME_MEMBER(HudCounters_Relayout)},
    {EXE_ROW(fn::other::TMPL_Rec18Array_Reserve_00529c70), "auto_menu", "TMPL_Rec18Array_Reserve", GAME_MEMBER(TMPL_Rec18Array_Reserve)},
    {EXE_ROW(fn::menu::HudCounters_RemoveCounterA), "auto_menu", "HudCounters_RemoveCounterA", GAME_MEMBER(HudCounters_RemoveCounterA)},
    {EXE_ROW(fn::hudCounters::cancelCountdown), "auto_menu", "HudCounters_CancelCountdown", GAME_MEMBER(HudCounters_CancelCountdown)},
    {EXE_ROW(fn::other::TMPL_Rec18Array_PushBack_0052ad50), "auto_menu", "TMPL_Rec18Array_PushBack", GAME_MEMBER(TMPL_Rec18Array_PushBack)},
    {EXE_ROW(fn::menu::TMPL_Rec18Array_RemoveAtSwapLast), "auto_menu", "TMPL_Rec18Array_RemoveAtSwapLast", GAME_MEMBER(TMPL_Rec18Array_RemoveAtSwapLast)},
    {EXE_ROW(fn::other::TMPL_Rec18Array_Resize_0052ae60), "auto_menu", "TMPL_Rec18Array_Resize", GAME_MEMBER(TMPL_Rec18Array_Resize)},
    {s32(game::exe::fn::hudCounters::sendHideUnitHP), "auto_menu", "HudCounters_SendHideUnitHP", enter_52B570},
    {EXE_ROW(fn::hudCounters::sendDisplayScore), "auto_menu", "HudCounters_SendDisplayScore", GAME_STDCALL(HudCounters_SendDisplayScore)},
    {EXE_ROW(fn::hudCounters::sendDisplayScorePair), "auto_menu", "HudCounters_SendDisplayScorePair", GAME_STDCALL(HudCounters_SendDisplayScorePair)},
    {s32(game::exe::fn::hudCounters::sendHideScore), "auto_menu", "HudCounters_SendHideScore", enter_52B900},
    {EXE_ROW(fn::hudCounters::showCountdown), "auto_menu", "HudCounters_ShowCountdown", GAME_MEMBER(HudCounters_ShowCountdown)},
};
extern "C" const x32::Fn k3a_00529A30 = GAME_MEMBER(HudCounters_Relayout); extern "C" void k3_00529A30(x32::Cpu& c) { k3a_00529A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00529C70 = GAME_MEMBER(TMPL_Rec18Array_Reserve); extern "C" void k3_00529C70(x32::Cpu& c) { k3a_00529C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052AB90 = GAME_MEMBER(HudCounters_CancelCountdown); extern "C" void k3_0052AB90(x32::Cpu& c) { k3a_0052AB90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052AD50 = GAME_MEMBER(TMPL_Rec18Array_PushBack); extern "C" void k3_0052AD50(x32::Cpu& c) { k3a_0052AD50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052AE60 = GAME_MEMBER(TMPL_Rec18Array_Resize); extern "C" void k3_0052AE60(x32::Cpu& c) { k3a_0052AE60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052B9B0 = GAME_MEMBER(HudCounters_ShowCountdown); extern "C" void k3_0052B9B0(x32::Cpu& c) { k3a_0052B9B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
