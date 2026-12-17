// by hand: fix_rest, 15.12.2026; the judge: proven
#include "session_message_airfield_create_create_entity_calls.h"

namespace game::net_session_message_airfield_create_create_entity {
namespace {
// 6D4210
s32 SessionMessage_AIRFIELD_CREATE_CreateEntity(SessionMessage* self, s32 extra) {
    auto* orCreate = exe::VehicleClass_GetOrCreate(self->field_1E, 1, extra);
    const s32 result = callVirtual<s32>(orCreate, 10, {self->direction});
    const s32 value_C0 = self->field_C0;
    String* string = pointer<String>(result + 340);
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
    return result;
}

// ---- functions whose arguments come in registers
void enter_6D4210(Cpu& c) { enterPrivate(c, 0, [&] { return SessionMessage_AIRFIELD_CREATE_CreateEntity(incoming<SessionMessage*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_SessionMessage_AIRFIELD_CREATE_CreateEntity), "net_session_message_airfield_create_create_entity", "SessionMessage_AIRFIELD_CREATE_CreateEntity", enter_6D4210},
};
const bool installed = install(rows);
}  // namespace
}
