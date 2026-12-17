// xmenu8c8c20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu8c8c20e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu8c8c20e {
namespace {
// 8C8C20
// to polish: block left with break
GuiWidget* GuiManager_FindWidgetByDottedPath(GuiManager* self) {
    String string3{};
    string3.length = 0;
    string3.characters.address = 0;
    exe::NativeString_Resize(&string3, 1, 1);
    auto* characters = string3.characters.get();
    const s32 length2 = string3.length;
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::dot), u32(length2 + 1));
    String string{};
    exe::NativeString_Concat(self, &string, &string3);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    s32 strcspn{};
    do {
        auto* characters2 = string.characters.get();
        if (characters2 && string.length != 0) {
            strcspn = exe::strcspn(characters2, s32(game::exe::var::strings::dot));
            if (strcspn != string.length) break;
        }
        strcspn = -1;
    } while (false);
    String string2{};
    String string4{};
    do {
        exe::NativeString_Substring(&string, &string2, 0, strcspn);
        auto* pageByName = exe::GuiManager_FindPageByName(exe::GuiManager_GetOrCreate(0), &string2);
        char* characters3{};
        if (!pageByName) {
            characters3 = string2.characters.get();
            if (!characters3) break;
        }
        else {
            auto* substring = exe::NativeString_Substring(&string, &string3, strcspn + 1, 0x7fffffff);
            string.assign(*substring);
            string3.destroy();
            bool leave{};
            s32 length3{};
            bool leave2{};
            do {
                length3 = string.length;
                leave2 = false;
                leave = false;
                char* characters4{};
                if (length3 == 0) {
                    characters4 = string2.characters.get();
                    if (!characters4) break;
                }
                else {
                    bool leave3 = false;
                    char* characters5{};
                    s32 strcspn2{};
                    do {
                        do {
                            characters5 = string.characters.get();
                            if (characters5 && length3 != 0) {
                                strcspn2 = exe::strcspn(characters5, s32(game::exe::var::strings::dot));
                                if (strcspn2 != string.length) break;
                            }
                            strcspn2 = -1;
                        } while (false);
                        auto* substring2 = exe::NativeString_Substring(&string, &string3, 0, strcspn2);
                        string2.assign(*substring2);
                        string3.destroy();
                        pageByName = exe::GuiWidget_FindChildByName(pageByName, &string2, 0);
                        if (!pageByName) {
                            leave3 = true;
                            break;
                        }
                        auto* substring3 = exe::NativeString_Substring(&string, &string4, strcspn2 + 1, 0x7fffffff);
                        string.assign(*substring3);
                        string4.destroy();
                        length3 = string.length;
                    } while (length3 != 0);
                    if (leave3) {
                        characters3 = string2.characters.get();
                        if (!characters3) {
                            leave2 = true;
                            break;
                        }
                        leave = true;
                        break;
                    }
                    characters4 = string2.characters.get();
                    if (!characters4) break;
                }
                const s32 value = string2.length + 1;
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters4);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters4, value, 1);
                length3 = string.length;
            } while (false);
            if (!leave) {
                if (leave2) break;
                auto* characters6 = string.characters.get();
                if (characters6) {
                    auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters6);
                    exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters6, length3 + 1, 1);
                }
                return pageByName;
            }
        }
        const s32 value2 = string2.length + 1;
        auto* singleton4 = exe::SizedStoragePool_GetSingleton(characters3);
        exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters3, value2, 1);
    } while (false);
    string.destroy();
    return nullptr;
}

// 8D41C0
void Settings_ResetGameDefaults(Settings* self) {
    self->field_8 = 1;
    self->hasSubtitles = 0;
    self->hints = 2;
    self->field_10 = 1;
    self->showsTargetIndicator = 1;
    self->hasCockpit = 1;
    self->hasWaterDrops = 1;
    self->markerAlpha = 0.0f;
}

// 8D4210
bool Settings_VideoModeDiffers(Settings* self, Object_5* other) {
    if (other->field_88 == self->field_88) return other->field_8C != self->field_8C;
    return true;
}

// 8D4260
s32 Settings_GetUnitLabelKey(Settings* self) {
    if (self->field_8 != 0) return kText_FE_opt_game_imperial;
    return kText_FE_opt_game_metric;
}

// 8D4390
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_8D4390(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::mission::peekWord, game::exe::fn::menu::TextScanner_AcceptKeyword + 0x8);  // TextScanner_PeekToken
    edx = arg1;
    ecx = eax;
    enter(c, entry - 4, game::exe::fn::cString::compareInsensitive, game::exe::fn::menu::TextScanner_AcceptKeyword + 0x13);  // CString_CompareInsensitive
    if (eax != 0) goto at8D43B4;
    ecx = esi;
    enter(c, entry - 4, game::exe::fn::mission::takeWord, game::exe::fn::menu::TextScanner_AcceptKeyword + 0x1E);  // TextScanner_AcceptToken
    setLow(eax, 1);
    esi = word4;
    c.esp = entry + 8; return;
at8D43B4:
    setLow(eax, 0);
    esi = word4;
    c.esp = entry + 8; return;
}


// 8D4520
void Settings_ResetVideoDefaults(Settings* self, s32 a, s32 b) {
    if (u8(a) != 0) {
        self->field_78 = 0;
        self->fastSpecial = 640;
        self->field_18 = 480;
    }
    self->field_5C = 0;
    self->field_58 = 0;
    self->field_60 = 1;
    self->gamma = 0.0f;
    self->field_68 = 2;
    self->field_1D = 0;
    self->field_1C = 0;
    self->field_54 = 2;
    self->hasReflection = 1;
    self->field_85 = 0;
    self->field_6C = 1;
    self->field_70 = 0;
    self->field_74 = 1;
    self->hasWaterDrops = 1;
    self->field_8C = 1;
    self->hasMotionBlur = 1;
    self->oldFilmEffect = 1;
    if (u8(b) == 0) self->field_1E = 1;
    self->field_34 = 0.69813174f;
    self->field_86 = 1;
    self->field_88 = 1;
}

