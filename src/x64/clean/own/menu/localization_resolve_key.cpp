// localization_resolve_key.cpp - by hand (loc, 22/12): Localization_ResolveKey (A9F4B0), moved from generated_menu/xmenua9da60e_01.cpp, same body
// but for one branch. The game looks a text up as a key ("FE.opt_game", "^usn01.obj_p1"); a text that is no key is shown as it is. The mod's missions
// write English itself ("Go to the USS Phoenix!", subtitles "1^Welcome aboard, Sir."), so it never changed with the language.
// Now such a text is first looked up as the key L.<16 hex digits of FNV-1a 64 of its bytes>: the loc layer (tools/loc, stage layer 22) writes these
// records into lockit/<language>.lan (translations) and lockit/englishauthentic.lan0 (polished English, the fallback of every language). No record:
// the text itself, as before. tools/loc/strings.py literal_id() makes the same keys.
// locleft (23/12): a text put together at run time comes as "format \2 value \2 value" (src/shared/player_text.h): the format is looked up the same
// way, the values (texts or keys themselves) go where its %1 .. %9 stand.
#include "own/auto/checked_iterators.h"
#include "own/generated_menu/xmenua9da60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/auto/plain_support.h"
#include "../shared/player_text.h"
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <set>
#include <string>

namespace ultra { void Log(const char*, ...); }

