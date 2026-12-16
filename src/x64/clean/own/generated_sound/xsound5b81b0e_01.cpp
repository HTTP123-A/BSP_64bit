// xsound5b81b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound5b81b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound5b81b0e {
namespace {
// 5B81B0
Object_2* function_5B81B0(Object_1* self, Object_2* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg3 != arg5) self->field_8 = exe::function_5B6F00(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 5B82C0
// to polish: 4 places without a name
VoiceSlot* VoiceSlot_Assign(VoiceSlot* self, Object_6* source) {
    const s32 global_CE221C = g_CE221C;
    self->words = source->field_0;
    auto* child_4 = source->field_4.get();
    auto* child_42 = self->field_4.get();
    if (child_42 != child_4) {
        self->field_4.address = addressOf(child_4);
        if (child_4) call(u32(global_CE221C), 0, {advance(child_4, 4)});
        if (child_42 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_42, 4)}) == 0) callVirtual(child_42, 0);
    }
    auto* child_8 = source->field_8.get();
    auto* child_82 = self->field_8.get();
    if (child_82 != child_8) {
        self->field_8.address = addressOf(child_8);
        if (child_8) call(u32(global_CE221C), 0, {advance(child_8, 4)});
        if (child_82 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_82, 4)}) == 0) callVirtual(child_82, 0);
    }
    auto* string = &source->field_C;
    auto* string2 = &self->field_C;
    string2->assign(*string);
    self->field_14 = source->field_14;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::fn_5B81B0), "auto_sound", "function_5B81B0", GAME_MEMBER(function_5B81B0)},
    {EXE_ROW(fn::sound::BSP_VoiceSlot_Assign), "auto_sound", "VoiceSlot_Assign", GAME_MEMBER(VoiceSlot_Assign)},
};
extern "C" const x32::Fn k3a_005B81B0 = GAME_MEMBER(function_5B81B0); extern "C" void k3_005B81B0(x32::Cpu& c) { k3a_005B81B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B82C0 = GAME_MEMBER(VoiceSlot_Assign); extern "C" void k3_005B82C0(x32::Cpu& c) { k3a_005B82C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