// 8D45C0
s32 function_8D45C0() {
    return g_F88978;
}

// 8D4820
void Settings_ResetControlDefaults(Settings* self) {
    self->invertsCamera = 0;
    self->invertsPlane = 0;
    self->swapsSticks = 1;
    self->hasNoRumble = 0;
    self->swapsMapSticks = 1;
    auto* triv = g_F8ABE8.get();
    if (triv && exe::TRIV_body(triv) == 2 && exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
        exe::Settings_RestoreSelectedUserControls(self);
    }
}

// 8D4890
// to polish: 2 places without a name
s32 GameSettings_GetLanguageFontPath(GameSettings* self) {
    auto* object_10 = g_F88974.get();
    const s32 value = self->width * 32;
    auto* object = as<Object_11>(advance(object_10, value + 24));
    if (at<s32>(object_10, value + 24) == 0) return s32(game::exe::var::strings::empty);
    const s32 value_4 = object->field_4;
    if (value_4 != 0) return value_4;
    return s32(game::exe::var::data::data_F88A3C);
}

// 8D48C0
// to polish: 2 places without a name
s32 Settings_GetLanguageLockitId(Settings* self) {
    const s32 value = at<s32>(g_F88974, self->groups * 32 + 12);
    if (value != 0) return value;
    return s32(game::exe::var::data::data_F88A3C);
}

// 8D5340
// to polish: 2 places without a name
StringBuilder* StringBuilder_CopyConstruct(StringBuilder* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* string2 = &self->field_8;
    auto* string3 = advance(string, 8);
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string3);
    auto* string4 = &self->field_10;
    auto* string5 = advance(string, 16);
    string4->length = 0;
    string4->characters.address = 0;
    string4->assign(*string5);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiManager_FindWidgetByDottedPath), "auto_menu", "GuiManager_FindWidgetByDottedPath", GAME_MEMBER(GuiManager_FindWidgetByDottedPath)},
    {EXE_ROW(fn::mission::resetGameSettings), "auto_menu", "Settings_ResetGameDefaults", GAME_MEMBER(Settings_ResetGameDefaults)},
    {EXE_ROW(fn::other::BSP_Settings_VideoModeDiffers), "auto_menu", "Settings_VideoModeDiffers", GAME_MEMBER(Settings_VideoModeDiffers)},
    {EXE_ROW(fn::other::BSP_Settings_GetUnitLabelKey), "auto_menu", "Settings_GetUnitLabelKey", GAME_MEMBER(Settings_GetUnitLabelKey)},
    {EXE_ROW(fn::menu::TextScanner_AcceptKeyword), "auto_menu", "TextScanner_AcceptKeyword", enter_8D4390},
    {EXE_ROW(fn::other::BSP_Settings_ResetVideoDefaults), "auto_menu", "Settings_ResetVideoDefaults", GAME_MEMBER(Settings_ResetVideoDefaults)},
    {EXE_ROW(fn::menu::fn_8D45C0), "auto_menu", "function_8D45C0", GAME_STDCALL(function_8D45C0)},
    {EXE_ROW(fn::mission::resetControls), "auto_menu", "Settings_ResetControlDefaults", GAME_MEMBER(Settings_ResetControlDefaults)},
    {EXE_ROW(fn::hud::BSP_GameSettings_GetLanguageFontPath), "auto_menu", "GameSettings_GetLanguageFontPath", GAME_MEMBER(GameSettings_GetLanguageFontPath)},
    {EXE_ROW(fn::other::BSP_Settings_GetLanguageLockitId), "auto_menu", "Settings_GetLanguageLockitId", GAME_MEMBER(Settings_GetLanguageLockitId)},
    {EXE_ROW(fn::other::BSP_StringBuilder_CopyConstruct), "auto_menu", "StringBuilder_CopyConstruct", GAME_MEMBER(StringBuilder_CopyConstruct)},
};
extern "C" const x32::Fn k3a_008D4820 = GAME_MEMBER(Settings_ResetControlDefaults); extern "C" void k3_008D4820(x32::Cpu& c) { k3a_008D4820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D41C0 = GAME_MEMBER(Settings_ResetGameDefaults); extern "C" void k3_008D41C0(x32::Cpu& c) { k3a_008D41C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D4210 = GAME_MEMBER(Settings_VideoModeDiffers); extern "C" void k3_008D4210(x32::Cpu& c) { k3a_008D4210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D4260 = GAME_MEMBER(Settings_GetUnitLabelKey); extern "C" void k3_008D4260(x32::Cpu& c) { k3a_008D4260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D4520 = GAME_MEMBER(Settings_ResetVideoDefaults); extern "C" void k3_008D4520(x32::Cpu& c) { k3a_008D4520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D45C0 = GAME_STDCALL(function_8D45C0); extern "C" void k3_008D45C0(x32::Cpu& c) { k3a_008D45C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D4890 = GAME_MEMBER(GameSettings_GetLanguageFontPath); extern "C" void k3_008D4890(x32::Cpu& c) { k3a_008D4890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D48C0 = GAME_MEMBER(Settings_GetLanguageLockitId); extern "C" void k3_008D48C0(x32::Cpu& c) { k3a_008D48C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
