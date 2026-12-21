// xscript77d270e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/role_state.h"   // the cost of a unit lives in the owner of the role owner layer
#include "xscript77d270e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript77d270e {
namespace {
// 77D270
// to polish: 3 places without a name
void UnitInstance_OnKilledLua(SpawnPoint* self) {
    g_E188A8->field_193C = 0;
    auto* object = &self->field_1F0;
    Recon* recon = nullptr;
    auto* spawnPoint = self;
    do {
        const s32 value = object->field_8 == 0 ? at<s32>(object, -4) : object->field_0;
        if (value > 0) {
            exe::Recon_MarkSlotDirty(recon);
            spawnPoint = as<SpawnPoint>(recon);
        }
        recon = advance(recon, 1);
        object = advance(object, 52);
    } while (s32(addressOf(recon)) < 3);
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    s32 value2{};
    if (self->field_70 == 1 && ::units::roleOf(self).lastHit.attackerId != 0) {
        auto* get = exe::MissionEntityLock_Get(spawnPoint);
        auto* child_4 = get->field_4.get();
        at<s32>(&string, 8) = kTable_WarningManager;
        at<s32>(&string, 12) = addressOf(child_4);
        if (child_4) {
            call(imported(kImport_EnterCriticalSection), 0, {child_4});
            ++child_4->field_18;
        }
        string.construct(pointer<char>(kText_LastBanto));
        OnGameStack<u8, 0x1C> watcher;                                   // the exe's watcher at +2B0, as a guest copy (DESIGN H1 12 B3): 77CD80 reads its id
        ::units::attackerWatcherAt(watcher.get(), self);
        const s32 luaThisTableEntry = exe::Unit_LuaThisTableEntry(watcher.get(), &luaObject2);
        exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, exe::LuaObject_SetObject(exe::MissionEntity_LuaSelfObject(self, &luaObject), &string, luaThisTableEntry)));
        string.destroy();
        if (!child_4) {
            value2 = 2;
        }
        else {
            --child_4->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_4});
            value2 = 2;
        }
    }
    else {
        value2 = 0;
    }
    exe::MissionEntity_OnKilledLua(self, value2);
}

// 77E830
void MissionEntity_AttachLuaSelfWithResourceUsage(MParatrooper* self, s32 extra) {
    exe::MissionEntity_CreateLuaSelfTable(self);
    auto* child_C0 = self->field_C0.get();
    if (child_C0 && child_C0->field_4 == 1) {
        const float floatOrDefault = exe::ScenePropertyBag_GetFloatOrDefault(child_C0->scenePropertyBag_8, kText_ResourceUsage, 0);
        ::units::roleOf(self).cost = floatOrDefault;
        if (floatOrDefault != 0.0f) exe::PropertyMap_EraseByName(self->field_C0->scenePropertyBag_8, extra, kText_ResourceUsage);
    }
}

// 780CC0
s32 TMPL_LuaVariantPair_Construct(s32 value, s32 arg1, s32 arg2) {
    exe::lua_key_copy(value, arg1);
    exe::variant_copy_construct(value + 16, arg2);
    return value;
}

// ---- functions whose arguments come in registers
void enter_77E830(Cpu& c) { enterPrivate(c, 0, [&] { return MissionEntity_AttachLuaSelfWithResourceUsage(incoming<MParatrooper*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::onKilledInScript), "auto_script", "UnitInstance_OnKilledLua", GAME_MEMBER(UnitInstance_OnKilledLua)},
    {s32(game::exe::fn::script::BSP_MissionEntity_AttachLuaSelfWithResourceUsage), "auto_script", "MissionEntity_AttachLuaSelfWithResourceUsage", enter_77E830},
    {EXE_ROW(fn::script::TMPL_LuaVariantPair_Construct_00780cc0), "auto_script", "TMPL_LuaVariantPair_Construct", GAME_MEMBER(TMPL_LuaVariantPair_Construct)},
};
extern "C" const x32::Fn k3a_0077D270 = GAME_MEMBER(UnitInstance_OnKilledLua); extern "C" void k3_0077D270(x32::Cpu& c) { k3a_0077D270(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00780CC0 = GAME_MEMBER(TMPL_LuaVariantPair_Construct); extern "C" void k3_00780CC0(x32::Cpu& c) { k3a_00780CC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0077E830 = &::game::xscript77d270e::enter_77E830; extern "C" void k3_0077E830(x32::Cpu& c) { k3a_0077E830(c); }   // K3 direct target (batch 6: adapter of this module)
