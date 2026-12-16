// xships807e60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships807e60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships807e60e {
namespace {
// 807E60
void SensorGuiRangeList_Resize(SensorGuiRangeList* self, s32 arg1) {
    if (arg1 > self->capacity) exe::SensorGuiRangeList_Reserve(self, arg1);
    const s32 size = self->size;
    if (size < arg1) {
        s32 value = size * 32;
        s32 value2 = arg1 - size;
        for (;;) {
            Object_2* object = pointer<Object_2>(self->data + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_10 = 0;
                object->field_14 = 0;
                object->field_18 = 0;
                object->field_1C = 0;
            }
            value += 32;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->size) --self->size;
    self->size = arg1;
}

// 808230
void SensorTableRow_Destruct(SensorTableRow* self) {
    auto* sensorGuiRangeList = &self->field_54;
    exe::SensorGuiRangeList_Resize(sensorGuiRangeList, 0);
    exe::free(sensorGuiRangeList->data);
    exe::destroyArray(self, 12, 7, kFunction_SensorEntryList_Destroy);
}

// 808C20
void TMPL_RefPtrArray_Resize(Object_4* self, s32 count) {
    if (count > self->field_8) exe::TMPL_RefPtrArray_Reserve(self, count);
    for (s32 i = self->field_4; i < count; ++i) {
        auto* p = as<s32>(self->field_0.get() + i);
        if (p) *p = 0;
    }
    while (count < self->field_4) {
        --self->field_4;
        const s32 value_4 = self->field_4;
        auto* child_0 = self->field_0.get();
        auto* child_02 = child_0[value_4].get();
        auto* p2 = as<s32>(child_0 + value_4);
        if (child_02) {
            letGo(child_02);
            *p2 = 0;
        }
    }
    self->field_4 = count;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_SensorGuiRangeList_Resize), "auto_ships", "SensorGuiRangeList_Resize", GAME_MEMBER(SensorGuiRangeList_Resize)},
    {EXE_ROW(fn::other::BSP_SensorTableRow_Destruct_00808230), "auto_ships", "SensorTableRow_Destruct", GAME_MEMBER(SensorTableRow_Destruct)},
    {EXE_ROW(fn::other::TMPL_RefPtrArray_Resize_00808C20), "auto_ships", "TMPL_RefPtrArray_Resize", GAME_MEMBER(TMPL_RefPtrArray_Resize)},
};
extern "C" const x32::Fn k3a_00807E60 = GAME_MEMBER(SensorGuiRangeList_Resize); extern "C" void k3_00807E60(x32::Cpu& c) { k3a_00807E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00808C20 = GAME_MEMBER(TMPL_RefPtrArray_Resize); extern "C" void k3_00808C20(x32::Cpu& c) { k3a_00808C20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
