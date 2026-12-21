// xscene468cd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene468cd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout468cd0 {
namespace {
// BC7A60
s32 NativeTaggedBCBD_ReadDword08(Object_8* self) {
    return self->field_8;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::NativeTaggedBCBD_ReadDword08), "lanec_shared_scene", "NativeTaggedBCBD_ReadDword08", GAME_MEMBER(NativeTaggedBCBD_ReadDword08)},
};
const bool installed = install(rows);
}  // namespace
}
