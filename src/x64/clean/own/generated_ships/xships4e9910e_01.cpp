// xships4e9910e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4e9910e_calls.h"

namespace game::xships4e9910e {
namespace {
// 4E9910
void SceneShipyard_RegisterStock(SceneShipyard* self, s32 extra) {
    exe::SceneUnit_RegisterLaunchStock(self, extra);
    exe::Shipyard_RegisterStockFromProperties(self);
}

// 4E9D40
Object_4* LandingPoint_CreateFromScene(s32 extra, s32 arg1, s32 arg2, u32, u32) {
    auto* new_ = exe::operator_new(548);
    std::memset(new_, 0, 548u);
    String string{};
    Object_4* constructBody{};
    if (!new_) {
        constructBody = nullptr;
    }
    else {
        exe::NativeString_Assign(&string, extra);
        constructBody = exe::LandingPoint_ConstructBody(new_, u16(exe::EntityNetworkId_FromNameStub(string.length, string.characters)));
    }
    callVirtual(constructBody, 38, {arg1, g_E188A8->field_19CC, arg2});
    auto* string2 = &constructBody->field_154;
    s32 value{};
    if (extra == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(extra))));
    }
    exe::NativeString_Resize(string2, value, 0);
    auto* characters = string2->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(extra), u32(string2->length));
    return constructBody;
}

// 4F0BE0
SceneUnit* Stationary_CreateFromScene(s32 extra, s32 arg1, s32 arg2, ScenePropertyBag* scenePropertyBag, u32) {
    auto* find = exe::ScenePropertyBag_Find(scenePropertyBag, kText_Type);
    if (find) {
        const s32 type = find->type;
        if (type == 4 || type == 2) {
            String string{};
            exe::NativeString_Assign(&string, exe::SceneProperty_GetStringValue(find));
            auto* result = callVirtual<SceneUnit*>(exe::StationaryClass_GetOrCreate(&string), 1);
            string.destroy();
            exe::SceneUnit_PlaceOrDefer(result, scenePropertyBag, arg1, arg2);
            exe::SceneEntity_SetName(result, extra);
            return result;
        }
    }
    return nullptr;
}

// ---- functions whose arguments come in registers
void enter_4E9910(Cpu& c) { enterPrivate(c, 0, [&] { return SceneShipyard_RegisterStock(incoming<SceneShipyard*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_4E9D40(Cpu& c) { enterPrivate(c, 4, [&] { return LandingPoint_CreateFromScene(incoming<s32>(c.edx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<u32>(c, 2), incomingArgument<u32>(c, 3)); }); }
void enter_4F0BE0(Cpu& c) { enterPrivate(c, 4, [&] { return Stationary_CreateFromScene(incoming<s32>(c.edx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<ScenePropertyBag*>(c, 2), incomingArgument<u32>(c, 3)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::BSP_SceneShipyard_RegisterStock), "auto_ships", "SceneShipyard_RegisterStock", enter_4E9910},
    {s32(game::exe::fn::planes::BSP_LandingPoint_CreateFromScene), "auto_ships", "LandingPoint_CreateFromScene", enter_4E9D40},
    {s32(game::exe::fn::other::BSP_Stationary_CreateFromScene), "auto_ships", "Stationary_CreateFromScene", enter_4F0BE0},
};
const bool installed = install(rows);
}  // namespace
}
