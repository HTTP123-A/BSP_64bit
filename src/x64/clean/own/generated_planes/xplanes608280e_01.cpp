// xplanes608280e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xplanes608280e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes608280e {
namespace {
// 608280
void PlaneHudScreen_ApplyViewMode(PlaneHudScreen* self) {
    auto* observer_B8 = self->observer_B8.get();
    if (observer_B8 && !callVirtual<bool>(observer_B8, 23, {16}) && !callVirtual<bool>(observer_B8, 23, {22}) && self->field_FC != 0) {
        exe::PlaneHudScreen_EnsureCockpitCamera(self);
        return;
    }
    exe::PlaneHudScreen_EnsureChaseCamera(self);
}

// 6088F0
s32 HudPlaneScreen_Exit(HudPlaneScreen* self) {
    auto* hudGaugeNeedle_150 = self->hudGaugeNeedle_150.get();
    if (hudGaugeNeedle_150) {
        exe::free(hudGaugeNeedle_150);
        self->hudGaugeNeedle_150.address = 0;
    }
    auto* hudGaugeNeedle_154 = self->hudGaugeNeedle_154.get();
    if (hudGaugeNeedle_154) {
        exe::free(hudGaugeNeedle_154);
        self->hudGaugeNeedle_154.address = 0;
    }
    auto* child_108 = self->field_108.get();
    if (child_108) {
        const s32 value_4 = child_108->field_4;
        if (value_4 != 0) exe::free(value_4);
        child_108->field_4 = 0;
        child_108->field_8 = 0;
        child_108->field_C = 0;
        exe::free(child_108);
        self->field_108.address = 0;
    }
    auto* child_10C = self->field_10C.get();
    if (child_10C) {
        const s32 value_42 = child_10C->field_4;
        if (value_42 != 0) exe::free(value_42);
        child_10C->field_4 = 0;
        child_10C->field_8 = 0;
        child_10C->field_C = 0;
        exe::free(child_10C);
        self->field_10C.address = 0;
    }
    exe::GuiWidget_SetLocalY(self->guiWidget_C8, self->field_114);
    auto* pointEffect_15C = self->pointEffect_15C.get();
    if (pointEffect_15C) {
        exe::PointEffect_StopChildren(pointEffect_15C);
        pointEffect_15C->field_9 = 1;
        auto* pointEffect_15C2 = self->pointEffect_15C.get();
        if (pointEffect_15C2) {
            letGo(pointEffect_15C2);
            self->pointEffect_15C.address = 0;
        }
        self->pointEffect_15C.address = 0;
    }
    callVirtual(self->field_B8.get(), 13, {0});
    s32 result = callVirtual<s32>(self->buffers.get(), 13, {0});
    self->field_8 = 0;
    u32 value = 0u;
    for (;;) {
        auto* child_4 = self->field_94.field_4.get();
        if (!child_4) break;
        result = s32(self->field_94.field_8.address - addressOf(child_4)) >> 2;
        if (value >= u32(result)) break;
        checked::checkIndex<4>(&self->field_94, value);
        auto* p = as<Ref<Object_12>>(advance(self->field_94.field_4.get(), s32(value) * 4));
        auto* p2 = (*p).get();
        if (p2) {
            result = callVirtual<s32>(p2, 1, {1});
            (*p).address = 0;
        }
        ++value;
    }
    auto* child_8 = self->field_94.field_8.get();
    checked::checkIteratorRange(at<u32>(&self->field_94, 4), addressOf(child_8));
    auto* child_42 = self->field_94.field_4.get();
    checked::checkIteratorRange(addressOf(child_42), at<u32>(&self->field_94, 8));
    if (child_42 != child_8) {
        result = s32(self->field_94.field_8.address - addressOf(child_8)) >> 2;
        const s32 value2 = result * 4;
        auto* object = advance(child_42, value2);
        if (result > 0) result = exe::memmove_s(child_42, value2, child_8, value2);
        self->field_94.field_8.address = addressOf(object);
    }
    u32 value3 = 0u;
    for (;;) {
        auto* child_43 = self->field_A4.field_4.get();
        if (!child_43) break;
        result = s32(self->field_A4.field_8.address - addressOf(child_43)) >> 2;
        if (value3 >= u32(result)) break;
        checked::checkIndex<4>(&self->field_A4, value3);
        auto* p3 = as<Ref<Object_14>>(advance(self->field_A4.field_4.get(), s32(value3) * 4));
        auto* p32 = (*p3).get();
        if (p32) {
            result = callVirtual<s32>(p32, 1, {1});
            (*p3).address = 0;
        }
        ++value3;
    }
    auto* child_82 = self->field_A4.field_8.get();
    checked::checkIteratorRange(at<u32>(&self->field_A4, 4), addressOf(child_82));
    auto* child_44 = self->field_A4.field_4.get();
    checked::checkIteratorRange(addressOf(child_44), at<u32>(&self->field_A4, 8));
    if (child_44 == child_82) return result;
    s32 s = s32(self->field_A4.field_8.address - addressOf(child_82)) >> 2;
    const s32 value4 = s * 4;
    auto* object2 = advance(child_44, value4);
    if (s > 0) s = exe::memmove_s(child_44, value4, child_82, value4);
    self->field_A4.field_8.address = addressOf(object2);
    return s;
}

// 608B60
void PlaneHudScreen_SelectCamera(PlaneHudScreen* self) {
    auto* observer_B8 = self->observer_B8.get();
    self->field_104 = 0;
    self->field_FC = 0;
    if (observer_B8 && !callVirtual<bool>(observer_B8, 23, {16}) && !callVirtual<bool>(observer_B8, 23, {22}) && self->field_FC != 0) {
        exe::PlaneHudScreen_EnsureCockpitCamera(self);
    }
    else {
        exe::PlaneHudScreen_EnsureChaseCamera(self);
    }
    auto* observer_B82 = self->observer_B8.get();
    if (observer_B82) {
        void* p = &self->field_8;
        if (!exe::Observer_IsPairRegistered(observer_B82, p)) exe::Observer_RegisterPair(self->observer_B8, p);
        exe::HudMarkersScreen_SetViewCentre(g_E198C4->hudMarkersScreen_48, 0.5f, 0.5f);
    }
}

// 608D50
void PlaneHudScreen_BindPlane(PlaneHudScreen* self, Observer* observer) {
    self->field_104 = 0;
    exe::PlaneHudScreen_ReleasePlaneView(self);
    auto* observer_B8 = self->observer_B8.get();
    if (observer_B8) {
        void* p = &self->field_8;
        if (exe::Observer_IsPairRegistered(observer_B8, p)) exe::Observer_UnregisterPair(self->observer_B8, p);
    }
    self->observer_B8.address = addressOf(observer);
    exe::PlaneHudScreen_SelectCamera(self);
    self->field_A8 = 0;
    exe::PlaneHudScreen_UpdateViewFov(self);
    auto* observer_B82 = self->observer_B8.get();
    if (observer_B82 && !callVirtual<bool>(observer_B82, 23, {16}) && !callVirtual<bool>(observer_B82, 23, {22}) && self->field_FC != 0) {
        exe::PlaneHudScreen_EnsureCockpitCamera(self);
    }
    else {
        exe::PlaneHudScreen_EnsureChaseCamera(self);
    }
    auto* camera_98 = self->camera_98.get();
    self->field_9C = 0;
    if (camera_98) exe::Camera_SetAngles(camera_98, 0, 0, 0);
    auto* child_94 = self->field_94.get();
    if (child_94) {
        child_94->field_3E8 = 0.0f;
        child_94->field_3E4 = 0.0f;
    }
    self->field_BD = 0;
    self->field_BC = 0;
    auto* singleton = exe::InputManager_GetSingleton(camera_98);
    self->field_108 = singleton->field_4->field_1EB4;
    self->field_10C = 1;
}

// 608E60
HudPlaneScreen* HudPlaneScreen_Construct(HudPlaneScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->vtable = kTable_HudPlaneScreen;
    self->field_94.field_4.address = 0;
    self->field_94.field_8.address = 0;
    self->field_94.field_C = 0;
    self->field_A4.field_4.address = 0;
    self->field_A4.field_8.address = 0;
    self->field_A4.field_C = 0;
    self->field_158 = 0;
    self->pointEffect_15C.address = 0;
    exe::HudWidgetQuadFade_Construct(&self->field_16C);
    self->field_10C.address = 0;
    self->field_108.address = 0;
    return self;
}

// 608EF0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_608EF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = ecx;
    word8 = edi;
    edi = arg1;
    eax = esi + 0xB4;
    wordC = eax;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::gui::addPage, game::exe::fn::planes::HudPlaneScreen_CollectChildren + 0x16);
    ecx = esi + 0xC;
    wordC = ecx;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::gui::addPage, game::exe::fn::planes::HudPlaneScreen_CollectChildren + 0x21);
    esi += 0xB8u;
    wordC = esi;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::gui::addPage, game::exe::fn::planes::HudPlaneScreen_CollectChildren + 0x2F);
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}


