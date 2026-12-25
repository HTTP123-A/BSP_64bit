// widget_manager.h - the manager of the widgets: the pages in the order they are drawn, and the cameras that layers share.
#pragma once
#include "widget_parts.h"

namespace menu {
struct CameraSettings {                                                   // what a layer asks of its camera
    s32 kind;                                                             // ?
    float nearest, farthest;
    float unknown0C;                                                      // ? 1 in a new layer
    s32 order;                                                            // ? place of the layer among the pages
    float drawnAt;                                                        // cameras with a lower number draw first
};
struct LayerCamera {
    CameraSettings settings;
    Ref<SceneNode> camera;
    Ref<void> scene;
    s32 layers;                                                           // that use it
};
AT_OFFSET(LayerCamera, camera, 0x18); static_assert(sizeof(LayerCamera) == 0x24);
struct CameraEntry { float drawnAt; Ref<LayerCamera> camera; };
struct DrawnEarlier { bool operator()(const CameraEntry& a, const CameraEntry& b) const { return a.drawnAt < b.drawnAt; } };

struct OrderedPage : Widget { GAP(EC, FC); s32 order; };                         // a layer that stands by itself; one with a higher order is drawn later
AT_OFFSET(OrderedPage, order, 0xFC);

struct TextureName { String name; u32 unknown8; };
}  // namespace menu
template <> struct game::Element<menu::TextureName> { static void end(menu::TextureName& item) { item.name.destroy(); } };
namespace menu {
struct WidgetManager {
    u32 table, unknown04;
    Tree<CameraEntry> cameras;
    Vector<Ref<OrderedPage>> pages;
    u32 unknown24;                                                        // ?
    Counted<CountedObject> whitePicture, unknown2C;                       // white: a surface without a picture of its own
    u32 unknown30;                                                        // ?
    List<TextureName> textures;
    u32 unknown40, unknown44;                                             // ?
    u8 unknown48, gap49[3];                                               // ?
    GAP(4C, 5C);
    Vec2 pointer;                                                         // place of the mouse
    GAP(64, 6C);
    u32 unknown6C;                                                        // ?
};
AT_OFFSET(WidgetManager, pages, 0x14); AT_OFFSET(WidgetManager, whitePicture, 0x28); AT_OFFSET(WidgetManager, textures, 0x34);
AT_OFFSET(WidgetManager, pointer, 0x5C); static_assert(sizeof(WidgetManager) == 0x70);
}  // namespace menu
