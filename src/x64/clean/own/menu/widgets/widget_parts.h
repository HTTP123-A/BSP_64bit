// widget_parts.h - for the files of the single widget classes: geometry of a widget, and how properties are read from a layout file and written back.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../menu.h"

namespace menu {
// ---- what draws a widget: node -> geometry -> element 0 -> material
inline void* geometryOf(const Widget* w) { return call<void*>(exe::fn::effects::geometry, w->node, {0}); }
inline void* firstElement(const Widget* w) { return call<void*>(::game::exe::fn::effects::part, geometryOf(w), {0}); }
inline void* materialOf(const Widget* w) { return field<Ref<void>>(firstElement(w), 0x20).get(); }

inline void recompose(Widget* w) { call(exe::fn::widget::recompose, w); }
inline void refreshBounds(Widget* w) { call(exe::fn::widget::refreshBounds, w); }
inline void widgetLoaded(Widget* w) { setActive(w, false); refreshBounds(w); }

// ---- functions of the base class that a derived class calls first or last

// ---- properties: name, place of the value, value when the file says nothing
enum PropertyType : u32 { kTextProperty = 0, kWholeProperty = 1, kNumberProperty = 2, kYesNoProperty = 3, kPairProperty = 6 };
struct Property {
    u32 type, word;
    Property(PropertyType t, u32 w) : type(t), word(w) {}
    Property(float n) : type(kNumberProperty), word(game::word(n)) {}
    Property(s32 n) : type(kWholeProperty), word(static_cast<u32>(n)) {}
    template <class T> static Property at(PropertyType t, const T* place) { return {t, addressOf(place)}; }
};
inline void readProperty(void* reader, const char* name, Property place) {
    const Text text(name);
    callVirtual(reader, 4, {kTextProperty, text.characters, place.type, place.word});
}
inline void readProperty(void* reader, const char* name, Property place, Property otherwise) {
    const Text text(name);
    callVirtual(reader, 3, {kTextProperty, text.characters, place.type, place.word, otherwise.type, otherwise.word});
}
inline bool sameProperty(const Property& a, const Property& b) { return callVia<bool>(k3_00BD5680, ::game::exe::fn::taggedValue::equals, &a, {&b}); }
inline void writeProperty(void* writer, const char* name, const Property& value, const Property& otherwise) {
    if (sameProperty(value, otherwise)) return;                           // the usual value is not written
    const Text text(name);
    callVirtual(writer, 3, {kTextProperty, text.characters, value.type, value.word});
}
}  // namespace menu