// 608F30
// to polish: block left with break, long
void HudPlaneScreen_RebuildWidgets(HudPlaneScreen* self) {
    u32 value = 0u;
    for (;;) {
        auto* child_4 = self->field_94.field_4.get();
        if (!child_4 || value >= u32(s32(self->field_94.field_8.address - addressOf(child_4)) >> 2)) break;
        checked::checkIndex<4>(&self->field_94, value);
        auto* child_42 = self->field_94.field_4.get();
        Object_22* child_0 = pointer<Object_22>(at<s32>(child_42, s32(value << 2)));
        auto* p = as<s32>(advance(child_42, s32(value) * 4));
        if (child_0) {
            callVirtual(child_0, 1, {1});
            *p = 0;
        }
        ++value;
    }
    auto* child_8 = self->field_94.field_8.get();
    checked::checkIteratorRange(at<u32>(&self->field_94, 4), addressOf(child_8));
    auto* child_43 = self->field_94.field_4.get();
    checked::checkIteratorRange(addressOf(child_43), at<u32>(&self->field_94, 8));
    if (child_43 != child_8) {
        const s32 value2 = s32(self->field_94.field_8.address - addressOf(child_8)) >> 2;
        const s32 value3 = value2 * 4;
        auto* object = advance(child_43, value3);
        if (value2 > 0) exe::memmove_s(child_43, value3, child_8, value3);
        self->field_94.field_8.address = addressOf(object);
    }
    auto* object2 = &self->field_A4;
    u32 value4 = 0u;
    for (;;) {
        auto* child_44 = object2->field_4.get();
        if (!child_44 || value4 >= u32(s32(object2->field_8.address - addressOf(child_44)) >> 2)) break;
        checked::checkIndex<4>(object2, value4);
        auto* p2 = as<Ref<Object_23>>(advance(object2->field_4.get(), s32(value4) * 4));
        auto* p22 = (*p2).get();
        if (p22) {
            callVirtual(p22, 1, {1});
            (*p2).address = 0;
        }
        ++value4;
    }
    auto* child_82 = object2->field_8.get();
    checked::checkIteratorRange(at<u32>(object2, 4), addressOf(child_82));
    auto* child_45 = object2->field_4.get();
    checked::checkIteratorRange(addressOf(child_45), at<u32>(object2, 8));
    if (child_45 != child_82) {
        const s32 value5 = s32(object2->field_8.address - addressOf(child_82)) >> 2;
        const s32 value6 = value5 * 4;
        auto* object3 = advance(child_45, value6);
        if (value5 > 0) exe::memmove_s(child_45, value6, child_82, value6);
        object2->field_8.address = addressOf(object3);
    }
    s32 value7{};
    Object_24* child_168{};
    do {
        child_168 = self->field_168.get();
        if (child_168) {
            const s32 value8 = child_168->field_970 - 9;
            bool leave = false;
            switch (value8) {
            case 0: {
                value7 = 0;
                leave = true;
                break;
            }
            case 1: {
                value7 = 5;
                leave = true;
                break;
            }
            case 2: {
                value7 = 1;
                leave = true;
                break;
            }
            case 4: {
                value7 = 2;
                leave = true;
                break;
            }
            case 6: {
                value7 = 3;
                leave = true;
                break;
            }
            case 9: {
                value7 = 4;
                leave = true;
                break;
            }
            }
            if (leave) break;
        }
        value7 = -1;
    } while (false);
    if (child_168) {
        bool leave2 = false;
        s32 result{};
        switch (value7) {
        case 0: case 1: case 2: case 3: case 5: {
            result = 0;
            auto* child_48 = child_168->field_48.get();
            if (child_48) {
                for (;;) {
                    if (callVirtual<bool>(child_48, 23, {37})) ++result;
                    child_48 = child_48->field_44.get();
                    if (!child_48) {
                        leave2 = true;
                        break;
                    }
                }
                if (leave2) break;
            }
            break;
        }
        case 4: {
            auto* child_482 = child_168->field_48.get();
            if (child_482) {
                bool leave3 = false;
                while (!callVirtual<bool>(child_482, 23, {38})) {
                    if (callVirtual<bool>(child_482, 23, {37})) {
                        result = 1;
                        leave2 = true;
                        break;
                    }
                    child_482 = child_482->field_44.get();
                    if (!child_482) {
                        leave3 = true;
                        break;
                    }
                }
                if (leave2) break;
                if (leave3) break;
                result = exe::function_6E3520(child_482);
                leave2 = true;
                break;
            }
            break;
        }
        }
        if (!leave2) result = 0;
        const s32 value9 = result & 1;
        const s32 value10 = -1;
        Object_21 local{};
        for (s32 i = 0; i < result; ++i) {
            local.field_14 = 0.5f;
            local.field_18 = 0.6f;
            local.field_1C = -1e+02f;
            if (value9 == 0) {
                if (!(i & 1)) {
                    local.field_14 = 0.005f * float(value10 + i * -1) + 0.5f;
                }
                else {
                    local.guiWidget_0.address = i + 1;
                    local.field_14 = 0.005f * float(s32(local.guiWidget_0.address)) + 0.5f;
                }
            }
            else if (i != 0) {
                GuiWidget* guiWidget = pointer<GuiWidget>(i - (i >> 31) >> 1);
                if (!(i & 1)) {
                    local.guiWidget_0.address = -s32(addressOf(guiWidget));
                    local.field_14 = 0.02f * float(s32(local.guiWidget_0.address)) + 0.51f;
                }
                else {
                    local.guiWidget_0.address = addressOf(guiWidget);
                    local.field_14 = 0.02f * float(s32(local.guiWidget_0.address)) + 0.51f;
                }
            }
            auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_8C, 0);
            local.guiWidget_0.address = addressOf(cloneSubtree);
            exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree, &local.field_14);
            auto* child_46 = self->field_94.field_4.get();
            auto* object4 = &self->field_94;
            const u32 value11 = child_46 ? u32(s32(object4->field_8.address - addressOf(child_46)) >> 2) : 0u;
            if (child_46 && value11 < u32(object4->field_C - s32(addressOf(child_46)) >> 2)) {
                auto* child_83 = object4->field_8.get();
                child_83->items_0[0] = addressOf(cloneSubtree);
                object4->field_8.address = addressOf(&child_83->field_4);
            }
            else {
                auto* child_84 = object4->field_8.get();
                checked::checkIteratorRange(addressOf(child_46), addressOf(child_84));
                exe::function_43DB60(object4, &local.field_4, object4, child_84, &local);
            }
            auto* cloneSubtree2 = exe::GuiWidget_CloneSubtree(self->guiWidget_90, 0);
            local.guiWidget_0.address = addressOf(cloneSubtree2);
            local.field_20 = local.field_14 + 0.0f;
            local.field_24 = 0.0f + local.field_18;
            local.field_28 = local.field_1C - 1.0f;
            exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree2, &local.field_20);
            auto* child_47 = object2->field_4.get();
            const u32 value12 = child_47 ? u32(s32(object2->field_8.address - addressOf(child_47)) >> 2) : 0u;
            if (child_47 && value12 < u32(object2->field_C - s32(addressOf(child_47)) >> 2)) {
                auto* child_85 = object2->field_8.get();
                child_85->guiWidget_0.address = addressOf(cloneSubtree2);
                object2->field_8.address = addressOf(&child_85->field_4);
            }
            else {
                auto* child_86 = object2->field_8.get();
                checked::checkIteratorRange(addressOf(child_47), addressOf(child_86));
                exe::function_52EB90(object2, &local.field_C, object2, child_86, &local);
            }
        }
    }
}

