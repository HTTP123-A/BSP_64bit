// cases_named_battle.cpp - functions of ours that go round a function of the game or handed a rare case back to it: the C++ that does the game's own part, against the frozen translation
// modules: own/shared/strings.cpp own/scene/scene_walk.cpp own/lanec_weapons/xweapons431f70_01.cpp own/lanec_weapons/xshared540c80_lc5_01.cpp own/generated_render/xrendera8dde0e_01.cpp own/lanec_menu/xmenu443090_01.cpp own/planes/neighbours.cpp
// lifted: 41DD40 41DD20 41E870 BF55BE B1DFF0 4261A0 43C130 425F40 B172D0 B6D800 B1CA50 B1C7C0 B1C660 B1C500 B17300 B51CB0 B73770 419440 954210 959C20 7DE1E0 8FB520 5484F0 A8EA20 443090 7F0280 414DB0 B63D50 4134F0 4142E0 413920
#include "named_help.h"
#include "own/camera_input/lens.h"
#include "own/ships/unit_state.h"
#include "own/planes/planes_types.h"

DIRECT(424C40) DIRECT(43F6A0) DIRECT(440180) DIRECT(441440) DIRECT(441780) DIRECT(442B90) DIRECT(442C50) DIRECT(442CE0) DIRECT(442EC0) DIRECT(442F50) DIRECT(442FF0) DIRECT(4D05E0) DIRECT(4D26A0) DIRECT(4E6B30) DIRECT(4F03C0) DIRECT(4F3810) DIRECT(4F9AD0) DIRECT(504F10) DIRECT(694A60) DIRECT(6952A0) DIRECT(8F2260) DIRECT(977050) DIRECT(9771E0) DIRECT(977370) DIRECT(A6C9D0) DIRECT(A70070) DIRECT(A70A10) DIRECT(B662B0) DIRECT(B673A0) DIRECT(B67720) DIRECT(B67800) DIRECT(B67980) DIRECT(BF67A7)
DIRECT(408720)
DIRECT(427EB0) DIRECT(438B10) DIRECT(72C970) DIRECT(7311B0) DIRECT(85ABA0) DIRECT(954210) DIRECT(955630) DIRECT(957740) DIRECT(AE0A50) DIRECT(B6DB70) DIRECT(411700)
DIRECT(42BF40) DIRECT(432050) DIRECT(44D0C0) DIRECT(44DB60) DIRECT(44F170) DIRECT(4B4D80) DIRECT(521E30) DIRECT(521E70) DIRECT(5459B0) DIRECT(5459E0) DIRECT(729F10)
DIRECT(729F70) DIRECT(72AC20) DIRECT(7F60A0) DIRECT(80F750) DIRECT(84C500) DIRECT(859830) DIRECT(862820) DIRECT(927F30) DIRECT(955830) DIRECT(957BD0) DIRECT(4134F0)
DIRECT(413920) DIRECT(4C1130) DIRECT(4C11F0) DIRECT(A8A980) DIRECT(A8A9D0) DIRECT(A8AAA0) DIRECT(A8AEB0) DIRECT(A8BD20) DIRECT(A8E090) DIRECT(A8FD90) DIRECT(A8FDB0)
DIRECT(B1BF50) DIRECT(B1CB50) DIRECT(B1D910) DIRECT(B1EB80) DIRECT(B1F1F0) DIRECT(B1F5E0) DIRECT(B6DFA0) DIRECT(B70410) DIRECT(B70470) DIRECT(B71990) DIRECT(BD30F0)
DIRECT(419CC0)

// ---- what else the sources above ask for: the settings of the player are the game's own values; the drawing audit is off
namespace ultra { int IniInt(const char*, const char*, int usual) { return usual; } float IniFloat(const char*, const char*, float usual) { return usual; } }
namespace optics { CameraLens& camera(const void*) { static CameraLens lens; return lens; } LensFog& fog(const void*) { static LensFog fog; return fog; } }
namespace units { UnitState& stateOf(std::uint32_t unit) { static UnitState state; state.fire.spread = mf(unit + 0x63C); return state; } }   // the spread left the unit for a list of ours
namespace x32 { Fn core_fn(u32 va) { std::printf("our C++ calls the translation of %X\n", va); std::exit(3); } }

