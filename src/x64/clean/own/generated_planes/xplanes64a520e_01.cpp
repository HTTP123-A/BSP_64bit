// xplanes64a520e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xplanes64a520e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes64a520e {
namespace {
// 64A520
void function_64A520(Object_1* self) {
    self->field_20 = 0;
}

// 64A530
void function_64A530(Object_2* self) {
    self->field_20 = 1;
}

// 658530
bool AirOpsSlotRecord_IsOut(AirOpsSlotRecord* self) {
    if (self->field_14.observer_14) {
        const s32 value_2C = self->field_2C;
        if (value_2C == 3 || value_2C == 4) return true;
    }
    return false;
}

// 658710
ObserverRef* ObserverRef_CopyConstruct(ObserverRef* self, Object_5* object) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_0 = kText__8e;
    auto* observer_14 = object->observer_14.get();
    self->observer_14.address = addressOf(observer_14);
    self->field_10 = 1;
    if (observer_14) exe::Observer_RegisterPair(observer_14, self);
    return self;
}

// 65CA50
AirOpsSlotRecord* AirOpsSlotRecord_Assign(AirOpsSlotRecord* self, Object_7* object) {
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    auto* observer_28 = object->observer_28.get();
    auto* observer_14 = self->field_14.observer_14.get();
    auto* observerRef = &self->field_14;
    if (observer_14 != observer_28) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, observerRef);
        observerRef->observer_14.address = addressOf(observer_28);
        if (observer_28) exe::Observer_RegisterPair(observer_28, observerRef);
    }
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    auto* observer_4C = object->observer_4C.get();
    auto* observer_142 = self->field_38.observer_14.get();
    auto* observerRef2 = &self->field_38;
    if (observer_142 != observer_4C) {
        if (observer_142) exe::Observer_UnregisterPair(observer_142, observerRef2);
        observerRef2->observer_14.address = addressOf(observer_4C);
        if (observer_4C) exe::Observer_RegisterPair(observer_4C, observerRef2);
    }
    self->field_50 = object->field_50;
    self->field_54 = object->field_54;
    return self;
}

// 65CAF0
AirOpsSlotRecord* AirOpsSlotRecord_CopyConstruct(AirOpsSlotRecord* self, Object_8* src) {
    self->field_0 = kTable_AirOps;
    self->field_4 = src->field_4;
    self->field_8 = src->field_8;
    self->field_C = src->field_C;
    auto* observerRef = &self->field_14;
    self->field_10 = src->field_10;
    exe::ObserverRef_CopyConstruct(observerRef, &src->field_14);
    observerRef->field_0 = kTable_AirOps_;
    self->field_2C = src->field_2C;
    self->field_30 = src->field_30;
    auto* observerRef2 = &self->field_38;
    self->field_34 = src->field_34;
    exe::ObserverRef_CopyConstruct_6587C0(observerRef2, &src->field_38);
    observerRef2->field_0 = kTable_AirOps__;
    self->field_50 = src->field_50;
    self->field_54 = src->field_54;
    return self;
}

// 662210
// to polish: block left with break
void HudSupportManager_HighlightHangarLoadout(HudSupportManager* self) {
    if (self->field_164 == 0) {
        exe::SupportManager_PlayUnavailableSound(self);
        return;
    }
    auto* child_0 = (*self->field_160.get()).get();
    String string{};
    String string2{};
    if (exe::function_951F10(self->field_2A0) >= 0) {
        s32 value = 0;
        s32 length2{};
        SizedStoragePool* sizedStoragePool{};
        char* characters{};
        s32 value2{};
        SizedStoragePool* singleton{};
        Object_13* childByName{};
        while (!callVirtual<bool>(self->field_2A0.get(), 6, {16}) || value != exe::function_951F10(self->field_2A0)) {
            do {
                if (!callVirtual<bool>(self->field_2A0.get(), 6, {16})) {
                    string2.construct(pointer<char>(kText_circle_HL_Icon));
                    checked::checkIterator(addressOf(child_0) != self->field_160.address);
                    childByName = exe::GuiWidget_FindChildByName(child_0->guiWidget_8, &string2, 1);
                    callVirtual(childByName, 13, {value == self->field_334});
                    characters = string2.characters.get();
                    if (!characters) break;
                    length2 = string2.length;
                }
                else {
                    value2 = self->field_334 - 1;
                    string.construct(pointer<char>(kText_circle_HL_Icon));
                    checked::checkIterator(addressOf(child_0) != self->field_160.address);
                    callVirtual(exe::GuiWidget_FindChildByName(child_0->guiWidget_8, &string, 1), 13, {value == value2});
                    characters = string.characters.get();
                    if (!characters) break;
                    length2 = string.length;
                }
                sizedStoragePool = pointer<SizedStoragePool>(length2 + 1);
                singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
            } while (false);
            checked::checkIterator(addressOf(child_0) != self->field_160.address);
            child_0 = child_0->field_0.get();
            ++value;
            if (value > exe::function_951F10(self->field_2A0)) break;
        }
    }
}

// 695830
void CallbackOwner_DetachAllIfBound(CallbackOwner* self) {
    auto* get = exe::ObserverLockOwner_Get(self);
    auto* child_4 = get->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    const s32 value_8 = self->field_8;
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
    if (value_8 != 0) exe::CallbackOwner_DetachAll(self);
}

