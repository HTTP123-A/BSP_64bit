// xmenu51f830e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu51f830e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu51f830e {
namespace {
// 51F830
void CheatMenuScreen_Register(CheatMenuScreen* self) {
    exe::FrontEndScreen_Register(self);
    exe::DebugRenderFlags_GetSingleton(0)->field_4 = 0;
    String string{};
    string.construct(pointer<char>(kText_CheatMenu));
    const s32 page = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0);
    auto* characters = string.characters.get();
    self->field_1C = page;
    if (characters) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    self->field_4 = 1;
}

// 51F910
void CheatMenuScreen_DestroyMembers(CheatMenuScreen* self, s32 extra) {
    self->field_0 = kTable_CheatMenuScreen;
    exe::DebugTextList_DestroyRows(self, extra);
    auto* p = &self->field_C;
    exe::NativeStringVector_Resize(p, 0);
    exe::free(*p);
}

// 5213D0
// to polish: block left with break
void HudCommandBuildingView_BindUnitCamera(HudCommandBuildingView* self, s32 arg1) {
    float local3{};
    local3 = floatOf(arg1);
    exe::HudWeaponGroupScreen_Release(g_E198C4->hudWeaponGroupScreen_50);
    auto* observed = as<UnitInstance>(self->field_8.observed.get());
    if (observed) exe::UnitInstance_SendRoleTransfer(observed, 510, 0);
    const s32 local32 = bitsOf(local3);
    if (local32 != 0) {
        auto* observerHandle = &self->field_8;
        if (exe::Observer_IsPairRegistered(local32, observerHandle)) exe::Observer_UnregisterPair(local32, observerHandle);
    }
    Object_7 local2{};
    Object_12* child_538{};
    do {
        self->field_8.observed.address = local32;
        child_538 = pointer<Observer>(local32)->field_538.get();
        if (self->bsp_20) {
            exe::HudBinoculars_Reset(g_E198C4->hudBinoculars_4C);
            if (self->bsp_20) break;
        }
        const s32 new_ = exe::operator_new(1012);
        std::memset(pointer<void>(new_), 0, 1012u);
        local3 = floatOf(new_);
        BSP* constructBase{};
        if (new_ == 0) {
            constructBase = nullptr;
        }
        else {
            constructBase = exe::ShipCamera_ConstructBase(new_);
        }
        self->bsp_20.address = addressOf(constructBase);
        local2.field_0 = 1.0f;
        local2.field_4 = 0.0f;
        local2.field_8 = 0.0f;
        local2.field_C = 0.0f;
        local2.field_10 = 0.0f;
        local2.field_14 = 1.0f;
        local2.field_18 = 0.0f;
        local2.field_1C = 0.0f;
        local2.field_20 = 0.0f;
        local2.field_24 = 0.0f;
        local2.field_28 = 1.0f;
        local2.field_2C = 0.0f;
        local2.field_30 = 0.0f;
        local2.field_34 = 0.0f;
        local2.field_38 = 0.0f;
        local2.field_3C = 1.0f;
        exe::EntityPlaceAndCommit(constructBase, 0, g_E188A8->world, &local2);
        auto* bsp_20 = self->bsp_20.get();
        const float x_1A0 = child_538->field_1A0;
        bsp_20->field_3EC = child_538->field_19C;
        bsp_20->field_3F0 = x_1A0;
        self->bsp_20->field_39C = 0.4f;
        exe::Observer_RegisterPair(self->bsp_20, &self->field_8);
    } while (false);
    auto* observed2 = as<UnitInstance>(self->field_8.observed.get());
    auto* bsp_202 = self->bsp_20.get();
    const bool yes = bsp_202->unitInstance_3AC.get() != observed2;
    const s32 setTarget = exe::CameraMover_SetTarget(bsp_202, observed2);
    if (yes) {
        auto* observed3 = as<UnitInstance>(self->field_8.observed.get());
        if (observed3->poseIsFresh == 0) exe::EntityPose_RefreshWorld(observed3, setTarget);
        u32 local{};
        exe::Direction_ToPitchYaw(&observed3->field_EC, &local, &local3);
        auto* bsp_203 = self->bsp_20.get();
        const float x_198 = child_538->field_198;
        if (bsp_203->field_3E8 == 0) {
            bsp_203->field_384 = -0.0f - local3;
            bsp_203->field_388 = -0.17453294f;
            bsp_203->field_38C = x_198;
            bsp_203->field_398 = x_198;
            bsp_203->field_394 = x_198;
            bsp_203->field_390 = x_198;
        }
    }
    exe::Game_SetCameraMover(g_E188A8, self->bsp_20);
    exe::HudBinoculars_BindUnit(g_E198C4->hudBinoculars_4C, self->bsp_20);
    exe::HudWeaponGroupScreen_BindUnit(g_E198C4->hudWeaponGroupScreen_50, self->field_8.observed, self->bsp_20);
    auto* observed4 = as<UnitInstance>(self->field_8.observed.get());
    if (observed4) {
        auto* observerHandle2 = &self->field_8;
        if (!exe::Observer_IsPairRegistered(observed4, observerHandle2)) {
            exe::Observer_RegisterPair(self->field_8.observed, observerHandle2);
        }
    }
}

