// xcamera_and_input5506c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_input5506c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input5506c0e {
namespace {
// 5506C0
IdleCameraShot* IdleCameraShot_Assign(IdleCameraShot* self, IdleCameraShot* idleCameraShot) {
    self->eyeEntity = idleCameraShot->eyeEntity;
    auto* string = &idleCameraShot->eyeName;
    auto* string2 = &self->eyeName;
    self->targetEntity = idleCameraShot->targetEntity;
    string2->assign(*string);
    auto* string3 = &idleCameraShot->targetName;
    auto* string4 = &self->targetName;
    string4->assign(*string3);
    self->enabled = idleCameraShot->enabled;
    return self;
}

// 5507E0
IdleCameraShot* IdleCameraShot_CopyConstruct(IdleCameraShot* self, Object_4* object) {
    self->eyeEntity = object->field_0;
    auto* string = &self->eyeName;
    auto* string2 = &object->field_8;
    self->targetEntity = object->field_4;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* string3 = &self->targetName;
    auto* string4 = &object->field_10;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string4);
    self->enabled = object->field_18;
    return self;
}

// 5508A0
// to polish: 2 places without a name
IdleCameraShot* TMPL_IdleCameraShot_Copy(IdleCameraShot* idleCameraShot, IdleCameraShot* idleCameraShot2, IdleCameraShot* idleCameraShot3) {
    const s32 value = s32(addressOf(idleCameraShot2) - addressOf(idleCameraShot));
    const s32 value2 = value / 28;
    auto* idleCameraShot4 = advance(idleCameraShot3, value2 * 28);
    const s32 value3 = s32(addressOf(idleCameraShot3) - addressOf(idleCameraShot));
    for (; idleCameraShot != idleCameraShot2; idleCameraShot = advance(idleCameraShot, 28)) {
        exe::IdleCameraShot_Assign(advance(idleCameraShot, value3), idleCameraShot);
    }
    return idleCameraShot4;
}

// 550930
s32 TMPL_IdleCameraShot_CopyBackward(IdleCameraShot* idleCameraShot, IdleCameraShot* idleCameraShot2, s32 arg3) {
    const s32 value = s32(addressOf(idleCameraShot2) - addressOf(idleCameraShot));
    const s32 value2 = value / 28;
    const s32 value3 = arg3 - value2 * 28;
    if (idleCameraShot != idleCameraShot2) {
        const s32 value4 = arg3 - s32(addressOf(idleCameraShot2));
        do {
            idleCameraShot2 = advance(idleCameraShot2, -28);
            exe::IdleCameraShot_Assign(advance(idleCameraShot2, value4), idleCameraShot2);
        } while (idleCameraShot2 != idleCameraShot);
    }
    return value3;
}

// 550A10
void function_550A10(IdleCameraShot* idleCameraShot, IdleCameraShot* idleCameraShot2, IdleCameraShot* idleCameraShot3) {
    for (; idleCameraShot != idleCameraShot2; idleCameraShot = advance(idleCameraShot, 28)) {
        exe::IdleCameraShot_Assign(idleCameraShot, idleCameraShot3);
    }
}

// 550B50
void function_550B50() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 550DD0
IdleCameraShot* TMPL_IdleCameraShot_UninitFillN(IdleCameraShotVector* self, IdleCameraShot* idleCameraShot, u32 arg2, IdleCameraShot* idleCameraShot2) {
    exe::function_550BF0(idleCameraShot, arg2, idleCameraShot2, self, idleCameraShot2, addressOf(self) & 0xFFFFFF00u);
    return advance(idleCameraShot, s32(arg2) * 28);
}

// 550E10
void TMPL_IdleCameraShot_DestroyRange(IdleCameraShot* idleCameraShot, IdleCameraShot* idleCameraShot2) {
    for (; idleCameraShot != idleCameraShot2; idleCameraShot = advance(idleCameraShot, 28)) {
        exe::IdleCameraShot_Destroy(idleCameraShot);
    }
}

