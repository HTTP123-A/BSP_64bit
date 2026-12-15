// layout_snippets.cpp : the three structs of clean\subst_layout.py as the rules write them, with the uses of their files (compile check, x64).
// cl /nologo /c /std:c++20 /FI<clean>\pre_x64.h /I<clean> tests\gunbot\layout_snippets.cpp
#include <cstdint>
#include <cstring>
struct EngineName { uint32_t set; x32::Ptr4<const char> str; };
static_assert(sizeof(EngineName) == 8, "0x871750 reads [key] and [key+4]");
struct NStr { x32::u32 len; x32::Ptr4<const char> p; };
static_assert(sizeof(NStr) == 8, "exe NativeString {len, buffer}");
struct Legacy32_StrRef { int32_t len; x32::Ptr4<const char> text; };
static_assert(sizeof(Legacy32_StrRef) == 8);
static const char* const kNames[2] = {"none", "EFX_JetFlame_S"};
const char* Use(int i, const char* sa, char* text) {
    const EngineName key{1u, kNames[i]};                                       // effect_guard.cpp:140
    NStr na{static_cast<x32::u32>(std::strlen(sa)), sa};                       // lua_bind_hot_feature.cpp:93
    Legacy32_StrRef str; str.len = 3; str.text = text;                         // wpn.cpp:304
    return na.len ? static_cast<const char*>(key.str) : static_cast<const char*>(str.text);
}
