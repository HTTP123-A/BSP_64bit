"""Check the actual menu builders. Compile a listbox fixture with the local C++ toolchain."""
from pathlib import Path
import re
import sys
import os
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
GUI = ROOT / 'src/game/ui/gui'
OWN = ROOT / 'src/x64/clean/own/generated_menu'
LIFT = ROOT / 'src/game/ui_menu/lift/ui_03.cpp'

# Capture the rows and index passed to the listbox. Text pointers stand for table keys.
FIXTURE = r"""
#include <cstdint>
#include <cstddef>
#include <initializer_list>
#ifndef _MSC_VER
#define __fastcall
#endif
template<class T> using Ptr32 = T*;
struct GuiWidget { unsigned valueD8; bool flag77; const char* text; };
struct GuiListbox { GuiWidget rows[16]; int rowCount, selected, flag149, flag14A; };
struct MainMenuScreen {
    GuiListbox* list;
    int widget2F0, widget3DC, widget41C, rowTemplate, listListener, topLevelShown;
};
namespace game {
enum { kRowUsable, kRowTexts, kStreamedDialogs, kLastTopRow, kRowOfPage1,
       kRowOfPage2, kRowOfPage3, kRowTextsE08830 };
void mainMenuStartTitleMusic(MainMenuScreen*) {}
void streamedDialogManagerClearChannels(void*) {}
}
constexpr int kNoGlyph = 0, kGlyphB = 1;
int page;
int& menuState() { return page; }
template<class T> T& global(int k) { static T slots[8]{}; return slots[k]; }
const char* labels[] = {"a","b","c","d","e","f","g"};
const uint8_t usable[] = {1,1,1,1,1,1,1};
template<class T> const T* ptr(int k) {
    return reinterpret_cast<const T*>(k == game::kRowUsable ?
        static_cast<const void*>(usable) : static_cast<const void*>(labels));
}
void clearRows(GuiListbox* l) { *l = {}; l->selected = -1; }
GuiWidget pool[16];
int cursor;
GuiWidget* cloneWidget(int) { return &pool[cursor++ % 16]; }
GuiWidget* inserted[16];
void insertRow(GuiListbox* l, GuiWidget* w) { inserted[l->rowCount++] = w; }
void setText(GuiWidget* w, const char* s) { w->text = s; }
void selectIndex(GuiListbox* l, int i) { l->selected = i; }
template<class... T> void setVisible(T...) {}
template<class... T> void setListener(T...) {}
void setActive(GuiListbox*, int) {}
void selectFrame(const char*) {}
void setFrameFlag() {}
void enableSelection(GuiListbox*) {}
void showCommands(const char*, int, int) {}
void resetHighlight(GuiListbox*) {}
void placeList(MainMenuScreen*) {}
"""
CHECK = r"""
int check() {
    GuiListbox list{};
    MainMenuScreen screen{&list};
    constexpr int top[] = {0, 2, 3, 6};
    constexpr int library[] = {0, 1, 2, 3, 4, 6};
    for (int mode : {0, 1, 2}) {
        const int* keys = mode == 2 ? library : top;
        int count = mode == 2 ? 6 : 4;
        for (int key = -1; key <= 8; ++key) {
            auto& saved = global<int32_t>(mode == 2 ? game::kRowOfPage3 : game::kLastTopRow);
            saved = key;
            if (mode == 2) buildTacticalLibraryPage(&screen);
            else buildTopLevelPage(&screen, 0, mode);
            if (list.rowCount != count) return 1;
            int expected = 0;
            for (int i = 0; i < count; ++i) {
                const auto& item = *inserted[i];
                if (item.valueD8 != unsigned(keys[i]) || item.text != labels[keys[i]] || item.flag77) return 2;
                if (key == keys[i] && mode != 1) expected = i;
                // The listbox walks adjacent positions, including wrap at either end.
                for (int next : {(i+1)%count, (i+count-1)%count}) {
                    int32_t target = inserted[next]->valueD8;
                    int index = mode == 2 ? visibleIndex(libraryKeys, target) : visibleIndex(topKeys, target);
                    if (index < 0 || index >= list.rowCount || index != next) return 3;
                }
            }
            if (list.selected != expected || saved != keys[expected]) return 4;
        }
    }
    return 0;
}
"""