// 550E70
Object_8* IdleCameraShotVector_Erase(IdleCameraShotVector* self, Object_8* object, s32 arg2, IdleCameraShot* idleCameraShot, s32 arg4, IdleCameraShot* idleCameraShot2) {
    checked::checkIteratorOwner(arg2, arg4);
    if (idleCameraShot != idleCameraShot2) {
        auto* copy = exe::TMPL_IdleCameraShot_Copy(idleCameraShot2, self->idleCameraShot_8, idleCameraShot);
        auto* idleCameraShot_8 = self->idleCameraShot_8.get();
        for (auto* idleCameraShot3 = copy; idleCameraShot3 != idleCameraShot_8; idleCameraShot3 = advance(idleCameraShot3, 28)) {
            exe::IdleCameraShot_Destroy(idleCameraShot3);
        }
        self->idleCameraShot_8.address = addressOf(copy);
    }
    object->field_0 = arg2;
    object->idleCameraShot_4.address = addressOf(idleCameraShot);
    return object;
}

// 550EF0
void IdleCameraShotVector_Tidy_550EF0(IdleCameraShotVector* self) {
    auto* idleCameraShot_4 = self->idleCameraShot_4.get();
    if (idleCameraShot_4) {
        auto* idleCameraShot_8 = self->idleCameraShot_8.get();
        for (; idleCameraShot_4 != idleCameraShot_8; idleCameraShot_4 = advance(idleCameraShot_4, 28)) {
            exe::IdleCameraShot_Destroy(idleCameraShot_4);
        }
        exe::free(self->idleCameraShot_4);
    }
    self->idleCameraShot_4.address = 0;
    self->idleCameraShot_8.address = 0;
    self->field_C = 0;
}

// 550F70
s32 IdleCameraShotVector_Tidy_550F70(IdleCameraShotVector* self) {
    return exe::IdleCameraShotVector_Tidy(self);
}

