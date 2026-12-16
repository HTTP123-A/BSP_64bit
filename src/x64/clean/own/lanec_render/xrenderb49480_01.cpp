// xrenderb49480_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb49480_calls.h"

namespace game::xrenderb49480 {
namespace {
// B49480
void function_B49480(u32, u32) {

}

// B49B30
void LogicalStream_PostUploadNoOp() {

}

// B4AAA0
void function_B4AAA0() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::function_B49480), "lanec_render", "function_B49480", GAME_STDCALL(function_B49480)},
    {EXE_ROW(fn::render::LogicalStream_PostUploadNoOp), "lanec_render", "LogicalStream_PostUploadNoOp", GAME_STDCALL(LogicalStream_PostUploadNoOp)},
    {EXE_ROW(fn::render::function_B4AAA0), "lanec_render", "function_B4AAA0", GAME_STDCALL(function_B4AAA0)},
};
const bool installed = install(rows);
}  // namespace
}
