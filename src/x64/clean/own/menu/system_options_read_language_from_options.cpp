// by hand: fix_menu, 15.12.2026; the judge: proven
#include "system_options_read_language_from_options_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_system_options_read_language_from_options {
namespace {
// 992830
s32 SystemOptions_ReadLanguageFromOptions() {
    constexpr s32 english = 1033;                                          // Windows' numbers of languages
    s32 language = english;
    InputFile file{};
    exe::std_basic_ifstream_ctor(&file, game::exe::var::text::options_txt, 1, 64, 1);
    const auto failed = [&] { return at<s32>(&file, file.table->state + 8) != 0; };
    while (!failed()) {
        StdString word{};
        word.capacity = 15u;
        exe::function_992480(&file, &word);
        const bool found = exe::STL_UnsignedByteSequence_Compare(word.text(), game::exe::var::text::Language, std::min(word.length, 8u)) == 0 && word.length == 8u;
        if (found) {
            exe::function_992480(&file, &word);
            switch (exe::function_BF9611(s8(*word.text()))) {              // the small letter
            case 'd': language = 1031; break;
            case 'f': language = 1036; break;
            case 'i': language = 1040; break;
            case 'p': language = 1045; break;
            case 'r': language = 1049; break;
            }
        }
        if (word.capacity >= 16u) exe::free(word.characters);
        if (found) break;
    }
    exe::std_basic_ifstream_dtor(&file.base);
    file.base = game::exe::var::rdata::rdata_D1D208;
    exe::function_BF5EC3(&file.base);
    return language;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SystemOptions_ReadLanguageFromOptions), "menu_system_options_read_language_from_options", "SystemOptions_ReadLanguageFromOptions", GAME_STDCALL(SystemOptions_ReadLanguageFromOptions)},
};
extern "C" const x32::Fn k3a_00992830 = GAME_STDCALL(SystemOptions_ReadLanguageFromOptions); extern "C" void k3_00992830(x32::Cpu& c) { k3a_00992830(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