// 521D40
// to polish: 9 places without a name
void TMPL_PtrFloatHeap_PushHeap(Object_15* self, s32 extra, s32 arg1, s32 arg2, float x3) {
    const s32 value = extra - 1;
    s32 value2 = value - (value >> 31) >> 1;
    if (arg1 < extra) {
        while (x3 > at<float>(self, value2 * 8 + 4)) {
            at<s32>(self, extra * 8) = at<s32>(self, value2 * 8);
            at<s32>(self, extra * 8 + 4) = at<s32>(self, value2 * 8 + 4);
            const s32 value3 = value2 - 1;
            const s32 value4 = value3 - (value3 >> 31) >> 1;
            if (arg1 >= value2) {
                at<s32>(self, value2 * 8) = arg2;
                at<float>(self, value2 * 8 + 4) = x3;
                return;
            }
            extra = value2;
            value2 = value4;
        }
    }
    value2 = extra;
    at<s32>(self, value2 * 8) = arg2;
    at<float>(self, value2 * 8 + 4) = x3;
}

// 5226D0
// to polish: block left with break
bool HudUnitPick_IsCommandCandidate(Object_16* object) {
    if (object) {
        s32 value{};
        s32 value2{};
        do {
            auto* game2 = g_E188A8.get();
            value2 = exe::SzurkeNyil_ContainsUnit(game2->sightings[game2->localPlayer], object);
            if (object->field_5C != 0 && object->field_5D == 0 && object->field_60 == 0 && object->field_5E == 0 && (callVirtual<bool>(object, 23, {6}) || callVirtual<bool>(object, 23, {24}) || callVirtual<bool>(object, 23, {26}) || callVirtual<bool>(object, 23, {5}))) {
                if (callVirtual<bool>(object, 23, {28}) || (!callVirtual<bool>(object, 23, {27}) && !callVirtual<bool>(object, 23, {15}) && !callVirtual<bool>(object, 23, {25}))) {
                    value = 1;
                    break;
                }
            }
            value = 0;
        } while (false);
        if (u8(value2) != 0 || u8(value) != 0) return true;
    }
    return false;
}

// 522CF0
void TMPL_PtrFloat_Med3(Object_17* self, Object_17* object, Object_17* object2) {
    if (floatOf(self->field_4) > floatOf(object->field_4)) {
        const s32 value_0 = object->field_0;
        const s32 value_4 = object->field_4;
        object->field_0 = self->field_0;
        object->field_4 = self->field_4;
        self->field_0 = value_0;
        self->field_4 = value_4;
    }
    if (floatOf(object->field_4) > floatOf(object2->field_4)) {
        const s32 value_02 = object2->field_0;
        const s32 value_42 = object2->field_4;
        object2->field_0 = object->field_0;
        object2->field_4 = object->field_4;
        object->field_0 = value_02;
        object->field_4 = value_42;
    }
    if (!(floatOf(self->field_4) > floatOf(object->field_4))) return;
    const s32 value_03 = object->field_0;
    const s32 value_43 = object->field_4;
    object->field_0 = self->field_0;
    object->field_4 = self->field_4;
    self->field_0 = value_03;
    self->field_4 = value_43;
}