// ---- B1DFF0: one thing to draw goes into its batch, or into the group of its kind when it is drawn as copies
static void drawList(u32 at, u32 room, u32 count) { m32(at) = room ? block(4 * room) : 0; m32(at + 4) = count; m32(at + 8) = room; for (u32 i = 0; i < count; ++i) m32(m32(at) + 4 * i) = number(1000); }
TWIN(collect) {
    heapIsKnown(0x8000); constexpr u32 kKinds = 12;
    for (u32 label : {0x41DD70u, 0x41DDABu, 0x41DD82u, 0x41DD3Cu}) unreached(label, "the game's string: these texts only grow and are never empty when they go; its own test is in cases_named.cpp");
    for (u32 va : {0x4261A0u, 0x43C130u, 0x425F40u, 0xB172D0u, 0xB6D800u, 0xB1CA50u, 0xB1C7C0u, 0xB1C660u, 0xB1C500u, 0xB17300u, 0xB51CB0u, 0xB73770u, 0x419440u}) through(va);
    callee(0xBF681B, {"new", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = block(argument(c, 0)); }, Pops::None});
    callee(0xBF6989, {"free", "x x i", 1, Gives::Nothing, {}, Pops::None});
    callee(0xB1D6F0, {"InstanceGroup", "i x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx; memset(&m8(c.ecx), 0, 0x3C); }});
    m32(0xCE221C) = madeUp({"InterlockedIncrement", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = ++m32(argument(c, 0)); }});
    callee(0x1252783, {"InterlockedIncrement", "x x x", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = ++m32(argument(c, 0)); }, Pops::All, false});   // ours counts on the spot
    g_told = arena(4); const u32 models = arena(4);
    callee(0xB4C8D0, {"CreateGeneratedModel", "p8 i i i", 2, Gives::Eax, [=](Cpu& c, Answer& a) { tell(gameText(c.ecx)); a.eax = 0x75000000 + 16 * m32(models)++; }});
    const u32 section = arena(0x60), colour = arena(16); m32(section + 0x20) = 0x5320; fill(colour, 16);
    callee(0xB74640, {"geometry", "i x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx + 4; }});
    callee(0xB732C0, {"part", "i x i", 1, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = section; }});
    callee(0xB179F0, {"materialColour", "i x i", 1, Gives::Eax, [=](Cpu&, Answer& a) { tell(std::to_string(m32(colour)) + ' ' + std::to_string(m32(colour + 4)) + ' ' + std::to_string(m32(colour + 8))); a.eax = colour; }});
    const u32 renderer = arena(0x60), walk = arena(0x20), camera = arena(0x220), node = arena(0x220), entry = arena(40), surface = arena(0x60), material = arena(0x80), shader = arena(0xD0), parameters = arena(0x20), mesh = arena(0x200), kind = arena(16);
    m32(renderer + 0x28) = walk; m32(walk + 8) = camera;
    for (u32 i = 0; i < 7; ++i) { const u32 batch = m32(renderer + 0x0C + 4 * i) = arena(0x18), count = number(6); drawList(batch + 0x0C, 256, count); }   // never full: ours lets a full one grow in larger steps
    const u32 known = number(kKinds), made = number(5); drawList(renderer + 0x2C, chance() ? known : known + number(4), 0); m32(renderer + 0x30) = known; drawList(renderer + 0x38, made + number(2), made);
    for (u32 i = 0; i < known; ++i) {
        u32& place = m32(m32(renderer + 0x2C) + 4 * i); place = 0; if (chance(0.3f)) continue;
        place = arena(0x4C); fill(place, 0x24); for (u32 side : {0x24u, 0x30u}) { const u32 count = number(4); drawList(place + side, count + number(2), count); }
    }
    for (u32 thing : {camera, node}) { m32(thing + 0x5C) = chance(0.7f) ? 2 : 0; for (u32 i = 0; i < 3; ++i) mf(thing + 0x120 + 4 * i) = mf(thing + 0xB0 + 0x30 + 4 * i) = real(-900, 900); }
    callee(0xB6DB70, {"refresh the place in the world", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) { memcpy(&m8(c.ecx + 0xF0), &m8(c.ecx + 0xB0), 64); m32(c.ecx + 0x5C) |= 2; }, Pops::All, false});   // ours does it itself
    m32(camera + 0x198) = number(10); mf(camera + 0x178) = real(100, 2500); setGameText(node + 0x54, chance(0.1f) ? "" : "node" + std::string(number(9), 'n'));
    m32(entry + 4) = surface; m32(entry + 8) = mesh; m32(entry + 12) = node; m32(entry + 16) = camera; mf(entry) = real(0, 1); mf(entry + 0x18) = oneOf<float>({1.0f, 1.0f, 1365.0f, 0.5f, 0.02f, real(0.0f, 1.0f)});
    m32(surface + 0x20) = material; m32(material + 0x7C) = shader; m32(shader + 0xAC) = number(7); m32(shader + 0xC4) = parameters; setGameText(shader + 0xB8, chance(0.1f) ? "" : "effect" + std::string(number(9), 'e'));
    m8(parameters + 0x16) = static_cast<u8>(number(2)); mf(parameters + 0x18) = real(0.05f, 0.5f);
    m32(mesh + 0x50) = number(3); for (u32 i = 0; i < 3; ++i) mf(mesh + 0x54 + 16 * i) = 0.4f + 0.25f * static_cast<float>(i);
    if (chance(0.8f)) m32(surface + 0x5C) = kind;
    m32(kind + 4) = number(9); m32(kind + 8) = number(kKinds + 1); m32(kind + 12) = 0x5330;
    const u32 pool = m32(0x108FE88) = arena(12); m32(pool + 4) = arena(400); m32(pool + 8) = number(8);
    floats(entry + 0x18, 1, 1e-4f);                                        // the fade: the exe computes it with the x87, ours with single floats; it is 1 - a share, so near the edge of sight few digits are left
    ignore(0xF8D450, 0x64);                                                // the exe makes its list of colours at the first use; ours is a constant
    constexpr const char* grown = "the list was made long enough some lines before";
    for (u32 label : {0xB1E263u, 0xB1E27Bu, 0xB1E5B5u, 0xB1E5CFu, 0xB1E5EAu}) unreached(label, grown);
    constexpr const char* helper = "a branch of a list function of the exe that this caller never takes: the list only grows, by at least one";
    for (u32 label : {0xB1C800u, 0xB1C808u, 0xB1C672u, 0xB1C512u}) unreached(label, helper);
    unreached(0xB1CA86, "the group is new: it had no kind before, and gets one");
    for (u32 label : {0xB51CCAu, 0xB51CD2u}) unreached(label, "a full batch: ours lets it grow in larger steps, on purpose, so the test leaves room");
    both({0xB1DFF0, "RenderContext_CollectInstanceEntry", 1, Pops::All, Gives::Nothing}, renderer, 0, {entry});
}

static const auto kTellFirst = [](Cpu& c, Answer&) { tell(gameText(argument(c, 0))); };

