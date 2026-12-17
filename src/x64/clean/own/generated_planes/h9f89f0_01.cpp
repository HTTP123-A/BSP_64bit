// by hand: fix_rest, 15.12.2026; the judge: weak
#include "h9f89f0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9f89f0 {
namespace {
// 9F89F0
s32 classFromName(const char* name) {
    for (s32 i = 0; i < 97; ++i) {
        if (std::strcmp(name, classNames[i].get()) == 0) return i;
    }
    return -1;
}

void runScript(LuaState* lua, String& name, u32 text) {
    name.construct(pointer<char>(text));
    exe::LuaStateOwner_RunScriptWithOverrides(lua, &name, 0);
    name.destroy();
}

// which unit classes a squadron may attack by itself, for every kind of weapon. A list has at most 24 numbers or names
void SquadronFreeAttackTargets_Load(SquadronFreeAttackTargets* self) {
    Scratch s{};
    const auto choose = [&](LuaObject& to, LuaObject& from, Word name) {
        exe::LuaObject_Assign(&to, exe::LuaObject_GetByName(&from, &s.found, name));
        exe::LuaObject_Destruct(&s.found);
    };
    const auto load = [&](u32 weapon, ClassList* classes) {
        choose(s.list, s.all, weapon);
        for (s32 i = 0; i < 24; ++i) {
            exe::FormatString4(s.number, kText_d, i);
            const bool isMissing = exe::LuaObject_IsNil(exe::LuaObject_GetByName(&s.list, &s.found, s.number));
            exe::LuaObject_Destruct(&s.found);
            if (isMissing) continue;
            choose(s.entry, s.list, s.number);
            s32 unitClass{};
            if (exe::LuaObject_IsString(&s.entry)) {
                std::strcpy(s.name, exe::LuaObject_GetString(&s.entry));
                unitClass = classFromName(s.name);
            }
            else unitClass = exe::LuaObject_GetInteger(&s.entry);
            exe::ClassList_Add(classes, &unitClass);
        }
    };
    exe::LuaStateOwner_Construct(&s.lua);
    exe::LuaStateOwner_Open(&s.lua, 65);
    runScript(&s.lua, s.script, kText_initScript);
    runScript(&s.lua, s.script, kText_targetScript);
    exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&s.lua, &s.globals), &s.all, kText_AttackLists);
    exe::LuaObject_Destruct(&s.globals);
    exe::LuaObject_Construct(&s.list);
    exe::LuaObject_Construct(&s.entry);
    load(kText_DepthCharge, &self->depthCharge);
    load(kText_Strike, &self->strike);
    load(kText_DiveBomb, &self->diveBomb);
    load(kText_LevelBomb, &self->levelBomb);
    load(kText_TorpedoBomb, &self->torpedoBomb);
    load(kText_NonFighterGun, &self->nonFighterGun);
    load(kText_FighterGun, &self->fighterGun);
    load(kText_Kamikaze, &self->kamikaze);
    exe::LuaObject_Destruct(&s.entry);
    exe::LuaObject_Destruct(&s.list);
    exe::LuaObject_Destruct(&s.all);
    exe::LuaStateOwner_Close(&s.lua);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_SquadronFreeAttackTargets_Load), "auto_planes", "SquadronFreeAttackTargets_Load", GAME_MEMBER(SquadronFreeAttackTargets_Load)},
};
extern "C" const x32::Fn k3a_009F89F0 = GAME_MEMBER(SquadronFreeAttackTargets_Load); extern "C" void k3_009F89F0(x32::Cpu& c) { k3a_009F89F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
