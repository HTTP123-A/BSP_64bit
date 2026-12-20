// xmenu4f8cf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu4f8cf0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu4f8cf0e {
namespace {
// 4F8CF0
s32 MoviePlayer_Initialize(MoviePlayer* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_FullScreenMovies));
    self->page.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0));
    string.destroy();
    callVirtual(self->page.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_ShrinkWideScreen_Movie));
    self->shrinkWideMovie.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_MoviePlay_Movie));
    self->normalMovie.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_BlackMovie_Icon));
    self->blackBackdrop.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string2, 1));
    string2.destroy();
    return callVirtual<s32>(self->blackBackdrop.get(), 13, {0});
}

// 4F8F40
BriefingScreen* function_4F8F40(BriefingScreen* self, u32 arg1) {
    self->vtable = kTable_BriefingScreen;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4F91A0
// to polish: block left with break
s32 TacticalLibraryScreen_OnFocus(TacticalLibraryScreen* self, Object_9* object, s32 arg2) {
    if (callVirtual<s32>(object, 23) == 3) {
        const float x = u8(arg2) == 0 ? 1.0f : 0.5f;
        return callVirtual<s32>(object, 19, {x});
    }
    do {
        if (object != self->field_50C.get() && object != self->field_510.get()) {
            auto* object2 = &self->field_210;
            s32 value = 0;
            bool leave{};
            for (;;) {
                leave = false;
                if (addressOf(object) == u32(at<s32>(object2, -160)) || object == object2->field_0.get()) break;
                ++value;
                object2 = advance(object2, 4);
                if (value >= 40) {
                    leave = true;
                    break;
                }
            }
            if (!leave) {
                const s32 result = callVirtual<s32>(object, 23);
                if (result != 6) return result;
                const s32 result2 = callVirtual<s32>(object, 37);
                if (s16(result2) >= 3) return result2;
                if (callVirtual<s32>(object, 23) != 6) break;
            }
            else if (callVirtual<s32>(object, 23) != 6) break;
        }
        else {
            const s32 result3 = callVirtual<s32>(object, 37);
            if (u16(result3) == 3) return result3;
            if (callVirtual<s32>(object, 23) != 6) break;
        }
        return callVirtual<s32>(object, 34, {u8(arg2) != 0, 0, 1.0f});
    } while (false);
    const s32 result4 = callVirtual<s32>(object, 23);
    if (result4 != 18) return result4;
    const s32 result5 = callVirtual<s32>(object, 33, {u8(arg2) != 0});
    return result5;
}

// 4F9300
s32 function_4F9300(Object_10* self, s32 arg1) {
    checked::checkIndex<108>(self, arg1);
    return arg1 * 108 + self->field_4;
}

// 4F9360
s32 function_4F9360(Object_11* self, s32 arg1) {
    checked::checkIndex<44>(self, arg1);
    return arg1 * 44 + self->field_4;
}

// 4F9950
void function_4F9950(Ref<Object_12>* self) {
    auto* object = (*self).get();
    if (object) {
        callVirtual(object, 1, {1});
        (*self).address = 0;
    }
}

// 4F9BB0
s32 function_4F9BB0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 108u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 108)));
}

// 4F9C10
s32 function_4F9C10(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 44u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 44)));
}

// 4F9D30
s32 Color_StaticWhite() {
    if (g_E18D60 & 1) return s32(game::exe::var::data::data_E18D50);
    global<u32>(game::exe::var::data::data_E18D60) |= 1;
    g_E18D50 = 1.0f;
    g_E18D54 = 1.0f;
    g_E18D58 = 1.0f;
    g_E18D5C = 1.0f;
    return s32(game::exe::var::data::data_E18D50);
}

// 4FA890
s32 function_4FA890(Object_15* self) {
    const s32 value_0 = self->field_0;
    checked::checkIndex<108>(advance(self, 0x10), value_0);
    return value_0 * 108 + self->field_14 + 72;
}