// 522D60
// to polish: 11 places without a name
void TMPL_PtrFloatHeap_AdjustHeap(Object_15* self, s32 extra, s32 arg1, s32 arg2, s32 arg3) {
    s32 value = extra * 2 + 2;
    bool yes = value != arg1;
    s32 value2{};
    if (value >= arg1) {
        value2 = extra;
    }
    else {
        s32 value3 = extra;
        for (;;) {
            const float x = at<float>(self, value * 8 + -4);
            value2 = !(x > at<float>(self, value * 8 + 4)) ? value : value - 1;
            at<s32>(self, value3 * 8) = at<s32>(self, value2 * 8);
            at<s32>(self, value3 * 8 + 4) = at<s32>(self, value2 * 8 + 4);
            value = value2 * 2 + 2;
            yes = value != arg1;
            if (value >= arg1) break;
            value3 = value2;
        }
    }
    if (!yes) {
        at<s32>(self, value2 * 8) = at<s32>(self, arg1 * 8 + -8);
        at<s32>(self, value2 * 8 + 4) = at<s32>(self, arg1 * 8 + -4);
        value2 = arg1 - 1;
    }
    exe::TMPL_PtrFloatHeap_PushHeap(self, value2, extra, arg2, arg3);
}

// 523480
ObserverHandle* ObserverHandle_Construct(ObserverHandle* self, Object_19* object) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->active = 0;
    self->vtable = kTable_ObserverHandle;
    auto* observer_14 = object->observer_14.get();
    self->observed.address = addressOf(observer_14);
    self->active = 1;
    if (observer_14) exe::Observer_RegisterPair(observer_14, self);
    return self;
}

// 523740
// to polish: 3 places without a name
void TMPL_PtrFloat_Median(Object_17* self, Object_17* object, Object_17* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(self)) >> 3;
    if (value <= 40) {
        exe::TMPL_PtrFloat_Med3(self, object, object2);
        return;
    }
    const s32 value2 = value + 1;
    const s32 value3 = value2 + s32((value2 >> 31) & 7) >> 3;
    const s32 value4 = value3 * 8;
    const s32 value5 = value3 * 16;
    auto* object3 = advance(self, value4);
    exe::TMPL_PtrFloat_Med3(self, object3, advance(self, value5));
    exe::TMPL_PtrFloat_Med3(s32(addressOf(object)) - value4, object, advance(object, value4));
    Object_17* object4 = pointer<Object_17>(s32(addressOf(object2)) - value4);
    exe::TMPL_PtrFloat_Med3(s32(addressOf(object2)) - value5, object4, object2);
    exe::TMPL_PtrFloat_Med3(object3, object, object4);
}

// 5237C0
// to polish: 4 places without a name
void TMPL_PtrFloatHeap_MakeHeap(Object_15* self, s32 extra, u32, u32) {
    const s32 value = extra - s32(addressOf(self)) >> 3;
    s32 value2 = value - (value >> 31) >> 1;
    if (value2 > 0) {
        auto* object = as<Object_20>(advance(self, value2 * 8));
        for (;;) {
            auto* object2 = advance(object, -8);
            --value2;
            exe::TMPL_PtrFloatHeap_AdjustHeap(self, value2, value, at<s32>(object, -8), at<s32>(object, -4));
            if (value2 <= 0) break;
            object = object2;
        }
    }
}

// 523810
// to polish: 4 places without a name
void TMPL_PtrFloat_InsertionSort(Object_21* self, Object_21* object, u32) {
    if (self != object) {
        Object_21* object2{};
        Object_21* object3{};
        for (auto* object4 = as<Object_21>(&self->field_8); object4 != object; object4 = advance(object4, 8)) {
            const float x_4 = object4->field_4;
            const s32 value_0 = object4->field_0;
            if (self->field_4 > x_4) {
                if (self != object4) {
                    auto* object5 = object4;
                    for (;;) {
                        object3 = advance(object5, -8);
                        object3->field_8 = at<s32>(object5, -8);
                        object3->field_C = bitsOf(object3->field_4);
                        if (object3 == self) break;
                        object5 = object3;
                    }
                }
                self->field_0 = value_0;
                self->field_4 = x_4;
            }
            else {
                auto* object6 = object4;
                for (;;) {
                    object2 = advance(object6, -8);
                    if (!(at<float>(object6, -4) > x_4)) break;
                    object6->field_0 = object2->field_0;
                    object6->field_4 = object2->field_4;
                    object6 = object2;
                }
                object6->field_0 = value_0;
                object6->field_4 = x_4;
            }
        }
    }
}

