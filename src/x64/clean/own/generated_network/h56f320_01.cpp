// by hand: fix_network, 15.12.2026; the judge: weak
#include "h56f320_calls.h"

namespace game::h56f320 {
namespace {
float heightOf(const Ref<void>& widget) {
    Vec3 place{};
    return exe::GuiWidget_GetResolvedPosition(widget, &place)->y;
}

// asks the texture cache for "gui/radarshots/<mission><suffix>"
void loadRadarShot(MultiSessionBrowserScreen* self, const String& mission, std::string_view suffix) {
    const OwnedString ending{suffix};
    OwnedString name, start, path;
    const String* text = exe::NativeString_Substring(&mission, &name, 0, 20);
    text = exe::NativeString_ConstructPrefixedHeader(&start, kText_gui_radarshots, text);
    text = exe::NativeString_Concat(text, &path, &ending);
    const float area[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    callVirtual(self->textures.get(), 41, {text, area, 0, 0});
}

// 56F320
void MultiSessionBrowserScreen_Register(MultiSessionBrowserScreen* self) {
    exe::FrontEndScreen_Register(self);
    self->field_50 = 0;
    callVirtual(self, 5 /* Empty14 */);
    for (Mission* mission = g_E198AC->missions->begin.get(); mission != g_E198AC->missions->end.get(); ++mission) {
        OwnedString name;
        {
            const OwnedString slash{"/"};
            exe::NativeString_Substring(&mission->scene, &name, exe::NativeString_ReverseFindHeader(&mission->scene, &slash, 0x7fffffff) + 1, 0x7fffffff);
        }
        const u32 extension = name.characters ? exe::strstr(name.characters, kText_scn) : 0;
        {
            OwnedString plain;
            name.assign(*exe::NativeString_Substring(&name, &plain, 0, extension ? extension - name.characters.address : -1));
        }
        for (const char* suffix : {"_C.tga", "_D.tga", "_E.tga", "_ICH.tga", "_ICL.tga", "_ICM.tga", "_ICS.tga", "_S.tga"}) loadRadarShot(self, name, suffix);
    }
    exe::GuiText_SetLocalisedCString(self->guiText_4C, kText_globals_no_server_found, 1);
    callVirtual(self->guiText_4C.get(), 13 /* SetVisible */, {0});
    Vec3 place{};
    self->listPosition = *exe::GuiWidget_GetResolvedPosition(self->firstRow, &place);
    const float secondRow = heightOf(self->secondRow);
    self->rowHeight = secondRow - heightOf(self->firstRow);
    const float secondFilter = heightOf(self->secondFilter);
    self->filterHeight = secondFilter - heightOf(self->firstFilter);
    exe::MultiSessionBrowserScreen_BuildFilterRows(self);
    exe::MultiSessionBrowserScreen_BuildCreateOptions(self);
    callVirtual(self->firstFilter.get(), 13 /* SetVisible */, {0});
    callVirtual(self->secondFilter.get(), 13 /* SetVisible */, {0});
    g_E086C0 = -1;
    self->field_244 = g_E188A8->field_670;
    self->field_248 = g_E188A8->field_674;
    self->field_24C = g_E188A8->field_678;
    s32 count = 0;
    for (Choice* choice = g_E188A8->choices->next.get(); choice != g_E188A8->choices.get(); choice = choice->next.get()) {
        if (count == sizeof self->wanted) break;
        self->wanted[count] = choice->value;
        self->shown[count++] = choice->value;
    }
    self->field_250 = 0;
    self->field_254 = 0;
    self->field_258 = 0;
    self->field_F0 = 0;
    self->field_F1 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::MultiSessionBrowserScreen_Register), "auto_network", "MultiSessionBrowserScreen_Register", GAME_MEMBER(MultiSessionBrowserScreen_Register)},
};
const bool installed = install(rows);
}  // namespace
}
