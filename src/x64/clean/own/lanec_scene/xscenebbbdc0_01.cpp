// xscenebbbdc0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebbbdc0_calls.h"

namespace game::xscenebbbdc0 {
namespace {
// BBBDC0
u8 RawInflateStream_IsOpen(RawInflateStream* self) {
    return self->field_9;
}

// BBC1C0
void RawInflateStream_WriteNoop(u32, u32, u32) {

}

// BBC650
CausticsFactory* CausticsFactory_ScalarDelete(CausticsFactory* self, u32 arg1) {
    self->field_0 = kTable_ProceduralFactory;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BBC7A0
ShoreWaveFactory* ShoreWaveFactory_ScalarDelete(ShoreWaveFactory* self, u32 arg1) {
    self->field_0 = kTable_ProceduralFactory;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BBC890
WaterTextureSourceTable* TableCausticsFactory_ScalarDelete(WaterTextureSourceTable* self, u32 arg1) {
    self->slots = kTable_ProceduralFactory;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BBC8E0
WaterTextureSourceTable* TableShoreWaveFactory_ScalarDelete(WaterTextureSourceTable* self, u32 arg1) {
    self->slots = kTable_ProceduralFactory;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::RawInflateStream_IsOpen), "lanec_scene", "RawInflateStream_IsOpen", GAME_MEMBER(RawInflateStream_IsOpen)},
    {EXE_ROW(fn::scene::RawInflateStream_WriteNoop), "lanec_scene", "RawInflateStream_WriteNoop", GAME_STDCALL(RawInflateStream_WriteNoop)},
    {EXE_ROW(fn::scene::CausticsFactory_ScalarDelete), "lanec_scene", "CausticsFactory_ScalarDelete", GAME_MEMBER(CausticsFactory_ScalarDelete)},
    {EXE_ROW(fn::scene::ShoreWaveFactory_ScalarDelete), "lanec_scene", "ShoreWaveFactory_ScalarDelete", GAME_MEMBER(ShoreWaveFactory_ScalarDelete)},
    {EXE_ROW(fn::scene::TableCausticsFactory_ScalarDelete), "lanec_scene", "TableCausticsFactory_ScalarDelete", GAME_MEMBER(TableCausticsFactory_ScalarDelete)},
    {EXE_ROW(fn::scene::TableShoreWaveFactory_ScalarDelete), "lanec_scene", "TableShoreWaveFactory_ScalarDelete", GAME_MEMBER(TableShoreWaveFactory_ScalarDelete)},
};
const bool installed = install(rows);
}  // namespace
}