def verify():
    source = (GUI / 'hints_loading_menu.h').read_text()
    builders = source[source.index('constexpr int32_t topKeys'):source.index('inline const void* missionTree()')]
    builders += source[source.index('inline void __fastcall buildTacticalLibraryPage'):source.index('}  // namespace gui::hints_loading_menu')]
    single = source[source.index('inline void __fastcall buildSinglePlayerPage'):source.index('inline void __fastcall buildTacticalLibraryPage')]
    listener = (GUI / 'mainmenu_map/main_menu.h').read_text()
    actions = (OWN / 'xmenu588640e_01.cpp').read_text().split('void MainMenu_ActivateTopLevelItem(', 1)[1].split('\n}', 1)[0]
    restore = (OWN / 'xmenu5987f0b_01.cpp').read_text()
    help_lines = (OWN / 'xmenu5966f0c_01.cpp').read_text()
    lift = LIFT.read_text()
    if 'kSinglePlayerKeys[] = {0, 1, 2, 3, 7, 6, 4, 5};' not in source or 'for (int32_t k : kSinglePlayerKeys)' not in single \
            or 'case 5: game::mainMenuRequestSessionStates();' not in listener:
        raise ValueError('Missing skirmish selector')
    if 'case 6: page = kMenuSingleMissions;' not in listener or 'ebx == kTrainingRowKey ? u32(uintptr_t(kTrainingHelp))' not in help_lines:
        raise ValueError('Missing training row (B20.9 trainrow: key 6)')
    if 'case 7: page = kMenuSingleMissions;' not in listener or 'ebx == kPostWarRowKey ? u32(uintptr_t(kPostWarHelp))' not in help_lines \
            or 'case kKeyPostWar: return missionsOfGroup(kGroupPostWar) != 0;' not in single + source:
        raise ValueError('Missing post-war row (B20.10 pwrow: key 7 -> group 6)')
    if re.findall(r'if \(selectedData == (\d+)\)', actions) != ['0', '3', '2', '6']:
        raise ValueError('Top actions changed')
    if 'MainMenu_BuildMultiplayerPage' in restore or 'word38 = eax == 3;' not in restore:
        raise ValueError('Page restore changed')
    if 'data_E08828' in help_lines or 'ebx != 2 && ebx != 3 && ebx != 6' not in help_lines:
        raise ValueError('Remote help reachable')
    for keys in ('0u, 2u, 3u, 6u', '0u, 1u, 2u, 3u, 4u, 6u'):
        if 'for (u32 key : {' + keys + '})' not in lift:
            raise ValueError('Lifted menu keys changed')
    variants = [builders, builders.replace('{0, 2, 3, 6}', '{0, 1, 2, 3, 6}'),
                builders.replace('{0, 2, 3, 6}', '{0, 2, 6}'),
                builders.replace('return i;', 'return i == 3 ? 7 : i;')]
    program = FIXTURE
    for number, variant in enumerate(variants):
        program += f'namespace sample{number} {{\n' + variant + CHECK + '}\n'
    program += 'int main() { return sample0::check() || sample1::check() != 1 || sample2::check() != 1 || sample3::check() != 3; }'
    output = ROOT / 'out'
    output.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output) as folder:
        cpp = Path(folder) / 'menu.cpp'
        cpp.write_text(program)
        exe = Path(folder) / 'check.exe'
        if os.name == 'nt':
            sys.path.insert(0, str(ROOT / 'tools/build'))
            import toolchain
            cmd = [toolchain.tool('cl.exe'), '/nologo', '/std:c++17', str(cpp), '/Fe' + str(exe)]
            env = toolchain.env()
        else:
            cmd = ['c++', '-std=c++17', str(cpp), '-o', str(exe)]
            env = None
        subprocess.run(cmd, cwd=folder, check=True, env=env)
        subprocess.run([str(exe)], cwd=folder, check=True)
    print('Menu rows, labels, focus, stale selection and skirmish passed. Rejected extra, missing and dangling rows.')


if __name__ == '__main__':
    verify()
