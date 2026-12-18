// delayed_textures.h - the list of delayed textures
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::widget_icon_text {

// ==== the list of delayed textures

// base part of the destructor of DelayedLoads
inline void __fastcall destructDelayedLoadsBase(DelayedLoads* self, int /*edx*/) {
    delayedLoadsInstance() = nullptr;
    self->vtable = game::kSingletonBaseVtable;
}

inline void __fastcall destroyDelayedLoadArray(DelayedLoadArray* self, int /*edx*/) {
    resizeDelayedLoads(self, 0);
    freeArray(self->data);
}

inline void __fastcall destroyDelayedLoads(DelayedLoads* self, int /*edx*/) {
    resizeDelayedLoads(&self->entries, 0);
    freeArray(self->entries.data);
    delayedLoadsInstance() = nullptr;
    self->vtable = game::kSingletonBaseVtable;
}

// made at the first call, under the lock of the singleton manager
inline DelayedLoads* __cdecl delayedLoadsSingleton() {
    return singleton(delayedLoadsInstance(), [] {
        auto* const made = static_cast<DelayedLoads*>(allocate(sizeof(DelayedLoads)));
        if (made != nullptr) {
            made->vtable = game::kDelayedLoadsVtable;
            made->entries = {nullptr, 0, 0};
        }
        delayedLoadsInstance() = made;
        game::singletonLifetimeRegister(singletonManager(), made);
    });
}

// asks for a texture file and notes the icon that waits for it, once only.
// The name comes by value (length, text) and is freed here.
inline void __fastcall requestDelayedLoad(DelayedLoads* self, int /*edx*/, uint32_t nameLength, char* nameText, uint32_t owner) {
    NativeString name;
    name.length = nameLength;
    name.text = nameText;
    for (int32_t i = 0; i < self->entries.size; ++i) {
        const DelayedLoad& entry = self->entries.data[i];
        if (entry.textureName.length != name.length) continue;
        if (name.length != 0 && game::stricmp(static_cast<char*>(entry.textureName.text), nameText) != 0) continue;
        if (self->entries.data[i].owner == owner) {                                                                     // already waiting
            freeString(name);
            return;
        }
    }
    const void* const factory = game::fileStoreFactoryGetSingleton<const void*>();
    const void* const store = game::fileStoreFactoryGetOrCreate<const void*>(factory);
    if (game::fileStoreRequestFile(store, &name, game::kGuiIconDelayedLoadsOnFileLoaded) != 0) {
        DelayedLoad entry;
        copyConstruct(&entry.textureName, &name);
        entry.owner = owner;
        game::guiNamedValueArrayPushBack(&self->entries, &entry);
        freeString(entry.textureName);
    }
    freeString(name);
}

}  // namespace gui::widget_icon_text
