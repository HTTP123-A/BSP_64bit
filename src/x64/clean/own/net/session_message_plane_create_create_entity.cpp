// by hand: fix_scene, 15.12.2026; the judge: proven
#include "session_message_plane_create_create_entity_calls.h"

namespace game::net_session_message_plane_create_create_entity {
namespace {
// 7CC9B0
Object_3* SessionMessage_PLANE_CREATE_CreateEntity(SessionMessage* self, s32 message) {
    auto* orCreate = exe::VehicleClass_GetOrCreate(self->field_1E, 1, message);
    auto* result = callVirtual<Object_3*>(orCreate, 10, {self->direction});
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
    u32 local[16]{};
    callVirtual(result, 34, {exe::Transform_SetIdentity(self, local)});
    return result;
}

// ---- functions whose arguments come in registers
void enter_7CC9B0(Cpu& c) { enterPrivate(c, 0, [&] { return SessionMessage_PLANE_CREATE_CreateEntity(incoming<SessionMessage*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_SessionMessage_PLANE_CREATE_CreateEntity), "net_session_message_plane_create_create_entity", "SessionMessage_PLANE_CREATE_CreateEntity", enter_7CC9B0},
};
const bool installed = install(rows);
}  // namespace
}
