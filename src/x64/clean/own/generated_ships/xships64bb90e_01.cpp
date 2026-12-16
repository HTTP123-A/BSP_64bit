// xships64bb90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships64bb90e_calls.h"

namespace game::xships64bb90e {
namespace {
// 64BB90
void HudShipStatusScreen_Register(Unknown* self) {
    exe::FrontEndScreen_Register(self);
    EffectHandle effectHandle{};
    auto* acquire = exe::EffectHandle_Acquire(&effectHandle, 1, 1);
    auto* acquire2 = (*acquire).get();
    auto* child_C = self->field_C.get();
    s32 global_CE2220{};
    if (child_C == acquire2) {
        global_CE2220 = g_CE2220;
    }
    else {
        self->field_C.address = addressOf(acquire2);
        hold(acquire2);
        global_CE2220 = g_CE2220;
        if (child_C && call<s32>(u32(global_CE2220), 0, {&child_C->field_4}) == 0) callVirtual(child_C, 0);
    }
    auto* child_0 = effectHandle.field_0.get();
    if (child_0 && call<s32>(u32(global_CE2220), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
    auto* acquire3 = exe::EffectHandle_Acquire(&effectHandle, 2, 1);
    auto* acquire32 = (*acquire3).get();
    auto* child_10 = self->field_10.get();
    if (child_10 != acquire32) {
        self->field_10.address = addressOf(acquire32);
        hold(acquire32);
        if (child_10) {
            auto* p = &child_10->field_4;
            if (call<s32>(u32(global_CE2220), p, {p}) == 0) callVirtual(child_10, 0);
        }
    }
    auto* child_02 = effectHandle.field_0.get();
    if (child_02 && call<s32>(u32(global_CE2220), 0, {&child_02->field_4}) == 0) callVirtual(child_02, 0);
    auto* acquire4 = exe::EffectHandle_Acquire(&effectHandle, 3, 1);
    auto* acquire42 = (*acquire4).get();
    auto* child_14 = self->field_14.get();
    if (child_14 != acquire42) {
        self->field_14.address = addressOf(acquire42);
        hold(acquire42);
        if (child_14) {
            auto* p2 = &child_14->field_4;
            if (call<s32>(u32(global_CE2220), p2, {p2}) == 0) callVirtual(child_14, 0);
        }
    }
    auto* child_03 = effectHandle.field_0.get();
    if (child_03 && call<s32>(u32(global_CE2220), 0, {&child_03->field_4}) == 0) callVirtual(child_03, 0);
    auto* acquire5 = exe::EffectHandle_Acquire(&effectHandle, 4, 1);
    auto* acquire52 = (*acquire5).get();
    auto* child_18 = self->field_18.get();
    if (child_18 != acquire52) {
        self->field_18.address = addressOf(acquire52);
        hold(acquire52);
        if (child_18) {
            auto* p3 = &child_18->field_4;
            if (call<s32>(u32(global_CE2220), p3, {p3}) == 0) callVirtual(child_18, 0);
        }
    }
    auto* child_04 = effectHandle.field_0.get();
    if (child_04 && call<s32>(u32(global_CE2220), 0, {&child_04->field_4}) == 0) callVirtual(child_04, 0);
    self->field_44 = -1.0f;
    self->field_128 = 0.0f;
    self->field_12C = 0.0f;
    self->field_124 = 0.0f;
    callVirtual(self, 5);
    struct { String part; u8 rest[12]; } string_{};
    String& string = string_.part;
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->guiWidget_F8, advance(&string, 8));
    self->field_24 = resolvedPosition->x;
    self->field_28 = resolvedPosition->y;
    self->field_2C = resolvedPosition->z;
    callVirtual(self->field_40.get(), 13, {0});
    auto* object = &self->field_D8;
    s32 value = 4;
    for (;;) {
        callVirtual(object->field_0.get(), 13, {1});
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* object2 = &self->field_170;
    self->field_100 = 0;
    self->field_155 = 0;
    self->field_156 = 0;
    self->field_157 = 0;
    self->field_158 = 0.0f;
    self->field_14C = 0;
    self->field_150 = -1;
    self->field_144 = 1;
    auto* observer_14 = object2->observer_14.get();
    if (observer_14) {
        exe::Observer_UnregisterPair(observer_14, object2);
        object2->observer_14.address = 0;
    }
    self->field_160 = -1.0f;
    self->field_8 = 0;
    self->field_105 = 0;
    self->field_106 = 0;
    self->field_107 = 0;
    self->field_104 = 0;
    self->field_119 = 0;
    self->field_30 = 0.0f;
    string.construct(pointer<char>(kText_environment_environment_unavailable_fsb));
    Ref<Object_6> local{};
    auto* acquireByName = exe::SoundSampleCache_AcquireByName(g_F8BBE8, &local, &string);
    auto* acquireByName2 = (*acquireByName).get();
    auto* child_1C = self->field_1C.get();
    if (child_1C != acquireByName2) {
        self->field_1C.address = addressOf(acquireByName2);
        hold(acquireByName2);
        if (child_1C && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_1C->field_4}) == 0) callVirtual(child_1C, 0);
    }
    auto* local2 = local.get();
    if (local2) {
        letGo(local2);
        local.address = 0;
    }
    string.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::HudShipStatusScreen_Register), "auto_ships", "HudShipStatusScreen_Register", GAME_MEMBER(HudShipStatusScreen_Register)},
};
const bool installed = install(rows);
}  // namespace
}
