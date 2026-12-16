// effects_library_test.cpp - own/effects: the Lua table "Effects" (read by the Lua library in the exe), the loaded particle files, and the beginning of tracers.
#include "effects_model_world.h"
#include "../../own/effects/effect_parts.h"

namespace effects {
namespace {
u32& m32(u32 a) { return x32::m32(a); }
// ---- a Lua state with a table of effects
namespace lua {
enum { kNewState = 0xA6A260, kLoadText = 0xA6A190, kCall = 0xA680E0, kTop = 0xA673D0, kSetTop = 0xA673E0, kUseState = 0xB66C00, kTextOf = 0xB662B0, kAtName = 0xB67800, kEnd = 0xB67700 };
constexpr u32 kLibraries[] = {0xA67210, 0xA61C50, 0xA63910, 0xA66010, 0xA64190};
}
const char* const kTypes[] = {"Particle", "tracer", "WaterTracer", "Shake", "Flare", "ThunderStorm", "Waterdrops", "ConstRumble", "SlopeRumble", "SquareRumble", "Light", "Splash", "Sound", "nonsense"};
constexpr s32 kMostEffects = 9;
std::string effectsText(Random& r) {
    std::string text = "Effects = {\n";
    for (int i = 1; i <= kMostEffects; ++i) {
        if (r.chance(20)) continue;
        if (r.chance(8)) { text += say("[%d] = 5,\n", i); continue; }
        text += say("[%d] = { %s Comment = 'x', ", i, say("Name = 'effect%c%d',", r.chance(50) ? 'A' : 'a', r.below(6)).c_str());                // without a name the game reads address 0
        for (int part = r.below(5); part > 0; --part)
            text += say("%s { Type = '%s' %s }, ", r.chance(50) ? say("part%d = ", part).c_str() : "", kTypes[r.below(14)], r.chance(30) ? ", Platform = false" : r.chance(30) ? ", Platform = true" : r.chance(20) ? ", Platform = 'PC'" : "");
        text += "},\n";
    }
    return text + "other = { Name = 'nobody' } }";
}
void readPart(Cpu& c) {                                                   // what the part reads from its own table is tested elsewhere
    u32 value[5]{};
    Cpu kept = c;
    call(lua::kAtName, x32::gp<void>(argument(c, 1)), {value, "Type"});
    const char* type = call<const char*>(lua::kTextOf, value);
    notesOfCase += say("read %X as %s; ", m32(kept.ecx), type ? type : "-");
    call(lua::kEnd, value);
    c = kept;
    leaveStub(c, 1, 0);
}

struct LuaWorld {
    u8* game;
    LuaWorld(Run& run, Random& r) {
        ModelWorld w(run, r);
        game = fresh<u8>(0x2000);
        global<u32>(::game::exe::var::theGame) = addressOf(game);
        global<u32>(0xF8767C) = global<u32>(0xF87678) = global<u32>(0xF87674) = 0;
        static const bool isSet = [] {
            for (u32 table : {0xD0D5B4u, 0xD0D590u, 0xD0D5D4u, 0xD0D5F4u, 0xD0D614u, 0xD0DA38u, 0xD0D634u, 0xD0D76Cu, 0xD0D78Cu, 0xD0D7ACu, 0xD0D654u, 0xD0D674u, 0xD0DA18u}) x32::set_fn(m32(table + 5 * 4), readPart, "read part");
            return true;
        }();
        (void)isSet;
        const u32 state = callRegisters(lua::kNewState, 0, 0);
        for (u32 library : lua::kLibraries) { const u32 top = callRegisters(lua::kTop, state, 0); callRegisters(library, state, 0); callRegisters(lua::kSetTop, state, top); }
        call(lua::kUseState, game + 0x1A0C, {state});
        const std::string script = effectsText(r);
        u32 failed = callRegisters(lua::kLoadText, state, addressOf(std::strcpy(fresh<char>(static_cast<s32>(script.size()) + 1), script.c_str())));
        if (!failed) failed = callRegisters(lua::kCall, state, 0, {0, 0});
        if (failed) std::printf("Lua refuses %s\n", script.c_str());
    }
};
std::string showKind(const EffectKind* kind) {
    if (!kind) return "none ";
    std::string text = say("\n%d x%d ", kind->number, kind->users) + show(kind->name);
    for (const auto& part : kind->parts) text += say("%X x%d %d ", part->table, part->users, part->atStart) + show(part->name);
    return text;
}
struct Kinds { u32 table, allocator; Ref<u32> head; s32 count; };
void library() {
    check("effectKind", 0x8700E0, 60, [](Run& run, Random& r) {
        LuaWorld w(run, r);
        auto* all = fresh<Kinds>();
        run.prepare(0x870370, all);
        std::string text;
        auto* out = fresh<Ref<EffectKind>>();
        for (int i = 0; i < 6; ++i) {
            const s32 number = r.below(kMostEffects + 3);
            run(0x8700E0, all, {out, number, 0});
            text += say("%d: ", number) + showKind(out->get()) + say(" %d\n", all->count);
        }
        return text + notesOfCase;
    });
    check("surelyEffectKind", 0x8700E0, 10, [](Run& run, Random& r) {
        LuaWorld w(run, r);
        auto* all = fresh<Kinds>();
        run.prepare(0x870370, all);
        auto* out = fresh<Ref<EffectKind>>();
        run.prepare(0x8700E0, all, {out, 3, 0});
        if (!out->address) return std::string();                          // the game wants it to be there
        run(0x8700E0, all, {out, 3, 1});
        return showKind(out->get()) + notesOfCase;
    });
    for (const u32 f : {0x8700E0u, 0x870CD0u, 0x871B50u, 0x871BA0u, 0x871A90u, 0x871750u})                                        // 10,000 calls in a row: the stack of Lua and the users stay as they are
        check("many lookups", f, 1, [f](Run& run, Random& r) {
            LuaWorld w(run, r);
            static Kinds* all;
            all = fresh<Kinds>();
            x32::set_fn(::game::exe::fn::effects::effectKinds, [](Cpu& c) { leaveStub(c, 0, addressOf(all)); }, "kinds");
            run.prepare(0x870370, all);
            const u32 state = m32(addressOf(w.game) + 0x1A0C + 4), before = callRegisters(lua::kTop, state, 0);
            auto *out = fresh<Ref<EffectKind>>(), *held = fresh<Ref<EffectKind>>(kMostEffects + 1);
            for (int i = 1; i <= kMostEffects; i += 2) run.prepare(0x8700E0, all, {held + i, i, 0});                                 // some stay loaded, the others are read from Lua again and again
            const u32 loadedBefore = static_cast<u32>(all->count);
            const String* names[7];
            for (int i = 0; i < 7; ++i) names[i] = newText(say("effecta%d", i).c_str());
            u64 sum = 0;
            for (int i = 0; i < 10000; ++i) {
                const s32 number = 1 + i % kMostEffects;
                out->address = 0;
                switch (f) {
                case 0x8700E0: run(f, all, {out, number, 0}); break;
                case 0x870CD0: run(f, out, {0}, number); break;
                case 0x871B50: run(f, all, {out, names[i % 7], 0}); break;
                case 0x871BA0: run(f, out, {0}, names[i % 7]); break;
                case 0x871A90: sum += run(f, names[i % 7]); continue;
                default: sum += run(f, 0, {names[i % 7]}); continue;
                }
                if (EffectKind* kind = out->get()) {
                    sum += static_cast<u32>(kind->number * 31 + kind->users);
                    if (--kind->users == 0) { for (auto& part : kind->parts) part->users += 5; run.prepare(0x870D00, kind); }
                }
            }
            std::string text = say("Lua %d higher, %d kinds more, sum %llu: ", callRegisters(lua::kTop, state, 0) - before, all->count - loadedBefore, static_cast<unsigned long long>(sum));
            for (int i = 1; i <= kMostEffects; i += 2) text += say("%d ", held[i] ? held[i]->users : -1);
            return text;
        });
    check("withoutTable", 0x8700E0, 5, [](Run& run, Random& r) {          // ours only: the exe stops the program there
        LuaWorld w(run, r);
        auto* all = fresh<Kinds>();
        run.prepare(0x870370, all);
        auto *held = fresh<Ref<EffectKind>>(), *out = fresh<Ref<EffectKind>>();
        s32 loaded = 0;
        while (++loaded <= kMostEffects) { run.prepare(0x8700E0, all, {held, loaded, 0}); if (held->address) break; }
        if (!held->address) return std::string();
        const u32 state = m32(addressOf(w.game) + 0x1A0C + 4);
        if (callRegisters(lua::kLoadText, state, addressOf(std::strcpy(fresh<char>(16), "Effects=nil")))) return std::string("not loaded");
        callRegisters(lua::kCall, state, 0, {0, 0});
        out->address = 5;
        run(0x8700E0, all, {out, loaded, 1});
        std::string text = say("%d x%d ", out->address == held->address, held->get()->users);
        out->address = 5;
        run(0x8700E0, all, {out, run.own ? loaded + 20 : 0, 1});       // the exe gets number 0: no effect, too
        return text + say("%X", out->address);
    });
    check("destroyEffectKind", 0x870D00, 20, [](Run& run, Random& r) {
        LuaWorld w(run, r);
        static Kinds* all;
        all = fresh<Kinds>();
        x32::set_fn(::game::exe::fn::effects::effectKinds, [](Cpu& c) { leaveStub(c, 0, addressOf(all)); }, "kinds");
        run.prepare(0x870370, all);
        auto* out = fresh<Ref<EffectKind>>();
        EffectKind* last = nullptr;
        for (int i = 1; i <= kMostEffects; ++i) { run.prepare(0x8700E0, all, {out, i, 0}); if (out->address && r.chance(60)) last = out->get(); }
        if (!last) return std::string();
        for (auto& part : last->parts) part->users += 5;
        run(0x870D00, last);
        std::string text = say("%d left %X %d ", all->count, last->table, last->parts.count);
        for (auto& item : *reinterpret_cast<Tree<Ref<u32>[2]>*>(&all->allocator)) text += say("%d ", item[0].address);
        return text;
    });
    check("constructKinds", 0x870370, 1, [](Run& run, Random&) { auto* all = fresh<Kinds>(); run(0x870370, all); return say("%X %d %d", all->table, all->count, m32(all->head.address) == all->head.address); });
    check("destroyKinds", 0x86FE20, 5, [](Run& run, Random& r) {
        LuaWorld w(run, r);
        auto* all = fresh<Kinds>();
        run.prepare(0x870370, all);
        for (int i = 1; i <= kMostEffects; ++i) run.prepare(0x8700E0, all, {fresh<u32>(), i, 0});
        global<u32>(0xF87664) = 7;
        run(0x86FE20, all);
        return say("%X %X %d", all->table, global<u32>(0xF87664), all->count);
    });
    check("numberOfEffect", 0x871750, 40, [](Run& run, Random& r) {
        LuaWorld w(run, r);
        std::string text;
        for (int i = 0; i < 8; ++i) text += say("%d ", run(0x871750, 0, {newText(i == 7 ? "" : say("EFFECTa%d", i).c_str())}));
        return text + say("of %d", global<u32>(0xF87678));
    });
}

// ---- loaded files
u32 madeObjects;
void fullPath(Cpu& c) {
    auto* out = x32::gp<String>(argument(c, 1));
    const std::string name(nameArgument(c, 2)->view());
    notesOfCase += "path of " + name + say(" %X; ", argument(c, 3));
    out->construct((name.find('/') == std::string::npos ? "Data/" : "") + name);
    leaveStub(c, 3, argument(c, 1));
}
void loadFile(Cpu& c) { notesOfCase += "load " + show(*nameArgument(c, 1)) + say("%X; ", argument(c, 2)); leaveStub(c, 2, nameArgument(c, 1)->view().find('x') != std::string_view::npos ? 0 : madeObjects += 16); }
void useFile(Cpu& c) { notesOfCase += say("use %X; ", argument(c, 1)); leaveStub(c, 1, argument(c, 1) + 1); }
void forgetObject(Cpu& c) { notesOfCase += say("forget %X; ", argument(c, 1)); leaveStub(c, 1, 0); }
void dateOf(Cpu& c) { for (u32 i = 0; i < 5; ++i) m32(argument(c, 1) + 4 * i) = 2000 + i; notesOfCase += "date of " + show(*nameArgument(c, 2)); leaveStub(c, 2, argument(c, 1)); }
struct File { String path; List<String> names; u32 date[5]; u32 object; };
std::string show(const File& f) {
    std::string text = "\n" + effects::show(f.path) + "= ";
    for (const String& name : f.names) text += effects::show(name);
    return text + say(" %d %d %X", f.date[0], f.date[4], f.object);
}
std::string show(const u32* library) {
    std::string text = say("%d/%d", library[2], library[3]);
    for (u32 i = 0; i < library[2]; ++i) text += show(*x32::gp<File>(library[1] + i * sizeof(File)));
    return text + notesOfCase;
}
u32* newLibrary(Run& run, Random& r) {
    ModelWorld w(run, r);
    static const bool isSet = x32::set_fn(::game::exe::fn::effects::fileDate, dateOf, "date") && x32::set_fn(::game::exe::fn::effects::pumpMessages, [](Cpu& c) { notesOfCase += say("messages of %X; ", c.ecx); leaveStub(c, 0, 0); }, "messages");
    (void)isSet;
    madeObjects = 0x100;
    auto* library = fresh<u32>(4);
    library[0] = noteTable({{1, fullPath}, {2, loadFile}, {3, useFile}, {4, forgetObject}});
    return library;
}
const String* fileName(Random& r) { static const char* names[] = {"Fire.par", "data\\fire.par", "data/FIRE.par", " smoke.par ", "smoke.par", "xnone.par", "data/xnone.par", "water.par"}; return newText(names[r.below(8)]); }
const String* simpleName(Random& r) { static const char* names[] = {"Fire.par", "data/FIRE.par", "smoke.par", "xnone.par", "data/xnone.par", "water.par"}; return newText(names[r.below(6)]); }
void files() {
    check("acquireFile", 0x870DD0, 60, [](Run& run, Random& r) {
        u32* library = newLibrary(run, r);
        std::string text;
        for (int i = 0; i < 8; ++i) text += say("%X ", run(0x870DD0, library, {fileName(r), 7, r.below(2), r.chance(80)}));
        return text + show(library);
    });
    const auto filled = [](Run& run, Random& r) { u32* library = newLibrary(run, r); for (int i = 0; i < 8; ++i) run.prepare(0x870DD0, library, {fileName(r), 7, 1, 1}); notesOfCase.clear(); return library; };
    check("forgetFile", 0x8714E0, 60, [filled](Run& run, Random& r) { u32* library = filled(run, r); for (int i = 0; i < 2; ++i) run(0x8714E0, library, {simpleName(r)}); return show(library); });
    check("clearFiles", 0x871310, 10, [filled](Run& run, Random& r) { u32* library = filled(run, r); run(0x871310, library); return show(library); });
    check("destroyFiles", 0x871480, 10, [filled](Run& run, Random& r) { u32* library = newLibrary(run, r); run(0x871480, library); return say("%X %d", library[0], library[2]) + notesOfCase; });
    check("copyFile", 0x86FF50, 10, [filled](Run& run, Random& r) { u32* library = filled(run, r); auto* to = fresh<File>(); run(0x86FF50, to, {library[1]}); return show(*to); });
    check("appendFile", 0x870AC0, 5, [filled](Run& run, Random& r) { u32* library = filled(run, r); u32* other = newLibrary(run, r); for (int i = 0; i < 70; ++i) run(0x870AC0, other + 1, {library[1]}); return show(other); });
    check("resizeFiles", 0x870B30, 20, [filled](Run& run, Random& r) { u32* library = filled(run, r); run(0x870B30, library + 1, {r.below(12)}); return show(library); });
}

// ---- tracers
void showLine(Cpu& c) { notesOfCase += say("show %d %X; ", argument(c, 1) != 0, argument(c, 2)); leaveStub(c, 2, 0); }
void begins() {
    closeness = 2e-5f;
    check("beginTracer", 0xB0B6A0, 100, [](Run& run, Random& r) {
        static u32* shared;
        static const bool isSet = x32::set_fn(::game::exe::fn::effects::newTrace, [](Cpu& c) { leaveStub(c, 0, addressOf(fresh<Trace>())); }, "trace")
            && x32::set_fn(::game::exe::fn::effects::traceConstruct, [](Cpu& c) { notesOfCase += "line " + effects::show(*nameArgument(c, 1)); leaveStub(c, 1, c.ecx); }, "trace")
            && x32::set_fn(::game::exe::fn::effects::tracerResourcesOf, [](Cpu& c) { leaveStub(c, 0, addressOf(shared)); }, "resources")
            && x32::set_fn(m32(::game::exe::vtable::EffectsTrace + 23 * 4), showLine, "show")
            && x32::set_fn(::game::exe::fn::effects::setTracePoint, [](Cpu& c) { notesOfCase += "point " + effects::show(*x32::gp<Vec3>(argument(c, 1))) + about(floatArgument(c, 2)); leaveStub(c, 2, 0); }, "point");
        (void)isSet;
        ModelWorld w(run, r);
        shared = fresh<u32>(6);
        for (int i = 1; i < 3; ++i) { auto* object = fresh<CountedObject>(); object->users = 2; shared[i] = addressOf(object); }
        shared[3] = 0x33; shared[4] = 0x44; shared[5] = 0x55;
        auto* clock = fresh<u32>(1);
        clock[0] = noteTable({{7, [](Cpu& c) { auto* now = fresh<int64_t>(2); now[0] = 123456; now[1] = 1000; leaveStub(c, 0, addressOf(now)); }}});
        global<u32>(::game::exe::var::timer) = addressOf(clock);
        auto* kind = static_cast<TracerKind*>(w.kind(4));
        for (auto* colour : {kind->outer, kind->glow, kind->tail}) for (int i = 0; i < 3; ++i) { setRef(colour[i], w.positive(0.05f, 0.5f)); colour[i]->spread = r.number(0, 0.4f); }
        for (Ref<Curve>* c : {&kind->bulletRadius, &kind->bulletFade, &kind->width, &kind->widthSpeed, &kind->widthSpeedAtEnd, &kind->tileLength}) setRef(*c, w.positive(0.1f, 9));
        kind->pictureCount = r.below(4);
        setRef(kind->pictureList, reinterpret_cast<Ref<void>*>(fresh<u32>(4)));
        for (int i = 0; i < 4; ++i) (*reinterpret_cast<u32(*)[4]>(kind->pictureList.get()))[i] = 0x600 + i;
        kind->headPicture.address = r.below(2) * 0x71; kind->tailPicture.address = r.below(2) * 0x72;
        kind->showsBullet = static_cast<u8>(r.below(2));
        kind->mostPieces = r.number(1, 20); kind->bulletLife = r.number(1, 5); kind->tailLength = r.number(1, 5);
        Particle* p = w.particle(kind);
        run(0xB0B6A0, kind, {p, w.emitter(w.emitterKind(0))});
        const u32* look = x32::gp<u32>(p->bullet.address);
        std::string text = showFlight(*p) + say("%X | ", m32(p->trace.address));
        for (int i : {0, 1, 2, 3, 8, 12, 16, 17, 20, 23, 24, 25, 26}) text += say("%X ", look[i]);
        for (int i : {4, 5, 6, 7, 9, 10, 11, 27, 28, 29, 30, 31}) text += about(std::bit_cast<float>(look[i]));
        text += say("%d ", look[22] & 0xFF);
        for (u32 i = 0; i < look[20]; ++i) text += say("%X ", m32(look[19] + 4 * i));
        return text + notesOfCase;
    });
}
Group g1("effect_library", library), g2("effect_loaded", files), g3("effect_tracer_begins", begins);
}  // namespace
}  // namespace effects