// 609390
void HudPlaneScreen_SetPlane(HudPlaneScreen* self, Object_24* object) {
    self->field_168.address = addressOf(object);
    if (self->shown != 0) {
        exe::HudPlaneScreen_RebuildWidgets(self);
        self->field_108->field_18 = 0;
        self->field_10C->field_18 = 0;
        exe::HudPlaneScreen_UpdatePayloadIcon(self);
    }
}

// 6093D0
void HudPlaneScreen_Enter(HudPlaneScreen* self) {
    auto* allocate2 = as<HudObserverSet>(allocate(28u));
    Object_8* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::HudObserverSet_Construct(allocate2, self->field_F4, self->field_F8, self->field_FC);
    }
    self->field_108.address = addressOf(construct);
    auto* allocate3 = as<HudGaugeNeedle>(allocate(32u));
    if (!allocate3) {
        allocate3 = nullptr;
    }
    else {
        const s32 value_E4 = self->field_E4;
        allocate3->field_8 = 768.0f;
        allocate3->field_4 = value_E4;
        allocate3->field_C = 644.0f;
    }
    self->hudGaugeNeedle_150.address = addressOf(allocate3);
    auto* singleton = exe::GameTuning_GetSingleton(0);
    auto* hudGaugeNeedle_150 = self->hudGaugeNeedle_150.get();
    const float x_684 = singleton->field_684;
    hudGaugeNeedle_150->field_1C = 0.0f;
    hudGaugeNeedle_150->field_10 = 1.6406096f;
    hudGaugeNeedle_150->field_18 = x_684;
    hudGaugeNeedle_150->field_14 = 2.9670596f;
    hudGaugeNeedle_150->field_0 = -1.0f;
    exe::HudGaugeNeedle_SetValue(hudGaugeNeedle_150, 0);
    auto* allocate4 = as<HudGaugeNeedle>(allocate(32u));
    if (!allocate4) {
        allocate4 = nullptr;
    }
    else {
        const s32 value_E8 = self->field_E8;
        allocate4->field_8 = 768.0f;
        allocate4->field_4 = value_E8;
        allocate4->field_C = 644.0f;
    }
    self->hudGaugeNeedle_154.address = addressOf(allocate4);
    allocate4->field_1C = 0.0f;
    allocate4->field_10 = 1.6406096f;
    allocate4->field_14 = 2.9670596f;
    allocate4->field_18 = 5e+01f;
    allocate4->field_0 = -1.0f;
    exe::HudGaugeNeedle_SetValue(allocate4, 0);
    callVirtual(self->field_B8.get(), 13, {1});
    callVirtual(self->buffers.get(), 13, {1});
    auto* allocate5 = as<HudObserverSet>(allocate(28u));
    Object_9* construct2{};
    if (!allocate5) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::HudObserverSet_Construct_43DF90(allocate5, self->field_100, self->field_104);
    }
    self->field_10C.address = addressOf(construct2);
    auto* child_D4 = self->field_D4.get();
    if (self->field_168->field_538->field_600 != 0.0f) {
        callVirtual(child_D4, 13, {1});
    }
    else {
        callVirtual(child_D4, 13, {0});
        self->field_138 = self->field_168->field_E84;
    }
    callVirtual(self->field_E0.get(), 13, {0});
    self->field_8 = 1;
    exe::HudPlaneScreen_UpdatePayloadIcon(self);
    exe::HudPlaneScreen_RebuildWidgets(self);
    self->field_190 = 1;
}