// ---- the orders of the player to the guns of his unit (weapon_groups.cpp hands them on for the groups the game has)
static void answers(u32 va, const char* name, const char* words, int stack, Gives gives = Gives::Nothing, float yes = 0.5f) {
    callee(va, {name, words, stack, gives, [=](Cpu&, Answer& a) { if (gives == Gives::Al) a.eax = (a.eax & ~0xFFu) | (a.st0 < 4000 * yes - 2000 ? 1 : 0); }});
}
// an answer that is the same for the same question on both sides and in every run: made from the words of the call
static u32 mixed(u32 seed, u32 a, u32 b = 0) { u32 h = seed * 2654435761u ^ a; h = (h ^ h >> 15) * 2246822519u ^ b; h = (h ^ h >> 13) * 3266489917u; return h ^ h >> 16; }
static u32 g_asked;                                                        // how often something was asked in this run; lies in the arena
static u32 nextAnswer(u32 seed) { return mixed(seed, m32(g_asked)++, 77); }
TWIN(gunAccepts) {
    const u32 gun = arena(0x400), gunClass = arena(0x90); m32(gun + 0x3F4) = gunClass; m32(gunClass + 0x80) = number(10); const u32 seed = number(1u << 30);
    for (const auto& [va, name] : std::initializer_list<std::pair<u32, const char*>>{{0x729F10, "Gun_IsOperational"}, {0x5459E0, "Gun_IsTorpedoClassLauncher"}, {0x5459B0, "Gun_IsArtilleryKind"}, {0x80F750, "GunDevice_FunctionIs8Or9"}})
        callee(va, {name, "i x", 0, Gives::Al, [=, at = va](Cpu&, Answer& a) { a.eax = (a.eax & ~0xFFu) | (mixed(seed, at) % (at == 0x729F10 ? 8 : 2) != 0); }});
    both({0x954210, "Unit_GunAimMessageAcceptsDevice", 2, Pops::All, Gives::Al}, 0, 0, {number(8), chance(0.05f) ? 0 : gun});
}
TWIN(actuator) {
    const u32 channel = arena(0x20); fill(channel, 0x20); m8(channel + 1) = static_cast<u8>(oneOf<u32>({0, 0, 1, 0x80})); mf(channel + 4) = oneOf<float>({0.0f, 1.0f, -0.0f, real(0, 1), real(0, 1), real(-0.5f, 1.5f)}); mf(channel + 0x0C) = real(0, 3);
    m32(0xF876A4) = number(100000);
    both({0x7DE1E0, "PlaneActuatorChannel_Step", 1, Pops::All, Gives::Nothing}, channel, 0, {bits(oneOf<float>({0.05f, 0.0f, real(0, 1), real(0, 1), 1e-38f, 3e-39f, NAN}))});
}
TWIN(gunAim) {
    heapIsKnown(0x1000); g_asked = arena(4); const u32 seed = number(1u << 30), kind = oneOf<u32>({1, 2, 3, 4, 5, 3, 4, 5, 0, 6});
    const auto yes = [=](u32 share) { return [=](Cpu&, Answer& a) { a.eax = (a.eax & ~0xFFu) | (nextAnswer(seed) % 100 < share ? 1 : 0); }; };
    const auto angle = [=](Cpu&, Answer& a) { static const float kEdges[] = {0.05235988f, -0.05235988f, 0.034906585f, 0.08726647f, 0.0f, 0.03f, -0.02f, 0.01f, 0.06f, -1.0f, 0.02f, -0.01f}; a.st0 = kEdges[nextAnswer(seed) % std::size(kEdges)]; };
    const auto places = [=](u32 at, u32 count) { for (u32 i = 0; i < count; ++i) mf(at + 4 * i) = static_cast<float>(nextAnswer(seed) % 5000) - 2500; };
    const u32 no = madeUp({"a slot not to be called", "x x"}), isKind = madeUp({"IsKindOf", "i x i", 1, Gives::Al, yes(85)}), setRole = madeUp({"SetRoleSlotAndRefresh", "i x i i", 2}), trigger = madeUp({"SetTriggerHeld", "i x i", 1}),
              canFire = madeUp({"CanFire", "i x i", 1, Gives::Al, yes(80)}), fire = madeUp({"slot 124", "i x", 0});
    const bool isShip = chance(); const u32 ofUnit = madeUp({"IsKindOf of the unit", "i x i", 1, Gives::Al, [=](Cpu& c, Answer& a) { a.eax = (a.eax & ~0xFFu) | (isShip && mixed(seed, argument(c, 0)) % 2); }}), course = madeUp({"heading", "i x", 0, Gives::Float, angle});
    const auto tableWith = [&](std::initializer_list<std::pair<u32, u32>> slots) { const u32 t = arena(4 * 128); for (u32 i = 0; i < 128; ++i) m32(t + 4 * i) = no; for (const auto& [slot, f] : slots) m32(t + 4 * slot) = f; return t; };
    const u32 ofGun = tableWith({{23, isKind}, {85, setRole}, {122, trigger}, {116, canFire}, {124, fire}}), unit = arena(0x540), unitClass = arena(0xA0), message = arena(0x3C), game = arena(0x2190);
    fill(message, 0x3C); m32(message + 0x1C) = kind; for (u32 i = 0; i < 5; ++i) mf(message + 0x20 + 4 * i) = real(-3, 3); for (u32 i = 0x34; i < 0x37; ++i) m8(message + i) = static_cast<u8>(oneOf<u32>({0, 1, 1, 2}));
    m32(unit) = tableWith({{23, ofUnit}, {20, course}}); m32(unit + 0x1AC) = number(9); m32(unit + 0x1B4) = number(9); m32(unit + 0x1BC) = number(9); m32(unit + 0x538) = unitClass;
    m32(0xE188A8) = game; m32(game + 0x1FE4) = oneOf<u32>({0, 1, 1, 2}); m8(game + 0x218C) = static_cast<u8>(number(2)); mf(0xE0B588) = real(0, 1);
    for (u32 place = unit + 0x48, i = number(5); i > 0; --i) {
        const u32 gun = m32(place) = arena(0x488), gunClass = arena(0x84), record = arena(0x38), bullet = arena(0x54); place = gun + 0x44; m32(gun) = ofGun;
        m32(gun + 0x3F4) = gunClass; m32(gunClass + 0x80) = oneOf<u32>({1, 5, 6, 7, 9, 9}); m32(gun + 0x3F8) = record; m32(record + 0x34) = bullet; mf(bullet + 0x50) = real(100, 900); m8(gun + 0xC8) = static_cast<u8>(number(2));
        m32(gun + 0x38C) = number(20); m32(gun + 0x394) = number(3); mf(gun + 0x480) = real(-3, 3); mf(gun + 0x484) = real(-1, 1);
    }
    const u32 platforms = arena(4); m32(platforms) = 0x5560;
    callee(0x521E30, {"entity of handle", "i x", 0, Gives::Eax}); callee(0x954210, {"AcceptsDevice", "x x i i", 2, Gives::Al, yes(80)}); callee(0x521E70, {"Unit_RoleIsAiHeld", "i x i", 1, Gives::Al, yes(40)});
    callee(0x957BD0, {"957BD0", "i i f f f f f i o12", 7, Gives::Nothing, [=](Cpu& c, Answer&) { places(argument(c, 6), 3); }});
    callee(0x955830, {"Device_AimDirectionToLocalPair", "i q12 o4 o4", 2, Gives::Nothing, [=](Cpu& c, Answer&) { places(argument(c, 0), 1); places(argument(c, 1), 1); }});
    callee(0x5472D0, {"TMPL_RefPtrArray_AtGrow", "i x i", 1, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = platforms; }}); callee(0x7F60A0, {"AnglesInFireWindow", "i x f f", 2, Gives::Al, yes(75)});
    callee(0x729F70, {"Gun_ReleasePlayerControl", "i x", 0}); callee(0x84C500, {"Gun_ApplyAimMessageIfFunction6", "i x i", 1}); callee(0x85ABA0, {"TurningGun_SetTargetAngles", "i x f f", 2, Gives::Al, yes(80)});
    callee(0x859830, {"Unit_SetGunAimRecord", "i x f f f f f", 5}); callee(0x438B10, {"SubtractWrappedAngle", "x x f f", 2, Gives::Float, angle}); through(0x8FB520);
    const u32 refused = number(4); callee(0xBF681B, {"new", "x x i", 1, Gives::Eax, [=](Cpu& c, Answer& a) { a.eax = nextAnswer(seed) % 4 == refused ? 0 : block(argument(c, 0)); }, Pops::None});
    callee(0x72AC20, {"Gun_SetShotCommand", "i x i", 1}); callee(0x927F10, {"PartySlot_IsAiHeld", "x x i", 1, Gives::Al, yes(30)}); callee(0x927F30, {"IsLocalPlayerRole", "i x i", 1, Gives::Al, yes(30)});
    callee(0x4B4D80, {"DirectionFromAngles", "o12 x f f", 2, Gives::Nothing, [=](Cpu& c, Answer&) { places(c.ecx, 3); }}); callee(0x414DB0, {"RefreshWorld", "i x", 0});
    callee(0x957740, {"Aim_ResolveRayToWorldPoint", "i q12 q12 o12 i", 3, Gives::Eax, [=](Cpu& c, Answer&) { places(argument(c, 1), 3); }});
    callee(0x955630, {"Gun_SolveGravityArc", "i q12 i f o4 o4", 4, Gives::Al, [=](Cpu& c, Answer& a) { places(argument(c, 2), 1); places(argument(c, 3), 1); a.eax = (a.eax & ~0xFFu) | (nextAnswer(seed) % 4 != 0); }});
    callee(0x427EB0, {"GetWorldPositionRefreshed", "i x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx + 0xFC; }});
    callee(0x85AB50, {"FilterHeadingToTraverse", "i x f f", 2, Gives::Float, [=](Cpu&, Answer& a) { a.st0 = nextAnswer(seed) % 3 ? 0.25 : 3.4028234663852886e+38; }});
    callee(0x72C970, {"Gun_TorpedoSwimDepth", "i x", 0, Gives::Float, angle}); callee(0x7311B0, {"TorpedoShotCommand", "i x f f i", 3, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx; }});
    both({0x959C20, "Unit_ApplyGunAimMessage", 1, Pops::All, Gives::Nothing}, unit, 0, {message});
}

