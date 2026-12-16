// xships4060e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4060e0e_calls.h"

namespace game::xships4060e0e {
namespace {
// 4060E0
Object_2* DYN_ConvexHull_AppendTriangle(DYN* self, s32 extra, s32 extra2, Object_2* object) {
    object->field_0 = extra2;
    object->dyn_4.address = addressOf(self);
    object->field_8 = extra;
    object->field_C = -1;
    object->field_10 = -1;
    object->field_14 = -1;
    object->field_18 = g_109EA04;
    const s32 global_109EA08 = g_109EA08;
    if (g_109EA04 == global_109EA08) {
        const s32 value = global_109EA08 == 0 ? 16 : global_109EA08 * 2;
        exe::DYN_Vector4_SetCapacity(value, game::exe::var::data::data_109EA00);
    }
    g_109EA00.get()[g_109EA04].address = addressOf(object);
    ++g_109EA04;
    object->field_1C = -1;
    object->field_20 = 0.0f;
    return object;
}

// 407960
void Mit_PoolAllocator_36_128_Free(Object_3* object) {
    call(imported(kImport_EnterCriticalSection), 0, {game::exe::var::data::data_109EA18});
    ++g_109EA30;
    const u32 value_24 = object->field_24;
    auto* object2 = g_109EA34.get()[s32(value_24)].get();
    const s32 value = s32(addressOf(object) - addressOf(object2)) / 40;
    at<u16>(object2, object2->field_1500 * 2 + 5120) = u16(value);
    object2->field_1500 = u16(object2->field_1500 + 1);
    if (value_24 < g_109EA40) g_109EA40 = value_24;
    --g_109EA30;
    call(imported(kImport_LeaveCriticalSection), 0, {game::exe::var::data::data_109EA18});
}

// ---- functions whose arguments come in registers
void enter_4060E0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_ConvexHull_AppendTriangle(incoming<DYN*>(c.ecx), incoming<s32>(c.edx), incoming<s32>(c.eax), incoming<Object_2*>(c.edi)); }); }
void enter_407960(Cpu& c) { enterPrivate(c, 0, [&] { return Mit_PoolAllocator_36_128_Free(incoming<Object_3*>(c.eax)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::DYN_ConvexHull_AppendTriangle_004060E0), "auto_ships", "DYN_ConvexHull_AppendTriangle", enter_4060E0},
    {s32(game::exe::fn::other::Mit_PoolAllocator_36_128_Free_00407960), "auto_ships", "Mit_PoolAllocator_36_128_Free", enter_407960},
};
const bool installed = install(rows);
}  // namespace
}
