// xplanes7e1150_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7e1150_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes7e1150 {
namespace {
// 7E1150
PlaneNeighbours* function_7E1150(PlaneNeighbours* self, u32 arg1) {
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    exe::CallbackOwner_Destroy(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 7E1D30
Object_2* function_7E1D30(Object_2* self, Object_2* last, Ref<Observer>* value) {
    if (self == last) return self;
    auto* value2 = (*value).get();
    while (part<s32>(self->items_0, 0) != s32(addressOf(value2))) {
        ++self;
        if (self == last) return self;
    }
    if (self == last) return self;
    auto* object = advance(self, 4);
    if (object == last) return self;
    for (;;) {
        Observer* observer = pointer<Observer>(part<s32>(object->items_0, 0));
        if (observer != (*value).get()) {
            part<s32>(self->items_0, 0) = addressOf(observer);
            ++self;
        }
        ++object;
        if (object == last) return self;
    }
}

// 7E29A0
Object_2* ObserverSet_Remove(ObserverSet* self, Observer* observer) {
    Ref<Observer> local{};
    local.address = addressOf(observer);
    auto* result = callVirtual<Observer*>(local.get(), 1);
    exe::Observer_UnregisterPair(result, self);
    auto* child_14 = self->field_14.get();
    auto* object = child_14 + self->field_18;
    local.address = addressOf(result);
    auto* result2 = exe::function_7E1D30(child_14, object, &local);
    auto* object2 = as<Object_3>(self->field_14.get() + self->field_18);
    const s32 value = s32(addressOf(result2) - addressOf(object2));
    for (auto* object3 = object2; addressOf(object3) != addressOf(self->field_14.get() + self->field_18); object3 = advance(object3, 4)) {
        at<s32>(object3, value) = object3->field_0;
    }
    self->field_18 = self->field_18 - (s32(addressOf(object2) - addressOf(result2)) >> 2);
    return result2;
}

// 7EB0D0
Object_2* function_7EB0D0(PlaneNeighbours* self, Observer* observer) {
    return exe::ObserverSet_Remove(self, observer);
}

// 7EF690
void SessionMessage_PLANESQUADRON_ATTACKRUN_Write(HudOrder* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_20);
}

// 7EF6C0
void SessionMessage_PLANESQUADRON_ATTACKRUN_Read(HudOrder* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_20);
}

// 7EFA70
void function_7EFA70(Landscape* self, s32 arg1, s32 arg2, s32 arg3) {
    exe::GameEntity_PlaceInWorld(self, arg1, arg2, arg3);
}

// 7EFA80
void* PlaneSquadron_GetSubobject310(PlaneSquadron* self) {
    if (!self) return nullptr;
    return &self->field_310;
}

// 7EFAA0
bool plane_squadron_true() {
    return true;
}

// 7EFAB0
void plane_squadron_noop(u32) {

}

// 7EFAC0
void PlaneSquadron_Slot18C_Noop(u32) {

}

// 7F0BF0
void PilotBotSettings_SaveToArchive(PilotBotSettings* self, Object_18* object) {
    callVirtual(object, 1, {0, kText_PilotBotSettings});
    callVirtual(object, 3, {0, kText_maxattackalt, 2, self->field_1C});
    callVirtual(object, 3, {0, kText_maxtravelalt, 2, self->field_18});
    callVirtual(object, 3, {0, kText_maxreleasealt, 2, self->field_20});
    callVirtual(object, 3, {0, kText_travelspeed, 2, self->field_24});
    callVirtual(object, 3, {0, kText_newtravelalt, 3, self->field_2D});
    callVirtual(object, 3, {0, kText_newattackalt, 3, self->field_2E});
    callVirtual(object, 3, {0, kText_newreleasealt, 3, self->field_2F});
    callVirtual(object, 3, {0, kText_newtravelspd, 3, self->field_30});
    callVirtual(object, 3, {0, kText_enablealtrnd, 3, self->field_31});
    callVirtual(object, 2);
}

// 7F3D40
LegacySboString* DebugString_AppendLabel(LegacySboString* out, Object_27* left, DebugString* right) {
    CharacterString characterString{};
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, left, s32(std::strlen(as<char>(left))));
    const s32 appendSubstr = exe::STL_String_AppendSubstr(&characterString, right, 0, -1);
    out->field_18 = 15;
    out->field_14 = 0;
    out->field_4 = 0;
    exe::LegacySboString_AssignSubstring(out, appendSubstr, 0, -1);
    if (characterString.field_18 >= 16u) exe::free_BF65AC(at<s32>(&characterString, 4));
    return out;
}

