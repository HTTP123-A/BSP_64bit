// xsounda77730e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda77730e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda77730e {
namespace {
// A77730
bool StreamedDialogManager_IsDialogPlaying(StreamedDialogManager* self) {
    auto* child_4 = self->field_8.field_4.get();
    if (child_4->field_4C != 0) return true;
    auto* child_42 = child_4->field_4.get();
    if (child_42) {
        const s32 value_20 = child_42->field_20;
        if (value_20 != 0 && value_20 != 3) return true;
    }
    return false;
}

// A77760
void StreamedDialogManager_SetAllPaused(StreamedDialogManager* self, s32 paused) {
    self->field_215 = u8(paused);
    auto* object = &self->field_8;
    s32 value = 2;
    for (;;) {
        auto* child_4 = object->field_0->field_4.get();
        if (child_4) exe::SoundStream_SetPaused(child_4, self->field_215);
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// A77840
void StreamedDialogManager_SetChannelByte4E(StreamedDialogManager* self, s32 channel, s32 value) {
    pointer<u8>(at<s32>(&self->field_8, channel * 4))[78] = u8(value);
}

// A77860
void StreamedDialogManager_SetTargetLevel(StreamedDialogManager* self, float level) {
    self->field_224 = level;
    self->field_228 = std::fabs((self->field_220 - level) * 0.5f);
}

// A77BB0
// to polish: 2 places without a name
void LogicalDialogConfiguration_ClearReferences(LogicalDialogConfiguration* self) {
    const s32 global_CE2220 = g_CE2220;
    auto* child_10 = self->field_10.get();
    if (child_10) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_10, 4)}) == 0) callVirtual(child_10, 0);
        self->field_10.address = 0;
    }
    self->field_10.address = 0;
    auto* child_18 = self->field_18.get();
    if (child_18 && call<s32>(u32(global_CE2220), 0, {advance(child_18, 4)}) == 0) callVirtual(child_18, 0);
    self->field_18.address = 0;
}

// A77C10
void StreamedDialogManager_ClearChannels(StreamedDialogManager* self) {
    auto* object = &self->field_8;
    s32 value = 2;
    for (;;) {
        auto* child_0 = object->field_0.get();
        auto* child_4 = child_0->field_4.get();
        auto* p = &child_0->field_4;
        if (child_4) {
            letGo(child_4);
            (*p).address = 0;
        }
        auto* child_02 = object->field_0.get();
        child_02->field_4C = 0;
        child_02->field_4D = 0;
        auto* child_20 = child_02->field_20.get();
        if (child_20) {
            letGo(child_20);
            child_02->field_20.address = 0;
        }
        child_02->field_20.address = 0;
        auto* child_28 = child_02->field_28.get();
        if (child_28) {
            letGo(child_28);
            child_02->field_28.address = 0;
        }
        object = advance(object, 4);
        const s32 value2 = value - 1;
        child_02->field_28.address = 0;
        if (value == 1) break;
        value = value2;
    }
    auto* child_42 = self->field_4.get();
    auto* child_422 = (*child_42).get();
    if (!child_422) {
        self->field_208 = -1;
        return;
    }
    letGo(child_422);
    (*child_42).address = 0;
    self->field_208 = -1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_StreamedDialogManager_IsDialogPlaying), "auto_sound", "StreamedDialogManager_IsDialogPlaying", GAME_MEMBER(StreamedDialogManager_IsDialogPlaying)},
    {EXE_ROW(fn::mission::pauseDialogs), "auto_sound", "StreamedDialogManager_SetAllPaused", GAME_MEMBER(StreamedDialogManager_SetAllPaused)},
    {EXE_ROW(fn::files::BSP_StreamedDialogManager_SetChannelByte4E), "auto_sound", "StreamedDialogManager_SetChannelByte4E", GAME_MEMBER(StreamedDialogManager_SetChannelByte4E)},
    {EXE_ROW(fn::ai::BSP_StreamedDialogManager_SetTargetLevel), "auto_sound", "StreamedDialogManager_SetTargetLevel", GAME_MEMBER(StreamedDialogManager_SetTargetLevel)},
    {EXE_ROW(fn::other::BSP_LogicalDialogConfiguration_ClearReferences), "auto_sound", "LogicalDialogConfiguration_ClearReferences", GAME_MEMBER(LogicalDialogConfiguration_ClearReferences)},
    {EXE_ROW(fn::files::BSP_StreamedDialogManager_ClearChannels), "auto_sound", "StreamedDialogManager_ClearChannels", GAME_MEMBER(StreamedDialogManager_ClearChannels)},
};
extern "C" const x32::Fn k3a_00A77760 = GAME_MEMBER(StreamedDialogManager_SetAllPaused); extern "C" void k3_00A77760(x32::Cpu& c) { k3a_00A77760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A77BB0 = GAME_MEMBER(LogicalDialogConfiguration_ClearReferences); extern "C" void k3_00A77BB0(x32::Cpu& c) { k3a_00A77BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A77C10 = GAME_MEMBER(StreamedDialogManager_ClearChannels); extern "C" void k3_00A77C10(x32::Cpu& c) { k3a_00A77C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A77730 = GAME_MEMBER(StreamedDialogManager_IsDialogPlaying); extern "C" void k3_00A77730(x32::Cpu& c) { k3a_00A77730(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A77840 = GAME_MEMBER(StreamedDialogManager_SetChannelByte4E); extern "C" void k3_00A77840(x32::Cpu& c) { k3a_00A77840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A77860 = GAME_MEMBER(StreamedDialogManager_SetTargetLevel); extern "C" void k3_00A77860(x32::Cpu& c) { k3a_00A77860(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
