// xweaponsbe9710e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweaponsbe9710e_calls.h"

namespace game::xweaponsbe9710e {
namespace {
// BE9710
void FingerprintPayload_ResetBase(FingerprintPayload* self) {
    g_109DB78 = 0;
    self->field_0 = kText_A;
}

// BE9760
FingerprintPayload* FingerprintPayload_Construct(FingerprintPayload* self) {
    self->field_0 = kTable_FingerprintPayload;
    String string{};
    string.construct(pointer<char>(kText_fonts_arial19_dat));
    auto* result = callVirtual<Object_3*>(g_109CEEC.get(), 1, {&string, 2});
    string.destroy();
    const u64 result2 = (callVirtual(result, 12), bothWords());
    if (result2 != 512ull) {
        letGo(result);
        self->field_4 = 0;
        return self;
    }
    auto* p = &self->field_4;
    callVirtual(result, 9, {p, 512, 0});
    letGo(result);
    exe::FingerprintPayload_DecodeDefinedPrefix(p, game::exe::var::data::data_E15120);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::FingerprintPayload_ResetBase), "auto_weapons", "FingerprintPayload_ResetBase", GAME_MEMBER(FingerprintPayload_ResetBase)},
    {EXE_ROW(fn::weapons::FingerprintPayload_Construct), "auto_weapons", "FingerprintPayload_Construct", GAME_MEMBER(FingerprintPayload_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