// ---- 5484F0: what the screen of the weapon groups does in every frame
static std::function<void(Cpu&, Answer&)> yesIn(u32 seed, u32 share) { return [=](Cpu&, Answer& a) { a.eax = (a.eax & ~0xFFu) | (nextAnswer(seed) % 100 < share ? 1 : 0); }; }
static void screen(bool followsShot, bool letsGo = false) {
    heapIsKnown(0x100); g_asked = arena(4); const u32 seed = number(1u << 30); const bool deep = chance(0.9f);
    const auto now = [=](float low, float high) { return [=](Cpu&, Answer& a) { a.st0 = static_cast<float>(low + (high - low) * static_cast<float>(nextAnswer(seed) % 1000) / 1000.0f); }; };
    const auto write = [=](u32 at, u32 count) { for (u32 i = 0; i < count; ++i) mf(at + 4 * i) = static_cast<float>(nextAnswer(seed) % 5000) - 2500; };
    const u32 no = madeUp({"a slot not to be called", "x x"}), isKind = madeUp({"IsKindOf", "i x i", 1, Gives::Al, [=](Cpu& c, Answer& a) { a.eax = (a.eax & ~0xFFu) | (argument(c, 0) == 14 ? seed % 2 : nextAnswer(seed) % 100 < 60); }}), rarely = madeUp({"IsKindOf of the target", "i x i", 1, Gives::Al, yesIn(seed, 25)}),
              show = madeUp({"show", "i x b", 1}), showAt = madeUp({"show with a time", "i x b i f", 3}), seen = madeUp({"slot 67", "i x", 0, Gives::Al, yesIn(seed, 60)});
    const auto tableWith = [&](std::initializer_list<std::pair<u32, u32>> slots) { const u32 t = arena(4 * 80); for (u32 i = 0; i < 80; ++i) m32(t + 4 * i) = no; for (const auto& [slot, f] : slots) m32(t + 4 * slot) = f; return t; };
    const u32 ofUnit = tableWith({{23, isKind}, {67, seen}}), ofTarget = tableWith({{23, rarely}, {67, seen}}), ofPicture = tableWith({{13, show}, {34, showAt}});
    const auto object = [&](u32 bytes, u32 table) { const u32 at = arena(bytes); fill(at, bytes); m32(at) = table; return at; };
    const auto picture = [&] { return object(8, ofPicture); }; const auto flag = [](u32 at, float share) { m8(at) = chance(share) ? static_cast<u8>(oneOf<u32>({1, 1, 0x80})) : 0; };

    const u32 s = object(0x114, 0), units = number(12) ? 1 + number(3) : 0, list = arena(0x18 * 4), camera = object(0x40, 0); u32 lead = 0, target = 0;
    m32(s + 0x20) = list; m32(s + 0x24) = units; m32(s + 0x40) = chance(0.03f) ? 0 : camera; m32(s + 0x44) = oneOf<u32>({0, 1, 2, 3, 3, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5});
    const u32 pressed = followsShot ? 0x9B : letsGo ? 0 : oneOf<u32>({0x9C, 0x9D, 0x9E, 0x9F, 0x9B, 0x9B, 0x9B, 0x9B, 0, 0, 0, 0, 0, 0, 0});
    if (letsGo) m32(s + 0x44) = 5;
    if (pressed == 0x9B && (followsShot || chance(0.8f))) m32(s + 0x44) = 3;
    for (u32 i = 0; i < std::max(units, 1u); ++i) {
        const u32 unit = object(0x640, ofUnit); m32(unit + 0x54) = number(3); mf(unit + 0x49C) = real(0, 2000); u32 place = unit + 0x48; m32(place) = 0; if (!i) lead = unit;
        for (u32 n = number(4); n > 0; --n) { const u32 part = object(0x3F8, ofUnit), kind = object(0x84, 0); m32(part + 0x3F4) = kind; m32(kind + 0x80) = oneOf<u32>({7, 9, 9}); m32(part + 0x44) = 0; m32(place) = part; place = part + 0x44; }
        m32(list + 0x18 * i + 0x14) = chance(i ? 0.2f : 0.03f) ? 0 : unit;
    }
    target = chance(0.1f) ? lead : object(0x180, ofTarget); if (target != lead) m32(target + 0x54) = number(3);
    for (u32 at = s + 0x5C; at < s + 0xC0; at += 4) m32(at) = chance(0.25f) && at != s + 0x98 ? 0 : picture();
    for (u32 at = s + 0xC0; at < s + 0xD0; at += 4) m32(at) = picture();
    flag(s + 0xD5, 0.5f); flag(s + 0xD6, 0.3f); m8(s + 0x100) = static_cast<u8>(number(2)); mf(s + 0x104) = real(0, 40); flag(s + 0x108, 0.5f); flag(s + 0x109, 0.5f);

    const u32 player = object(0x640, ofUnit); m32(0xE188D8) = chance(0.03f) ? 0 : player; flag(player + 0x5D, 0.2f); flag(player + 0x5E, 0.2f); mf(player + 0x63C) = real(0, 1); m32(player + 0x3D0) = object(0x640, ofUnit); mf(m32(player + 0x3D0) + 0x63C) = real(0, 1);
    const u32 view = m32(0xE198C4) = object(0xD0, 0), glasses = object(0x44, 0), bridge = object(0x78, 0), turned = object(0x38C, 0), other = object(0x38C, 0);
    m32(view + 0x7C) = 0x5780; m32(view + 0x80) = 0x5790; m32(view + 0x4C) = glasses; m32(glasses + 0x30) = number(2); m32(glasses + 0x40) = chance() ? 0 : turned; m32(view + 0x84) = chance(0.1f) ? 0 : bridge; m32(bridge + 0x20) = chance() ? 0 : picture(); m32(bridge + 0x2C) = chance(0.25f) ? 0 : other; m32(bridge + 0x74) = number(3);
    for (u32 at : {0xBCu, 0xC0u}) { m32(view + at) = object(8, 0); flag(m32(view + at) + 5, 0.15f); } m32(view + 0xCC) = object(0x50, 0); m32(m32(view + 0xCC) + 0x4C) = chance(0.2f) ? 0 : target;
    for (u32 at = 0; at < 0x640; at += 4) if (m32(player + at) >= 0x7F800000 && at > 0x5C && at != 0x3D0) m32(player + at) = 0;
    const u32 game = m32(0xE188A8) = object(0x19D0, 0), world = object(0x228, 0), shots = object(12, 0); m32(game + 0x19CC) = world; m32(world + 4) = shots; m32(shots + 8) = number(5); u32 before = shots + 4;
    for (u32 i = 0; i < 4; ++i) {
        const u32 shot = object(0x220, ofUnit), shotClass = object(12, 0); m32(before) = shot; before = shot + 0x34; flag(shot + 0x5E, 0.2f); m32(shot + 0x174) = shotClass; m32(shotClass + 8) = 3 + number(5); m32(shot + 0x21C) = chance(0.3f) ? 0 : object(8, ofUnit);
    }
    m32(world + 0x21C) = number(5); before = world + 0x224;
    for (u32 i = 0; i < 4; ++i) { const u32 node = object(12, 0), torpedo = object(0x46C, 0); m32(before) = node; before = node; m32(node + 8) = torpedo; flag(torpedo + 0x5E, 0.2f); flag(torpedo + 0x468, 0.2f); m32(torpedo + 0x3BC) = chance(0.2f) ? 0 : chance(0.3f) ? 0x5770 : m32(0xE188D8); }
    const u32 options = m32(0xF8A0C4) = object(0x17C, 0); m32(options + 0x178) = number(4); m8(0xE19B4D) = static_cast<u8>(number(2)); mf(0xF876A4) = real(0, 200); const u32 settings = object(0x464, 0); mf(settings + 0x460) = real(0, 20);

    callee(0x927F30, {"IsLocalPlayerRole", "i x i", 1, Gives::Al, [=](Cpu& c, Answer& a) { a.eax = (a.eax & ~0xFFu) | (argument(c, 0) == 0 ? deep : nextAnswer(seed) % 2); }}); callee(0x6502C0, {"6502C0", "i x i", 1}); callee(0x51E7E0, {"UpdateZoom", "i x", 0});
    callee(0x545B30, {"AnyUnitHasGroup", "i x i", 1, Gives::Al, yesIn(seed, 70)}); callee(0x548410, {"StepGroup", "i x b i", 2}); callee(0x5452F0, {"HideSlotWidgets", "i x", 0}); callee(0x548300, {"UpdateGroupSight", "i x", 0});
    callee(0xAA78F0, {"SetLocalY", "i x f", 1}); callee(0xAA78D0, {"SetLocalX", "i x f", 1}); callee(0x5484B0, {"SelectGroup", "i x i", 1}); callee(0x42D7E0, {"GetWorldMatrix", "i x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx + 0xB0; }});
    callee(0x4C43C0, {"WasPressed", "i x i", 1, Gives::Al, [=](Cpu& c, Answer& a) { a.eax = (a.eax & ~0xFFu) | (argument(c, 0) == pressed || (argument(c, 0) == 0x99 && nextAnswer(seed) % 2)); }});
    callee(0x4C5090, {"IsHeld", "i x i", 1, Gives::Al, [=](Cpu& c, Answer& a) { const u32 key = argument(c, 0); a.eax = (a.eax & ~0xFFu) | (nextAnswer(seed) % 100 < (letsGo && (key == 0x4B || key == 0xEC) ? 10u : 60u)); }}); callee(0x4D9480, {"ActionFired", "i x i", 1, Gives::Al, yesIn(seed, 15)}); callee(0x4C5070, {"HoldTime", "i x i", 1, Gives::Float, now(-1, 1)});
    callee(0x521370, {"Direction_ToPitchYaw", "i o4 o4", 1, Gives::Nothing, [=](Cpu& c, Answer&) { write(c.edx, 1); write(argument(c, 0), 1); }}); callee(0x545E50, {"HoldsGroup", "i x", 0, Gives::Al, yesIn(seed, 85)}); callee(0x545B80, {"AnyEntryHasRole", "i x i", 1, Gives::Al, yesIn(seed, 40)});
    callee(0x803CE0, {"Recon_RelationIfIdentified", "i i", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = nextAnswer(seed) % 3; }}); const u32 red = arena(16); callee(0x545750, {"Color_StaticRed", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = red; }});
    callee(0x427EB0, {"GetWorldPosition", "i x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx + 4; }}); callee(0x860BE0, {"WireSphereMarker", "i i f i i", 3});
    callee(0x954A10, {"GunAimMessage", "o60 x i f f f f f b b b i", 10, Gives::Eax, [=](Cpu& c, Answer& a) { a.eax = c.ecx; write(c.ecx, 15); }}); callee(0x545370, {"UnitHasRole", "i x i", 1, Gives::Al, yesIn(seed, 70)}); callee(0x77C2A0, {"Session_RouteMessage", "i x p60 i i", 3});
    callee(0x546310, {"unit watcher", "o24 x i", 1, Gives::Eax, [=](Cpu& c, Answer& a) { a.eax = c.ecx; write(c.ecx, 6); }}); callee(0x545C20, {"IndexOfTarget", "i x p24", 1, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = nextAnswer(seed) % 3 ? 1 : 0xFFFFFFFFu; }}); callee(0x545600, {"end of the watcher", "p24 x", 0});
    callee(0x67B3D0, {"QueueSelection", "i x f f", 2}); callee(0x4CC460, {"PushInterfaceRequest", "x x i i", 2}); callee(0x424C40, {"GameSettings", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = settings; }});
    callee(0x427C90, {"Subtract", "i x o12 i", 2, Gives::Eax, [=](Cpu& c, Answer& a) { a.eax = argument(c, 0); write(a.eax, 3); }}); callee(0x427E30, {"length", "p12 x", 0, Gives::Float, now(0, 2000)});
    callee(0x518F30, {"IsEngaged", "i x", 0, Gives::Al, yesIn(seed, 50)}); callee(0xB630F0, {"ExtractNodeAnimatorAngles", "i x o12", 1, Gives::Eax, [=](Cpu& c, Answer& a) { a.eax = argument(c, 0); write(a.eax, 3); }}); callee(0x5452B0, {"OrbitCamera", "i x f", 1});
    callee(0x51E8E0, {"Binoculars_Reset", "i x", 0}); callee(0x545270, {"ResetOrbitCamera", "i x", 0}); callee(0x547250, {"547250", "i x i", 1, Gives::Al, yesIn(seed, 40)});
    both({0x5484F0, "HudWeaponGroupScreen_Update", 0, Pops::All, Gives::Nothing}, s, 0, {});
}
TWIN(groupScreen) { screen(false); }
TWIN(letGo) { screen(false, true); }                                        // no other key held: the fire key drops the charges
TWIN(followShot) { screen(true); }                                         // the key that goes to the camera of a shot on its way

