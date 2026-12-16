// xscene8f4c50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8f4c50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene8f4c50e {
namespace {
// 8F4DD0
CEnum* CEnum_ConstructStorage(CEnum* self) {
    self->field_0 = kTable_CEnum;
    self->field_4.field_0 = kTable_CEnum_;
    self->field_8 = 0;
    std::memset(&self->field_C, 0, 256u);
    auto* string = &self->field_114;
    self->field_10C = 9999;
    self->field_110 = 0;
    string->length = 0;
    string->characters.address = 0;
    exe::NativeString_Resize(string, 1, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::rdata::rdata_D162D4), u32(string->length));
    self->field_11C = 0;
    return self;
}

// 8F4E70
void CEnum_DestroyOrdinary(CEnum* self) {
    self->field_0 = kTable_CEnum;
    auto* enumSymbolMap = &self->field_4;
    exe::EnumSymbolMap_Clear(enumSymbolMap);
    self->field_114.destroy();
    enumSymbolMap->field_0 = kTable_CEnum_;
    exe::EnumSymbolMap_Clear(enumSymbolMap);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_CEnum_ConstructStorage), "auto_scene", "CEnum_ConstructStorage", GAME_MEMBER(CEnum_ConstructStorage)},
    {EXE_ROW(fn::scene::CEnum_DestroyOrdinary), "auto_scene", "CEnum_DestroyOrdinary", GAME_MEMBER(CEnum_DestroyOrdinary)},
};
extern "C" const x32::Fn k3a_008F4DD0 = GAME_MEMBER(CEnum_ConstructStorage); extern "C" void k3_008F4DD0(x32::Cpu& c) { k3a_008F4DD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
