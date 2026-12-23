// by hand: fix_network, 15.12.2026; the judge: proven
#include "renderer_draw_debug_sphere_records_calls.h"

namespace game::render_renderer_draw_debug_sphere_records {
namespace {
constexpr s32 kMostRenderEntries = 40000;

// a patch of the mod: the list of a frame has room for 40000 entries. Whoever comes later shares the one behind them, instead of writing over other memory
RenderEntry* takeRenderEntry() {
    auto* const list = &g_frameObjects->renderEntries;
    s32 count = list->count;
    while (count < kMostRenderEntries) {
        const s32 seen = _InterlockedCompareExchange(reinterpret_cast<WinLong*>(&list->count), count + 1, count);
        if (seen == count) return list->items.get() + count;
        count = seen;
    }
    return list->items.get() + kMostRenderEntries;
}

// B2BB90
// to polish: 118 places without a name, long
void Renderer_DrawDebugSphereRecords(Renderer* self) {
    const s32 value_4 = self->field_1D0C.field_4;
    struct { String part; u8 rest[180]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 64) = addressOf(self);
    if (value_4 == 0) return;
    if (!self->generatedModel_19E4) {
        exe::NativeString_Assign(advance(&string, 16), game::exe::var::text::debugshader_mshd);
        exe::NativeString_Assign(advance(&string, 8), game::exe::var::text::pf43cc_mvfm);
        exe::NativeString_Assign(&string, game::exe::var::text::DebugSpheres);
        self->generatedModel_19E4.address = addressOf(exe::D3D9Renderer_CreateGeneratedModel(&string, advance(&string, 8), advance(&string, 16), 3, 0, 0, 0));
        string.destroy();
        advance(&string, 8)->destroy();
        advance(&string, 16)->destroy();
        auto* generatedModel_19E4 = self->generatedModel_19E4.get();
        at<float>(&string, 120) = 1.0f;
        at<float>(&string, 124) = 0.0f;
        at<float>(&string, 128) = 0.0f;
        at<float>(&string, 132) = 0.0f;
        at<float>(&string, 136) = 0.0f;
        at<float>(&string, 140) = 1.0f;
        at<float>(&string, 144) = 0.0f;
        at<float>(&string, 148) = 0.0f;
        at<float>(&string, 152) = 0.0f;
        at<float>(&string, 156) = 0.0f;
        at<float>(&string, 160) = 1.0f;
        at<float>(&string, 164) = 0.0f;
        at<float>(&string, 168) = 0.0f;
        at<float>(&string, 172) = 0.0f;
        at<float>(&string, 176) = 0.0f;
        at<float>(&string, 180) = 1.0f;
        callVirtual(generatedModel_19E4, 14 /* SetLocalMatrix */, {advance(&string, 120)});
    }
    const s32 value_42 = self->field_1D0C.field_4;
    at<s32>(&string, 68) = 0;
    if (value_42 > 0) {
        at<s32>(&string, 36) = 0;
        float x{};
        float x2{};
        float x3{};
        s32 value{};
        float x4{};
        float x5{};
        float x6{};
        float x7{};
        float x8{};
        s32 value_43{};
        float x9{};
        float x10{};
        float x11{};
        float x12{};
        do {
            auto* child_0 = self->field_1D0C.field_0.get();
            const s32 value2 = at<s32>(&string, 36);
            Object_7* object = pointer<Object_7>(at<s32>(child_0, value2 + 20));
            auto* object2 = as<Object_6>(&child_0->items_0[value2]);
            const s32 value_198 = object->field_198;
            at<float>(&string, 48) = at<float>(child_0, value2);
            at<float>(&string, 52) = object2->field_4;
            at<float>(&string, 56) = object2->field_8;
            at<float>(&string, 60) = object2->field_C;
            if (value_198 == 0) {
                string.construct(pointer<char>(game::exe::var::text::debugshader_mshd));
                advance(&string, 8)->construct(pointer<char>(game::exe::var::text::pf43cc_mvfm));
                advance(&string, 16)->construct(pointer<char>(game::exe::var::text::DebugSpheres));
                auto* generatedModel = exe::D3D9Renderer_CreateGeneratedModel(advance(&string, 16), advance(&string, 8), &string, 3, 0, 0, 0);
                advance(&string, 16)->destroy();
                advance(&string, 8)->destroy();
                string.destroy();
                const s32 value3 = at<s32>(self->field_1D0C.field_0, at<s32>(&string, 36) + 16);
                auto* result = callVirtual<Object_8*>(exe::Geometry_GetVertexStream(exe::GeneratedModel_GetGeometry(generatedModel, 0), 0), 4, {38, 0, 0});
                s32* p{};
                if (value3 == 1365) {
                    at<u8>(&string, 34) = 0;
                    at<u8>(&string, 33) = 0;
                    at<u8>(&string, 32) = 255;
                    at<u8>(&string, 35) = 255;
                    p = as<s32>(advance(&string, 32));
                }
                else {
                    at<u8>(&string, 26) = 255;
                    at<u8>(&string, 25) = 0;
                    at<u8>(&string, 24) = 0;
                    at<u8>(&string, 27) = 255;
                    p = as<s32>(advance(&string, 24));
                }
                const s32 p2 = *p;
                const float x13 = at<float>(&string, 56);
                s32 value4 = 0;
                do {
                    x = float(value4) * 0.5235988f;
                    at<float>(&string, 44) = std::cos(x);
                    x9 = at<float>(&string, 44);
                    at<float>(&string, 80) = std::sin(x);
                    x12 = at<float>(&string, 80);
                    ++value4;
                    x3 = at<float>(&string, 60);
                    result->field_8 = x13;
                    result->field_C = p2;
                    result = advance(result, 16);
                    at<float>(&string, 84) = x12 * x3 + at<float>(&string, 48);
                    at<float>(&string, 88) = x3 * x9 + at<float>(&string, 52);
                    at<float>(result, -16) = at<float>(&string, 84);
                    at<float>(result, -12) = at<float>(&string, 88);
                } while (value4 < 13);
                const float x14 = at<float>(&string, 48);
                s32 value5 = 1;
                do {
                    x2 = float(value5) * 0.5235988f;
                    at<float>(&string, 40) = std::sin(x2);
                    x4 = at<float>(&string, 40);
                    at<float>(&string, 72) = std::cos(x2);
                    x7 = at<float>(&string, 72);
                    ++value5;
                    x5 = at<float>(&string, 60);
                    result->field_0 = x14;
                    result->field_C = p2;
                    result = advance(result, 16);
                    at<float>(&string, 100) = x7 * x5 + at<float>(&string, 52);
                    at<float>(&string, 104) = x5 * x4 + at<float>(&string, 56);
                    at<float>(result, -12) = at<float>(&string, 100);
                    at<float>(result, -8) = at<float>(&string, 104);
                } while (value5 < 13);
                const float x15 = at<float>(&string, 52);
                s32 value6 = 0;
                do {
                    x11 = float(value6) * 0.5235988f;
                    at<float>(&string, 28) = std::sin(x11);
                    x10 = at<float>(&string, 28);
                    at<float>(&string, 76) = std::cos(x11);
                    x6 = at<float>(&string, 76);
                    ++value6;
                    x8 = at<float>(&string, 60);
                    result->field_4 = x15;
                    result->field_C = p2;
                    result = advance(result, 16);
                    at<float>(&string, 108) = x6 * x8 + at<float>(&string, 48);
                    at<float>(&string, 116) = x8 * x10 + at<float>(&string, 56);
                    at<float>(result, -16) = at<float>(&string, 108);
                    at<float>(result, -8) = at<float>(&string, 116);
                } while (value6 < 13);
                callVirtual(exe::Geometry_GetVertexStream(exe::GeneratedModel_GetGeometry(generatedModel, 0), 0), 5);
                exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(generatedModel, 0), 0)->field_18 = 37;
                exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(generatedModel, 0), 0)->field_10 = 38;
                exe::ShaderConstants_GatherAndUploadSystemPrefix(0, object);
                RenderEntry* renderEntry = takeRenderEntry();
                auto* geometry = exe::GeneratedModel_GetGeometry(generatedModel, 0);
                exe::RenderEntry_Initialize(renderEntry, 0, exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(generatedModel, 0), 0), geometry, generatedModel, object, 1.0f, 0, 0);
                auto* element = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(generatedModel, 0), 0);
                callVirtual(element->field_20->field_7C->field_9C.get(), 2, {renderEntry});
                if (generatedModel) exe::Node_UnlinkAndRelease(generatedModel);
                self = pointer<Renderer>(at<s32>(&string, 64));
            }
            at<s32>(&string, 36) += 24;
            value = at<s32>(&string, 68) + 1;
            value_43 = self->field_1D0C.field_4;
            at<s32>(&string, 68) = value;
        } while (value < value_43);
    }
    auto* rendererRecords24 = &self->field_1D0C;
    if (self->field_1D14 < 0) exe::RendererRecords24_Reserve(rendererRecords24, 0);
    while (rendererRecords24->field_4 > 0) --rendererRecords24->field_4;
    rendererRecords24->field_4 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::drawBalls), "render_renderer_draw_debug_sphere_records", "Renderer_DrawDebugSphereRecords", GAME_MEMBER(Renderer_DrawDebugSphereRecords)},
};
const bool installed = install(rows);
}  // namespace
}
