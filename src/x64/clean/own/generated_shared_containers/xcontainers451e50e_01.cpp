// xcontainers451e50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcontainers451e50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout451e50e {
namespace {
// 4B4E60
s32 MenuRecordVector_ElementAddress(Object_13* self, s32 index) {
    checked::checkIndex<1076>(self, u32(index));
    return s32(u32(self->field_4) + u32(index) * 1076);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_4B4E60), "auto_shared_containers", "MenuRecordVector_ElementAddress", GAME_MEMBER(MenuRecordVector_ElementAddress)},
};
extern "C" const x32::Fn k3a_004B4E60 = GAME_MEMBER(MenuRecordVector_ElementAddress); extern "C" void k3_004B4E60(x32::Cpu& c) { k3a_004B4E60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
