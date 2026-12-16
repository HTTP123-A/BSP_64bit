// xscenebe7cb0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebe7cb0_calls.h"

namespace game::xscenebe7cb0 {
namespace {
// BE7CB0
bool FileStore_RejectPendingOpen(u32, u32, u32, u32) {
    return false;
}

// BE7CC0
void FileStore_TickNoOp() {

}

// BEA0D0
StructuredReader* StructuredReader_ConstructWithStream(StructuredReader* self, s32 arg1) {
    exe::StreamReader_Construct(self);
    auto* object = &self->field_10;
    exe::function_BF7CD1(object, 8, 10, kFunction_NativeStringHeader_InitializeEmpty, kFunction_NativeString_DestroyStorage);
    object->field_50 = 0;
    self->field_64 = -1;
    self->field_68 = 0;
    self->field_6C = 0;
    exe::StreamReader_AssignStream(self, arg1);
    return self;
}

// BEA7E0
void function_BEA7E0() {

}

// BEA7F0
void function_BEA7F0() {

}

// BEC140
void Win32Platform_Slot10_NoOp(u32, u32) {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::FileStore_RejectPendingOpen), "lanec_scene", "FileStore_RejectPendingOpen", GAME_STDCALL(FileStore_RejectPendingOpen)},
    {EXE_ROW(fn::scene::FileStore_TickNoOp), "lanec_scene", "FileStore_TickNoOp", GAME_STDCALL(FileStore_TickNoOp)},
    {EXE_ROW(fn::scene::StructuredReader_ConstructWithStream), "lanec_scene", "StructuredReader_ConstructWithStream", GAME_MEMBER(StructuredReader_ConstructWithStream)},
    {EXE_ROW(fn::scene::function_BEA7E0), "lanec_scene", "function_BEA7E0", GAME_STDCALL(function_BEA7E0)},
    {EXE_ROW(fn::scene::function_BEA7F0), "lanec_scene", "function_BEA7F0", GAME_STDCALL(function_BEA7F0)},
    {EXE_ROW(fn::scene::Win32Platform_Slot10_NoOp), "lanec_scene", "Win32Platform_Slot10_NoOp", GAME_STDCALL(Win32Platform_Slot10_NoOp)},
};
const bool installed = install(rows);
}  // namespace
}
