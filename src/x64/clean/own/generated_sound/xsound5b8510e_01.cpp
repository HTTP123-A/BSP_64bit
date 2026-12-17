// xsound5b8510e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound5b8510e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound5b8510e {
namespace {
// 5B8510
void VoiceLine_CreateSubtitleWidgets(VoiceLine* self, s32 extra, s32* to) {
    auto* cloneSubtree = exe::GuiWidget_CloneSubtree(g_E198C4->field_A4->guiWidget_2C, 0);
    self->guiWidget_14.address = addressOf(cloneSubtree);
    callVirtual(cloneSubtree, 13 /* SetVisible */, {1});
    String string{};
    string.construct(pointer<char>(kText_Shortcut_Icon));
    auto* childByName = exe::GuiWidget_FindChildByName(self->guiWidget_14, &string, 1);
    auto* characters = string.characters.get();
    self->field_34.address = addressOf(childByName);
    if (characters) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    auto* child_A4 = g_E198C4->field_A4.get();
    if (*to != 0 && g_F88989 != 0) {
        callVirtual(child_A4->field_30.get(), 13, {1});
        callVirtual(child_A4->guiWidget_3C.get(), 13 /* SetVisible */, {1});
        callVirtual(child_A4->guiWidget_40.get(), 13 /* SetVisible */, {1});
        exe::GuiText_SetLocalisedSource(child_A4->guiText_34, extra, to, 1);
        exe::GuiText_SetLocalisedSource(child_A4->guiText_38, extra, to, 1);
        auto* guiText_34 = child_A4->guiText_34.get();
        const float x = guiText_34->width / 9.6e+02f;
        const float normalizedTextHeight = exe::TextContext_GetNormalizedTextHeight(guiText_34);
        auto* guiWidget_3C = child_A4->guiWidget_3C.get();
        string.length = bitsOf(normalizedTextHeight + 0.00833333333f);
        struct { Object_3 part; u8 rest[4]; } local_{};
        Object_3& local = local_.part;
        local.field_0 = x + 0.0625f;
        local.field_4 = floatOf(string.length);
        callVirtual(guiWidget_3C, 22 /* SetSize */, {&local});
        auto* guiWidget_3C2 = child_A4->guiWidget_3C.get();
        const float x2 = child_A4->guiText_34->width / 9.6e+02f * 0.5f + 0.029166667f;
        local.field_0 = x2;
        u32 local2[3]{};
        auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(guiWidget_3C2, local2);
        auto* guiWidget_40 = child_A4->guiWidget_40.get();
        const float x3 = resolvedPosition->y - 0.0f;
        string.length = bitsOf(resolvedPosition->z - 1.0f);
        Vec3 place{};
        place.x = resolvedPosition->x - local.field_0;
        place.y = x3;
        place.z = floatOf(string.length);
        exe::GuiWidget_SetResolvedPosition(guiWidget_40, &place);
    }
    else {
        callVirtual(child_A4->field_30.get(), 13, {0});
        callVirtual(child_A4->guiWidget_3C.get(), 13 /* SetVisible */, {0});
        callVirtual(child_A4->guiWidget_40.get(), 13 /* SetVisible */, {0});
        exe::GuiText_SetLocalisedCString(child_A4->guiText_34, extra, s32(game::exe::var::strings::empty), 1);
        exe::GuiText_SetLocalisedCString(child_A4->guiText_38, extra, s32(game::exe::var::strings::empty), 1);
    }
    auto* child_5C = g_E198C4->field_A4->field_5C.get();
    float x4{};
    if (!child_5C) {
        x4 = 0.0f;
    }
    else {
        bool leave = false;
        Object_10* child_8{};
        do {
            child_8 = child_5C->field_8.get();
            if (child_8->guiWidget_14) {
                leave = true;
                break;
            }
            child_5C = child_5C->field_0.get();
        } while (child_5C);
        if (!leave) {
            x4 = 0.0f;
        }
        else {
            auto* size = exe::GuiWidget_GetSize(child_8->guiWidget_14);
            x4 = size->field_4 + child_5C->field_8->field_28;
        }
    }
    self->field_28 = x4;
    auto* localPosition = exe::GuiWidget_GetLocalPosition(self->guiWidget_14);
    exe::GuiWidget_SetLocalXYAndBounds(self->guiWidget_14, *localPosition, x4);
    callVirtual(self->guiWidget_14.get(), 13 /* SetVisible */, {1});
    auto* child_A42 = g_E198C4->field_A4.get();
    const float x_80 = child_A42->field_80;
    const float x5 = float(child_A42->guiText_34->text) * child_A42->field_7C + x_80;
    self->field_24 = x5;
    self->field_20 = g_E198C4->field_A4->field_78;
    auto* child_A43 = g_E198C4->field_A4.get();
    child_A43->field_60 = 1;
    callVirtual(self->field_34.get(), 13, {(addressOf(child_A43) & 0xFFFFFF00u) | (self->field_2C != 0)});
}

// ---- functions whose arguments come in registers
void enter_5B8510(Cpu& c) { enterPrivate(c, 1, [&] { return VoiceLine_CreateSubtitleWidgets(incoming<VoiceLine*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_VoiceLine_CreateSubtitleWidgets), "auto_sound", "VoiceLine_CreateSubtitleWidgets", enter_5B8510},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005B8510 = &::game::xsound5b8510e::enter_5B8510; extern "C" void k3_005B8510(x32::Cpu& c) { k3a_005B8510(c); }   // K3 direct target (batch 6: adapter of this module)
