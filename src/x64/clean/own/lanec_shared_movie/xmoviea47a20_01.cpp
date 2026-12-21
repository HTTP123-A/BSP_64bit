// xmoviea47a20_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmoviea47a20_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayouta47a20 {
namespace {
// A4C700
u8 MovieDecoder_Completed(MovieDecoder* self) {
    return self->finished;
}

// A4C710
u8 MovieDecoder_MarkCompleted(MovieDecoder* self, s32 arg1) {
    const s32 value = u8(arg1);
    self->finished = u8(value);
    return u8(value);
}

// A4C730
void MovieDecoder_Nop_Ret4(u32) {

}

// A4C740
void MovieDecoder_Nop() {

}

// A4C8F0
void MovieFileBase_Nop_Ret4(u32) {

}

// A4C900
s32 MovieFileBase_ReturnZero() {
    return 0;
}

// A4C910
s32 MovieFileBase_ReturnZero_Ret4(u32) {
    return 0;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::MovieDecoder_Completed), "lanec_shared_movie", "MovieDecoder_Completed", GAME_MEMBER(MovieDecoder_Completed)},
    {EXE_ROW(fn::network::MovieDecoder_MarkCompleted), "lanec_shared_movie", "MovieDecoder_MarkCompleted", GAME_MEMBER(MovieDecoder_MarkCompleted)},
    {EXE_ROW(fn::network::MovieDecoder_Nop_Ret4), "lanec_shared_movie", "MovieDecoder_Nop_Ret4", GAME_STDCALL(MovieDecoder_Nop_Ret4)},
    {EXE_ROW(fn::network::MovieDecoder_Nop), "lanec_shared_movie", "MovieDecoder_Nop", GAME_STDCALL(MovieDecoder_Nop)},
    {EXE_ROW(fn::network::MovieFileBase_Nop_Ret4), "lanec_shared_movie", "MovieFileBase_Nop_Ret4", GAME_STDCALL(MovieFileBase_Nop_Ret4)},
    {EXE_ROW(fn::network::MovieFileBase_ReturnZero), "lanec_shared_movie", "MovieFileBase_ReturnZero", GAME_STDCALL(MovieFileBase_ReturnZero)},
    {EXE_ROW(fn::network::MovieFileBase_ReturnZero_Ret4), "lanec_shared_movie", "MovieFileBase_ReturnZero_Ret4", GAME_STDCALL(MovieFileBase_ReturnZero_Ret4)},
};
const bool installed = install(rows);
}  // namespace
}
