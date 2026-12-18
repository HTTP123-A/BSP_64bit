// model.h - models: their memory pool, making, copying and giving them back, their mesh and bounds.
#pragma once
#include "slot_pool.h"

namespace anim::model {

using ModelChunk = SlotChunk<Model>;
using ModelPool = SlotPool<Model>;
static_assert(sizeof(ModelChunk) == 0x3144 && offsetof(ModelPool, chunks) == 0x28 && offsetof(ModelPool, freeChunk) == 0x34);
inline ModelPool* modelPool() { return ptr<ModelPool>(game::kModelPool); }

inline Model* __fastcall allocateSlot(ModelPool* self) {
    return takeSlot(self, [](void* memory, uint32_t number) { return game::nativeModelPoolInitializeSlab(memory, number); });
}

inline void __fastcall returnSlot(ModelPool* self, int /*edx*/, Model* slot) { giveSlotBack(self, slot); }

// a node without a mesh, drawn at every distance
inline Model* __fastcall construct(Model* self, int /*edx*/, const NativeString* name) {
    game::nodeConstruct<uint32_t>(self, name);   // the node
    self->vtable = game::kModelVtable;
    self->value174 = 0;
    self->visibleFrom = -1.0e10f;
    self->visibleTo = 1.0e10f;
    self->mesh = nullptr;
    self->boxLow = {-0.0f, -0.0f, -0.0f};
    self->boxHigh = {0.0f, 0.0f, 0.0f};
    self->localSphere = {};
    return self;
}

// drops the object at +174h and the mesh, then the node
inline void __fastcall destroy(Model* self) {
    self->vtable = game::kModelVtable;
    if (void* const other = ptr<void>(self->value174)) {
        release(other);
        self->value174 = 0;
    }
    if (Mesh* const mesh = self->mesh) {
        release(mesh);
        self->mesh = nullptr;
    }
    game::nodeDestroy(self);
}

inline Model* __fastcall deletingDestructor(Model* self, int /*edx*/, uint32_t flags) {
    game::modelDestroy(self);
    if (flags & 1) game::modelPoolReturnSlot(modelPool(), self);
    return self;
}

// gives the model a mesh (one reference) and the distances it is drawn at, -1 = leave them
inline void __fastcall setMesh(Model* self, int /*edx*/, uint32_t /*value, not read*/, Mesh* mesh, float visibleFrom, float visibleTo) {
    Mesh* const old = self->mesh;
    if (old != mesh) {
        self->mesh = mesh;
        if (mesh) addReference(mesh);
        if (old) release(old);
    }
    if (visibleFrom != -1.0f) self->visibleFrom = visibleFrom;
    if (visibleTo != -1.0f) self->visibleTo = visibleTo;
}

inline uint32_t __fastcall hasMesh(const Model* self) { return self->mesh != nullptr ? 1 : 0; }

// a new sphere; the one in the world is no longer valid
inline void __fastcall setLocalSphere(Model* self, int /*edx*/, const Sphere* sphere) {
    self->localSphere.centre.x = sphere->centre.x;
    self->localSphere.centre.y = sphere->centre.y;
    self->localSphere.centre.z = sphere->centre.z;
    self->localSphere.radius = sphere->radius;
    self->boundsFlags = (self->boundsFlags & ~0x30u) | 0xB;
}

// the sphere in the world, computed when it is asked for
inline const Sphere* __fastcall worldSphere(Model* self) {
    if (!(self->boundsFlags & 0x30)) {
        if (!(self->flags5C & 2)) game::transformRefreshWorldMatrix(self);
        Sphere moved;
        self->worldSphere = *game::sphereTransformAffine(&self->localSphere, &moved, static_cast<const float*>(self->worldMatrix));
        self->boundsFlags |= 0x30;
    }
    return &self->worldSphere;
}

// a copy with the same or a copied mesh, as the flags say
inline Model* __fastcall clone(Model* self, int /*edx*/, uint32_t flags, uint32_t argument) {
    void* const memory = game::nativeModelPoolAllocateRawSlot(modelPool());
    Model* const copy = memory ? constructModel(memory, game::nodeGetNameHeader(self)) : nullptr;
    game::nodeCopyCloneBaseState(self, copy, flags, argument);   // what every node copies
    if (Mesh* const mesh = self->mesh) {
        Mesh* const own = vcall<Mesh*, 0x10>(mesh, flags, 0);
        setModelMesh(copy, 0, own, self->visibleFrom, self->visibleTo);
        release(own);
    }
    const uint32_t other = self->value174, old = copy->value174;
    if (old != other) {
        copy->value174 = other;
        if (other) addReference(ptr<void>(other));
        if (old) release(ptr<void>(old));
    }
    copy->localSphere = self->localSphere;
    copy->boxLow = self->boxLow;
    copy->boxHigh = self->boxHigh;
    return copy;
}

// takes a pointer out of a list, the last one moves into its place; 1 = it was there
inline uint32_t __fastcall eraseSwapLast(Array<uint32_t>* self, int /*edx*/, const uint32_t* what) {
    uint32_t* const items = self->data;
    const int32_t size = self->size;
    for (int32_t i = 0; i < size; ++i) {
        if (items[i] != *what) continue;
        if (i != size - 1) items[i] = items[size - 1];
        --self->size;
        return 1;
    }
    return 0;
}

// ------------------------------------------------------------------------------------------------ a model with bones: its own fields begin at +184h
inline uint32_t __fastcall boneNode(const SkinModel* self, int /*edx*/, int32_t index) { return self->boneNodes[index]; }
inline uint32_t __fastcall boneCount(const SkinModel* self) { return self->boneCount; }
// the copy is a plain node with the same name
inline Model* __fastcall cloneNode(const Model* self, int /*edx*/, uint32_t /*flags*/, uint32_t /*argument*/) {
    void* const memory = game::nativeNodeAllocateRawSlot();
    return memory != nullptr ? game::nodeConstruct<Model*>(memory, game::nodeGetNameHeader(self)) : nullptr;
}

}  // namespace anim::model
