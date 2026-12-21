// xai410e00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/ai/bot_states.h"
#include "xai410e00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai410e00e {
namespace {
// 410E00
void TimeFreqPair_Write(TimeFreqPair* self, s32 arg1, s32 arg2, Object_2* object) {
    ArchiveWriterRef& archiveWriterRef = argumentObject<ArchiveWriterRef>(1);
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_freq, 2, self->field_0});
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_time, 2, self->field_4});
    exe::ArchiveWriterRef_Destroy(&archiveWriterRef);
}

// 410FE0
void BotStatePairs_Fill(BotStatePairs* self, s32 i, Object_5* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 4112E0
// to polish: 4 places without a name
void BotStatePairs_ShiftBackward(Object_6* object, Object_6* object2, s32 arg3) {
    if (object != object2) {
        Object_7* object3 = pointer<Object_7>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

const bool registryTwins = native64::registerTwin<ai::BotStatesShell, ai::BotStates, native64::BotStatesMarshal, ai::Registries::owners>();

// 411350
s32 BotStateRegistry_IndexOf(BotStateRegistry* self, s32 arg1) {
    // The original scans through a match and still writes the missing index.
    const auto& names = ai::statesOf(self);
    for (const auto& entry : names.items) {
        if (native64::shellAddress(entry.state) == u32(arg1)) checked::checkIterator(names.items.size() <= names.capacity);
    }
    return -1;
}

// 4113C0
s32 BotStateRegistry_FindName(BotStateRegistry* self, s32 arg1) {
    const auto& names = ai::statesOf(self);
    for (const auto& entry : names.items)
        if (native64::shellAddress(entry.state) == u32(arg1)) return s32(native64::shellAddress(entry.name));
    return 0;
}

// 411430
s32 BotStateRegistry_NameOrUndefined(BotStateRegistry* self, s32 arg1) {
    const s32 name = exe::BotStateRegistry_FindName(self, arg1);
    if (name != 0) return name;
    return kText_undefined_state_name;
}

// 411450
void BotStateRegistry_WriteCurrent(BotStateRegistry* self, Object_11* slot, Object_12* archive) {
    callVirtual(archive, 3, {0, kText_stateIndex, 1, exe::BotStateRegistry_IndexOf(self, slot->field_4)});
}

// 411550
Object_15* std_logic_error_what(Logic_error_std* self) {
    if (u32(self->field_C.field_18) < 16u) return as<Object_15>(&self->field_C.field_4);
    return pointer<Object_15>(at<s32>(&self->field_C, 4));
}

// 411560
Logic_error_std* function_411560(Logic_error_std* self, u32 arg1) {
    self->field_0 = kTable_logic_error_std;
    if (u32(self->field_C.field_18) >= 16u) exe::free(at<s32>(&self->field_C, 4));
    self->field_C.field_18 = 15;
    self->field_C.field_14 = 0;
    self->field_C.field_4 = 0;
    exe::AllocatorExceptionBase_Cleanup(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4116D0
void BotStateRegistry_Destroy(BotStateRegistry* self) {
    self->profileWord00 = kTable_BotStateRegistry;
    auto* block = ai::statesOf(self).block;
    ai::Registries::owners().drop(ai::Registries::key(self));
    auto& vector = ai::stateVectorOf(self);
    vector.first = vector.last = vector.limit = 0;
    if (block) exe::free(block);
}

// 411810
BotStateRegistry* BotStateRegistry_ScalarDelete(BotStateRegistry* self, u32 arg1) {
    BotStateRegistry_Destroy(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4118D0
Logic_error_std* NativeLegacyLogicError_Copy(Logic_error_std* self, s32 arg1) {
    exe::exception(self, arg1);
    auto* legacySboString = &self->field_C;
    self->field_0 = kTable_logic_error_std;
    legacySboString->field_18 = 15;
    legacySboString->field_14 = 0;
    legacySboString->field_4 = 0;
    exe::LegacySboString_AssignSubstring(legacySboString, arg1 + 12, 0, -1);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TimeFreqPair_Write), "auto_ai", "TimeFreqPair_Write", GAME_MEMBER(TimeFreqPair_Write)},
    {EXE_ROW(fn::ai::BotStatePairs_Fill), "auto_ai", "BotStatePairs_Fill", GAME_REGISTERS(BotStatePairs_Fill)},
    {EXE_ROW(fn::ai::BotStatePairs_ShiftBackward), "auto_ai", "BotStatePairs_ShiftBackward", GAME_CDECL(BotStatePairs_ShiftBackward)},
    {EXE_ROW(fn::other::BSP_BotStateRegistry_IndexOf), "auto_ai", "BotStateRegistry_IndexOf", GAME_MEMBER(BotStateRegistry_IndexOf)},
    {EXE_ROW(fn::other::BSP_BotStateRegistry_FindName), "auto_ai", "BotStateRegistry_FindName", GAME_MEMBER(BotStateRegistry_FindName)},
    {EXE_ROW(fn::other::BSP_BotStateRegistry_NameOrUndefined), "auto_ai", "BotStateRegistry_NameOrUndefined", GAME_MEMBER(BotStateRegistry_NameOrUndefined)},
    {EXE_ROW(fn::other::BSP_BotStateRegistry_WriteCurrent), "auto_ai", "BotStateRegistry_WriteCurrent", GAME_MEMBER(BotStateRegistry_WriteCurrent)},
    {EXE_ROW(fn::ai::std_logic_error_what), "auto_ai", "std_logic_error_what", GAME_MEMBER(std_logic_error_what)},
    {EXE_ROW(fn::ai::function_411560), "auto_ai", "function_411560", GAME_MEMBER(function_411560)},
    {EXE_ROW(fn::other::BSP_BotStateRegistry_Destroy), "auto_ai", "BotStateRegistry_Destroy", GAME_MEMBER(BotStateRegistry_Destroy)},
    {EXE_ROW(fn::ai::BotStateRegistry_ScalarDelete), "auto_ai", "BotStateRegistry_ScalarDelete", GAME_MEMBER(BotStateRegistry_ScalarDelete)},
    {EXE_ROW(fn::other::BSP_NativeLegacyLogicError_Copy), "auto_ai", "NativeLegacyLogicError_Copy", GAME_MEMBER(NativeLegacyLogicError_Copy)},
};
extern "C" const x32::Fn k3a_00410E00 = GAME_MEMBER(TimeFreqPair_Write); extern "C" void k3_00410E00(x32::Cpu& c) { k3a_00410E00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00411350 = GAME_MEMBER(BotStateRegistry_IndexOf); extern "C" void k3_00411350(x32::Cpu& c) { k3a_00411350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004113C0 = GAME_MEMBER(BotStateRegistry_FindName); extern "C" void k3_004113C0(x32::Cpu& c) { k3a_004113C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00411430 = GAME_MEMBER(BotStateRegistry_NameOrUndefined); extern "C" void k3_00411430(x32::Cpu& c) { k3a_00411430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00411450 = GAME_MEMBER(BotStateRegistry_WriteCurrent); extern "C" void k3_00411450(x32::Cpu& c) { k3a_00411450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004116D0 = GAME_MEMBER(BotStateRegistry_Destroy); extern "C" void k3_004116D0(x32::Cpu& c) { k3a_004116D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004118D0 = GAME_MEMBER(NativeLegacyLogicError_Copy); extern "C" void k3_004118D0(x32::Cpu& c) { k3a_004118D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
