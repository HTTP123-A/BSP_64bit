// xrenderb3d500_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb3d500_calls.h"

namespace game::xrenderb3d500 {
namespace {
// B3D500
bool NativeTaggedB3_zero_byte() {
    return false;
}

// B3D640
void Texture_NoOpOneStackWord(u32) {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::NativeTaggedB3_zero_byte), "lanec_render", "NativeTaggedB3_zero_byte", GAME_STDCALL(NativeTaggedB3_zero_byte)},
    {EXE_ROW(fn::render::Texture_NoOpOneStackWord), "lanec_render", "Texture_NoOpOneStackWord", GAME_STDCALL(Texture_NoOpOneStackWord)},
};
const bool installed = install(rows);
}  // namespace
}
