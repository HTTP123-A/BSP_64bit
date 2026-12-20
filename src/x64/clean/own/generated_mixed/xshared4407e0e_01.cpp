// xshared4407e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared4407e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared4407e0e {
namespace {
// 4407E0
s32 function_4407E0(u32) {
    return 0;
}

// 4407F0
bool function_4407F0() {
    return true;
}

// 443040
s32 catapult_class_kind() {
    return 40;
}

// 443050
s32 function_443050() {
    return kText_MCatapult;
}

// 448340
DialogCommandHidePanel* function_448340(DialogCommandHidePanel* self, u32 arg1) {
    self->field_0 = kTable_DialogCommandHidePanel;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4483A0
s32 function_4483A0() {
    return 2;
}

// 4483C0
s32 function_4483C0() {
    return 3;
}

// 454970
Object_2* function_454970(Object_2* self, Object_3* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    return self;
}

// 455A80
Object_6* entity_track_find_time(BSP* self, Object_6* object, float x2) {
    auto* child_0 = self->field_108.field_4->field_0.get();
    auto* object2 = &self->field_108;
    u32 value = addressOf(self) & 0xFFFFFFu;
    object->field_0.address = 0;
    object->field_4.address = 0;
    self->field_114.address = addressOf(object2);
    self->field_118.address = addressOf(child_0);
    for (;;) {
        auto* child_4 = object2->field_4.get();
        checked::checkIteratorOwner(self->field_114.address, addressOf(object2));
        if (self->field_118.get() == child_4) break;
        checked::checkIteratorNode(self->field_114.address, self->field_118.address);
        auto* child_118 = self->field_118.get();
        if (child_118->field_8->field_4 > x2) {
            object->field_0.address = self->field_114.address;
            object->field_4.address = addressOf(child_118);
            value = (value & 0xFFFFFFu) | 0x1000000u;
        }
        checked::checkIteratorNode(self->field_114.address, self->field_118.address);
        self->field_118.address = self->field_118->field_0.address;
    }
    if (value >> 24 != 0u) return object;
    auto* child_42 = object2->field_4.get();
    self->field_114.address = addressOf(object2);
    self->field_118.address = addressOf(child_42);
    checked::checkIterator(addressOf(object2) != 0);
    auto* child_43 = self->field_118->field_4.get();
    self->field_118.address = addressOf(child_43);
    checked::checkIterator(addressOf(child_43) != at<u32>(self->field_114.address, 4));
    auto* child_1182 = self->field_118.get();
    object->field_0.address = self->field_114.address;
    object->field_4.address = addressOf(child_1182);
    return object;
}

// 456C30
void thunk_STL_List_Tidy(Object_9* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    exe::free(self->field_4);
    self->field_4.address = 0;
}

// 45AFD0
// to polish: 2 places without a name
void function_45AFD0(Object_11* self, float* to) {
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(s32(self->field_8.address) - value_4 >> 2) : 0u;
    if (value_4 == 0 || value >= u32(self->field_C - value_4 >> 2)) {
        auto* child_8 = self->field_8.get();
        checked::checkIteratorRange(value_4, addressOf(child_8));
        u32 local[2]{};
        exe::STL_CheckedFloatVector_InsertOne(self, local, self, child_8, to);
        return;
    }
    auto* object = advance(self->field_8.get(), 4);
    at<float>(object, -4) = *to;
    self->field_8.address = addressOf(object);
}

// 45C4D0
Win32FileWriter* function_45C4D0(Win32FileWriter* self, u32 arg1) {
    self->field_0 = kTable_Win32FileWriter;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_4407E0), "auto_mixed", "function_4407E0", GAME_STDCALL(function_4407E0)},
    {EXE_ROW(fn::mixed::function_4407F0), "auto_mixed", "function_4407F0", GAME_STDCALL(function_4407F0)},
    {EXE_ROW(fn::mixed::catapult_class_kind), "auto_mixed", "catapult_class_kind", GAME_STDCALL(catapult_class_kind)},
    {EXE_ROW(fn::mixed::function_443050), "auto_mixed", "function_443050", GAME_STDCALL(function_443050)},
    {EXE_ROW(fn::mixed::function_448340), "auto_mixed", "function_448340", GAME_MEMBER(function_448340)},
    {EXE_ROW(fn::mixed::function_4483A0), "auto_mixed", "function_4483A0", GAME_STDCALL(function_4483A0)},
    {EXE_ROW(fn::mixed::function_4483C0), "auto_mixed", "function_4483C0", GAME_STDCALL(function_4483C0)},
    {EXE_ROW(fn::mixed::function_454970), "auto_mixed", "function_454970", GAME_MEMBER(function_454970)},
    {EXE_ROW(fn::mixed::entity_track_find_time), "auto_mixed", "entity_track_find_time", GAME_MEMBER(entity_track_find_time)},
    {EXE_ROW(fn::mixed::thunk_STL_List_Tidy), "auto_mixed", "thunk_STL_List_Tidy", GAME_MEMBER(thunk_STL_List_Tidy)},
    {EXE_ROW(fn::shared::fn_45AFD0), "auto_mixed", "function_45AFD0", GAME_MEMBER(function_45AFD0)},
    {EXE_ROW(fn::mixed::function_45C4D0), "auto_mixed", "function_45C4D0", GAME_MEMBER(function_45C4D0)},
};
extern "C" const x32::Fn k3a_0045AFD0 = GAME_MEMBER(function_45AFD0); extern "C" void k3_0045AFD0(x32::Cpu& c) { k3a_0045AFD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