// ---- A8EA20: the four pictures of the sun's shadows are fitted and handed to the workers
TWIN(shadowPictures) {
    heapIsKnown(0x400); g_told = arena(4); g_asked = arena(4); const u32 map = arena(0x508), eye = arena(0x220), job = madeUp({"add a job", "i x i i", 2}), start = madeUp({"start the jobs", "i x i", 1}), no = madeUp({"a slot not to be called", "x x"});
    fill(map, 0x508); for (u32 at = 0x20; at < 0x38; at += 4) m32(map + at) = 0x5A00 + 16 * number(200); for (u32 at = 0x4F0; at < 0x500; at += 4) m32(map + at) = 0x6A00 + number(200); m32(map + 0x30) = eye; m32(eye + 0x5C) = chance() ? 2 : 0; mf(eye + 0x124) = oneOf<float>({-5.0f, -5.1f, -4.9f, real(-20, 100), real(-20, 0)});
    const u32 pool = arena(8), refused = number(6); m32(pool + 4) = table({no, job, start});
    callee(0xBF681B, {"new", "x x i", 1, Gives::Eax, [=](Cpu& c, Answer& a) { a.eax = m32(g_asked)++ == refused ? 0 : block(argument(c, 0)); }, Pops::None});
    callee(0xA8BD20, {"FitCascade", "i x f f i", 3, Gives::Nothing, [](Cpu& c, Answer&) { mf(c.ecx + 0x44 + 64 * argument(c, 2)) = argumentFloat(c, 0) + 2 * argumentFloat(c, 1); }}); callee(0xB6DB70, {"RefreshWorldMatrix", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) { m32(c.ecx + 0x5C) |= 2; }});
    callee(0xB70410, {"SetExtraClipPlane", "i x p16", 1}); callee(0xB70470, {"ClearExtraClipPlane", "i x", 0}); callee(0xB1F1F0, {"RenderCommand", "i x i i i i", 4, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx; }});
    callee(0xB1BF50, {"SetMetadata", "i x p12", 1}); callee(0xB1D910, {"SetDiagnosticName", "i x p8", 1, Gives::Nothing, kTellFirst}); callee(0x4C11F0, {"RenderCommandQueue", "x x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax = 0x5880; }});
    callee(0xB1EB80, {"AppendCommand", "i x i i", 2}); callee(0x4C1130, {"FrameJobPool", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = pool; }}); callee(0xA8E090, {"ShadowJob_Get", "x x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax = 0x5890; }});
    unreached(0xA8EC0F, "the new text has a place for its four letters");
    both({0xA8EA20, "DirectionalShadowOwner_SubmitCascades", 0, Pops::All, Gives::Nothing}, map, 0, {});
}

// ---- 443090: a kind of gun by its number: from the list, or made from its table in Lua the first time
TWIN(deviceClass) {
    static const char* const kTypes[] = {"Rapid_Fixed_Slave_Gun", "Rapid_Turning_Gun", "Single_Turning_Gun", "BombPlatform", "MultiBombPlatform", "Depth_Charge_Launcher", "Catapult", "catapult", "Another", ""};
    heapIsKnown(0x1000); g_told = arena(4); const u32 registry = arena(16), id = number(40), known = number(50), slots = arena(4 * 64), type = arena(64), game = arena(0x1A20), reads = madeUp({"ReadLuaFields", "i x p20", 1}), no = madeUp({"a slot not to be called", "x x"});
    m32(0xE188A8) = game; m32(registry + 4) = slots; m32(registry + 8) = known; m32(registry + 12) = 64; if (chance(0.3f)) { const u32 made = arena(12); fill(made, 12); m32(slots + 4 * id) = made; }
    std::string name = kTypes[number(std::size(kTypes))]; strcpy(&reinterpret_cast<char&>(m8(type)), name.c_str()); const u32 classTable = table({no, no, reads, no});
    for (u32 vtable : {0xCE45E0u, 0xCE4614u}) m32(vtable + 8) = reads;
    callee(0x441780, {"DeviceClassRegistry", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = registry; }}); callee(0x440180, {"ResizeSlots", "i x i", 1, Gives::Nothing, [](Cpu& c, Answer&) { m32(c.ecx + 4) = argument(c, 0); }});
    const auto object = [](u32 seed) { return [=](Cpu& c, Answer& a) { a.eax = argument(c, 0); for (u32 i = 0; i < 5; ++i) m32(a.eax + 4 * i) = seed + m32(c.ecx + 4) + i; }; };                 // a Lua object: 20 bytes
    callee(0xB67980, {"GetGlobals", "i x o20", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = argument(c, 0); for (u32 i = 0; i < 5; ++i) m32(a.eax + 4 * i) = 0x100 + i; }}); callee(0xB67800, {"GetByName", "p20 x o20 i", 2, Gives::Eax, object(0x1000)}); callee(0xB67720, {"GetByIndex", "p20 x o20 i", 2, Gives::Eax, object(0x2000)});
    callee(0xB662B0, {"GetString", "p20 x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = type; }}); callee(0xB673A0, {"SetBoolean", "p20 x p8 i", 2, Gives::Nothing, kTellFirst}); callee(0xB67700, {"LuaObject ends", "p20 x", 0, Gives::Eax});
    callee(0x425850, {"EqualsInsensitive", "o8 x i", 1, Gives::Al, [](Cpu& c, Answer& a) { std::string x = gameText(c.ecx), y = &reinterpret_cast<char&>(m8(argument(c, 0))); for (std::string* s : {&x, &y}) for (char& ch : *s) if (ch >= 'A' && ch <= 'Z') ch += 32; a.eax = (a.eax & ~0xFFu) | (x == y); }, Pops::All, false});   // ours: strings.cpp, on the spot
    callee(0xBF681B, {"new", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = block(argument(c, 0)); }, Pops::None});
    for (u32 constructor : {0x442B90u, 0x442EC0u, 0x442C50u, 0x442CE0u, 0x442F50u, 0x442FF0u}) callee(constructor, {"constructor", "i x", 0, Gives::Eax, [=](Cpu& c, Answer& a) { a.eax = c.ecx; m32(a.eax) = classTable; }});
    m32(0xCE221C) = madeUp({"InterlockedIncrement", "x x x", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = ++m32(argument(c, 0)); }, Pops::All, false});
    for (u32 label : {0x4431D5u, 0x443337u}) unreached(label, "operator new (BF681B) never answers null: it throws");
    for (u32 label : {0x44336Au, 0x44344Eu, 0x443477u}) unreached(label, "the list was made long enough by the first of the four tests");
    unreached(0x443195, "the text 'Got' has a place");
    both({0x443090, "DeviceClass_ResolveFromLua", 0, Pops::All, Gives::Eax}, id, chance() ? 0x100 * number(2) : 0x101, {});
}

