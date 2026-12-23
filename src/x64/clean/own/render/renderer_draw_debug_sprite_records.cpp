// by hand: fix_network, 15.12.2026; the judge: proven
#include "renderer_draw_debug_sprite_records_calls.h"

namespace game::render_renderer_draw_debug_sprite_records {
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

// B2B580
// to polish: 106 places without a name, long
void Renderer_DrawDebugSpriteRecords(Renderer* self) {
    struct { String part; u8 rest[84]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 16) = 0;
    if (self->field_1D18.field_4 == 0) return;
    if (!self->generatedModel_19E8) {
        exe::NativeString_Assign(&string, game::exe::var::text::debugshader_mshd);
        exe::NativeString_Assign(advance(&string, 8), game::exe::var::text::pf43cc_mvfm);
        exe::NativeString_Assign(advance(&string, 20), game::exe::var::text::n2DSprites);
        self->generatedModel_19E8.address = addressOf(exe::D3D9Renderer_CreateGeneratedModel(advance(&string, 20), advance(&string, 8), &string, 4, 0, 0, 0));
        advance(&string, 20)->destroy();
        advance(&string, 8)->destroy();
        string.destroy();
        auto* generatedModel_19E8 = self->generatedModel_19E8.get();
        at<float>(&string, 28) = 1.0f;
        at<float>(&string, 32) = 0.0f;
        at<float>(&string, 36) = 0.0f;
        at<float>(&string, 40) = 0.0f;
        at<float>(&string, 44) = 0.0f;
        at<float>(&string, 48) = 1.0f;
        at<float>(&string, 52) = 0.0f;
        at<float>(&string, 56) = 0.0f;
        at<float>(&string, 60) = 0.0f;
        at<float>(&string, 64) = 0.0f;
        at<float>(&string, 68) = 1.0f;
        at<float>(&string, 72) = 0.0f;
        at<float>(&string, 76) = 0.0f;
        at<float>(&string, 80) = 0.0f;
        at<float>(&string, 84) = 0.0f;
        at<float>(&string, 88) = 1.0f;
        callVirtual(generatedModel_19E8, 14 /* SetLocalMatrix */, {advance(&string, 28)});
    }
    auto* generatedModel_19E82 = self->generatedModel_19E8.get();
    Camera* camera = pointer<Camera>(self->field_1D18.field_4 * 6);
    at<s32>(&string, 20) = addressOf(camera);
    auto* result = callVirtual<Object_6*>(exe::Geometry_GetVertexStream(exe::GeneratedModel_GetGeometry(generatedModel_19E82, 0), 0), 4, {camera, 0, 0});
    const s32 value_4 = self->field_1D18.field_4;
    at<s32>(&string, 8) = 0;
    if (value_4 > 0) {
        auto* object = as<Object_9>(advance(result, 24));
        s32 value = 0;
        s32 value_42{};
        s32 value2{};
        do {
            auto* child_0 = self->field_1D18.field_0.get();
            auto* object2 = as<Object_11>(&child_0->items_0[value]);
            result += 24;
            object += 24;
            const float x = at<float>(child_0, value + 4) * 2.0f - 1.0f;
            const float x2 = (1.0f - object2->field_8) * 2.0f - 1.0f;
            const float x3 = object2->field_C * 2.0f + x;
            const float x_10 = object2->field_10;
            at<float>(object, -112) = 0.5f;
            string.length = bitsOf(x2 - x_10 * 2.0f);
            at<float>(result, -96) = x;
            const float length2 = floatOf(string.length);
            at<float>(object, -116) = length2;
            at<float>(object, -104) = x;
            at<float>(object, -100) = x2;
            at<float>(object, -96) = 0.5f;
            at<float>(object, -88) = x3;
            at<float>(object, -80) = 0.5f;
            at<float>(object, -84) = length2;
            at<float>(object, -72) = x3;
            at<float>(object, -68) = x2;
            at<float>(object, -64) = 0.5f;
            at<float>(object, -56) = x3;
            at<float>(object, -52) = floatOf(string.length);
            at<float>(object, -48) = 0.5f;
            at<float>(object, -40) = x;
            at<float>(object, -36) = x2;
            at<float>(object, -32) = 0.5f;
            at<s32>(object, -108) = at<s32>(self->field_1D18.field_0, value + 20);
            at<s32>(object, -92) = at<s32>(self->field_1D18.field_0, value + 20);
            at<s32>(object, -76) = at<s32>(self->field_1D18.field_0, value + 20);
            at<s32>(object, -60) = at<s32>(self->field_1D18.field_0, value + 20);
            at<s32>(object, -44) = at<s32>(self->field_1D18.field_0, value + 20);
            at<s32>(object, -28) = at<s32>(self->field_1D18.field_0, value + 20);
            auto* child_02 = self->field_1D18.field_0.get();
            const s32 value3 = at<s32>(child_02, value);
            auto* p = as<s32>(&child_02->items_0[value]);
            string.length = value3;
            if (value3 != 0) {
                if (call<s32>(imported(game::exe::var::imports::interlockedDecrement), 0, {value3 + 4}) == 0) callVirtual(pointer<void>(string.length), 0);
                *p = 0;
            }
            value2 = at<s32>(&string, 8) + 1;
            value += 40;
            value_42 = self->field_1D18.field_4;
            at<s32>(&string, 8) = value2;
        } while (value2 < value_42);
        camera = pointer<Camera>(at<s32>(&string, 20));
    }
    callVirtual(exe::Geometry_GetVertexStream(exe::GeneratedModel_GetGeometry(self->generatedModel_19E8, 0), 0), 5);
    const s32 value_43 = self->field_1D18.field_4;
    exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->generatedModel_19E8, 0), 0)->field_18 = value_43 * 2;
    exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->generatedModel_19E8, 0), 0)->camera_10.address = addressOf(camera);
    auto* allocateStaticRawSlot = exe::CameraPool_AllocateStaticRawSlot();
    at<s32>(&string, 20) = addressOf(allocateStaticRawSlot);
    Camera* construct{};
    if (!allocateStaticRawSlot) {
        construct = nullptr;
    }
    else {
        advance(&string, 8)->construct(pointer<char>(game::exe::var::text::n2dSpriteCamera));
        at<s32>(&string, 16) = 1;
        construct = exe::Camera_Construct(allocateStaticRawSlot, advance(&string, 8));
    }
    if (at<u8>(&string, 16) & 1) advance(&string, 8)->destroy();
    at<float>(&string, 28) = 1.0f;
    at<float>(&string, 32) = 0.0f;
    at<float>(&string, 36) = 0.0f;
    at<float>(&string, 40) = 0.0f;
    at<float>(&string, 44) = 0.0f;
    at<float>(&string, 48) = 1.0f;
    at<float>(&string, 52) = 0.0f;
    at<float>(&string, 56) = 0.0f;
    at<float>(&string, 60) = 0.0f;
    at<float>(&string, 64) = 0.0f;
    at<float>(&string, 68) = 1.0f;
    at<float>(&string, 72) = 0.0f;
    at<float>(&string, 76) = 0.0f;
    at<float>(&string, 80) = 0.0f;
    at<float>(&string, 84) = 0.0f;
    at<float>(&string, 88) = 1.0f;
    exe::Camera_SetViewMatrix(construct, advance(&string, 28));
    at<float>(&string, 28) = 1.0f;
    at<float>(&string, 32) = 0.0f;
    at<float>(&string, 36) = 0.0f;
    at<float>(&string, 40) = 0.0f;
    at<float>(&string, 44) = 0.0f;
    at<float>(&string, 48) = 1.0f;
    at<float>(&string, 52) = 0.0f;
    at<float>(&string, 56) = 0.0f;
    at<float>(&string, 60) = 0.0f;
    at<float>(&string, 64) = 0.0f;
    at<float>(&string, 68) = 1.0f;
    at<float>(&string, 72) = 0.0f;
    at<float>(&string, 76) = 0.0f;
    at<float>(&string, 80) = 0.0f;
    at<float>(&string, 84) = 0.0f;
    at<float>(&string, 88) = 1.0f;
    exe::Camera_SetProjectionMatrix(construct, advance(&string, 28));
    exe::ShaderConstants_GatherAndUploadSystemPrefix(0, construct);
    RenderEntry* renderEntry = takeRenderEntry();
    auto* generatedModel_19E83 = self->generatedModel_19E8.get();
    auto* geometry = exe::GeneratedModel_GetGeometry(generatedModel_19E83, 0);
    exe::RenderEntry_Initialize(renderEntry, 0, exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->generatedModel_19E8, 0), 0), geometry, generatedModel_19E83, construct, 1.0f, 0, 0);
    auto* element = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->generatedModel_19E8, 0), 0);
    callVirtual(element->field_20->field_7C->field_9C.get(), 2, {renderEntry});
    if (construct) exe::Node_UnlinkAndRelease(construct);
    auto* rendererRecords40 = &self->field_1D18;
    if (rendererRecords40->field_8 < 0) exe::RendererRecords40_Reserve(rendererRecords40, 0);
    while (rendererRecords40->field_4 > 0) --rendererRecords40->field_4;
    rendererRecords40->field_4 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::drawSprites), "render_renderer_draw_debug_sprite_records", "Renderer_DrawDebugSpriteRecords", GAME_MEMBER(Renderer_DrawDebugSpriteRecords)},
};
const bool installed = install(rows);
}  // namespace
}
