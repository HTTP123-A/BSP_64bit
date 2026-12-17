// xmenu798080e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu798080e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu798080e {
namespace {
// 798080
void MovieCameraTrack_PairKeyframe(MovieCameraTrack* self, Object_3* object) {
    if (!object || s16(object->field_DA) >= 0) return;
    auto* object2 = &self->field_68;
    auto* child_0 = self->field_68.field_4->field_0.get();
    Object_5* child_8{};
    for (;;) {
        auto* child_4 = object2->field_4.get();
        if (child_0 == child_4) return;
        child_8 = child_0->field_8.get();
        if (s16(child_8->field_DA) < 0 && child_8->field_F0 == object->field_F0) break;
        child_0 = child_0->field_0.get();
    }
    const s32 value = at<u16>(pointer<u8>(self->field_74), 960);
    object->field_DA = u16(value);
    child_8->field_DA = u16(value);
    const s32 value_74 = self->field_74;
    ++pointer<Object_6>(value_74)->field_3C0;
}

// 798C40
s32 function_798C40(s32 value) {
    return exe::MovieCameraTrack_FirstActiveKeyEntity(value + 1044);
}

// 798C50
void HudMovieCamera_ForwardToTrackModifiers(HudMovieCamera* self, float x1) {
    exe::MovieCameraTrack_ForwardToKeyModifiers(&self->field_2A4, x1);
    exe::MovieCameraTrack_ForwardToKeyModifiers(&self->field_328, x1);
}

// 798C80
void HudMovieCamera_FirstStepReseed(HudMovieCamera* self, float dt) {
    if (self->field_221 == 0) {
        if (dt > 0.0f) {
            self->field_221 = 1;
            exe::RandomThreads_Seed(1, 12345);
            exe::RandomThreads_Seed(0, 54321);
            self->items_254[17] = 0;
            self->items_254[18] = bitsOf(0.0f);
        }
    }
    else {
        ++self->items_254[17];
        self->items_254[18] = bitsOf(floatOf(self->items_254[18]) + dt);
        const float uniformFloatRange = exe::Random_UniformFloatRange(1, 0, s32(floatBits(65535.0f)));
        self->items_254[self->items_254[16]] = s32(uniformFloatRange);
        ++self->items_254[16];
        if (self->items_254[16] > 15) self->items_254[16] = 0;
    }
    exe::MovieCameraTrack_TickActiveKeys(&self->field_2A4, dt);
    exe::MovieCameraTrack_TickActiveKeys(&self->field_328, dt);
}

// 798E70
void HudMovieCamera_GetTimeSpan(HudMovieCamera* self, s32 arg1, s32 arg2) {
    float local{};
    local = floatOf(arg1);
    float local2{};
    local2 = floatOf(arg2);
    if (!self->field_514) {
        const s32 local3 = bitsOf(local);
        at<float>(pointer<u8>(bitsOf(local2)), 0) = 0.0f;
        *pointer<float>(local3) = 0.0f;
        return;
    }
    const s32 local4 = bitsOf(local);
    const s32 local22 = bitsOf(local2);
    auto* movieCameraTrack = &self->field_498;
    exe::MovieCameraTrack_GetKeyTimeSpan(movieCameraTrack, local4, local22, -1);
    const s32 value_DA = self->field_514->field_DA;
    if (s16(value_DA) >= 0) {
        exe::MovieCameraTrack_GetKeyTimeSpan(movieCameraTrack, &local2, &local, s16(value_DA));
        if (local2 > *pointer<float>(local4)) *pointer<float>(local4) = local2;
        if (*pointer<float>(local22) > local) *pointer<float>(local22) = local;
    }
}

// 799B00
MovieCameraKeyframe* MovieCameraKeyframe_Construct(MovieCameraKeyframe* self) {
    self->entity1c = kTable_MovieCameraKeyframe;
    auto* observerLink = &self->startF0;
    observerLink->field_4 = 0;
    observerLink->field_8 = 0;
    observerLink->field_C = 0;
    observerLink->object.address = 0;
    observerLink->field_10 = 1;
    observerLink->field_0 = kTable_ObserverHandleDerived;
    self->field_FC.length = 0;
    self->field_FC.characters.address = 0;
    self->field_C0 = -1.0f;
    self->field_DA = 65535;
    auto* object = observerLink->object.get();
    if (object) {
        exe::Observer_UnregisterPair(object, observerLink);
        observerLink->object.address = 0;
    }
    self->field_24 = 0;
    self->field_50 = 0.0f;
    self->field_54 = 0.0f;
    self->field_4C = 0.0f;
    self->field_40 = 0.0f;
    self->field_44 = self->field_50;
    self->field_48 = self->field_54;
    self->field_34 = 0.0f;
    self->field_38 = self->field_44;
    self->field_3C = self->field_48;
    self->field_C8 = 1.0f;
    self->field_C4 = 1.0f;
    self->field_78 = 0.0f;
    self->field_70 = 0.0f;
    self->field_74 = 1.0f;
    self->field_64 = 0.0f;
    self->field_68 = self->field_74;
    self->field_6C = self->field_78;
    self->field_58 = 0.0f;
    self->field_5C = self->field_68;
    self->field_60 = self->field_6C;
    self->field_F0 = 0.0f;
    self->field_F4 = 0.0f;
    self->field_DC = 0;
    self->field_E8 = 0;
    self->field_BC = 0;
    self->idDa = 0;
    self->field_F8 = 0;
    self->field_E4.address = 0;
    self->field_EC.address = 0;
    self->field_D8 = 0;
    self->field_D9 = 0;
    self->field_25 = 0;
    self->field_20.address = 0;
    self->field_30 = 0;
    self->field_26 = 1;
    self->field_D0 = 1.0f;
    self->field_CC = 1.0f;
    self->field_27 = 1;
    self->field_D4 = 0.5f;
    self->field_28 = 1;
    self->field_2C = 1;
    return self;
}

// 799CA0
void MovieCameraKeyframe_Destruct(MovieCameraKeyframe* self) {
    self->entity1c = kTable_MovieCameraKeyframe;
    auto* child_E4 = self->field_E4.get();
    if (child_E4) {
        callVirtual(child_E4, 0, {1});
        self->field_E4.address = 0;
    }
    auto* child_20 = self->field_20.get();
    if (child_20 && child_20->movieCameraKeyframe_20.get() == self) child_20->movieCameraKeyframe_20.address = 0;
    auto* child_EC = self->field_EC.get();
    if (child_EC) callVirtual(child_EC, 0, {1});
    auto* observerLink = &self->startF0;
    self->field_EC.address = 0;
    auto* object = observerLink->object.get();
    if (object) {
        exe::Observer_UnregisterPair(object, observerLink);
        observerLink->object.address = 0;
    }
    self->field_FC.destroy();
    exe::ObserverLink_DestroyBase(observerLink);
}

// 799D70
// to polish: block left with break
u8 MovieCameraKeyframe_SetEntity(MovieCameraKeyframe* self, Observer* observer_3D02) {
    s32 value{};
    do {
        if (observer_3D02) {
            if (observer_3D02->field_5E != 0) {
                observer_3D02 = nullptr;
                value = 0;
                break;
            }
            if (callVirtual<bool>(observer_3D02, 23, {24})) {
                observer_3D02 = observer_3D02->observer_3D0.get();
                value = 1;
                break;
            }
        }
        value = 1;
    } while (false);
    if (self->startF0.object.get() != observer_3D02) {
        auto* object = self->startF0.object.get();
        auto* observerLink = &self->startF0;
        if (object != observer_3D02) {
            if (object) exe::Observer_UnregisterPair(object, observerLink);
            observerLink->object.address = addressOf(observer_3D02);
            if (observer_3D02) exe::Observer_RegisterPair(observer_3D02, observerLink);
        }
    }
    return u8(value);
}

// 799DE0
void MovieKeyframe_SetModifier(MovieKeyframe* self, Object_19* object) {
    auto* child_E4 = self->field_E4.get();
    if (child_E4) {
        callVirtual(child_E4, 0, {1});
        self->field_E4.address = 0;
    }
    self->field_E4.address = addressOf(object);
    callVirtual(object, 1, {self});
    if (callVirtual<s32>(self->field_E4.get(), 12) == 3) {
        auto* child_1C = self->field_1C.get();
        self->field_25 = 1;
        if (child_1C) {
            if (!callVirtual<bool>(child_1C, 23, {15})) {
                if (callVirtual<bool>(self->field_1C.get(), 23, {6})) self->field_C0 = 0.5235988f;
            }
            else {
                self->field_C0 = 0.69813174f;
                if (self->field_E4->field_78 != 0) {
                    auto* singleton = exe::GameTuning_GetSingleton(0);
                    self->field_C0 = singleton->field_84 * self->field_C0;
                }
            }
        }
    }
}

// 79A190
void MovieCameraTrack_Destruct(MovieCameraTrack* self) {
    self->field_0 = kTable_MovieCameraTrack;
    self->field_74 = 0;
    auto* child_0 = self->field_68.field_4->field_0.get();
    auto* object = &self->field_68;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) {
            exe::function_796800(object);
            return;
        }
        auto* child_8 = child_0->field_8.get();
        if (child_8) callVirtual(child_8, 0, {1});
        child_0->field_8.address = 0;
        if (child_0 != object->field_4.get() || child_0 != object->field_4.get()) {
            (*child_0->field_4.get()).address = child_0->field_0.address;
            child_0->field_0->field_4.address = child_0->field_4.address;
            exe::free(child_0);
            --object->field_8;
        }
        child_0 = object->field_4->field_0.get();
    }
}