// 523B70
// to polish: 14 places without a name, long
void TMPL_PtrFloat_UnguardedPartition(Object_22* self, Object_17* object, Object_18* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) >> 3;
    auto* object3 = advance(object, (value - (value >> 31) >> 1) * 8);
    exe::TMPL_PtrFloat_Median(object, object3, advance(object2, -8));
    auto* object4 = &object3->field_8;
    for (; object < object3; object3 = advance(object3, -8)) {
        const float x = at<float>(object3, -4);
        const float x_4 = floatOf(object3->field_4);
        if (x_4 > x || x > x_4) break;
    }
    bool leave = false;
    const s32 value2 = s32(addressOf(object2) - addressOf(object4)) + 7;
    if (value2 + s32((value2 >> 31) & 7) >> 3 >= 4) {
        const float x_42 = floatOf(object3->field_4);
        bool leave2 = false;
        for (;;) {
            const float x_43 = floatOf(object4->field_4);
            if (x_42 > x_43 || x_43 > x_42) {
                leave = true;
                break;
            }
            const float x_C = object4->field_C;
            if (x_42 > x_C || x_C > x_42) {
                object4 = advance(object4, 8);
                leave = true;
                break;
            }
            const float x_14 = object4->field_14;
            if (x_42 > x_14 || x_14 > x_42) {
                object4 = advance(object4, 16);
                leave = true;
                break;
            }
            const float x_1C = object4->field_1C;
            if (x_42 > x_1C || x_1C > x_42) break;
            object4 = advance(object4, 32);
            if (s32(addressOf(object4)) >= s32(addressOf(advance(object2, -24)))) {
                leave2 = true;
                break;
            }
        }
        if (!leave2 && !leave) {
            object4 = advance(object4, 24);
            leave = true;
        }
    }
    if (!leave && object4 < object2) {
        const float x_44 = floatOf(object3->field_4);
        do {
            const float x_45 = floatOf(object4->field_4);
            if (x_44 > x_45 || x_45 > x_44) break;
            object4 = advance(object4, 8);
        } while (object4 < object2);
    }
    auto* object5 = object4;
    auto* object6 = object3;
    auto* object7 = object3;
    float x_46{};
    float x_C2{};
    float x_47{};
    s32 value_0{};
    s32 value_02{};
    s32 value_4{};
    float x_48{};
    s32 value_42{};
    float x_49{};
    float x_410{};
    s32 value_03{};
    s32 value_04{};
    s32 value3{};
    float x_411{};
    s32 value_43{};
    s32 value_44{};
    s32 value4{};
    s32 value_45{};
    s32 value_05{};
    float x_412{};
    float x_1C2{};
    float x_413{};
    float x_142{};
    float x_414{};
    for (;;) {
        bool leave3 = false;
        const s32 value5 = s32(addressOf(object2) - addressOf(object4)) + 7;
        if (value5 + s32((value5 >> 31) & 7) >> 3 >= 4) {
            bool leave4 = false;
            for (;;) {
                x_410 = floatOf(object3->field_4);
                x_411 = floatOf(object4->field_4);
                if (!(x_411 > x_410)) {
                    if (x_410 > x_411) {
                        leave3 = true;
                        break;
                    }
                    value_45 = object5->field_4;
                    value_05 = object5->field_0;
                    object5->field_0 = object4->field_0;
                    object5->field_4 = object4->field_4;
                    object4->field_0 = value_05;
                    object5 = advance(object5, 8);
                    object4->field_4 = value_45;
                }
                x_414 = floatOf(object3->field_4);
                x_C2 = object4->field_C;
                if (!(x_C2 > x_414)) {
                    if (x_414 > x_C2) {
                        object4 = advance(object4, 8);
                        leave3 = true;
                        break;
                    }
                    value_04 = object5->field_0;
                    value_44 = object5->field_4;
                    object5->field_0 = object4->field_8;
                    object5->field_4 = bitsOf(object4->field_C);
                    object4->field_C = floatOf(value_44);
                    object5 = advance(object5, 8);
                    object4->field_8 = value_04;
                    object7 = object6;
                }
                x_413 = floatOf(object3->field_4);
                x_142 = object4->field_14;
                if (!(x_142 > x_413)) {
                    if (x_413 > x_142) {
                        object4 = advance(object4, 16);
                        leave3 = true;
                        break;
                    }
                    value_02 = object5->field_0;
                    value_42 = object5->field_4;
                    object5->field_0 = object4->field_10;
                    object5->field_4 = bitsOf(object4->field_14);
                    object4->field_14 = floatOf(value_42);
                    object5 = advance(object5, 8);
                    object4->field_10 = value_02;
                    object7 = object6;
                }
                x_412 = floatOf(object3->field_4);
                x_1C2 = object4->field_1C;
                if (!(x_1C2 > x_412)) {
                    if (x_412 > x_1C2) break;
                    value_0 = object5->field_0;
                    value_4 = object5->field_4;
                    object5->field_0 = object4->field_18;
                    object5->field_4 = bitsOf(object4->field_1C);
                    object4->field_1C = floatOf(value_4);
                    object5 = advance(object5, 8);
                    object4->field_18 = value_0;
                    object7 = object6;
                }
                object4 = advance(object4, 32);
                if (s32(addressOf(object4)) >= s32(addressOf(advance(object2, -24)))) {
                    leave4 = true;
                    break;
                }
            }
            if (!leave3 && !leave4) {
                object4 = advance(object4, 24);
                leave3 = true;
            }
        }
        if (!leave3 && object4 < object2) {
            do {
                x_46 = floatOf(object3->field_4);
                x_47 = floatOf(object4->field_4);
                if (!(x_47 > x_46)) {
                    if (x_46 > x_47) break;
                    value_03 = object5->field_0;
                    value_43 = object5->field_4;
                    object5->field_0 = object4->field_0;
                    object5->field_4 = object4->field_4;
                    object4->field_4 = value_43;
                    object5 = advance(object5, 8);
                    object4->field_0 = value_03;
                    object7 = object6;
                }
                object4 = advance(object4, 8);
            } while (object4 < object2);
        }
        bool yes = object7 != object;
        if (object7 > object) {
            auto* object8 = as<Object_23>(advance(object7, -8));
            do {
                x_48 = floatOf(object8->field_4);
                x_49 = floatOf(object3->field_4);
                if (!(x_49 > x_48)) {
                    if (x_48 > x_49) break;
                    value3 = at<s32>(object3, -4);
                    value4 = at<s32>(object3, -8);
                    object3 = advance(object3, -8);
                    object3->field_0 = object8->field_0;
                    object3->field_4 = object8->field_4;
                    object8->field_0 = value4;
                    object8->field_4 = value3;
                }
                object7 = advance(object7, -8);
                --object8;
            } while (object < object7);
            yes = object7 != object;
            object6 = object7;
        }
        if (yes) {
            object6 = advance(object7, -8);
            if (object4 == object2) {
                object3 = advance(object3, -8);
                if (object6 != object3) {
                    const s32 value_06 = object6->field_0;
                    const s32 value_46 = object6->field_4;
                    object6->field_0 = object3->field_0;
                    object6->field_4 = object3->field_4;
                    object3->field_0 = value_06;
                    object3->field_4 = value_46;
                }
                const s32 value_07 = object3->field_0;
                const s32 value_47 = object3->field_4;
                auto* object9 = advance(object5, -8);
                object3->field_0 = at<s32>(object5, -8);
                object3->field_4 = object9->field_4;
                object9->field_0 = value_07;
                object9->field_4 = value_47;
                object5 = object9;
                object7 = object6;
            }
            else {
                const s32 value_08 = object4->field_0;
                const s32 value_48 = object4->field_4;
                object4->field_0 = object6->field_0;
                object4->field_4 = object6->field_4;
                object6->field_0 = value_08;
                object6->field_4 = value_48;
                object4 = advance(object4, 8);
                object7 = object6;
            }
        }
        else {
            if (object4 == object2) {
                self->field_0.address = addressOf(object3);
                self->field_4.address = addressOf(object5);
                return;
            }
            if (object5 != object4) {
                const s32 value_09 = object3->field_0;
                const s32 value_49 = object3->field_4;
                object3->field_0 = object5->field_0;
                object3->field_4 = object5->field_4;
                object5->field_0 = value_09;
                object5->field_4 = value_49;
            }
            const s32 value_010 = object3->field_0;
            const s32 value_410 = object3->field_4;
            object3->field_0 = object4->field_0;
            object3->field_4 = object4->field_4;
            object4->field_0 = value_010;
            object5 = advance(object5, 8);
            object3 = advance(object3, 8);
            auto* object10 = as<Object_18>(&object4->field_8);
            object4->field_4 = value_410;
            object4 = object10;
        }
    }
}