// 60C5B0
bool Object_Field198IsZero(Object* self) {
    if (self->field_198 != 0.0f) return false;
    return true;
}

// 60C620
s32 PlaneSpawnCamera_OnObjectReleased(HudPlaneSpawnScreen* self, s32 arg1) {
    if (arg1 == self->field_374) {
        self->field_374 = 0;
        return arg1;
    }
    if (arg1 == self->field_378) self->field_378 = 0;
    return arg1;
}

// 60C700
Object_16* HudPlaneSlot_UnregisterObservers(HudPlaneSlot* self) {
    auto* observer_20 = self->observer_20.get();
    if (observer_20) {
        exe::Observer_UnregisterPair(observer_20, &self->field_8);
        self->observer_20.address = 0;
    }
    auto* child_24 = self->field_24.get();
    if (child_24) {
        child_24 = exe::Observer_UnregisterPair(child_24->observer_7C, &self->field_8);
        self->field_24.address = 0;
    }
    auto* observer_1C = self->observer_1C.get();
    if (!observer_1C) return child_24;
    auto* unregisterPair = exe::Observer_UnregisterPair(observer_1C, &self->field_8);
    self->observer_1C.address = 0;
    return unregisterPair;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_PlaneHudScreen_ApplyViewMode), "auto_planes", "PlaneHudScreen_ApplyViewMode", GAME_MEMBER(PlaneHudScreen_ApplyViewMode)},
    {EXE_ROW(fn::planes::HudPlaneScreen_Exit), "auto_planes", "HudPlaneScreen_Exit", GAME_MEMBER(HudPlaneScreen_Exit)},
    {EXE_ROW(fn::planes::BSP_PlaneHudScreen_SelectCamera), "auto_planes", "PlaneHudScreen_SelectCamera", GAME_MEMBER(PlaneHudScreen_SelectCamera)},
    {EXE_ROW(fn::planes::BSP_PlaneHudScreen_BindPlane), "auto_planes", "PlaneHudScreen_BindPlane", GAME_MEMBER(PlaneHudScreen_BindPlane)},
    {EXE_ROW(fn::planes::BSP_HudPlaneScreen_Construct), "auto_planes", "HudPlaneScreen_Construct", GAME_MEMBER(HudPlaneScreen_Construct)},
    {EXE_ROW(fn::planes::HudPlaneScreen_CollectChildren), "auto_planes", "HudPlaneScreen_CollectChildren", enter_608EF0},
    {EXE_ROW(fn::planes::BSP_HudPlaneScreen_RebuildWidgets), "auto_planes", "HudPlaneScreen_RebuildWidgets", GAME_MEMBER(HudPlaneScreen_RebuildWidgets)},
    {EXE_ROW(fn::planes::BSP_HudPlaneScreen_SetPlane), "auto_planes", "HudPlaneScreen_SetPlane", GAME_MEMBER(HudPlaneScreen_SetPlane)},
    {EXE_ROW(fn::planes::HudPlaneScreen_Enter), "auto_planes", "HudPlaneScreen_Enter", GAME_MEMBER(HudPlaneScreen_Enter)},
    {EXE_ROW(fn::planes::Object_Field198IsZero), "auto_planes", "Object_Field198IsZero", GAME_MEMBER(Object_Field198IsZero)},
    {EXE_ROW(fn::planes::PlaneSpawnCamera_OnObjectReleased), "auto_planes", "PlaneSpawnCamera_OnObjectReleased", GAME_MEMBER(PlaneSpawnCamera_OnObjectReleased)},
    {EXE_ROW(fn::planes::HudPlaneSlot_UnregisterObservers), "auto_planes", "HudPlaneSlot_UnregisterObservers", GAME_MEMBER(HudPlaneSlot_UnregisterObservers)},
};
extern "C" const x32::Fn k3a_00608280 = GAME_MEMBER(PlaneHudScreen_ApplyViewMode); extern "C" void k3_00608280(x32::Cpu& c) { k3a_00608280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00608F30 = GAME_MEMBER(HudPlaneScreen_RebuildWidgets); extern "C" void k3_00608F30(x32::Cpu& c) { k3a_00608F30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00608B60 = GAME_MEMBER(PlaneHudScreen_SelectCamera); extern "C" void k3_00608B60(x32::Cpu& c) { k3a_00608B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00608D50 = GAME_MEMBER(PlaneHudScreen_BindPlane); extern "C" void k3_00608D50(x32::Cpu& c) { k3a_00608D50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00608E60 = GAME_MEMBER(HudPlaneScreen_Construct); extern "C" void k3_00608E60(x32::Cpu& c) { k3a_00608E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00609390 = GAME_MEMBER(HudPlaneScreen_SetPlane); extern "C" void k3_00609390(x32::Cpu& c) { k3a_00609390(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
