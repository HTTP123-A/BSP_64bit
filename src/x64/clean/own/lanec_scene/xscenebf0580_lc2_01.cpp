// xscenebf0580_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebf0580_lc2_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebf0580_lc2 {
namespace {
// BF0580
StreamWriterChunk* StreamWriterChunk_CopyConstruct(StreamWriterChunk* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    self->field_8 = at<s32>(string, 8);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_StreamWriterChunk_CopyConstruct), "lanec_scene", "StreamWriterChunk_CopyConstruct", GAME_MEMBER(StreamWriterChunk_CopyConstruct)},
};
extern "C" const x32::Fn k3a_00BF0580 = GAME_MEMBER(StreamWriterChunk_CopyConstruct); extern "C" void k3_00BF0580(x32::Cpu& c) { k3a_00BF0580(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