// ---- functions whose arguments come in registers
void enter_51F910(Cpu& c) { enterPrivate(c, 0, [&] { return CheatMenuScreen_DestroyMembers(incoming<CheatMenuScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::CheatMenuScreen_Register), "auto_menu", "CheatMenuScreen_Register", GAME_MEMBER(CheatMenuScreen_Register)},
    {s32(game::exe::fn::cheatMenuScreen::destroyMembers), "auto_menu", "CheatMenuScreen_DestroyMembers", enter_51F910},
    {EXE_ROW(fn::camera::BSP_HudCommandBuildingView_BindUnitCamera), "auto_menu", "HudCommandBuildingView_BindUnitCamera", GAME_MEMBER(HudCommandBuildingView_BindUnitCamera)},
    {EXE_ROW(fn::other::TMPL_PtrFloatHeap_PushHeap_00521d40), "auto_menu", "TMPL_PtrFloatHeap_PushHeap", GAME_REGISTERS(TMPL_PtrFloatHeap_PushHeap)},
    {EXE_ROW(fn::hud::BSP_HudUnitPick_IsCommandCandidate), "auto_menu", "HudUnitPick_IsCommandCandidate", GAME_STDCALL(HudUnitPick_IsCommandCandidate)},
    {EXE_ROW(fn::other::TMPL_PtrFloat_Med3_00522cf0), "auto_menu", "TMPL_PtrFloat_Med3", GAME_REGISTERS(TMPL_PtrFloat_Med3)},
    {EXE_ROW(fn::other::TMPL_PtrFloatHeap_AdjustHeap_00522d60), "auto_menu", "TMPL_PtrFloatHeap_AdjustHeap", GAME_REGISTERS(TMPL_PtrFloatHeap_AdjustHeap)},
    {EXE_ROW(fn::other::BSP_ObserverHandle_Construct_00523480), "auto_menu", "ObserverHandle_Construct", GAME_MEMBER(ObserverHandle_Construct)},
    {EXE_ROW(fn::other::TMPL_PtrFloat_Median_00523740), "auto_menu", "TMPL_PtrFloat_Median", GAME_REGISTERS(TMPL_PtrFloat_Median)},
    {EXE_ROW(fn::other::TMPL_PtrFloatHeap_MakeHeap_005237c0), "auto_menu", "TMPL_PtrFloatHeap_MakeHeap", GAME_REGISTERS(TMPL_PtrFloatHeap_MakeHeap)},
    {EXE_ROW(fn::other::TMPL_PtrFloat_InsertionSort_00523810), "auto_menu", "TMPL_PtrFloat_InsertionSort", GAME_REGISTERS(TMPL_PtrFloat_InsertionSort)},
    {EXE_ROW(fn::other::TMPL_PtrFloat_UnguardedPartition_00523b70), "auto_menu", "TMPL_PtrFloat_UnguardedPartition", GAME_REGISTERS(TMPL_PtrFloat_UnguardedPartition)},
};
extern "C" const x32::Fn k3a_005213D0 = GAME_MEMBER(HudCommandBuildingView_BindUnitCamera); extern "C" void k3_005213D0(x32::Cpu& c) { k3a_005213D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00522D60 = GAME_REGISTERS(TMPL_PtrFloatHeap_AdjustHeap); extern "C" void k3_00522D60(x32::Cpu& c) { k3a_00522D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00523480 = GAME_MEMBER(ObserverHandle_Construct); extern "C" void k3_00523480(x32::Cpu& c) { k3a_00523480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00523740 = GAME_REGISTERS(TMPL_PtrFloat_Median); extern "C" void k3_00523740(x32::Cpu& c) { k3a_00523740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005237C0 = GAME_REGISTERS(TMPL_PtrFloatHeap_MakeHeap); extern "C" void k3_005237C0(x32::Cpu& c) { k3a_005237C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00523B70 = GAME_REGISTERS(TMPL_PtrFloat_UnguardedPartition); extern "C" void k3_00523B70(x32::Cpu& c) { k3a_00523B70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00521D40 = GAME_REGISTERS(TMPL_PtrFloatHeap_PushHeap); extern "C" void k3_00521D40(x32::Cpu& c) { k3a_00521D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00522CF0 = GAME_REGISTERS(TMPL_PtrFloat_Med3); extern "C" void k3_00522CF0(x32::Cpu& c) { k3a_00522CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00523810 = GAME_REGISTERS(TMPL_PtrFloat_InsertionSort); extern "C" void k3_00523810(x32::Cpu& c) { k3a_00523810(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