// 79D020
HudMovieCamera* HudMovieCamera_Construct(HudMovieCamera* self) {
    exe::CameraMover_ConstructBase(self);
    self->field_0 = kTable_HudMovieCamera;
    self->field_10 = kTable_HudMovieCamera_;
    self->field_24 = kTable_HudMovieCamera__;
    self->field_170 = kTable_HudMovieCamera___;
    part<u8>(self->field_328.field_68.field_4, 0) = 0;
    part<u8>(self->field_328.field_68.field_4, 1) = 0;
    part<u8>(self->field_328.field_68.field_4, 2) = 0;
    part<u8>(self->field_328.field_68.field_4, 3) = 0;
    part<u8>(self->field_328.field_68.field_8, 0) = 0;
    part<u8>(self->field_328.field_68.field_8, 1) = 0;
    part<u8>(self->field_328.field_68.field_8, 2) = 0;
    part<u8>(self->field_328.field_68.field_8, 3) = 0;
    self->field_328.field_74 = bitsOf(0.0f);
    self->field_3A0 = 0.0f;
    self->field_3A4 = 0.0f;
    self->field_3A8 = 0.0f;
    auto* object = &self->field_47C;
    self->field_3AC = 1.0f;
    self->field_414 = kTable_MovieCameraTrack;
    object->field_4 = exe::function_7967E0();
    object->field_8 = 0;
    self->hudMovieCamera_488.address = 0;
    self->field_48C = 0.0f;
    self->field_494 = 0;
    self->field_478 = 0;
    auto* object2 = as<Object_22>(&self->field_498.field_68);
    self->field_498.field_0 = kTable_MovieCameraTrack;
    object2->field_4 = exe::function_7967E0();
    object2->field_8 = 0;
    self->field_510 = 0.0f;
    self->field_518 = 0;
    self->field_498.field_64 = 0;
    self->field_524 = 0.0f;
    self->field_520 = 0.0f;
    self->field_51C = 0.0f;
    self->field_3B4 = 0.0f;
    self->field_3B0 = 0.0f;
    self->field_328.field_68.field_0 = 0;
    self->field_3C0 = 0;
    self->hudMovieCamera_488.address = addressOf(self);
    self->field_498.field_74 = addressOf(self);
    self->field_568 = 0;
    self->field_328.field_68.field_1 = 0;
    self->field_404 = 0;
    self->field_410 = 0.69813174f;
    exe::RandomThreads_Seed(1, 123);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::MovieCameraTrack_PairKeyframe), "auto_menu", "MovieCameraTrack_PairKeyframe", GAME_MEMBER(MovieCameraTrack_PairKeyframe)},
    {EXE_ROW(fn::menu::fn_798C40), "auto_menu", "function_798C40", GAME_MEMBER(function_798C40)},
    {EXE_ROW(fn::menu::HudMovieCamera_ForwardToTrackModifiers), "auto_menu", "HudMovieCamera_ForwardToTrackModifiers", GAME_MEMBER(HudMovieCamera_ForwardToTrackModifiers)},
    {EXE_ROW(fn::menu::HudMovieCamera_FirstStepReseed), "auto_menu", "HudMovieCamera_FirstStepReseed", GAME_MEMBER(HudMovieCamera_FirstStepReseed)},
    {EXE_ROW(fn::menu::HudMovieCamera_GetTimeSpan), "auto_menu", "HudMovieCamera_GetTimeSpan", GAME_MEMBER(HudMovieCamera_GetTimeSpan)},
    {EXE_ROW(fn::camera::MovieCameraKeyframe_Construct), "auto_menu", "MovieCameraKeyframe_Construct", GAME_MEMBER(MovieCameraKeyframe_Construct)},
    {EXE_ROW(fn::menu::MovieCameraKeyframe_Destruct), "auto_menu", "MovieCameraKeyframe_Destruct", GAME_MEMBER(MovieCameraKeyframe_Destruct)},
    {EXE_ROW(fn::camera::MovieCameraKeyframe_SetEntity), "auto_menu", "MovieCameraKeyframe_SetEntity", GAME_MEMBER(MovieCameraKeyframe_SetEntity)},
    {EXE_ROW(fn::app::BSP_MovieKeyframe_SetModifier), "auto_menu", "MovieKeyframe_SetModifier", GAME_MEMBER(MovieKeyframe_SetModifier)},
    {EXE_ROW(fn::camera::MovieCameraTrack_Destruct), "auto_menu", "MovieCameraTrack_Destruct", GAME_MEMBER(MovieCameraTrack_Destruct)},
    {EXE_ROW(fn::camera::BSP_HudMovieCamera_Construct), "auto_menu", "HudMovieCamera_Construct", GAME_MEMBER(HudMovieCamera_Construct)},
};
extern "C" const x32::Fn k3a_0079D020 = GAME_MEMBER(HudMovieCamera_Construct); extern "C" void k3_0079D020(x32::Cpu& c) { k3a_0079D020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00798080 = GAME_MEMBER(MovieCameraTrack_PairKeyframe); extern "C" void k3_00798080(x32::Cpu& c) { k3a_00798080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00798C40 = GAME_MEMBER(function_798C40); extern "C" void k3_00798C40(x32::Cpu& c) { k3a_00798C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00799B00 = GAME_MEMBER(MovieCameraKeyframe_Construct); extern "C" void k3_00799B00(x32::Cpu& c) { k3a_00799B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00799D70 = GAME_MEMBER(MovieCameraKeyframe_SetEntity); extern "C" void k3_00799D70(x32::Cpu& c) { k3a_00799D70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00799DE0 = GAME_MEMBER(MovieKeyframe_SetModifier); extern "C" void k3_00799DE0(x32::Cpu& c) { k3a_00799DE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079A190 = GAME_MEMBER(MovieCameraTrack_Destruct); extern "C" void k3_0079A190(x32::Cpu& c) { k3a_0079A190(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
