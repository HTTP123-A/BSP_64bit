// effects_clouds_test.cpp - own/effects: clouds against the exe.
#include "effects_model_world.h"
#include "../../own/effects/cloud_puffs.h"
#include <map>

namespace effects {
namespace {
constexpr u32 kPuffTable = 0xD64940;
std::string floats(const void* from, int count) { std::string text; for (int i = 0; i < count; ++i) text += about(static_cast<const float*>(from)[i]); return text; }
Vec3 anyVector(Random& r, float size) { return {r.number(-size, size), r.number(-size, size), r.number(-size, size)}; }
Puff* newPuff(Random& r, s32 number) {
    auto* puff = fresh<Puff>();
    puff->table = kPuffTable; puff->users = 1; puff->number = number; puff->place = anyVector(r, 60); puff->angle = r.number(0, 6); puff->size = r.number(5, 40);
    for (float* f : {&puff->light[0], &puff->light[1], &puff->shade[0], &puff->shade[1]}) *f = r.number(0, 1);
    puff->opacity = static_cast<u8>(r.below(256));
    return puff;
}
std::string puffText(const Puff& p) { return say(" | %d %d: ", p.number, p.opacity) + floats(&p.place, 9); }
std::string kindText(const CloudKind& k) {
    if (CloudPuffs* owner = cloudKinds().of(addressOf(&k))) {                // the C++ side: the list lives in the owner (cloud_puffs.h); the exe's side keeps it in the shell
        std::string text = say("%d/%d ", static_cast<s32>(owner->puffs.size()), owner->room) + about(k.radius) + floats(&k.lowest, 6);
        for (const Puff* puff : owner->puffs) text += puffText(*puff);
        return text;
    }
    std::string text = say("%d/%d ", k.puffs.count, k.puffs.capacity) + about(k.radius) + floats(&k.lowest, 6);
    for (const Ref<Puff>& puff : k.puffs) text += puffText(*puff.get());
    return text;
}
void makePuff(Cpu& c) {
    if (argument(c, 1) == 9) { leaveStub(c, 4, 0); return; }
    auto* puff = fresh<Puff>();
    puff->number = static_cast<s32>(argument(c, 1)); puff->place = *x32::gp<Vec3>(argument(c, 2)); puff->angle = floatArgument(c, 3); puff->size = floatArgument(c, 4);
    leaveStub(c, 4, addressOf(puff));
}
void compareDistances(Cpu& c) {                                           // the game's answer is cut to a whole number: puffs less than 1 m apart count as equal. Ours sorts exactly
    const auto distance = [&c](int i) { return x32::gp<const Puff>(x32::m32(argument(c, i)))->distance; };
    const float a = distance(1), b = distance(2);
    leaveStub(c, 0, static_cast<u32>((b > a) - (b < a)));                 // __cdecl
}
CloudKind* newKind(Run& run, Random& r, s32 count) {
    static const bool isSet = x32::set_fn(0xBC2FE0, compareDistances, "compare distances");
    (void)isSet;
    bsp_owners_reset();                                                       // an owner left at this address by the case before is not this kind's
    auto* kind = fresh<CloudKind>();
    kind->puffs.capacity = count + static_cast<s32>(r.below(2));
    kind->puffs.count = count;
    if (kind->puffs.capacity) kind->puffs.items.address = run.prepare(0xBF55BE, 0, {static_cast<u32>(kind->puffs.capacity) * 4});
    for (s32 i = 0; i < count; ++i) kind->puffs[i].address = addressOf(newPuff(r, i));
    kind->radius = r.number(20, 150);
    kind->lowest = {-60, r.number(-60, -1), -60}; kind->highest = {60, r.number(1, 60), 60};
    auto* factory = fresh<u32>(1);
    factory[0] = noteTable({{3, makePuff}});
    global<u32>(::game::exe::var::effects::puffFactory) = addressOf(factory);
    return kind;
}
std::map<u32, std::string> shown;                                         // the exe sets it twice, only the last one counts
PuffCorner* corners;
u16* indices;
void openCorners(Cpu& c) { notesOfCase += say("open %d %d %d; ", argument(c, 1), argument(c, 2), argument(c, 3)); leaveStub(c, 3, addressOf(corners)); }
void openIndices(Cpu& c) { notesOfCase += say("indices %d %d %d; ", argument(c, 1), argument(c, 2), argument(c, 3)); leaveStub(c, 3, addressOf(indices)); }
void close(Cpu& c) { notesOfCase += "close; "; leaveStub(c, 0, 0); }
void notePlace(Cpu& c) { notesOfCase += "place " + show(*x32::gp<Vec3>(argument(c, 1))); leaveStub(c, 1, 0); }
void noteSort(Cpu& c) { notesOfCase += say("sort %X; ", argument(c, 1)); leaveStub(c, 1, 0); }
Vec3 sphere[2];
void giveSphere(Cpu& c) { leaveStub(c, 0, 0x5500); }
u32 cornerBuffer() { auto* b = fresh<u32>(1); b[0] = noteTable({{4, openCorners}, {5, close}}); return addressOf(b); }
u32 indexBuffer() { auto* b = fresh<u32>(1); b[0] = noteTable({{3, openIndices}, {4, close}}); return addressOf(b); }

void puffs() {
    closeness = 2e-5f;
    check("sortPuffs", 0xBC3430, 60, [](Run& run, Random& r) { auto* k = newKind(run, r, r.below(12)); auto* way = fresh<Vec3>(); *way = r.chance(10) ? Vec3{0, 0, 0} : anyVector(r, 1); run(0xBC3430, k, {way}); return kindText(*k); });
    check("computeLight", 0xBC3930, 80, [](Run& run, Random& r) {
        ModelWorld w(run, r);
        auto* k = newKind(run, r, 1 + r.below(12)); auto *way = fresh<Vec3>(), *bright = fresh<Vec3>();
        *way = r.chance(30) ? Vec3{0, r.chance(50) ? 1.0f : -1.0f, 0} : unit(anyVector(r, 1));
        run(0xBC3930, k, {r.below(2), way, r.number(0, 0.8f), r.number(0.5f, 3), bright});
        return kindText(*k) + about(bright->x);
    });
    check("addPuff", 0xBC3EF0, 120, [](Run& run, Random& r) { auto* k = newKind(run, r, r.below(12)); auto* place = fresh<Vec3>(); *place = anyVector(r, 100); run(0xBC3EF0, k, {place, r.number(0, 6), r.number(2, 30)}); return kindText(*k); });
    check("scatterPuffs", 0xBC40F0, 40, [](Run& run, Random& r) { ModelWorld w(run, r); auto* k = newKind(run, r, r.below(3)); auto* place = fresh<Vec3>(); *place = anyVector(r, 100); run(0xBC40F0, k, {place, 10.0f, 80.0f, r.number(-1, 8), r.number(2, 30)}); return kindText(*k); });
    check("writePuff", 0xBC64C0, 40, [](Run& run, Random& r) {
        auto* to = fresh<PuffCorner>(4);
        run(0xBC64C0, newPuff(r, 1), {to, 0, 0});
        std::string text;
        for (int i = 0; i < 4; ++i) text += floats(&to[i].place, 3) + say("%X ", to[i].colour) + floats(&to[i].x, 4);
        return text;
    });
}

// ---- clouds
struct CloudWorld {
    Cloud* cloud; CloudKind* kind; Sky* sky; SceneNode* camera; u32* part;
    CloudWorld(Run& run, Random& r) {
        static const bool isSet = x32::set_fn(::game::exe::fn::node::setVisibility, [](Cpu& c) { shown[c.ecx] = about(floatArgument(c, 1)) + say("%d; ", argument(c, 2) & 0xFF); leaveStub(c, 2, 0); }, "show")
            && x32::set_fn(::game::exe::fn::effects::geometry, [](Cpu& c) { leaveStub(c, 1, x32::m32(c.ecx + 0x148)); }, "geometry") && x32::set_fn(::game::exe::fn::effects::part, [](Cpu& c) { leaveStub(c, 1, x32::m32(c.ecx + 0x64)); }, "part")
            && x32::set_fn(::game::exe::fn::effects::mapShadow, [](Cpu& c) { leaveStub(c, 0, 0x4D0); }, "map shadow") && x32::set_fn(::game::exe::fn::effects::shipShadow, [](Cpu& c) { leaveStub(c, 0, 0x5D0); }, "ship shadow")
            && x32::set_fn(0xB17E10, [](Cpu& c) { notesOfCase += show(*nameArgument(c, 1)) + say("%X x%d %d: ", argument(c, 2), argument(c, 3), argument(c, 4)) + floats(x32::gp<void>(argument(c, 2)), static_cast<int>(argument(c, 3))); leaveStub(c, 4, 0); }, "material value")
            && x32::set_fn(::game::exe::fn::material::setTextureSlot, [](Cpu& c) { notesOfCase += say("texture %d %X; ", argument(c, 1), argument(c, 2)); leaveStub(c, 2, 0); }, "texture")
            && x32::set_fn(::game::exe::fn::effects::isInView, [](Cpu& c) { notesOfCase += say("view %X; ", argument(c, 1)); leaveStub(c, 1, x32::m32(c.ecx + 0x148)); }, "view");
        (void)isSet;
        shown.clear();
        ModelWorld w(run, r);
        kind = newKind(run, r, 1 + r.below(5));
        sky = fresh<Sky>();
        setRef(kind->sky, sky);
        setRef(sky->atmosphere, fresh<Atmosphere>());
        sky->atmosphere->wind = anyVector(r, 1); sky->atmosphere->windSpeed = r.number(0, 2);
        setRef(sky->sun, fresh<SunLight>());
        sky->sun->direction = r.chance(20) ? Vec3{0, 1, 0} : anyVector(r, 1);
        for (float* f = &sky->shadowColour.red; f <= &sky->sunColour.alpha; ++f) *f = r.number(0, 1);
        sky->isShown = r.chance(80); sky->hasWind = r.chance(70);
        for (int i = 0; i < 3; ++i) sky->axes[i] = anyVector(r, 1);
        for (u32 a = 0x1090970; a < 0x10909A0; a += 4) global<float>(a) = r.number(0, 2);
        global<float>(0x1090904) = r.number(0.5f, 3); global<float>(0x1090908) = r.number(0, 0.8f);
        cloud = newCloud(r, w);
        camera = fresh<SceneNode>(2);
        camera->worldMatrix = w.matrix();
        camera->flags = 2;
        x32::m32(addressOf(camera) + 0x148) = r.below(3);
        const float distance = r.chance(20) ? r.number(0, 150) : r.chance(50) ? r.number(1900, 2900) : r.number(2300, 4000);
        camera->worldMatrix.place.v = cloud->worldMatrix.place.v + unit(anyVector(r, 1)) * distance;
        corners = fresh<PuffCorner>(64);
        indices = fresh<u16>(128);
    }
    Cloud* newCloud(Random& r, ModelWorld& w) {
        auto* made = fresh<Cloud>();
        made->table = noteTable({{12, notePlace}, {18, giveSphere}, {23, noteSort}});
        made->worldMatrix = w.matrix();
        made->flags = 2;
        setRef(made->kind, kind);
        auto* material = fresh<u32>(0x40);
        material[3] = addressOf(sky);
        part = fresh<u32>(0x20);
        part[8] = addressOf(material);
        auto* geometry = fresh<u32>(0x20);
        geometry[0x60 / 4] = indexBuffer();
        geometry[0x64 / 4] = addressOf(part);
        x32::m32(addressOf(made) + 0x148) = addressOf(geometry);
        made->corners.address = cornerBuffer();
        made->hasLight = r.chance(70);
        made->drifted = r.chance(40) ? Vec3{0, 0, 0} : anyVector(r, 1500);
        made->opacity = r.number(0, 1);
        made->movesWithWind = r.chance(70);
        made->lastFront = anyVector(r, 1);
        for (int i = 0; i < 4; ++i) { made->scale[i] = r.number(0, 1); made->alpha[i] = r.number(0, 1); }
        reinterpret_cast<float*>(made)[0xAC / 4] = r.chance(10) ? 0.0f : r.number(-0.2f, 1.2f);
        return made;
    }
    std::string text() const {
        std::string all = kindText(*kind) + floats(&cloud->lastCamera, 6) + floats(cloud->brightness, 2) + say("%d ", cloud->hasLight) + show(cloud->drifted) + floats(x32::gp<void>(0x1090924), 19) + " | " + notesOfCase + floats(corners, 0);
        for (const auto& [node, value] : shown) all += say("show %X ", node) + value;
        for (int i = 0; i < 20; ++i) all += floats(&corners[i].place, 3) + say("%X ", corners[i].colour);
        for (int i = 0; i < 36; ++i) all += say("%d ", indices[i]);
        return all;
    }
};
void clouds() {
    closeness = 2e-5f;
    check("lightCloud", 0xBBE640, 30, [](Run& run, Random& r) { CloudWorld w(run, r); run(0xBBE640, w.cloud); return w.text(); });
    check("stepCloud", 0xBBE8B0, 200, [](Run& run, Random& r) { CloudWorld w(run, r); run(0xBBE8B0, w.cloud, {w.camera, 0, 0, 1.0f, r.number(0, 0.2f), r.number(0, 0.2f)}); return w.text(); });
    check("sortForCamera", 0xBC4D20, 100, [](Run& run, Random& r) { CloudWorld w(run, r); run(0xBC4D20, w.cloud, {w.camera}); return w.text(); });
    check("stepSky", 0xBBD310, 80, [](Run& run, Random& r) {
        CloudWorld w(run, r);
        w.sky->nodes.address = 0x3030;
        w.sky->clouds.items.address = addressOf(fresh<u32>(3));
        w.sky->clouds.capacity = 3;
        w.sky->clouds.count = r.below(3);
        for (int i = 0; i < w.sky->clouds.count; ++i) w.sky->clouds[i].address = addressOf(w.cloud);
        if (r.chance(15)) w.sky->axes[1] = w.sky->axes[2] = w.camera->worldMatrix.front.v;
        run(0xBBD310, w.sky, {w.camera, r.number(0, 0.1f)});
        return w.text() + floats(&w.sky->axes[1], 7) + say("%d", w.sky->unknown90);
    });
}
Group g1("weather_puffs", puffs), g2("weather_clouds", clouds);
}  // namespace
}  // namespace effects
