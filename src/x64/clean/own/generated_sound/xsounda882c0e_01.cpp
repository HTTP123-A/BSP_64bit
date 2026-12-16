// xsounda882c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda882c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda882c0e {
namespace {
// A882C0
void SoundSystem_Destruct(SoundSystem* self, s32 extra, s32 extra2) {
    self->vtable = kTable_SoundSystem;
    auto* manager = exe::SingletonLifetime_GetManager();
    exe::SingletonLifetime_Unregister(manager, g_F8BBCC);
    auto* object_3 = g_F8BBCC.get();
    if (object_3) {
        callVirtual(object_3, 0, {1});
        g_F8BBCC.address = 0;
    }
    exe::SoundConfigurationEffects_Shutdown(self);
    exe::SoundSystem_Close(self, extra2);
    const s32 value_174 = self->field_174;
    if (value_174 != 0) {
        exe::free(value_174);
        self->field_174 = 0;
    }
    exe::SoundSystem_DestructBase(self, extra);
}

// A88650
SoundAuxiliaryTree* SoundAuxiliaryTree_Construct_Provisional(SoundAuxiliaryTree* self) {
    exe::SoundAuxiliaryTree_RegisterSingletonBase_Provisional(self);
    auto* object = &self->field_4;
    self->field_0 = kTable_SoundAuxiliaryTree;
    auto* provisional = exe::STL_SoundNameTree_AllocateBlackNode_Provisional();
    object->field_4.address = addressOf(provisional);
    provisional->field_19 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// A886C0
void SoundSampleCache_Destroy(SoundSampleCache* self) {
    self->field_0 = kTable_SoundAuxiliaryTree;
    exe::SoundSampleCache_ClearAndResetWord(self);
    auto* child_4 = self->field_4.field_4.get();
    auto* object = &self->field_4;
    u32 local[2]{};
    exe::STL_SoundSampleTree_EraseRange(object, local, object, *child_4, object, child_4);
    exe::free_BF65AC(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    exe::SoundAuxiliaryTree_UnregisterSingletonBase_Provisional(self);
}

// ---- functions whose arguments come in registers
void enter_A882C0(Cpu& c) { enterPrivate(c, 0, [&] { return SoundSystem_Destruct(incoming<SoundSystem*>(c.ecx), incoming<s32>(c.ebx), incoming<s32>(c.edi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::sound::BSP_SoundSystem_Destruct), "auto_sound", "SoundSystem_Destruct", enter_A882C0},
    {EXE_ROW(fn::sound::BSP_SoundAuxiliaryTree_Construct_Provisional), "auto_sound", "SoundAuxiliaryTree_Construct_Provisional", GAME_MEMBER(SoundAuxiliaryTree_Construct_Provisional)},
    {EXE_ROW(fn::sound::SoundSampleCache_Destroy), "auto_sound", "SoundSampleCache_Destroy", GAME_MEMBER(SoundSampleCache_Destroy)},
};
extern "C" const x32::Fn k3a_00A88650 = GAME_MEMBER(SoundAuxiliaryTree_Construct_Provisional); extern "C" void k3_00A88650(x32::Cpu& c) { k3a_00A88650(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
