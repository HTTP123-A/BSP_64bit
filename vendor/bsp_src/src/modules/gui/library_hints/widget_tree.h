// widget_tree.h - widget tree
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::library_hints {

// ---------------------------------------------------------------- widget tree
// the child called <name>_Icon
inline void __stdcall findIconChild(const GuiWidget* widget, const char* name, Ptr32<GuiWidget>* found) {
    const TempString suffix("_Icon");
    const ConstructedString base(name);
    const JoinedString full(&base, &suffix);
    *found = findChild(widget, full.result);
}

// "root. ... .parent.widget" into the raw memory `out`
inline NativeString* __fastcall buildPath(NativeString* out, const GuiWidget* widget) {
    TempString path;
    for (; widget != nullptr; widget = widget->parent) {
        const TempString separator(".");
        const NativeString* const name = vcall<const NativeString*, 0x28>(widget);
        const JoinedString part(&separator, name);
        const JoinedString longer(part.result, &path);
        if (longer.result != &path) assignString(&path, longer.result);
    }
    game::nativeStringSubstring<void*>(&path, out, 1, 0x7FFFFFFF);   // Substring: without the first separator
    return out;
}

struct WidgetVectorIterator {
    Ptr32<WidgetVector> vector;
    Ptr32<Ptr32<GuiWidget>> at;
};

// inlined vector::push_back
inline void append(WidgetVector* list, const Ptr32<GuiWidget>* widget) {
    Ptr32<GuiWidget>* const first = list->first;
    Ptr32<GuiWidget>* const capacityEnd = list->capacityEnd;
    if (first != nullptr && list->size() < static_cast<uint32_t>(capacityEnd - first)) {
        Ptr32<GuiWidget>* const last = list->last;
        *last = *widget;
        list->last = last + 1;
    } else {
        WidgetVectorIterator inserted;
        game::hintWidgetsInsert(list, &inserted, list, list->last, widget);   // insert at the end
    }
}
inline uint32_t countOf(const WidgetVector* list) { return game::countInRange(list); }

// the widget and everything below it, level by level, into `list` (which should come empty)
inline void __fastcall collectDescendants(GuiWidget* root, WidgetVector* list) {
    Ptr32<GuiWidget> first = root;
    game::creditsScreenPushWidget(list, &first);
    for (uint32_t i = 0; i < countOf(list); ++i) {
        GuiWidget* const widget = list->first[i];
        for (WidgetListNode* node = widget->children.head->next; node != widget->children.head; node = node->next) append(list, &node->widget);
    }
}

// ---------------------------------------------------------------- font registry

// the one font registry, made at the first call under the singleton lock
inline void* __cdecl getFontRegistry() {
    Ptr32<void>& registry = global<Ptr32<void>>(game::kRegistry);
    return singleton(registry, [&registry] {
        void* const memory = allocate(0x10);
        registry = memory != nullptr ? game::fontRegistryConstruct(memory) : nullptr;
        game::singletonLifetimeRegister(singletonManager(), registry);       // destroyed at the end of the program
    });
}

}  // namespace gui::library_hints
