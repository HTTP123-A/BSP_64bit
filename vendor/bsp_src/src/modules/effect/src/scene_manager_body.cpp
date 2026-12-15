#include "effect_types.h"
#include "scene_manager.h"
#include "scene_update_x86.h"
#include "scene_advance_x86.h"
#include <intrin.h>
extern "C" { volatile long sceneManagerCleanCalls = 0; }
using namespace scene_effect;
namespace {
using FrameMethod = void (__thiscall*)(void*,float,Address);
struct ManagerCalls : ChildMemory<GameMemory> {
    Effect& effect(Address obj) { return get<Effect>(obj); }
    void advance(Address obj,float dt,Address arg) {
        sceneAdvance(obj,0,dt,arg);
    }
    void update(Address obj,float dt,Address arg) {
        sceneUpdate(obj,0,dt,arg);
    }
    void dispatch(Manager& manager,float dt,Address arg) {
        reinterpret_cast<FrameMethod>(0x866c60)(&manager,dt,arg);
    }
    void erase(ReferenceList& list,Address cursor) {
        using Erase = void (__thiscall*)(ReferenceList*,Address*);
        reinterpret_cast<Erase>(0x81b010)(&list,&cursor);
    }
};
}
extern "C" void __stdcall sceneManagerBeforeFlush(Manager* manager,float dt,Address arg) {
    _InterlockedIncrement(&sceneManagerCleanCalls);
    ManagerCalls calls;
    updateManagerBeforeFlush(*manager,dt,arg,calls);
}

