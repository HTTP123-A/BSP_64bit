// xsound5b8a00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound5b8a00e_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound5b8a00e {
namespace {
// 5B8A00
void VoicePanel_ResetRow(VoicePanel* self, s32 extra, s32 arg1) {
    checked::checkIndex<52>(advance(self, 0x90), arg1);
    String string{};
    string.construct(pointer<char>(game::exe::var::strings::empty));
    if (string.length != 0 && g_F88989 != 0) {
        callVirtual(self->field_30.get(), 13, {1});
        callVirtual(self->guiWidget_3C.get(), 13 /* SetVisible */, {1});
        callVirtual(self->guiWidget_40.get(), 13 /* SetVisible */, {1});
        exe::GuiText_SetLocalisedSource(self->guiText_34, extra, &string, 1);
        exe::GuiText_SetLocalisedSource(self->guiText_38, extra, &string, 1);
        auto* guiText_34 = self->guiText_34.get();
        const float x = guiText_34->width / 9.6e+02f;
        const float normalizedTextHeight = exe::TextContext_GetNormalizedTextHeight(guiText_34);
        auto* guiWidget_3C = self->guiWidget_3C.get();
        struct { Object_2 part; u8 rest[4]; } local_{};
        Object_2& local = local_.part;
        local.field_0 = x + 0.0625f;
        local.field_4 = normalizedTextHeight + 0.00833333333f;
        callVirtual(guiWidget_3C, 22 /* SetSize */, {&local});
        auto* guiWidget_3C2 = self->guiWidget_3C.get();
        const float x2 = self->guiText_34->width / 9.6e+02f * 0.5f + 0.029166667f;
        local.field_0 = x2;
        u32 local2[3]{};
        auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(guiWidget_3C2, local2);
        auto* guiWidget_40 = self->guiWidget_40.get();
        const float x3 = resolvedPosition->x - local.field_0;
        const float x4 = resolvedPosition->y - 0.0f;
        local.field_0 = resolvedPosition->z - 1.0f;
        Vec3 place{};
        place.x = x3;
        place.y = x4;
        place.z = local.field_0;
        exe::GuiWidget_SetResolvedPosition(guiWidget_40, &place);
    }
    else {
        callVirtual(self->field_30.get(), 13, {0});
        callVirtual(self->guiWidget_3C.get(), 13 /* SetVisible */, {0});
        callVirtual(self->guiWidget_40.get(), 13 /* SetVisible */, {0});
        exe::GuiText_SetLocalisedCString(self->guiText_34, extra, s32(game::exe::var::strings::empty), 1);
        exe::GuiText_SetLocalisedCString(self->guiText_38, extra, s32(game::exe::var::strings::empty), 1);
    }
    string.destroy();
}

// 5B8DD0
void function_5B8DD0(Object_6* self) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->field_4, value_8);
    const s32 value_4 = self->field_4;
    checked::checkIteratorRange(value_4, self->field_8);
    u32 local[2]{};
    exe::function_5B81B0(self, local, self, value_4, self, value_8);
}

// ---- functions whose arguments come in registers
void enter_5B8A00(Cpu& c) { enterPrivate(c, 1, [&] { return VoicePanel_ResetRow(incoming<VoicePanel*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::sound::BSP_VoicePanel_ResetRow), "auto_sound", "VoicePanel_ResetRow", enter_5B8A00},
    {EXE_ROW(fn::sound::fn_5B8DD0), "auto_sound", "function_5B8DD0", GAME_MEMBER(function_5B8DD0)},
};
extern "C" const x32::Fn k3a_005B8DD0 = GAME_MEMBER(function_5B8DD0); extern "C" void k3_005B8DD0(x32::Cpu& c) { k3a_005B8DD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005B8A00 = &::game::xsound5b8a00e::enter_5B8A00; extern "C" void k3_005B8A00(x32::Cpu& c) { k3a_005B8A00(c); }   // K3 direct target (batch 6: adapter of this module)
