// xscenebe9f00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebe9f00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebe9f00e {
namespace {
// BEE340
u8 ProviderName_MatchesEnumerationFilter(ProviderName* self, ProviderName* providerName, s32 arg1, String* string) {
    if (exe::NativeString_MatchesAtOffset(string, self, 0) == 0) return 0;
    if (u8(arg1) == 0) {
        const u32 reverseFindAnyByte = exe::NativeString_ReverseFindAnyByte(string, s32(game::exe::var::rdata::rdata_CE7898), 0x7fffffff);
        if (reverseFindAnyByte > self->field_0) return 0;
    }
    return exe::NativeString_MatchesAtOffset(string, providerName, string->length - s32(providerName->field_0));
}

// BEE780
String* NativeResourcePath_CopyConstructNormalized(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::Path_NormalizeResourceName(self, string);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::ProviderName_MatchesEnumerationFilter), "auto_scene", "ProviderName_MatchesEnumerationFilter", GAME_REGISTERS(ProviderName_MatchesEnumerationFilter)},
    {EXE_ROW(fn::files::BSP_NativeResourcePath_CopyConstructNormalized), "auto_scene", "NativeResourcePath_CopyConstructNormalized", GAME_REGISTERS(NativeResourcePath_CopyConstructNormalized)},
};
extern "C" const x32::Fn k3a_00BEE780 = GAME_REGISTERS(NativeResourcePath_CopyConstructNormalized); extern "C" void k3_00BEE780(x32::Cpu& c) { k3a_00BEE780(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
