// movie_actions_test.cpp - an Action of an engine movie (.ema) with a Type the game has not, or with none: xmenu45c220e (45E5E0), movie_tracks.h (45DE50).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../../../game/ui/gui/gui_common.h"
#include "../../own/gui_call.cpp"
#include "../../own/generated_menu/xmenu45c220e_01.cpp"
#include "../../../../game/ui/gui/movie_tracks.h"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static std::vector<std::string> tokens; static size_t at; static int added; static u32 madeType;
static void read(std::vector<std::string> text) {
    guest_test::lenient = true; tokens = std::move(text); at = 0; added = 0; madeType = 99; guest_test::logged = 0; const u32 types = block(32 * 88); word(v::data::types) = types; word(v::data::data_E18558) = types + 32 * 88;
    for (u32 i = 0; i < 32; ++i) { word(types + 88 * i) = i == 4 ? 0 : 5; word(types + 88 * i + 4) = i == 4 ? 0 : ::text(i == 21 ? "DontMove" : ("Type" + std::to_string(i)).c_str()); }
    setText(v::rdata::rdata_CE4CD4, "}"); setText(v::rdata::rdata_CE4D38, "{"); const auto token = [](Cpu& c) { static u32 room; room = ::text(at < tokens.size() ? tokens[at].c_str() : ""); answer(c, room); chars(c.ecx)[0x80A] = at >= tokens.size(); };
    stub(fn::text::peekWord, token); stub(fn::text::readWord, [=](Cpu& c) { token(c); ++at; }); stub(fn::text::expectWord, [](Cpu& c) { ++at; answer(c, 1); }); stub(fn::text::readFloat, [](Cpu& c) { ++at; answerFloat(c, 12.5); });
    stub(fn::other::stricmp, [](Cpu& c) { answer(c, u32(strcasecmp(chars(arg(c, 0)), chars(arg(c, 1))))); }); stub(fn::other::BSP_NativeString_Resize, [](Cpu& c) { word(c.ecx) = arg(c, 0); word(c.ecx + 4) = arg(c, 0) ? take(arg(c, 0) + 1) : 0; });
    stub(fn::other::BSP_MovieAction_Create, [](Cpu& c) { float time; const u32 bits = arg(c, 1); std::memcpy(&time, &bits, 4); madeType = arg(c, 0); answer(c, u32(uintptr_t(gui::movie_tracks::createAction(madeType, time, arg(c, 2), chars(arg(c, 3)))))); });
    stub(u32(::gui::game::kMovieActionDontMoveConstruct), [](Cpu& c) { word(c.ecx + 0x10) = 21; answer(c, c.ecx); }); stub(fn::other::BSP_MovieTrack_InsertActionSorted, [](Cpu& c) { ++added; CHECK(word(arg(c, 0) + 0x10) == 21); });
    stub(fn::crt::newMemory, [](Cpu& c) { answer(c, take(arg(c, 0))); }); game::call(fn::models::BSP_MovieAnimation_ReadAction, 0, {block(0x840), block(0x840)});
}
static std::vector<std::string> action(const char* type, std::vector<std::string> more = {}) { std::vector<std::string> t = {"Action", "{", "Type", ":", type, "ActivateTime", ":", "12.5", "Comment", ":", "none"}; t.insert(t.end(), more.begin(), more.end()); t.push_back("}"); t.push_back("Action"); return t; }
TEST("an action the game has") { read(action("DontMove")); CHECK(added == 1); CHECK(madeType == 21); CHECK(tokens[at] == "Action"); CHECK(guest_test::logged == 0); }
TEST("an action the game has not") { read(action("DontMoov", {"Num1", ":", "3"})); CHECK(added == 0); CHECK(tokens[at] == "Action"); CHECK(guest_test::logged == 1); }
TEST("an action without a type") { read(action("")); CHECK(added == 0); CHECK(tokens[at] == "Action"); CHECK(guest_test::logged == 1); }
TEST("the file ends in an unknown action") { auto t = action("X"); t.resize(11); read(t); CHECK(added == 0); }
TEST("an unknown action with an empty text") { read(action("DontMoov", {"Name", ":", "", "Num1", ":", "3"})); CHECK(added == 0); CHECK(tokens[at] == "Action"); }
