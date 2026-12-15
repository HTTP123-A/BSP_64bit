// xrenderb28470_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb28470_calls.h"

namespace game::xrenderb28470 {
namespace {
// B28470
void function_B28470(u32) {

}

// B284A0
void function_B284A0() {

}

// B284B0
s32 function_B284B0() {
    return 0;
}

// B284C0
void function_B284C0(u32) {

}

// B2ABB0
void PooledString_ReleaseStorage(PooledString* self) {
    as<String>(self)->destroy();
}

// B32910
s32 NativeTaggedB3_ZeroPop04(u32) {
    return 0;
}

// B33E80
bool NativeTaggedB3_ZeroByte() {
    return false;
}

// B33F10
void Texture_ResetNoOp() {

}

// B33F20
void Texture_RestoreNoOp(u32) {

}

// B33F30
void NativeTaggedB3_Noop_B33F30() {

}

// B33F40
void NativeTaggedB3_Noop_B33F40() {

}

// B34070
void NativeTaggedB3_NoopPop08(u32, u32) {

}

x32::Rep rows[] = {
    {0xB28470, "lanec_render", "function_B28470", GAME_STDCALL(function_B28470)},
    {0xB284A0, "lanec_render", "function_B284A0", GAME_STDCALL(function_B284A0)},
    {0xB284B0, "lanec_render", "function_B284B0", GAME_STDCALL(function_B284B0)},
    {0xB284C0, "lanec_render", "function_B284C0", GAME_STDCALL(function_B284C0)},
    {0xB2ABB0, "lanec_render", "PooledString_ReleaseStorage", GAME_MEMBER(PooledString_ReleaseStorage)},
    {0xB32910, "lanec_render", "NativeTaggedB3_ZeroPop04", GAME_STDCALL(NativeTaggedB3_ZeroPop04)},
    {0xB33E80, "lanec_render", "NativeTaggedB3_ZeroByte", GAME_STDCALL(NativeTaggedB3_ZeroByte)},
    {0xB33F10, "lanec_render", "Texture_ResetNoOp", GAME_STDCALL(Texture_ResetNoOp)},
    {0xB33F20, "lanec_render", "Texture_RestoreNoOp", GAME_STDCALL(Texture_RestoreNoOp)},
    {0xB33F30, "lanec_render", "NativeTaggedB3_Noop_B33F30", GAME_STDCALL(NativeTaggedB3_Noop_B33F30)},
    {0xB33F40, "lanec_render", "NativeTaggedB3_Noop_B33F40", GAME_STDCALL(NativeTaggedB3_Noop_B33F40)},
    {0xB34070, "lanec_render", "NativeTaggedB3_NoopPop08", GAME_STDCALL(NativeTaggedB3_NoopPop08)},
};
const bool installed = install(rows);
}  // namespace
}
