// xsharedbec150_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbec150_calls.h"

namespace game::xsharedbec150 {
namespace {
// BEC150
bool Win32Platform_Slot14_ReturnTrue() {
    return true;
}

// BEC180
bool Win32Platform_Slot18_ReturnFalse() {
    return false;
}

// BEC190
void Win32Platform_Slot1C_NoOp(u32) {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::Win32Platform_Slot14_ReturnTrue), "lanec_shared", "Win32Platform_Slot14_ReturnTrue", GAME_STDCALL(Win32Platform_Slot14_ReturnTrue)},
    {EXE_ROW(fn::shared::Win32Platform_Slot18_ReturnFalse), "lanec_shared", "Win32Platform_Slot18_ReturnFalse", GAME_STDCALL(Win32Platform_Slot18_ReturnFalse)},
    {EXE_ROW(fn::shared::Win32Platform_Slot1C_NoOp), "lanec_shared", "Win32Platform_Slot1C_NoOp", GAME_STDCALL(Win32Platform_Slot1C_NoOp)},
};
const bool installed = install(rows);
}  // namespace
}
