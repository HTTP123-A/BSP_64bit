#define NOMINMAX
#define K3_VIA_DISPATCHER
#include <windows.h>
#include "../../own/generated_network/h56f320_01.cpp"
#include "../../own/net/session_send_game_setup_message.cpp"
#include "../../own/generated_ai/xai77ca60e_01.cpp"
#include "../../own/ships/role_state.cpp"   // the unit group of a member lives in units::RoleState (77CA60 asks roleOf)
#include "../../own/render/material_pass_copy_state_and_append_bindings.cpp"
#include "../../own/lanec_ai/xaia0a280_lc1g_01.cpp"
#include "../../own/lanec_ai/xaia0b420_lc1g_01.cpp"
#include "../../own/effects/particle_texture_construct_prefix.cpp"
#include "../../own/generated_scene/xscene4f0eb0e_01.cpp"
#include "../../own/scene/profile_is_unlock_satisfied.cpp"
#include "../../own/generated_shared_units/xunits733b10e_01.cpp"
#include "../../own/generated_network/h5638f0_01.cpp"
#include "../../own/scene/landscape_init_attach_terrain.cpp"
#include "../../own/render/streams.cpp"
#include <cstdio>

extern "C" {
#define DIRECT(A) void k3_##A(x32::Cpu&) {}
DIRECT(direct) DIRECT(00BD2F10) DIRECT(00412E20) DIRECT(00424C40) DIRECT(004B7EF0) DIRECT(006952A0) DIRECT(00695870) DIRECT(0070D060) DIRECT(0070DB20) DIRECT(0070EF30) DIRECT(0077BD70) DIRECT(0077C2A0) DIRECT(00905300)
DIRECT(00419CC0) DIRECT(0041DD40) DIRECT(00437BD0) DIRECT(00437F50) DIRECT(00441F30) DIRECT(00442190) DIRECT(00443490) DIRECT(00731040) DIRECT(00951F10) DIRECT(009552E0) DIRECT(009FDF30) DIRECT(00A02010) DIRECT(00A04A10) DIRECT(00A07AB0) DIRECT(00A08460) DIRECT(00B65F50) DIRECT(00B661B0) DIRECT(00B67690) DIRECT(00B67720) DIRECT(00B67800) DIRECT(00B67980) DIRECT(00BD1120) DIRECT(00BF75B3) DIRECT(00BF7A6A) DIRECT(00BF8417) DIRECT(00BF924E) DIRECT(00BF9280) DIRECT(00C05920)
DIRECT(00A04B40) DIRECT(00A07B60)
DIRECT(00408720)
DIRECT(0041E350)
DIRECT(0041E870)
DIRECT(004C1130)
DIRECT(004C6520)
DIRECT(004CB420)
DIRECT(004CDC20)
DIRECT(004CE520)
DIRECT(004E6480)
DIRECT(004E6C00)
DIRECT(004E7220)
DIRECT(004E79F0)
DIRECT(004E7AE0)
DIRECT(004E7F90)
DIRECT(004E8150)
DIRECT(004E82F0)
DIRECT(004E8510)
DIRECT(004E8BF0)
DIRECT(004EB9B0)
DIRECT(004ECA30)
DIRECT(004ED690)
DIRECT(004EE450)
DIRECT(004EE9E0)
DIRECT(004F02E0)
DIRECT(004F03C0)
DIRECT(00551440)
DIRECT(006AF3D0)
DIRECT(0077E380)
DIRECT(0077EED0)
DIRECT(008F0DF0)
DIRECT(008F2260)
DIRECT(00928630)
DIRECT(0094EC70)
DIRECT(004C7F10)
DIRECT(005097D0)
DIRECT(007F8890)
DIRECT(0090C560)
DIRECT(004263B0)
DIRECT(00742A70)
DIRECT(0077E830)
DIRECT(00922DE0)
DIRECT(00BF97CB)
DIRECT(00743350)
DIRECT(007F9290)
DIRECT(007F9340)
DIRECT(00A3EAE0)
DIRECT(005617C0)
DIRECT(005636D0)
DIRECT(00B65FB0)
DIRECT(00B66290)
DIRECT(00B662B0)
DIRECT(00B669A0)
DIRECT(00B66BD0)
DIRECT(00B67700)
DIRECT(00B69D40)
DIRECT(00B6A020)
DIRECT(004134F0)
DIRECT(00414DB0)
DIRECT(00425F40)
DIRECT(0042E630)
DIRECT(004772C0)
DIRECT(004773A0)
DIRECT(00740FE0)
DIRECT(00881A70)
DIRECT(00882AC0)
DIRECT(00928A00)
DIRECT(0098A920)
DIRECT(0098BA10)
DIRECT(00BF87E0)
DIRECT(0048D3B0) DIRECT(0075B430) DIRECT(00784790) DIRECT(00AA6750) DIRECT(00ABBE50)
DIRECT(00BF9440) DIRECT(004261A0) DIRECT(0043C130) DIRECT(00467CF0) DIRECT(00469840)
DIRECT(004F71D0) DIRECT(005684D0) DIRECT(0056D9A0)
}
namespace net = game::net_session_send_game_setup_message;
namespace browser = game::h56f320;
static net::GameSetupMessage packed, text;
static int texts, packets;
namespace groups = game::xai77ca60e;
namespace material = render_material_pass_copy_state_and_append_bindings;
static groups::UnitGroup members[100], source, destination;
static groups::Object_5 settings;
static int added, handed, made, copied;
static material::States storage[8];
namespace scene_file = game::xscene4f0eb0e;
static scene_file::Object_23 token;
static std::string appended;
namespace convoy = game::xlayout733b10e;
namespace profile = game::scene_profile_is_unlock_satisfied;
static x32::u32 vehicle[512], vehicleTable[48], vehicleClass;
static char baseName[1100], memberName[1200], suffix[] = "01";
namespace terrain = game::scene_landscape_init_attach_terrain;
static int declarations, streamAdds;
static bool roster;
namespace boards = game::h5638f0;
static int columnLimit, boardRows;
static x32::u32 listKey, itemIndex;
namespace x32 {
void glog(const char*, ...) {}
Rep::Rep(u32, const char*, const char*, Fn) {}
bool rep_own(Rep*) { return true; }
Cpu* cur() { static Cpu cpu{}; return &cpu; }
void call(Cpu& c, u32 address) {
    static game::Vec3 place{};
    c.eax = 0;
    namespace fn = game::exe::fn;
    const auto arg = m32(c.esp + 4);
    if (address == fn::other::split_command_line_0094ec70) {
        auto& result = game::global<scene_file::Object_20>(c.ecx);
        result.field_4.address = game::addressOf(&token);
        result.field_8.address = game::addressOf(&token + 1);
    }
    if (!roster && address == fn::other::BSP_NativeString_Resize) game::global<game::String>(c.ecx).resize(arg, false);
    if (address == fn::stringArray::append) appended = game::global<game::String>(arg).view();
    if (address == fn::other::fn_BFB10D) c.eax = arg;
    if (address == fn::script::BSP_MissionProgress_IsCompleted) {
        appended = game::global<game::String>(arg).view();
        c.eax = 1;
    }
    if (roster) {
        static convoy::Object_14 property{};
        static convoy::Object_16 concat{};
        static s32 grid;
        if (address == fn::scenePropertyBag::find) {
            property.field_C = arg == convoy::kText_Type || arg == convoy::kText_Columns || arg == convoy::kText_Rows;
            c.eax = game::addressOf(&property);
        }
        if (address == fn::memory::takeBytes) c.eax = game::addressOf(&grid);
        if (address == fn::other::BSP_NativeString_ConcatInt) c.eax = game::addressOf(&concat);
        if (address == fn::unitClass::byNumber) c.eax = game::addressOf(&vehicleClass);
        if (address == 2) c.eax = game::addressOf(vehicle);
        if (address == 3) c.eax = game::addressOf(baseName);
        if (address == fn::other::BSP_LandConvoy_BuildMemberName)
            game::global<game::String>(c.ecx) = {2, {game::addressOf(suffix)}};
        if (address == fn::other::BSP_SizedStoragePool_AllocateBlock) c.eax = game::addressOf(memberName);
    }
    if (address == fn::lua::byName) listKey = m32(c.esp + 8);
    if (address == fn::lua::byIndex) itemIndex = m32(c.esp + 8);
    if (address == fn::planes::luaIsNil) {
        if (listKey == boards::kText_Columns) c.eax = itemIndex > u32(columnLimit);
        else c.eax = listKey != boards::kText_LBoards || itemIndex != 1;
    }
    if (address == fn::scriptArgs::toInteger) c.eax = itemIndex;
    if (address == fn::other::fn_5636D0) {
        const auto& row = game::global<boards::LeaderboardRow>(arg);
        if (row.columnCount != (boardRows ? 0 : std::min(columnLimit, 8))) abort();
        for (int i = 0; i < row.columnCount; ++i) if (row.columns[i] != i + 1) abort();
        ++boardRows;
        listKey = boards::kText_LBoards;
    }
    if (address == 4) ++declarations;
    if (address == fn::render::add2) {
        auto& layout = game::global<game::render::Layout>(c.ecx);
        if (layout.count >= 4) abort();
        layout.streams[layout.count++].declaration.address = arg;
        ++streamAdds;
    }
    if (address == fn::settings::get) c.eax = game::addressOf(&settings);
    if (address == fn::unitGroup::memberAt) c.eax = game::addressOf(members + arg);
    if (address == fn::other::BSP_UnitGroup_AddMember && arg != game::addressOf(members + added++)) abort();
    if (address == fn::ships::BSP_UnitGroup_HandOverLeadership && c.ecx != game::addressOf(members + --handed)) abort();
    if (address == fn::crt::newMemory) c.eax = game::addressOf(storage + made++);
    if (address == fn::render::BSP_MaterialPassBinding_Construct && arg != u32(++copied)) abort();
    if (address == game::exe::fn::widget::place) c.eax = game::addressOf(&place);
    if (address == game::exe::fn::network::BSP_SessionTransport_BroadcastExcept) {
        const auto& m = game::global<net::GameSetupMessage>(m32(c.esp + 4));
        if (m.part == 6) { packed = m; ++packets; }
        else { text = m; ++texts; }
    }
}
}
int main() {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    using namespace game;
    if (!VirtualAlloc(reinterpret_cast<void*>(0xE00000), 0x20000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) return 2;
    static u32 stack[8192], table[72], widget;
    x32::cur()->esp = addressOf(stack + 8000);
    widget = addressOf(table);
    table[5] = table[13] = 1;
    static browser::Game state{};
    static browser::Missions menu{};
    static browser::MissionList missions{};
    static browser::Choice choices[16]{};
    static browser::MultiSessionBrowserScreen screen{};
    browser::g_E188A8.address = addressOf(&state);
    browser::g_E198AC.address = addressOf(&menu);
    menu.missions.address = addressOf(&missions);
    state.choices.address = addressOf(choices);
    global<u32>(addressOf(&screen)) = widget;
    screen.guiText_4C.address = screen.firstFilter.address = screen.secondFilter.address = addressOf(&widget);
    for (int n : {8, 9, 10, 15}) {
        for (int i = 0; i <= n; ++i) {
            choices[i].next.address = addressOf(choices + (i == n ? 0 : i + 1));
            choices[i].value = u8(i);
        }
        browser::MultiSessionBrowserScreen_Register(&screen);
        for (int i = 0; i < 9; ++i)
            if (screen.wanted[i] != (i < n ? i + 1 : 0) || screen.shown[i] != screen.wanted[i]) return 3;
        if (screen.unknown_22[0]) return 4;
    }
    static net::Session session{};
    static String str{};
    static char chars[301];
    static s32 values[300];
    static u32 bits = 1;
    net::g_E196CC.first.address = addressOf(&str);
    net::g_E196CC.last.address = addressOf(&str + 1);
    net::g_E196FC.first.address = addressOf(&bits);
    net::g_E196FC.count = 1;
    net::g_E19738.first.address = addressOf(values);
    for (int n : {254, 255, 256, 300}) {
        packets = texts = 0;
        memset(chars, 'a', n);
        chars[n] = 0;
        str = {n, {addressOf(chars)}};
        for (int i = 0; i < n; ++i) values[i] = i;
        net::g_E19738.last.address = addressOf(values + n);
        net::Session_SendGameSetupMessage(&session);
        if (packets != 1 || texts != (n < 256) || (texts && memcmp(text.bytes, chars, n + 1))) return 5;
        if (packed.counts[0] != 1 || packed.bytes[0] != 1 || packed.counts[3] != std::min(n, 255)) return 6;
        for (int i = 0; i < packed.counts[3]; ++i) if (packed.bytes[i + 1] != i) return 7;
    }
    table[69] = 1;
    global<u32>(addressOf(members)) = widget;
    const u32 groups[2] = {addressOf(&source), addressOf(&destination)};      // the unit group word of the shell: its owner (units::RoleState::group)
    for (int i = 0; i < 2; ++i) std::memcpy(reinterpret_cast<u8*>(&members[i]) + 0x284, &groups[i], 4);   // takes it from there when 77CA60 first asks
    source.session_14.address = addressOf(members);
    destination.session_14.address = addressOf(members + 1);
    destination.memberCount = 1;
    settings.field_420 = 101;
    for (int n : {23, 24, 25, 100}) {
        source.memberCount = handed = n;
        added = 0;
        groups::UnitGroup_JoinOrMerge(members, members + 1);
        const int joined = n + 1 <= 24 ? n : 0;                                 // memreview: a group has 24 places, whatever FormationMaxCount says (101 above)
        if (added != joined || handed != n - joined) return 8;
    }
    static material::Binding bindings[4];
    static material::States states;
    static material::Pass from, to;
    from.renderStates.address = from.samplerStates.address = from.thirdStates.address = addressOf(&states);
    for (int i = 0; i < 4; ++i) {
        from.bindings[i].address = addressOf(bindings + i);
        bindings[i].field0 = i + 1;
    }
    for (unsigned n : {2u, 3u, 4u}) {
        made = copied = 0;
        to = {};
        to.bindingCount = 1;
        from.bindingCount = n;
        material::copyStateAndAppendBindings(&to, &from);
        if (to.bindingCount != std::min(n + 1, 4u) || copied != std::min(n, 3u) || made != 3 + copied) return 9;
    }
    static char command[1025];
    for (int n : {16, 252, 253, 254, 255, 256, 1024}) {
        memset(command, ' ', n);
        command[n] = 0;
        if (xaia0a280_lc1g::AiDebug_WriteVsTableTo(as<xaia0a280_lc1g::AiDebug>(command)) != n) return 10;
        if (xaia0b420_lc1g::AiDebug_WriteVsTableFrom(as<xaia0b420_lc1g::AiDebug>(command)) != n) return 11;
    }
    static char quoted[1100];
    for (int n : {16, 252, 253, 254, 255, 256, 1024}) {
        const std::string base(n, 'x');
        String prefix{};
        effects_particle_texture_construct_prefix::ParticleTexture_ConstructPrefix((base + "000").c_str(), &prefix);
        if (prefix.view() != base) return 12;
        std::strcpy(quoted, ('"' + base + '"').c_str());
        token.field_18 = n + 2;
        const u32 address = addressOf(quoted);
        std::memcpy(token.items_4, &address, sizeof address);
        scene_file::SceneHeader_AppendUnquotedNames(as<scene_file::SceneHeader>(quoted), nullptr);
        if (appended != base) return 13;
    }
    static profile::Profile player{};
    static convoy::LandConvoy group{};
    static convoy::Object_13 descriptor{};
    descriptor.field_4 = 1;
    group.field_C0.address = addressOf(&descriptor);
    global<u32>(addressOf(&group)) = vehicleClass = vehicle[0] = addressOf(vehicleTable);
    vehicleTable[4] = 3;
    vehicleTable[10] = 2;
    vehicleTable[38] = 1;
    for (int n : {123, 124, 125, 127, 128, 255, 256, 1024}) {
        std::memset(baseName, 'b', n);
        baseName[n] = 0;
        String words{n, {addressOf(baseName)}};
        if (!profile::Profile_IsUnlockSatisfied(&player, &words) || appended != baseName) return 14;
        roster = true;
        convoy::LandConvoy_AttachAndBuildRoster(&group);
        roster = false;
        if (group.field_3BC != 1 || memberName != std::string(baseName) + "-01") return 15;
    }
    const u32 page = boards::kText_Scripts_datatables_Leaderboards_lua & ~0xffffu;
    if (!VirtualAlloc(pointer<void>(page), 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) return 16;
    for (int n : {7, 8, 9, 40}) {
        columnLimit = n;
        boardRows = 0;
        boards::LeaderboardsScreen_ReadTable();
        if (boardRows != 18) return 17;
    }
    static terrain::Landscape land{};
    static terrain::Object_6 definition{};
    land.definition.address = addressOf(&definition);
    land.field_3D0.address = addressOf(&widget);
    table[3] = 1;
    for (int n : {8, 9, 10}) {
        land.field_1E4.matrixCount = n;
        terrain::Landscape_InitAttachTerrain(&land);
        if (land.field_1E4.matrixCount != std::min(n + 1, 10)) return 18;
        if (n < 10 && land.field_1E4.matrices[n].address != addressOf(&land.field_344)) return 19;
    }
    static render::Device device{};
    static render::Layout layout{};
    static render::Declarations sourceStreams{};
    static render::Declaration declaration{};
    static u32 cardTable[90], card;
    card = addressOf(cardTable);
    cardTable[86] = 4;
    device.card.address = addressOf(&card);
    if (!VirtualAlloc(pointer<void>(game::exe::var::mission::renderer & ~0xffffu), 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) return 20;
    owners::renderer<Ref<render::Device>>().address = addressOf(&device);
    for (auto& item : sourceStreams.all) item.address = addressOf(&declaration);
    for (int n : {3, 4, 5}) {
        layout.count = declarations = streamAdds = 0;
        sourceStreams.count = n;
        render::createFrom(&layout, &sourceStreams);
        if (declarations != 1 || streamAdds != std::min(n, 4)) return 21;
        layout.count = n;
        render::createIfMissing(&layout);
        if (declarations != (n > 4 ? 1 : 2)) return 22;
    }
    puts("network_limits: fourteen rows passed");
}
namespace game {
void poolRelease(void*, unsigned) {}
void String::resize(int n, bool keep) {
    if (keep) abort();
    length = n;
    characters.address = addressOf(allocate(n + 1));
    characters.get()[n] = 0;
}
void String::assign(std::string_view from) {
    resize(int(from.size()), false);
    std::memcpy(characters.get(), from.data(), from.size());
}
}

namespace game {
void* allocate(u32 bytes) {
    static u8 memory[65536];
    static size_t used = 0;
    if (used + bytes > sizeof memory) abort();
    used += bytes;
    return memory + used - bytes;
}
void release(void*) {}
}
namespace x32 { u32 g_fs = 0; }
extern "C" void k3_00B33AD0(x32::Cpu&) { abort(); }
namespace game {
void enter(Lock&) { abort(); }
void leave(Lock&) { abort(); }
namespace render { u32 cardUsage(u32, u32, u32*) { abort(); } }
}
