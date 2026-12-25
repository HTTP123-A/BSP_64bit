#ifdef X64_PORT
#include "own/camera_input/lens.h"
#endif
// manager.h - the GUI manager: pages, mouse pointer, hit test
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::gui_manager_widget {

// ================================================================ the manager

// mouse pointer on / off; off hides the cursor
inline void __fastcall setPointerEnabled(GuiManager* self, int /*edx*/, uint8_t enabled) {
    self->pointerEnabled = enabled;
    if (!enabled) setVisible(self->cursor, 0);
}

// puts the two parked widgets out of the screen and hides them
inline void __fastcall hideParkedWidgets(GuiManager* self, int /*edx*/) {
    const Vec3 outside = {-1.0f, -1.0f, 0.0f};
    if (self->parked74 != nullptr) {
        setResolved(self->parked74, &outside);
        setVisible(self->parked74, 0);
    }
    if (self->parked78 != nullptr) {
        setResolved(self->parked78, &outside);
        setVisible(self->parked78, 0);
    }
}

// a new icon, a copy of `original` when there is one
inline void* __fastcall createIcon(const void* original, int /*edx*/) {
    void* const memory = game::guiIconAllocatePoolBlock(ptr<void>(0x138));   // size in ecx
    if (memory == nullptr) return nullptr;
    return original ? game::guiIconCopyConstruct(memory, original) : game::guiStatefulImageConstruct(memory);
}

// size of the GUI area relative to 4:3 and to the real screen shape
inline Vec2* __fastcall aspectExtent(Vec2* out, int /*edx*/) {
    const Display* const screen = display();
    const float shape = screen->wideScreen ? 1.7777778f : 1.3333334f;
    out->x = shape / 1.3333334f;
    out->y = shape / screen->aspect;
    return out;
}

// std::push_heap step for widgets sorted by name (the game has it twice): moves the hole up while the parent's name
// comes before the new widget's, then puts the widget there
inline void __fastcall pushHeapByName(PageSlot* heap, int32_t hole, int32_t top, GuiWidget* added, uint32_t /*predicate*/) {
    while (top < hole) {
        const int32_t parent = (hole - 1) / 2;
        const NativeString* const addedName = widgetName(added);
        const NativeString* const parentName = widgetName(heap[parent]);
        const bool before = addedName->length != 0 && (parentName->length == 0 || compareNoCase(parentName->text, addedName->text) < 0);
        if (!before) break;
        heap[hole] = heap[parent];
        hole = parent;
    }
    heap[hole] = added;
}

inline int32_t pointerPicture = 0;                                       // 1: the pointer is over a widget that takes it
// finds the widget under the pointer in the visible pages; with the mouse button (device slot
// 28h: pressed, a guess) the found widget's slot 68h is called
inline void __fastcall hitTestPointer(GuiManager* self, int /*edx*/) {
    HitTest& hit = hitTest();
    hit.pointer = self->pointer;
    hit.widget = nullptr;
    hit.depth = 1e10f;
    for (PageSlot* page = self->pages.first; page != self->pages.last; ++page) {
        if (!isVisible(*page)) continue;
        if (self->onlyPage != nullptr && *page != self->onlyPage) continue;
        const Vec3 origin = {0.0f, 0.0f, 0.0f};
        game::guiWidgetHitTestRecursive(*page, &origin);
    }
    pointerPicture = hit.widget != nullptr && !hit.widget->flag84 ? 1 : 0;   // memreview: asked before the click, which may delete the widget (a row of the options)
    if (pointerPicture == 0) return;
    const PointerDevice* const device = mouse();
    if (device != nullptr && vcall<bool, 0x28>(device)) vcall<void, 0x68>(hit.widget, 0);   // the game does not test the device (no mouse = crash)
}

inline GuiWidget* __fastcall findPageByName(GuiManager* self, int /*edx*/, const NativeString* name) {
    for (PageSlot* page = self->pages.first; page != self->pages.last; ++page)
        if (sameName(vcall<const NativeString*, 0x7C>(*page), name)) return *page;
    return nullptr;
}

// an unknown page is left alone
inline void __fastcall destroyPage(GuiManager* self, int /*edx*/, GuiWidget* page) {
    Vector<PageSlot>& pages = self->pages;
    for (PageSlot* slot = pages.first; slot != pages.last; ++slot) {
        if (*slot != page) continue;
        const int32_t bytesBehind = static_cast<int32_t>(addressOf(pages.last) - addressOf(slot + 1));
        if (bytesBehind > 0) game::memmoveS(slot, bytesBehind, slot + 1, bytesBehind);
        pages.last = static_cast<PageSlot*>(pages.last) - 1;
        releaseNodes(page);
        deleteWidget(page);
        return;
    }
}

inline GuiLayer* __fastcall constructLayer(GuiLayer* self, int /*edx*/) {
    game::uiContextConstruct(self, 1);
    self->widget.vtable = game::kGuiLayerVtable;
    self->value100 = self->value104 = self->value108 = 0;
    self->nearPlane = 0.1f;
    self->farPlane = 1000.0f;
    self->value114 = 1.0f;
    self->value118 = 0;
    self->value11C = 0.0f;
    return self;
}

// a new page, a copy of `original` when there is one
inline void* __fastcall createLayer(const void* original, int /*edx*/) {
    void* const memory = game::guiLayerAllocateInstance(ptr<void>(0x124));   // size in ecx
    if (memory == nullptr) return nullptr;
    return original ? game::guiLayerCopyConstruct(memory, original) : game::guiLayerConstruct(memory);
}

// mouse movement since the last frame -> pointer position inside the screen, cursor widget there,
// search for the widget under it; the cursor's slot 88h gets picture 1 over a widget, else 0
inline void __fastcall updatePointer(GuiManager* self, int /*edx*/) {
    const PointerDevice* const device = mouse();
    if (device == nullptr) return;

    Vec2& last = global<Vec2>(game::kLastPointerX);                                 // mouse position one frame before
    uint8_t& lastKnown = global<uint8_t>(game::kLastKnownInput);                       // bit 0: the game's "static is initialised"
    const auto remember = [&] {
        const float x = static_cast<float>(mouseX(device));
        const float y = static_cast<float>(mouseY(device));
        last = {x, y};
    };
    if (!(lastKnown & 1)) {
        lastKnown |= 1;
        remember();
    }
    const float movedX = static_cast<float>(static_cast<double>(mouseX(device)) - last.x);
    const float movedY = static_cast<float>(static_cast<double>(mouseY(device)) - last.y);
    remember();
    if (!self->pointerEnabled) return;

    constexpr float guiUnitsPerCount = 0.0010416667f;                     // 1 / 960
    self->pointerStep = {movedX * guiUnitsPerCount * 2.0f, movedY * guiUnitsPerCount * 2.0f};
    self->pointer.x += self->pointerStep.x;
    self->pointer.y += self->pointerStep.y;
    if (!isVisible(self->cursor) && game::vector2fLength(&self->pointerStep) > 0.01f) setVisible(self->cursor, 1);

    const bool wide = display()->wideScreen != 0;                         // 16:9 shows more at both sides
    const float lowest = wide ? -0.15666667f : 0.01f, highest = wide ? 1.1566666f : 0.99f;
    self->pointer.x = game::floatClampByPointer(&self->pointer.x, &lowest, &highest);
    const float y = self->pointer.y;
    const float insideY = y < 0.01f ? 0.01f : y > 0.99f ? 0.99f : y;
    self->pointer.y = insideY;
    game::guiWidgetSetLocalXYAndBounds(self->cursor, self->pointer.x, insideY);

    game::guiManagerHitTestPointer(self);
    vcall<void, 0x88>(self->cursor, pointerPicture, 0, 1.0f);
}

// looks straight at the GUI plane, moved by half a pixel, and hands the camera with a named pass
// to the render queue. No ecx; `scene` = what is drawn (a guess)
inline void __stdcall submitLayerPass(uint32_t scene, void* camera) {
    struct { int32_t width, height; } screen;
    vcall<void, 0x80>(global<Ptr32<void>>(game::kRenderDevice), &screen);
    const float x = static_cast<float>(0.5 / screen.width) + 0.5f;
    const float y = static_cast<float>(0.5 / screen.height) + 0.375f;
    const Vec3 target = {x, y, 0.0f}, eye = {x, y, -10000.0f};
    Matrix4 view;
    const Matrix4* const built = game::matrixBuildLookAt<const Matrix4*>(&view, &eye, &target, 0.0f, 1.0f, 0.0f);
    game::cameraSetViewMatrix(camera, built);
#ifdef X64_PORT
    game::cameraSetGuiOrthoProjection(camera, -0.5f, 0.5f, 0.375f, -0.375f, optics::initialNear, optics::displayFar);   // left, right, top, bottom, near, far
#else
    game::cameraSetGuiOrthoProjection(camera, -0.5f, 0.5f, 0.375f, -0.375f, 1.0f, 20000.0f);   // left, right, top, bottom, near, far
#endif
    NativeString passName;                                                // given away by value: the queue frees it
    makeString(&passName, "X");
    const void* const device = global<Ptr32<void>>(game::kDevice);
    void* const queue = game::renderCommandQueueGetSingleton();
    const uint32_t output = game::deviceOutput(device);
    game::renderCommandQueueSubmitScene(queue, scene, camera, output, passName.length, static_cast<char*>(passName.text));
}

// updates only the given pages (a vector by value: 4 words, freed here); the first one alone gets
// the pointer
inline void __fastcall updatePageList(GuiManager* self, int /*edx*/, uint32_t /*proxy*/, PageSlot* first, PageSlot* last, uint32_t /*capacityEnd*/, float seconds) {
    if (first > last) last = first;                                                  // guard: an empty list updates no page and nobody gets the pointer; the exe ends the game (_invalid_parameter)
    self->onlyPage = first != last ? static_cast<GuiWidget*>(*first) : nullptr;
    game::guiManagerUpdatePointer(self);
    for (PageSlot* page = first; page != last; ++page)
        if (isVisible(*page)) updateWidget(*page, seconds);
    self->onlyPage = nullptr;
    freeMemory(first);
}

// copy of a named widget entry into raw memory of a container
inline void __fastcall constructNamedEntry(void* place, const void* from) {
    if (place != nullptr) game::guiNamedWidgetEntryCopyConstruct(place, from);
}

// works on a copy of the list
inline void __fastcall relayoutPages(GuiManager* self, int /*edx*/) {
    Vector<PageSlot> pages;
    copyPages(&pages, &self->pages);
    PageSlot* const first = pages.first;
    PageSlot* const last = pages.last;
    for (PageSlot* page = first; page != last; ++page) game::guiWidgetApplyWideScreenLayout(*page);
    if (first != nullptr) freeMemory(first);
}

// once per frame: pointer (unless told not to), then every page that is visible or still animated.
// Works on a copy of the list, because a page may open or close others
inline void __fastcall updatePages(GuiManager* self, int /*edx*/, float seconds, uint8_t withoutPointer) {
    self->withoutPointer = withoutPointer;
    if (!withoutPointer) game::guiManagerUpdatePointer(self);
    game::guiManagerResetScreens(self);
    Vector<PageSlot> pages;
    copyPages(&pages, &self->pages);
    PageSlot* const first = pages.first;
    PageSlot* const last = pages.last;
    for (PageSlot* page = first; page != last; ++page)
        if (isVisible(*page) || game::guiScreenHasLiveEntries(*page)) updateWidget(*page, seconds);
    self->withoutPointer = 0;
    if (first != nullptr) freeMemory(first);
}

// the page of this name; made from the scene "<name>.mmod" (an empty group without that file) and the
// page's script when it is not loaded yet. `addReference` counts up a page that was there already
inline GuiWidget* __fastcall loadPage(GuiManager* self, int /*edx*/, const NativeString* name, uint32_t priority, uint8_t addReference) {
    if (GuiWidget* const loaded = game::guiManagerFindPageByName(self, name)) {
        if (addReference) callImport<int32_t>(game::kImportInterlockedIncrement, &loaded->value04);
        return loaded;
    }
    NativeString extension, file;
    makeString(&extension, ".mmod");
    concat(name, &file, &extension);
    releaseString(extension);

    void* scene = nullptr;
    if (game::vfsResolveExistingName(global<Ptr32<void>>(game::kFileSystem), &file)) {
        void* const resources = game::resourceManagerGetSingleton();
        if (void* const model = game::nativeResourceManagerLoadDefaultFactory(resources, &file)) {
            void* const loaded = vcall<void*, 0x08>(model, 0, 1.0f);
            self->loadedScene = loaded;
            scene = static_cast<const Ptr32<void>*>(loaded)[3];                       // its first node
        }
    } else if (void* const memory = game::groupPoolAllocateStaticRawSlot(ptr<void>(0x188))) {   // size in ecx
        scene = game::groupConstruct(memory, name);
    }
    void* const memory = game::guiLayerAllocateInstance(ptr<void>(0x124));
    GuiWidget* const page = memory ? game::guiLayerConstructFromScript(memory, name, scene, priority) : nullptr;
    game::guiManagerRegisterPageByPriority(self, page);
    releaseString(file);
    return page;
}

// "key1|key2|key3": resolves every part, the last one too, into the same `out`
inline void __fastcall resolveKeyList(void* self, int /*edx*/, void* out, const NativeString* keys) {
    if (keys->length == 0) return;
    const auto resolve = [&](uint32_t from, uint32_t count) {
        NativeString key;
        const NativeString* const part = game::nativeStringSubstring<const NativeString*>(keys, &key, from, count);
        game::localizationResolveKey(self, out, part);
        releaseString(key);
    };
    uint32_t from = 0;
    for (;;) {                                                            // `keys` is read again after every part, as the game does
        const char* const text = keys->text;
        if (text == nullptr || from >= keys->length) break;
        uint32_t bar = from;
        while (text[bar] != '\0' && text[bar] != '|') ++bar;
        if (bar == keys->length) break;
        resolve(from, bar - from);
        from = bar + 1;
    }
    resolve(from, 0x7FFFFFFF);
}

}  // namespace gui::gui_manager_widget
