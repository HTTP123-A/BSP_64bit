// library_views.h - views of the tactical library, start of the unit library and of the rewards
#pragma once
#include "../gui_common.h"
#include "edge_counter.h"

namespace gui::hud_panels {

// ================================================================ tactical library: from list to model view and back
struct LibraryView {
    uint8_t unknown000[0x90];
    int32_t view, page;              // +90
    uint8_t unknown098[0x39C];
    uint8_t iterator[0x7C];          // +434
    uint32_t chosen;                 // +4B0
};
static_assert(offsetof(LibraryView, iterator) == 0x434 && offsetof(LibraryView, chosen) == 0x4B0);

inline void __fastcall switchLibraryView(LibraryView* self) {
    game::tacticalLibraryScreenToggleView(self);
    const int32_t view = self->view;
    if (view != 0 && view != 1) return;
    const auto chooseCurrent = [self] { self->chosen = *game::iteratorValue(static_cast<uint8_t*>(self->iterator)); };
    if (self->page == 5) {
        chooseCurrent();
        game::tacticalLibraryScreenShowOrderOfBattlePage(self);
    } else if (self->page == 6) {
        chooseCurrent();
        game::tacticalLibraryScreenShowUnlocksPage(self);
    } else if (self->page == 2) {
        const auto show = [](const NativeString* back, const NativeString* scroll, const NativeString* navigate, const NativeString* other, const NativeString* none) {
            showCommands({kNoKey, none, 0}, {kKeyY, other, 1}, {kKeyNavigate, navigate, 1}, {kKeyScroll, scroll, 1}, {kKeyBack, back, 2});
        };
        if (view == 1) {
            const CalledString back("globals.back"), scroll("globals.scroll_menu"), navigate("globals.navigate"), other("globals.2dview"), none("");
            show(&back, &scroll, &navigate, &other, &none);
        } else {
            const CalledString back("globals.back"), scroll("globals.scroll_menu"), navigate("globals.navigate"), other("globals.3dview"), none("");
            show(&back, &scroll, &navigate, &other, &none);
        }
    }
    if (view == 1) game::tacticalLibraryPreviewLoadVehicleModel(self);
}

// ================================================================ unit library and rewards: start
struct UnitLibraryScreen {
    uint32_t vtable, unknown04;
    uint32_t sceneVtable;            // +08: the 3D scene is a base class
    Ptr32<void> scene, camera;       // +0C
    uint8_t unknown14[0x58];
    Ptr32<GuiWidget> page;           // +6C
    uint8_t unknown70[0x74];
    uint32_t valueE4, unknownE8;
    uint32_t valuesEC[6];
    uint8_t flag104;
    uint8_t unknown105[3];
    uint32_t value108, value10C;
    uint8_t unknown110[0x20];
    uint32_t tablesAreLoaded;        // +130
};
static_assert(offsetof(UnitLibraryScreen, page) == 0x6C && offsetof(UnitLibraryScreen, valueE4) == 0xE4 && offsetof(UnitLibraryScreen, tablesAreLoaded) == 0x130);

// page, light of the show room, tables of the classes
inline void __fastcall registerUnitLibrary(UnitLibraryScreen* self) {
    registerScreen(self);
    loadPage(&self->page, "UnitLibGui");
    for (uint32_t& value : self->valuesEC) value = 0;
    self->flag104 = 0;
    self->valueE4 = 1;
    game::simple3dSceneInit(&self->sceneVtable);
    game::cameraSetRenderModeAndMask(static_cast<void*>(self->camera), 0);
    game::cameraSetClearFlags(static_cast<void*>(self->camera), 7);
    const SceneLights* const lights = lightsOf(self->scene);
    SunLight* const sun = firstLight(lights);
    const float length = static_cast<float>(squareRoot(5.0));                                               // of (1, 2, 0)
    const float part = length > 0.0f ? 1.0f / length : 0.0f;
    sun->direction = {part, part + part, 0.0f};
    const Colour sunColour = {0.6f, 0.6f, 0.6f, 1.0f};
    game::lightSetBaseDiffuse(sun, &sunColour);
    const Colour ambient = {0.2f, 0.2f, 0.2f, 1.0f};
    game::ambientLightSetAmbient(lightsOf(self->scene)->ambient, &ambient);

    vcall<void, 4>(static_cast<void*>(global<Ptr32<void>>(game::kWaterRenderer)), static_cast<uint32_t>(global<uint8_t>(game::kWaterQuality)));
    game::renderResourcesInitializeMembersPartialEntry(sceneRenderer(), static_cast<uint32_t>(global<uint8_t>(game::kSceneOption1)),
        static_cast<uint32_t>(global<uint8_t>(game::kSceneOption2)), global<uint32_t>(game::kAntiAliasing));
    const float blur[8] = {0.0f, 0.0f, 100.0f, 600.0f, 100.0f, 0.0f, 0.0f, 0.0f};
    game::sceneRendererSetMotionBlurParams(sceneRenderer(), static_cast<const float*>(blur));
    const HdrParameters hdr = {{0.6f, 4.0f, 0.5f, 0.04f, 0.0f, 0.5f, 3.0f, 3.0f, 10.0f}, 0, {}, 1.0f};
    game::sceneRendererSetHdrParams(sceneRenderer(), &hdr);
    Counted* const shadow = game::directionalLightCreateShadowOwner<Counted*>(sun, 0);
    game::directionalLightSetShadowOwner(sun, shadow);
    dropReference(shadow);

    self->value108 = 0;
    self->value10C = 0;
    runScript("SCRIPTS/datatables/autoload/VehicleClasses.lua");
    runScript("SCRIPTS/datatables/autoload/DeviceClasses.lua");
    self->tablesAreLoaded = 1;
}

struct TextVector { uint32_t proxy; Ptr32<NativeString> first, last, capacity; };          // std::vector<NativeString>

// page and the titles of its six sub pages
struct RewardsPages {
    uint8_t unknown00[0x20];
    Ptr32<GuiWidget> page;           // +20
    uint8_t unknown24[0x18];
    uint8_t flag3C;
};
static_assert(offsetof(RewardsPages, page) == 0x20 && offsetof(RewardsPages, flag3C) == 0x3C);
inline void __fastcall registerRewards(RewardsPages* self) {
    registerScreen(self);
    loadPage(&self->page, "FE_scoring");
    vcall<void, 0x14>(self);
    TextVector* const titles = ptr<TextVector>(game::kTitles);
    uint32_t next[2];
    NativeString *const last = titles->last, *const first = titles->first;
    game::checkedNativeStringVectorEraseRange(titles, static_cast<uint32_t*>(next), titles, first, titles, last);
    const char* const pages[] = {"FE.scoring_single_page1", "FE.scoring_multi_page1", "FE.scoring_objectives", "FE.scoring_detailed_score", "FE.scoring_rank", "FE.scoring_awards"};
    for (const char* const title : pages) {
        const TempString text(title);
        game::checkedNativeStringVectorAppend(titles, static_cast<const NativeString*>(&text));
    }
    self->flag3C = 0;
}

}  // namespace gui::hud_panels
