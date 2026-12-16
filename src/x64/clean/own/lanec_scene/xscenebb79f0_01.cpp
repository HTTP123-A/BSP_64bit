// xscenebb79f0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebb79f0_calls.h"

namespace game::xscenebb79f0 {
namespace {
// BB79F0
void MpakProvider_NoopDefault() {

}

// BB8640
bool MpkgProvider_ProbeName(u32) {
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::MpakProvider_NoopDefault), "lanec_scene", "MpakProvider_NoopDefault", GAME_STDCALL(MpakProvider_NoopDefault)},
    {EXE_ROW(fn::scene::MpkgProvider_ProbeName), "lanec_scene", "MpkgProvider_ProbeName", GAME_STDCALL(MpkgProvider_ProbeName)},
};
const bool installed = install(rows);
}  // namespace
}
