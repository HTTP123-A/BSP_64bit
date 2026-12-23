// ci_round4_cbs.h - ControlBindingScreen, round 4 group "cbs" (port_camera_input_1211 luot 4, claude3, 11/12/2026). CHUA THU trong game.
// Translated from the exe listing (capstone, agents\claude3\port_camera_input_1211\tools\c.py), not guessed.
// All GUI / STL / string / pool / file calls stay exe children called through the Env at their exe address, in exe order.
// SEH frame (fs:[0]) and the EH state counter of the exe are compiler EH: not mirrored (C++ has its own unwinding).
// Native strings are {len, char*}; a pool block is len+1 bytes, returned with PoolReturn(ptr, len+1, 1).
#pragma once
#include "ci_round3.h"
#include "own/menu/binding_guard.h"

namespace ci {
enum : u32 {
    kCbs4Game = ::game::exe::var::theGame, kCbs4FeMgr = ::game::exe::var::menus::options, kCbs4FeState = ::game::exe::var::data::optionsPage, kCbs4NoCfgLoad = ::game::exe::var::data::gamepadPresent, kCbs4InputBackend = ::game::exe::var::inputDevices,
    kCbs4Vfs = ::game::exe::var::mission::fileSystem, kCbs4PresetFallback = ::game::exe::var::data::data_E19429, kCbs4LastActionEdge = ::game::exe::var::data::data_E19428,
    kCbs4ListGetSel = ::game::exe::fn::listbox::selectedRow, kCbs4SettingsGet = ::game::exe::fn::mission::inputSettings, kCbs4PushIfReq = ::game::exe::fn::screen::open, kCbs4FrameSelect = ::game::exe::fn::app::BSP_FrontEndFrame_Select,
    kCbs4InputCfgLoad = ::game::exe::fn::inputConfiguration::load, kCbs4RefreshPage = ::game::exe::fn::controlBindingScreen::refreshPage, kCbs4CopyPrimToShadow = ::game::exe::fn::camera_and_input::InputSettings_CopyPrimaryToShadow, kCbs4FrameSelectDefault = ::game::exe::fn::pause::leave,
    kCbs4OpenVk = ::game::exe::fn::menu::ControlBindingScreen_OpenVirtualKeyboard, kCbs4StrCopy = ::game::exe::fn::other::BSP_NativeString_CopyConstruct, kCbs4StrNeCI = ::game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, kCbs4PromptGet = ::game::exe::fn::mission::promptScreen, kCbs4PromptRaise = ::game::exe::fn::menuPromptScreen::raise,
    kCbs4OnLoadPresetResult = ::game::exe::fn::camera::BSP_ControlBindingScreen_OnLoadPresetPromptResul, kCbs4PromptFocusLast = ::game::exe::fn::frontEndPrompt::focusLastNavigation, kCbs4Snprintf = ::game::exe::fn::other::fn_BF7AFF, kCbs4StrAssignC = ::game::exe::fn::other::BSP_NativeString_AssignCString,
    kCbs4StrDestroy = ::game::exe::fn::other::BSP_NativeString_DestroyStorage, kCbs4Win32Wait = ::game::exe::fn::network::fn_A4D42E, kCbs4SanitizeChar = ::game::exe::fn::other::BSP_Utf16Char_SanitizeForName, kCbs4Mkdir = ::game::exe::fn::other::fn_BF94C6,
    kCbs4StreamCtor = ::game::exe::fn::scene::StdioFileStream_Construct_BD5D60, kCbs4StreamWriteStr = ::game::exe::fn::files::BSP_ArchiveTextWriter_WriteString, kCbs4WritePreset = ::game::exe::fn::camera_and_input::InputSettings_WriteControlPreset, kCbs4StreamDtor = ::game::exe::fn::files::BSP_StdioFileStream_Destroy,
    kCbs4AnyInput = ::game::exe::fn::camera::BSP_InputBackend_AnyDeviceHasInput, kCbs4ActionEdge = ::game::exe::fn::input::actionRepeats, kCbs4ReadEvent = ::game::exe::fn::camera_and_input::InputBackend_ReadEvent, kCbs4BindDisplayName = ::game::exe::fn::camera_and_input::InputBinding_GetDisplayName,
    kCbs4StrEqCI = ::game::exe::fn::nativeString::equalsCStringInsensitive, kCbs4ActionAt = ::game::exe::fn::menu::fn_427AE0, kCbs4SetBindingSlot = ::game::exe::fn::camera_and_input::InputSettings_SetBindingSlot, kCbs4BindingSlotText = ::game::exe::fn::camera::BSP_InputSettings_BindingSlotText,
    kCbs4TextSetSource = ::game::exe::fn::widget::setTextSource, kCbs4UpdateRowText = ::game::exe::fn::menu::ControlBindingScreen_UpdateBindingRowText, kCbs4RefreshSelected = ::game::exe::fn::camera::BSP_ControlBindingScreen_RefreshSelectedBinding, kCbs4ConfirmNextDev = ::game::exe::fn::camera::BSP_ControlBindingScreen_ConfirmOrNextDevice,
    kCbs4AdjustSetting = ::game::exe::fn::controlBindingScreen::adjustSetting, kCbs4ScrollerUpdate = ::game::exe::fn::hud::BSP_GuiScroller_Update, kCbs4ScrollToSel = ::game::exe::fn::camera::BSP_ControlBindingScreen_ScrollToSelection, kCbs4PositionMarker = ::game::exe::fn::camera::BSP_ControlBindingScreen_PositionMarker,
    kCbs4DeviceMapIndex = ::game::exe::fn::inputSettings::ofDevice, kCbs4GetDevice = ::game::exe::fn::menu::device, kCbs4PromptDismiss = ::game::exe::fn::menu::dismissPrompt,
    kCbs4FindChild = ::game::exe::fn::widget::findChild, kCbs4ListSetListener = ::game::exe::fn::hud::BSP_GuiListbox_SetListener, kCbs4ListSetField124 = ::game::exe::fn::hud::BSP_GuiListbox_SetField124, kCbs4SetListenerFields = ::game::exe::fn::menu::setListener,
    kCbs4ScrollerAttach = ::game::exe::fn::hud::BSP_GuiScroller_AttachContent, kCbs4GetSize = ::game::exe::fn::hud::BSP_GuiWidget_GetSize, kCbs4ScrollerAttachBar = ::game::exe::fn::hud::BSP_GuiScroller_AttachScrollBar, kCbs4TextSetCStr = ::game::exe::fn::widget::setText,
    kCbs4FindAutoGroup = int(::game::exe::fn::other::BSP_OptionsScreen_FindAutoControlGroup)
};

// pool-return of a native string's block (the exe's inlined "if (ptr) PoolReturn(ptr, len + 1, 1)")
template <class E> void Cbs4FreeStr(E& e, u32 s) {
    if (const u32 p = e.r32(s + 4)) { const u32 pool = e.call(kPoolGet, 0); e.call(kPoolReturn, pool, {p, e.r32(s) + 1, 1}); }
}
// inlined native-string construction from a literal of known length: {0,0}, Resize(len, 1), memmove(ptr, lit, len + 1)
template <class E> void Cbs4StrLit(E& e, u32 s, u32 lit, u32 len) {
    e.w32(s, 0); e.w32(s + 4, 0);
    e.call(kStrResize, s, {len, 1});
    if (const u32 p = e.r32(s + 4)) e.call(kMemmove, 0, {p, lit, e.r32(s) + 1});
}
// FindChildByName(parent, literal) with the temporary string freed afterwards
template <class E> u32 Cbs4Find(E& e, u32 parent, u32 lit, u32 len) {
    const u32 mk = e.mark(); const u32 s = e.local(8);
    Cbs4StrLit(e, s, lit, len);
    const u32 w = e.call(kCbs4FindChild, parent, {s, 1});
    Cbs4FreeStr(e, s); e.release(mk); return w;
}
// same, but the found child is used (fn(child)) before the temporary string is freed (exe order of 00555DC0 arrow icons)
template <class E, class F> void Cbs4FindUse(E& e, u32 parent, u32 lit, u32 len, F fn) {
    const u32 mk = e.mark(); const u32 s = e.local(8);
    Cbs4StrLit(e, s, lit, len);
    fn(e.call(kCbs4FindChild, parent, {s, 1}));
    Cbs4FreeStr(e, s); e.release(mk);
}
// 00518D60 FrontEndFrame_Select: fastcall(ecx, edx; 0, name*) ret 8
template <class E> void Cbs4FrameSelect(E& e, u32 ecx, u32 edx, u32 name) { const u32 a[2] = {0, name}; e.d().raw(kCbs4FrameSelect, ecx, edx, a, 2, R_EAX); }
// MenuPrompt "load preset?" (inlined twice in 0055FCA0): Raise(0, &confirm, 1, OnLoadPresetPromptResult, 0, &empty, 0.0f, 0,
//  <empty string by value: 2 words>, 1) - 11 stack words, callee pops 2Ch and owns the by-value string.
template <class E> void Cbs4RaiseLoadPresetPrompt(E& e, u32 sEmpty, u32 sConfirm) {
    const u32 sv = e.local(8);
    e.call(kStrAssign, sv, {int(::game::exe::var::strings::empty)});
    const u32 pr = e.call(kCbs4PromptGet, 0);
    e.call(kCbs4PromptRaise, pr, {0, sConfirm, 1, kCbs4OnLoadPresetResult, 0, sEmpty, bf(0.0f), 0, e.r32(sv), e.r32(sv + 4), 1});
}

// 0055FCA0 thiscall(listener = screen + 8, event, listbox) ret 8: ControlBindingScreen listbox listener (slot 04, item chosen).
//  sel = listbox selection -> page row [+164h + 4 * page(+160h)]. Page 0 (device list, n = settings device vector +18h, 8 B each):
//   row 0 = "back": FE state 4, frame flag, PushInterfaceRequest(0Ch, 0); in game (+61Fh) select frame "FE.opt_title_main";
//    unless [F88A30] reload InputConfiguration; clear +164h..+174h.
//   row 1..n: device = row - 1, +16Ch = 0, +178h = 1, RefreshPage(2), CopyPrimaryToShadow, in game SelectDefault.
//   row n + 3: PushInterfaceRequest, reload, clear. Other rows: event +D8h 1 -> RefreshPage(1), 2 -> OpenVirtualKeyboard.
//  Page 1 (presets): item text (+F4h) != "FE.opt_cancel" (case-insensitive): row 0 -> +30h = 1, load-preset prompt;
//   row > 0 -> +30h = 0, +34h = "Presets/<item>.preset", prompt only when the VFS (vt +8) has the file. Else RefreshPage(0).
template <class E> void CbsListboxListener04_55FCA0(E& e, u32 L, u32 ev, u32 lb) {
    const u32 scr = L - 8;
    const u32 sel = e.call(kCbs4ListGetSel, lb);
    e.w32(L + e.r32(L + 0x160) * 4 + 0x164, sel);
    const u32 st = e.call(kCbs4SettingsGet, 0);
    const u32 page = e.r32(L + 0x160);
    const u32 mk = e.mark();
    auto clearRows = [&] { for (u32 o = 0x164; o <= 0x174; o += 4) e.w32(L + o, 0); };
    auto reloadClear = [&] {
        if (!e.r8(kCbs4NoCfgLoad)) e.call(kCbs4InputCfgLoad, e.r32(kCbs4Game) + 0x3C);
        clearRows();
    };
    if (page == 0) {
        const u32 f = e.r32(st + 0x18);
        const u32 n = f ? u32(i32(e.r32(st + 0x1C) - f) >> 3) : 0;
        const u32 row = e.r32(L + 0x164);
        if (row < n + 1) {
            if (row == 0) {
                e.w32(kCbs4FeState, 4);
                e.w8(e.r32(e.r32(kCbs4FeMgr) + 0x40) + 0x78, 1);
                e.call(kCbs4PushIfReq, e.r32(kCbs4FeMgr), {0xC, 0});
                if (e.r8(e.r32(kCbs4Game) + 0x61F)) {
                    const u32 s = e.local(8);
                    e.call(kStrAssign, s, {int(::game::exe::var::text::FE_opt_title_main)});
                    Cbs4FrameSelect(e, 0xFFFFFFFFu, 0xFFFFFFFFu, s);   // or ecx, edx(-1): fastcall ecx = edx = -1
                    Cbs4FreeStr(e, s);
                }
                reloadClear();
            } else {
                e.w32(L + 0x164, row - 1); e.w32(L + 0x16C, 0); e.w32(L + 0x178, 1);
                e.call(kCbs4RefreshPage, scr, {2});
                e.call(kCbs4CopyPrimToShadow, st);
                if (e.r8(e.r32(kCbs4Game) + 0x61F)) e.call(kCbs4FrameSelectDefault, 0);
            }
        } else {
            const u32 f2 = e.r32(st + 0x18);
            const u32 n2 = f2 ? u32(i32(e.r32(st + 0x1C) - f2) >> 3) : 0;
            if (row == n2 + 3) {
                e.call(kCbs4PushIfReq, e.r32(kCbs4FeMgr), {0xC, 0});
                reloadClear();
            } else {
                const u32 t = e.r32(ev + 0xD8);
                if (t == 1) e.call(kCbs4RefreshPage, scr, {1});
                else if (t == 2) e.call(kCbs4OpenVk, scr);
            }
        }
    } else if (page == 1) {
        const u32 s1 = e.local(8), s2 = e.local(8);
        e.call(kCbs4StrCopy, s1, {ev + 0xF4});
        e.call(kStrAssign, s2, {int(::game::exe::var::text::FE_opt_cancel)});
        const bool ne = u8(e.call(kCbs4StrNeCI, s1, {s2})) != 0;
        Cbs4FreeStr(e, s2);
        const u32 v = ne ? e.r32(L + 0x164 + 4 * e.r32(L + 0x160)) : 0;
        if (ne && v == 0) {
            const u32 sE = e.local(8), sC = e.local(8);
            e.w8(L + 0x30, 1);
            e.call(kStrAssign, sE, {int(::game::exe::var::strings::empty)});
            e.call(kStrAssign, sC, {int(::game::exe::var::text::FE_pc_cs_loadpreset_confirm)});
            Cbs4RaiseLoadPresetPrompt(e, sE, sC);
            Cbs4FreeStr(e, sC); Cbs4FreeStr(e, sE);
            e.call(kCbs4PromptFocusLast, e.call(kCbs4PromptGet, 0));
            Cbs4FreeStr(e, s1);
        } else if (ne && i32(v) > 0) {
            const u32 p = e.r32(s1 + 4) ? e.r32(s1 + 4) : kCbs4PresetFallback;
            e.w8(L + 0x30, 0);
            const u32 buf = e.local(0x100);
            e.call(kCbs4Snprintf, 0, {buf, 0x100, int(::game::exe::var::text::Presets_s_preset), p});
            e.call(kCbs4StrAssignC, L + 0x34, {buf});
            const u32 vfs = e.r32(kCbs4Vfs);
            if (e.vb(vfs, 8, {L + 0x34})) {
                const u32 sE = e.local(8), sC = e.local(8);
                e.call(kStrAssign, sE, {int(::game::exe::var::strings::empty)});
                e.call(kStrAssign, sC, {int(::game::exe::var::text::FE_pc_cs_loadpreset_confirm)});
                Cbs4RaiseLoadPresetPrompt(e, sE, sC);
                e.call(kCbs4StrDestroy, sC); e.call(kCbs4StrDestroy, sE);
                e.call(kCbs4PromptFocusLast, e.call(kCbs4PromptGet, 0));
            }
            e.call(kCbs4StrDestroy, s1);
        } else {
            e.call(kCbs4RefreshPage, scr, {0});
            Cbs4FreeStr(e, s1);
        }
    }
    e.release(mk);
}

template <class E, unsigned N> bool CbsNameIs(E& e, u32 key, const char (&name)[N]) {
    if (e.r32(key) != N - 1) return false;
    const u32 text = e.r32(key + 4);
    for (unsigned i = 0; i < N - 1; ++i)
        if (e.r8(text + i) != name[i]) return false;
    return true;
}

template <class E> bool CbsGuardEnabled(E& e, u32 settings) {
    for (u32 i = e.r32(settings + 0x18); i < e.r32(settings + 0x1C); i += 8) {
        if (!CbsNameIs(e, i, ::game::binding::section)) continue;
        const u32 dev = e.call(kCbs4DeviceMapIndex, settings + 8, {i});
        for (u32 key = e.r32(dev + 0x44); key < e.r32(dev + 0x48); key += 8) {
            if (!CbsNameIs(e, key, ::game::binding::option)) continue;
            const u32 value = e.call(::game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, dev + 0x24, {key});
            return ::game::binding::enabled(e.rf(value));
        }
        break;
    }
    return ::game::binding::enabled(1.0f);
}

template <class E> void CbsShowRefusal(E& e, u32 screen, u32 other) {
    // Separate the literal prefix from the localized action and section.
    constexpr char prefix[] = "Key already used by |";
    const u32 text = e.local(sizeof(prefix));
    for (unsigned i = 0; i < sizeof(prefix); ++i) e.w8(text + i, prefix[i]);
    const u32 start = e.local(8), message = e.local(8);
    e.w32(start, sizeof(prefix) - 1);
    e.w32(start + 4, text);
    e.call(kStrConcat, start, {message, other});
    const u32 widget = e.r32(screen + 0x34);
    e.v(widget, 0x34, {1});
    e.call(kCbs4TextSetSource, widget, {message, 1});
    e.call(kCbs4StrDestroy, message);
    e.call(kCbs4StrDestroy, other);
}

// 00560430 thiscall(screen, unused) ret 4: per-frame update. The stack argument is overwritten with dt = [E188A8]+21ECh.
//  +10h (cooldown) -= dt, floored at 0. Pending preset save (+E4h, async handle +44h != 3E5h and the Win32 wait (A4D42E, 3 args)
//  returns 0): sanitize the wide name +60h, mkdir "Presets" when the VFS lacks it, write "Presets/<name>.preset" through a
//  StdioFileStream (header string CEE75C, InputSettings WriteControlPreset). Then +194h = AnyDeviceHasInput, +198h -= dt; while
//  that input lockout runs (old +194h set and +198h > 0) modes 2 and 3 (unless +18Ch) are frozen. +195h set: clear it, return.
//  Mode (+168h) 0: action 4Bh -> leave (FE state 0, PushInterfaceRequest, reload, clear +16Ch..+17Ch) else column vt +34h(0).
//  1: action 4Bh -> RefreshPage(0). 2: read the capture event; slider name -> +24Ch; key D3h -> clear the slot; key 1Ch ->
//  RefreshSelected + RefreshPage(3) (only with no cooldown); then actions 4Bh / 4Ch / 4Dh, scroller, ScrollToSelection, marker.
//  3: capture: bind the event into the slot (slider unchanged -> no rebind), RefreshPage(2). 4: dismiss prompt slot 3, RefreshPage(2).
template <class E> void CbsUpdate_560430(E& e, u32 s, u32 unusedArg) {
    (void)unusedArg;
    const u32 mk = e.mark();
    const float dt = e.rf(e.r32(kCbs4Game) + 0x21EC);
    {
        const float x = e.rf(s + 0x10);
        if (!(x == 0.0f)) {
            const float y = float(double(x) - double(dt));
            e.wf(s + 0x10, y);
            if (0.0f > y) e.wf(s + 0x10, 0.0f);
        }
    }
    if (e.r8(s + 0xE4) && e.r32(s + 0x44) != 0x3E5) {
        e.w8(s + 0xE4, 0);
        if (e.call(kCbs4Win32Wait, 0, {s + 0x44, 0, 1}) == 0) {
            if (e.r16(s + 0x60)) {
                u32 p = s + 0x60;
                do { e.call(kCbs4SanitizeChar, e.r32(e.r32(kCbs4FeMgr) + 0x40), {p}); p += 2; } while (e.r16(p));
            }
            const u32 sP = e.local(8);
            e.call(kStrAssign, sP, {int(::game::exe::var::text::Presets)});
            const bool has = e.vb(e.r32(kCbs4Vfs), 8, {sP});
            Cbs4FreeStr(e, sP);
            if (!has) e.call(kCbs4Mkdir, 0, {int(::game::exe::var::text::Presets)});
            const u32 blk = e.local(0x110), stream = blk, buf = blk + 0x10;   // exe: stream (10h) directly below the 100h buffer
            e.call(kCbs4Snprintf, 0, {buf, 0x100, int(::game::exe::var::text::Presets_S_preset), s + 0x60});
            const u32 sA = e.local(8), sB = e.local(8), sC = e.local(8);
            e.call(kStrAssign, sA, {buf});
            e.call(kStrAssign, sB, {buf});
            e.call(kCbs4StreamCtor, stream, {sB});
            Cbs4FreeStr(e, sB);
            const u32 hdr = e.call(kStrAssign, sC, {int(::game::exe::var::rdata::rdata_CEE75C)});
            e.call(kCbs4StreamWriteStr, stream, {hdr});
            Cbs4FreeStr(e, sC);
            e.call(kCbs4WritePreset, e.call(kCbs4SettingsGet, 0), {stream});
            e.call(kCbs4StreamDtor, stream);
            Cbs4FreeStr(e, sA);
        }
    }
    const u8 lock = e.r8(s + 0x194);
    const u8 any = u8(e.call(kCbs4AnyInput, e.r32(kCbs4InputBackend)));
    const float t = float(double(e.rf(s + 0x198)) - double(dt));
    e.w8(s + 0x194, any); e.wf(s + 0x198, t);
    const u32 game = e.r32(kCbs4Game);
    auto edge = [&](u32 a) { return u8(e.call(kCbs4ActionEdge, e.r32(kCbs4Game), {a})) != 0; };
    if (lock && t > 0.0f) {
        const u32 m = e.r32(s + 0x168);
        if ((m == 3 && !e.r8(s + 0x18C)) || m == 2) { e.release(mk); return; }
    }
    if (e.r8(s + 0x195)) { e.w8(s + 0x195, 0); e.release(mk); return; }
    (void)game;
    const u32 mode = e.r32(s + 0x168);
    if (mode == 0) {
        if (edge(0x4B)) {
            e.w32(kCbs4FeState, 0);
            e.call(kCbs4PushIfReq, e.r32(kCbs4FeMgr), {0xC, 0});
            if (!e.r8(kCbs4NoCfgLoad)) e.call(kCbs4InputCfgLoad, e.r32(kCbs4Game) + 0x3C);
            for (u32 o = 0x16C; o <= 0x17C; o += 4) e.w32(s + o, 0);
        } else {
            e.v(e.r32(s + 0x210), 0x34, {0});
        }
    } else if (mode == 1) {
        if (edge(0x4B)) e.call(kCbs4RefreshPage, s, {0});
    } else if (mode == 2) {
        const u32 ev = e.local(0x14), fv = e.local(4);
        e.w32(ev, 0xFFFFFFFFu); e.w32(ev + 4, 0); e.w32(ev + 8, 0); e.w32(ev + 0xC, 0); e.w8(ev + 0x10, 0);
        e.call(kCbs4ReadEvent, e.r32(kCbs4InputBackend), {ev, ev + 4, ev + 0xC, fv});
        const u32 st = e.call(kCbs4SettingsGet, 0);
        if (e.r32(ev) == 2) {
            const u32 sD = e.local(8); e.w32(sD, 0); e.w32(sD + 4, 0);
            e.call(kCbs4BindDisplayName, st, {sD, ev});
            if (u8(e.call(kCbs4StrEqCI, sD, {int(::game::exe::var::text::Slider)}))) e.w32(s + 0x24C, e.r32(fv));
            e.call(kCbs4StrDestroy, sD);
        }
        bool tail = true;   // -> 560952 (actions)
        if (e.r32(ev) == 0) {
            const u32 code = e.r32(ev + 0xC);
            if (code == 0xD3 && !e.r8(s + 0x18C)) {
                const u32 r = e.call(kCbs4ActionAt, st + 0x14, {e.r32(s + 0x16C)});
                const u32 ss = e.local(0x14);
                e.w32(ss, 0xFFFFFFFFu); e.w32(ss + 0xC, 0xFFFFFFFFu); e.w32(ss + 4, 0); e.w32(ss + 8, 0); e.w8(ss + 0x10, 0);
                e.call(kCbs4SetBindingSlot, st, {r, s + 0x184, e.r32(s + 0x180), ss, k::FldCopy(e.r32(fv))});
                const u32 tx = e.local(8);
                const u32 txt = e.call(kCbs4BindingSlotText, st, {tx, r, s + 0x184, e.r32(s + 0x180)});
                e.call(kCbs4TextSetSource, e.r32(s + 0x190), {txt, 1});
                e.call(kCbs4StrDestroy, tx);
                e.call(kCbs4UpdateRowText, s);
                e.w8(s + 0x19C, 1);
                e.release(mk); return;
            }
            if (code == 0x1C && !e.r8(s + 0x18C)) {
                const float cd = e.rf(s + 0x10);
                if (cd == 0.0f) {
                    e.call(kCbs4RefreshSelected, s);
                    e.call(kCbs4RefreshPage, s, {3});
                    e.release(mk); return;
                }
                tail = false;   // jp 5609CE: cooldown running (or NaN) -> straight to the scroller
            }
        }
        if (tail) {
            if (edge(0x4B)) { e.call(kCbs4ConfirmNextDev, s); e.release(mk); return; }
            if (edge(0x4C)) {
                if (e.r8(s + 0x18C)) e.call(kCbs4AdjustSetting, s, {0xFFFFFFFFu});
                else { e.w32(s + 0x180, 0); e.call(kCbs4RefreshSelected, s); }
            } else if (edge(0x4D)) {
                if (e.r8(s + 0x18C)) e.call(kCbs4AdjustSetting, s, {1});
                else { e.w32(s + 0x180, 1); e.call(kCbs4RefreshSelected, s); }
            }
        }
        e.call(kCbs4ScrollerUpdate, s + 0x1A0, {1});
        if (e.r8(s + 0x1E8) || e.r32(s + 0x1C0)) e.call(kCbs4ScrollToSel, s, {0});
        const u32 mw = e.r8(s + 0x18C) ? 0 : e.r32(s + 0x190);
        e.call(kCbs4PositionMarker, s, {mw});
    } else if (mode == 3) {
        if (e.r8(s + 0x18C) || !any) { e.release(mk); return; }
        const u32 fv = e.local(4), ev = e.local(0x14);
        e.w32(ev, 0xFFFFFFFFu); e.w32(ev + 4, 0); e.w32(ev + 8, 0); e.w32(ev + 0xC, 0); e.w8(ev + 0x10, 0);
        e.call(kCbs4ReadEvent, e.r32(kCbs4InputBackend), {ev, ev + 4, ev + 0xC, fv});
        const u32 st = e.call(kCbs4SettingsGet, 0);
        const u32 sD = e.local(8); e.w32(sD, 0); e.w32(sD + 4, 0);
        e.call(kCbs4BindDisplayName, st, {sD, ev});
        bool rebind = true, refresh = true;
        if (e.r32(ev) == 2 && u8(e.call(kCbs4StrEqCI, sD, {int(::game::exe::var::text::Slider)}))) {
            e.w8(ev + 0x10, 1);
            if (e.rf(fv) == e.rf(s + 0x24C)) { rebind = false; refresh = false; }
        }
        if (refresh && e.r32(ev) == 0 && e.r32(ev + 0xC) == 1) rebind = false;
        if (rebind) {
            const u32 r = e.call(kCbs4ActionAt, st + 0x14, {e.r32(s + 0x16C)});
            if (!e.r8(st + 0x50) && e.r32(ev) != 0xFFFFFFFFu && CbsGuardEnabled(e, st)) {
                const u32 other = e.local(8);
                e.w32(other, 0); e.w32(other + 4, 0);
                if (InputSettingsFindBindingConflict_6AAC50(e, st, r, s + 0x184, e.r32(s + 0x180), other, ev, e.rf(fv) < 0)) {
                    e.call(kCbs4RefreshPage, s, {2});
                    e.call(kCbs4UpdateRowText, s);
                    CbsShowRefusal(e, s, other);
                    e.call(kCbs4StrDestroy, sD);
                    e.release(mk);
                    return;
                }
            }
            e.call(kCbs4DeviceMapIndex, st + 8, {r});
            e.call(kCbs4SetBindingSlot, st, {r, s + 0x184, e.r32(s + 0x180), ev, k::FldCopy(e.r32(fv))});
            const u32 tx = e.local(8);
            const u32 txt = e.call(kCbs4BindingSlotText, st, {tx, r, s + 0x184, e.r32(s + 0x180)});
            e.call(kCbs4TextSetSource, e.r32(s + 0x190), {txt, 1});
            e.call(kCbs4StrDestroy, tx);
            e.w8(s + 0x19C, 1);
        }
        if (refresh) { e.call(kCbs4RefreshPage, s, {2}); e.call(kCbs4UpdateRowText, s); }
        e.call(kCbs4StrDestroy, sD);
    } else if (mode == 4) {
        if (edge(0x4B) || e.call(kCbs4GetDevice, e.r32(kCbs4InputBackend), {2, 0})) {
            e.w8(kCbs4LastActionEdge, u8(edge(0x4B)));
            e.call(kCbs4PromptDismiss, e.call(kCbs4PromptGet, 0), {3});
            e.call(kCbs4RefreshPage, s, {2});
        }
    }
    e.release(mk);
}

// 00555DC0 thiscall(screen) ret 0: binds the GUI widgets by name (FindChildByName(name, 1), temporary strings freed):
//  page +14h: Main_Listbox -> +1Ch (listener +8), MainListbox_Text -> +24h (under +1Ch), SelectedConflict_Text -> +34h (last);
//  page +18h: column_FrameBox +210h, listbox_FrameBox +214h (both vt +34h(0)), clipbox_Clipbox +218h, slider_Group +1FCh
//  (scroll_up_Icon +200h, scroll_down_Icon +204h, slider_FrameBox +20Ch, back_Icon +208h); Settings_Listbox +20h (under the clip
//  box; listener +8, +12Ch = 0, +130h = [CEE600], +134h = 0, SetField124(0.75, 0), +128h = [CEE600]).
//  Scroll widgets get listener fields (+0Ch, 0); scroller +1A0h: AttachContent(+20h), AttachScrollBar(+20Ch,
//  float(back h - frame h), +200h, +204h). Template rows of +20h: setting_Group +28h (vt +34h(0); text children named by the
//  globals E086A0..E086A8 set to CE3A0C, E086AC / E086B0 children vt +34h(0)), slider_Group +2Ch and toggle_text_Group +30h
//  (vt +34h(0), arrow_left/right_Icon listener fields; FindAutoControlGroup(+2Ch, edx = +0Ch)).
template <class E> void CbsBindWidgets_555DC0(E& e, u32 s) {
    const u32 mk = e.mark();
    const u32 lst = s + 8, lf = s + 0xC;
    e.w32(s + 0x1C, Cbs4Find(e, e.r32(s + 0x14), int(::game::exe::var::text::Main_Listbox), 0xC));            // Main_Listbox
    e.call(kCbs4ListSetListener, e.r32(s + 0x1C), {lst});
    e.w32(s + 0x24, Cbs4Find(e, e.r32(s + 0x1C), int(::game::exe::var::text::MainListbox_Text), 0x10));           // MainListbox_Text
    e.w32(s + 0x210, Cbs4Find(e, e.r32(s + 0x18), int(::game::exe::var::text::column_FrameBox), 0xF));           // column_FrameBox
    e.v(e.r32(s + 0x210), 0x34, {0});
    e.w32(s + 0x214, Cbs4Find(e, e.r32(s + 0x18), int(::game::exe::var::text::listbox_FrameBox), 0x10));          // listbox_FrameBox
    e.v(e.r32(s + 0x214), 0x34, {0});
    e.w32(s + 0x218, Cbs4Find(e, e.r32(s + 0x18), int(::game::exe::var::text::clipbox_Clipbox), 0xF));           // clipbox_Clipbox
    e.w32(s + 0x20, Cbs4Find(e, e.r32(s + 0x218), int(::game::exe::var::text::Settings_Listbox), 0x10));          // Settings_Listbox
    e.call(kCbs4ListSetListener, e.r32(s + 0x20), {lst});
    {
        const u32 lb = e.r32(s + 0x20);
        e.wf(lb + 0x12C, 0.0f); e.w32(lb + 0x130, e.r32(int(::game::exe::var::rdata::rdata_CEE600))); e.wf(lb + 0x134, 0.0f);
        e.call(kCbs4ListSetField124, lb, {e.r32(int(::game::exe::var::rdata::rdata_CEE07C)), 0});
        e.w32(e.r32(s + 0x20) + 0x128, e.r32(int(::game::exe::var::rdata::rdata_CEE600)));
    }
    e.w32(s + 0x1FC, Cbs4Find(e, e.r32(s + 0x18), int(::game::exe::var::text::slider_Group), 0xC));           // slider_Group
    e.w32(s + 0x200, Cbs4Find(e, e.r32(s + 0x1FC), int(::game::exe::var::text::scroll_up_Icon), 0xE));          // scroll_up_Icon
    e.w32(s + 0x204, Cbs4Find(e, e.r32(s + 0x1FC), int(::game::exe::var::text::scroll_down_Icon), 0x10));         // scroll_down_Icon
    e.w32(s + 0x20C, Cbs4Find(e, e.r32(s + 0x1FC), int(::game::exe::var::text::slider_FrameBox), 0xF));          // slider_FrameBox
    e.w32(s + 0x208, Cbs4Find(e, e.r32(s + 0x1FC), int(::game::exe::var::text::back_Icon), 9));            // back_Icon
    e.call(kCbs4SetListenerFields, e.r32(s + 0x200), {lf, 0});
    e.call(kCbs4SetListenerFields, e.r32(s + 0x204), {lf, 0});
    e.call(kCbs4SetListenerFields, e.r32(s + 0x20C), {lf, 0});
    e.call(kCbs4ScrollerAttach, s + 0x1A0, {e.r32(s + 0x20)});
    {
        const double hb = e.rf(e.call(kCbs4GetSize, e.r32(s + 0x208)) + 4);
        const u32 up = e.r32(s + 0x200), dn = e.r32(s + 0x204);
        const double hf = e.rf(e.call(kCbs4GetSize, e.r32(s + 0x20C)) + 4);
        e.call(kCbs4ScrollerAttachBar, s + 0x1A0, {e.r32(s + 0x20C), bf(float(hb - hf)), up, dn});
    }
    e.w32(s + 0x28, Cbs4Find(e, e.r32(s + 0x20), int(::game::exe::var::text::setting_Group), 0xD));           // setting_Group
    e.v(e.r32(s + 0x28), 0x34, {0});
    {
        const u32 sN = e.local(8);
        for (u32 g : {::game::exe::var::data::data_E086A0, ::game::exe::var::data::data_E086A4, ::game::exe::var::data::data_E086A8}) {
            e.call(kStrAssign, sN, {e.r32(g)});
            const u32 w = e.call(kCbs4FindChild, e.r32(s + 0x28), {sN, 1});
            e.call(kCbs4TextSetCStr, w, {int(::game::exe::var::strings::empty), 0});
            Cbs4FreeStr(e, sN);
        }
        for (u32 g : {::game::exe::var::data::data_E086AC, ::game::exe::var::data::data_E086B0}) {
            e.call(kStrAssign, sN, {e.r32(g)});
            const u32 w = e.call(kCbs4FindChild, e.r32(s + 0x28), {sN, 1});
            e.v(w, 0x34, {0});
            Cbs4FreeStr(e, sN);
        }
    }
    e.w32(s + 0x2C, Cbs4Find(e, e.r32(s + 0x20), int(::game::exe::var::text::slider_Group), 0xC));           // slider_Group (row template)
    e.v(e.r32(s + 0x2C), 0x34, {0});
    auto setLf = [&](u32 w) { e.call(kCbs4SetListenerFields, w, {lf, 0}); };
    Cbs4FindUse(e, e.r32(s + 0x2C), int(::game::exe::var::text::arrow_left_Icon), 0xF, setLf);     // arrow_left_Icon
    Cbs4FindUse(e, e.r32(s + 0x2C), int(::game::exe::var::text::arrow_right_Icon), 0x10, setLf);    // arrow_right_Icon
    { const u32 a[1] = {0}; e.d().raw(kCbs4FindAutoGroup, e.r32(s + 0x2C), lf, a, 0, R_EAX); }  // fastcall(ecx, edx), no stack args
    e.w32(s + 0x30, Cbs4Find(e, e.r32(s + 0x20), int(::game::exe::var::text::toggle_text_Group), 0x11));          // toggle_text_Group
    e.v(e.r32(s + 0x30), 0x34, {0});
    Cbs4FindUse(e, e.r32(s + 0x30), int(::game::exe::var::text::arrow_left_Icon), 0xF, setLf);
    Cbs4FindUse(e, e.r32(s + 0x30), int(::game::exe::var::text::arrow_right_Icon), 0x10, setLf);
    e.w32(s + 0x34, Cbs4Find(e, e.r32(s + 0x14), int(::game::exe::var::text::SelectedConflict_Text), 0x15));          // SelectedConflict_Text
    e.release(mk);
}
enum : u32 {
    kCbs4ListSetSel = ::game::exe::fn::listbox::selectRow, kCbs4ListClearRows = ::game::exe::fn::hud::BSP_GuiListbox_ClearRows, kCbs4Clone = ::game::exe::fn::widget::clone, kCbs4SetHitClip = ::game::exe::fn::hud::BSP_GuiWidget_SetHitClipRectFromWidget,
    kCbs4MapLowerBound = ::game::exe::fn::other::STL_WordVectorMap_LowerBound_005548C0, kCbs4Strcmp = ::game::exe::fn::other::stricmp, kCbs4FindConflict = ::game::exe::fn::camera::BSP_InputSettings_FindBindingConflict, kCbs4SetLocalX = ::game::exe::fn::hud::BSP_GuiWidget_SetLocalX,
    kCbs4ListInsertRow = ::game::exe::fn::guiListbox::insertRow, kCbs4KindMapIndex = ::game::exe::fn::other::STL_Tree_MapIndex_StringSensitivity_N2C_0055A9A0, kCbs4FloatMapLookup = ::game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, kCbs4SetSliderRow = ::game::exe::fn::camera::BSP_ControlBindingScreen_SetSliderRow,
    kCbs4ListRowsVec = ::game::exe::fn::other::fn_A9AC50, kCbs4ListItem = ::game::exe::fn::other::STL_inst_00a9be00, kCbs4ResolvedPos = ::game::exe::fn::widget::place, kCbs4ScrollerSetRange = int(::game::exe::fn::hud::BSP_GuiScroller_SetScrollRange)
};
// inlined native string from a C string: strlen, then as Cbs4StrLit
template <class E> void Cbs4StrC(E& e, u32 s, u32 p) { u32 n = 0; while (e.r8(p + n)) ++n; Cbs4StrLit(e, s, p, n); }
// FindChildByName(parent, C string *global) with the temporary freed (string built with strlen, exe 0055D380 style)
template <class E> u32 Cbs4FindG(E& e, u32 parent, u32 global) {
    const u32 mk = e.mark(); const u32 s = e.local(8);
    Cbs4StrC(e, s, e.r32(global));
    const u32 w = e.call(kCbs4FindChild, parent, {s, 1});
    Cbs4FreeStr(e, s); e.release(mk); return w;
}
// _ftol2 of an x87 value: truncation, out of range / NaN -> integer indefinite (low dword of 8000000000000000h = 0)
inline u32 Cbs4Ftol(double v) {
    if (!(v > -9.2233720368547758e18 && v < 9.2233720368547758e18)) return 0;
    return u32(uint64_t(int64_t(v)));
}
// "Right_Text" child of w moved to x = float(float(src+114h / 960.0) + 1/96) (exe inlined twice in 0055D380)
template <class E> void Cbs4PlaceRightText(E& e, u32 w, u32 src) {
    const u32 mk = e.mark(); const u32 sR = e.local(8);
    Cbs4StrLit(e, sR, int(::game::exe::var::text::Right_Text), 0xA);
    const float a = float(double(e.rf(src + 0x114)) / 960.0);   // fdiv qword [CEC380] = 960.0
    const float x = float(double(a) + 0.010416666666666666);
    const u32 rt = e.call(kCbs4FindChild, w, {sR, 1});
    e.call(kCbs4SetLocalX, rt, {bf(x)});
    Cbs4FreeStr(e, sR); e.release(mk);
}

// 0055D380 thiscall(screen) ret 0: rebuilds the settings listbox (+20h) of the selected device (+16Ch into settings +18h).
//  For every action key of the device (+34h, 8 B native strings): row = clone of template +28h, visible, listener fields (+0Ch, 0),
//  id +D8h = i | FFFF0000h, hit clip = +218h. Name child (global E086A0): key text when the action is in the device map (find via
//  LowerBound + strcmp), else "^" + key and the row is a non-selectable separator (+77h). Mapped rows: slot texts (E086A4 / E086A8,
//  BindingSlotText(dev, key, 0 / 1), ids | FE000000h / FF000000h), conflict markers (E086AC / E086B0 visible = FindBindingConflict
//  (dev, key, 0 / 1, 0)) with "Right_Text" placed after the slot text. Then the sensitivities block (+44h): header + "^FE_pc.cs_invert",
//  kind 3 / 4 entries as toggle rows (+30h, "FE.opt_normal" when value > 0 else "FE.opt_inverted"), two spacer rows,
//  "^FE_pc.controls_sensitivities", other kinds as slider rows (+2Ch, slider = -1 - trunc(value * -4)). Finally the selection
//  (min(+174h, rows - 1)), listener, refresh of the selected binding in mode 2, and the scroller range
//  float(float(last.y - first.y) + first.h + 0.015) - clip h.
//  Checked-iterator asserts (0BF6713) are not mirrored. The conflict flag is pushed as the dword [esp+48h] whose upper 3 bytes are
//  uninitialised stack in the exe: the port pushes the byte (the callee, vt +34h SetVisible(bool), reads the byte only).
template <class E> void CbsBuildSettingsList_55D380(E& e, u32 s) {
    const u32 mk = e.mark();
    const u32 lf = s + 0xC;
    e.call(kCbs4ListSetListener, e.r32(s + 0x20), {0});
    e.v(e.r32(s + 0x20), 0x60, {0});
    e.call(kCbs4ListClearRows, e.r32(s + 0x20));
    const u32 st = e.call(kCbs4SettingsGet, 0);
    const u32 dkey = e.r32(st + 0x18) + e.r32(s + 0x16C) * 8;
    const u32 dev = e.call(kCbs4DeviceMapIndex, st + 8, {dkey});
    for (u32 i = 0;; ++i) {
        const u32 f34 = e.r32(dev + 0x34);
        if (!f34 || i >= u32(i32(e.r32(dev + 0x38) - f34) >> 3)) break;
        const u32 mi = e.mark();   // per-row temporaries (GameEnv local buffer is 512 B)
        const u32 row = e.call(kCbs4Clone, e.r32(s + 0x28), {0});
        e.v(row, 0x34, {1});
        e.call(kCbs4SetListenerFields, row, {lf, 0});
        e.w32(row + 0xD8, i | 0xFFFF0000u);
        e.call(kCbs4SetHitClip, row, {e.r32(s + 0x218), 1});
        const u32 akey = e.r32(dev + 0x34) + i * 8;
        const u32 end = e.r32(dev + 4);
        const u32 it = e.call(kCbs4MapLowerBound, dev, {akey});
        bool found = false;
        if (it != e.r32(dev + 4)) {
            i32 r;
            if (e.r32(akey) == 0) r = e.r32(it + 0xC) ? -1 : 0;
            else if (e.r32(it + 0xC) == 0) r = 0;
            else r = i32(e.call(kCbs4Strcmp, 0, {e.r32(akey + 4), e.r32(it + 0x10)}));
            found = r >= 0;
        }
        found = found && it != end;
        const u32 wName = Cbs4FindG(e, row, int(::game::exe::var::data::data_E086A0));
        if (found) {
            e.call(kCbs4TextSetSource, wName, {akey, 1});
        } else {
            const u32 sT = e.local(8), tmp = e.local(8);
            Cbs4StrLit(e, sT, int(::game::exe::var::rdata::rdata_CEE73C), 1);
            const u32 c = e.call(kStrConcat, sT, {tmp, akey});
            e.call(kCbs4TextSetSource, wName, {c, 1});
            Cbs4FreeStr(e, tmp); Cbs4FreeStr(e, sT);
        }
        if (!found) {
            e.w8(row + 0x77, 1);
            e.call(kCbs4ListInsertRow, e.r32(s + 0x20), {row, 0, 0});
            e.release(mi);
            continue;
        }
        e.w8(wName + 0x78, 0);
        const u32 w1 = Cbs4FindG(e, row, int(::game::exe::var::data::data_E086A4));
        const u32 w2 = Cbs4FindG(e, row, int(::game::exe::var::data::data_E086A8));
        {
            const u32 t = e.local(8);
            e.call(kCbs4TextSetSource, w1, {e.call(kCbs4BindingSlotText, st, {t, dkey, akey, 0}), 1});
            Cbs4FreeStr(e, t);
        }
        e.w8(w1 + 0x78, 1);
        e.call(kCbs4SetListenerFields, w1, {lf, 0});
        e.w32(w1 + 0xD8, i | 0xFE000000u);
        {
            const u32 t = e.local(8);
            e.call(kCbs4TextSetSource, w2, {e.call(kCbs4BindingSlotText, st, {t, dkey, akey, 1}), 1});
            Cbs4FreeStr(e, t);
        }
        e.w8(w2 + 0x78, 1);
        e.call(kCbs4SetListenerFields, w2, {lf, 0});
        e.w32(w2 + 0xD8, i | 0xFF000000u);
        const u32 c1 = u8(e.call(kCbs4FindConflict, st, {dkey, akey, 0, 0}));
        const u32 w3 = Cbs4FindG(e, row, int(::game::exe::var::data::data_E086AC));
        e.v(w3, 0x34, {c1});
        if (c1) Cbs4PlaceRightText(e, w3, w1);
        const u32 c2 = u8(e.call(kCbs4FindConflict, st, {dkey, akey, 1, 0}));
        const u32 w4 = Cbs4FindG(e, row, int(::game::exe::var::data::data_E086B0));
        e.v(w4, 0x34, {c2});
        if (c2) Cbs4PlaceRightText(e, w4, w2);
        e.call(kCbs4ListInsertRow, e.r32(s + 0x20), {row, 0, 0});
        e.release(mi);
    }
    const u32 f44 = e.r32(dev + 0x44);
    if (f44 && (i32(e.r32(dev + 0x48) - f44) >> 3)) {
        u32 hdr = e.call(kCbs4Clone, e.r32(s + 0x28), {0});
        e.v(hdr, 0x34, {1});
        e.w8(hdr + 0x77, 1);
        e.call(kCbs4ListInsertRow, e.r32(s + 0x20), {hdr, 0, 0});
        hdr = e.call(kCbs4Clone, e.r32(s + 0x28), {0});
        e.v(hdr, 0x34, {1});
        {
            const u32 m2 = e.mark(); const u32 t = e.local(8);
            Cbs4StrC(e, t, e.r32(int(::game::exe::var::data::data_E086A0)));
            e.call(kCbs4TextSetCStr, e.call(kCbs4FindChild, hdr, {t, 1}), {int(::game::exe::var::text::FE_pc_cs_invert), 1});
            Cbs4FreeStr(e, t); e.release(m2);
        }
        e.w8(hdr + 0x77, 1); e.w8(hdr + 0x78, 0);
        e.call(kCbs4ListInsertRow, e.r32(s + 0x20), {hdr, 0, 0});
        i32 cnt = 0;
        u32 last = hdr;
        for (u32 j = 0;; ++j) {
            const u32 f = e.r32(dev + 0x44);
            if (!f || j >= u32(i32(e.r32(dev + 0x48) - f) >> 3)) break;
            const u32 kind = e.r32(e.call(kCbs4KindMapIndex, dev + 0x18, {e.r32(dev + 0x44) + j * 8}));
            if (kind != 3 && kind != 4) continue;
            const u32 r = e.call(kCbs4Clone, e.r32(s + 0x30), {0});
            e.v(r, 0x34, {1});
            e.call(kCbs4SetListenerFields, r, {lf, 0});
            e.w32(r + 0xD8, e.r32(e.r32(s + 0x20) + 0x104) | 0xFFFF0000u);
            e.call(kCbs4SetHitClip, r, {e.r32(s + 0x218), 1});
            const u32 key = e.r32(dev + 0x44) + j * 8;
            e.call(kCbs4KindMapIndex, dev + 0x18, {key});
            const u32 w = Cbs4FindG(e, r, int(::game::exe::var::data::data_E086A0));
            e.call(kCbs4TextSetSource, w, {key, 1});
            e.w8(w + 0x78, 0);
            const u32 wv = Cbs4Find(e, r, int(::game::exe::var::text::var_Text), 8);    // var_Text
            const u32 p = e.call(kCbs4FloatMapLookup, dev + 0x24, {key});
            const u32 label = CbsNameIs(e, key, ::game::binding::option)
                ? (::game::binding::enabled(e.rf(p)) ? ::game::exe::var::text::globals_yes : ::game::exe::var::text::globals_no)
                : (e.rf(p) > 0 ? ::game::exe::var::text::FE_opt_normal : ::game::exe::var::text::FE_opt_inverted);
            e.call(kCbs4TextSetCStr, wv, {label, 1});
            e.w8(wv + 0x78, 0);
            e.call(kCbs4ListInsertRow, e.r32(s + 0x20), {r, 0, 0});
            ++cnt;
        }
        if (cnt > 0) {
            u32 x = e.call(kCbs4Clone, e.r32(s + 0x28), {0});
            e.v(x, 0x34, {1});
            e.w8(x + 0x77, 1);
            e.call(kCbs4ListInsertRow, e.r32(s + 0x20), {x, 0, 0});
            x = e.call(kCbs4Clone, e.r32(s + 0x28), {0});
            e.v(x, 0x34, {1});
            e.w8(x + 0x77, 1); e.w8(x + 0x78, 0);
            e.call(kCbs4ListInsertRow, e.r32(s + 0x20), {x, 0, 0});
            last = x;
        }
        {
            const u32 m2 = e.mark(); const u32 t = e.local(8);
            Cbs4StrC(e, t, e.r32(int(::game::exe::var::data::data_E086A0)));
            e.call(kCbs4TextSetCStr, e.call(kCbs4FindChild, last, {t, 1}), {int(::game::exe::var::text::FE_pc_controls_sensitivities), 1});
            Cbs4FreeStr(e, t); e.release(m2);
        }
        for (u32 k = 0;; ++k) {
            const u32 f = e.r32(dev + 0x44);
            if (!f || k >= u32(i32(e.r32(dev + 0x48) - f) >> 3)) break;
            const u32 kind = e.r32(e.call(kCbs4KindMapIndex, dev + 0x18, {e.r32(dev + 0x44) + k * 8}));
            if (kind == 3 || kind == 4) continue;
            const u32 r = e.call(kCbs4Clone, e.r32(s + 0x2C), {0});
            e.v(r, 0x34, {1});
            e.call(kCbs4SetListenerFields, r, {lf, 0});
            e.w32(r + 0xD8, e.r32(e.r32(s + 0x20) + 0x104) | 0xFFFF0000u);
            e.call(kCbs4SetHitClip, r, {e.r32(s + 0x218), 1});
            {
                const u32 m2 = e.mark(); const u32 t = e.local(8);
                Cbs4StrLit(e, t, int(::game::exe::var::text::dodgeListboxAutoControl_Group), 0x1D);    // dodgeListboxAutoControl_Group
                const u32 v104 = e.r32(e.r32(s + 0x20) + 0x104);
                e.w32(e.call(kCbs4FindChild, r, {t, 1}) + 0xD8, v104);
                Cbs4FreeStr(e, t); e.release(m2);
            }
            const u32 key = e.r32(dev + 0x44) + k * 8;
            e.call(kCbs4KindMapIndex, dev + 0x18, {key});
            const u32 w = Cbs4FindG(e, r, int(::game::exe::var::data::data_E086A0));
            e.call(kCbs4TextSetSource, w, {key, 1});
            e.w8(w + 0x78, 0);
            const u32 p = e.call(kCbs4FloatMapLookup, dev + 0x24, {key});
            const u32 iv = Cbs4Ftol(double(e.rf(p)) * -4.0);
            { const u32 a[1] = {0}; e.d().raw(kCbs4SetSliderRow, r, 0xFFFFFFFFu - iv, a, 0, R_EAX); }   // fastcall(row, edx = -1 - v)
            e.call(kCbs4ListInsertRow, e.r32(s + 0x20), {r, 0, 0});
        }
    }
    {
        const u32 lb = e.r32(s + 0x20);
        const i32 n = i32(e.r32(e.call(kCbs4ListRowsVec, lb) + 8) - 1);
        const i32 cur = i32(e.r32(s + 0x174));
        e.call(kCbs4ListSetSel, e.r32(s + 0x20), {u32(cur >= n ? n : cur)});
    }
    e.v(e.r32(s + 0x20), 0x80, {1});
    e.call(kCbs4ListSetListener, e.r32(s + 0x20), {s + 8});
    e.v(e.r32(s + 0x20), 0x60, {1});
    e.w8(e.r32(s + 0x20) + 0x77, 0);
    if (e.r32(s + 0x168) == 2) e.call(kCbs4RefreshSelected, s);
    e.call(kCbs4ScrollerAttach, s + 0x1A0, {0});
    {
        const u32 pa = e.local(8), pb = e.local(8);
        const u32 lb = e.r32(s + 0x20);
        const u32 nIt = e.r32(lb + 0x104);
        const double yl = e.rf(e.call(kCbs4ResolvedPos, e.call(kCbs4ListItem, lb, {nIt - 1}), {pa}) + 4);
        const double yf = e.rf(e.call(kCbs4ResolvedPos, e.call(kCbs4ListItem, e.r32(s + 0x20), {0}), {pb}) + 4);
        const float dy = float(yl - yf);
        const double h0 = e.rf(e.call(kCbs4GetSize, e.call(kCbs4ListItem, e.r32(s + 0x20), {0})) + 4);
        const float h = float((h0 + 0.014999999664723873) + double(dy));
        const double hc = e.rf(e.call(kCbs4GetSize, e.r32(s + 0x218)) + 4);
        e.call(kCbs4ScrollerSetRange, s + 0x1A0, {bf(float(double(h) - hc))});
    }
    e.release(mk);
}
enum : u32 {
    kCbs4InputMgrGet = ::game::exe::fn::input::get, kCbs4InputMgrUpdate = ::game::exe::fn::input::update, kCbs4CmdBar = ::game::exe::var::helpBar, kCbs4CmdBarRebuild = ::game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild,
    kCbs4HasKind2 = ::game::exe::fn::camera_and_input::InputSettings_DeviceHasBindingKind2, kCbs4SetHelpLine = ::game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, kCbs4ResetHighlight = ::game::exe::fn::render::BSP_GuiListbox_ResetHighlight, kCbs4LuaGlobals = ::game::exe::fn::lua::globals,
    kCbs4LuaGetByName = ::game::exe::fn::lua::byName, kCbs4LuaDestruct = ::game::exe::fn::lua::end, kCbs4LuaGetByIndex = ::game::exe::fn::lua::byIndex, kCbs4LuaIsNil = ::game::exe::fn::planes::luaIsNil,
    kCbs4LuaGetString = ::game::exe::fn::lua::text, kCbs4ListAllocSentinel = ::game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, kCbs4VfsEnumerate = ::game::exe::fn::files::BSP_VFS_EnumerateResources, kCbs4ListPopFront = ::game::exe::fn::other::BSP_PooledStringList_PopFront,
    kCbs4Memmove2 = ::game::exe::fn::other::memmove, kCbs4Strstr = ::game::exe::fn::other::strstr, kCbs4DataOrEmpty = ::game::exe::fn::other::BSP_NativeString_DataOrEmpty, kCbs4Memset = ::game::exe::fn::other::memset,
    kCbs4TextSetEllipsized = ::game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, kCbs4ListClearStorage = ::game::exe::fn::other::BSP_PooledStringList_ClearStorage, kCbs4BuildSettings = int(::game::exe::fn::camera::BSP_ControlBindingScreen_BuildSettingsList)
};
// 0054B530 MainMenuCommandBar_Rebuild([E1930C], 15 stack words): five (string*, flag, code) button triples, strings freed after
template <class E> void Cbs4CmdBar(E& e, std::initializer_list<u32> a) { e.call(kCbs4CmdBarRebuild, e.r32(kCbs4CmdBar), a); }

// 0055E3A0 thiscall(screen, page) ret 4: switch the ControlBindingScreen page (0 categories, 1 presets, 2 device bindings,
//  3 adjust). InputManager update (0.0), +195h = 1, +198h = 0.5 (input lockout), conflict text vt +84h(in game). Command bar
//  (back / navigate / select buttons, by page). Page 2 with no touch device ([E19428] clear, no backend class-2 device) and the
//  selected action bound to a kind-2 input: "FE_pc.cs_touchcontroller" prompt (slot 3), mode +168h = 4, return.
//  Common: +168h = page, both listboxes hidden, empty help line, the settings listbox listener cleared unless switching between
//  modes 2 and 3. Page 0: category rows (settings device names, +18h) and "FE_pc.controls_loadpreset" (id 1). Page 1: preset rows
//  from the Lua table ControlPresetsOrder, then "Presets/*.preset" files (VFS enumerate; at most 10 rows, 7 in game) whose name is
//  [0-9A-Za-z ] and whose first 15 bytes equal "CONTROL_PRESET\x01". Page 2: frame title "^<device>", BuildSettingsList (unless
//  coming back from mode 3). Page 3: adjust page. Tails: select the page's remembered row, listeners, slider group visibility.
template <class E> void CbsRefreshPage_55E3A0(E& e, u32 s, u32 page) {
    const u32 mk = e.mark();
    u32 st = e.call(kCbs4SettingsGet, 0);
    e.call(kCbs4InputMgrUpdate, e.call(kCbs4InputMgrGet, 0), {bf(0.0f)});
    e.w8(s + 0x195, 1); e.w32(s + 0x198, e.r32(int(::game::exe::var::rdata::rdata_CE3800)));
    auto ingame = [&] { return e.r8(e.r32(kCbs4Game) + 0x61F) != 0; };
    e.v(e.r32(s + 0x214), 0x84, {u32(ingame())});
    const u32 sa = e.local(8), sb = e.local(8), sc = e.local(8), sd = e.local(8), se = e.local(8);
    if (page == 2) {
        e.call(kStrAssign, sa, {int(::game::exe::var::text::globals_back)}); e.call(kStrAssign, sb, {int(::game::exe::var::strings::empty)}); e.call(kStrAssign, sc, {int(::game::exe::var::text::globals_navigate)});
        e.call(kStrAssign, sd, {int(::game::exe::var::strings::empty)}); e.call(kStrAssign, se, {int(::game::exe::var::strings::empty)});
        Cbs4CmdBar(e, {0, se, 1, 0, sd, 1, uint32_t(-77), sc, 1, 0, sb, 1, uint32_t(-93), sa, 2});
        for (u32 x : {se, sd, sc, sb, sa}) Cbs4FreeStr(e, x);
        if (!e.r8(kCbs4LastActionEdge) && !e.call(kCbs4GetDevice, e.r32(kCbs4InputBackend), {2, 0}) &&
            u8(e.call(kCbs4HasKind2, st, {e.call(kCbs4ActionAt, st + 0x14, {e.r32(s + 0x16C)})}))) {
            e.call(kStrAssign, sb, {int(::game::exe::var::strings::empty)});
            e.call(kStrAssign, sa, {int(::game::exe::var::text::FE_pc_cs_touchcontroller)});
            const u32 sv = e.local(8);
            e.call(kStrAssign, sv, {int(::game::exe::var::strings::empty)});
            const u32 pr = e.call(kCbs4PromptGet, 0);
            e.call(kCbs4PromptRaise, pr, {3, sa, 3, 0, 0, sb, bf(0.0f), 0, e.r32(sv), e.r32(sv + 4), 1});
            Cbs4FreeStr(e, sa); Cbs4FreeStr(e, sb);
            e.w32(s + 0x168, 4);
            e.release(mk); return;
        }
        e.v(e.r32(s + 0x214), 0x34, {1});
    } else if (page == 3) {
        for (u32 x : {sa, sb, sc, sd, se}) e.call(kStrAssign, x, {int(::game::exe::var::strings::empty)});
        Cbs4CmdBar(e, {0, se, 1, 0, sd, 1, 0, sc, 1, 0, sb, 1, 0, sa, 1});
        for (u32 x : {se, sd, sc, sb, sa}) Cbs4FreeStr(e, x);
        e.v(e.r32(s + 0x214), 0x34, {1});
    } else {
        e.call(kStrAssign, sa, {int(::game::exe::var::text::globals_back)}); e.call(kStrAssign, sb, {int(::game::exe::var::strings::empty)}); e.call(kStrAssign, sc, {int(::game::exe::var::text::globals_navigate)});
        e.call(kStrAssign, sd, {int(::game::exe::var::strings::empty)}); e.call(kStrAssign, se, {int(::game::exe::var::text::globals_select)});
        Cbs4CmdBar(e, {uint32_t(-94), se, 0, 0, sd, 1, uint32_t(-77), sc, 1, 0, sb, 1, uint32_t(-93), sa, 2});
        for (u32 x : {se, sd, sc, sb, sa}) Cbs4FreeStr(e, x);
        e.v(e.r32(s + 0x214), 0x34, {0});
    }
    const u32 mode = e.r32(s + 0x168);
    const bool keep = (mode == 3 && page == 2) || (mode == 2 && page == 3);
    e.w32(s + 0x168, page);
    e.call(kCbs4ListSetListener, e.r32(s + 0x1C), {0});
    e.v(e.r32(s + 0x1C), 0x34, {0}); e.v(e.r32(s + 0x1C), 0x60, {0});
    e.v(e.r32(s + 0x20), 0x34, {0}); e.v(e.r32(s + 0x20), 0x60, {0});
    Cbs4StrLit(e, sa, int(::game::exe::var::strings::empty), 0);
    e.call(kCbs4SetHelpLine, e.r32(kCbs4CmdBar), {sa});
    Cbs4FreeStr(e, sa);
    if (!keep) { e.call(kCbs4ListSetListener, e.r32(s + 0x20), {0}); e.v(e.r32(s + 0x20), 0x60, {0}); }
    e.v(e.r32(s + 0x34), 0x34, {0});
    auto tailA = [&] {   // 55ECBB
        e.call(kCbs4ListSetSel, e.r32(s + 0x1C), {e.r32(s + page * 4 + 0x16C)});
        e.v(e.r32(s + 0x1C), 0x60, {1});
        e.w8(e.r32(s + 0x1C) + 0x77, 0);
        e.call(kCbs4ListSetListener, e.r32(s + 0x1C), {s + 8});
        e.v(e.r32(s + 0x1C), 0x80, {1});
        e.v(e.r32(s + 0x1FC), 0x34, {0});
    };
    if (page == 0) {
        e.call(kStrAssign, sa, {int(::game::exe::var::text::FE_pc_controls_categories)});
        Cbs4FrameSelect(e, 6, 0, sa);
        Cbs4FreeStr(e, sa);
        e.call(kCbs4ListClearRows, e.r32(s + 0x1C));
        u32 r = e.call(kCbs4Clone, e.r32(s + 0x24), {0});
        e.call(kCbs4TextSetCStr, r, {int(::game::exe::var::text::FE_pc_controls_general), 1});
        e.call(kCbs4ListInsertRow, e.r32(s + 0x1C), {r, 0, 0});
        for (u32 i = 0;; ++i) {
            const u32 f = e.r32(st + 0x18);
            if (!f || i >= u32(i32(e.r32(st + 0x1C) - f) >> 3)) break;
            r = e.call(kCbs4Clone, e.r32(s + 0x24), {0});
            e.v(r, 0x7C, {e.r8(kCbs4NoCfgLoad)});
            e.call(kCbs4TextSetSource, r, {e.r32(st + 0x18) + i * 8, 1});
            e.call(kCbs4ListInsertRow, e.r32(s + 0x1C), {r, 0, 0});
        }
        r = e.call(kCbs4Clone, e.r32(s + 0x24), {0});
        e.v(r, 0x7C, {e.r8(kCbs4NoCfgLoad)});
        e.w32(r + 0xD8, 1);
        e.call(kCbs4TextSetCStr, r, {int(::game::exe::var::text::FE_pc_controls_loadpreset), 1});
        e.call(kCbs4ListInsertRow, e.r32(s + 0x1C), {r, 0, 0});
        e.v(e.r32(s + 0x1C), 0x34, {1}); e.v(e.r32(s + 0x1C), 0x60, {1});
        e.call(kCbs4ResetHighlight, e.r32(s + 0x1C), {1, 1});
        e.w8(s + 0x19C, 0);
        if (ingame()) {
            Cbs4StrLit(e, sb, int(::game::exe::var::text::FE_pc_controls_categories), 0x1A);
            Cbs4FrameSelect(e, 0, 0, sb);
            Cbs4FreeStr(e, sb);
        }
        tailA();
    } else if (page == 1) {
        e.call(kStrAssign, sa, {int(::game::exe::var::text::FE_pc_controls_loadpreset_CEE790)});
        Cbs4FrameSelect(e, 6, 0, sa);
        Cbs4FreeStr(e, sa);
        e.call(kCbs4ListClearRows, e.r32(s + 0x1C));
        const u32 V = e.local(16);   // VC8 vector of native strings: +4 first, +8 last, +0Ch end
        e.w32(V + 4, 0); e.w32(V + 8, 0); e.w32(V + 0xC, 0);
        const u32 st2 = e.call(kCbs4SettingsGet, 0);
        const u32 og = e.local(0x14), ot = e.local(0x14), oi = e.local(0x14);
        e.call(kCbs4LuaGetByName, e.call(kCbs4LuaGlobals, st2 + 0x78, {og}), {ot, int(::game::exe::var::text::ControlPresetsOrder)});
        e.call(kCbs4LuaDestruct, og);
        u32 idx = 1;
        bool more = !u8(e.call(kCbs4LuaIsNil, e.call(kCbs4LuaGetByIndex, ot, {oi, idx})));
        e.call(kCbs4LuaDestruct, oi);
        const u32 ss = e.local(8);
        while (more) {
            const u32 p = e.call(kCbs4LuaGetString, e.call(kCbs4LuaGetByIndex, ot, {oi, idx}));
            Cbs4StrC(e, ss, p);
            const u32 len = e.r32(ss), ptr = e.r32(ss + 4);
            e.call(kStrVecAppend, V, {ss});
            if (ptr) { const u32 pool = e.call(kPoolGet, 0); e.call(kPoolReturn, pool, {ptr, len + 1, 1}); }
            e.call(kCbs4LuaDestruct, oi);
            ++idx;
            more = !u8(e.call(kCbs4LuaIsNil, e.call(kCbs4LuaGetByIndex, ot, {oi, idx})));
            e.call(kCbs4LuaDestruct, oi);
        }
        for (u32 k = 0;; ++k) {
            const u32 f = e.r32(V + 4);
            if (!f || k >= u32(i32(e.r32(V + 8) - f) >> 3)) break;
            const u32 w = e.call(kCbs4Clone, e.r32(s + 0x24), {0});
            e.call(kCbs4TextSetSource, w, {e.r32(V + 4) + k * 8, 1});
            e.call(kCbs4ListInsertRow, e.r32(s + 0x1C), {w, 0, 0});
        }
        const u32 L = e.local(0xC);
        e.w32(L + 4, e.call(kCbs4ListAllocSentinel, L)); e.w32(L + 8, 0);
        const u32 sExt = e.local(8), sDir = e.local(8);
        Cbs4StrLit(e, sExt, int(::game::exe::var::text::preset), 7);
        Cbs4StrLit(e, sDir, int(::game::exe::var::text::Presets), 7);
        e.call(kCbs4VfsEnumerate, e.r32(kCbs4Vfs), {sDir, sExt, 0, L});
        Cbs4FreeStr(e, sDir); Cbs4FreeStr(e, sExt);
        const u32 sP = e.local(8), sF = e.local(8), buf = e.local(0x40), sH = e.local(8), rd = e.local(4), sz = e.local(8);
        while (e.r32(L + 8)) {
            if (i32(e.r32(e.r32(s + 0x1C) + 0x104)) >= (ingame() ? 7 : 10)) break;
            e.call(kCbs4ListPopFront, L, {sP});
            e.w32(sF, 0); e.w32(sF + 4, 0);
            e.call(kStrResize, sF, {e.r32(sP), 1});
            if (e.r32(sP)) e.call(kMemmove, 0, {e.r32(sF + 4), e.r32(sP + 4), e.r32(sF)});   // exe tests the popped length
            u32 len = e.r32(sP);
            if (len) {
                const u32 n = len < 8 ? len : 8;
                const u32 p = e.r32(sP + 4);
                e.call(kCbs4Memmove2, 0, {p, p + n, len - n});
                e.call(kStrResize, sP, {e.r32(sP) - n, 1});
                len = e.r32(sP);
            }
            u32 pos = 0xFFFFFFFFu;
            if (const u32 p = e.r32(sP + 4)) {
                const u32 q = e.call(kCbs4Strstr, 0, {p, int(::game::exe::var::text::preset)});
                len = e.r32(sP);
                if (q) pos = q - e.r32(sP + 4);
            }
            if (pos < len) {
                const u32 cnt = (pos + 7 > len) ? len - pos : 7;
                const u32 p = e.r32(sP + 4);
                e.call(kCbs4Memmove2, 0, {p + pos, p + pos + cnt, len - cnt - pos});
                e.call(kStrResize, sP, {e.r32(sP) - cnt, 1});
                len = e.r32(sP);
            }
            bool ok = len != 0;
            if (ok) {
                const u32 p = e.call(kCbs4DataOrEmpty, sP);
                for (u32 i = 0; i < len; ++i) {
                    const u8 c = e.r8(p + i);
                    if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == ' ')) { ok = false; break; }
                }
            }
            if (ok) {
                bool good = true;
                const u32 fh = e.v(e.r32(kCbs4Vfs), 4, {sF, 2});
                if (!fh || !e.vb(fh, 0x18)) good = false;
                else {
                    e.call(kCbs4Memset, 0, {buf, 0, 0x40});
                    Cbs4StrLit(e, sH, int(::game::exe::var::rdata::rdata_CEE75C), 0xF);
                    const u32 hp = e.r32(sH + 4), hl = e.r32(sH);
                    e.v(fh, 0x24, {buf, hl, rd});
                    const u32 q = hp ? hp : kCbs4PresetFallback;
                    for (u32 i = 0; i < hl; ++i) if (e.r8(buf + i) != e.r8(q + i)) { good = false; break; }
                    if (hp) { const u32 pool = e.call(kPoolGet, 0); e.call(kPoolReturn, pool, {hp, hl + 1, 1}); }
                }
                if (fh) e.v(fh, 4, {1});
                if (good) {
                    const u32 w = e.call(kCbs4Clone, e.r32(s + 0x24), {0});
                    const u32 h = e.r32(e.call(kCbs4GetSize, w) + 4);
                    e.w32(sz, e.r32(int(::game::exe::var::rdata::rdata_CEE758))); e.w32(sz + 4, h);
                    e.v(w, 0x58, {sz});
                    e.call(kCbs4TextSetEllipsized, w, {sP, e.r32(int(::game::exe::var::rdata::rdata_D7A260)), 1});
                    e.call(kCbs4ListInsertRow, e.r32(s + 0x1C), {w, 0, 0});
                }
            }
            Cbs4FreeStr(e, sF);
            Cbs4FreeStr(e, sP);
        }
        e.v(e.r32(s + 0x1C), 0x34, {1}); e.v(e.r32(s + 0x1C), 0x60, {1});
        e.call(kCbs4ResetHighlight, e.r32(s + 0x1C), {1, 1});
        e.call(kCbs4ListClearStorage, L);
        e.call(kOpDelete, 0, {e.r32(L + 4)});
        e.w32(L + 4, 0);
        e.call(kCbs4LuaDestruct, ot);
        if (const u32 f = e.r32(V + 4)) {
            const u32 l = e.r32(V + 8);
            for (u32 p = f; p != l; p += 8) if (const u32 q = e.r32(p + 4)) { const u32 pool = e.call(kPoolGet, 0); e.call(kPoolReturn, pool, {q, e.r32(p) + 1, 1}); }
            e.call(kOpDelete, 0, {f});
        }
        tailA();
    } else if (page == 2) {
        const u32 dkey = e.r32(st + 0x18) + e.r32(s + 0x16C) * 8;
        e.call(kCbs4DeviceMapIndex, st + 8, {dkey});
        if (!ingame()) {
            Cbs4StrLit(e, sb, int(::game::exe::var::rdata::rdata_CEE73C), 1);
            const u32 c = e.call(kStrConcat, sb, {sc, dkey});
            Cbs4FrameSelect(e, 6, 0, c);
            Cbs4FreeStr(e, sc); Cbs4FreeStr(e, sb);
        }
        if (!keep) e.call(kCbs4BuildSettings, s);
        else {
            e.v(e.r32(s + 0x20), 0x60, {1});
            e.w8(e.r32(s + 0x20) + 0x77, 0);
            e.call(kCbs4ListSetListener, e.r32(s + 0x20), {s + 8});
        }
        e.v(e.r32(s + 0x20), 0x34, {1}); e.v(e.r32(s + 0x20), 0x60, {1});
        e.v(e.r32(s + 0x1FC), 0x34, {1});
    } else if (page == 3) {
        if (!ingame()) {
            Cbs4StrLit(e, sd, int(::game::exe::var::text::FE_pc_controls_adjust), 0x16);
            Cbs4FrameSelect(e, 6, 0, sd);
            Cbs4FreeStr(e, sd);
        }
        e.v(e.r32(s + 0x20), 0x60, {0});
        e.w8(e.r32(s + 0x20) + 0x77, 1);
        e.v(e.r32(s + 0x20), 0x34, {1}); e.v(e.r32(s + 0x20), 0x60, {1});
        e.v(e.r32(s + 0x1FC), 0x34, {1});
    } else {
        tailA();
    }
    e.call(kCbs4ListSetListener, e.r32(s + 0x1C), {s + 8});   // 55ED0F
    e.w8(e.r32(s + 0x20) + 0x14A, 0);
    (void)st;
    e.release(mk);
}
}  // namespace ci