// 550FC0
// to polish: 8 places without a name
void IdleCameraShotVector_InsertN(IdleCameraShotVector* self, u32, IdleCameraShot* idleCameraShot, u32 arg3, Object_4* object) {
    struct { IdleCameraShot part; u8 rest[4]; } idleCameraShot2_{};
    IdleCameraShot& idleCameraShot2 = idleCameraShot2_.part;
    idleCameraShot2.idleCameraShotVector_20.address = addressOf(self);
    exe::IdleCameraShot_CopyConstruct(&idleCameraShot2, object);
    auto* idleCameraShot_4 = self->idleCameraShot_4.get();
    u32 value{};
    if (!idleCameraShot_4) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - s32(addressOf(idleCameraShot_4));
        const u32 value3 = value2 / 28;
        value = value3;
    }
    if (arg3 != 0u) {
        auto* idleCameraShot_42 = self->idleCameraShot_4.get();
        if (idleCameraShot_42) {
            const s32 value4 = s32(self->idleCameraShot_8.address - addressOf(idleCameraShot_42));
            IdleCameraShot* idleCameraShot3 = pointer<IdleCameraShot>(value4 / 28);
            idleCameraShot_42 = idleCameraShot3;
        }
        if (u32(s32(maxItems(28)) - s32(addressOf(idleCameraShot_42))) < arg3) exe::function_550B50();
        auto* idleCameraShot_43 = self->idleCameraShot_4.get();
        if (idleCameraShot_43) {
            const s32 value5 = s32(self->idleCameraShot_8.address - addressOf(idleCameraShot_43));
            IdleCameraShot* idleCameraShot4 = pointer<IdleCameraShot>(value5 / 28);
            idleCameraShot_43 = idleCameraShot4;
        }
        if (value >= addressOf(advance(idleCameraShot_43, s32(arg3)))) {
            auto* idleCameraShot_8 = self->idleCameraShot_8.get();
            const s32 value6 = s32(addressOf(idleCameraShot_8) - addressOf(idleCameraShot));
            idleCameraShot2.field_1C.idleCameraShot_0.address = addressOf(idleCameraShot_8);
            const u32 value7 = value6 / 28;
            const s32 value8 = arg3 * 8;
            if (value7 >= arg3) {
                const s32 value9 = (value8 - s32(arg3)) * 4;
                IdleCameraShot* idleCameraShot5 = pointer<IdleCameraShot>(s32(addressOf(idleCameraShot_8)) - value9);
                self->idleCameraShot_8.address = addressOf(exe::function_550F40(self, idleCameraShot5, idleCameraShot_8, idleCameraShot_8));
                exe::function_550BC0(idleCameraShot, idleCameraShot5, idleCameraShot2.field_1C.idleCameraShot_0);
                exe::function_550A10(idleCameraShot, advance(idleCameraShot, value9), &idleCameraShot2);
            }
            else {
                const s32 value10 = (value8 - s32(arg3)) * 4;
                exe::function_550F40(self, idleCameraShot, idleCameraShot_8, advance(idleCameraShot, value10));
                const s32 value11 = s32(self->idleCameraShot_8.address - addressOf(idleCameraShot));
                const s32 value12 = value11 / 28;
                exe::TMPL_IdleCameraShot_UninitFillN(self, self->idleCameraShot_8, s32(arg3) - value12, &idleCameraShot2);
                self->idleCameraShot_8.address = addressOf(advance(self->idleCameraShot_8.get(), value10));
                exe::function_550A10(idleCameraShot, s32(self->idleCameraShot_8.address) - value10, &idleCameraShot2);
            }
        }
        else {
            const s32 value13 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(28)) - value13) >= value ? pointer<Bad_alloc_std>(s32(value) + value13) : nullptr;
            auto* idleCameraShot_44 = self->idleCameraShot_4.get();
            if (idleCameraShot_44) {
                const s32 value14 = s32(self->idleCameraShot_8.address - addressOf(idleCameraShot_44));
                IdleCameraShot* idleCameraShot6 = pointer<IdleCameraShot>(value14 / 28);
                idleCameraShot_44 = idleCameraShot6;
            }
            if (addressOf(bad_alloc_std) < addressOf(advance(idleCameraShot_44, s32(arg3)))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_54ED10(self) + s32(arg3));
            }
            auto* result = exe::function_54EEF0(bad_alloc_std);
            auto* idleCameraShot_45 = self->idleCameraShot_4.get();
            part<u8>(idleCameraShot2.field_1C.idleCameraShot_0, 0) = 0;
            auto* uninitFillN = exe::TMPL_IdleCameraShot_UninitFillN(self, exe::function_550AC0(idleCameraShot_45, idleCameraShot, result, self, result, idleCameraShot2.field_1C.idleCameraShot_0), arg3, &idleCameraShot2);
            auto* idleCameraShot_82 = self->idleCameraShot_8.get();
            part<u8>(idleCameraShot2.field_1C.idleCameraShot_0, 0) = 0;
            exe::function_550AC0(idleCameraShot, idleCameraShot_82, uninitFillN, self, uninitFillN, idleCameraShot2.field_1C.idleCameraShot_0);
            auto* idleCameraShot_46 = self->idleCameraShot_4.get();
            if (idleCameraShot_46) {
                const s32 value15 = s32(self->idleCameraShot_8.address - addressOf(idleCameraShot_46));
                IdleCameraShot* idleCameraShot7 = pointer<IdleCameraShot>(value15 / 28);
                idleCameraShot_46 = idleCameraShot7;
            }
            auto* idleCameraShot8 = advance(idleCameraShot_46, s32(arg3));
            auto* idleCameraShot_47 = self->idleCameraShot_4.get();
            if (idleCameraShot_47) {
                exe::TMPL_IdleCameraShot_DestroyRange(idleCameraShot_47, self->idleCameraShot_8);
                exe::free(self->idleCameraShot_4);
            }
            self->field_C = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 28));
            self->idleCameraShot_8.address = addressOf(advance(result, s32(addressOf(idleCameraShot8)) * 28));
            self->idleCameraShot_4.address = addressOf(result);
        }
    }
    exe::IdleCameraShot_Destroy(&idleCameraShot2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_IdleCameraShot_Assign), "auto_camera_and_input", "IdleCameraShot_Assign", GAME_MEMBER(IdleCameraShot_Assign)},
    {EXE_ROW(fn::camera::BSP_IdleCameraShot_CopyConstruct), "auto_camera_and_input", "IdleCameraShot_CopyConstruct", GAME_MEMBER(IdleCameraShot_CopyConstruct)},
    {EXE_ROW(fn::camera::TMPL_IdleCameraShot_Copy_005508a0), "auto_camera_and_input", "TMPL_IdleCameraShot_Copy", GAME_CDECL(TMPL_IdleCameraShot_Copy)},
    {EXE_ROW(fn::camera_and_input::TMPL_IdleCameraShot_CopyBackward), "auto_camera_and_input", "TMPL_IdleCameraShot_CopyBackward", GAME_CDECL(TMPL_IdleCameraShot_CopyBackward)},
    {EXE_ROW(fn::camera_and_input::fn_550A10), "auto_camera_and_input", "function_550A10", GAME_CDECL(function_550A10)},
    {EXE_ROW(fn::camera_and_input::fn_550B50), "auto_camera_and_input", "function_550B50", GAME_STDCALL(function_550B50)},
    {EXE_ROW(fn::camera::TMPL_IdleCameraShot_UninitFillN_00550dd0), "auto_camera_and_input", "TMPL_IdleCameraShot_UninitFillN", GAME_MEMBER(TMPL_IdleCameraShot_UninitFillN)},
    {EXE_ROW(fn::camera::TMPL_IdleCameraShot_DestroyRange_00550e10), "auto_camera_and_input", "TMPL_IdleCameraShot_DestroyRange", GAME_STDCALL(TMPL_IdleCameraShot_DestroyRange)},
    {EXE_ROW(fn::camera::BSP_IdleCameraShotVector_Erase), "auto_camera_and_input", "IdleCameraShotVector_Erase", GAME_MEMBER(IdleCameraShotVector_Erase)},
    {EXE_ROW(fn::camera::BSP_IdleCameraShotVector_Tidy), "auto_camera_and_input", "IdleCameraShotVector_Tidy_550EF0", GAME_MEMBER(IdleCameraShotVector_Tidy_550EF0)},
    {EXE_ROW(fn::camera::BSP_IdleCameraShotVector_Tidy_00550f70), "auto_camera_and_input", "IdleCameraShotVector_Tidy_550F70", GAME_MEMBER(IdleCameraShotVector_Tidy_550F70)},
    {EXE_ROW(fn::camera::BSP_IdleCameraShotVector_InsertN), "auto_camera_and_input", "IdleCameraShotVector_InsertN", GAME_MEMBER(IdleCameraShotVector_InsertN)},
};
extern "C" const x32::Fn k3a_00550EF0 = GAME_MEMBER(IdleCameraShotVector_Tidy_550EF0); extern "C" void k3_00550EF0(x32::Cpu& c) { k3a_00550EF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00550FC0 = GAME_MEMBER(IdleCameraShotVector_InsertN); extern "C" void k3_00550FC0(x32::Cpu& c) { k3a_00550FC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005506C0 = GAME_MEMBER(IdleCameraShot_Assign); extern "C" void k3_005506C0(x32::Cpu& c) { k3a_005506C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005507E0 = GAME_MEMBER(IdleCameraShot_CopyConstruct); extern "C" void k3_005507E0(x32::Cpu& c) { k3a_005507E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005508A0 = GAME_CDECL(TMPL_IdleCameraShot_Copy); extern "C" void k3_005508A0(x32::Cpu& c) { k3a_005508A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00550A10 = GAME_CDECL(function_550A10); extern "C" void k3_00550A10(x32::Cpu& c) { k3a_00550A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00550B50 = GAME_STDCALL(function_550B50); extern "C" void k3_00550B50(x32::Cpu& c) { k3a_00550B50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00550DD0 = GAME_MEMBER(TMPL_IdleCameraShot_UninitFillN); extern "C" void k3_00550DD0(x32::Cpu& c) { k3a_00550DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00550E10 = GAME_STDCALL(TMPL_IdleCameraShot_DestroyRange); extern "C" void k3_00550E10(x32::Cpu& c) { k3a_00550E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00550E70 = GAME_MEMBER(IdleCameraShotVector_Erase); extern "C" void k3_00550E70(x32::Cpu& c) { k3a_00550E70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