// ---- 7F0280: how hard the planes around push one aside
namespace game { float interpolateClamped(float, float, float, float, float) { return 0; } }   // for score(), another function of that file
namespace game::planes { static SquadronRecord g_testSquadron; SquadronRecord& recordOf(const Squadron*) { return g_testSquadron; } }
TWIN(keepApart) {
    heapIsKnown(0x4000); for (u32 va : {0x414DB0u, 0xB63D50u, 0x4134F0u, 0x4142E0u, 0x413920u}) through(va);
    ignore(m32(g_heap), 0x4000); ignore(g_heap, 4);                          // the exe makes a list of the planes first, ours goes over them on the spot
    callee(0xBF681B, {"new", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = block(argument(c, 0)); }, Pops::None, false}); callee(0xBF6989, {"delete", "x x i", 1, Gives::Nothing, {}, Pops::None, false});
    constexpr u32 kPlanes = 12; u32 planes[kPlanes]; const u32 seed = number(1u << 30), squadron = arena(0x40C), carrier = arena(0xC54);
    const u32 isKind = madeUp({"IsKindOf", "i x i", 1, Gives::Al, [=](Cpu& c, Answer& a) { a.eax = (a.eax & ~0xFFu) | (mixed(seed, c.ecx) % 100 < 80); }, Pops::All, false}), no = madeUp({"a slot not to be called", "x x"}), classTable = arena(4 * 32);
    for (u32 i = 0; i < 32; ++i) m32(classTable + 4 * i) = i == 23 ? isKind : no;
    const auto pose = [](u32 at, float range) { const float turn = real(-3, 3), c = std::cos(turn), s = std::sin(turn); const float rows[16] = {c, 0, s, 0, 0, 1, 0, 0, -s, 0, c, 0, real(-range, range), real(-range, range), real(-range, range), 1}; for (u32 i = 0; i < 16; ++i) mf(at + 4 * i) = rows[i]; };
    pose(carrier + 0x74, 5); pose(carrier + 0xCC, 5); m8(carrier + 0xC8) = 1;
    for (u32 i = 0; i < kPlanes; ++i) {
        const u32 p = planes[i] = arena(0xC54); m32(p) = classTable; pose(p + 0x74, i == 0 ? 5.0f : 40.0f); pose(p + 0xCC, i == 0 ? 5.0f : 40.0f); m8(p + 0xC8) = chance(0.6f); m32(p + 0x3C) = chance(0.2f) ? carrier : 0; m32(p + 0x9D0) = number(8);
        if (i && chance(0.15f)) { memcpy(&m8(p + 0x74), &m8(planes[0] + 0x74), 0x40); memcpy(&m8(p + 0xCC), &m8(planes[0] + 0xCC), 0x40); }                       // at the same place
    }
    const u32 self = planes[0]; if (chance()) { m8(self + 0x10C) = 1; pose(self + 0x110, 5); }
    using game::planes::g_testSquadron; g_testSquadron = {}; const u32 members = number(8); m32(squadron + 0x3CC) = members; g_testSquadron.roster.count = static_cast<s32>(members);
    for (u32 i = 0; i < members; ++i) { const u32 p = planes[(i + seed) % kPlanes]; m32(squadron + 0x3D0 + 4 * i) = p; g_testSquadron.roster.items[i] = x32::gp<game::planes::Plane>(p); }
    const u32 around = arena(0xD0), list = arena(4 * 40), many = oneOf<u32>({0, 1, 5, 12, 30}); m32(around + 0x30) = list; m32(around + 0x34) = many; for (u32 i = 0; i < many; ++i) m32(list + 4 * i) = chance(0.1f) ? 0 : planes[number(kPlanes)];
    m32(self + 0xC50) = chance(0.8f) ? around : 0;
    const u32 reach = arena(12), gap = arena(12), push = arena(12), strongest = arena(12); const bool isWide = chance(0.7f);
    for (u32 i = 0; i < 12; i += 4) { mf(reach + i) = isWide ? real(20, 60) : real(1, 20); mf(gap + i) = chance(0.3f) ? 0.0f : real(-2, 25); fill(push + i, 4); fill(strongest + i, 4); }
    unreached(0x7F0454, "the first list is always there: operator new throws");
    for (u32 label : {0x7F04F2u, 0x7F0509u, 0x7F0516u, 0x7F0521u}) unreached(label, "a squadron has seven planes at most and the first list holds eight");
    both({0x7F0280, "Bot_NearFieldUnitAvoidanceProbe", 6, Pops::All, Gives::Nothing}, squadron, 0, {chance(0.03f) ? 0 : self, reach, push, strongest, gap, chance() ? 0x100u : 0x101u});
}