// 7F3DF0
// to polish: 2 places without a name
DebugString* DebugString_FromInt(DebugString* self, s32 extra) {
    struct { Object_27 part; u8 rest[31]; } local_{};
    Object_27& local = local_.part;
    exe::FormatToBuffer32(&local, kText_d, extra);
    self->field_18 = 15u;
    self->field_14 = 0;
    part<u8>(self->field_4, 0) = 0;
    auto* object = &local;
    for (;;) {
        auto* object2 = advance(object, 1);
        if (object->field_0 == 0) {
            exe::CharacterString_AssignCounted(self, &local, s32(addressOf(object2) - addressOf(advance(&local, 1))));
            return self;
        }
        object = object2;
    }
}

// 7F7A50
s32 function_7F7A50(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 28u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 28)));
}

// 7F7D90
void function_7F7D90(SessionMessageRoot* self) {
    self->slots = kTable_SessionMessageRoot;
}

// ---- functions whose arguments come in registers

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::function_7E1150), "lanec_planes", "function_7E1150", GAME_MEMBER(function_7E1150)},
    {EXE_ROW(fn::planes::fn_7E1D30), "lanec_planes", "function_7E1D30", GAME_REGISTERS(function_7E1D30)},
    {EXE_ROW(fn::other::BSP_ObserverSet_Remove_007e29a0), "lanec_planes", "ObserverSet_Remove", GAME_MEMBER(ObserverSet_Remove)},
    {EXE_ROW(fn::planes::function_7EB0D0), "lanec_planes", "function_7EB0D0", GAME_MEMBER(function_7EB0D0)},
    {EXE_ROW(fn::planes::SessionMessage_PLANESQUADRON_ATTACKRUN_Write), "lanec_planes", "SessionMessage_PLANESQUADRON_ATTACKRUN_Write", GAME_MEMBER(SessionMessage_PLANESQUADRON_ATTACKRUN_Write)},
    {EXE_ROW(fn::planes::SessionMessage_PLANESQUADRON_ATTACKRUN_Read), "lanec_planes", "SessionMessage_PLANESQUADRON_ATTACKRUN_Read", GAME_MEMBER(SessionMessage_PLANESQUADRON_ATTACKRUN_Read)},
    {EXE_ROW(fn::planes::function_7EFA70), "lanec_planes", "function_7EFA70", GAME_MEMBER(function_7EFA70)},
    {EXE_ROW(fn::planes::PlaneSquadron_GetSubobject310), "lanec_planes", "PlaneSquadron_GetSubobject310", GAME_MEMBER(PlaneSquadron_GetSubobject310)},
    {EXE_ROW(fn::planes::plane_squadron_true), "lanec_planes", "plane_squadron_true", GAME_STDCALL(plane_squadron_true)},
    {EXE_ROW(fn::planes::plane_squadron_noop), "lanec_planes", "plane_squadron_noop", GAME_STDCALL(plane_squadron_noop)},
    {EXE_ROW(fn::planes::PlaneSquadron_Slot18C_Noop), "lanec_planes", "PlaneSquadron_Slot18C_Noop", GAME_STDCALL(PlaneSquadron_Slot18C_Noop)},
    {EXE_ROW(fn::planes::BSP_PilotBotSettings_SaveToArchive), "lanec_planes", "PilotBotSettings_SaveToArchive", GAME_MEMBER(PilotBotSettings_SaveToArchive)},
    {EXE_ROW(fn::other::BSP_DebugString_AppendLabel), "lanec_planes", "DebugString_AppendLabel", GAME_CDECL(DebugString_AppendLabel)},
    {EXE_ROW(fn::other::BSP_DebugString_FromInt), "lanec_planes", "DebugString_FromInt", GAME_REGISTERS(DebugString_FromInt)},
    {EXE_ROW(fn::save::fn_7F7A50), "lanec_planes", "function_7F7A50", GAME_MEMBER(function_7F7A50)},
    {EXE_ROW(fn::network::fn_7F7D90), "lanec_planes", "function_7F7D90", GAME_MEMBER(function_7F7D90)},
};
extern "C" const x32::Fn k3a_007E1D30 = GAME_REGISTERS(function_7E1D30); extern "C" void k3_007E1D30(x32::Cpu& c) { k3a_007E1D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007E29A0 = GAME_MEMBER(ObserverSet_Remove); extern "C" void k3_007E29A0(x32::Cpu& c) { k3a_007E29A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F3D40 = GAME_CDECL(DebugString_AppendLabel); extern "C" void k3_007F3D40(x32::Cpu& c) { k3a_007F3D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F3DF0 = GAME_REGISTERS(DebugString_FromInt); extern "C" void k3_007F3DF0(x32::Cpu& c) { k3a_007F3DF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F7A50 = GAME_MEMBER(function_7F7A50); extern "C" void k3_007F7A50(x32::Cpu& c) { k3a_007F7A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F7D90 = GAME_MEMBER(function_7F7D90); extern "C" void k3_007F7D90(x32::Cpu& c) { k3a_007F7D90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
