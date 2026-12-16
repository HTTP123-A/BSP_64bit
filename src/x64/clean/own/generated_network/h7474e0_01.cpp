// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h7474e0_calls.h"

namespace game::h7474e0 {
namespace {
// 7474E0
UnitInstance* SessionMessage_LANDFORT_CREATE_CreateEntity(SessionMessage* self) {
    auto* orCreate = exe::VehicleClass_GetOrCreate(self->field_1E, 1);
    auto* result = callVirtual<UnitInstance*>(orCreate, 10, {self->direction});
    const s32 value_C0 = self->field_C0;
    auto* string = as<String>(advance(result, 340));
    s32 value{};
    if (value_C0 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(value_C0))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(value_C0), u32(string->length));
    exe::UnitInstance_SetModelGroupState(result, 0);
    return result;
}

// ---- functions whose arguments come in registers

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_LANDFORT_CREATE_CreateEntity), "auto_network", "SessionMessage_LANDFORT_CREATE_CreateEntity", GAME_MEMBER(SessionMessage_LANDFORT_CREATE_CreateEntity)},
};
const bool installed = install(rows);
}  // namespace
}
