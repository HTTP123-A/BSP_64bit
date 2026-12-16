// xshared4e6590e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared4e6590e_calls.h"

namespace game::xshared4e6590e {
namespace {
// 4E6590
UnitPartCollisionShape* function_4E6590(UnitPartCollisionShape* self, u32 arg1) {
    const s32 value_FC = self->field_FC;
    self->vtable = kText_eN;
    if (value_FC != 0) exe::free(value_FC);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 4E6620
GameEntity* function_4E6620(NavPoint* self, s32 extra, u32 arg1) {
    auto* gameEntity = as<GameEntity>(advance(self, -16));
    exe::GameEntity_Destruct(gameEntity, extra);
    if (arg1 & 1) exe::free(gameEntity);
    return gameEntity;
}

// 4E6650
CameraPath* function_4E6650(s32 value, u32 arg1) {
    CameraPath* cameraPath = pointer<CameraPath>(value - 484);
    exe::CameraPath_Destruct(cameraPath);
    if (arg1 & 1) exe::free(cameraPath);
    return cameraPath;
}

// 4E6670
GameEntity* function_4E6670(MovieCamPos* self, s32 extra, u32 arg1) {
    auto* gameEntity = as<GameEntity>(advance(self, -36));
    exe::GameEntity_Destruct(gameEntity, extra);
    if (arg1 & 1) exe::free(gameEntity);
    return gameEntity;
}

// 4E66A0
CameraPath* function_4E66A0(CameraPath* self, u32 arg1) {
    auto* cameraPath = advance(self, -36);
    exe::CameraPath_Destruct(cameraPath);
    if (arg1 & 1) exe::free(cameraPath);
    return cameraPath;
}

// 4E6820
s32 function_4E6820() {
    return 0;
}

// 4E7DD0
void SimpleArray_Destruct(SimpleArray* self) {
    self->field_0 = kText_N;
    const s32 value_C = self->field_C;
    if (value_C != 0) {
        exe::free(value_C);
        self->field_C = 0;
    }
    self->field_8 = 0;
    self->field_4 = 0;
}

// 4E7E20
void OwnedBuffer_Free(OwnedBuffer* self) {
    exe::free(self->field_0);
    self->field_0 = 0;
}

// 4E7E40
Object_8* function_4E7E40(Object_8* self, u32 arg1) {
    self->field_0 = kText_N;
    const s32 value_C = self->field_C;
    if (value_C != 0) {
        exe::free(value_C);
        self->field_C = 0;
    }
    self->field_4 = 0;
    self->field_8 = 0;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 4F13A0
bool function_4F13A0(u32, u32, u32) {
    return false;
}

// 4F13D0
Landscape* function_4F13D0(Landscape* self, u32 arg1) {
    auto* landscape = advance(self, -36);
    exe::Landscape_Destruct(landscape);
    if (arg1 & 1) exe::free(landscape);
    return landscape;
}

// ---- functions whose arguments come in registers
void enter_4E6620(Cpu& c) { enterPrivate(c, 1, [&] { return function_4E6620(incoming<NavPoint*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_4E6670(Cpu& c) { enterPrivate(c, 1, [&] { return function_4E6670(incoming<MovieCamPos*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_4E6590), "auto_mixed", "function_4E6590", GAME_MEMBER(function_4E6590)},
    {s32(game::exe::fn::shared::fn_4E6620), "auto_mixed", "function_4E6620", enter_4E6620},
    {EXE_ROW(fn::mixed::function_4E6650), "auto_mixed", "function_4E6650", GAME_MEMBER(function_4E6650)},
    {s32(game::exe::fn::shared::fn_4E6670), "auto_mixed", "function_4E6670", enter_4E6670},
    {EXE_ROW(fn::mixed::function_4E66A0), "auto_mixed", "function_4E66A0", GAME_MEMBER(function_4E66A0)},
    {EXE_ROW(fn::mixed::function_4E6820), "auto_mixed", "function_4E6820", GAME_STDCALL(function_4E6820)},
    {EXE_ROW(fn::mixed::SimpleArray_Destruct), "auto_mixed", "SimpleArray_Destruct", GAME_MEMBER(SimpleArray_Destruct)},
    {EXE_ROW(fn::mixed::OwnedBuffer_Free), "auto_mixed", "OwnedBuffer_Free", GAME_MEMBER(OwnedBuffer_Free)},
    {EXE_ROW(fn::mixed::function_4E7E40), "auto_mixed", "function_4E7E40", GAME_MEMBER(function_4E7E40)},
    {EXE_ROW(fn::mixed::function_4F13A0), "auto_mixed", "function_4F13A0", GAME_STDCALL(function_4F13A0)},
    {EXE_ROW(fn::mixed::function_4F13D0), "auto_mixed", "function_4F13D0", GAME_MEMBER(function_4F13D0)},
};
const bool installed = install(rows);
}  // namespace
}
