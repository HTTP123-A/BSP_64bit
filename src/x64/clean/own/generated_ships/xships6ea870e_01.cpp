// xships6ea870e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6ea870e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships6ea870e {
namespace {
// 6EA870
DummySubmarineClass* DummySubmarineClass_Construct(DummySubmarineClass* self) {
    exe::BulletClass_Construct(self);
    self->field_D4 = 0;
    self->field_0 = kTable_DummySubmarineClass;
    self->field_8 = 14;
    return self;
}

// 6EA8A0
s32 function_6EA8A0() {
    return kText_MDummySubmarine;
}

// 6F1EE0
void Object764_EnterCriticalSection(Object764* self) {
    auto* child_764 = self->field_764.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_764});
    ++child_764->field_18;
}

// 6F1F00
void Object764_LeaveCriticalSection(Object764* self) {
    auto* child_764 = self->field_764.get();
    --child_764->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_764});
}

// 6F22B0
float Math_MinFloatInt(Math* self, float x1) {
    const float x = float(s32(addressOf(self)));
    if (!(x > x1)) return x;
    return x1;
}

// 6F22F0
float Math_MaxFloatInt(Math* self, float x1) {
    const float x = float(s32(addressOf(self)));
    if (!(x1 > x)) return x;
    return x1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shotClass::makeDummySubmarine), "auto_ships", "DummySubmarineClass_Construct", GAME_MEMBER(DummySubmarineClass_Construct)},
    {EXE_ROW(fn::ships::function_6EA8A0), "auto_ships", "function_6EA8A0", GAME_STDCALL(function_6EA8A0)},
    {EXE_ROW(fn::other::BSP_Object764_EnterCriticalSection), "auto_ships", "Object764_EnterCriticalSection", GAME_MEMBER(Object764_EnterCriticalSection)},
    {EXE_ROW(fn::other::BSP_Object764_LeaveCriticalSection), "auto_ships", "Object764_LeaveCriticalSection", GAME_MEMBER(Object764_LeaveCriticalSection)},
    {EXE_ROW(fn::ships::Math_MinFloatInt), "auto_ships", "Math_MinFloatInt", GAME_MEMBER(Math_MinFloatInt)},
    {EXE_ROW(fn::ships::Math_MaxFloatInt), "auto_ships", "Math_MaxFloatInt", GAME_MEMBER(Math_MaxFloatInt)},
};
extern "C" const x32::Fn k3a_006F1EE0 = GAME_MEMBER(Object764_EnterCriticalSection); extern "C" void k3_006F1EE0(x32::Cpu& c) { k3a_006F1EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006F1F00 = GAME_MEMBER(Object764_LeaveCriticalSection); extern "C" void k3_006F1F00(x32::Cpu& c) { k3a_006F1F00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
