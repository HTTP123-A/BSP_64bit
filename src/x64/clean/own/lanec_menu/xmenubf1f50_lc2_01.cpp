// xmenubf1f50_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenubf1f50_lc2_calls.h"

namespace game::xmenubf1f50_lc2 {
namespace {
// BF1F50
void ErrorReporter_Fail(ErrorReporter* self, s32 arg1) {
    String string{};
    exe::ErrorReporter_ComposeMessage(self, &string, arg1);
    if (self->field_8 != 0) {
        auto* characters = string.characters.get();
        if (!characters) characters = pointer<char>(game::exe::var::data::data_109DBE0);
        call(imported(kImport_MessageBoxA), 0, {0, characters, kText_Failure, 16});
    }
    string.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::ErrorReporter_Fail), "lanec_menu", "ErrorReporter_Fail", GAME_MEMBER(ErrorReporter_Fail)},
};
const bool installed = install(rows);
}  // namespace
}
