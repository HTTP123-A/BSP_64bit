// video_page.h - the Options pages of our own (owner 22.12): "Graphics" (page 8: preset, render scale, upscaler, anti-aliasing, texture filtering,
// tone mapping, sun glare, ray traced shadows, graphics card), "Sea and weather" (page 10: sea, wakes, rain,
// lightning, flak, foliage, birds) and "Realism" (page 9: the realism switches of bsp_ultra.ini). Rows, keys,
// presets: video_model.h; what the card can run: video_caps.inl. A change is written at once into <home>\boot\bsp_user.ini and applies at the next start.
// Who calls:
//   menu/options/options_root.cpp   the Options list (5F54F0 BuildMainList: Game, Audio, Video, Graphics, Sea and weather, Realism, Controls, ...) and its
//                                   activation (5F7C40 ActivateListRow): build(screen, page) for our three entries, mainHelp() for the help line order
//   generated_menu/h5f42d0_01.cpp   OptionsScreen_AdjustFocusedValue: left / right / click on a row of our pages -> adjust()
//   gui pause_options/options_menu.h the help line of a row: g_extraHelpTables[page] (set by build())
// The game's Update (5F7050) refreshes rows only for pages 1..7 and leaves 8 / 9 / 10 alone; adjust() refreshes our rows itself.
#pragma once
namespace game::video_page {
enum : int { kGraphics = 8, kRealism = 9, kSea = 10 };   // 10: "Sea and weather" (sea, wakes, rain, flak, island life)
void build(void* optionsScreen, int page);                    // g_E19650 = page, the rows, their values
void resetLayout(void* optionsScreen);                        // the game's row step again (the Options list and the game's own pages)
void adjust(void* optionsScreen, int page, int row, int delta);   // a row changed by the player: kept, written, shown
// the Options list in our order: its labels (guest pointers) and the help table of the list (gamePageHelp, read by the row index)
unsigned rootLabel(int entry);                                // entry 8 / 9 / 10: our text; else 0 (the game's table)
void mainHelp(const int* entries, int count);
}  // namespace game::video_page