namespace game::xmenua9da60e {
namespace {
// a key no table has reaches the player as it is written: one log line for each (the flight judge reads it)
void reportKey(const char* bytes, s32 length) {
    static std::set<std::string> told;   // the menu and the HUD resolve texts on the game thread only
    if (length <= 0 || !::text::looksLikeKey(bytes, static_cast<size_t>(length)) || told.size() >= 200) return;
    if (told.emplace(bytes, static_cast<size_t>(length)).second) ultra::Log("TEXT KEY without a text, shown to the player: %.*s", static_cast<int>(length), bytes);
}
// the node of L.<hash> in the table of texts, 0 = none (the text at node + 8, as the game's own find)
s32 literalText(Localization* self, s32 length, s32 characters) {
    if (!self || length <= 0 || characters == 0) return 0;
    char name[24];
    std::snprintf(name, sizeof name, "L.%016llx", static_cast<unsigned long long>(::text::literalKey(pointer<char>(characters), static_cast<size_t>(length))));
    OwnedString key(name);
    return exe::StringMap_Find(&self->field_14, &key, &key);
}
// a wide string of the game as host characters
std::u16string charactersOf(s32 wide) {
    const auto* s = pointer<WideString>(wide);
    const auto* from = reinterpret_cast<const char16_t*>(s->text.get());
    return from ? std::u16string(from, static_cast<size_t>(s->length.address)) : std::u16string();
}
// a "format \2 value .." text (player_text.h) appended to `out`; false = `bytes` is a plain text
bool appendFormatted(Localization* self, WideString* out, const char* bytes, s32 length) {
    const ::text::Pieces p = ::text::piecesOf(bytes, static_cast<size_t>(length));
    if (p.count == 0) return false;
    const std::string all(bytes, static_cast<size_t>(length));              // the lookups below may move the game's own buffers
    std::u16string format;
    if (const s32 found = literalText(self, static_cast<s32>(p.formatLength), addressOf(bytes))) format = charactersOf(found + 8);
    else {
        const OwnedString english(std::string_view(all).substr(0, p.formatLength));
        WideString wide{};
        exe::WideString_ConstructFromCString(&wide, english.text());
        format = charactersOf(addressOf(&wide));
        exe::WideString_Destruct(&wide);
    }
    std::u16string values[::text::kMostValues];
    for (size_t k = 0; k < p.count; ++k) {
        std::string value = all.substr(p.from[k], p.length[k]);
        for (char& c : value) if (c == ::text::kBarInValue) c = '|';
        const OwnedString key(value);
        WideString wide{};
        exe::Localization_ResolveKeyList(self, &wide, &key);
        values[k] = charactersOf(addressOf(&wide));
        exe::WideString_Destruct(&wide);
    }
    std::u16string whole;
    ::text::expand(format.data(), format.size(), p.count, [&](char16_t c) { whole += c; }, [&](size_t k) { whole += values[k]; });
    if (whole.empty()) return true;
    WideString wide{};
    call(game::exe::fn::menu::resizeWide, &wide, {static_cast<s32>(whole.size()), 1});
    if (auto* to = wide.text.get()) {
        std::memcpy(to, whole.c_str(), (whole.size() + 1) * sizeof(char16_t));   // the terminator too
        exe::WideString_Append(out, &wide);
    }
    exe::WideString_Destruct(&wide);
    return true;
}

// A9F4B0
// to polish: 83 places without a name, block left with break, long
void Localization_ResolveKey(Localization* self, WideString* wideString, String* string) {
    WideString wideString3{};
    wideString3.localization_8.address = addressOf(self);
    const s32 length2 = string->length;
    if (length2 != 0) {
        wideString3.localization_C.address = wideString->length.address;
        auto* characters = string->characters.get();
        const bool yes = *characters == 94;
        const u32 value = yes ? 1u << 24 : 0u;   // flag bit 24 (a value, not a game address: exe_names)
        u32 value2 = yes;
        WideString wideString2{};
        struct { String part; u8 rest[112]; } string2_{};
        String& string2 = string2_.part;
        if (u32(length2) > value2) {
            const bool yes2 = characters[s32(value2)] == 46;
            if (yes2) ++value2;
            if (u32(length2) > value2) {
                const s32 substring = exe::NativeString_Substring(string, advance(&string2, 8), value2, 0x7fffffff);
                if (!yes2 && appendFormatted(wideString3.localization_8.get(), wideString, pointer<char>(at<s32>(&string2, 12)), at<s32>(&string2, 8))) {
                }
                else if (!yes2) {
                    const s32 find = exe::StringMap_Find(&wideString3.localization_8->field_14, substring, advance(&string2, 8));
                    const s32 literal = find == 0 ? literalText(wideString3.localization_8.get(), at<s32>(&string2, 8), at<s32>(&string2, 12)) : 0;
                    if (literal != 0) {
                        exe::WideString_Append(wideString, literal + 8);         // loc: the text of L.<hash> (a translated or polished literal)
                    }
                    else if (find == 0) {
                        s32 value3 = at<s32>(&string2, 12);
                        if (value3 == 0) value3 = game::exe::var::data::data_F8BC54;
                        else reportKey(pointer<char>(value3), at<s32>(&string2, 8));
                        exe::WideString_ConstructFromCString(&wideString2, value3);
                        exe::WideString_Append(wideString, &wideString2);
                        exe::WideString_Destruct(&wideString2);
                    }
                    else {
                        exe::WideString_Append(wideString, find + 8);
                    }
                    exe::WideString_ConstructFromCString(&wideString2, s32(game::exe::var::rdata::rdata_CF828C));
                    auto* firstOf = exe::WideString_FindFirstOf(wideString, &wideString2, wideString3.localization_C);
                    wideString2.localization_8.address = addressOf(firstOf);
                    exe::WideString_Destruct(&wideString2);
                    if (firstOf != pointer<Localization>(0xFFFFFFFF)) {
                        SizedStoragePool* text2{};
                        SizedStoragePool* text3{};
                        Localization* localization{};
                        SizedStoragePool* sizedStoragePool{};
                        Localization* length3{};
                        Localization* length4{};
                        SizedStoragePool* sizedStoragePool2{};
                        Localization* length5{};
                        Object_12* object{};
                        Localization* localization2{};
                        SizedStoragePool* sizedStoragePool3{};
                        SizedStoragePool* text4{};
                        SizedStoragePool* sizedStoragePool4{};
                        SizedStoragePool* singleton{};
                        SizedStoragePool* singleton2{};
                        Localization* localization3{};
                        SizedStoragePool* returnBlock{};
                        Localization* localization4{};
                        for (;;) {
                            do {
                                exe::WideString_ConstructFromCString(advance(&string2, 32), s32(game::exe::var::rdata::rdata_CF828C));
                                text2 = wideString->text.get();
                                localization = advance(firstOf, 1);
                                if (!text2) {
                                    localization3 = pointer<Localization>(0xFFFFFFFF);
                                }
                                else {
                                    length3 = wideString->length.get();
                                    if (!length3) {
                                        localization3 = pointer<Localization>(0xFFFFFFFF);
                                    }
                                    else {
                                        sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string2, 36));
                                        if (!sizedStoragePool2) {
                                            localization3 = pointer<Localization>(0xFFFFFFFF);
                                        }
                                        else {
                                            if (s32(addressOf(localization)) >= 0) {
                                                if (localization > length3) {
                                                    localization3 = pointer<Localization>(0xFFFFFFFF);
                                                    break;
                                                }
                                                localization2 = localization;
                                            }
                                            else {
                                                localization2 = nullptr;
                                            }
                                            localization3 = as<Localization>(&localization2->items_0[exe::wcscspn(advance(text2, s32(addressOf(localization2)) * 2), sizedStoragePool2)]);
                                            if (localization3 == wideString->length.get()) localization3 = pointer<Localization>(0xFFFFFFFF);
                                        }
                                    }
                                }
                            } while (false);
                            SizedStoragePool* sizedStoragePool5 = pointer<SizedStoragePool>(at<s32>(&string2, 36));
                            if (sizedStoragePool5) {
                                SizedStoragePool* sizedStoragePool6 = pointer<SizedStoragePool>(at<s32>(&string2, 32) * 2 + 2);
                                auto* singleton3 = exe::SizedStoragePool_GetSingleton(sizedStoragePool5);
                                exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, sizedStoragePool5, sizedStoragePool6, 1);
                            }
                            auto* substring2 = exe::WideString_Substring(wideString, advance(&string2, 72), localization, s32(addressOf(localization3) - wideString2.localization_8.address) - 1);
                            auto* text5 = substring2->text.get();
                            if (!text5) text5 = pointer<SizedStoragePool>(game::exe::var::data::data_F8BC58);
                            exe::NativeString_ConstructFromWideLowBytes(&string2, text5);
                            SizedStoragePool* sizedStoragePool7 = pointer<SizedStoragePool>(at<s32>(&string2, 76));
                            if (sizedStoragePool7) {
                                SizedStoragePool* sizedStoragePool8 = pointer<SizedStoragePool>(at<s32>(&string2, 72) * 2 + 2);
                                auto* singleton4 = exe::SizedStoragePool_GetSingleton(sizedStoragePool7);
                                exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, sizedStoragePool7, sizedStoragePool8, 1);
                            }
                            do {
                                at<s32>(&string2, 16) = 0;
                                at<s32>(&string2, 20) = 0;
                                wideString3.length.address = 0;
                                wideString3.text.address = 0;
                                if (string2.length == 0) {
                                    exe::WideString_ConstructFromCString(&wideString2, s32(game::exe::var::rdata::rdata_CE4390));
                                    exe::WideString_Assign(&wideString3, &wideString2);
                                    text4 = wideString2.text.get();
                                    if (!text4) break;
                                    length5 = wideString2.length.get();
                                }
                                else {
                                    if (!exe::NativeString_EqualsCStringInsensitive(&string2, s32(game::exe::var::rdata::rdata_CF00B0))) {
                                        exe::NativeString_AssignHeader(advance(&string2, 16), exe::LuaObject_GetPathAsString(exe::LuaStateOwner_GetGlobals(callVirtual<LuaStateOwner*>(g_E1AE90.get(), 5), advance(&string2, 96)), 0, advance(&string2, 56), &string2));
                                        returnBlock = pointer<SizedStoragePool>(at<s32>(&string2, 60));
                                        if (returnBlock) {
                                            sizedStoragePool4 = pointer<SizedStoragePool>(at<s32>(&string2, 56) + 1);
                                            singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool4);
                                            returnBlock = exe::SizedStoragePool_ReturnBlock(singleton, singleton, returnBlock, sizedStoragePool4, 1);
                                        }
                                        exe::LuaObject_Destruct(advance(&string2, 96), returnBlock);
                                        exe::Localization_ResolveKeyList(wideString3.localization_8, &wideString3, advance(&string2, 16));
                                        break;
                                    }
                                    exe::WideString_ConstructFromCString(advance(&string2, 24), s32(game::exe::var::rdata::rdata_CF828C));
                                    exe::WideString_Assign(&wideString3, advance(&string2, 24));
                                    text4 = pointer<SizedStoragePool>(at<s32>(&string2, 28));
                                    if (!text4) break;
                                    length5 = pointer<Localization>(at<s32>(&string2, 24));
                                }
                                sizedStoragePool3 = pointer<SizedStoragePool>(s32(addressOf(length5)) * 2 + 2);
                                singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool3);
                                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, text4, sizedStoragePool3, 1);
                            } while (false);
                            auto* substring3 = exe::WideString_Substring(wideString, advance(&string2, 64), advance(localization3, 1), 0x7fffffff);
                            auto* localization_8 = wideString2.localization_8.get();
                            exe::WideString_Assign(wideString, exe::WideString_Concat(exe::WideString_Concat(exe::WideString_Substring(wideString, advance(&string2, 48), 0, localization_8), advance(&string2, 40), &wideString3), advance(&string2, 88), substring3));
                            SizedStoragePool* sizedStoragePool9 = pointer<SizedStoragePool>(at<s32>(&string2, 92));
                            if (sizedStoragePool9) {
                                SizedStoragePool* sizedStoragePool10 = pointer<SizedStoragePool>(at<s32>(&string2, 88) * 2 + 2);
                                auto* singleton5 = exe::SizedStoragePool_GetSingleton(sizedStoragePool10);
                                exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, sizedStoragePool9, sizedStoragePool10, 1);
                            }
                            SizedStoragePool* sizedStoragePool11 = pointer<SizedStoragePool>(at<s32>(&string2, 44));
                            if (sizedStoragePool11) {
                                SizedStoragePool* sizedStoragePool12 = pointer<SizedStoragePool>(at<s32>(&string2, 40) * 2 + 2);
                                auto* singleton6 = exe::SizedStoragePool_GetSingleton(sizedStoragePool11);
                                exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, sizedStoragePool11, sizedStoragePool12, 1);
                            }
                            SizedStoragePool* sizedStoragePool13 = pointer<SizedStoragePool>(at<s32>(&string2, 52));
                            if (sizedStoragePool13) {
                                SizedStoragePool* sizedStoragePool14 = pointer<SizedStoragePool>(at<s32>(&string2, 48) * 2 + 2);
                                auto* singleton7 = exe::SizedStoragePool_GetSingleton(sizedStoragePool13);
                                exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, sizedStoragePool13, sizedStoragePool14, 1);
                            }
                            SizedStoragePool* sizedStoragePool15 = pointer<SizedStoragePool>(at<s32>(&string2, 68));
                            if (sizedStoragePool15) {
                                SizedStoragePool* sizedStoragePool16 = pointer<SizedStoragePool>(at<s32>(&string2, 64) * 2 + 2);
                                auto* singleton8 = exe::SizedStoragePool_GetSingleton(sizedStoragePool15);
                                exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, sizedStoragePool15, sizedStoragePool16, 1);
                            }
                            do {
                                exe::WideString_ConstructFromCString(advance(&string2, 80), s32(game::exe::var::rdata::rdata_CF828C));
                                object = as<Object_12>(&wideString3.length->items_0[s32(addressOf(localization_8))]);
                                text3 = wideString->text.get();
                                sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string2, 84));
                                if (!text3) {
                                    localization4 = pointer<Localization>(0xFFFFFFFF);
                                }
                                else {
                                    length4 = wideString->length.get();
                                    if (length4 && sizedStoragePool) {
                                        if (s32(addressOf(object)) >= 0) {
                                            if (addressOf(object) > addressOf(length4)) {
                                                localization4 = pointer<Localization>(0xFFFFFFFF);
                                                break;
                                            }
                                        }
                                        else {
                                            object = nullptr;
                                        }
                                        localization4 = as<Localization>(advance(object, exe::wcscspn(advance(text3, s32(addressOf(object)) * 2), sizedStoragePool)));
                                        if (localization4 == wideString->length.get()) localization4 = pointer<Localization>(0xFFFFFFFF);
                                    }
                                    else {
                                        localization4 = pointer<Localization>(0xFFFFFFFF);
                                    }
                                }
                            } while (false);
                            wideString2.localization_8.address = addressOf(localization4);
                            if (sizedStoragePool) {
                                SizedStoragePool* sizedStoragePool17 = pointer<SizedStoragePool>(at<s32>(&string2, 80) * 2 + 2);
                                auto* singleton9 = exe::SizedStoragePool_GetSingleton(0);
                                exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, sizedStoragePool, sizedStoragePool17, 1);
                            }
                            auto* text6 = wideString3.text.get();
                            if (text6) {
                                SizedStoragePool* sizedStoragePool18 = pointer<SizedStoragePool>(s32(wideString3.length.address) * 2 + 2);
                                auto* singleton10 = exe::SizedStoragePool_GetSingleton(text6);
                                exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, text6, sizedStoragePool18, 1);
                            }
                            advance(&string2, 16)->destroy();
                            string2.destroy();
                            if (localization4 == pointer<Localization>(0xFFFFFFFF)) break;
                            firstOf = wideString2.localization_8.get();
                        }
                    }
                }
                else {
                    s32 value4 = at<s32>(&string2, 12);
                    if (value4 == 0) value4 = game::exe::var::data::data_F8BC54;
                    exe::WideString_ConstructFromCString(&wideString2, value4);
                    exe::WideString_Append(wideString, &wideString2);
                    exe::WideString_Destruct(&wideString2);
                }
                if (value >> 24 != 0u) {
                    auto* localization_C = wideString3.localization_C.get();
                    if (localization_C < wideString->length.get()) {
                        for (;;) {
                            auto* text7 = wideString->text.get();
                            const s32 uppercaseCodeUnit = exe::Localization_UppercaseCodeUnit(wideString3.localization_8, at<u16>(text7, s32(addressOf(localization_C)) * 2));
                            auto* localization5 = advance(localization_C, 1);
                            at<u16>(text7, s32(addressOf(localization_C)) * 2) = u16(uppercaseCodeUnit);
                            if (localization5 >= wideString->length.get()) break;
                            localization_C = localization5;
                        }
                    }
                }
                advance(&string2, 8)->destroy();
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::Localization_ResolveKey), "menu_localization_resolve_key", "Localization_ResolveKey", GAME_MEMBER(Localization_ResolveKey)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::xmenua9da60e