// 4FA9C0
s32 function_4FA9C0(Object_16* self) {
    const s32 value_0 = self->field_0;
    checked::checkIndex<108>(advance(self, 0x10), value_0);
    return value_0 * 108 + self->field_14;
}

// 4FAA00
s32 TacticalLibraryView_NextEntry(TacticalLibraryView* self) {
    u32 value_14 = self->field_14;
    s32 value = s32(self->field_4) + 1;
    if (value_14 != 0u) {
        const u32 value2 = (self->field_18 - s32(value_14)) / 108;
        value_14 = value2;
    }
    if (u32(value + 1) > value_14) {
        u32 value_142 = self->field_14;
        if (value_142 != 0u) {
            const u32 value3 = (self->field_18 - s32(value_142)) / 108;
            value_142 = value3;
        }
        value = value_142 - 1;
    }
    checked::checkIndex<108>(advance(self, 0x10), value);
    return value * 108 + s32(self->field_14);
}

// ---- functions whose arguments come in registers
void enter_4F8CF0(Cpu& c) { enterPrivate(c, 0, [&] { return MoviePlayer_Initialize(incoming<MoviePlayer*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::app::BSP_MoviePlayer_Initialize), "auto_menu", "MoviePlayer_Initialize", enter_4F8CF0},
    {EXE_ROW(fn::menu::function_4F8F40), "auto_menu", "function_4F8F40", GAME_MEMBER(function_4F8F40)},
    {EXE_ROW(fn::menu::TacticalLibraryScreen_OnFocus), "auto_menu", "TacticalLibraryScreen_OnFocus", GAME_MEMBER(TacticalLibraryScreen_OnFocus)},
    {EXE_ROW(fn::menu::fn_4F9300), "auto_menu", "function_4F9300", GAME_MEMBER(function_4F9300)},
    {EXE_ROW(fn::menu::fn_4F9360), "auto_menu", "function_4F9360", GAME_MEMBER(function_4F9360)},
    {EXE_ROW(fn::menu::fn_4F9950), "auto_menu", "function_4F9950", GAME_MEMBER(function_4F9950)},
    {EXE_ROW(fn::menu::fn_4F9BB0), "auto_menu", "function_4F9BB0", GAME_MEMBER(function_4F9BB0)},
    {EXE_ROW(fn::menu::fn_4F9C10), "auto_menu", "function_4F9C10", GAME_MEMBER(function_4F9C10)},
    {EXE_ROW(fn::other::BSP_Color_StaticWhite), "auto_menu", "Color_StaticWhite", GAME_STDCALL(Color_StaticWhite)},
    {EXE_ROW(fn::menu::fn_4FA890), "auto_menu", "function_4FA890", GAME_MEMBER(function_4FA890)},
    {EXE_ROW(fn::menu::fn_4FA9C0), "auto_menu", "function_4FA9C0", GAME_MEMBER(function_4FA9C0)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryView_NextEntry), "auto_menu", "TacticalLibraryView_NextEntry", GAME_MEMBER(TacticalLibraryView_NextEntry)},
};
extern "C" const x32::Fn k3a_004F9300 = GAME_MEMBER(function_4F9300); extern "C" void k3_004F9300(x32::Cpu& c) { k3a_004F9300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F9360 = GAME_MEMBER(function_4F9360); extern "C" void k3_004F9360(x32::Cpu& c) { k3a_004F9360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F9BB0 = GAME_MEMBER(function_4F9BB0); extern "C" void k3_004F9BB0(x32::Cpu& c) { k3a_004F9BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F9C10 = GAME_MEMBER(function_4F9C10); extern "C" void k3_004F9C10(x32::Cpu& c) { k3a_004F9C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FA9C0 = GAME_MEMBER(function_4FA9C0); extern "C" void k3_004FA9C0(x32::Cpu& c) { k3a_004FA9C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FAA00 = GAME_MEMBER(TacticalLibraryView_NextEntry); extern "C" void k3_004FAA00(x32::Cpu& c) { k3a_004FAA00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