// 6AD0D0
void Application_InstallObjectHandleResolvers() {
    exe::ObjectHandle_InstallResolvers(kFunction_ObjectHandle_Resolve, kFunction_ObjectHandle_FromLuaTable, kFunction_ObjectHandle_FromObject);
}

// 6BA6A0
bool CString_EqualsInsensitive(CString* cString, u32) {
    return exe::CString_CompareInsensitive(cString, kText_launchairstrike) == 0;
}

// 6BBB00
// to polish: 8 places without a name
void NativeVector20_Grow(Object_18* self) {
    const s32 value = self->field_8 * 2 + 2;
    self->field_8 = value;
    auto* new_ = exe::operator_new(value * 20);
    auto* object = new_;
    const s32 value2 = 0;
    for (u32 i = 0u; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            auto* object2 = as<Object_20>(advance(child_0, s32(i) * 20));
            at<s32>(object, s32(i) * 20) = at<s32>(child_0, s32(i) * 20);
            at<s32>(object, s32(i) * 20 + 4) = object2->field_4;
            at<s32>(object, s32(i) * 20 + 8) = object2->field_8;
            at<s32>(object, s32(i) * 20 + 12) = object2->field_C;
            at<s32>(object, s32(i) * 20 + 16) = object2->field_10;
        }
    }
    auto* child_02 = self->field_0.get();
    if (child_02) exe::free(child_02);
    self->field_0.address = addressOf(new_);
}

// 6BC190
s32 function_6BC190(Object_21* self) {
    const s32 value_C = self->field_C;
    if (value_C == 0) return value_C;
    const s32 value = (self->field_10 - value_C) / 12;
    return value;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::fn_64A520), "auto_planes", "function_64A520", GAME_MEMBER(function_64A520)},
    {EXE_ROW(fn::planes::fn_64A530), "auto_planes", "function_64A530", GAME_MEMBER(function_64A530)},
    {EXE_ROW(fn::other::BSP_AirOpsSlotRecord_IsOut), "auto_planes", "AirOpsSlotRecord_IsOut", GAME_MEMBER(AirOpsSlotRecord_IsOut)},
    {EXE_ROW(fn::other::BSP_ObserverRef_CopyConstruct_00658710), "auto_planes", "ObserverRef_CopyConstruct", GAME_MEMBER(ObserverRef_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_AirOpsSlotRecord_Assign), "auto_planes", "AirOpsSlotRecord_Assign", GAME_MEMBER(AirOpsSlotRecord_Assign)},
    {EXE_ROW(fn::planes::copySlot), "auto_planes", "AirOpsSlotRecord_CopyConstruct", GAME_MEMBER(AirOpsSlotRecord_CopyConstruct)},
    {EXE_ROW(fn::render::BSP_HudSupportManager_HighlightHangarLoadout), "auto_planes", "HudSupportManager_HighlightHangarLoadout", GAME_MEMBER(HudSupportManager_HighlightHangarLoadout)},
    {EXE_ROW(fn::planes::stopAllWatches), "auto_planes", "CallbackOwner_DetachAllIfBound", GAME_MEMBER(CallbackOwner_DetachAllIfBound)},
    {EXE_ROW(fn::planes::BSP_Application_InstallObjectHandleResolvers), "auto_planes", "Application_InstallObjectHandleResolvers", GAME_STDCALL(Application_InstallObjectHandleResolvers)},
    {EXE_ROW(fn::airBase::mayFollow), "auto_planes", "CString_EqualsInsensitive", GAME_STDCALL(CString_EqualsInsensitive)},
    {EXE_ROW(fn::planes::NativeVector20_Grow), "auto_planes", "NativeVector20_Grow", GAME_MEMBER(NativeVector20_Grow)},
    {EXE_ROW(fn::planes::function_6BC190), "auto_planes", "function_6BC190", GAME_MEMBER(function_6BC190)},
};
extern "C" const x32::Fn k3a_00658710 = GAME_MEMBER(ObserverRef_CopyConstruct); extern "C" void k3_00658710(x32::Cpu& c) { k3a_00658710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065CA50 = GAME_MEMBER(AirOpsSlotRecord_Assign); extern "C" void k3_0065CA50(x32::Cpu& c) { k3a_0065CA50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065CAF0 = GAME_MEMBER(AirOpsSlotRecord_CopyConstruct); extern "C" void k3_0065CAF0(x32::Cpu& c) { k3a_0065CAF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006AD0D0 = GAME_STDCALL(Application_InstallObjectHandleResolvers); extern "C" void k3_006AD0D0(x32::Cpu& c) { k3a_006AD0D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0064A520 = GAME_MEMBER(function_64A520); extern "C" void k3_0064A520(x32::Cpu& c) { k3a_0064A520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0064A530 = GAME_MEMBER(function_64A530); extern "C" void k3_0064A530(x32::Cpu& c) { k3a_0064A530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00658530 = GAME_MEMBER(AirOpsSlotRecord_IsOut); extern "C" void k3_00658530(x32::Cpu& c) { k3a_00658530(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
