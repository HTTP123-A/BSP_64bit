// xweapons6e9b70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e9b70e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons6e9b70e {
namespace {
// 6E9B70
Object_1* BulletClassCache_Get() {
    auto* object_1 = g_E199A8.get();
    if (object_1) return object_1;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (!g_E199A8) {
        auto* allocate2 = as<Object_1>(allocate(16u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0 = kTable_BulletClassCache;
            allocate2->field_4.field_0 = 0;
            allocate2->field_8 = 0;
            allocate2->field_C = 0;
        }
        g_E199A8.address = addressOf(allocate2);
        auto* manager2 = exe::SingletonLifetime_GetManager();
        exe::SingletonLifetime_Register(manager2, g_E199A8);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    auto* object_12 = g_E199A8.get();
    return object_12;
}

// 6EA1A0
void BulletClassCache_Clear(BulletClassCache* self) {
    exe::BulletClassCache_Resize(&exe::BulletClassCache_Get(self)->field_4, 0);
}

// 6EA2C0
void BombClass_DestructBody(BombClass* self) {
    auto* child_D4 = self->field_D4.get();
    if (child_D4) {
        letGo(child_D4);
        self->field_D4.address = 0;
    }
    exe::BulletClass_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shotClass::cache), "auto_weapons", "BulletClassCache_Get", GAME_STDCALL(BulletClassCache_Get)},
    {EXE_ROW(fn::weapons::BSP_BulletClassCache_Clear), "auto_weapons", "BulletClassCache_Clear", GAME_MEMBER(BulletClassCache_Clear)},
    {EXE_ROW(fn::weapons::BSP_BombClass_DestructBody), "auto_weapons", "BombClass_DestructBody", GAME_MEMBER(BombClass_DestructBody)},
};
extern "C" const x32::Fn k3a_006E9B70 = GAME_STDCALL(BulletClassCache_Get); extern "C" void k3_006E9B70(x32::Cpu& c) { k3a_006E9B70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006EA2C0 = GAME_MEMBER(BombClass_DestructBody); extern "C" void k3_006EA2C0(x32::Cpu& c) { k3a_006EA2C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
