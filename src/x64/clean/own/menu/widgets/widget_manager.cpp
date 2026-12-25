// widget_manager.cpp - the manager of the widgets: making and ending it, its pages, the cameras of the layers.
#include "widget_manager.h"
#include "text_parts.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_widget_manager";

// ---- the manager itself: there is one, made at its first use
WidgetManager* construct(WidgetManager* m) {
    m->table = ::game::exe::vtable::GuiManager;
    m->cameras.construct();
    m->pages.construct();
    m->unknown24 = m->whitePicture.address = m->unknown2C.address = m->unknown30 = 0;
    m->textures.construct();
    m->unknown40 = m->unknown6C = 0;
    m->unknown48 = 0;
    m->pointer = {0.5f, 0.5f};                                            // in the middle of the screen
    return m;
}
void destroy(WidgetManager* m) {
    m->table = ::game::exe::vtable::GuiManager;
    for (const Ref<OrderedPage>* page = m->pages.first.get(); page != m->pages.last.get(); ++page) {                               // the end is read again: a page may take others away
        callVirtual(page->get(), 8);
        if (*page) deleteWidget(page->get());
    }
    m->whitePicture.set(nullptr);
    m->textures.destroy();
    m->unknown2C.set(nullptr);
    if (m->pages.first) release(m->pages.first.get());
    m->pages.construct();
    m->cameras.destroy();
    global<u32>(owners::guiManagerPlace()) = 0;
    m->table = exe::vtable::NoTable;
}

// ---- pages
void addPageInOrder(WidgetManager* m, OrderedPage* page) {                       // in front of the first page with a higher order. A page that is there already changes its place
    call(exe::fn::hud::BSP_GuiManager_RemovePagePointer, m, {page});
    Ref<OrderedPage> added;
    setRef(added, page);
    for (Ref<OrderedPage>* place = m->pages.first.get(); place != m->pages.last.get(); ++place) {
        if (page->order >= (*place)->order) continue;
        u32 inserted[2];
        call(exe::fn::other::fn_4D3B70, &m->pages, {inserted, &m->pages, place, &added});                                   // std::vector: insert
        return;
    }
    m->pages.append(added);
}
void setTextsAgain(WidgetManager* m, Widget* w) {                         // the language was changed: every text looks its key up again
    if (kindOf(w) == kText) {
        OwnedString source;
        source.assign(static_cast<TextWidget*>(w)->source);
        call(exe::fn::widget::setText, w, {exe::var::strings::dot, 1});     // another text first: the same one again would change nothing
        call(exe::fn::widget::setTextSource, w, {&source, 1});
    }
    for (const Ref<Widget>& child : w->children) setTextsAgain(m, child.get());
}
void showOnly(WidgetManager* m, const Vector<Ref<Widget>>* wanted) {      // every widget of all pages goes out of sight, only the wanted ones and what they stand in stay
    struct Node { GAP(00, AC); float visibility; };
    const auto setVisibility = [](const Widget* w, float share) { call(exe::fn::node::setVisibility, w->node, {share, 0}); };
    const s32 count = wanted->size();
    s32* before = count ? allocateArray<s32>(count) : nullptr;            // whole numbers: a half visible one is hidden
    for (s32 i = 0; i < count; ++i) before[i] = static_cast<s32>(reinterpret_cast<const Node*>((*wanted)[i]->node.get())->visibility);
    Vector<Ref<Widget>> all;
    all.construct();
    for (const Ref<OrderedPage>& page : m->pages) all.append(Ref<Widget>{page.address});
    for (s32 i = 0; i < all.size(); ++i) {                                // grows while it runs, until the last children are in it
        Widget* w = all[i].get();
        setVisibility(w, 0.0f);
        for (const Ref<Widget>& child : w->children) all.append(child);
    }
    for (s32 i = 0; i < count; ++i)
        for (const Widget* w = (*wanted)[i].get(); w; w = w->parent.get()) setVisibility(w, static_cast<float>(before[i]));
    if (all.first) release(all.first.get());
    if (before) release(before);
}

void pauseFilms(WidgetManager* m, bool on) {
    for (const Ref<OrderedPage>& page : m->pages) call(exe::fn::other::fn_AA8E40, page, {on});      // every film below the page
}

// ---- cameras: layers that ask for the same settings share one. The tree holds them in the order they draw
bool sameSettings(const CameraSettings& a, const CameraSettings& b) {     // the order is not looked at
    return a.kind == b.kind && a.nearest == b.nearest && a.farthest == b.farthest && a.unknown0C == b.unknown0C && a.drawnAt == b.drawnAt;
}
LayerCamera* findCamera(WidgetManager* m, const CameraSettings* wanted) {
    for (const CameraEntry& entry : m->cameras) if (sameSettings(entry.camera->settings, *wanted)) return entry.camera.get();
    return nullptr;
}
LayerCamera* makeCamera(WidgetManager* m, SceneNode* camera, void* scene, const CameraSettings* settings) {
    auto* made = static_cast<LayerCamera*>(allocate(sizeof(LayerCamera)));
    made->settings = *settings;
    setRef(made->camera, camera);
    setRef(made->scene, scene);
    made->layers = 0;
    CameraEntry entry{settings->drawnAt, {}};
    setRef(entry.camera, made);
    m->cameras.insertEqual(entry, DrawnEarlier());
    return made;
}
void removeCamera(WidgetManager* m, const LayerCamera* camera) {
    for (auto* node = m->cameras.first(); node != m->cameras.endNode(); node = m->cameras.next(node)) {
        if (node->value.camera.get() != camera) continue;
        if (camera) release(node->value.camera.get());
        node->value.camera.address = 0;
        m->cameras.erase(node);
        return;
    }
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::menu::GuiManager_Construct, construct),
    MENU_ROW(exe::fn::menu::GuiManager_Destroy_Provisional, destroy),
    MENU_ROW(exe::fn::hud::BSP_GuiManager_RegisterPageByPriority, addPageInOrder),
    MENU_ROW(::game::exe::fn::guiManager::refreshWidgetLocale, setTextsAgain),
    MENU_ROW(exe::fn::menu::GuiManager_ShowOnlyWidgets, showOnly),
    MENU_ROW(exe::fn::menu::fn_AA33A0, pauseFilms),
    MENU_ROW(exe::fn::camera::BSP_GuiManager_FindCameraStore, findCamera),
    MENU_ROW(exe::fn::camera::BSP_GuiManager_CreateCameraStore, makeCamera),
    MENU_ROW(::game::exe::fn::guiManager::removeCameraStore, removeCamera),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_00AA52A0 = game::entryOf<x32::CC_THISCALL, &::menu::addPageInOrder>(); extern "C" void k3_00AA52A0(x32::Cpu& c) { k3a_00AA52A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA40A0 = game::entryOf<x32::CC_THISCALL, &::menu::setTextsAgain>(); extern "C" void k3_00AA40A0(x32::Cpu& c) { k3a_00AA40A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA33A0 = game::entryOf<x32::CC_THISCALL, &::menu::pauseFilms>(); extern "C" void k3_00AA33A0(x32::Cpu& c) { k3a_00AA33A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA3280 = game::entryOf<x32::CC_THISCALL, &::menu::findCamera>(); extern "C" void k3_00AA3280(x32::Cpu& c) { k3a_00AA3280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA5070 = game::entryOf<x32::CC_THISCALL, &::menu::makeCamera>(); extern "C" void k3_00AA5070(x32::Cpu& c) { k3a_00AA5070(c); }   // K3 direct target
