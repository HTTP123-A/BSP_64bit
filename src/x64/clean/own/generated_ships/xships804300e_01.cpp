// xships804300e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships804300e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships804300e {
namespace {
// 804300
void ReconDetectionRecord_Destruct(ReconDetectionRecord* self) {
    self->level = kTable_ReconDetectionRecord;
    exe::ObserverLink_DestroyBase(&self->field_14);
}

// 805230
Recon* function_805230(Recon* self, u32 arg1) {
    auto* recon = advance(self, -20);
    exe::Recon_DestroySlot(recon);
    if (arg1 & 1) exe::free(recon);
    return recon;
}

// 806400
void ReconScanClassIds_Destruct(ReconScanClassIds* self) {
    auto* p = &self->field_10;
    exe::TMPL_IntArray_Resize(p, 0);
    exe::free_BF6989(*p);
    auto* p2 = &self->field_4;
    exe::TMPL_IntArray_Resize(p2, 0);
    exe::free_BF6989(*p2);
    g_F874C8 = 0;
    self->field_0 = kText_A;
}

// 807B40
void SensorClassRegistry_ResetSingletonBase(SensorClassRegistry* self) {
    g_F874E4 = 0;
    self->data = kText_A;
}

// 807BD0
void SensorEntryList_Reserve(SensorEntryList* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 28);
    const s32 value = new_;
    const s32 value2 = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (value + i * 28 != 0) std::memcpy(pointer<void>(value + i * 28), pointer<void>(self->field_0 + i * 28), 28u);
    }
    exe::free_BF6989(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// 807C60
void SensorGuiRangeList_Reserve(SensorGuiRangeList* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->capacity >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 32);
    const s32 value = new_;
    const s32 value2 = 0;
    for (s32 i = 0; i < self->size; ++i) {
        if (value + i * 32 != 0) std::memcpy(pointer<void>(value + i * 32), pointer<void>(self->data + i * 32), 32u);
    }
    exe::free_BF6989(self->data);
    self->data = new_;
    self->capacity = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ReconDetectionRecord_Destruct), "auto_ships", "ReconDetectionRecord_Destruct", GAME_MEMBER(ReconDetectionRecord_Destruct)},
    {EXE_ROW(fn::ships::function_805230), "auto_ships", "function_805230", GAME_MEMBER(function_805230)},
    {EXE_ROW(fn::ships::ReconScanClassIds_Destruct), "auto_ships", "ReconScanClassIds_Destruct", GAME_MEMBER(ReconScanClassIds_Destruct)},
    {EXE_ROW(fn::ships::SensorClassRegistry_ResetSingletonBase), "auto_ships", "SensorClassRegistry_ResetSingletonBase", GAME_MEMBER(SensorClassRegistry_ResetSingletonBase)},
    {EXE_ROW(fn::other::BSP_SensorEntryList_Reserve), "auto_ships", "SensorEntryList_Reserve", GAME_MEMBER(SensorEntryList_Reserve)},
    {EXE_ROW(fn::hud::BSP_SensorGuiRangeList_Reserve), "auto_ships", "SensorGuiRangeList_Reserve", GAME_MEMBER(SensorGuiRangeList_Reserve)},
};
extern "C" const x32::Fn k3a_00807BD0 = GAME_MEMBER(SensorEntryList_Reserve); extern "C" void k3_00807BD0(x32::Cpu& c) { k3a_00807BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00807C60 = GAME_MEMBER(SensorGuiRangeList_Reserve); extern "C" void k3_00807C60(x32::Cpu& c) { k3a_00807C60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
