// perf_overlay_option.h - Options > Game > "Performance Overlay" (owner 17/12): the line with FPS / CPU / GPU at the top right, on or off from the
// game's own options instead of Scroll Lock alone. A tenth row on the game page (the game has nine: language .. cockpit), a check-box row like
// "Subtitles": its value text is the game's own FE.opt_enabled / FE.opt_disabled, its label and help are lockit keys of our own
// (FE.opt_game_perfoverlay, FE.opt_game_perfoverlay_help; tools/perf_option/install_perf_option_texts.py puts them into lockit\englishauthentic.lan).
// Who does what:
//   perf_overlay_option.cpp   OptionsScreen_BuildGamePage (5F58F0, moved from generated_menu/xmenu5f4ad0e_01.cpp): the page with the tenth row;
//                             the help line comes from word 9 of the game's help table of the page (languagePageHelp), set there once
//   options_screen_refresh_game_rows.cpp  OptionsScreen_RefreshGameRows (5F4C90): Enabled / Disabled behind the row
//   h5f42d0_01.cpp            OptionsScreen_AdjustFocusedValue: left / right / click flips it
// A flip acts at once and is kept at once (not on "Apply and Save", and "Cancel" does not take it back): the renderer shows or hides the line from
// the next frame (event Local\BSP_PERF_SHOW_<pid>, renderer/src/host_dx11/overlay_lib.inl), and perf_overlay=0/1 is written into the player's
// boot.ini (the launcher copies it as overlay= into bin\boot\d3d9.ini at every start, default 0) and overlay=0/1 into that d3d9.ini.
// Linux (linuxopts 23.12): the event is win_shim's named event (bsp_named_event), perf_overlay= goes into <run folder>/boot.ini and bsp.sh writes
// overlay=1 into the d3d9.ini of the next start.
#pragma once
namespace game::perf_option {
constexpr int kRow = 9;                // the row on the game page; rows 0..8 are the game's own
bool rowBuilt();                       // the game page was made by our builder (so the list has the row): false while 5F58F0 is switched off
bool shown();                          // the line is on now
void flip();                           // on <-> off, at once and kept
}  // namespace game::perf_option
