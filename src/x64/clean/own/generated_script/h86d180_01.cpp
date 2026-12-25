// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h86d180_calls.h"

namespace game::h86d180 {
namespace {
// 86D180
void setText(String& to, const char* text) {
    exe::NativeString_Resize(&to, text ? s32(std::strlen(text)) : 0, 0);
    if (to.characters) std::memcpy(to.characters.get(), text, u32(to.length));
}

template <class T, class Reserve> void append(List<T>& list, const T& value, Reserve reserve) {
    if (list.count == list.capacity) reserve(&list, std::max(list.capacity * 2, 1));
    const Ref<T> place{u32(list.items.address + list.count * sizeof(T))};
    if (place) *place.get() = value;                                      // no memory: the number is lost
    ++list.count;
}

// the water trail of a ship from its effect description
void EffectWaterTracer_ReadLua(EffectWaterTracer* self, LuaObject* from) {
    exe::EffectComponent_ReadLuaBase(self, from);
    self->texture = 0;
    self->texture2 = 0;
    self->spray = 0;
    Frame f{};
    const auto read = [&](u32 name, auto get) {
        const auto value = get(exe::LuaObject_GetByName(from, &f.now, name));
        exe::LuaObject_Destruct(&f.now);
        return value;
    };
    const auto flag = [&](u32 name) { return read(name, [](LuaObject* o) { return exe::LuaObject_GetBoolean(o); }); };
    const auto flagOrNo = [&](u32 name) { return read(name, [](LuaObject* o) { return exe::LuaReference_GetBooleanOrDefault(o, 0); }); };
    const auto number = [&](u32 name) { return read(name, [](LuaObject* o) { return exe::LuaObject_GetNumber(o); }); };
    const auto numberOr = [&](u32 name, float other) { return read(name, [=](LuaObject* o) { return exe::LuaReference_GetFloatOrDefault(o, other); }); };
    const auto isTable = [&](u32 name) { return read(name, [](LuaObject* o) { return exe::LuaObject_IsTable(o); }); };
    const auto readTexture = [&](String& to) {
        setText(to, exe::LuaObject_GetString(exe::LuaObject_GetByName(from, &f.now, &to == &self->textureFile ? kText_TextureFile : kText_TextureFile2)));
        exe::LuaObject_Destruct(&f.now);
        return callVirtual<s32>(g_renderer.get(), 25, {&to, 0});
    };
    const auto setCurve = [&](Ref<Curve>& to) {
        if (to) {
            letGo(to.get());
            to = {};
        }
        to = f.curve;
    };
    const auto readCurve = [&](Ref<Curve>& to, u32 mustExist, u32 name) {
        f.curve = {};
        if (isTable(mustExist)) {
            exe::LuaObject_GetByName(from, &f.now, name);
            exe::TracerParameterCurve_LoadLua(&f.now, &f.curve, f.timeScale);
            exe::LuaObject_Destruct(&f.now);
        }
        setCurve(to);
    };

    self->showForward = flag(kText_ShowForward);
    self->showBackwards = flag(kText_ShowBackwards);
    self->fitToWater = flag(kText_FitToWater);
    self->lifetime = numberOr(kText_Lifetime, 1.0f);
    f.timeScale = numberOr(kText_TimeScale, 1.0f);
    self->divisions = read(kText_Divisions, [](LuaObject* o) { return exe::LuaReference_GetIntegerOrDefault(o, 4); });
    self->lineDistance = numberOr(kText_LineDistance, 4.0f);
    self->lod = flagOrNo(kText_LOD);
    if (self->lod != 0) {
        f.curve.address = read(kText_FullLines, [](LuaObject* o) { return exe::LuaObject_GetInteger(o); });
        const s32 fullLines = f.curve.address;
        if (fullLines == 0) self->lod = 0;
        else self->lastFullLine = fullLines - 1;
    }
    self->textureRate = numberOr(kText_TextureRate, 0.066f);
    self->texture = readTexture(self->textureFile);
    if (read(kText_TextureFile2, [](LuaObject* o) { return exe::LuaObject_IsString(o); })) self->texture2 = readTexture(self->textureFile2);
    self->alphaScale = numberOr(kText_AlphaScale, 1.0f);
    f.alphaScaler = numberOr(kText_AlphaScaler, 1.0f);
    self->widthScale = numberOr(kText_WidthScale, 6.0f);
    self->widthScaler = numberOr(kText_WidthScaler, 1.0f);
    self->widthOffset = numberOr(kText_WidthOffset, 0.0f);
    self->boneLength = numberOr(kText_BoneLength, 6.0f);
    self->boneCount = std::max(s32(numberOr(kText_BoneCount, 25.0f)), 2);  // memreview: BADC70 makes 2 * bones - 2 points
    self->length = numberOr(kText_Length, 8.0f);
    self->heightScale = numberOr(kText_HeightScale, 1.0f);
    readCurve(self->alpha, kText_Alpha, kText_Alpha);
    readCurve(self->width, kText_Width, kText_Width);
    readCurve(self->heightX, kText_HeightX, kText_HeightX);
    readCurve(self->heightY, kText_HeightX, kText_HeightY);               // the original looks for HeightX here, too
    self->fadeIn = number(kText_FadeIn);
    self->startTime = number(kText_StartTime);
    self->startSpeed = number(kText_StartSpeed);
    self->stopTime = number(kText_StopTime);
    self->stopSpeed = number(kText_StopSpeed);
    self->localSpace = flagOrNo(kText_LocalSpace);
    self->widthWave = numberOr(kText_WidthWave, 0.0f);
    f.curve = {};
    exe::LuaObject_GetByName(from, &f.widthSpeed, kText_WidthSpeed);
    exe::TracerParameterCurve_LoadLua(&f.widthSpeed, &f.curve, 1.0f);
    setCurve(self->widthSpeed);
    self->headingLines = read(kText_HeadingLines, [](LuaObject* o) { return exe::LuaReference_GetIntegerOrDefault(o, 0); });
    self->headingLength = numberOr(kText_HeadingLength, 0.0f);
    self->divisions = std::max(self->divisions, 2u);
    if (double(0.1f) > self->lifetime) self->lifetime = 0.1f;
    if (double(0.1f) > self->lineDistance) self->lineDistance = 0.1f;

    const s32 segments = s32(s64(numberOr(kText_SegmentCount, 50.0f)));
    const float verticalPower = numberOr(kText_VertTessPower, 1.0f);
    const s32 horizontalDivisions = s32(s64(numberOr(kText_HorizDivisions, 5.0f)));
    const float horizontalPower = numberOr(kText_HorizTessPower, 0.0f);
    if (self->fitToWater == 1) {
        self->boneCount = 40;
        const float bone = float(self->length / 39.0);
        self->boneLength = 3.0f > bone ? 3.0f : bone;
    }
    self->heightScale = numberOr(kText_DisplacementScale, 0.1f);          // takes the place of HeightScale
    void* surface = allocate(80);
    self->surface = !surface ? 0 : exe::WaterTracerResource_Initialize(surface, self->boneCount, self->fitToWater != 0, self->localSpace, &self->width, &self->heightX, &self->heightY,
        segments, verticalPower, horizontalDivisions, horizontalPower, self->widthScaler, self->widthOffset, self->widthScale, self->heightScale, self->length, self->textureRate, f.alphaScaler);

    self->hasSpray = isTable(kText_WaterSpray);
    if (self->hasSpray) {
        exe::LuaObject_GetByName(from, &f.table, kText_WaterSpray);
        exe::LuaObject_Construct(&f.key);
        exe::LuaObject_Construct(&f.entry);
        const auto entryNumber = [&](s32 index) { return exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&f.entry, &f.first, index)); };
        const auto floats = [](auto* list, s32 count) { exe::FloatArray_Reserve(list, count); };
        const auto points = [](auto* list, s32 count) { exe::NativeQwordVector_Reserve(list, count); };
        for (exe::LuaObject_IterateFirst(&f.table, &f.key, &f.entry); !exe::LuaObject_IsUnbound(&f.key); exe::LuaObject_IterateNext(&f.table, &f.key, &f.entry)) {
            LuaObject* y = exe::LuaObject_GetByIndex(exe::LuaObject_GetByIndex(&f.entry, &f.first, 1), &f.second, 2);
            LuaObject* x = exe::LuaObject_GetByIndex(exe::LuaObject_GetByIndex(&f.entry, &f.third, 1), &f.now, 1);
            float valueX = exe::LuaObject_GetNumber(x);
            append(f.spray.first, {valueX, exe::LuaObject_GetNumber(y)}, points);
            for (LuaObject* used : {&f.now, &f.third, &f.second, &f.first}) exe::LuaObject_Destruct(used);

            y = exe::LuaObject_GetByIndex(exe::LuaObject_GetByIndex(&f.entry, &f.now, 2), &f.third, 2);
            x = exe::LuaObject_GetByIndex(exe::LuaObject_GetByIndex(&f.entry, &f.second, 2), &f.first, 1);
            valueX = exe::LuaObject_GetNumber(x);
            append(f.spray.second, {valueX, exe::LuaObject_GetNumber(y)}, points);
            for (LuaObject* used : {&f.first, &f.second, &f.third, &f.now}) exe::LuaObject_Destruct(used);

            append(f.spray.third, entryNumber(3), floats);
            exe::LuaObject_Destruct(&f.first);
            append(f.spray.fourth, entryNumber(4), floats);
            exe::LuaObject_Destruct(&f.first);
            append(f.spray.fifth, u32(exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(&f.entry, &f.first, 5))), [](auto* list, s32 count) { exe::NativeDwordVector_Reserve(list, count); });
            exe::LuaObject_Destruct(&f.first);
            append(f.spray.sixth, entryNumber(6), floats);
            exe::LuaObject_Destruct(&f.first);
        }
        void* spray = allocate(44);
        self->spray = !spray ? 0 : exe::WaterSprayResource_Construct(spray, &f.spray);
        exe::LuaObject_Destruct(&f.entry);
        exe::LuaObject_Destruct(&f.key);
        exe::LuaObject_Destruct(&f.table);
        exe::EffectWaterTracer_DestroyCurves(&f.spray, 0);
    }
    exe::LuaObject_Destruct(&f.widthSpeed);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::EffectWaterTracer_ReadLua), "auto_script", "EffectWaterTracer_ReadLua", GAME_MEMBER(EffectWaterTracer_ReadLua)},
};
const bool installed = install(rows);
}  // namespace
}
