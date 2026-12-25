// xmenub9a030e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenub9a030e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenub9a030e {
namespace {
// B9A3D0
s32 TaggedLeaf_ReadDword00BC(TaggedLeaf* self) {
    return self->field_BC;
}

// BD2FD0
void RandomThreads_Seed(RandomThreads* self, s32 extra) {
    exe::RandomState_Seed(exe::RandomThreads_GetState(self), extra);
}

// BE8CA0
String* DebugFeatureOwner_CopySelectedProfileName(DebugFeatureOwner* self, String* string) {
    auto* child_30 = self->field_30.get();
    string->length = 0;
    string->characters.address = 0;
    string->assign(*child_30);
    return string;
}

// BECDA0
Win32Platform* Win32Platform_Construct(Win32Platform* self) {
    exe::WindowPlatformBase_Construct(self);
    auto* object = &self->field_174;
    self->field_0 = kTable_Win32Platform;
    object->field_4 = exe::TextQueue_CreateSentinel();
    object->field_8 = 0;
    self->loopFinished = 0;
    self->field_D = 0;
    self->field_30 = 0;
    self->field_40 = 0;
    self->field_41 = 0;
    self->field_42 = 0;
    self->field_43 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_170 = 0;
    self->field_181 = 0;
    self->field_180 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::TaggedLeaf_ReadDword00BC), "auto_menu", "TaggedLeaf_ReadDword00BC", GAME_MEMBER(TaggedLeaf_ReadDword00BC)},
    {EXE_ROW(fn::other::BSP_RandomThreads_Seed), "auto_menu", "RandomThreads_Seed", GAME_REGISTERS(RandomThreads_Seed)},
    {EXE_ROW(fn::other::BSP_DebugFeatureOwner_CopySelectedProfileName), "auto_menu", "DebugFeatureOwner_CopySelectedProfileName", GAME_MEMBER(DebugFeatureOwner_CopySelectedProfileName)},
    {EXE_ROW(fn::other::BSP_Win32Platform_Construct), "auto_menu", "Win32Platform_Construct", GAME_MEMBER(Win32Platform_Construct)},
};
extern "C" const x32::Fn k3a_00BD2FD0 = GAME_REGISTERS(RandomThreads_Seed); extern "C" void k3_00BD2FD0(x32::Cpu& c) { k3a_00BD2FD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE8CA0 = GAME_MEMBER(DebugFeatureOwner_CopySelectedProfileName); extern "C" void k3_00BE8CA0(x32::Cpu& c) { k3a_00BE8CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BECDA0 = GAME_MEMBER(Win32Platform_Construct); extern "C" void k3_00BECDA0(x32::Cpu& c) { k3a_00BECDA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
